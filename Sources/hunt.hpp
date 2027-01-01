// Hunt data and counting rules. No 3DS dependencies, so that test_hunt.cpp can
// check them on the PC.
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>

namespace hunt
{
    enum Type
    {
        TYPE_WILD = 0,   // normal wild encounters (grass, caves, surfing ...)
        TYPE_SOS,        // SOS chain
        TYPE_RESET,      // soft reset (static encounters, legendaries)
        TYPE_MASUDA,     // hatching eggs (Masuda), counted by hand
        TYPE_COUNT
    };

    // Names in hunts.ini, in the order of Type
    static const char *const METHOD_NAMES[TYPE_COUNT] = {"wild", "sos", "reset", "masuda"};

    // Longer gaps between two encounters count as a break
    static const uint64_t MAX_GAP = 600;

    struct Hunt
    {
        std::string name;
        int         type = TYPE_WILD;
        uint32_t    count = 0;
        bool        charm = false;
        double      miss = 1.0;      // probability of NOT having found a (target) shiny since the last one
        uint32_t    shinyAt = 0;     // big number at the last find (0 = none yet)
        uint16_t    shinySpecies = 0;
        uint16_t    target = 0;      // target Pokemon, 0 = every one counts
        uint32_t    hits = 0;        // encounters with the target
        uint32_t    phase = 1;       // every shiny starts a new phase
        uint32_t    phaseStart = 0;  // count at the start of the phase
        uint32_t    seconds = 0;     // hunting time without breaks
        uint32_t    timed = 0;       // encounters during that time
        uint64_t    last = 0;        // time of the last encounter, 0 = do not measure
        std::string game = "usum";   // the game this hunt belongs to
        std::vector<std::string> extra; // lines of newer versions, written back unchanged
    };

    // USUM: 1 roll, Shiny Charm +2, Masuda +5, SOS chain 11-20 +4, 21-30 +8, from 31 +12
    inline int Rolls(const Hunt &h, uint8_t chain)
    {
        int r = 1 + (h.charm ? 2 : 0);
        if (h.type == TYPE_MASUDA)
            r += 5;
        if (h.type == TYPE_SOS)
        {
            if (chain >= 31)      r += 12;
            else if (chain >= 21) r += 8;
            else if (chain >= 11) r += 4;
        }
        return r;
    }

    // The game only resets its chain counter some time after a battle has started, until
    // then it holds the last battle or garbage. So it is only valid from the first
    // helper on. When a helper appears it still holds the helpers before it, and the
    // game rolls with that value; shortly after it goes up by one
    struct SosChain
    {
        bool    valid = false;
        uint8_t length = 0;

        void Encounter(bool helper, uint8_t raw)
        {
            valid = helper;
            length = helper ? raw : 0;
        }

        void Update(bool inBattle, uint8_t raw) { Encounter(valid && inBattle, raw); }
    };

    inline double ShinyChance(const Hunt &h, uint8_t chain)
    {
        return 1.0 - pow(1.0 - 1.0 / 4096.0, Rolls(h, chain));
    }

    inline bool IsTarget(const Hunt &h, uint16_t species) { return !h.target || h.target == species; }

    // The big number: with a target only its encounters, the total is shown small next to it
    inline uint32_t Shown(const Hunt &h) { return h.target ? h.hits : h.count; }

    // For a soft reset with a target, other Pokemon on the way do not count
    inline bool AutoCount(const Hunt &h, uint16_t species)
    {
        return h.type != TYPE_MASUDA && (h.type != TYPE_RESET || IsTarget(h, species));
    }

    inline void CountUp(Hunt &h, uint8_t chain, bool hit, uint64_t now)
    {
        h.count++;
        if (hit)
        {
            h.hits++;
            h.miss *= 1.0 - ShinyChance(h, chain);
        }
        if (h.last && now >= h.last && now - h.last <= MAX_GAP)
        {
            h.seconds += (uint32_t)(now - h.last);
            h.timed++;
        }
        h.last = now;
    }

    // hit: was the last encounter the target?
    inline void CountDown(Hunt &h, uint8_t chain, bool hit)
    {
        if (h.count == 0)
            return;
        h.count--;
        if (h.timed)
            h.timed--;
        if (h.phaseStart > h.count)
            h.phaseStart = h.count;
        if (!hit || h.hits == 0)
            return;
        h.hits--;
        h.miss /= 1.0 - ShinyChance(h, chain);
        if (h.miss > 1.0)
            h.miss = 1.0;
    }

    // Call after CountUp
    inline void FoundShiny(Hunt &h, uint16_t species)
    {
        h.phase++;
        h.phaseStart = h.count;
        if (!IsTarget(h, species))
            return;
        h.shinyAt = Shown(h);
        h.shinySpecies = species;
        h.miss = 1.0;
    }

    // A shiny is known as soon as its data is loaded, before it can be seen. Until it
    // is revealed, the display keeps everything that would give it away. Saving does not wait
    struct Veil
    {
        bool on = false, battle = false;
        int  gone = 0;
        Hunt before;

        void Hide(const Hunt &h) // call before FoundShiny
        {
            if (on)
                return;
            on = true;
            battle = false;
            gone = 0;
            before = h;
        }

        // Fallback: at the latest one second (10 checks) after the battle
        void Update(bool inBattle)
        {
            battle |= inBattle;
            gone = inBattle ? 0 : gone + 1;
            if (battle && gone >= 10)
                on = false;
        }

        Hunt View(Hunt h) const
        {
            if (on)
            {
                h.phase = before.phase;
                h.phaseStart = before.phaseStart;
                h.shinyAt = before.shinyAt;
                h.shinySpecies = before.shinySpecies;
                h.miss = before.miss;
            }
            return h;
        }
    };

    // Seconds since 1900, as osGetTime returns them, as "27.12.2026 23:24"
    inline std::string DateText(uint64_t t)
    {
        uint32_t days = (uint32_t)(t / 86400), min = (uint32_t)(t % 86400 / 60), year = 1900, month = 0;
        auto leap = [](uint32_t y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; };
        for (; days >= 365u + leap(year); year++)
            days -= 365 + leap(year);
        static const uint8_t LEN[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        for (; days >= LEN[month] + (month == 1 && leap(year) ? 1u : 0u); month++)
            days -= LEN[month] + (month == 1 && leap(year) ? 1u : 0u);
        char b[48];
        snprintf(b, sizeof(b), "%02u.%02u.%u %02u:%02u", (unsigned)days + 1, (unsigned)month + 1, (unsigned)year,
                 (unsigned)min / 60, (unsigned)min % 60);
        return b;
    }

    // One line in finds.txt: date, Pokemon, hunt, count, since the last shiny, phase, seconds.
    // Call after CountUp and before FoundShiny. h = nullptr: no hunt counted it
    inline std::string FindLine(const std::string &date, const char *species, const Hunt *h)
    {
        std::string s = date + "\t" + species;
        if (!h)
            return s;
        char b[64];
        snprintf(b, sizeof(b), "\t%lu\t%lu\t%lu\t%lu", (unsigned long)h->count, (unsigned long)(h->count - h->phaseStart),
                 (unsigned long)h->phase, (unsigned long)h->seconds);
        return s + "\t" + h->name + b;
    }

    inline std::vector<std::string> Split(const std::string &line, char sep)
    {
        std::vector<std::string> p;
        for (size_t a = 0;;)
        {
            size_t t = line.find(sep, a);
            p.push_back(line.substr(a, t == std::string::npos ? t : t - a));
            if (t == std::string::npos)
                return p;
            a = t + 1;
        }
    }

    // Roughly recalculates the probability (without the SOS bonus)
    inline void SetHits(Hunt &h, uint32_t hits)
    {
        h.hits = hits;
        h.miss = pow(1.0 - ShinyChance(h, 0), (double)hits);
    }

    // Sets the big number, the encounters with other Pokemon stay
    inline void SetCount(Hunt &h, uint32_t count)
    {
        h.count = count + (h.target ? h.count - h.hits : 0);
        h.phase = 1;
        h.phaseStart = 0;
        SetHits(h, count);
    }

    // Encounters per hour, 0 = not enough data yet
    inline uint32_t Pace(const Hunt &h)
    {
        return h.timed < 5 || !h.seconds ? 0 : (uint32_t)((uint64_t)h.timed * 3600 / h.seconds);
    }

    // The small pixel font and the keyboard only know ASCII: rewrite umlauts
    inline std::string Ascii(const std::string &in)
    {
        std::string out;
        for (size_t i = 0; i < in.size(); i++)
        {
            unsigned char c = in[i];
            if (c < 0x80) { out += (char)c; continue; }
            if (c == 0xC3 && i + 1 < in.size())
            {
                unsigned char d = in[++i];
                switch (d)
                {
                    case 0xA4: out += "ae"; break;
                    case 0xB6: out += "oe"; break;
                    case 0xBC: out += "ue"; break;
                    case 0x84: out += "Ae"; break;
                    case 0x96: out += "Oe"; break;
                    case 0x9C: out += "Ue"; break;
                    case 0x9F: out += "ss"; break;
                    case 0xA9: out += "e";  break;
                    default:   out += "?";  break;
                }
                continue;
            }
            // skip other characters (e.g. gender symbols)
            while (i + 1 < in.size() && ((unsigned char)in[i + 1] & 0xC0) == 0x80)
                i++;
        }
        return out;
    }

    // First exact, then ignoring case, umlauts (ue for ü) and punctuation
    inline uint16_t FindSpecies(const char *const *names, uint16_t n, const std::string &name)
    {
        auto fold = [](const std::string &in)
        {
            std::string s;
            for (char c : Ascii(in))
                if (c >= 'A' && c <= 'Z')
                    s += (char)(c + 32);
                else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
                    s += c;
            return s;
        };
        for (uint16_t s = 1; s < n; s++)
            if (name == names[s])
                return s;
        const std::string want = fold(name);
        for (uint16_t s = 1; s < n && !want.empty(); s++)
            if (fold(names[s]) == want)
                return s;
        return 0;
    }

    // Keeps values from a file in range, call once all fields are read
    inline void Check(Hunt &h, uint16_t species)
    {
        if (h.type < 0 || h.type >= TYPE_COUNT)
            h.type = TYPE_WILD;
        if (!(h.miss > 0.0 && h.miss <= 1.0))
            h.miss = 1.0;
        if (h.target >= species)
            h.target = 0;
        if (!h.phase)
            h.phase = 1;
        if (h.phaseStart > h.count)
            h.phaseStart = 0;
    }

    // One hunt in hunts.ini: "[hunt]", then one "key=value" per line
    inline std::string ToBlock(const Hunt &h)
    {
        char b[400];
        snprintf(b, sizeof(b),
                 "game=%s\nmethod=%s\ncount=%lu\nhits=%lu\ntarget=%u\ncharm=%d\nmiss=%.12f\n"
                 "shiny_at=%lu\nshiny_species=%u\nphase=%lu\nphase_start=%lu\nseconds=%lu\ntimed=%lu\nlast=%llu\n",
                 h.game.c_str(), METHOD_NAMES[h.type >= 0 && h.type < TYPE_COUNT ? h.type : 0],
                 (unsigned long)h.count, (unsigned long)h.hits, (unsigned)h.target, h.charm ? 1 : 0, h.miss,
                 (unsigned long)h.shinyAt, (unsigned)h.shinySpecies, (unsigned long)h.phase,
                 (unsigned long)h.phaseStart, (unsigned long)h.seconds, (unsigned long)h.timed,
                 (unsigned long long)h.last);
        std::string s = "[hunt]\nname=" + h.name + "\n" + b;
        for (const std::string &line : h.extra)
            s += line + "\n";
        return s;
    }

    // One "key=value" line inside a [hunt] block. Unknown keys are kept in extra
    inline void SetKey(Hunt &h, const std::string &line)
    {
        const size_t eq = line.find('=');
        const std::string key = line.substr(0, eq), value = eq == std::string::npos ? "" : line.substr(eq + 1);
        const uint32_t num = (uint32_t)strtoul(value.c_str(), nullptr, 10);
        if (key == "name") h.name = value;
        else if (key == "game") h.game = value;
        else if (key == "method")
        {
            h.type = -1;
            for (int t = 0; t < TYPE_COUNT; t++)
                if (value == METHOD_NAMES[t])
                    h.type = t;
            if (h.type < 0) // a kind of hunt from a newer version: keep it, count like wild
            {
                h.type = TYPE_WILD;
                h.extra.push_back("method_unknown=" + value);
            }
        }
        else if (key == "count") h.count = num;
        else if (key == "hits") h.hits = num;
        else if (key == "target") h.target = (uint16_t)(num > 0xFFFF ? 0 : num);
        else if (key == "charm") h.charm = value == "1";
        else if (key == "miss") h.miss = strtod(value.c_str(), nullptr);
        else if (key == "shiny_at") h.shinyAt = num;
        else if (key == "shiny_species") h.shinySpecies = (uint16_t)num;
        else if (key == "phase") h.phase = num;
        else if (key == "phase_start") h.phaseStart = num;
        else if (key == "seconds") h.seconds = num;
        else if (key == "timed") h.timed = num;
        else if (key == "last") h.last = strtoull(value.c_str(), nullptr, 10);
        else if (!line.empty()) h.extra.push_back(line);
    }

    // Old format (hunts.txt up to version 1.4), one line per hunt, fields separated by tabs:
    // name count charm miss shinyAt shinySpecies type target hits phase phaseStart seconds timed last
    inline bool FromLine(const std::string &line, Hunt &h, uint16_t species)
    {
        const std::vector<std::string> p = Split(line, '\t');
        if (p.size() < 14)
            return false;

        auto num = [&](size_t i) { return (uint32_t)strtoul(p[i].c_str(), nullptr, 10); };
        h.name = p[0];
        h.count = num(1);
        h.charm = p[2] == "1";
        h.miss = strtod(p[3].c_str(), nullptr);
        h.shinyAt = num(4);
        h.shinySpecies = (uint16_t)num(5);
        h.type = atoi(p[6].c_str());
        h.target = (uint16_t)(num(7) > 0xFFFF ? 0 : num(7));
        h.hits = num(8);
        h.phase = num(9);
        h.phaseStart = num(10);
        h.seconds = num(11);
        h.timed = num(12);
        h.last = strtoull(p[13].c_str(), nullptr, 10);
        Check(h, species);
        return true;
    }
}
