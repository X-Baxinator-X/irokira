// Changes in the game code, every hook checks its instructions first. Part of main.cpp, included inside namespace CTRPluginFramework.
    // CoreParam::IsRare. The battle asks it in three places. Two of them decide whether the
    // sparkle animation starts and are recognized by the code after the call, because the
    // battle module is loaded to a different address every time. Addresses: g_code in gen7.hpp
    static Hook g_rareHook;
    static volatile bool g_sparkle = false;

    static u32 OnIsRare(void *pokemon)
    {
        const u32 *ret = (const u32 *)__builtin_return_address(0);
        const u32 rare = HookContext::GetCurrent().OriginalFunction<u32>(pokemon);
        if (rare && ret[0] == 0xE3500000 && (ret[1] == 0x13A05001 || (ret[2] == 0x0A000002 && ret[3] == 0xE0840005)))
            g_sparkle = true;
        return rare;
    }

    static void HookRare(void)
    {
        const u32 *code = (const u32 *)g_code.isRare;
        const bool on = code[0] == 0xE92D4070 && code[2] == 0xE590000C
                     && g_rareHook.InitializeForMitm(g_code.isRare, (u32)OnIsRare).Enable() == HookResult::Success;
        Log(on ? "shiny hook on" : "shiny hook missing, shinies show after the battle");
    }

    // At the start the game claims the radio for nearby players, then the 3DS
    // refuses Wi-Fi (003-4199). While OBS is on, the game therefore gets the answer
    // it would also get with Wi-Fi turned off. Addresses: g_code in gen7.hpp
    static Hook g_udsHook;
    static bool g_udsHooked = false;

    static u32 OnUdsInit(u32 a, u32 b, u32 c, u32 d)
    {
        if (g_obsWanted)
            return *(u32 *)g_code.udsWifiOff;
        return HookContext::GetCurrent().OriginalFunction<u32>(a, b, c, d);
    }

    static void HookUds(void)
    {
        if (*(u32 *)g_code.udsInit == 0xE92D47F0 && *(u32 *)g_code.udsWifiOff == 0xC8A113EA)
            g_udsHooked = g_udsHook.InitializeForMitm(g_code.udsInit, (u32)OnUdsInit).Enable() == HookResult::Success;
        Log(g_udsHooked ? "radio hook on" : "radio hook missing");
    }

    // L + D-Pad and L + Start belong to the plugin. The game reads its buttons in
    // two places (list and current state, 16 bytes each: held, pressed, released,
    // Circle Pad), there they are removed until they are released.
    // With R, Start stays visible: L + R + Start is the soft reset.
    // After a plugin window this applies to all buttons, otherwise the game would
    // also get the A that confirmed something there
    static Hook g_padListHook, g_padLatestHook;

    static volatile bool g_swallowList = false, g_swallowLatest = false;

    static void OnPause(bool paused)
    {
        if (!paused)
            g_swallowList = g_swallowLatest = true;
    }

    static void HidePad(u32 &hidden, u32 *pad)
    {
        const u32 hold = pad[0];
        u32 mask = hidden;
        if ((hold & KEY_L) && !(hold & KEY_R) && g_counter && g_counter->IsActivated())
            mask |= hold & (KEY_DUP | KEY_DDOWN | KEY_DLEFT | KEY_DRIGHT | KEY_START);
        if (hold & KEY_R)
            mask &= ~KEY_START;
        hidden = mask & hold;
        for (int i = 0; i < 3; i++)
            pad[i] &= ~mask;
    }

    static u32 OnPadList(u32 self, u32 *list, s32 *num, s32 max)
    {
        static u32 hidden = 0;
        u32 ret = HookContext::GetCurrent().OriginalFunction<u32>(self, list, num, max);
        if (*num > 0 && g_swallowList)
        {
            g_swallowList = false;
            hidden = list[0]; // what is still being held
            memset(list, 0, *num * 16);
            return ret;
        }
        for (s32 i = *num - 1; i >= 0; i--) // the newest entry comes first
            HidePad(hidden, list + i * 4);
        return ret;
    }

    static u32 OnPadLatest(u32 self, u32 *pad)
    {
        static u32 hidden = 0;
        u32 ret = HookContext::GetCurrent().OriginalFunction<u32>(self, pad);
        if (g_swallowLatest)
        {
            g_swallowLatest = false;
            hidden = pad[0];
        }
        HidePad(hidden, pad);
        return ret;
    }

    static void HookPad(void)
    {
        const u32 *list = (const u32 *)g_code.padList, *latest = (const u32 *)g_code.padLatest;
        bool ok = list[0] == 0xE92D47F0 && list[1] == 0xE24DD008 && list[2] == 0xE1A07000
            && latest[0] == 0xE92D4070 && latest[1] == 0xE1A05000 && latest[2] == 0xE24DD018
            && g_padListHook.InitializeForMitm(g_code.padList, (u32)OnPadList).Enable() == HookResult::Success
            && g_padLatestHook.InitializeForMitm(g_code.padLatest, (u32)OnPadLatest).Enable() == HookResult::Success;
        if (ok)
            Process::OnPauseResume = OnPause;
        Log(ok ? "button hook on" : "button hook missing");
    }

    // Soft reset in Azahar: the emulator carries "plugin loaded" over to the new
    // system and therefore does not load it again, unless the game has exited
    // before. Azahar only performs the reset after all cores had their turn: core 0
    // triggers it, the thread on core 1 sees the reply in the command buffer and
    // exits the game within the same round.
    static Hook g_jumpHook;
    static Handle g_jumpEvent;
    static volatile u32 *volatile g_jumpReply = nullptr;
    static volatile bool g_jumpWatched = false;
    static u32 g_jumpStack[0x100] __attribute__((aligned(8)));

    static void ExitAfterJump(void *)
    {
        svcWaitSynchronization(g_jumpEvent, U64_MAX);
        g_jumpWatched = true;
        while (*g_jumpReply != 0x00320040) {} // reply to DoApplicationJump
        svcExitProcess();
    }

    static u32 OnAppJump(u32 a, u32 b, u32 c, u32 d)
    {
        g_jumpReply = getThreadCommandBuffer();
        *g_jumpReply = 0;
        svcSignalEvent(g_jumpEvent);
        for (int i = 0; i < 100 && !g_jumpWatched; i++)
            svcSleepThread(1000000);
        return HookContext::GetCurrent().OriginalFunction<u32>(a, b, c, d);
    }

    static void HookAppJump(void)
    {
        if (!System::IsCitra())
            return;
        Handle thread;
        bool ok = *(u32 *)g_code.aptJump == 0xE92D4070 && *(u32 *)g_code.aptJumpCmd == 0x00320084
            && R_SUCCEEDED(svcCreateEvent(&g_jumpEvent, RESET_ONESHOT))
            && R_SUCCEEDED(svcCreateThread(&thread, ExitAfterJump, 0, g_jumpStack + 0x100, 0x30, 1))
            && g_jumpHook.InitializeForMitm(g_code.aptJump, (u32)OnAppJump).Enable() == HookResult::Success;
        Log(ok ? "reset hook on" : "reset hook missing");
    }

    static bool UdsBusy(void) { return g_udsHooked && *(u8 *)(*(u32 *)g_code.udsState + 2) != 0; }

    // While loading, the game does not wait for the screen refresh and draws into the
    // visible image, which makes the counter flash. So wait here instead, but 34 ms at
    // most: no refresh comes any more during a soft reset. Found in PokeReader
    static Hook g_frameHook;

    static u32 OnGameFrame(u32 self)
    {
        bool skipsWait = *(u8 *)(self + 0x46) != 0;
        u32 ret = HookContext::GetCurrent().OriginalFunction<u32>(self);
        if (!skipsWait || g_exit)
            return ret;

        const vu32 *count = (const vu32 *)(*(u32 *)(g_code.waitVblank + 0xAC) + 0x154);
        u32 top = count[0], bottom = count[1];
        for (int i = 0; i < 68 && (count[0] == top || count[1] == bottom); i++)
            svcSleepThread(500000);
        return ret;
    }

    static void FixFlicker(void)
    {
        for (u32 moon : {0, 1}) // Ultra Sun, Ultra Moon
        {
            const u32 at = g_code.flickerSun + moon * 4;
            if (moon)
                g_code.waitVblank += g_code.moonWaitShift;
            const u32 *code = (const u32 *)at;
            if (code[0] != 0xE92D5FF0 || code[2] != 0xE3A09000 || code[3] != 0xE5D00046
                || *(u32 *)g_code.waitVblank != 0xE92D41F0)
                continue;
            HookResult res = g_frameHook.InitializeForMitm(at, (u32)OnGameFrame).Enable();
            Log(Utils::Format("flicker fix %d", (int)res));
            return;
        }
        Log("flicker fix: code not found");
    }

    static void UseCodeOf10(void) { g_code = CODE_10; }
