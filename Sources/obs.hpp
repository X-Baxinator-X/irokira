// OBS: values via UDP to obs/receiver.py on the PC. Part of main.cpp, included inside namespace CTRPluginFramework.
    // ---------------------------------------------------------------
    // OBS: values via UDP to the PC, where obs/receiver.py is running
    // ---------------------------------------------------------------
    static const u16 OBS_PORT = 5005;

    static const MemOp OBS_MEM_ALLOC = (MemOp)(MEMOP_REGION_SYSTEM | MEMOP_ALLOC);
    static const MemOp OBS_MEM_FREE  = (MemOp)(MEMOP_REGION_SYSTEM | MEMOP_FREE);

    // svcCreateMemoryBlock rejects the plugin's memory (E0A01BF5). So this uses its
    // own block in the heap area, far above the game's heap, like minisoc in Nexus3DS
    static const u32 SOC_ADDR = 0x0FF00000, SOC_SIZE = 0x20000;
    static MenuEntry *g_obs = nullptr;
    static bool g_socOn = false;
    static int  g_sock = -1;
    static u32  g_bcast = 0;        // broadcast address of the home network, used without a PC address
    static bool g_acOn = false;
    static Handle g_acEvent = 0;
    static bool g_ndmOn = false;
    static int  g_acTries = 0;
    static u32  g_obsFrame = 0;
    static bool g_obsSent = false, g_obsFailed = false;

    static void ObsStop(void)
    {
        if (g_sock >= 0)
            close(g_sock);
        g_sock = -1;
        if (g_acOn)
            acExit(); // also drops the connection we requested
        if (g_acEvent)
            svcCloseHandle(g_acEvent);
        if (g_ndmOn)
        {
            NDMU_LeaveExclusiveState();
            ndmuExit();
        }
        g_acOn = g_ndmOn = false;
        g_acEvent = 0;
        g_acTries = 0;
        g_obsFrame = 0;
        g_obsSent = false;
        if (!g_socOn)
            return;
        Result res = socExit();
        g_socOn = false;
        u32 mem;
        svcControlMemoryUnsafe(&mem, SOC_ADDR, SOC_SIZE, OBS_MEM_FREE, (MemPerm)0);
        Log(Utils::Format("OBS: off, socExit %08lX", (unsigned long)res));
    }

    // Runs every frame: CTRPF no longer calls ObsLoop once it is turned off, but the
    // network has to be freed so that the game can go online again
    static void ObsStopIfOff(void)
    {
        if (g_exit)
            return;
        bool on = g_obs->IsActivated();
        if (on != g_obsWanted)
        {
            g_obsWanted = on;
            g_obsKnown = g_obsFailed = false;
            Save();
        }
        if (g_socOn && !on)
            ObsStop();
    }

    // Also free it on exit and soft reset, otherwise the network keeps holding
    // memory of the game
    static void OnEvent(Process::Event event)
    {
        if (event != Process::Event::EXIT)
            return;
        g_exit = true;
        if (g_socOn)
        {
            Sleep(Milliseconds(50)); // let a running ObsLoop finish
            ObsStop();
        }
        Log("exit");
    }

    static void RequestWifi(void)
    {
        if (g_acTries == 1 && R_SUCCEEDED(ndmuInit())) // second try: priority over StreetPass
        {
            g_ndmOn = true;
            Result ndm = NDMU_EnterExclusiveState(NDM_EXCLUSIVE_STATE_INFRASTRUCTURE);
            Log(Utils::Format("OBS: priority %08lX", (unsigned long)ndm));
        }
        static acuConfig config;
        Result res = ACU_CreateDefaultConfig(&config);
        if (R_SUCCEEDED(res))
            res = ACU_SetNetworkArea(&config, 2);
        if (R_SUCCEEDED(res))
            res = ACU_SetAllowApType(&config, AC_AP_TYPE_SLOT1 | AC_AP_TYPE_SLOT2 | AC_AP_TYPE_SLOT3);
        if (R_SUCCEEDED(res))
            res = ACU_SetRequestEulaVersion(&config);
        if (R_SUCCEEDED(res))
            res = svcCreateEvent(&g_acEvent, RESET_STICKY);
        if (R_SUCCEEDED(res))
            res = ACU_ConnectAsync(&config, g_acEvent);
        g_acTries++;
        Log(Utils::Format("OBS: Wi-Fi requested %08lX", (unsigned long)res));
        if (!g_obsKnown)
            OSD::Notify(T("OBS: verbinde mit WLAN ...", "OBS: connecting to Wi-Fi ..."));
    }

    // Wi-Fi is often disconnected in the game, then there is no socket: request a
    // connection and try again every two seconds
    static void ObsOpen(u32 tries)
    {
        int s = socket(AF_INET, SOCK_DGRAM, 0);
        int err = s < 0 ? errno : 0;
        g_sock = s < 0 ? -1 : s;
        if (g_sock >= 0) // a real 3DS rejects MSG_DONTWAIT when sending (errno 95)
            fcntl(g_sock, F_SETFL, fcntl(g_sock, F_GETFL, 0) | O_NONBLOCK);

        u32 status = 0;
        if (!g_acOn)
            g_acOn = R_SUCCEEDED(acInit());
        if (g_acOn)
            ACU_GetStatus(&status);
        if (tries == 0 || tries == 15 || g_sock >= 0)
            Log(Utils::Format("OBS: socket %d, errno %d, Wi-Fi status %u", g_sock, err, (unsigned)status));
        if (g_sock >= 0 && !g_pc[0])
        {
            // No PC address. In the emulator the receiver runs on the same PC, and Azahar cannot
            // broadcast (no SO_BROADCAST): send to this PC. On a 3DS: to every device in the home network
            struct in_addr ip, mask, bcast;
            if (System::IsCitra())
                g_bcast = htonl(INADDR_LOOPBACK);
            else
                g_bcast = SOCU_GetIPInfo(&ip, &mask, &bcast) == 0 && bcast.s_addr ? bcast.s_addr : INADDR_BROADCAST;
            const u8 *b = (const u8 *)&g_bcast;
            Log(Utils::Format("OBS: automatic, sending to %u.%u.%u.%u", b[0], b[1], b[2], b[3]));
        }
        if (g_sock >= 0 || !g_acOn)
            return;

        if (g_acEvent && svcWaitSynchronization(g_acEvent, 0) == 0)
        {
            u32 code = 0, detail = 0;
            ACU_GetLastErrorCode(&code);
            ACU_GetLastDetailErrorCode(&detail);
            Log(Utils::Format("OBS: Wi-Fi done, status %u, error %u / %u", (unsigned)status, (unsigned)code, (unsigned)detail));
            svcCloseHandle(g_acEvent);
            g_acEvent = 0;
        }
        if (!g_acEvent && status != 3 && g_acTries < 2)
            RequestWifi();
        if (tries == 15)
            OSD::Notify(Utils::Format(T("OBS: kein Netzwerk (errno %d, WLAN %u)", "OBS: no network (errno %d, Wi-Fi %u)"), err, (unsigned)status), Color::Red);
    }

    // One line per value: name, tab, content. receiver.py turns them into text files
    static std::string ObsMessage(void)
    {
        const Hunt *h = Active();
        const Hunt v = h ? g_veil.View(*h) : Hunt();
        auto num = [](u32 n) { return std::to_string(n); };
        std::string line = h ? StatusLine(v) : T("keine Jagd", "no hunt");
        const std::string values[][2] = {
            {T("zeile", "line"), line},
            {"name", v.name},
            {T("zahl", "count"), num(v.count)},
            {T("ziel", "target"), num(v.hits)},
            {"phase", num(v.phase)},
            {T("seit_shiny", "since_shiny"), num(v.count - v.phaseStart)},
            {T("chance", "odds"), h ? OddsText(v) : ""},
            {T("erwartet", "probability"), h ? PercentText(v) : ""},
            {T("tempo", "pace"), Pace(v) ? num(Pace(v)) : ""},
            {T("zeit", "time"), Utils::Format("%lu:%02lu", (unsigned long)(v.seconds / 3600), (unsigned long)(v.seconds / 60 % 60))},
            {T("kette", "chain"), num(v.type == TYPE_SOS ? g_chain.length : 0)},
            {"status", g_paused ? T("Pause", "Paused") : ""},
            {T("letztes_shiny", "last_shiny"), v.shinyAt ? SpeciesName(v.shinySpecies) : ""},
        };
        std::string msg = "SHINY2";
        for (const auto &p : values)
            msg += "\n" + p[0] + "\t" + p[1];
        return msg;
    }

    static void ObsLoop(MenuEntry *entry)
    {
        // only once a save is loaded, the game is busy enough at the start
        if (g_exit || !g_ingame || g_obsFailed)
            return;
        if (!g_socOn)
        {
            if (UdsBusy())
            {
                g_obsFailed = true;
                Log("OBS: radio used by the game, restart needed");
                OSD::Notify(T("OBS: ab dem naechsten Spielstart aktiv", "OBS: active from the next game start"), Color::Yellow);
                return;
            }
            u32 mem = 0;
            Result alloc = svcControlMemoryUnsafe(&mem, SOC_ADDR, SOC_SIZE, OBS_MEM_ALLOC, MEMPERM_READWRITE);
            Result res = alloc;
            if (R_SUCCEEDED(alloc))
            {
                res = socInit((u32 *)mem, SOC_SIZE);
                g_socOn = R_SUCCEEDED(res);
                if (!g_socOn)
                    svcControlMemoryUnsafe(&mem, SOC_ADDR, SOC_SIZE, OBS_MEM_FREE, (MemPerm)0);
            }
            Log(Utils::Format("OBS: memory %08lX, socInit %08lX", (unsigned long)alloc, (unsigned long)res));
            g_obsFailed = !g_socOn;
            if (g_obsFailed)
                OSD::Notify(Utils::Format(T("OBS: kein Netzwerk (%08lX)", "OBS: no network (%08lX)"), (unsigned long)res), Color::Red);
        }

        if (g_socOn && g_sock < 0 && (g_obsFrame++ % 60) == 0)
        {
            ObsOpen(g_obsFrame / 60);
            if (g_sock >= 0)
                g_obsFrame = 0;
        }

        // Always send all values: lost packets do not matter then
        if (g_sock < 0 || (g_obsFrame++ % 30) != 0)
            return;

        const std::string msg = ObsMessage();

        sockaddr_in to = {};
        to.sin_family = AF_INET;
        to.sin_port = htons(OBS_PORT);
        if (g_pc[0])
            memcpy(&to.sin_addr.s_addr, g_pc, sizeof(g_pc));
        else
            to.sin_addr.s_addr = g_bcast;
        int r = sendto(g_sock, msg.data(), msg.size(), 0, (sockaddr *)&to, sizeof(to));
        if (!g_obsSent && (r >= 0 || g_obsFrame == 1))
        {
            g_obsSent = r >= 0;
            Log(Utils::Format("OBS: sendto %d, errno %d", r, r < 0 ? errno : 0));
            if (!g_obsSent)
                OSD::Notify(T("OBS: Senden fehlgeschlagen (WLAN an?)", "OBS: sending failed (Wi-Fi on?)"));
            else if (!g_obsKnown)
            {
                OSD::Notify(T("OBS: sendet", "OBS: sending"));
                g_obsKnown = true;
                Save();
            }
        }
    }
