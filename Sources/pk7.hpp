// PK7 decryption (gen 7), based on the logic of pkm-rs/PKHeX.
// No 3DS dependencies, so that it can be tested on the PC.
#pragma once
#include <stdint.h>
#include <string.h>

namespace pk7
{
    const int STORED_SIZE = 0xE8;
    const int BLOCK_SIZE  = 0x38;

    static const uint8_t BLOCK_SWAP_DST[96] = {
        0,1,2, 0,1,3, 0,2,2, 0,3,3, 0,2,3, 0,3,2,
        1,1,2, 1,1,3, 2,2,2, 3,3,3, 2,2,3, 3,3,2,
        1,2,2, 1,3,3, 2,1,2, 3,1,3, 2,3,2, 3,2,3,
        1,2,3, 1,3,2, 2,1,3, 3,1,2, 2,3,3, 3,2,2,
        0,1,2, 0,1,3, 0,2,2, 0,3,3, 0,2,3, 0,3,2, 1,1,2, 1,1,3,
    };

    inline uint16_t rd16(const uint8_t *d, int o) { return (uint16_t)(d[o] | (d[o + 1] << 8)); }
    inline uint32_t rd32(const uint8_t *d, int o) { return (uint32_t)rd16(d, o) | ((uint32_t)rd16(d, o + 2) << 16); }

    inline bool IsEncrypted(const uint8_t *d)
    {
        return rd16(d, 0xC8) != 0 || rd16(d, 0x58) != 0;
    }

    inline void Decrypt(uint8_t *d)
    {
        uint32_t seed = rd32(d, 0);
        uint32_t sv = (seed >> 13) & 31;

        for (int i = 8; i < STORED_SIZE; i += 2)
        {
            seed = 0x41C64E6Du * seed + 0x6073u;
            d[i]     ^= (uint8_t)(seed >> 16);
            d[i + 1] ^= (uint8_t)(seed >> 24);
        }

        for (int block = 0; block < 3; block++)
        {
            int dst = BLOCK_SWAP_DST[sv * 3 + block];
            if (dst == block)
                continue;
            for (int i = 0; i < BLOCK_SIZE; i++)
            {
                uint8_t *a = d + 8 + block * BLOCK_SIZE + i;
                uint8_t *b = d + 8 + dst * BLOCK_SIZE + i;
                uint8_t t = *a; *a = *b; *b = t;
            }
        }
    }

    inline bool ChecksumOk(const uint8_t *d)
    {
        uint16_t sum = 0;
        for (int i = 8; i < STORED_SIZE; i += 2)
            sum = (uint16_t)(sum + rd16(d, i));
        return sum == rd16(d, 0x06);
    }

    struct Info
    {
        uint32_t ec;
        uint32_t id;      // TID and SID of the owner
        uint16_t species;
        bool     shiny;
    };

    // Reads and checks 232 bytes (encrypted or not).
    // Returns false if there is no valid Pokemon.
    inline bool Parse(const uint8_t *raw, Info &out)
    {
        uint8_t d[STORED_SIZE];
        memcpy(d, raw, STORED_SIZE);

        if (rd32(d, 0) == 0)
            return false;
        if (IsEncrypted(d))
            Decrypt(d);
        if (!ChecksumOk(d))
            return false;

        uint16_t species = rd16(d, 0x08);
        if (species == 0 || species > 807)
            return false;

        uint32_t pid = rd32(d, 0x18);
        uint16_t tid = rd16(d, 0x0C);
        uint16_t sid = rd16(d, 0x0E);

        out.ec = rd32(d, 0);
        out.id = rd32(d, 0x0C);
        out.species = species;
        out.shiny = ((tid ^ sid ^ (pid >> 16) ^ (pid & 0xFFFF)) < 16);
        return true;
    }
}
