#include "bedrock.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "bedrock_native_volume_fixtures.h"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static int testNativeModelVolumes(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    for (size_t f = 0; f < sizeof(biomeFixtures) / sizeof(*biomeFixtures); f++)
    {
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, biomeFixtures[f].seed) == BEDROCK_OK);
        CHECK(g.seed == biomeFixtures[f].seed);
        Range r = biomeFixtures[f].range;
        size_t count = (size_t)r.sx * r.sz * r.sy;
        int *guarded = malloc((count + 2) * sizeof(*guarded));
        CHECK(guarded);
        guarded[0] = guarded[count + 1] = -123456;
        int *output = guarded + 1;
        CHECK(genBedrockBiomes(&g, output, count, r) == BEDROCK_OK);
        CHECK(guarded[0] == -123456 && guarded[count + 1] == -123456);
        for (size_t i = 0; i < count; i++)
        {
            CHECK(biomeExists(MC_1_18_2, output[i]));
            CHECK(output[i] == biomeFixtures[f].expected[i]);
        }
        // Point queries must agree with volume ordering and coordinate units.
        for (size_t point = 0; point < 11; point++)
        {
            size_t i = (count - 1) * point / 10;
            int x = r.x + (int)(i % r.sx);
            int z = r.z + (int)(i / r.sx % r.sz);
            int y = r.y + (int)(i / ((size_t)r.sx * r.sz));
            int biome = none;
            CHECK(getBedrockBiomeAt(&g, r.scale, x, y, z, &biome) == BEDROCK_OK);
            CHECK(biome == output[i]);
            Range single = {r.scale, x, z, 1, 1, y, 1};
            int cell = none;
            CHECK(genBedrockBiomes(&g, &cell, 1, single) == BEDROCK_OK);
            CHECK(cell == biome);
        }
        free(guarded);
    }
    return 0;
}

static int testIndependentWorlds(void)
{
    BedrockGenerator a, b;
    Generator java;
    CHECK(setupBedrockGenerator(&a, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(setupBedrockGenerator(&b, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(applyBedrockSeed(&a, DIM_OVERWORLD, 1) == BEDROCK_OK);
    CHECK(applyBedrockSeed(&b, DIM_OVERWORLD, UINT64_C(4294967297)) == BEDROCK_OK);
    setupGenerator(&java, MC_NEWEST, LARGE_BIOMES);
    applySeed(&java, DIM_OVERWORLD, 999);
    int differences = 0;
    for (int z = -2048; z <= 2048; z += 512)
    {
        for (int x = -2048; x <= 2048; x += 512)
        {
            int first, second, repeat;
            CHECK(getBedrockBiomeAt(&a, 1, x, 63, z, &first) == BEDROCK_OK);
            CHECK(getBedrockBiomeAt(&b, 1, x, 63, z, &second) == BEDROCK_OK);
            CHECK(getBiomeAt(&java, 1, x, 63, z) != none);
            CHECK(getBedrockBiomeAt(&a, 1, x, 63, z, &repeat) == BEDROCK_OK);
            CHECK(repeat == first);
            differences += first != second;
        }
    }
    // Paired seeds share structure candidates but must not truncate biomes.
    CHECK(differences > 0);
    CHECK(applyBedrockSeed(&a, DIM_OVERWORLD, 262) == BEDROCK_OK);
    int biome;
    CHECK(getBedrockBiomeAt(&a, 1, 0, 63, 0, &biome) == BEDROCK_OK);
    CHECK(biome == mushroom_fields);
    return 0;
}

static int testValidation(void)
{
    BedrockGenerator g;
    memset(&g, 0, sizeof(g));
    int output = -123456;
    CHECK(getBedrockBiomeAt(&g, 1, 0, 63, 0, &output) == BEDROCK_INVALID_ARGUMENT);
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    Range r = {1, 0, 0, 1, 1, 63, 1};
    CHECK(genBedrockBiomes(&g, &output, 1, r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 262) == BEDROCK_OK);
    unsigned char before[sizeof(g)];
    memcpy(before, &g, sizeof(g));
    CHECK(setupBedrockGenerator(&g, MC_1_18_2, 0) == BEDROCK_INVALID_ARGUMENT);
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, LARGE_BIOMES) == BEDROCK_UNSUPPORTED);
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, UINT32_MAX) == BEDROCK_UNSUPPORTED);
    CHECK(applyBedrockSeed(&g, DIM_UNDEF, 1) == BEDROCK_INVALID_ARGUMENT);
    CHECK(applyBedrockSeed(&g, DIM_UNDEF, 1) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(before, &g, sizeof(g)) == 0);

    CHECK(setupBedrockGenerator(NULL, MCBE_1_18_30, 0) == BEDROCK_INVALID_ARGUMENT);
    CHECK(applyBedrockSeed(NULL, DIM_OVERWORLD, 1) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockBiomeAt(NULL, 1, 0, 0, 0, &output) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockBiomeAt(&g, 1, 0, 0, 0, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockBiomeAt(&g, 8, 0, 0, 0, &output) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockBiomeAt(&g, 0, 0, 0, 0, &output) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockBiomeAt(&g, 1, INT_MIN, 0, 0, &output) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockBiomeAt(&g, 4, 0, INT_MAX, 0, &output) == BEDROCK_INVALID_ARGUMENT);
    CHECK(genBedrockBiomes(NULL, &output, 1, r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(genBedrockBiomes(&g, NULL, 1, r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(genBedrockBiomes(&g, &output, 0, r) == BEDROCK_INVALID_ARGUMENT);
    const Range invalid[] = {
        {1, 0, 0, 0, 1, 63, 1}, {1, 0, 0, 1, -1, 63, 1},
        {1, INT_MAX, 0, 2, 1, 63, 1}, {1, 0, INT_MIN, 1, 1, 63, 1},
        {1, 0, 0, INT_MAX, INT_MAX, 0, INT_MAX},
        {4, 0, 0, 100000000, 100000000, 0, 100000000},
        {4, 0, 0, 1, 1, INT_MAX, 1}, {2, 0, 0, 1, 1, 0, 1},
    };
    for (size_t i = 0; i < sizeof(invalid) / sizeof(*invalid); i++)
        CHECK(genBedrockBiomes(&g, &output, SIZE_MAX, invalid[i]) == BEDROCK_INVALID_ARGUMENT);
    r.scale = 8;
    CHECK(genBedrockBiomes(&g, &output, 1, r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(output == -123456);
    CHECK(memcmp(before, &g, sizeof(g)) == 0);

    // Range's nonpositive sy convention is normalized before shared sampling.
    r.scale = 1;
    r.sy = 0;
    CHECK(genBedrockBiomes(&g, &output, 1, r) == BEDROCK_OK);
    int expected;
    CHECK(getBedrockBiomeAt(&g,1,0,63,0,&expected)==BEDROCK_OK);
    CHECK(output == expected);
    r.sy = -1;
    CHECK(genBedrockBiomes(&g, &output, 1, r) == BEDROCK_OK);
    CHECK(output == expected);
    return 0;
}

int main(void)
{
    CHECK(testNativeModelVolumes() == 0);
    CHECK(testIndependentWorlds() == 0);
    CHECK(testValidation() == 0);
    puts("Bedrock Overworld biome checks passed (independent native-model volumes).");
    return 0;
}
