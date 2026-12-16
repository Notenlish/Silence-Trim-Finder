#include "bedrock_stronghold.h"
#include <stdio.h>
#include <string.h>

typedef struct EligibilityFixture
{
    uint64_t seed;
    int policy;
    Pos chunks[3], last;
    uint32_t attempts, queries, calls;
    uint64_t trace;
    uint32_t next;
} EligibilityFixture;
#include "bedrock_stronghold_eligibility_fixtures.h"

typedef struct Acceptance { int policy, calls; uint64_t trace; } Acceptance;
static int accept(void *opaque, Pos chunk, int *accepted)
{
    Acceptance *a = opaque;
    a->calls++;
    a->trace = (a->trace ^ (uint32_t)chunk.x) * UINT64_C(1099511628211);
    a->trace = (a->trace ^ (uint32_t)chunk.z) * UINT64_C(1099511628211);
    if (a->policy == 4) return BEDROCK_UNSUPPORTED;
    if (a->policy == 5) { *accepted = 2; return BEDROCK_OK; }
    *accepted = a->policy == 0 || (a->policy == 2 && a->calls > 7)
        || (a->policy == 3 && (chunk.x + chunk.z) % 3 == 0)
        || (a->policy >= 6 && a->calls <= a->policy - 5);
    return BEDROCK_OK;
}

static int testWorldEstimate(void)
{
    // Model integration snapshots; synthetic vectors above remain separate.
    // These do not establish native biome, height or world-start parity.
    static const struct {
        uint64_t seed;
        Pos chunks[3], last;
        uint32_t attempts, queries, candidates, next;
    } cases[] = {
        {0,{{-221,118},{352,-62},{-254,-358}},{-254,-358},95,24027,18,2928425270U},
        {1,{{-158,85},{-228,-158},{46,-501}},{46,-501},113,28502,28,3458533170U},
        {42,{{6,-93},{43,-112},{16,125}},{16,125},21,5171,6,455302677U},
        {UINT64_C(4294967297),{{-158,85},{-231,44},{-462,-50}},{-462,-50},103,26129,21,1763239625U},
    };
    BedrockGenerator g;
    if (setupBedrockGenerator(&g, MCBE_1_18_30, 0) != BEDROCK_OK) return 1;
    BedrockRandom rng;
    BedrockStrongholdEligibility out;
    for (size_t i = 0; i < sizeof(cases)/sizeof(*cases); i++)
    {
        if (applyBedrockSeed(&g, DIM_OVERWORLD, cases[i].seed) != BEDROCK_OK
            || initializeBedrockStrongholdEligibilityEstimate(&g, &rng, &out) != BEDROCK_OK
            || out.count != 3 || out.attempts != cases[i].attempts
            || out.villageQueries != cases[i].queries
            || out.candidateQueries != cases[i].candidates
            || memcmp(out.chunks, cases[i].chunks, sizeof(out.chunks))
            || memcmp(&out.lastQuery, &cases[i].last, sizeof(Pos))
            || bedrockNextUInt(&rng) != cases[i].next) return 1;
    }
    BedrockRandom beforeRng = rng;
    BedrockStrongholdEligibility before = out;
    if (initializeBedrockStrongholdEligibilityEstimate(NULL, &rng, &out)
            != BEDROCK_INVALID_ARGUMENT
        || initializeBedrockStrongholdEligibilityEstimate(&g, NULL, &out)
            != BEDROCK_INVALID_ARGUMENT
        || initializeBedrockStrongholdEligibilityEstimate(&g, &rng, NULL)
            != BEDROCK_INVALID_ARGUMENT) return 1;
    if (applyBedrockSeed(&g, DIM_END, 1) != BEDROCK_OK
        || initializeBedrockStrongholdEligibilityEstimate(&g, &rng, &out)
            != BEDROCK_UNSUPPORTED
        || memcmp(&rng, &beforeRng, sizeof(rng))
        || memcmp(&out, &before, sizeof(out))) return 1;
    return 0;
}

static int testPriorCityStronghold(void)
{
    BedrockStrongholdEligibility list = {0};
    int selected = -1;
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){66,76},&list,&selected) != BEDROCK_OK || selected != 1)
        return 1;
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){66,77},&list,&selected) != BEDROCK_OK || selected != 0)
        return 1;
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){0,0},&list,&selected) != BEDROCK_OK || selected != 0)
        return 1;
    /* Native 32-bit squared distance is negative after wrapping here. */
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){50000,0},&list,&selected) != BEDROCK_OK || selected != 0)
        return 1;
    /* A linked entry wins even within the static path's exclusion radius. */
    list.count = 1; list.chunks[0] = (Pos){0,0};
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){0,0},&list,&selected) != BEDROCK_OK || selected != 1)
        return 1;
    selected = 7; list.count = 4;
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){0,0},&list,&selected) != BEDROCK_INVALID_ARGUMENT || selected != 7)
        return 1;
    list.count = 0;
    if (checkBedrockAncientCityPriorStrongholdStartModel(MCBE_1_19_0,1,
            (Pos){1875001,0},&list,&selected) != BEDROCK_INVALID_ARGUMENT || selected != 7)
        return 1;
    return 0;
}

int main(void)
{
    if (testPriorCityStronghold()) return 1;
    for (size_t i = 0; i < sizeof(eligibilityFixtures)/sizeof(*eligibilityFixtures); i++)
      for (int version = 0; version < 2; version++)
    {
        const EligibilityFixture *f = &eligibilityFixtures[i];
        Acceptance a = {f->policy, 0, UINT64_C(14695981039346656037)};
        BedrockRandom rng, expected;
        BedrockStrongholdEligibility out;
        int status = initializeBedrockStrongholdEligibilityModel(version ? MCBE_1_19_0 : MCBE_1_18_30,
            f->seed, accept, &a, &rng, &out);
        int count = f->policy == 1 ? 0 : f->policy >= 6 ? f->policy - 5 : 3;
        int rx = f->last.x / 34 - (f->last.x < 0 && f->last.x % 34 != 0);
        int rz = f->last.z / 34 - (f->last.z < 0 && f->last.z % 34 != 0);
        bedrockSetSeed(&expected, bedrockRegionSeed(f->seed, rx, rz, 10387312));
        bedrockSkip(&expected, 4);
        if (status != BEDROCK_OK || out.count != count
            || memcmp(out.chunks, f->chunks, sizeof(f->chunks))
            || memcmp(&out.lastQuery, &f->last, sizeof(Pos))
            || out.attempts != f->attempts || out.villageQueries != f->queries
            || out.candidateQueries != f->calls || a.calls != (int)f->calls
            || a.trace != f->trace || memcmp(&rng, &expected, sizeof(rng))
            || bedrockNextUInt(&rng) != f->next)
        {
            fprintf(stderr, "cold eligibility fixture %zu failed (%d, %u/%u queries, %d calls)\n",
                i, status, out.villageQueries, f->queries, a.calls);
            return 1;
        }
    }
    BedrockRandom rng, original;
    bedrockSetSeed(&rng, 123);
    original = rng;
    BedrockStrongholdEligibility out, before;
    memset(&out, 0xa5, sizeof(out));
    before = out;
    for (int policy = 4; policy <= 5; policy++)
    {
        Acceptance a = {policy, 0, 0};
        int status = initializeBedrockStrongholdEligibilityModel(MCBE_1_18_30,
            1, accept, &a, &rng, &out);
        if (status != (policy == 4 ? BEDROCK_UNSUPPORTED : BEDROCK_INVALID_ARGUMENT)
            || memcmp(&rng, &original, sizeof(rng)) || memcmp(&out, &before, sizeof(out)))
            return 1;
    }
    if (initializeBedrockStrongholdEligibilityModel(-1, 1, accept, NULL, &rng, &out)
            != BEDROCK_INVALID_ARGUMENT
        || initializeBedrockStrongholdEligibilityModel(MCBE_1_18_30, 1, NULL, NULL, &rng, &out)
            != BEDROCK_INVALID_ARGUMENT
        || initializeBedrockStrongholdEligibilityModel(MCBE_1_18_30, 1, accept, NULL, NULL, &out)
            != BEDROCK_INVALID_ARGUMENT
        || initializeBedrockStrongholdEligibilityModel(MCBE_1_18_30, 1, accept, NULL, &rng, NULL)
            != BEDROCK_INVALID_ARGUMENT
        || memcmp(&rng, &original, sizeof(rng)) || memcmp(&out, &before, sizeof(out)))
        return 1;
    if (testWorldEstimate()) return 1;
    puts("30 synthetic native schedule vectors and four world-estimate integrations passed");
    return 0;
}
