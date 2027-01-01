// Counter on the top screen and button panel on the touch screen. Part of main.cpp, included inside namespace CTRPluginFramework.
    static void SwitchHunt(MenuEntry *entry);

    static std::string OddsText(const Hunt &h)
    {
        return Utils::Format("1/%d", (int)(1.0 / ShinyChance(h, g_chain.length) + 0.5));
    }

    static std::string PercentText(const Hunt &h)
    {
        std::string s = Utils::Format("%.1f", (1.0 - h.miss) * 100.0);
        if (ui::g_english)
            return s + "%";
        s[s.size() - 2] = ',';
        return s + " %";
    }

    static std::string PaceText(const Hunt &h)
    {
        return Pace(h) ? Utils::Format(T("%lu/Std.", "%lu/h"), (unsigned long)Pace(h)) : "";
    }

    static std::string TimeText(const Hunt &h)
    {
        return Pace(h) ? Utils::Format(T("%lu:%02lu Std.", "%lu:%02lu h"), (unsigned long)(h.seconds / 3600), (unsigned long)(h.seconds / 60 % 60)) : "";
    }

    // Only what differs from the big number
    static std::string ProgressText(const Hunt &h)
    {
        std::string s;
        if (h.target && h.hits != h.count)
            s = Utils::Format(T("Alle %lu", "All %lu"), (unsigned long)h.count);
        if (h.phase > 1)
            s += (s.empty() ? "" : "  ") + Utils::Format("Phase %lu: %lu", (unsigned long)h.phase, (unsigned long)(h.count - h.phaseStart));
        return s;
    }

    // Button panel on the touch screen, the game is paused meanwhile
    static void OpenPanel(void)
    {
        int  action = ui::NONE;
        bool wasDown = true;    // react only after the first release
        int  drawn = -1;        // pressed button drawn last

        Process::Pause(false);
        while (action != ui::HUNTS && action != ui::OPTIONS && action != ui::BACK)
        {
            Controller::Update();
            bool down = Touch::IsDown();
            UIntVector pos = Touch::GetPosition();
            int pressed = down ? ui::Hit(pos.x, pos.y) : (int)ui::NONE;
            action = down && !wasDown ? pressed : (int)ui::NONE;
            wasDown = down;
            if (Controller::IsKeyPressed(Key::B))
                action = ui::BACK;

            Hunt *h = Active();
            if (action == ui::PAUSE)
                SetPaused(!g_paused);
            else if (h && (action == ui::PLUS || action == ui::MINUS))
                CountByHand(*h, action == ui::PLUS);

            // draw only on changes; every action also changes the pressed button
            if (pressed != drawn)
            {
                const Hunt v = h ? g_veil.View(*h) : Hunt();
                ui::Panel(OSD::GetBottomScreen(), h ? v.name : T("Keine Jagd", "No hunt"), Shown(v),
                          h ? OddsText(v) : "", h ? PercentText(v) + T(" erwartet", " by now") : "",
                          h ? PaceText(v) : "", h ? TimeText(v) : "", h ? ProgressText(v) : "", g_paused, pressed);
                OSD::SwapBuffers();
                drawn = pressed;
            }
            Sleep(Milliseconds(16));
        }
        // Wait for the release and another 100 ms: the game also reads the last
        // 8 inputs, otherwise the tap ends up there
        for (int up = 0; up < 6; up++)
        {
            Sleep(Milliseconds(16));
            Controller::Update();
            if (Touch::IsDown() || Controller::IsKeyDown(Key::B))
                up = -1;
        }
        Process::Play();

        if (action == ui::HUNTS)
        {
            // Stay paused from the list to the keyboard. Otherwise the game only runs for a
            // moment in between, and the screens flicker between the two windows
            Process::Pause(false);
            SwitchHunt(nullptr);
            Process::Play();
        }
        else if (action == ui::OPTIONS)
            PluginMenu::ForceOpen();
    }

    // ---------------------------------------------------------------
    // Counter on the top screen
    // ---------------------------------------------------------------
    static std::string StatusLine(const Hunt &h)
    {
        std::string s = h.name + Utils::Format("  %lu", (unsigned long)Shown(h));
        if (h.type == TYPE_SOS)
            s += Utils::Format(T("  K%u", "  C%u"), (unsigned)g_chain.length);
        s += "  " + OddsText(h);
        if (!ProgressText(h).empty())
            s += "  " + ProgressText(h);
        if (g_paused)
            s += "  ||";
        return s;
    }

    static std::string ShinyLine(const Hunt &h)
    {
        return Utils::Format(T("Shiny %s\nbei %lu", "Shiny %s\nat %lu"), SpeciesName(h.shinySpecies), (unsigned long)h.shinyAt);
    }

    static bool DrawOverlay(const Screen &screen)
    {
        // without the update the trainer ID is elsewhere, so do not wait for a save
        if (!screen.IsTop || (g_rightVersion && !g_ingame) || !g_counter->IsActivated() || g_overlayMode == 0)
            return false;

        const Hunt *h = Active();
        const Hunt view = h ? g_veil.View(*h) : Hunt();
        if (h)
            h = &view;
        std::vector<std::string> lines;

        if (!g_rightVersion)
            lines.push_back(T("Irokira: Spielversion unbekannt (1.0 oder 1.2 nötig)", "Irokira: unknown game version (needs 1.0 or 1.2)"));
        else if (!g_memOk)
            lines.push_back(T("Irokira: Speicher nicht lesbar", "Irokira: memory not readable"));
        else if (g_saveLocked)
            lines.push_back(T("Irokira: hunts.ini nicht lesbar, Spiel neu starten", "Irokira: cannot read hunts.ini, restart the game"));
        else if (!h)
            lines.push_back(T("Irokira: keine Jagd (L + Start)", "Irokira: no hunt (L + Start)"));
        else
        {
            const Color &color = h->shinyAt ? ui::GOLD : Color::White;
            const std::string chain = h->type == TYPE_SOS ? Utils::Format(T("Kette %u", "Chain %u"), (unsigned)g_chain.length) : "";
            const std::string odds = g_paused ? T("Pause", "Paused") : OddsText(*h);
            if (g_overlayMode == 2)
                ui::Counter(screen, g_corner, Ascii(h->name), Shown(*h), g_paused || chain.empty() ? odds : chain + "  " + odds,
                            ProgressText(*h), 1.0 - h->miss, color);
            else
                ui::Strip(screen, g_corner, chain.empty() ? Ascii(h->name) : chain, Shown(*h), odds,
                          h->shinyAt ? Ascii(ShinyLine(*h)) : ProgressText(*h), 1.0 - h->miss, h->shinyAt != 0);
            return true;
        }

        // Linux font: 6 x 10 pixels per character
        const u32 cw = 6, lh = 10, pad = 2, margin = 3;
        u32 maxLen = 0;
        for (std::string &l : lines)
        {
            if (l.size() > 65) // no more fits on the screen
                l.resize(65);
            if (l.size() > maxLen)
                maxLen = l.size();
        }
        u32 w = maxLen * cw + pad * 2;
        u32 hgt = lines.size() * lh + pad * 2;

        u32 x = (g_corner & 1) ? 400 - margin - w : margin;
        u32 y = (g_corner & 2) ? 240 - margin - hgt : margin;

        const Color bg(16, 16, 20);
        const Color fg = Color(170, 170, 180);
        screen.DrawRect(x, y, w, hgt, bg);
        for (size_t i = 0; i < lines.size(); i++)
            screen.Draw(lines[i], x + pad, y + pad + i * lh, fg, bg);
        return true;
    }
