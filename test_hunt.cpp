// g++ -o /tmp/test_hunt test_hunt.cpp && /tmp/test_hunt
#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "Sources/hunt.hpp"
#include "Sources/species_de.hpp"
#include "Sources/species_en.hpp"
using namespace hunt;

static bool Near(double a, double b) { return fabs(a - b) < 1e-9; }

int main()
{
    auto find = [](const char *s) { return FindSpecies(SPECIES_DE, 808, s); };
    assert(find("viridium") == 640 && find("Viridium") == 640 && find("PELIPPER") == 279);
    assert(find("unratuetox") == 568 && find("Unratütox") == 568 && find("flabebe") == 669 && find("Flabébé") == 669);
    assert(find("Nidoran♂") == 32 && find("nidoran") == 29 && find("typ null") == find("Typ:Null") && find("typnull") == 772);
    auto en = [](const char *s) { return FindSpecies(SPECIES_EN, 808, s); };
    assert(en("virizion") == 640 && en("farfetch'd") == 83 && en("mr mime") == 122 && en("Type: Null") == 772 && en("viridium") == 0);
    assert(find("") == 0 && find("Viridiu") == 0 && find("Viridium2") == 0);

    Hunt a;
    assert(FromLine("viridium\t404\t1\t0.98\t385\t640\t2\t640\t404\t2\t385\t0\t0\t0", a, 808));
    assert(a.count == 404 && a.hits == 404 && a.charm && a.shinyAt == 385 && a.type == TYPE_RESET);
    assert(a.target == 640 && a.phase == 2 && a.phaseStart == 385 && Pace(a) == 0);
    assert(FindLine("x", "Viridium", &a) == "x\tViridium\tviridium\t404\t19\t2\t0" && FindLine("x", "Pam-Pam", nullptr) == "x\tPam-Pam");
    assert(DateText(0) == "01.01.1900 00:00" && DateText(3155673599ull) == "31.12.1999 23:59");
    assert(DateText(3160771200ull) == "29.02.2000 00:00" && DateText(4007402640ull) == "27.12.2026 23:24");
    Hunt w, x;
    assert(!FromLine("broken\t1", x, 808) && !FromLine("", x, 808) && !FromLine("old\t1\t0\t1\t0\t0\t0", x, 808));
    assert(FromLine("nan\t1\t0\tnan\t0\t0\t99\t808\t0\t0\t5\t0\t0\t0", x, 808));
    assert(x.miss == 1.0 && x.type == TYPE_WILD && x.target == 0 && x.phase == 1 && x.phaseStart == 0);

    // A soft reset with a target counts only the target, wild and SOS count all, eggs nothing
    assert(AutoCount(a, 640) && !AutoCount(a, 279));
    w.target = 279;
    assert(AutoCount(w, 279) && AutoCount(w, 423) && IsTarget(w, 279) && !IsTarget(w, 423));
    w.type = TYPE_MASUDA;
    assert(!AutoCount(w, 279));

    // Phases and time
    Hunt h;
    h.target = 279;
    double p = 1.0 / 4096.0;
    CountUp(h, 0, true, 1000);
    CountUp(h, 0, false, 1060);
    assert(h.count == 2 && h.hits == 1 && Near(h.miss, 1 - p) && h.seconds == 60 && h.timed == 1);
    FoundShiny(h, 423);
    assert(h.shinyAt == 0 && h.phase == 2 && h.phaseStart == 2);
    CountDown(h, 0, false);
    assert(h.count == 1 && h.hits == 1 && h.phaseStart == 1 && Near(h.miss, 1 - p));
    CountDown(h, 0, true);
    CountDown(h, 0, true); // cannot go below 0
    assert(h.count == 0 && h.hits == 0 && h.timed == 0 && Near(h.miss, 1));

    h = Hunt();
    h.last = 1000;
    CountUp(h, 0, true, 1000 + MAX_GAP);     // just still hunting
    CountUp(h, 0, true, 1001 + 2 * MAX_GAP); // one second too long: break
    CountUp(h, 0, true, 500);                // clock set back
    assert(h.seconds == MAX_GAP && h.timed == 1 && h.last == 500);
    h.seconds = 300; h.timed = 4;
    assert(Pace(h) == 0);
    h.timed = 5;
    assert(Pace(h) == 60);
    FoundShiny(h, 279);
    assert(h.shinyAt == 3 && h.shinySpecies == 279 && h.phase == 2 && h.phaseStart == 3 && h.miss == 1.0);
    CountUp(h, 0, true, 600);
    FoundShiny(h, 280); // without a target every one counts, the latest find wins
    assert(h.shinyAt == 4 && h.shinySpecies == 280 && h.phase == 3);

    // Saving and loading gives the same result, even with the largest numbers
    h.name = "Flabébé rot";
    h.count = h.hits = h.phase = h.seconds = h.timed = h.shinyAt = 4294967295u;
    h.phaseStart = 7; h.target = 807; h.charm = true; h.type = TYPE_SOS; h.last = 4000000000000ull;
    auto load = [](const std::string &block) // what Load() does with one [hunt] block
    {
        Hunt r;
        for (const std::string &line : Split(block, '\n'))
            if (line != "[hunt]")
                SetKey(r, line);
        Check(r, 808);
        return r;
    };
    Hunt b = load(ToBlock(h));
    assert(ToBlock(b) == ToBlock(h) && b.name == h.name && b.last == h.last && b.target == 807 && b.type == TYPE_SOS);

    // Lines of a newer version survive loading and saving, an unknown kind of hunt too
    Hunt n = load("[hunt]\nname=a=b\nmethod=radar\nradar_chain=40\ncount=5\nphase_start=9\nphase=0\nmiss=7\ntarget=9999\n");
    assert(n.name == "a=b" && n.type == TYPE_WILD && n.count == 5 && n.phaseStart == 0 && n.phase == 1);
    assert(n.miss == 1.0 && n.target == 0 && n.game == "usum");
    assert(ToBlock(n).find("\nradar_chain=40\n") != std::string::npos && ToBlock(n).find("\nmethod_unknown=radar\n") != std::string::npos);

    // Taking over the old format: the same values as in hunts.txt
    Hunt o;
    assert(FromLine("pelipper\t6\t1\t0.999267756924\t0\t0\t1\t279\t1\t1\t0\t184\t4\t4007824338", o, 808));
    Hunt o2 = load(ToBlock(o));
    assert(o2.name == "pelipper" && o2.count == 6 && o2.charm && o2.type == TYPE_SOS && o2.target == 279 && o2.hits == 1);
    assert(o2.seconds == 184 && o2.timed == 4 && o2.last == 4007824338ull && Near(o2.miss, 0.999267756924));

    // Big number: with a target, other Pokemon do not count there
    Hunt g;
    g.target = 279;
    for (int i = 0; i < 4; i++)
        CountUp(g, 0, false, 0);
    assert(Shown(g) == 0 && g.count == 4);
    CountUp(g, 0, true, 0);
    assert(Shown(g) == 1);
    SetCount(g, 30);
    assert(Shown(g) == 30 && g.count == 34);
    FoundShiny(g, 279);
    assert(g.shinyAt == 30 && g.phaseStart == 34);
    g.target = 0;
    assert(Shown(g) == 34);

    // Masuda since gen 6: 1/683, with the Shiny Charm 1/512
    Hunt e; e.type = TYPE_MASUDA;
    assert(Rolls(e, 0) == 6);
    e.charm = true;
    assert(Rolls(e, 0) == 8);

    // SOS levels
    Hunt s; s.type = TYPE_SOS;
    assert(Rolls(s, 10) == 1 && Rolls(s, 11) == 5 && Rolls(s, 20) == 5 && Rolls(s, 21) == 9
           && Rolls(s, 30) == 9 && Rolls(s, 31) == 13 && Rolls(s, 255) == 13);

    // SOS chain: garbage before the first helper, follows the game until the battle ends
    SosChain c;
    c.Update(true, 147);
    c.Encounter(false, 147);
    assert(c.length == 0);
    c.Update(true, 147);
    assert(c.length == 0);
    c.Encounter(true, 0);
    assert(c.length == 0);
    c.Update(true, 1);
    assert(c.length == 1);
    c.Encounter(true, 11); // the helper itself is counted with the value from before it
    assert(c.length == 11);
    c.Update(true, 12);
    assert(c.length == 12);
    c.Update(false, 12);
    assert(c.length == 0);
    c.Update(true, 12); // next battle, rest of the last one
    assert(c.length == 0);
    c.Encounter(true, 5);
    c.Encounter(false, 5); // new original without a gap between the battles
    assert(c.length == 0);

    // -1 with the chain of the last encounter restores the probability across a level
    s.count = s.hits = 0;
    CountUp(s, 10, true, 0);
    CountDown(s, 10, true);
    assert(s.count == 0 && Near(s.miss, 1));

    // A shiny stays hidden until the battle is over, but encounters still count
    Hunt q;
    q.target = 686;
    CountUp(q, 0, true, 0);
    Veil v;
    v.Hide(q);
    const double miss = q.miss;
    FoundShiny(q, 686);
    v.Update(false); // the data is there before the battle starts
    CountUp(q, 0, true, 0);
    v.Update(true);
    for (int i = 0; i < 9; i++)
        v.Update(false);
    assert(v.View(q).shinyAt == 0 && v.View(q).phase == 1 && v.View(q).miss == miss && Shown(v.View(q)) == 2);
    v.Update(false);
    assert(v.View(q).shinyAt == 1 && v.View(q).phase == 2);
    puts("ok");
}
