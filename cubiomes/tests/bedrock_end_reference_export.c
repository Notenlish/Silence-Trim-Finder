/* Compile against the external pinned reference, not this project's headers.
 * Synthetic End biome labels below are terrain classes, not Bedrock biomes. */
#include "finders.h"
#include <stdio.h>

int main(void)
{
    const uint64_t seeds[] = {0, 1, 262, UINT64_MAX,
        UINT64_C(0x8000000000000000), UINT64_C(0x7fffffffffffffff),
        UINT64_C(0x100000001), UINT64_C(0x1000000000001)};
    puts("/* Reference 294c72ab0392dd818a91d293dbd5774d4874d64b; NOT game observations. */");
    puts("static const struct { uint64_t seed; int rx,rz,selected,x,z,label; } endCityFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds)/sizeof(*seeds); s++)
    {
        Generator g;
        setupGenerator(&g, MC_1_18, 0);
        applySeed(&g, DIM_END, seeds[s]);
        for (int z = -6; z <= 6; z++)
            for (int x = -6; x <= 6; x++)
            {
                Pos p;
                int selected = getStructurePos(End_City, MC_1_18, seeds[s], x, z, &p);
                int label;
                mapEndBiome(&g.en, &label, p.x >> 4, p.z >> 4, 1, 1);
                printf("{UINT64_C(0x%016" PRIx64 "),%d,%d,%d,%d,%d,%d},\n",
                    seeds[s], x, z, selected, p.x-8, p.z-8, label);
            }
    }
    puts("};");
    puts("static const struct { uint64_t seed; int x,z,label; } endRegionFixtures[] = {");
    const int coords[] = {-1000000,-100000,-66,-65,-64,-1,0,1,64,65,66,100000,1000000};
    for (size_t s = 0; s < sizeof(seeds)/sizeof(*seeds); s++)
    {
        EndNoise en;
        setEndSeed(&en, MC_1_18, seeds[s]);
        for (size_t z = 0; z < sizeof(coords)/sizeof(*coords); z++)
            for (size_t x = 0; x < sizeof(coords)/sizeof(*coords); x++)
            {
                int label;
                mapEndBiome(&en, &label, coords[x], coords[z], 1, 1);
                printf("{UINT64_C(0x%016" PRIx64 "),%d,%d,%d},\n",
                    seeds[s], coords[x]*16, coords[z]*16, label);
            }
    }
    puts("};");
    return 0;
}
