/* Compile only against the pinned EXTERNAL cubiomes-bedrock checkout.
 * No game observations are generated here. See docs/bedrock-reference.md.
 */
#include "generator.h"

#include <stdio.h>

int main(void)
{
    const uint64_t seeds[] = {0, 1, 262, UINT64_MAX,
        UINT64_C(0x8000000000000000), UINT64_C(0x7fffffffffffffff),
        UINT64_C(0x100000001), UINT64_C(0x1000000000001)};
    const Range ranges[] = {
        {1, -7, -9, 17, 13, -64, 8},
        {1, -3, -2, 19, 17, 56, 16},
        {1, 128, 128, 16, 16, 60, 8},
        {1, 3440, -4784, 17, 17, 63, 4},
        {1, -1000000, 1000000, 9, 7, 200, 3},
        {1, 29999990, -30000000, 7, 7, 312, 7},
        {4, -256, -256, 33, 33, -16, 8},
        {4, -8, -8, 17, 17, -16, 96},
        {4, 100000, -100000, 9, 7, 0, 8},
        {4, -7500000, 7499990, 7, 7, 76, 4},
    };
    puts("/* Reference-code biome fixtures from cubiomes-bedrock");
    puts(" * 294c72ab0392dd818a91d293dbd5774d4874d64b, MC_1_18. NOT game observations. */");
    puts("static const struct { uint64_t seed; Range range; uint64_t hash; } biomeFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
    {
        Generator g;
        setupGenerator(&g, MC_1_18, 0);
        applySeed(&g, DIM_OVERWORLD, seeds[s]);
        for (size_t i = 0; i < sizeof(ranges) / sizeof(*ranges); i++)
        {
            Range r = ranges[i];
            int *cache = allocCache(&g, r);
            if (!cache || genBiomes(&g, cache, r))
                return 1;
            size_t count = (size_t)r.sx * r.sz * r.sy;
            uint64_t hash = UINT64_C(14695981039346656037);
            for (size_t j = 0; j < count; j++)
                hash = (hash ^ (uint32_t)cache[j]) * UINT64_C(1099511628211);
            free(cache);
            printf("    {UINT64_C(0x%016" PRIx64 "), {%d,%d,%d,%d,%d,%d,%d}, UINT64_C(0x%016" PRIx64 ")},\n",
                seeds[s], r.scale, r.x, r.z, r.sx, r.sz, r.y, r.sy, hash);
        }
    }
    puts("};");
    return 0;
}
