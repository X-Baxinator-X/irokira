// Draws the counter and the button panel. Only needs Screen, Color and OSD, so
// that test_ui.cpp can create the images on the PC.
#pragma once

namespace ui
{
    static bool g_english = false;
    static const char *T(const char *de, const char *en) { return g_english ? en : de; }

    static const Color BG(16, 16, 20), BOX(26, 26, 32), LINE(58, 58, 68), KEY(36, 36, 43),
                       TEXT(236, 236, 242), DIM(176, 176, 190), RED(192, 44, 56), GOLD(255, 211, 77);

    // Digits 5 x 7, one byte per row, followed by '+' and '-'
    static const u8 GLYPHS[12][7] = {
        {14, 17, 17, 17, 17, 17, 14}, {4, 12, 4, 4, 4, 4, 14},  {14, 17, 1, 2, 4, 8, 31},
        {31, 2, 4, 2, 1, 17, 14},     {2, 6, 10, 18, 31, 2, 2}, {31, 16, 30, 1, 1, 17, 14},
        {6, 8, 16, 30, 17, 17, 14},   {31, 1, 2, 4, 8, 8, 8},   {14, 17, 17, 14, 17, 17, 14},
        {14, 17, 17, 15, 1, 2, 12},   {0, 4, 4, 31, 4, 4, 0},   {0, 0, 0, 31, 0, 0, 0}
    };

    static u32 BigWidth(const std::string &s, u32 scale) { return s.size() * 6 * scale - scale; }

    static void Big(const Screen &scr, const std::string &s, u32 x, u32 y, u32 scale, const Color &c)
    {
        for (char ch : s)
        {
            const u8 *g = GLYPHS[ch == '+' ? 10 : ch == '-' ? 11 : ch - '0'];
            for (u32 row = 0; row < 7; row++)
                for (u32 col = 0; col < 5; col++)
                    if (g[row] & (16 >> col))
                        scr.DrawRect(x + col * scale, y + row * scale, scale, scale, c);
            x += 6 * scale;
        }
    }

    // At the top of the game. Small font, because the system font may flicker every frame
    static void Counter(const Screen &scr, int corner, const std::string &name, u32 count,
                        const std::string &sub, const std::string &sub2, double expected, const Color &color)
    {
        std::string n = std::to_string(count);
        u32 text = std::max(std::max(name.size(), sub.size()), sub2.size()) * 6;
        u32 w = std::max(std::max(text, BigWidth(n, 4)) + 14, (u32)118), h = sub2.empty() ? 70 : 82;
        u32 x = (corner & 1) ? 400 - 6 - w : 6;
        u32 y = (corner & 2) ? 240 - 6 - h : 6;
        scr.DrawRect(x, y, w, h, BG);
        scr.DrawRect(x, y, w, h, LINE, false);
        scr.Draw(name, x + 7, y + 6, TEXT, BG);
        Big(scr, n, x + 7, y + 19, 4, color);
        scr.Draw(sub, x + 7, y + 50, DIM, BG);
        if (!sub2.empty())
            scr.Draw(sub2, x + 7, y + 62, DIM, BG);
        y += h - 70;
        scr.DrawRect(x + 7, y + 63, w - 14, 3, LINE);
        u32 bar = (u32)((w - 14) * expected);
        if (bar)
            scr.DrawRect(x + 7, y + 63, bar, 3, TEXT);
    }

    enum Button { MINUS, PLUS, PAUSE, HUNTS, OPTIONS, BACK, NONE };

    static const struct { u32 x, y, w, h; } KEYS[NONE] = {
        {8, 121, 68, 60}, {82, 121, 136, 60}, {224, 121, 88, 60},
        {8, 188, 97, 44}, {111, 188, 97, 44}, {214, 188, 98, 44}
    };

    static int Hit(u32 x, u32 y)
    {
        for (int i = 0; i < NONE; i++)
            if (x >= KEYS[i].x && x < KEYS[i].x + KEYS[i].w && y >= KEYS[i].y && y < KEYS[i].y + KEYS[i].h)
                return i;
        return NONE;
    }

    static u32 SysWidth(const std::string &s) { return (u32)OSD::GetTextWidth(true, s); }

    static void Panel(const Screen &scr, const std::string &name, u32 count, const std::string &odds,
                      const std::string &expected, const std::string &pace, const std::string &time,
                      const std::string &progress, bool paused, int pressed)
    {
        const std::string labels[NONE] = {"-1", "+1", paused ? T("Weiter", "Resume") : "Pause", T("Jagden", "Hunts"),
                                             T("Optionen", "Options"), T("Zurück", "Back")};
        const std::string status = paused ? T("Pause", "Paused") : T("Zählt", "Counting");
        scr.DrawRect(0, 0, 320, 240, BG);
        scr.DrawSysfont(name, 8, 10, TEXT);
        // a long name must not run into the status
        u32 sx = 312 - SysWidth(status);
        scr.DrawRect(sx - 6, 8, 320 - sx + 6, 22, BG);
        scr.DrawSysfont(status, sx, 10, DIM);

        std::string n = std::to_string(count);
        scr.DrawRect(8, 35, 304, 79, BOX);
        scr.DrawRect(8, 35, 304, 79, LINE, false);
        u32 scale = n.size() > 4 ? 4 : 6;
        Big(scr, n, 19, 35 + ((progress.empty() ? 79 : 60) - 7 * scale) / 2, scale, paused ? DIM : Color::White);
        scr.DrawSysfont(progress, 19, 93, DIM);
        // without a pace the two lines move to the middle
        u32 y = pace.empty() ? 56 : 38;
        for (const std::string *t : {&odds, &expected, &pace, &time})
        {
            scr.DrawSysfont(*t, 301 - SysWidth(*t), y, t == &odds ? TEXT : DIM);
            y += pace.empty() ? 20 : 18;
        }

        for (int i = 0; i < NONE; i++)
        {
            u32 x = KEYS[i].x, y = KEYS[i].y, w = KEYS[i].w, h = KEYS[i].h;
            scr.DrawRect(x, y, w, h, i == pressed ? DIM : i == PLUS ? RED : KEY);
            scr.DrawRect(x, y, w, h, i == PLUS ? Color(232, 96, 106) : LINE, false);
            const Color c = i == pressed ? BG : TEXT;
            if (i == MINUS || i == PLUS)
            {
                u32 s = i == PLUS ? 4 : 3;
                Big(scr, labels[i], x + (w - BigWidth(labels[i], s)) / 2, y + (h - 7 * s) / 2, s, c);
            }
            else
                scr.DrawSysfont(labels[i], x + (w - SysWidth(labels[i])) / 2, y + (h - 16) / 2, c);
        }
    }
}
