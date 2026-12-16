/* Compile against the EXTERNAL pinned cubiomes-bedrock checkout only.
 * Volumes are formed from its individual getBiomeAt queries, avoiding its
 * confidence-radius batch fill. These fixtures are not game observations.
 */
#include "finders.h"

#include <stdio.h>
#include <string.h>

static uint64_t mix(uint64_t hash, uint32_t word)
{
    return (hash ^ word) * UINT64_C(1099511628211);
}

static uint64_t mixDouble(uint64_t hash, double value)
{
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return mix(mix(hash, (uint32_t)bits), (uint32_t)(bits >> 32));
}

int main(void)
{
    const uint64_t seeds[] = {0, 1, 262, UINT64_MAX,
        UINT64_C(0x8000000000000000), UINT64_C(0x7fffffffffffffff),
        UINT64_C(0x100000001), UINT64_C(0x1000000000001)};
    const Range ranges[] = {
        {1, -8, -7, 17, 13, 0, 8}, {1, -3, -2, 19, 17, 55, 16},
        {1, 120, 160, 17, 17, 32, 8}, {1, 4090, -4100, 17, 17, 120, 8},
        {4, -64, -64, 33, 33, 0, 8}, {4, -8, -8, 17, 17, 0, 32},
        {4, -256, 256, 17, 13, 16, 8}, {4, -100000, 100000, 9, 7, 0, 4},
        {1, 1000000, -1000000, 9, 7, 63, 4},
        {1, -30000000, 29999990, 7, 7, 63, 4},
    };
    puts("/* Nether fixtures from cubiomes-bedrock");
    puts(" * 294c72ab0392dd818a91d293dbd5774d4874d64b, MC_1_18. NOT game observations. */");
    puts("static const struct { uint64_t seed,hash; } netherInitFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
    {
        Generator g;
        setupGenerator(&g, MC_1_18, 0);
        applySeed(&g, DIM_NETHER, seeds[s]);
        uint64_t hash = UINT64_C(14695981039346656037);
        hash = mixDouble(hash, g.nn.temperature.amplitude);
        hash = mixDouble(hash, g.nn.humidity.amplitude);
        for (int i = 0; i < 8; i++)
        {
            const PerlinNoise *p = g.nn.oct + i;
            hash = mixDouble(hash, p->a);
            hash = mixDouble(hash, p->b);
            hash = mixDouble(hash, p->c);
            hash = mixDouble(hash, p->amplitude);
            hash = mixDouble(hash, p->lacunarity);
            hash = mixDouble(hash, p->d2);
            hash = mixDouble(hash, p->t2);
            hash = mix(hash, p->h2);
            for (int j = 0; j < 257; j++)
                hash = mix(hash, p->d[j]);
        }
        printf("    {UINT64_C(0x%016" PRIx64 "), UINT64_C(0x%016" PRIx64 ")},\n", seeds[s], hash);
    }
    puts("};");
    puts("static const struct { uint64_t seed; Range range; uint64_t hash; int batchDifferences; } netherBiomeFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
    {
        Generator g;
        setupGenerator(&g, MC_1_18, 0);
        applySeed(&g, DIM_NETHER, seeds[s]);
        for (size_t r = 0; r < sizeof(ranges) / sizeof(*ranges); r++)
        {
            Range range = ranges[r];
            int *batch = allocCache(&g, range);
            if (!batch || genBiomes(&g, batch, range))
                return 1;
            uint64_t hash = UINT64_C(14695981039346656037);
            size_t index = 0;
            int differences = 0;
            for (int y = 0; y < range.sy; y++)
                for (int z = 0; z < range.sz; z++)
                    for (int x = 0; x < range.sx; x++)
                    {
                        int biome = getBiomeAt(&g, range.scale,
                            range.x + x, range.y + y, range.z + z);
                        if (biome == none)
                            return 1;
                        hash = mix(hash, biome);
                        differences += batch[index++] != biome;
                    }
            free(batch);
            printf("    {UINT64_C(0x%016" PRIx64 "), {%d,%d,%d,%d,%d,%d,%d}, UINT64_C(0x%016" PRIx64 "), %d},\n",
                seeds[s], range.scale, range.x, range.z, range.sx, range.sz,
                range.y, range.sy, hash, differences);
        }
    }
    puts("};");
    puts("static const struct { int type; uint64_t seed,hash; int possible; } netherViabilityFixtures[] = {");
    const struct { const char *name; int type; } types[] = {
        {"Fortress", Fortress}, {"Bastion", Bastion}, {"Ruined_Portal_N", Ruined_Portal_N},
    };
    for (size_t t = 0; t < sizeof(types) / sizeof(*types); t++)
    {
        for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
        {
            Generator g;
            setupGenerator(&g, MC_1_18, 0);
            applySeed(&g, DIM_NETHER, seeds[s]);
            uint64_t hash = UINT64_C(14695981039346656037);
            int possible = 0;
            for (int z = -4; z <= 4; z++)
                for (int x = -4; x <= 4; x++)
                {
                    Pos p;
                    int selected = getStructurePos(types[t].type, MC_1_18, seeds[s], x, z, &p);
                    // Selection is part of this API contract. Do not test a
                    // fallback fortress at a chunk selected only for a bastion.
                    int ok = selected && isViableStructurePos(types[t].type, &g, p.x, p.z, 0);
                    int biome = none;
                    if (selected && types[t].type != Ruined_Portal_N)
                    {
                        int qx = (p.x >> 4) * 4 + 2, qz = (p.z >> 4) * 4 + 2;
                        if (types[t].type == Bastion)
                        {
                            StructureVariant v;
                            getVariant(&v, Bastion, MC_1_18, seeds[s], p.x, p.z, -1);
                            qx = (((p.x >> 4) * 32 + 2 * v.x + v.sx - 1) / 2) >> 2;
                            qz = (((p.z >> 4) * 32 + 2 * v.z + v.sz - 1) / 2) >> 2;
                        }
                        biome = getBiomeAt(&g, 4, qx, 0, qz);
                    }
                    hash = mix(mix(hash, !!ok), (uint32_t)biome);
                    possible += !!ok;
                }
            printf("    {%s, UINT64_C(0x%016" PRIx64 "), UINT64_C(0x%016" PRIx64 "), %d},\n",
                types[t].name, seeds[s], hash, possible);
        }
    }
    puts("};");
    return 0;
}
