// Draws the counter and the button panel. Only needs Screen, Color and OSD, so
// that test_ui.cpp can create the images on the PC.
#pragma once
#include <string>
#include <vector>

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

    // In an SOS battle the first opponent's name starts at pixel 136, so 20 characters
    // fit next to it at the top left. Breaks only at the double spaces
    // between the values, or at \n, which becomes a single space if there is no break
    static std::vector<std::string> Wrap(const std::string &s)
    {
        std::vector<std::string> rows;
        for (size_t start = 0; start < s.size();)
        {
            const size_t end = std::min(std::min(s.find("  ", start), s.find('\n', start)), s.size());
            const std::string gap = start && s[start - 1] == '\n' ? " " : "  ";
            const std::string part = s.substr(start, end - start);
            if (!rows.empty() && rows.back().size() + gap.size() + part.size() <= 20)
                rows.back() += gap + part;
            else
                rows.push_back(part);
            start = end + (s[end] == '\n' ? 1 : 2);
        }
        return rows;
    }

    // Flat bar at the edge, about as high as the game's health bars. Extra rows only if needed.
    // The console's screen is small: digits as large as fit next to the first opponent
    static void Strip(const Screen &scr, int corner, const std::string &title, u32 count, const std::string &sub,
                      const std::string &extra, double expected, bool shiny)
    {
        const std::string n = std::to_string(count);
        const std::vector<std::string> rows = Wrap(extra);
        const u32 text = std::max(title.size(), sub.size()) * 6;
        const u32 scale = 9 + BigWidth(n, 3) + 6 + text <= 134 ? 3 : 2;
        const u32 tx = 9 + BigWidth(n, scale) + 6;
        u32 w = std::max((u32)128, tx + (u32)sub.size() * 6 + 2), h = 27 + rows.size() * 11;
        if (tx + text + 2 <= 136)
            w = std::max(w, tx + text + 2);
        for (const std::string &r : rows)
            w = std::max(w, 9 + (u32)r.size() * 6 + 3);
        const bool right = corner & 1;
        const u32 x = right ? 400 - w : 0, y = (corner & 2) ? 240 - 4 - h : 4;
        scr.DrawRect(x, y, w, h, BG);
        scr.DrawRect(right ? 397 : 0, y, 3, h, shiny ? GOLD : RED);
        const u32 left = right ? x : x + 3; // without the colored edge
        Big(scr, n, left + 6, y + 2 + (21 - 7 * scale) / 2, scale, shiny ? GOLD : Color::White);
        scr.Draw(title.substr(0, (w - tx - 2) / 6), left - 3 + tx, y + 2, TEXT, BG);
        scr.Draw(sub, left - 3 + tx, y + 13, TEXT, BG);
        for (size_t i = 0; i < rows.size(); i++)
            scr.Draw(rows[i], left + 6, y + 25 + i * 11, TEXT, BG);
        scr.DrawRect(left, y + h - 2, w - 3, 2, LINE);
        const u32 bar = (u32)((w - 3) * expected);
        if (bar)
            scr.DrawRect(left, y + h - 2, bar, 2, TEXT);
    }

    // At the top of the game. Small font, because the system font may flicker every frame
    static void Counter(const Screen &scr, int corner, const std::string &fullName, u32 count,
                        const std::string &sub, const std::string &sub2, double expected, const Color &color)
    {
        std::string n = std::to_string(count);
        const std::string name = fullName.substr(0, 19); // fits next to the first opponent
        const std::vector<std::string> rows = Wrap(sub2);
        u32 text = std::max(name.size(), sub.size()) * 6;
        for (const std::string &r : rows)
            text = std::max(text, (u32)r.size() * 6);
        u32 w = std::max(std::max(text, BigWidth(n, 4)) + 14, (u32)118), h = 70 + rows.size() * 12;
        u32 x = (corner & 1) ? 400 - 6 - w : 6;
        u32 y = (corner & 2) ? 240 - 6 - h : 6;
        scr.DrawRect(x, y, w, h, BG);
        scr.DrawRect(x, y, w, h, LINE, false);
        scr.Draw(name, x + 7, y + 6, TEXT, BG);
        Big(scr, n, x + 7, y + 19, 4, color);
        scr.Draw(sub, x + 7, y + 50, TEXT, BG);
        for (size_t i = 0; i < rows.size(); i++)
            scr.Draw(rows[i], x + 7, y + 62 + i * 12, TEXT, BG);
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
