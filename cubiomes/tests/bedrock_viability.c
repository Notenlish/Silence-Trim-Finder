#include "bedrock.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "bedrock_viability_fixtures.h"
#include "bedrock_native_shipwreck_viability_fixtures.h"
#include "bedrock_native_village_search_fixtures.h"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint64_t mix(uint64_t hash, uint32_t word)
{
    return (hash ^ word) * UINT64_C(1099511628211);
}

static int testBiomePolicies(void)
{
    for (size_t i = 0; i < sizeof(biomePolicyFixtures) / sizeof(*biomePolicyFixtures); i++)
    {
        uint64_t hash = UINT64_C(14695981039346656037);
        for (int biome = 0; biome < 256; biome++)
        {
            int allowed = -1;
            CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30,
                biomePolicyFixtures[i].type, biome, &allowed) == BEDROCK_OK);
            CHECK(allowed == 0 || allowed == 1);
            hash = mix(hash, allowed);
        }
        if (hash != biomePolicyFixtures[i].hash)
        {
            fprintf(stderr, "Biome policy mismatch, type %d\n", biomePolicyFixtures[i].type);
            return 1;
        }
    }
    int allowed;
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Village,
        snowy_taiga, &allowed) == BEDROCK_OK && allowed);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Igloo,
        snowy_slopes, &allowed) == BEDROCK_OK && allowed);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Treasure,
        stony_shore, &allowed) == BEDROCK_OK && allowed);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Village,
        cherry_grove, &allowed) == BEDROCK_OK && !allowed);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Bastion,
        basalt_deltas, &allowed) == BEDROCK_OK && !allowed);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Fortress,
        basalt_deltas, &allowed) == BEDROCK_OK && allowed);
    return 0;
}

static int testModelViability(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    int biomeFailures = 0, areaFailures = 0, exclusionFailures = 0;
    for (size_t i = 0; i < sizeof(viabilityFixtures) / sizeof(*viabilityFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, viabilityFixtures[i].seed) == BEDROCK_OK);
        unsigned char saved[sizeof(g)];
        memcpy(saved, &g, sizeof(g));
        uint64_t hash = UINT64_C(14695981039346656037);
        int possible = 0;
        for (int z = -4; z <= 4; z++)
        {
            for (int x = -4; x <= 4; x++)
            {
                Pos p;
                CHECK(getBedrockStructureCandidate(MCBE_1_18_30,
                    viabilityFixtures[i].type, g.seed, x, z, &p) == BEDROCK_OK);
                BedrockStructureViability r, centered;
                CHECK(checkBedrockStructureViability(&g, viabilityFixtures[i].type,
                    p.x, p.z, &r) == BEDROCK_OK);
                CHECK(checkBedrockStructureViability(&g, viabilityFixtures[i].type,
                    p.x + 8, p.z + 8, &centered) == BEDROCK_OK);
                CHECK(r.state == centered.state && r.biome == centered.biome);
                CHECK(r.checked == centered.checked && r.failed == centered.failed);
                CHECK(r.approximate == centered.approximate && r.pending == centered.pending);
                CHECK(r.candidate.x == p.x && r.candidate.z == p.z);
                CHECK(r.checked & BEDROCK_CHECK_CANDIDATE);
                CHECK(!(r.failed & ~r.checked));
                CHECK(!(r.approximate & ~r.checked));
                CHECK(r.pending & BEDROCK_CHECK_TERRAIN);
                CHECK(!(r.checked & BEDROCK_CHECK_TERRAIN));
                CHECK((r.state == BEDROCK_VIABILITY_POSSIBLE) == (r.failed == 0));
                int ok = r.state == BEDROCK_VIABILITY_POSSIBLE;
                hash = mix(hash, ok);
                possible += ok;
                biomeFailures += !!(r.failed & BEDROCK_CHECK_BIOME);
                areaFailures += !!(r.failed & BEDROCK_CHECK_BIOME_AREA);
                exclusionFailures += !!(r.failed & BEDROCK_CHECK_EXCLUSION);
            }
        }
        CHECK(memcmp(saved, &g, sizeof(g)) == 0);
        uint64_t expectedHash=viabilityFixtures[i].hash;
        int expectedPossible=viabilityFixtures[i].possible;
        if(viabilityFixtures[i].type==Village)
        {
            int found=0;
            for(size_t j=0;j<sizeof(nativeVillageViabilityFixtures)/sizeof(*nativeVillageViabilityFixtures);j++)
                if(nativeVillageViabilityFixtures[j].seed==g.seed)
                {
                    expectedHash=nativeVillageViabilityFixtures[j].hash;
                    expectedPossible=nativeVillageViabilityFixtures[j].possible;
                    found=1;
                    break;
                }
            CHECK(found);
        }
        if(viabilityFixtures[i].type==Shipwreck)
        {
            int found=0;
            for(size_t j=0;j<sizeof(nativeShipwreckViabilityFixtures)/sizeof(*nativeShipwreckViabilityFixtures);j++)
                if(nativeShipwreckViabilityFixtures[j].seed==g.seed)
                {
                    expectedHash=nativeShipwreckViabilityFixtures[j].hash;
                    expectedPossible=nativeShipwreckViabilityFixtures[j].possible;
                    found=1;
                    break;
                }
            CHECK(found);
        }
        if (hash != expectedHash || possible != expectedPossible)
        {
            fprintf(stderr, "Viability type=%d seed=%" PRIu64 ": hash=%016" PRIx64
                " expected=%016" PRIx64 ", possible=%d expected=%d\n",
                viabilityFixtures[i].type, g.seed, hash, expectedHash,
                possible, expectedPossible);
            return 1;
        }
    }
    CHECK(biomeFailures > 0 && areaFailures > 0 && exclusionFailures > 0);
    return 0;
}

static int testErrorsAndPending(void)
{
    BedrockGenerator g;
    BedrockStructureViability r;
    memset(&g, 0, sizeof(g));
    memset(&r, 0xa5, sizeof(r));
    unsigned char saved[sizeof(r)];
    memcpy(saved, &r, sizeof(r));
    CHECK(checkBedrockStructureViability(&g, Village, 0, 0, &r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(checkBedrockStructureViability(&g, Village, 0, 0, &r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK);
    CHECK(checkBedrockStructureViability(NULL, Village, 0, 0, &r) == BEDROCK_INVALID_ARGUMENT);
    CHECK(checkBedrockStructureViability(&g, Village, 0, 0, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(checkBedrockStructureViability(&g, Stronghold, 0, 0, &r) == BEDROCK_UNSUPPORTED);
    CHECK(checkBedrockStructureViability(&g, Fortress, 0, 0, &r) == BEDROCK_UNSUPPORTED);
    CHECK(checkBedrockStructureViability(&g, Village, INT_MAX, INT_MIN, &r)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(saved, &r, sizeof(r)) == 0);

    int allowed = 12345;
    CHECK(isBedrockStructureBiomeAllowed(MC_1_18_2, Village, plains, &allowed)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Stronghold, plains, &allowed)
        == BEDROCK_UNSUPPORTED);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Village, none, &allowed)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Village, 256, &allowed)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(isBedrockStructureBiomeAllowed(MCBE_1_18_30, Village, plains, NULL)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(allowed == 12345);

    Pos p;
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village, 1, 0, 1, &p) == BEDROCK_OK);
    CHECK(checkBedrockStructureViability(&g, Village, p.x + 16, p.z, &r) == BEDROCK_OK);
    CHECK(r.state == BEDROCK_VIABILITY_REJECTED);
    CHECK(r.failed == BEDROCK_CHECK_CANDIDATE && r.checked == BEDROCK_CHECK_CANDIDATE);
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Mansion, 1, 0, 0, &p) == BEDROCK_OK);
    CHECK(checkBedrockStructureViability(&g, Mansion, p.x, p.z, &r) == BEDROCK_OK);
    CHECK(r.state == BEDROCK_VIABILITY_POSSIBLE && r.biome == none);
    CHECK(r.checked == BEDROCK_CHECK_CANDIDATE && r.failed == 0);
    CHECK((r.pending & (BEDROCK_CHECK_BIOME | BEDROCK_CHECK_BIOME_AREA
        | BEDROCK_CHECK_BIOME_HEIGHT | BEDROCK_CHECK_TERRAIN))
        == (BEDROCK_CHECK_BIOME | BEDROCK_CHECK_BIOME_AREA
        | BEDROCK_CHECK_BIOME_HEIGHT | BEDROCK_CHECK_TERRAIN));
    return 0;
}

static int testNativeVillageVolume(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK);
    // Independent native-model fixtures, not additional game observations.
    // Includes build-bound clipping and signed-short empty-interval behavior.
    #include "bedrock_native_village_fixtures.h"
    const int (*cases)[6]=nativeVillageCases;
    for (size_t i = 0; i < sizeof(nativeVillageCases)/sizeof(*nativeVillageCases); i++)
    {
        int accepted = -1;
        const int *c = cases[i];
        CHECK(checkBedrockVillageBiomeVolumeModel(&g, c[0], c[1], c[2],
            c[3], c[4], &accepted) == BEDROCK_OK && accepted == c[5]);
    }
    int accepted = 73;
    CHECK(checkBedrockVillageBiomeVolumeModel(NULL, 0, 0, 1, -64, 320, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, INT_MAX, 0, 1, -64, 320, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, INT_MIN, 1, -64, 320, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, 0, INT_MAX, -64, 320, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, 0, 1, -64, 32768, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, 0, 1, -32769, 320, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, 0, 1, 320, -64, &accepted)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, 0, 1, -64, 320, NULL)
        == BEDROCK_INVALID_ARGUMENT && accepted == 73);
    CHECK(applyBedrockSeed(&g, DIM_NETHER, 1) == BEDROCK_OK);
    CHECK(checkBedrockVillageBiomeVolumeModel(&g, 0, 0, 1, -64, 320, &accepted)
        == BEDROCK_UNSUPPORTED && accepted == 73);
    return 0;
}

int main(void)
{
    CHECK(testBiomePolicies() == 0);
    CHECK(testModelViability() == 0);
    CHECK(testErrorsAndPending() == 0);
    CHECK(testNativeVillageVolume() == 0);
    puts("Bedrock biome/area/exclusion viability checks passed (reference policy).");
    return 0;
}
