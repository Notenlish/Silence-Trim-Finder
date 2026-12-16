#include "bedrock.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct HeightFixture
{
    int min, max;
    uint32_t offset, factor;
    int height;
} HeightFixture;
#include "bedrock_village_height_fixtures.h"

static int testWorldEstimate(void)
{
    // Backend regression snapshots, not independent native/game heights.
    static const Pos points[] = {{0,0},{9,50},{-158,85},{66,76},{-100,-100},{30,35}};
    static const uint64_t seeds[] = {0,1,42,UINT64_C(4294967297)};
    static const int heights[][6] = {
        {40,48,32,64,48,32}, {24,64,56,48,120,56},
        {48,48,80,40,48,24}, {56,104,72,48,128,64},
    };
    BedrockGenerator g;
    if (setupBedrockGenerator(&g, MCBE_1_18_30, 0) != BEDROCK_OK
        || g.terrainFactorStack.len != 25 || g.terrainFactorStack.flen != 43)
        return 1;
    for (size_t s = 0; s < 4; s++)
    {
        if (applyBedrockSeed(&g, DIM_OVERWORLD, seeds[s]) != BEDROCK_OK) return 1;
        for (size_t p = 0; p < 6; p++)
        {
            int h = -123;
            if (estimateBedrockVillageHeight(&g, points[p].x, points[p].z, &h)
                != BEDROCK_OK || h != heights[s][p]) return 1;
        }
    }
    int h = -123;
    if (estimateBedrockVillageHeight(NULL, 0, 0, &h) != BEDROCK_INVALID_ARGUMENT
        || estimateBedrockVillageHeight(&g, INT32_MAX, 0, &h) != BEDROCK_INVALID_ARGUMENT
        || estimateBedrockVillageHeight(&g, 0, INT32_MIN, &h) != BEDROCK_INVALID_ARGUMENT
        || estimateBedrockVillageHeight(&g, 0, 0, NULL) != BEDROCK_INVALID_ARGUMENT
        || h != -123) return 1;
    if (applyBedrockSeed(&g, DIM_NETHER, 1) != BEDROCK_OK
        || estimateBedrockVillageHeight(&g, 0, 0, &h) != BEDROCK_UNSUPPORTED
        || h != -123) return 1;
    return 0;
}

int main(void)
{
    for (size_t i = 0; i < sizeof(heightFixtures)/sizeof(*heightFixtures); i++)
    {
        const HeightFixture *f = &heightFixtures[i];
        float offset, factor;
        memcpy(&offset, &f->offset, sizeof(offset));
        memcpy(&factor, &f->factor, sizeof(factor));
        int height = 123;
        int status = getBedrockVillageHeightFromTerrainModel(MCBE_1_18_30,
            f->min, f->max, offset, factor, &height);
        if (status != BEDROCK_OK || height != f->height)
        {
            fprintf(stderr, "height vector %zu: status %d, height %d expected %d\n",
                i, status, height, f->height);
            return 1;
        }
    }
    int height = 123;
    const float invalid[][2] = {{NAN, 1}, {0, NAN}, {INFINITY, 1},
        {0, -INFINITY}, {FLT_MAX, FLT_MAX}};
    for (size_t i = 0; i < sizeof(invalid)/sizeof(*invalid); i++)
        if (getBedrockVillageHeightFromTerrainModel(MCBE_1_18_30, -64, 320,
                invalid[i][0], invalid[i][1], &height) != BEDROCK_INVALID_ARGUMENT
            || height != 123) return 1;
    if (getBedrockVillageHeightFromTerrainModel(-1, -64, 320, 0, 1, &height)
            != BEDROCK_INVALID_ARGUMENT
        || getBedrockVillageHeightFromTerrainModel(MCBE_1_18_30, -32769, 320, 0, 1, &height)
            != BEDROCK_INVALID_ARGUMENT
        || getBedrockVillageHeightFromTerrainModel(MCBE_1_18_30, -64, 32768, 0, 1, &height)
            != BEDROCK_INVALID_ARGUMENT
        || getBedrockVillageHeightFromTerrainModel(MCBE_1_18_30, 1, 0, 0, 1, &height)
            != BEDROCK_INVALID_ARGUMENT
        || getBedrockVillageHeightFromTerrainModel(MCBE_1_18_30, -64, 320, 0, 1, NULL)
            != BEDROCK_INVALID_ARGUMENT || height != 123) return 1;
    if (testWorldEstimate()) return 1;
    puts("120 native scan vectors and 24 backend world-height estimate cases passed");
    return 0;
}
