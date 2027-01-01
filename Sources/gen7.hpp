// Ultra Sun / Ultra Moon: game version, battle state, Shiny Charm. Part of main.cpp, included inside namespace CTRPluginFramework.

    // Shiny Charm in the bag? Keeps the old state until the bag is loaded
    static void CheckCharm(void)
    {
        const u32 *items = (const u32 *)ADDR_KEY_ITEMS;
        if (!items[0])
            return;
        g_charm = false;
        for (u32 i = 0; i < KEY_ITEMS && items[i]; i++)
            g_charm |= (items[i] & 0x3FF) == SHINY_CHARM && (items[i] >> 10 & 0x3FF);
        if (Hunt *h = Active())
            h->charm = g_charm;
    }

    // Strings that are only there with update 1.2 (from PokeReader)
    // 12 = update 1.2, 10 = no update, 0 = unknown. The same key sits 0x1518 bytes
    // earlier in 1.0 (found by comparing both versions of Ultra Sun in Azahar)
    static int GameVersion(void)
    {
        for (u32 shift : {0u, 0x1518u})
        {
            const u32 sun = 0x3E5884 - shift, moon = 0x3E5888 - shift;
            if (Process::CheckAddress(moon + 15, MEMPERM_READ)
                && (memcmp((const void *)sun, "fnCAH3KrGIl9dgSd", 16) == 0 || memcmp((const void *)moon, "b3Gq6LF6EqE1bvKy", 16) == 0))
                return shift ? 10 : 12;
        }
        return 0;
    }

    static bool InBattle(void)
    {
        u32 state = 0;
        u8 sub = 0;
        return Process::Read32(ADDR_BATTLE, state) && state == 0x40001
            && Process::Read8(ADDR_BATTLE + 0x28, sub) && sub == 3;
    }

    // Addresses in the game code, one table per game version. Every hook still checks its
    // instructions before it is set, so a wrong table only switches a feature off.
    struct CodeAddresses
    {
        u32 isRare;
        u32 waitVblank;
        u32 flickerSun;
        u32 moonWaitShift;
        u32 udsInit;
        u32 udsState;
        u32 udsWifiOff;
        u32 padList;
        u32 padLatest;
        u32 aptJump;
        u32 aptJumpCmd;
    };

    // Update 1.2
    static const CodeAddresses CODE_12 = {
        0x3239F4, // isRare: CoreParam::IsRare, asked before the sparkle animation
        0x54A544, // waitVblank: wait routine of the game (waits forever while loading)
        0x402D38, // flickerSun: frame function in Ultra Sun, Ultra Moon has it 4 bytes later
        0, // moonWaitShift: Ultra Moon: wait routine this much later
        0x260F68, // udsInit: radio for nearby players: init
        0x261020, // udsState: radio state pointer
        0x261028, // udsWifiOff: radio: answer "Wi-Fi off"
        0x17A108, // padList: buttons: list of the last inputs
        0x179FD8, // padLatest: buttons: current state
        0x27DE90, // aptJump: APT DoApplicationJump (soft reset)
        0x27DEEC, // aptJumpCmd: its command word
    };

    // Version 1.0, found by comparing the code of 1.0 and 1.2
    static const CodeAddresses CODE_10 = {
        0x3232D0, // isRare: CoreParam::IsRare, asked before the sparkle animation
        0x548854, // waitVblank: wait routine of the game (waits forever while loading)
        0x401710, // flickerSun: frame function in Ultra Sun, Ultra Moon has it 4 bytes later
        8, // moonWaitShift: Ultra Moon: wait routine this much later
        0x260E48, // udsInit: radio for nearby players: init
        0x260F00, // udsState: radio state pointer
        0x260F08, // udsWifiOff: radio: answer "Wi-Fi off"
        0x179FE8, // padList: buttons: list of the last inputs
        0x179EB8, // padLatest: buttons: current state
        0x27DD70, // aptJump: APT DoApplicationJump (soft reset)
        0x27DDCC, // aptJumpCmd: its command word
    };

    static CodeAddresses g_code = CODE_12;
