// hunts.txt and finds.txt on the SD card. Part of main.cpp, included inside namespace CTRPluginFramework.

    // ---------------------------------------------------------------
    // Save / load (text file, one hunt per line)
    // active=<n>
    // Hunts: see ToLine in hunt.hpp
    // ---------------------------------------------------------------
    // "end" in the last line shows that the file was written completely
    static bool WriteHunts(const char *path)
    {
        File f;
        if (File::Open(f, path, File::RWC | File::TRUNCATE) != 0)
            return false;

        char line[160];
        snprintf(line, sizeof(line), "active=%d", g_active);
        bool ok = f.WriteLine(line) == 0;
        snprintf(line, sizeof(line), "display=%d", g_overlayMode);
        ok &= f.WriteLine(line) == 0;
        snprintf(line, sizeof(line), "corner=%d", g_corner);
        ok &= f.WriteLine(line) == 0;
        ok &= f.WriteLine(ui::g_english ? "language=en" : "language=de") == 0;
        snprintf(line, sizeof(line), "obs=%d", !g_obsWanted ? 0 : g_obsKnown ? 2 : 1);
        ok &= f.WriteLine(line) == 0;
        snprintf(line, sizeof(line), "pc=%u.%u.%u.%u", g_pc[0], g_pc[1], g_pc[2], g_pc[3]);
        ok &= f.WriteLine(line) == 0;
        for (const Hunt &h : g_hunts)
            ok &= f.WriteLine(ToLine(h)) == 0;
        ok &= f.WriteLine("end") == 0;
        ok &= f.Flush() == 0;
        f.Close();
        return ok;
    }

    // Reports a failure at every save, so about once per encounter: until it works again,
    // the counts are lost when the game ends
    static void SaveFailed(void)
    {
        Log("saving failed");
        OSD::Notify(T("Irokira: Speichern fehlgeschlagen! SD-Karte gesperrt oder voll?", "Irokira: saving failed! SD card locked or full?"), Color::Red);
    }

    // First the copy, then the original: one of them is always complete. Deleting or
    // renaming is no option, the plugin watcher of Nexus3DS would ask every time
    static void Save(void)
    {
        if (g_saveLocked)
            return;
        Directory dir;
        Directory::Open(dir, SAVE_DIR, true);
        dir.Close();
        if (!WriteHunts(SAVE_TMP) || !WriteHunts(SAVE_FILE))
            SaveFailed();
    }

    static std::string ReadText(const char *path)
    {
        File f;
        if (File::Open(f, path, File::READ) != 0)
            return "";
        u64 size = f.GetSize();
        std::string text(size > 64 * 1024 ? 0 : size, '\0');
        if (!text.empty() && f.Read(&text[0], size) != 0)
            text.clear();
        f.Close();
        return text;
    }

    // All shinies seen, append only
    static bool Archive(const std::string &line)
    {
        File f;
        if (File::Open(f, FIND_FILE, File::RWC | File::APPEND) != 0)
            return false;
        bool ok = f.WriteLine(line) == 0;
        ok &= f.Flush() == 0;
        f.Close();
        return ok;
    }

    static bool IsComplete(const std::string &text)
    {
        return text.size() >= 4 && text.compare(text.size() - 4, 4, "end\n") == 0;
    }

    static void Load(void)
    {
        g_hunts.clear();
        g_active = -1;

        std::string text = ReadText(SAVE_FILE);
        if (!IsComplete(text))
        {
            std::string copy = ReadText(SAVE_TMP);
            if (IsComplete(copy) || text.empty())
                text = copy;
        }

        g_saveLocked = text.empty() && File::Exists(SAVE_FILE) == 1;
        if (g_saveLocked)
            Log("cannot read hunts.txt, will not overwrite it");

        size_t pos = 0;
        while (pos < text.size())
        {
            size_t end = text.find('\n', pos);
            if (end == std::string::npos)
                end = text.size();
            std::string line = text.substr(pos, end - pos);
            pos = end + 1;
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            if (line.empty())
                continue;

            if (line.compare(0, 7, "active=") == 0)
            {
                g_active = atoi(line.c_str() + 7);
                continue;
            }
            if (line.compare(0, 8, "display=") == 0)
            {
                g_overlayMode = atoi(line.c_str() + 8) % 3;
                continue;
            }
            unsigned pc[4];
            if (sscanf(line.c_str(), "pc=%u.%u.%u.%u", &pc[0], &pc[1], &pc[2], &pc[3]) == 4)
            {
                for (int i = 0; i < 4; i++)
                    g_pc[i] = (u8)pc[i];
                continue;
            }
            if (line.compare(0, 4, "obs=") == 0)
            {
                g_obsWanted = line[4] == '1' || line[4] == '2';
                g_obsKnown = line[4] == '2';
                continue;
            }
            if (line.compare(0, 9, "language=") == 0)
            {
                ui::g_english = line.compare(9, 2, "en") == 0;
                continue;
            }
            if (line.compare(0, 7, "corner=") == 0)
            {
                g_corner = atoi(line.c_str() + 7) & 3;
                continue;
            }

            Hunt h;
            if (FromLine(line, h, 808))
                g_hunts.push_back(h);
        }
        if (g_active >= (int)g_hunts.size())
            g_active = g_hunts.empty() ? -1 : 0;
    }
