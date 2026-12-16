#include "bedrock.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_end_fixtures.h"
#include "bedrock_end_height_fixtures.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c); return 1; \
} } while (0)

static int regionFromLabel(int label)
{
    switch (label)
    {
    case the_end: return BEDROCK_END_CENTRAL;
    case end_highlands: return BEDROCK_END_HIGHLANDS;
    case end_midlands: return BEDROCK_END_MIDLANDS;
    case end_barrens: return BEDROCK_END_BARRENS;
    case small_end_islands: return BEDROCK_END_SMALL_ISLANDS;
    default: return -1;
    }
}

static int testReference(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    int rejected = 0, accepted = 0, excluded = 0;
    for (size_t i = 0; i < sizeof(endCityFixtures)/sizeof(*endCityFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_END, endCityFixtures[i].seed) == BEDROCK_OK);
        Pos p = {123,456};
        int status = getBedrockStructureCandidate(MCBE_1_18_30, End_City, g.seed,
            endCityFixtures[i].rx, endCityFixtures[i].rz, &p);
        CHECK(status == (endCityFixtures[i].selected ? BEDROCK_OK : BEDROCK_NO_CANDIDATE));
        if (status == BEDROCK_OK)
            CHECK(p.x == endCityFixtures[i].x && p.z == endCityFixtures[i].z);
        else
        {
            CHECK(p.x == 123 && p.z == 456);
            excluded++;
        }
        BedrockStructureViability base, estimate, center;
        unsigned char saved[sizeof(g)];
        memcpy(saved, &g, sizeof(g));
        int x = endCityFixtures[i].x, z = endCityFixtures[i].z;
        CHECK(checkBedrockStructureViability(&g, End_City, x, z, &base) == BEDROCK_OK);
        CHECK(base.state == (endCityFixtures[i].selected ? BEDROCK_VIABILITY_POSSIBLE : BEDROCK_VIABILITY_REJECTED));
        CHECK(base.candidate.x == x && base.candidate.z == z);
        CHECK(base.pending & BEDROCK_CHECK_TERRAIN);
        CHECK(base.approximate == 0);
        CHECK(checkBedrockStructureViabilityWithOptions(&g, End_City, x, z,
            BEDROCK_VIABILITY_USE_ESTIMATES, &estimate) == BEDROCK_OK);
        int eligible = endCityFixtures[i].selected &&
            (endCityFixtures[i].label == end_highlands || endCityFixtures[i].label == end_midlands);
        CHECK(estimate.state == (eligible ? BEDROCK_VIABILITY_POSSIBLE : BEDROCK_VIABILITY_REJECTED));
        if (endCityFixtures[i].selected)
        {
            CHECK(base.biome == the_end);
            CHECK(estimate.approximate == BEDROCK_CHECK_END_REGION);
            CHECK(estimate.failed == (eligible ? 0 : BEDROCK_CHECK_END_REGION));
            if (eligible) accepted++; else rejected++;
        }
        CHECK(checkBedrockStructureViabilityWithOptions(&g, End_City, x+8, z+8,
            BEDROCK_VIABILITY_USE_ESTIMATES, &center) == BEDROCK_OK);
        CHECK(center.state == estimate.state && center.failed == estimate.failed);
        CHECK(memcmp(saved, &g, sizeof(g)) == 0);
    }
    CHECK(accepted && rejected && excluded);
    unsigned int regions = 0;
    for (size_t i = 0; i < sizeof(endRegionFixtures)/sizeof(*endRegionFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_END, endRegionFixtures[i].seed) == BEDROCK_OK);
        int region;
        CHECK(getBedrockEndTerrainRegion(&g, endRegionFixtures[i].x,
            endRegionFixtures[i].z, &region) == BEDROCK_OK);
        if (region != regionFromLabel(endRegionFixtures[i].label))
            fprintf(stderr, "End fixture %zu x=%d z=%d got=%d expected=%d\n",
                i, endRegionFixtures[i].x, endRegionFixtures[i].z, region,
                regionFromLabel(endRegionFixtures[i].label));
        CHECK(region == regionFromLabel(endRegionFixtures[i].label));
        regions |= 1u << region;
    }
    CHECK(regions == 31);
    int region = 123;
    CHECK(getBedrockEndTerrainRegion(&g, 16000001, 0, &region) == BEDROCK_UNSUPPORTED);
    CHECK(getBedrockEndTerrainRegion(&g, 0, INT_MIN, &region) == BEDROCK_UNSUPPORTED);
    CHECK(region == 123);
    CHECK(getBedrockEndTerrainRegion(&g, 0, 0, NULL) == BEDROCK_INVALID_ARGUMENT);
    Pos distant;
    CHECK(getBedrockStructureCandidate(g.release, End_City, g.seed, 60000, 60000,
        &distant) == BEDROCK_OK);
    BedrockStructureViability result;
    CHECK(checkBedrockStructureViability(&g, End_City, distant.x, distant.z,
        &result) == BEDROCK_OK);
    CHECK(result.state == BEDROCK_VIABILITY_POSSIBLE);
    unsigned char saved[sizeof(result)];
    memcpy(saved, &result, sizeof(result));
    CHECK(checkBedrockStructureViabilityWithOptions(&g, End_City, distant.x,
        distant.z, BEDROCK_VIABILITY_USE_ESTIMATES, &result) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(saved, &result, sizeof(result)) == 0);
    CHECK(checkBedrockStructureViabilityWithOptions(&g, End_City, distant.x,
        distant.z, BEDROCK_VIABILITY_USE_END_HEIGHT, &result) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(saved, &result, sizeof(result)) == 0);
    CHECK(checkBedrockStructureViability(&g, End_City, distant.x+16, distant.z,
        &result) == BEDROCK_OK);
    CHECK(result.state == BEDROCK_VIABILITY_REJECTED);
    CHECK(result.failed == BEDROCK_CHECK_CANDIDATE);
    for (int biome = 0; biome < 256; biome++)
    {
        int allowed;
        CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, End_City, biome, &allowed) == BEDROCK_OK);
        CHECK(allowed == (biome == the_end));
    }
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK);
    CHECK(getBedrockEndTerrainRegion(&g, 0, 0, &region) == BEDROCK_UNSUPPORTED);
    CHECK(region == 123);
    return 0;
}

static int testHeightEstimates(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    int passes = 0, failures = 0, heightRejections = 0;
    unsigned rotations = 0;
    for (size_t i = 0; i < sizeof(endHeightFixtures)/sizeof(*endHeightFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_END, endHeightFixtures[i].seed) == BEDROCK_OK);
        unsigned char saved[sizeof(g)];
        memcpy(saved, &g, sizeof(g));
        BedrockEndCityTerrainEstimate estimate, center;
        int x = endHeightFixtures[i].x, z = endHeightFixtures[i].z;
        CHECK(estimateBedrockEndCityTerrain(&g, x, z, &estimate) == BEDROCK_OK);
        if (estimate.minimumHeight != endHeightFixtures[i].minimum)
            fprintf(stderr, "End height fixture %zu (%d,%d) got=%d expected=%d\n",
                i,x,z,estimate.minimumHeight,endHeightFixtures[i].minimum);
        CHECK(estimate.rotation == endHeightFixtures[i].rotation);
        CHECK(estimate.minimumHeight == endHeightFixtures[i].minimum);
        CHECK(memcmp(estimate.cornerHeights, endHeightFixtures[i].heights,
            sizeof(estimate.cornerHeights)) == 0);
        CHECK(estimate.passes == (endHeightFixtures[i].reference != 0));
        CHECK(estimate.passes == (estimate.minimumHeight >= 59));
        passes += estimate.passes;
        failures += !estimate.passes;
        rotations |= 1u << estimate.rotation;
        int bx = floordiv(x,16)*16, bz = floordiv(z,16)*16;
        // Boundary inputs can normalize to a chunk extending beyond the API
        // domain. Its in-domain endpoint still selects that same footprint.
        if (bx >= -250000 && bx+8 <= 250000 && bz >= -250000 && bz+8 <= 250000)
        {
            CHECK(estimateBedrockEndCityTerrain(&g, bx+8, bz+8, &center) == BEDROCK_OK);
            CHECK(memcmp(&estimate, &center, sizeof(estimate)) == 0);
        }
        BedrockStructureViability base, height, combined;
        CHECK(checkBedrockStructureViability(&g, End_City, x, z, &base) == BEDROCK_OK);
        // Height mode only needs to evaluate actual candidates, whose
        // normalized origin must also be inside the estimator's domain.
        if (base.state == BEDROCK_VIABILITY_POSSIBLE)
        {
            CHECK(checkBedrockStructureViabilityWithOptions(&g, End_City, x, z,
                BEDROCK_VIABILITY_USE_END_HEIGHT, &height) == BEDROCK_OK);
            CHECK(height.state == (estimate.passes ? BEDROCK_VIABILITY_POSSIBLE : BEDROCK_VIABILITY_REJECTED));
            CHECK(height.approximate == BEDROCK_CHECK_TERRAIN);
            CHECK(height.checked & BEDROCK_CHECK_TERRAIN);
            CHECK(height.pending & BEDROCK_CHECK_TERRAIN);
            CHECK(height.failed == (estimate.passes ? 0 : BEDROCK_CHECK_TERRAIN));
            CHECK(checkBedrockStructureViabilityWithOptions(&g, End_City, x, z,
                BEDROCK_VIABILITY_USE_ESTIMATES | BEDROCK_VIABILITY_USE_END_HEIGHT,
                &combined) == BEDROCK_OK);
            int regionPass = endHeightFixtures[i].label == end_highlands
                || endHeightFixtures[i].label == end_midlands;
            CHECK(combined.state == (regionPass && estimate.passes
                ? BEDROCK_VIABILITY_POSSIBLE : BEDROCK_VIABILITY_REJECTED));
            if (regionPass && !estimate.passes) heightRejections++;
        }
        CHECK(memcmp(saved, &g, sizeof(g)) == 0);
    }
    CHECK(passes && failures && heightRejections && rotations == 15);
    BedrockEndCityTerrainEstimate estimate;
    memset(&estimate, 0xa5, sizeof(estimate));
    unsigned char before[sizeof(estimate)];
    memcpy(before, &estimate, sizeof(estimate));
    CHECK(estimateBedrockEndCityTerrain(NULL, 0, 0, &estimate) == BEDROCK_INVALID_ARGUMENT);
    CHECK(estimateBedrockEndCityTerrain(&g, 0, 0, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(estimateBedrockEndCityTerrain(&g, 250001, 0, &estimate) == BEDROCK_UNSUPPORTED);
    CHECK(estimateBedrockEndCityTerrain(&g, 0, INT_MIN, &estimate) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(before, &estimate, sizeof(estimate)) == 0);
    CHECK(applyBedrockSeed(&g, DIM_NETHER, 1) == BEDROCK_OK);
    CHECK(estimateBedrockEndCityTerrain(&g, 0, 0, &estimate) == BEDROCK_UNSUPPORTED);
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK);
    CHECK(estimateBedrockEndCityTerrain(&g, 0, 0, &estimate) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(before, &estimate, sizeof(estimate)) == 0);
    BedrockStructureViability result;
    CHECK(checkBedrockStructureViabilityWithOptions(&g, Village, 0, 0,
        BEDROCK_VIABILITY_USE_END_HEIGHT, &result) == BEDROCK_UNSUPPORTED);
    return 0;
}

int main(void)
{
    CHECK(testReference() == 0);
    CHECK(testHeightEstimates() == 0);
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    const uint64_t seeds[] = {0, 1, UINT64_C(4294967297), UINT64_MAX};
    const int positions[] = {INT_MIN / 4 + 8, -30000000, -1025, 0,
        1025, 30000000, INT_MAX / 4 - 8};
    for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
    {
        CHECK(applyBedrockSeed(&g, DIM_END, seeds[s]) == BEDROCK_OK);
        unsigned char saved[sizeof(g)];
        memcpy(saved, &g, sizeof(g));
        for (int scale = 1; scale <= 4; scale += 3)
            for (size_t i = 0; i < sizeof(positions) / sizeof(*positions); i++)
            {
                int biome = -1;
                CHECK(getBedrockBiomeAt(&g, scale, positions[i], positions[i],
                    positions[i], &biome) == BEDROCK_OK);
                CHECK(biome == the_end);
            }
        int cells[60];
        Range r = {1, -1026, 1022, 5, 4, -64, 3};
        CHECK(genBedrockBiomes(&g, cells, 60, r) == BEDROCK_OK);
        for (int i = 0; i < 60; i++) CHECK(cells[i] == the_end);
        r.scale = 4;
        CHECK(genBedrockBiomes(&g, cells, 60, r) == BEDROCK_OK);
        for (int i = 0; i < 60; i++) CHECK(cells[i] == the_end);
        cells[0] = -1;
        CHECK(genBedrockBiomes(&g, cells, 59, r) == BEDROCK_INVALID_ARGUMENT);
        CHECK(cells[0] == -1);
        CHECK(getBedrockBiomeAt(&g, 1, INT_MAX, 0, 0, cells) == BEDROCK_INVALID_ARGUMENT);
        CHECK(getBedrockBiomeAt(&g, 8, 0, 0, 0, cells) == BEDROCK_INVALID_ARGUMENT);
        CHECK(cells[0] == -1);
        BedrockStructureViability result;
        memset(&result, 0xa5, sizeof(result));
        unsigned char before[sizeof(result)];
        memcpy(before, &result, sizeof(result));
        CHECK(checkBedrockStructureViability(&g, Village, 0, 0, &result) == BEDROCK_UNSUPPORTED);
        CHECK(memcmp(before, &result, sizeof(result)) == 0);
        CHECK(memcmp(saved, &g, sizeof(g)) == 0);
        // Switching through all dimensions must reseed their independent fields.
        int a, b;
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, seeds[s]) == BEDROCK_OK);
        CHECK(getBedrockBiomeAt(&g, 1, 187, 63, -299, &a) == BEDROCK_OK);
        CHECK(applyBedrockSeed(&g, DIM_END, seeds[s]) == BEDROCK_OK);
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, seeds[s]) == BEDROCK_OK);
        CHECK(getBedrockBiomeAt(&g, 1, 187, 63, -299, &b) == BEDROCK_OK);
        CHECK(a == b);
        CHECK(applyBedrockSeed(&g, DIM_NETHER, seeds[s]) == BEDROCK_OK);
        CHECK(getBedrockBiomeAt(&g, 1, 187, 63, -299, &a) == BEDROCK_OK);
        CHECK(applyBedrockSeed(&g, DIM_END, seeds[s]) == BEDROCK_OK);
        CHECK(applyBedrockSeed(&g, DIM_NETHER, seeds[s]) == BEDROCK_OK);
        CHECK(getBedrockBiomeAt(&g, 1, 187, 63, -299, &b) == BEDROCK_OK);
        CHECK(a == b);
    }
    puts("Bedrock End biomes, city candidates, modeled regions and dimension switching passed.");
    return 0;
}
