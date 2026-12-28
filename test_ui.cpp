// Checks the layout on the PC and prints drawing commands for test_ui.py.
// g++ -o /tmp/test_ui test_ui.cpp && /tmp/test_ui | python3 test_ui.py <folder>
#undef NDEBUG
#include <algorithm>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string>
typedef uint32_t u32;
typedef uint8_t u8;
struct Color
{
    int r, g, b;
    Color(int r, int g, int b) : r(r), g(g), b(b) {}
    static const Color White;
};
const Color Color::White(255, 255, 255);
struct Screen
{
    u32 W;
    void DrawRect(u32 x, u32 y, u32 w, u32 h, const Color &c, bool fill = true) const
    {
        assert(w && h && x + w <= W && y + h <= 240); // nothing outside the screen
        printf("R\t%u\t%u\t%u\t%u\t%d,%d,%d\t%d\n", x, y, w, h, c.r, c.g, c.b, fill);
    }
    u32 Draw(const std::string &s, u32 x, u32 y, const Color &c, const Color &) const
    {
        assert(x + s.size() * 6 <= W);
        printf("L\t%u\t%u\t%d,%d,%d\t%s\n", x, y, c.r, c.g, c.b, s.c_str());
        return 0;
    }
    u32 DrawSysfont(const std::string &s, u32 x, u32 y, const Color &c) const
    {
        printf("S\t%u\t%u\t%d,%d,%d\t%s\n", x, y, c.r, c.g, c.b, s.c_str());
        return 0;
    }
};
struct OSD { static float GetTextWidth(bool, const std::string &s) { return s.size() * 7.5f; } }; // estimated
#include "Sources/ui.hpp"

static void TopLeft(const std::string &extra, u32 count)
{
    // the assert in Screen fails if anything lies further right
    ui::Strip(Screen{136}, 0, "Kette 255", count, "1/4096", extra, 0.5, false);
}

int main()
{
    Screen top{400}, bottom{320};
    auto image = [](const char *n, u32 w) { printf("N\t%s\t%u\n", n, w); };
    image("panel", 320);
    ui::Panel(bottom, "Flabébé", 248, "1/1366", "16.6% erwartet", "", "", "", false, ui::NONE);
    image("panel-full", 320);
    ui::Panel(bottom, "Pelipper", 1307, "1/1366", "16.6% erwartet", "62/Std.", "21:04 Std.", "Ziel 380  Phase 2: 57", false, ui::NONE);
    image("panel-paused-pressed", 320);
    ui::Panel(bottom, "Trübsal", 130742, "1/273", "99.9% erwartet", "", "", "", true, ui::PAUSE);
    image("counter", 400);
    ui::Counter(top, 1, "Truebsal", 1307, "Kette 31  1/273  62/Std.", "Ziel 380  Phase 2: 57", 0.78, Color::White);
    ui::g_english = true;
    image("panel-english", 320);
    ui::Panel(bottom, "Virizion", 1307, "1/1366", "16.6% by now", "62/h", "21:04 h", "Target 380  Phase 2: 57", true, ui::NONE);
    // At the top left nothing may reach the first opponent's name (pixel 136)
    image("strip", 400);
    TopLeft("", 38);
    TopLeft("Alle 9999  Phase 12: 9999", 9999);
    TopLeft("Shiny Schillerpin12\nbei 99999", 99999);
    ui::Counter(Screen{136}, 0, std::string(40, 'W'), 9999, "Kette 255  1/4096", "Alle 9999  Phase 12: 9999", 0.5, Color::White);
    assert(ui::Wrap("").empty() && ui::Wrap("Alle 131  Phase 2: 9").size() == 1 && ui::Wrap("Alle 9999  Phase 12: 9999").size() == 2);
    assert(ui::Wrap("Shiny Inkay\nat 38")[0] == "Shiny Inkay at 38" && ui::Wrap("Shiny Iscalar\nbei 1307")[1] == "bei 1307");

    // Edge cases: empty, long name (40 characters), largest number, all corners
    for (int e = 0; e < 4; e++)
    {
        image("edge-case", 400);
        ui::Counter(top, e, std::string(40, 'W'), 4294967295u, "", "Ziel 4294967295  Phase 4294967295: 4294967295", 1.0, ui::GOLD);
        ui::Counter(top, e, "", 0, "1/4096", "", 0.0, ui::GOLD);
        ui::Strip(top, e, std::string(40, 'W'), 4294967295u, "1/4096", "Ziel 4294967295  Phase 4294967295: 4294967295", 1.0, true);
        ui::Strip(top, e, "", 0, "", "", 0.0, true);
    }
    for (int i = 0; i < ui::NONE; i++)
        assert(ui::Hit(ui::KEYS[i].x, ui::KEYS[i].y) == i);
    assert(ui::Hit(79, 130) == ui::NONE && ui::Hit(0, 0) == ui::NONE);
    fputs("ok\n", stderr);
}
