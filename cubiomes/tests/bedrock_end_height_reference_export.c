/* Compile against external reference 294c72ab0392dd818a91d293dbd5774d4874d64b.
 * Reference model samples, NOT game observations. */
#include "finders.h"
#include <stdio.h>

static void emit(const Generator *g, const SurfaceNoise *sn, int x, int z)
{
    int cx = x >> 4, cz = z >> 4;
    setSeed(cx + cz * 10387313ULL);
    int rotation = nextInt(4);
    int ox = rotation == 1 || rotation == 2 ? -5 : 5;
    int oz = rotation >= 2 ? -5 : 5;
    int heights[4], minimum = 999;
    for (int i = 0; i < 4; i++)
    {
        float h;
        mapEndSurfaceHeight(&h, &g->en, sn, cx*16+7+(i&2 ? ox : 0),
            cz*16+7+(i&1 ? oz : 0), 1, 1, 1, 0);
        heights[i] = h;
        if (heights[i] < minimum) minimum = heights[i];
    }
    int label;
    mapEndBiome(&g->en, &label, cx, cz, 1, 1);
    int reference = isViableEndCityTerrain(g, sn, x, z);
    printf("{UINT64_C(0x%016" PRIx64 "),%d,%d,%d,{%d,%d,%d,%d},%d,%d,%d},\n",
        g->seed, x,z,rotation,heights[0],heights[1],heights[2],heights[3],minimum,reference,label);
}

int main(void)
{
    const uint64_t seeds[] = {0,1,262,UINT64_MAX,UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),UINT64_C(0x100000001),UINT64_C(0x1000000000001)};
    const int points[][2] = {{0,0},{-1,-1},{1024,0},{-1025,0},{0,-1025},
        {250000,250000},{-250000,-250000},{250000,-250000},{-250000,250000},
        {100000,-100000},{-100000,100000},{16000,-16000}};
    puts("/* Pinned Bedrock reference model; NOT game observations. */");
    puts("static const struct { uint64_t seed; int x,z,rotation,heights[4],minimum,reference,label; } endHeightFixtures[] = {");
    for (size_t s = 0; s < sizeof(seeds)/sizeof(*seeds); s++)
    {
        Generator g;
        SurfaceNoise sn;
        setupGenerator(&g, MC_1_18, 0);
        applySeed(&g, DIM_END, seeds[s]);
        initSurfaceNoise(&sn, DIM_END, seeds[s]);
        for (int z = -4; z <= 4; z += 2)
            for (int x = -4; x <= 4; x += 2)
            {
                Pos p;
                getStructurePos(End_City, MC_1_18, seeds[s], x, z, &p);
                emit(&g, &sn, p.x-8, p.z-8);
            }
        for (size_t i = 0; i < sizeof(points)/sizeof(*points); i++)
            emit(&g, &sn, points[i][0], points[i][1]);
    }
    puts("};");
    return 0;
}
