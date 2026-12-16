#include "bedrock.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "bedrock_terrain_fixtures.h"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static int sameResult(const BedrockStructureViability *a, const BedrockStructureViability *b)
{
    return a->state == b->state && a->candidate.x == b->candidate.x
        && a->candidate.z == b->candidate.z && a->biome == b->biome
        && a->checked == b->checked && a->failed == b->failed
        && a->approximate == b->approximate && a->pending == b->pending;
}

static int testReferenceEstimates(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    for (size_t i = 0; i < sizeof(heightFixtures) / sizeof(*heightFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, heightFixtures[i].seed) == BEDROCK_OK);
        float height = 0;
        CHECK(estimateBedrockSurfaceHeight(&g, heightFixtures[i].x,
            heightFixtures[i].z, &height) == BEDROCK_OK);
        CHECK(height == heightFixtures[i].height);
    }
    int passes = 0, rejects = 0;
    for (size_t i = 0; i < sizeof(terrainFixtures) / sizeof(*terrainFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, terrainFixtures[i].seed) == BEDROCK_OK);
        BedrockTerrainEstimate e, origin;
        CHECK(estimateBedrockStructureTerrain(&g, terrainFixtures[i].type,
            terrainFixtures[i].x, terrainFixtures[i].z, &e) == BEDROCK_OK);
        CHECK(e.passes == terrainFixtures[i].passes);
        CHECK(e.minimumDepth == terrainFixtures[i].minimum);
        CHECK(estimateBedrockStructureTerrain(&g, terrainFixtures[i].type,
            floordiv(terrainFixtures[i].x, 16) * 16,
            floordiv(terrainFixtures[i].z, 16) * 16, &origin) == BEDROCK_OK);
        CHECK(origin.minimumDepth == e.minimumDepth && origin.passes == e.passes);
        passes += e.passes;
        rejects += !e.passes;
    }
    CHECK(passes > 0 && rejects > 0);
    return 0;
}

static int testEstimatedViability(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    int terrainChecks = 0, terrainFailures = 0, possibleMansions = 0, rejectedMansions = 0;
    for (size_t i = 0; i < sizeof(estimateViabilityFixtures) / sizeof(*estimateViabilityFixtures); i++)
    {
        int type = estimateViabilityFixtures[i].type;
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, estimateViabilityFixtures[i].seed) == BEDROCK_OK);
        unsigned char before[sizeof(g)];
        memcpy(before, &g, sizeof(g));
        uint64_t hash = UINT64_C(14695981039346656037);
        int possible = 0;
        for (int z = -4; z <= 4; z++)
        {
            for (int x = -4; x <= 4; x++)
            {
                Pos p;
                CHECK(getBedrockStructureCandidate(g.release, type, g.seed, x, z, &p) == BEDROCK_OK);
                BedrockStructureViability base, zero, estimated, centered;
                CHECK(checkBedrockStructureViability(&g, type, p.x, p.z, &base) == BEDROCK_OK);
                CHECK(checkBedrockStructureViabilityWithOptions(&g, type, p.x, p.z, 0, &zero)
                    == BEDROCK_OK);
                CHECK(sameResult(&base, &zero));
                CHECK(checkBedrockStructureViabilityWithOptions(&g, type, p.x, p.z,
                    BEDROCK_VIABILITY_USE_ESTIMATES, &estimated) == BEDROCK_OK);
                CHECK(checkBedrockStructureViabilityWithOptions(&g, type, p.x + 8, p.z + 8,
                    BEDROCK_VIABILITY_USE_ESTIMATES, &centered) == BEDROCK_OK);
                CHECK(sameResult(&estimated, &centered));
                CHECK(estimated.pending & BEDROCK_CHECK_TERRAIN);
                CHECK(!(estimated.failed & ~estimated.checked));
                CHECK(!(estimated.approximate & ~estimated.checked));
                CHECK((estimated.state == BEDROCK_VIABILITY_POSSIBLE) == !estimated.failed);
                int ok = estimated.state == BEDROCK_VIABILITY_POSSIBLE;
                hash = (hash ^ (uint32_t)ok) * UINT64_C(1099511628211);
                possible += ok;
                if (type == Mansion)
                {
                    CHECK(estimated.checked & BEDROCK_CHECK_BIOME_HEIGHT);
                    CHECK(estimated.approximate & BEDROCK_CHECK_BIOME_HEIGHT);
                    CHECK(estimated.pending & BEDROCK_CHECK_BIOME_HEIGHT);
                    CHECK(estimated.checked & BEDROCK_CHECK_BIOME_AREA);
                    CHECK(!(estimated.checked & BEDROCK_CHECK_TERRAIN));
                    CHECK(!(estimated.pending & BEDROCK_CHECK_BIOME_AREA));
                    possibleMansions += ok;
                    rejectedMansions += !ok;
                }
                else if (base.state == BEDROCK_VIABILITY_POSSIBLE)
                {
                    CHECK(estimated.checked & BEDROCK_CHECK_TERRAIN);
                    CHECK(estimated.approximate & BEDROCK_CHECK_TERRAIN);
                    terrainChecks++;
                    terrainFailures += !!(estimated.failed & BEDROCK_CHECK_TERRAIN);
                }
            }
        }
        CHECK(memcmp(before, &g, sizeof(g)) == 0);
        if (hash != estimateViabilityFixtures[i].hash
            || possible != estimateViabilityFixtures[i].possible)
        {
            fprintf(stderr, "Estimated viability type=%d seed=%" PRIu64
                " got=%016" PRIx64 " expected=%016" PRIx64 ", count=%d expected=%d\n",
                type, g.seed, hash, estimateViabilityFixtures[i].hash,
                possible, estimateViabilityFixtures[i].possible);
            return 1;
        }
    }
    CHECK(terrainChecks > 0 && terrainFailures > 0);
    CHECK(possibleMansions > 0 && rejectedMansions > 0);
    return 0;
}

static int testValidation(void)
{
    BedrockGenerator g;
    memset(&g, 0, sizeof(g));
    BedrockTerrainEstimate e;
    memset(&e, 0xa5, sizeof(e));
    unsigned char before[sizeof(e)];
    memcpy(before, &e, sizeof(e));
    float height = 12345;
    CHECK(estimateBedrockSurfaceHeight(&g, 0, 0, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(estimateBedrockStructureTerrain(&g, Desert_Pyramid, 0, 0, &e)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(estimateBedrockSurfaceHeight(&g, 0, 0, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK);
    CHECK(estimateBedrockSurfaceHeight(NULL, 0, 0, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(estimateBedrockSurfaceHeight(&g, 0, 0, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(estimateBedrockSurfaceHeight(&g, INT_MAX, INT_MIN, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(height == 12345);
    CHECK(estimateBedrockStructureTerrain(&g, Mansion, 0, 0, &e) == BEDROCK_UNSUPPORTED);
    CHECK(estimateBedrockStructureTerrain(&g, Village, 0, 0, &e) == BEDROCK_UNSUPPORTED);
    CHECK(estimateBedrockStructureTerrain(&g, Desert_Pyramid, INT_MIN, 0, &e)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(estimateBedrockStructureTerrain(&g, Jungle_Temple, 0, 0, NULL)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(before, &e, sizeof(e)) == 0);
    BedrockStructureViability r;
    memset(&r, 0xa5, sizeof(r));
    unsigned char saved[sizeof(r)];
    memcpy(saved, &r, sizeof(r));
    CHECK(checkBedrockStructureViabilityWithOptions(&g, Mansion, 0, 0,
        UINT32_MAX, &r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(saved, &r, sizeof(r)) == 0);
    return 0;
}

int main(void)
{
    CHECK(testReferenceEstimates() == 0);
    CHECK(testEstimatedViability() == 0);
    CHECK(testValidation() == 0);
    puts("Bedrock terrain estimates match the reference (not exact block terrain).");
    return 0;
}
