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
