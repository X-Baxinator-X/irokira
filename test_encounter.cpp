// g++ -o /tmp/test_encounter test_encounter.cpp && /tmp/test_encounter
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "Sources/encounter.hpp"
using namespace encounter;

int main()
{
    const uint32_t OWN = 0x12345678, OTHER = 0x0BADF00D;
    Detector d;

    // A wild Pokemon counts once, no matter how often it is checked
    assert(d.Check(0, 0xAAAA, OWN, OWN) == WILD);
    assert(d.Check(0, 0xAAAA, OWN, OWN) == NONE);
    assert(d.Check(0, 0xAAAA, OWN, OWN) == NONE);

    // Trainer Pokemon are reported as such, and only once
    assert(d.Check(1, 0xBBBB, OTHER, OWN) == TRAINER);
    assert(d.Check(1, 0xBBBB, OTHER, OWN) == NONE);

    // The same Pokemon in another slot (the game copies it around) does not count again
    assert(d.Check(4, 0xAAAA, OWN, OWN) == NONE);

    // Next battle: a new Pokemon in slot 0 counts, the old one coming back does not
    assert(d.Check(0, 0xCCCC, OWN, OWN) == WILD);
    assert(d.Check(0, 0xAAAA, OWN, OWN) == NONE);

    // SOS: every new helper counts
    assert(d.Check(4, 0xD001, OWN, OWN) == WILD);
    assert(d.Check(4, 0xD002, OWN, OWN) == WILD);
    assert(d.Check(4, 0xD002, OWN, OWN) == NONE);

    // After 16 other Pokemon an old one would count again (memory is only 16 long)
    Detector e;
    assert(e.Check(0, 1, OWN, OWN) == WILD);
    for (uint32_t ec = 100; ec < 116; ec++)
        assert(e.Check(1, ec, OWN, OWN) == WILD);
    assert(e.Check(0, 1, OWN, OWN) == NONE); // slot 0 still remembers it
    assert(e.Check(2, 1, OWN, OWN) == WILD); // pushed out of the 16 seen last

    // Slots outside the range are ignored
    assert(d.Check(MAX_SLOTS, 0xEEEE, OWN, OWN) == NONE);
    puts("ok");
}
