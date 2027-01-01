// Shared state: memory addresses of the data, settings, hunts, start log. Part of main.cpp, included inside namespace CTRPluginFramework.
    // ---------------------------------------------------------------
    // Memory addresses for USUM 1.2 (from PokeReader by zaksabeast)
    // ---------------------------------------------------------------
    static const u32 ADDR_WILD       = 0x3002F9A0; // battle slots, 484 bytes each, PK7 first
    static const u32 WILD_STRIDE     = 484;
    static const u32 WILD_SLOTS      = 4;
    static const u32 ADDR_SOS_HELPER = 0x30039888; // last helper that was called, PK7 (from 3DSShinyHunter)
    static const u32 ADDR_SOS_CHAIN  = 0x300397F9; // u8
    static const u32 ADDR_BATTLE     = 0x30000158; // u32 0x40001 and u8 3 at +0x28: in battle (from AlolanCTRPluginFramework)
    static const u32 ADDR_KEY_ITEMS  = 0x33011FE0; // key items, one u32 each: bits 0-9 number, 10-19 amount
    static const u32 KEY_ITEMS = 198, SHINY_CHARM = 632;
    static const u32 ADDR_TRAINER_ID = 0x33012818; // u32 TID/SID, 0 until a save is loaded

    static u8   g_pc[4] = {0};       // address of the PC for OBS, 0 = not entered yet
    static bool g_obsWanted = false; // "Send to OBS", stays on across restarts
    static bool g_obsKnown = false;  // has sent before, so no message on every start

    static const char *SAVE_DIR  = "/luma/plugins/Irokira";
    static const char *SAVE_FILE = "/luma/plugins/Irokira/hunts.ini";
    static const char *SAVE_TMP  = "/luma/plugins/Irokira/hunts.ini.new";
    static const char *OLD_FILE  = "/luma/plugins/Irokira/hunts.txt"; // up to version 1.4, only read once
    static const char *OLD_TMP   = "/luma/plugins/Irokira/hunts.new";
    static const char *FIND_FILE = "/luma/plugins/Irokira/finds.txt";
    static const char *LOG_FILE  = "/luma/plugins/Irokira/log.txt";

    // Start log, shows how far the plugin gets
    static void Log(const std::string &msg, bool fresh = false)
    {
        Directory dir;
        Directory::Open(dir, SAVE_DIR, true);
        dir.Close();
        File f;
        int mode = File::RWC | (fresh ? File::TRUNCATE : File::APPEND);
        if (File::Open(f, LOG_FILE, mode) != 0)
            return;
        f.WriteLine(msg);
        f.Flush();
        f.Close();
    }

    // ---------------------------------------------------------------
    // Data
    // ---------------------------------------------------------------
    static std::vector<std::string> TypeNames(void)
    {
        return {T("Wilde Begegnungen", "Wild encounters"), T("SOS-Kette", "SOS chain"), T("Soft-Reset", "Soft reset"), T("Eier (Masuda)", "Eggs (Masuda)")};
    }

    static std::vector<Hunt> g_hunts;
    static int  g_active = -1;
    static int  g_overlayMode = 1;  // 0 = off, 1 = flat bar, 2 = big number
    static int  g_corner = 0;       // 0 = top left (free in battle), 1 = top right, 2 = bottom left, 3 = bottom right
    static bool g_paused = false;
    static MenuEntry *g_counter = nullptr;
    static bool g_lastHit = true;   // was the last encounter the target? Needed for -1
    static bool g_memOk = false;
    static bool g_rightVersion = false; // game with update 1.2
    static bool g_saveLocked = false; // hunts.ini could not be read, do not overwrite it
    static bool g_charm = false;    // Shiny Charm in the bag
    static bool g_ingame = false;   // save loaded? No counter before that (it flickers while loading)

    static u16  g_lastSpecies = 0;
    static SosChain g_chain;        // for the counter and the odds
    static u8   g_lastChain = 0;    // chain the last encounter was counted with. Needed for -1

    static Veil g_veil;             // hides a shiny until the player can see it
    static bool g_findLost = false; // archive not written, reported once the shiny is visible

    static Hunt *Active(void)
    {
        if (g_active < 0 || g_active >= (int)g_hunts.size())
            return nullptr;
        return &g_hunts[g_active];
    }

    static u64 Now(void) { return osGetTime() / 1000; }

    // Time before a break does not count as hunting time
    static void SetPaused(bool paused)
    {
        g_paused = paused;
        if (Hunt *h = Active())
            h->last = 0;
    }

    static void Activate(int hunt)
    {
        g_active = hunt;
        g_lastHit = true;
        g_lastChain = 0;
        g_veil.on = false;
        SetPaused(false);
    }

    static const char *SpeciesName(u16 s)
    {
        return s < 808 ? T(SPECIES_DE[s], SPECIES_EN[s]) : "?";
    }

    // Accepts both languages
    static u16 FindSpecies(const std::string &name)
    {
        u16 s = hunt::FindSpecies(SPECIES_DE, 808, name);
        return s ? s : hunt::FindSpecies(SPECIES_EN, 808, name);
    }
    static volatile bool g_exit = false;
    static int g_gameVersion = 0; // 12, 10 or 0, see GameVersion()
