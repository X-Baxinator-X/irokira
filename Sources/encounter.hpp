// Decides whether a Pokemon in a battle slot is a new wild encounter. No 3DS dependencies,
// so that test_encounter.cpp can check it on the PC.
#pragma once
#include <stdint.h>

namespace encounter
{
    enum Result
    {
        NONE,    // nothing new: empty, still the same Pokemon, or seen shortly before
        TRAINER, // new, but from a trainer
        WILD     // new wild encounter
    };

    static const unsigned MAX_SLOTS = 8;

    // The game leaves old Pokemon in memory, and the same Pokemon can show up in another
    // slot later (for example after a switch). So every Pokemon counts only once, recognized
    // by its encryption constant (ec). Wild Pokemon carry the player's trainer ID (own),
    // those of trainers do not.
    struct Detector
    {
        uint32_t last[MAX_SLOTS] = {}; // Pokemon in each slot at the last check
        uint32_t seen[16] = {};        // the 16 Pokemon seen last, in any slot
        unsigned pos = 0;

        Result Check(unsigned slot, uint32_t ec, uint32_t id, uint32_t own)
        {
            if (slot >= MAX_SLOTS || ec == last[slot])
                return NONE;
            last[slot] = ec;
            for (uint32_t s : seen)
                if (s == ec)
                    return NONE;
            seen[pos] = ec;
            pos = (pos + 1) % 16;
            return id == own ? WILD : TRAINER;
        }
    };
}
