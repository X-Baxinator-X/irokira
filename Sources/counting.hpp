// Detects encounters in battle and counts them. Part of main.cpp, included inside namespace CTRPluginFramework.
    // ---------------------------------------------------------------
    // Detect encounters
    // ---------------------------------------------------------------
    static bool Seen(u32 ec)
    {
        for (u32 s : g_seen)
            if (s == ec)
                return true;
        return false;
    }

    static void Remember(u32 ec)
    {
        g_seen[g_seenPos] = ec;
        g_seenPos = (g_seenPos + 1) % 16;
    }

    // By hand: +1 counts as the target, -1 takes back the last encounter
    static void CountByHand(Hunt &h, bool up)
    {
        if (up)
            CountUp(h, g_lastChain = g_chain.length, true, Now());
        else
            CountDown(h, g_lastChain, g_lastHit);
        g_lastHit = true;
        Save();
    }

    static void OnEncounter(const pk7::Info &info)
    {
        g_lastSpecies = info.species;
        Hunt *h = Active();
        if (!h || g_paused || !AutoCount(*h, info.species))
        {
            if (info.shiny)
            {
                g_findLost |= !Archive(FindLine(DateText(Now()), SpeciesName(info.species), nullptr));
                g_veil.Hide(h ? *h : Hunt());
                Log("shiny hidden");
            }
            return;
        }

        g_lastHit = IsTarget(*h, info.species);
        CountUp(*h, g_lastChain = g_chain.length, g_lastHit, Now());

        if (info.shiny)
        {
            g_findLost |= !Archive(FindLine(DateText(Now()), SpeciesName(info.species), h));
            g_veil.Hide(*h);
            Log("shiny hidden");
            FoundShiny(*h, info.species);
        }
        Save();
    }
    static void ScanBattle(void)
    {
        u8 chain = 0;
        Process::Read8(ADDR_SOS_CHAIN, chain);
        const bool inBattle = InBattle();
        g_chain.Update(inBattle, chain);
        const bool hidden = g_veil.on, sparkle = g_sparkle;
        g_sparkle = false;
        g_veil.Update(inBattle);
        if (sparkle)
            g_veil.on = false;
        if (hidden && !g_veil.on)
            Log(sparkle ? "shiny shown: animation" : "shiny shown: battle over");
        if (g_findLost && !g_veil.on)
        {
            g_findLost = false;
            SaveFailed();
        }

        u8 buf[pk7::STORED_SIZE];
        static u32 last[WILD_SLOTS + 1]; // old Pokemon stay in memory
        for (u32 slot = 0; slot <= WILD_SLOTS; slot++) // the last slot is the SOS helper
        {
            memcpy(buf, (const void *)(slot < WILD_SLOTS ? ADDR_WILD + slot * WILD_STRIDE : ADDR_SOS_HELPER), sizeof(buf));
            pk7::Info info;
            if (!pk7::Parse(buf, info))
                continue;
            if (info.ec == last[slot])
                continue;
            last[slot] = info.ec;
            if (Seen(info.ec))
                continue;
            Remember(info.ec);
            // Wild Pokemon carry the player's trainer ID, those of trainers do not
            u32 own = 0;
            Process::Read32(ADDR_TRAINER_ID, own);
            static int logged = 0;
            if (logged < 20)
            {
                logged++;
                Log(Utils::Format("battle: slot %u, species %u, %s", (unsigned)slot, (unsigned)info.species,
                                  info.id == own ? "wild" : "trainer"));
            }
            if (info.id != own)
                continue;
            if (slot == 0) // a new battle, so the last one is over
                g_veil.on = false;
            g_chain.Encounter(slot == WILD_SLOTS, chain);
            OnEncounter(info);
        }
    }
