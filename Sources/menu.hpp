// Plugin menu (Select). Part of main.cpp, included inside namespace CTRPluginFramework.
    // ---------------------------------------------------------------
    // Menu (Select)
    // ---------------------------------------------------------------
    static bool AskName(std::string &name)
    {
        Keyboard kb(T("Name der Jagd (z. B. das Ziel-Pokémon):", "Name of the hunt (e.g. the target Pokémon):"));
        if (kb.Open(name, name) < 0 || name.empty())
            return false;
        size_t len = std::min(name.size(), (size_t)40);
        while (len < name.size() && (name[len] & 0xC0) == 0x80) // do not cut a UTF-8 character in half
            len--;
        name.resize(len);
        for (char &c : name)
            if (c == '\t')
                c = ' ';
        return true;
    }

    static void NewHunt(MenuEntry *entry)
    {
        Hunt h;
        h.name = g_lastSpecies ? SpeciesName(g_lastSpecies) : "";
        for (;;)
        {
            if (!AskName(h.name))
                return;
            h.target = FindSpecies(h.name);
            if (h.target)
                break;
            Keyboard kb("\"" + h.name + T("\" ist kein Pokémon, das ich kenne.\nOhne Ziel zählt jedes Pokémon.", "\" is not a Pokémon I know.\nWithout a target, every Pokémon counts."));
            kb.Populate(std::vector<std::string>{T("Namen ändern", "Change the name"), T("Trotzdem anlegen", "Create it anyway")});
            if (kb.Open() == 1)
                break;
        }
        Keyboard typeKb(T("Was für eine Jagd?", "What kind of hunt?"));
        typeKb.Populate(TypeNames());
        int type = typeKb.Open();
        if (type < 0)
            return;
        h.type = type;
        h.charm = g_charm;
        g_hunts.push_back(h);
        Activate(g_hunts.size() - 1);
        Save();
        OSD::Notify(T("Neue Jagd: ", "New hunt: ") + h.name + (h.target ? T(" (Ziel erkannt)", " (target recognized)") : T(" (kein Ziel, alles zaehlt)", " (no target, everything counts)")));
    }

    static void SwitchHunt(MenuEntry *entry)
    {
        std::vector<std::string> names;
        for (const Hunt &h : g_hunts)
            names.push_back(Utils::Format("%s  (%lu)%s", h.name.c_str(), (unsigned long)Shown(h), (&h == Active() ? g_veil.View(h) : h).shinyAt ? "  *Shiny*" : ""));
        names.push_back(T("+ Neue Jagd", "+ New hunt"));
        Keyboard kb(T("Welche Jagd?", "Which hunt?"));
        kb.Populate(names);
        int r = kb.Open();
        if (r == (int)g_hunts.size())
            NewHunt(entry);
        else if (r >= 0)
        {
            Activate(r);
            Save();
        }
    }

    static void ShowFinds(MenuEntry *entry)
    {
        std::vector<std::vector<std::string>> finds;
        for (const std::string &line : Split(ReadText(FIND_FILE), '\n'))
        {
            std::vector<std::string> p = Split(line, '\t');
            if (p.size() < 2)
                continue;
            if (u16 s = FindSpecies(p[1])) // may be saved in the other language
                p[1] = SpeciesName(s);
            finds.insert(finds.begin(), p);
        }
        if (g_veil.on && !g_findLost && !finds.empty()) // the newest one is not revealed yet
            finds.erase(finds.begin());
        if (finds.empty())
        {
            MessageBox(T("Noch keine Shinys im Archiv.", "No shinies in the archive yet."))();
            return;
        }
        std::vector<std::string> names;
        for (const auto &p : finds)
            names.push_back(p[1] + (p.size() >= 7 ? T("  nach ", "  after ") + p[4] : ""));
        Keyboard kb(Utils::Format(T("Deine Shinys (%d), neueste zuerst:", "Your shinies (%d), newest first:"), (int)finds.size()));
        kb.Populate(names);
        int r;
        while ((r = kb.Open()) >= 0)
        {
            const auto &p = finds[r];
            std::string text = p[0] + "\n\n";
            if (p.size() >= 7)
            {
                u32 sec = strtoul(p[6].c_str(), nullptr, 10);
                text += T("Jagd: ", "Hunt: ") + p[2] + T("\nBegegnungen: ", "\nEncounters: ") + p[4] + T(" in Phase ", " in phase ") + p[5] + T("\nInsgesamt: ", "\nTotal: ") + p[3];
                if (sec >= 60)
                    text += Utils::Format(T("\nJagdzeit: %lu:%02lu Std.", "\nHunting time: %lu:%02lu h"), (unsigned long)(sec / 3600), (unsigned long)(sec / 60 % 60));
            }
            else
                text += T("Keine Jagd hat mitgezählt.", "No hunt counted this one.");
            MessageBox("Shiny " + p[1], text)();
        }
    }

    static void SetTarget(Hunt &h, u16 target)
    {
        if (target && target != h.target && h.count)
            SetHits(h, MessageBox(Utils::Format(T("Waren die bisherigen %lu Begegnungen schon %s?", "Were the %lu encounters so far already %s?"), (unsigned long)h.count,
                    SpeciesName(target)), DialogType::DialogYesNo)() ? h.count : 0);
        else if (!target)
            SetHits(h, h.count);
        h.target = target;
        Save();
        OSD::Notify(target ? std::string(T("Ziel: ", "Target: ")) + SpeciesName(target) : T("Kein Ziel, alles zaehlt", "No target, everything counts"));
    }

    static void RenameHunt(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        std::string name = h->name;
        if (!AskName(name))
            return;
        h->name = name;
        Save();
        const u16 target = h->target ? 0 : FindSpecies(name);
        if (target && MessageBox(Utils::Format(T("%s auch als Ziel setzen?", "Set %s as the target too?"), SpeciesName(target)), DialogType::DialogYesNo)())
            SetTarget(*h, target);
    }

    static void ChangeType(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        Keyboard kb(T("Art der Jagd \"", "Kind of hunt \"") + h->name + "\":");
        kb.Populate(TypeNames());
        int type = kb.Open();
        if (type < 0)
            return;
        h->type = type;
        Save();
    }

    static void ChooseTarget(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        const u16 guess = h->target ? h->target : g_lastSpecies;
        std::string name = guess ? SpeciesName(guess) : "";
        Keyboard kb(T("Ziel-Pokémon (leer = jedes zählt):", "Target Pokémon (empty = every one counts):"));
        kb.CanAbort(true);
        if (kb.Open(name, name) < 0)
            return;
        u16 target = FindSpecies(name);
        if (!target && !name.empty())
        {
            MessageBox("\"" + name + T("\" kenne ich nicht. Bitte den deutschen oder englischen Namen eingeben.", "\" is unknown. Please enter the English or German name."))();
            return;
        }
        SetTarget(*h, target);
    }

    static void SetCount(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        u32 value = Shown(*h);
        Keyboard kb(T("Neuer Zählerstand:", "New count:"));
        kb.IsHexadecimal(false);
        if (kb.Open(value, value) < 0)
            return;
        hunt::SetCount(*h, value);
        Save();
    }

    static void ResetShiny(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        if (MessageBox(T("Shiny-Fund dieser Jagd zurücksetzen? Das Archiv bleibt.", "Clear the shiny found in this hunt? The archive is kept."), DialogType::DialogYesNo)())
        {
            h->shinyAt = 0;
            h->shinySpecies = 0;
            g_veil.on = false;
            Save();
        }
    }

    static void DeleteHunt(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        if (!MessageBox(T("Jagd \"", "Delete hunt \"") + h->name + T("\" wirklich löschen?", "\"?"), DialogType::DialogYesNo)())
            return;
        g_hunts.erase(g_hunts.begin() + g_active);
        Activate(g_hunts.empty() ? -1 : 0);
        Save();
    }

    static void ChooseCorner(MenuEntry *entry)
    {
        Keyboard kb(T("Wo soll die Anzeige stehen?", "Where should the counter be?"));
        kb.Populate({T("Oben links", "Top left"), T("Oben rechts", "Top right"), T("Unten links", "Bottom left"), T("Unten rechts", "Bottom right")});
        int r = kb.Open();
        if (r >= 0)
        {
            g_corner = r;
            if (g_overlayMode == 0)
                g_overlayMode = 1;
            Save();
        }
    }

    static void SetPcAddress(MenuEntry *entry)
    {
        u8 pc[4] = {192, 168, 178, 0}; // common in Germany (FRITZ!Box)
        if (g_pc[0])
            memcpy(pc, g_pc, sizeof(pc));
        for (int i = 0; i < 4; i++)
        {
            Keyboard kb(Utils::Format(T("PC-Adresse %u.%u.%u.%u\n\nZahl %d von 4 (zeigt das Programm am PC an).\nNur nötig, wenn automatisch nichts ankommt. 0 = automatisch.",
                                        "PC address %u.%u.%u.%u\n\nNumber %d of 4 (shown by the program on the PC).\nOnly needed if nothing arrives automatically. 0 = automatic."),
                                      pc[0], pc[1], pc[2], pc[3], i + 1));
            kb.IsHexadecimal(false);
            if (kb.Open(pc[i], pc[i]) < 0)
                return;
            if (i == 0 && pc[0] == 0)
                break;
        }
        if (pc[0] == 0)
            memset(pc, 0, sizeof(pc));
        memcpy(g_pc, pc, sizeof(g_pc));
        g_obsKnown = g_obsFailed = g_obsSent = false; // report again for a new address
        if (g_sock >= 0) // the next send uses the new setting, a new socket looks up the broadcast address
        {
            close(g_sock);
            g_sock = -1;
        }
        Save();
        OSD::Notify(pc[0] ? Utils::Format("OBS: PC %u.%u.%u.%u", pc[0], pc[1], pc[2], pc[3])
                          : std::string(T("OBS: automatisch (ganzes Heimnetz)", "OBS: automatic (whole home network)")));
    }

    static void SwitchLanguage(MenuEntry *entry)
    {
        ui::g_english = !ui::g_english;
        Save();
        MessageBox(T("Deutsch. Das Menü wechselt beim nächsten Spielstart.", "English. The menu changes at the next game start."))();
    }


    static void ShowHelp(MenuEntry *entry)
    {
        const bool moon = Process::GetTitleID() == 0x00040000001B5100;
        const std::string game = std::string(moon ? T("Ultramond", "Ultra Moon") : T("Ultrasonne", "Ultra Sun")) + " "
            + (g_gameVersion == 12 ? "1.2" : g_gameVersion == 10 ? "1.0" : T("(Version unbekannt)", "(unknown version)"));
        MessageBox("Irokira", T("Spiel: ", "Game: ") + game + "\n\n" + T(
            "Zählt Begegnungen automatisch (wild, SOS, Soft-Reset).\n"
            "Eier (Masuda) und Geschenk-Pokémon: von Hand mit L + Rechts.\n\n"
            "L + Start  : Tasten-Panel\n"
            "L + Runter : flache Leiste / große Zahl / aus\n"
            "L + Hoch   : Zählen pausieren/fortsetzen\n"
            "L + Rechts : +1 von Hand\n"
            "L + Links  : -1 von Hand\n\n"
            "Jedes Shiny beginnt eine neue Phase und kommt ins Archiv.\n"
            "Gespeichert in /luma/plugins/Irokira/hunts.ini",
            "Counts encounters automatically (wild, SOS, soft reset).\n"
            "Eggs (Masuda) and gift Pokémon: by hand with L + Right.\n\n"
            "L + Start : button panel\n"
            "L + Down  : flat bar / big number / off\n"
            "L + Up    : pause/resume counting\n"
            "L + Right : +1 by hand\n"
            "L + Left  : -1 by hand\n\n"
            "Every shiny starts a new phase and goes to the archive.\n"
            "Saved in /luma/plugins/Irokira/hunts.ini"))();
    }
