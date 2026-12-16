#include "bedrock_mineshaft.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%s:%d: %s\n", \
    __FILE__, __LINE__, #x); return 1; } } while (0)

typedef struct MineLayoutFixture
{
    uint32_t seed;
    int skip, x, z, count, offsetY;
    uint64_t hash;
    uint32_t nextWord;
} MineLayoutFixture;
#include "bedrock_mineshaft_layout_fixtures.h"

static uint64_t layoutHash(const BedrockMineshaftPiece *pieces, int count)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (int i = 0; i < count; i++)
    {
        const BedrockMineshaftPiece *p = pieces + i;
        const int fields[] = {p->type,p->rotation,p->depth,
            p->min.x,p->min.y,p->min.z,p->max.x,p->max.y,p->max.z,p->sections};
        for (int j = 0; j < 10; j++) for (int byte = 0; byte < 4; byte++)
        {
            hash ^= ((uint32_t)fields[j] >> (byte * 8)) & 255;
            hash *= UINT64_C(1099511628211);
        }
    }
    return hash;
}

static int startSelection(void)
{
    /* Independent NumPy RandomState vectors, not additional game observations. */
    static const struct {
        uint64_t world;
        int x, z;
        uint32_t seed;
        int eligible;
        uint32_t next;
    } cases[] = {
        {1,-156,92,2789127941U,1,3240182346U},
        {0,0,0,0,0,3626093760U},
        {1,1,1,1254308454U,0,1784653519U},
        {1,-1,-1,1254308452U,0,1000481672U},
        {UINT64_C(4294967297),-156,92,2789127941U,1,3240182346U},
        {UINT64_MAX,1000000,-1000000,1451659391U,0,177901058U},
        {42,-1000000,1000000,2360141098U,0,850298215U},
        /* Probability passes, distance fails (60 >= 1). */
        {470,1,1,547368218U,0,3154375804U},
    };
    BedrockRandom rng, expected;
    BedrockMineshaftStart start;
    for (unsigned i = 0; i < sizeof(cases)/sizeof(*cases); i++)
    {
        const int versions[] = {MCBE_1_18_30, MCBE_1_19_0};
        for (unsigned v = 0; v < sizeof(versions)/sizeof(*versions); v++)
        {
            CHECK(getBedrockMineshaftStartModel(versions[v], cases[i].world,
                cases[i].x,cases[i].z,&rng,&start) == BEDROCK_OK);
            CHECK(start.seed == cases[i].seed && start.eligible == cases[i].eligible);
            bedrockSetSeed(&expected,cases[i].seed); bedrockSkip(&expected,3);
            CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
            CHECK(bedrockNextUInt(&rng) == cases[i].next);
        }
    }
    /* Connect world seed to the existing 113-piece overlap fixture without
     * supplying a construction seed or skipping arbitrary words. */
    BedrockMineshaftPiece pieces[1024];
    BedrockMineshaftLayout layout;
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,-156,92,&rng,&start) == BEDROCK_OK);
    CHECK(start.eligible);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){-2494,1474},
        -64,63,&rng,pieces,1024,&layout) == BEDROCK_OK);
    CHECK(layout.count == 113 && layout.offsetY == -61);
    CHECK(layoutHash(pieces,layout.count) == mineLayoutFixtures[9].hash);
    BedrockRandom saved = rng;
    BedrockMineshaftStart old = start;
    CHECK(getBedrockMineshaftStartModel(MCBE_UNDEF,1,0,0,&rng,&start) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,INT_MIN,0,&rng,&start) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,0,INT_MAX,&rng,&start) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,1000001,0,&rng,&start) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,0,-1000001,&rng,&start) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,0,0,NULL,&start) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,1,0,0,&rng,NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&rng,&saved,sizeof(rng)) == 0);
    CHECK(memcmp(&start,&old,sizeof(start)) == 0);
    return 0;
}

static int layoutConstruction(void)
{
    BedrockMineshaftPiece pieces[1024];
    for (unsigned sample = 0; sample < sizeof(mineLayoutFixtures) / sizeof(*mineLayoutFixtures); sample++)
      for (int version = 0; version < 2; version++)
    {
        const MineLayoutFixture *f = mineLayoutFixtures + sample;
        BedrockRandom rng, expected;
        BedrockMineshaftLayout layout;
        bedrockSetSeed(&rng, f->seed); bedrockSkip(&rng, f->skip); expected = rng;
        CHECK(buildBedrockMineshaftLayoutModel(version ? MCBE_1_19_0 : MCBE_1_18_30, (Pos){f->x,f->z},
            -64,63,&rng,pieces,1024,&layout) == BEDROCK_OK);
        if (layout.count != f->count || layout.offsetY != f->offsetY)
            fprintf(stderr,"layout sample %u: count %d/%d offset %d/%d\n",
                sample,layout.count,f->count,layout.offsetY,f->offsetY);
        CHECK(layout.count == f->count && layout.offsetY == f->offsetY);
        CHECK(layoutHash(pieces,layout.count) == f->hash);
        bedrockSkip(&expected,layout.draws);
        CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
        CHECK(bedrockNextUInt(&rng) == f->nextWord);
        CHECK(pieces[0].type == BEDROCK_MINE_ROOM && pieces[0].min.y == 50 + layout.offsetY);
        for (int i = 0; i < layout.count; i++)
        {
            const BedrockMineshaftPiece *p = pieces + i;
            CHECK(p->depth >= 0 && p->depth <= 9);
            CHECK(p->min.x >= layout.min.x && p->min.y >= layout.min.y && p->min.z >= layout.min.z);
            CHECK(p->max.x <= layout.max.x && p->max.y <= layout.max.y && p->max.z <= layout.max.z);
            if (p->type == BEDROCK_MINE_CORRIDOR)
            {
                CHECK(p->sections >= 1 && p->sections <= 4);
                CHECK(!p->hasRails || !p->hasSpider);
            }
            else CHECK(!p->sections && !p->hasRails && !p->hasSpider);
            for (int j = 0; j < i; j++)
            {
                const BedrockMineshaftPiece *q = pieces + j;
                CHECK(p->min.x > q->max.x || p->max.x < q->min.x ||
                    p->min.y > q->max.y || p->max.y < q->min.y ||
                    p->min.z > q->max.z || p->max.z < q->min.z);
            }
        }
        // A buffer that fits the complete layout must behave like a larger
        // one, even when later child attempts collide with existing pieces.
        BedrockMineshaftPiece exact[1024];
        BedrockMineshaftLayout exactLayout;
        bedrockSetSeed(&rng, f->seed); bedrockSkip(&rng, f->skip);
        CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30, (Pos){f->x,f->z},
            -64,63,&rng,exact,f->count,&exactLayout) == BEDROCK_OK);
        CHECK(exactLayout.count == layout.count && exactLayout.draws == layout.draws);
        CHECK(exactLayout.offsetY == layout.offsetY);
        CHECK(memcmp(exact,pieces,f->count * sizeof(*pieces)) == 0);
        CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
        CHECK(bedrockNextUInt(&rng) == f->nextWord);

        // One fewer slot must fail without exposing partial construction.
        BedrockRandom savedState;
        BedrockMineshaftLayout savedLayout;
        bedrockSetSeed(&rng, f->seed); bedrockSkip(&rng, f->skip);
        savedState = rng;
        memset(&exactLayout,0xa5,sizeof(exactLayout));
        memcpy(&savedLayout,&exactLayout,sizeof(savedLayout));
        CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30, (Pos){f->x,f->z},
            -64,63,&rng,exact,f->count-1,&exactLayout) == BEDROCK_INSUFFICIENT_CAPACITY);
        CHECK(memcmp(exact,pieces,f->count * sizeof(*pieces)) == 0);
        CHECK(memcmp(&exactLayout,&savedLayout,sizeof(savedLayout)) == 0);
        CHECK(memcmp(&rng,&savedState,sizeof(rng)) == 0);
    }
    // Last fixture: reference-guided overlap layout, now built locally.
    CHECK(pieces[96].type == BEDROCK_MINE_CORRIDOR && pieces[96].rotation == 3);
    CHECK(pieces[96].min.x == -2526 && pieces[96].min.y == -8 && pieces[96].min.z == 1434);
    CHECK(pieces[96].max.x == -2507 && pieces[96].max.y == -6 && pieces[96].max.z == 1436);
    CHECK(pieces[96].sections == 4 && pieces[96].hasRails && !pieces[96].hasSpider);
    CHECK(pieces[98].type == BEDROCK_MINE_CROSSING && pieces[98].min.y == -8);

    BedrockRandom rng, savedRng;
    BedrockMineshaftLayout out, savedOut;
    BedrockMineshaftPiece savedPieces[1024];
    bedrockSetSeed(&rng,1); savedRng = rng;
    memset(pieces,0xa5,sizeof(pieces)); memcpy(savedPieces,pieces,sizeof(pieces));
    memset(&out,0xa5,sizeof(out)); memcpy(&savedOut,&out,sizeof(out));
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,pieces,1,&out) == BEDROCK_INSUFFICIENT_CAPACITY);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,pieces,82,&out) == BEDROCK_INSUFFICIENT_CAPACITY);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_UNDEF,(Pos){0,0},-64,63,&rng,pieces,1024,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){INT_MIN,0},-64,63,&rng,pieces,1024,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,pieces,0,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,pieces,4097,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},63,-64,&rng,pieces,1024,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,NULL,pieces,1024,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,NULL,1024,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,pieces,1024,NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&rng,&savedRng,sizeof(rng)) == 0);
    rng.index = 625;
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){0,0},-64,63,&rng,pieces,1024,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index == 625);
    CHECK(memcmp(pieces,savedPieces,sizeof(pieces)) == 0);
    CHECK(memcmp(&out,&savedOut,sizeof(out)) == 0);
    return 0;
}

static int supportStages(void)
{
    /* Independent NumPy MT19937 words, including a twist between beam and
     * torch draws. RVAs/branch provenance are in docs/bedrock-mineshafts.md.
     * The overlap stream entries are explicit inputs, not predicted entries.
     */
    static const struct {
        uint32_t seed, skip, raw[3];
        int beam, before, after, draws;
    } cases[] = {
        {0, 0, {2357136044U, 2546248239U, 3071714933U}, 0, 0, 0, 1},
        {1, 0, {1791095845U, 4282876139U, 3093770124U}, 1, 0, 0, 3},
        {42, 623, {1077437785U, 108880612U, 791707097U}, 1, 1, 0, 3},
        {1846776050U, 3009, {2026067085U, 1208869436U, 3626985090U}, 1, 0, 0, 3},
        {1846776050U, 3030, {3296279280U, 2999510755U, 3078498381U}, 0, 0, 0, 1},
    };
    for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); i++)
    {
        BedrockRandom rng, expected, words;
        bedrockSetSeed(&rng, cases[i].seed);
        bedrockSkip(&rng, cases[i].skip);
        expected = words = rng;
        for (int j = 0; j < 3; j++)
            CHECK(bedrockNextUInt(&words) == cases[i].raw[j]);
        BedrockMineshaftSupport out;
        CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, 0, &rng, &out) == BEDROCK_OK);
        CHECK(!out.present && !out.fullBeam && !out.torchBefore && !out.torchAfter && !out.draws);
        CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
        CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, 1, &rng, &out) == BEDROCK_OK);
        CHECK(out.present && out.fullBeam == cases[i].beam);
        CHECK(out.torchBefore == cases[i].before && out.torchAfter == cases[i].after);
        CHECK(out.draws == (uint32_t)cases[i].draws);
        bedrockSkip(&expected, out.draws);
        CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
    }
    return 0;
}

static int heightStage(void)
{
    /* Inclusive bounds 30..59 -> height 30 -> initial top -29.
     * Available range is 82, sampled from one raw word, not a 31-bit word. */
    const uint32_t seeds[] = {0, 1, 42, UINT32_MAX};
    const int tops[] = {13, -8, -29, -10};
    for (int i = 0; i < 4; i++)
    {
        BedrockRandom rng, expected;
        BedrockMineshaftHeight out;
        bedrockSetSeed(&rng, seeds[i]);
        expected = rng;
        CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, 30, 59, -64, 63,
            &rng, &out) == BEDROCK_OK);
        CHECK(out.maxY == tops[i] && out.minY == tops[i] - 29);
        CHECK(out.offsetY == tops[i] - 59 && out.draws == 1);
        bedrockNextUInt(&expected);
        CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
    }
    BedrockRandom rng, expected;
    BedrockMineshaftHeight out;
    bedrockSetSeed(&rng, 42);
    expected = rng;
    /* Equality with limit and an over-tall structure must NOT draw. */
    for (int top = 111; top <= 112; top++)
    {
        CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, 0, top, -64, 63,
            &rng, &out) == BEDROCK_OK);
        CHECK(out.minY == -58 && out.maxY == top - 58 && out.offsetY == -58 && !out.draws);
        CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
    }
    /* Range of one still consumes a word although its remainder is zero. */
    CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, 0, 110, -64, 63,
        &rng, &out) == BEDROCK_OK);
    CHECK(out.maxY == 52 && out.draws == 1);
    bedrockNextUInt(&expected);
    CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
    return 0;
}

static int heightRejection(void)
{
    static const struct { int y, chunk, height, rejected; } cases[] = {
        {-65, 0, 127, 0}, {-64, 0, 127, 1}, {-64, 1, 127, 0},
        {-5, 1, 127, 0}, {62, 1, 127, 0}, {63, 1, 127, 1},
        {319, 1, 384, 0}, {320, 1, 384, 1}, {INT_MAX, 0, 127, 1},
        {INT_MIN, 0, 127, 0}, {-64, 1, 0, 1}, {-64, 1, -1, 1},
    };
    int out;
    for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); i++)
      for (int version = 0; version < 2; version++)
    {
        CHECK(getBedrockMineshaftHeightRejectionModel(version ? MCBE_1_19_0 : MCBE_1_18_30, cases[i].y,
            -64, 320, cases[i].chunk, (int16_t)cases[i].height, &out) == BEDROCK_OK);
        CHECK(out == cases[i].rejected);
    }
    // Native uses a signed 16-bit relative-height comparison.
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_1_18_30, 0,
        -32768, 32767, 1, 127, &out) == BEDROCK_OK && out == 0);
    out = 42;
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_UNDEF, 0, -64, 320, 1, 127, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_1_18_30, 0, -64, 320, 2, 127, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_1_18_30, 0, -32769, 320, 1, 127, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_1_18_30, 0, -64, 32768, 1, 127, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_1_18_30, 0, 320, 320, 1, 127, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockMineshaftHeightRejectionModel(MCBE_1_18_30, 0, -64, 320, 1, 127, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(out == 42);
    return 0;
}

static int railCorridor(void)
{
    BedrockRandom rng, expected;
    BedrockMineshaftRailEnvironment env = {4, 12, UINT32_MAX, 0xfffc0, 0};
    BedrockMineshaftRailRng out;
    bedrockSetSeed(&rng, 1846776050U);
    bedrockSkip(&rng, 2949);
    expected = rng;
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &env, &rng, &out) == BEDROCK_OK);
    CHECK(out.draws == 112);
    CHECK(!out.supports[0].present && !out.supports[1].present);
    CHECK(out.supports[2].fullBeam && out.supports[3].fullBeam);
    CHECK(!out.supports[2].torchBefore && !out.supports[2].torchAfter);
    CHECK(!out.supports[3].torchBefore && !out.supports[3].torchAfter);
    // Independent NumPy replay; rail bits additionally match all saved rail
    // AND air cells. Web successes remain subject to block-write predicates.
    CHECK(out.ceilingRollMask == UINT64_C(0x6fdff7eead7ff9f));
    CHECK(out.webRollMask == UINT32_C(0x48800240));
    CHECK(out.railRollMask == UINT32_C(0xd0b00));
    /* The 1.19 phase order and probabilities are checked separately against
     * the installed executable. This fixture checks the exposed RNG model;
     * the saved rail observations themselves came from a 1.18 world. */
    BedrockRandom cityRng = expected;
    BedrockMineshaftRailRng cityOut;
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_19_0, &env, &cityRng, &cityOut) == BEDROCK_OK);
    CHECK(cityOut.draws == 112 && cityOut.ceilingRollMask == UINT64_C(0x6fdff7eead7ff9f));
    CHECK(cityOut.webRollMask == UINT32_C(0x48800240) && cityOut.railRollMask == UINT32_C(0xd0b00));
    CHECK(cityOut.supports[2].fullBeam && cityOut.supports[3].fullBeam);
    CHECK(memcmp(&cityRng, &rng, sizeof(rng)) == 0);
    bedrockSkip(&expected, 112);
    CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);

    // Sparse eligibility: no roofs/webs, only one rail. Its raw word at 628
    // is 3590507286 (>0.7, <0.9). Height rejection changes the probability,
    // never the number of draws; the ceiling spans the MT twist at word 624.
    env = (BedrockMineshaftRailEnvironment){1, 0, 0, 1, 0};
    for (int high = 0; high < 2; high++)
    {
        bedrockSetSeed(&rng, 42);
        bedrockSkip(&rng, 613);
        expected = rng;
        env.railHighChanceMask = high;
        CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &env, &rng, &out) == BEDROCK_OK);
        CHECK(out.draws == 16 && !out.webRollMask && out.railRollMask == (uint32_t)high);
        CHECK(!out.supports[1].present && !out.supports[2].present && !out.supports[3].present);
        bedrockSkip(&expected, 16);
        CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
    }
    // A completely ineligible corridor still consumes all ceiling floats.
    env.railEligibleMask = env.railHighChanceMask = 0;
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &env, &rng, &out) == BEDROCK_OK);
    CHECK(out.draws == 15 && !out.railRollMask);

    BedrockMineshaftRailRng savedOut = out;
    expected = rng;
    const BedrockMineshaftRailEnvironment invalid[] = {
        {0, 0, 0, 0, 0}, {5, 0, 0, 0, 0}, {1, 2, 0, 0, 0},
        {1, 0, 256, 0, 0}, {1, 0, 0, 32, 0}, {1, 0, 0, 0, 1},
    };
    for (unsigned i = 0; i < sizeof(invalid) / sizeof(*invalid); i++)
        CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &invalid[i], &rng, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_UNDEF, &env, &rng, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, NULL, &rng, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &env, NULL, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &env, &rng, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&rng, &expected, sizeof(rng)) == 0);
    rng.index = 625;
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30, &env, &rng, &out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index == 625 && memcmp(&out, &savedOut, sizeof(out)) == 0);
    return 0;
}

static int errors(void)
{
    BedrockRandom rng, saved;
    BedrockMineshaftHeight height, oldHeight;
    BedrockMineshaftSupport support, oldSupport;
    bedrockSetSeed(&rng, 42);
    saved = rng;
    memset(&height, 0xa5, sizeof(height)); oldHeight = height;
    memset(&support, 0xa5, sizeof(support)); oldSupport = support;
    const int args[][4] = {
        {2, 1, -64, 63}, {0, 10, -32769, 63}, {0, 10, 32763, 32767},
        {0, 10, -64, 32768}, {0, 10, -64, -64},
        {INT_MIN, INT_MAX, -64, 63}, {INT_MAX, INT_MAX, -64, 63},
    };
    for (unsigned i = 0; i < sizeof(args) / sizeof(*args); i++)
        CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, args[i][0], args[i][1],
            args[i][2], args[i][3], &rng, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftHeightModel(MCBE_UNDEF, 0, 10, -64, 63, &rng, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, 0, 10, -64, 63, NULL, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, 0, 10, -64, 63, &rng, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftSupportRngModel(MCBE_UNDEF, 1, &rng, &support) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, 2, &rng, &support) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, -1, &rng, &support) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, 1, NULL, &support) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, 1, &rng, NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&rng, &saved, sizeof(rng)) == 0);
    rng.index = 625;
    CHECK(rollBedrockMineshaftHeightModel(MCBE_1_18_30, 0, 10, -64, 63, &rng, &height) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, 1, &rng, &support) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index == 625);
    CHECK(memcmp(&height, &oldHeight, sizeof(height)) == 0);
    CHECK(memcmp(&support, &oldSupport, sizeof(support)) == 0);
    return 0;
}

static int spiderPhases(void)
{
    BedrockRandom rng, expected;
    uint64_t masks[2] = {0,0};
    uint32_t draws = 0;
    int attempted = -1, offset = -1;
    bedrockSetSeed(&rng,42);
    CHECK(rollBedrockAncientCityPriorSpiderInteriorModel(MCBE_1_19_0,1,
        &rng,masks,&draws) == BEDROCK_OK);
    /* NumPy MT19937 float32 vector, generated independently. */
    CHECK(draws == 30 && masks[0] == UINT64_C(0x1c32bfc9) && masks[1] == 0);
    CHECK(rollBedrockAncientCityPriorSpiderSpawnerAttemptModel(MCBE_1_19_0,0,
        &rng,&attempted,&offset) == BEDROCK_OK && attempted == 1 && offset == 0);
    CHECK(bedrockNextUInt(&rng) == 2652062880U);
    expected = rng;
    CHECK(rollBedrockAncientCityPriorSpiderSpawnerAttemptModel(MCBE_1_19_0,1,
        &rng,&attempted,&offset) == BEDROCK_OK && attempted == 0 && offset == 0);
    CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
    draws = 99; masks[0] = 77; masks[1] = 88;
    CHECK(rollBedrockAncientCityPriorSpiderInteriorModel(MCBE_1_19_0,5,
        &rng,masks,&draws) == BEDROCK_INVALID_ARGUMENT);
    CHECK(draws == 99 && masks[0] == 77 && masks[1] == 88 && memcmp(&rng,&expected,sizeof(rng)) == 0);

    BedrockMineshaftRailEnvironment env = {1,0,0,0,0};
    BedrockAncientCityPriorCorridorRng corridor, savedCorridor;
    bedrockSetSeed(&rng,42);
    CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,&env,0,1,-1,
        &rng,&corridor) == BEDROCK_OK);
    CHECK(corridor.base.draws == 46 && corridor.base.ceilingRollMask == UINT64_C(0x3ffb));
    CHECK(corridor.spiderInteriorMask[0] == UINT64_C(0x3dfab865) && corridor.spiderInteriorMask[1] == 0);
    CHECK(corridor.spawnerAttemptMask == 1 && corridor.spawnerOffsets[0] == 2);
    CHECK(bedrockNextUInt(&rng) == 1573512143U);
    /* Four sections cross the 64-bit roll-mask boundary; the third attempt
     * succeeds, so the fourth section consumes no spawner-position word. */
    env = (BedrockMineshaftRailEnvironment){4,0,0,0,0};
    bedrockSetSeed(&rng,1);
    CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,&env,0,1,2,
        &rng,&corridor) == BEDROCK_OK);
    CHECK(corridor.base.draws == 183 && corridor.base.ceilingRollMask == UINT64_C(0xbd0f2df7bf5ff75));
    CHECK(corridor.spiderInteriorMask[0] == UINT64_C(0x7b5fd3f6fb838ee7) &&
          corridor.spiderInteriorMask[1] == UINT64_C(0xa93608e79e66de));
    CHECK(corridor.spawnerAttemptMask == 7 && corridor.spawnerOffsets[0] == 1 &&
          corridor.spawnerOffsets[1] == 2 && corridor.spawnerOffsets[2] == 0);
    CHECK(bedrockNextUInt(&rng) == 275167074U);
    bedrockSetSeed(&rng,42); expected = rng;
    BedrockMineshaftRailRng rail;
    env = (BedrockMineshaftRailEnvironment){1,1,255,31,5};
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_19_0,&env,&expected,&rail) == BEDROCK_OK);
    CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,&env,1,0,-1,
        &rng,&corridor) == BEDROCK_OK);
    CHECK(memcmp(&corridor.base,&rail,sizeof(rail)) == 0 && memcmp(&rng,&expected,sizeof(rng)) == 0);
    savedCorridor = corridor;
    CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,&env,1,1,-1,
        &rng,&corridor) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&corridor,&savedCorridor,sizeof(corridor)) == 0 && memcmp(&rng,&expected,sizeof(rng)) == 0);
    return 0;
}

static int cityOverlapReplay(void)
{
    /* Conditional replay for seed 1's second city. The piece layout is
     * reference-guided; roof blocks and height maps are post-generation SST
     * observations, not proof of the placement-time environment. */
    BedrockRandom construction, population;
    BedrockMineshaftStart start;
    BedrockMineshaftPiece pieces[4096];
    BedrockMineshaftLayout layout;
    CHECK(getBedrockMineshaftStartModel(MCBE_1_19_0,1,203,-271,
        &construction,&start) == BEDROCK_OK && start.eligible);
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_19_0,(Pos){3250,-4334},
        -64,63,&construction,pieces,4096,&layout) == BEDROCK_OK);
    const int indices[] = {14,180,181,193,194,195};
    const int types[] = {BEDROCK_MINE_CORRIDOR,BEDROCK_MINE_CORRIDOR,
        BEDROCK_MINE_CORRIDOR,BEDROCK_MINE_CROSSING,
        BEDROCK_MINE_CORRIDOR,BEDROCK_MINE_CROSSING};
    for (int i=0;i<6;i++)
    {
        BedrockMineshaftPiece *p=pieces+indices[i];
        CHECK(p->type==types[i] && p->min.x<=3199 && p->max.x>=3184 &&
              p->min.z<=-4321 && p->max.z>=-4336);
    }
    CHECK(pieces[14].hasRails && !pieces[14].hasSpider && pieces[14].sections==3);
    CHECK(!pieces[180].hasRails && !pieces[180].hasSpider && pieces[180].sections==2);
    CHECK(!pieces[181].hasRails && !pieces[181].hasSpider && pieces[181].sections==2);
    CHECK(!pieces[194].hasRails && !pieces[194].hasSpider && pieces[194].sections==2);
    uint32_t populationSeed;
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,1,199,-271,
        &populationSeed) == BEDROCK_OK && populationSeed==1611245803U);
    bedrockSetSeed(&population,populationSeed);
    const BedrockMineshaftRailEnvironment environments[] = {
        {3,7,0xffffff,0x7c00,0}, {2,3,0xffff,0,0},
        {2,2,0xffff,0,0}, {2,3,0xffff,0,0},
    };
    const int rails[] = {1,0,0,0};
    const int exits[] = {81,133,180,232};
    unsigned draws=0;
    for (int i=0;i<4;i++)
    {
        BedrockAncientCityPriorCorridorRng out;
        CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,
            &environments[i],rails[i],0,-1,&population,&out) == BEDROCK_OK);
        /* Saved rail/air pattern at local Z 10..14 independently agrees with
         * the corresponding in-chunk draws, assuming the saved floor/height. */
        if (i==0) CHECK(out.base.railRollMask==UINT32_C(0x6800));
        draws+=out.base.draws;
        CHECK(draws==(unsigned)exits[i]);
    }
    CHECK((uint32_t)bedrockNextInt31(&population)==1382032883U);

    /* A second chunk: two lower-corridor rail patterns independently match
     * when start (203,-271) is processed first. Saved terrain and ordering
     * are still conditional; the later chest offset is not reproduced. */
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,1,199,-272,
        &populationSeed) == BEDROCK_OK && populationSeed==3764775028U);
    bedrockSetSeed(&population,populationSeed);
    const BedrockMineshaftRailEnvironment lower[] = {
        {4,7,UINT32_MAX,0xff800,0}, {3,7,0xffffff,0x3ff,0},
        {2,3,0xffff,0,0}, {3,7,0xffffff,0,0},
    };
    const int lowerIndices[] = {13,14,21,22};
    const int lowerExits[] = {108,194,246,322};
    draws=0;
    for (int i=0;i<4;i++)
    {
        BedrockMineshaftPiece *p=pieces+lowerIndices[i];
        CHECK(p->type==BEDROCK_MINE_CORRIDOR && p->sections==lower[i].sections &&
              p->hasRails==(i<2) && !p->hasSpider);
        BedrockAncientCityPriorCorridorRng out;
        CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,
            &lower[i],i<2,0,-1,&population,&out)==BEDROCK_OK);
        if (i==0) CHECK(out.base.railRollMask==UINT32_C(0x7f000));
        if (i==1) CHECK(out.base.railRollMask==UINT32_C(0x265));
        draws+=out.base.draws;
        CHECK(draws==(unsigned)lowerExits[i]);
    }
    /* If the web probes in chunk (197,-272) are unavailable, the last two
     * web attempts are skipped. The saved roof masks remain all present. */
    BedrockRandom afterLower=population;
    const BedrockMineshaftRailEnvironment upperMissingNeighbor[] = {
        {4,15,UINT32_MAX,0,0}, {4,15,0x3fffffff,7,0},
    };
    const int missingNeighborExits[] = {422,527};
    for (int i=0;i<2;i++)
    {
        BedrockAncientCityPriorCorridorRng out;
        CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,
            &upperMissingNeighbor[i],1,0,-1,&population,&out)==BEDROCK_OK);
        if (i==1) CHECK(out.base.railRollMask==UINT32_C(3));
        draws+=out.base.draws;
        CHECK(draws==(unsigned)missingNeighborExits[i]);
    }
    CHECK((uint32_t)bedrockNextInt31(&population)==275800251U);
    population=afterLower; draws=322;
    /* One of four hypothetical upper roof-mask pairs matching the saved
     * rail pattern and chest seed. Saved blocks currently show all roofs;
     * these placement-time masks are not independently established. */
    const BedrockMineshaftRailEnvironment upper[] = {
        {4,13,UINT32_MAX,0,0}, {4,7,UINT32_MAX,7,0},
    };
    const int upperExits[] = {423,527};
    for (int i=0;i<2;i++)
    {
        BedrockAncientCityPriorCorridorRng out;
        CHECK(rollBedrockAncientCityPriorCorridorRngModel(MCBE_1_19_0,
            &upper[i],1,0,-1,&population,&out)==BEDROCK_OK);
        if (i==1) CHECK(out.base.railRollMask==UINT32_C(3));
        draws+=out.base.draws;
        CHECK(draws==(unsigned)upperExits[i]);
    }
    CHECK((uint32_t)bedrockNextInt31(&population)==275800251U);
    return 0;
}

int main(void)
{
    CHECK(startSelection() == 0);
    CHECK(supportStages() == 0);
    CHECK(heightStage() == 0);
    CHECK(heightRejection() == 0);
    CHECK(railCorridor() == 0);
    CHECK(spiderPhases() == 0);
    CHECK(cityOverlapReplay() == 0);
    CHECK(layoutConstruction() == 0);
    CHECK(errors() == 0);
    puts("Bedrock mineshaft explicit RNG stages passed");
    return 0;
}
