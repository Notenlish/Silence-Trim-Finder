/* Compile against EXTERNAL pinned cubiomes-bedrock, not this project's headers.
 * Static path only; no village-linked strongholds or game observations. */
#include "finders.h"
#include <stdio.h>

static uint64_t mix(uint64_t hash, uint32_t word)
{
    return (hash ^ word) * UINT64_C(1099511628211);
}

int main(void)
{
    const uint64_t seeds[] = {0,1,262,UINT64_MAX,UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),UINT64_C(0x100000001),UINT64_C(0x1000000000001)};
    const int centers[][2] = {{0,0},{1000,-1000},{-1000,1000},
        {600000,-600000},{-600000,600000}};
    puts("/* Reference 294c72ab0392dd818a91d293dbd5774d4874d64b. NOT game observations. */");
    puts("static const struct { uint64_t seed; int x,z; uint64_t hash; int selected; } staticStrongholdFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds)/sizeof(*seeds); s++)
        for (size_t c = 0; c < sizeof(centers)/sizeof(*centers); c++)
        {
            uint64_t hash = UINT64_C(14695981039346656037);
            int count = 0;
            for (int z = -8; z <= 8; z++)
                for (int x = -8; x <= 8; x++)
                {
                    Pos p;
                    int selected = getStructurePos(Stronghold, MC_1_18, seeds[s],
                        centers[c][0]+x, centers[c][1]+z, &p);
                    hash = mix(hash, selected);
                    if (selected)
                    {
                        hash = mix(hash, (uint32_t)(p.x-4));
                        hash = mix(hash, (uint32_t)(p.z-4));
                        count++;
                    }
                }
            printf("{UINT64_C(0x%016" PRIx64 "),%d,%d,UINT64_C(0x%016" PRIx64 "),%d},\n",
                seeds[s],centers[c][0],centers[c][1],hash,count);
        }
    puts("};");
    return 0;
}
