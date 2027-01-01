// Replays battles recorded with tools/azahar/record.py through the real parser and detector.
// g++ -o /tmp/test_replay test_replay.cpp && /tmp/test_replay tests/battles/*.irk
// The file name says what must come out: wild-1_trainer-0_<anything>.irk
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "Sources/pk7.hpp"
#include "Sources/encounter.hpp"

static const size_t SLOTS = 5, FRAME = 4 + SLOTS * pk7::STORED_SIZE;

static bool Replay(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return printf("cannot open %s\n", path), false;
    char magic[4];
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "IRK1", 4) != 0)
        return fclose(f), printf("%s: not a recording\n", path), false;

    encounter::Detector d;
    int wild = 0, trainer = 0;
    std::vector<uint8_t> frame(FRAME);
    while (fread(frame.data(), 1, FRAME, f) == FRAME)
    {
        const uint32_t own = pk7::rd32(frame.data(), 0);
        for (unsigned slot = 0; slot < SLOTS; slot++)
        {
            pk7::Info info;
            if (!pk7::Parse(frame.data() + 4 + slot * pk7::STORED_SIZE, info))
                continue;
            switch (d.Check(slot, info.ec, info.id, own))
            {
                case encounter::WILD: wild++; printf("  wild: slot %u, species %u\n", slot, info.species); break;
                case encounter::TRAINER: trainer++; break;
                default: break;
            }
        }
    }
    fclose(f);

    int wantWild = -1, wantTrainer = -1;
    const char *name = strrchr(path, '/') ? strrchr(path, '/') + 1 : path;
    sscanf(name, "wild-%d_trainer-%d", &wantWild, &wantTrainer);
    const bool ok = wild == wantWild && trainer == wantTrainer;
    printf("%s %s: wild %d (want %d), trainer %d (want %d)\n", ok ? "ok  " : "FAIL", name, wild, wantWild, trainer, wantTrainer);
    return ok;
}

int main(int argc, char **argv)
{
    bool ok = true;
    for (int i = 1; i < argc; i++)
        ok &= Replay(argv[i]);
    return ok ? 0 : 1;
}
