#include "bedrock.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_stronghold_fixtures.h"
#include "bedrock_native_village_search_fixtures.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c); return 1; \
} } while (0)

static uint64_t mix(uint64_t hash, uint32_t word)
{
    return (hash ^ word) * UINT64_C(1099511628211);
}

static int testVillageLinked(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    unsigned quadrantMask = 0;
    int climateDifference = 0;
    Pos seedOne[3] = {0};
    for (size_t i = 0; i < sizeof(villageStrongholdFixtures)/sizeof(*villageStrongholdFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, villageStrongholdFixtures[i].seed) == BEDROCK_OK);
        BedrockVillageStronghold results[3];
        memset(results, 0xa5, sizeof(results));
        unsigned char saved[sizeof(results)], generatorBefore[sizeof(g)];
        memcpy(saved, results, sizeof(results));
        memcpy(generatorBefore, &g, sizeof(g));
        uint32_t budget = villageStrongholdFixtures[i].results[2].attempts;
        CHECK(findBedrockVillageStrongholds(&g, 0, results) == BEDROCK_SEARCH_LIMIT);
        CHECK(memcmp(saved, results, sizeof(results)) == 0);
        CHECK(findBedrockVillageStrongholds(&g, budget-1, results) == BEDROCK_SEARCH_LIMIT);
        CHECK(memcmp(saved, results, sizeof(results)) == 0);
        int status=findBedrockVillageStrongholds(&g, budget, results);
        if(status!=BEDROCK_OK)
            fprintf(stderr,"Linked fixture %zu seed=%" PRIu64
                " oracle budget=%u returned status=%d\n",i,g.seed,budget,status);
        CHECK(status == BEDROCK_OK);
        for (int j = 0; j < 3; j++)
        {
            if (results[j].candidate.x != villageStrongholdFixtures[i].results[j].x
                || results[j].candidate.z != villageStrongholdFixtures[i].results[j].z)
                fprintf(stderr, "Village stronghold fixture %zu result %d got=(%d,%d) expected=(%d,%d)\n",
                    i,j,results[j].candidate.x,results[j].candidate.z,
                    villageStrongholdFixtures[i].results[j].x,villageStrongholdFixtures[i].results[j].z);
            CHECK(results[j].candidate.x == villageStrongholdFixtures[i].results[j].x);
            CHECK(results[j].candidate.z == villageStrongholdFixtures[i].results[j].z);
            CHECK(results[j].searchAttempts == villageStrongholdFixtures[i].results[j].attempts);
            CHECK(results[j].searchAttempts > (j ? results[j-1].searchAttempts : 0));
            BedrockStructureViability *v = &results[j].village;
            CHECK(v->candidate.x == results[j].candidate.x && v->candidate.z == results[j].candidate.z);
            CHECK(v->state == BEDROCK_VIABILITY_POSSIBLE && v->failed == 0);
            CHECK(v->approximate & BEDROCK_CHECK_BIOME_AREA);
            CHECK(v->pending & BEDROCK_CHECK_TERRAIN);
            CHECK(v->checked & BEDROCK_CHECK_CANDIDATE);
            quadrantMask |= 1u << ((results[j].candidate.x < 0 ? 1 : 0)
                | (results[j].candidate.z < 0 ? 2 : 0));
        }
        CHECK(memcmp(generatorBefore, &g, sizeof(g)) == 0);
        if (g.seed == 1)
            for (int j = 0; j < 3; j++) seedOne[j] = results[j].candidate;
        if (g.seed == UINT64_C(0x100000001))
            for (int j = 0; j < 3; j++)
                climateDifference |= seedOne[j].x != results[j].candidate.x
                    || seedOne[j].z != results[j].candidate.z;
        BedrockVillageStronghold repeat[3];
        CHECK(findBedrockVillageStrongholds(&g, budget+10, repeat) == BEDROCK_OK);
        for (int j = 0; j < 3; j++)
        {
            CHECK(repeat[j].candidate.x == results[j].candidate.x);
            CHECK(repeat[j].candidate.z == results[j].candidate.z);
            CHECK(repeat[j].searchAttempts == results[j].searchAttempts);
        }
    }
    CHECK(quadrantMask == 15 && climateDifference);
    BedrockVillageStronghold results[3];
    memset(results, 0xa5, sizeof(results));
    unsigned char saved[sizeof(results)];
    memcpy(saved, results, sizeof(results));
    CHECK(findBedrockVillageStrongholds(NULL, 100, results) == BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockVillageStrongholds(&g, 100, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(findBedrockVillageStrongholds(&g, 100, results) == BEDROCK_INVALID_ARGUMENT);
    CHECK(applyBedrockSeed(&g, DIM_NETHER, 1) == BEDROCK_OK);
    CHECK(findBedrockVillageStrongholds(&g, 100, results) == BEDROCK_UNSUPPORTED);
    CHECK(applyBedrockSeed(&g, DIM_END, 1) == BEDROCK_OK);
    CHECK(findBedrockVillageStrongholds(&g, 100, results) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(saved, results, sizeof(results)) == 0);
    uint64_t java, expected;
    setSeed(&java, 1234);
    expected = java;
    CHECK(applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK);
    CHECK(findBedrockVillageStrongholds(&g, 10000, results) == BEDROCK_OK);
    CHECK(nextLong(&java) == nextLong(&expected));
    return 0;
}

int main(void)
{
    CHECK(testVillageLinked() == 0);
    for (size_t i = 0; i < sizeof(staticStrongholdFixtures)/sizeof(*staticStrongholdFixtures); i++)
      for (int version = 0; version < 2; version++)
    {
        uint64_t hash = UINT64_C(14695981039346656037);
        int count = 0;
        for (int z = -8; z <= 8; z++)
            for (int x = -8; x <= 8; x++)
            {
                int rx = staticStrongholdFixtures[i].x+x;
                int rz = staticStrongholdFixtures[i].z+z;
                Pos p = {123,456};
                int status = getBedrockStaticStrongholdCandidate(version ? MCBE_1_19_0 : MCBE_1_18_30,
                    staticStrongholdFixtures[i].seed, rx, rz, &p);
                CHECK(status == BEDROCK_OK || status == BEDROCK_NO_CANDIDATE);
                hash = mix(hash, status == BEDROCK_OK);
                if (status == BEDROCK_OK)
                {
                    CHECK(p.x % 16 == 0 && p.z % 16 == 0);
                    CHECK(p.x / 16 >= (int64_t)rx * 200 + 50);
                    CHECK(p.x / 16 <= (int64_t)rx * 200 + 149);
                    CHECK(p.z / 16 >= (int64_t)rz * 200 + 50);
                    CHECK(p.z / 16 <= (int64_t)rz * 200 + 149);
                    hash = mix(hash, (uint32_t)p.x);
                    hash = mix(hash, (uint32_t)p.z);
                    count++;
                }
                else CHECK(p.x == 123 && p.z == 456);
                Pos q = {123,456};
                CHECK(getBedrockStaticStrongholdCandidate(version ? MCBE_1_19_0 : MCBE_1_18_30,
                    staticStrongholdFixtures[i].seed ^ UINT64_C(0x8000000100000000),
                    rx, rz, &q) == status);
                CHECK(p.x == q.x && p.z == q.z);
            }
        if (hash != staticStrongholdFixtures[i].hash)
            fprintf(stderr, "static stronghold fixture %zu got=%016" PRIx64
                " expected=%016" PRIx64 "\n", i, hash, staticStrongholdFixtures[i].hash);
        CHECK(hash == staticStrongholdFixtures[i].hash);
        CHECK(count == staticStrongholdFixtures[i].selected);
        CHECK(count > 0 && count < 289);
    }
    Pos p = {123,456};
    CHECK(getBedrockStaticStrongholdCandidate(MCBE_UNDEF, 1, 0, 0, &p) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStaticStrongholdCandidate(MC_1_18_2, 1, 0, 0, &p) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStaticStrongholdCandidate(MCBE_1_18_30, 1, 0, 0, NULL) == BEDROCK_INVALID_ARGUMENT);
    const int extremes[][2] = {{INT_MIN,0},{INT_MAX,0},{0,INT_MIN},{0,INT_MAX}};
    for (size_t i = 0; i < sizeof(extremes)/sizeof(*extremes); i++)
        CHECK(getBedrockStaticStrongholdCandidate(MCBE_1_18_30, 1,
            extremes[i][0],extremes[i][1], &p) == BEDROCK_INVALID_ARGUMENT);
    CHECK(p.x == 123 && p.z == 456);
    // The static-only API must not silently turn generic queries into a
    // partial view of Bedrock's two stronghold placement paths.
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Stronghold, 1, 0, 0, &p) == BEDROCK_UNSUPPORTED);
    CHECK(p.x == 123 && p.z == 456);
    uint64_t java, expected;
    setSeed(&java, 1234);
    expected = java;
    getBedrockStaticStrongholdCandidate(MCBE_1_18_30, 1, 0, 0, &p);
    CHECK(nextLong(&java) == nextLong(&expected));
    puts("Bedrock static and first-three village-linked strongholds match the reference.");
    return 0;
}
