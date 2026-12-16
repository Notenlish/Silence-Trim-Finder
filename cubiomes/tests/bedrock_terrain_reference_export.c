/* Compile only against the EXTERNAL pinned cubiomes-bedrock checkout.
 * Expected values come from its height/terrain/viability functions, not a game.
 */
#include "finders.h"

#include <stdio.h>

static double minimumDepth(Generator *g, int type, Pos anchor)
{
    int sx = type == Desert_Pyramid ? 21 : 12;
    int sz = type == Desert_Pyramid ? 21 : 15;
    const Pos offsets[] = {{0, 0}, {sx, sz}, {0, sz}, {sx, 0}};
    int original = g->bn.nptype;
    g->bn.nptype = NP_DEPTH;
    double minimum = sampleClimatePara(&g->bn, NULL, anchor.x / 4.0, anchor.z / 4.0);
    for (int i = 1; i < 4; i++)
    {
        double depth = sampleClimatePara(&g->bn, NULL,
            (anchor.x + offsets[i].x) / 4.0, (anchor.z + offsets[i].z) / 4.0);
        if (depth < minimum)
            minimum = depth;
    }
    g->bn.nptype = original;
    return minimum;
}

int main(void)
{
    const uint64_t seeds[] = {0, 1, 262, UINT64_MAX,
        UINT64_C(0x8000000000000000), UINT64_C(0x7fffffffffffffff),
        UINT64_C(0x100000001), UINT64_C(0x1000000000001)};
    const Pos points[] = {{0, 0}, {-1, -1}, {-17, 31}, {-16, 32}, {-15, 33},
        {152, 808}, {-712, -1528}, {3448, -2424}, {4096, -4096},
        {-1000000, 1000000}, {-30000000, 29999999}, {29999999, -30000000}};
    const struct { const char *name; int type; } types[] = {
        {"Desert_Pyramid", Desert_Pyramid}, {"Jungle_Temple", Jungle_Temple},
        {"Mansion", Mansion},
    };
    puts("/* Terrain ESTIMATE fixtures from cubiomes-bedrock");
    puts(" * 294c72ab0392dd818a91d293dbd5774d4874d64b, MC_1_18. NOT game observations. */");
    puts("static const struct { uint64_t seed; int x,z; float height; } heightFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
    {
        Generator g;
        setupGenerator(&g, MC_1_18, 0);
        applySeed(&g, DIM_OVERWORLD, seeds[s]);
        for (size_t p = 0; p < sizeof(points) / sizeof(*points); p++)
        {
            float height;
            if (mapApproxHeight(&height, NULL, &g, NULL,
                floordiv(points[p].x, 4), floordiv(points[p].z, 4), 1, 1))
                return 1;
            printf("    {UINT64_C(0x%016" PRIx64 "), %d, %d, %a},\n",
                seeds[s], points[p].x, points[p].z, (double)height);
        }
    }
    puts("};");
    puts("static const struct { int type; uint64_t seed; int x,z,passes; double minimum; } terrainFixtures[] = {");
    for (size_t t = 0; t < 2; t++)
    {
        for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
        {
            Generator g;
            setupGenerator(&g, MC_1_18, 0);
            applySeed(&g, DIM_OVERWORLD, seeds[s]);
            for (int r = -1; r <= 0; r++)
            {
                Pos p;
                if (!getStructurePos(types[t].type, MC_1_18, seeds[s], r, r, &p))
                    return 1;
                int passes = isViableStructureTerrain(types[t].type, &g, p.x, p.z);
                printf("    {%s, UINT64_C(0x%016" PRIx64 "), %d, %d, %d, %a},\n",
                    types[t].name, seeds[s], p.x, p.z, passes,
                    minimumDepth(&g, types[t].type, p));
            }
        }
    }
    puts("};");
    puts("static const struct { int type; uint64_t seed,hash; int possible; } estimateViabilityFixtures[] = {");
    for (size_t t = 0; t < sizeof(types) / sizeof(*types); t++)
    {
        for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
        {
            Generator g;
            setupGenerator(&g, MC_1_18, 0);
            applySeed(&g, DIM_OVERWORLD, seeds[s]);
            uint64_t hash = UINT64_C(14695981039346656037);
            int possible = 0;
            for (int z = -4; z <= 4; z++)
            {
                for (int x = -4; x <= 4; x++)
                {
                    Pos p;
                    if (!getStructurePos(types[t].type, MC_1_18, seeds[s], x, z, &p))
                        return 1;
                    int ok = isViableStructurePos(types[t].type, &g, p.x, p.z, 0)
                        && isViableStructureTerrain(types[t].type, &g, p.x, p.z);
                    hash = (hash ^ (uint32_t)ok) * UINT64_C(1099511628211);
                    possible += ok;
                }
            }
            printf("    {%s, UINT64_C(0x%016" PRIx64 "), UINT64_C(0x%016" PRIx64 "), %d},\n",
                types[t].name, seeds[s], hash, possible);
        }
    }
    puts("};");
    return 0;
}
