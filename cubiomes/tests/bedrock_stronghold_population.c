#include "bedrock_stronghold.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s\n", \
    __FILE__,__LINE__,#x); return 1; } } while (0)

typedef struct PopulationFixture
{
    uint32_t seed;
    int skip,type,variant;
    uint32_t chestMask;
    Pos3 size;
    uint32_t draws,shellDraws;
    uint64_t shellHash,detailHash,webs[9];
    uint16_t eyes;
    uint8_t torches;
    uint32_t loot[2],next;
} PopulationFixture;
#include "bedrock_stronghold_population_fixtures.h"

static uint64_t hashBytes(const uint8_t *bytes, size_t count)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < count; i++) { hash ^= bytes[i]; hash *= UINT64_C(1099511628211); }
    return hash;
}

static BedrockStrongholdPiece makePiece(int type, int variant, Pos3 size, int rotation)
{
    BedrockStrongholdPiece p = {0};
    p.type = type; p.variant = variant; p.rotation = rotation;
    p.min = (Pos3){-100,20,100};
    p.max = (Pos3){p.min.x+(rotation & 1 ? size.z : size.x)-1,
        p.min.y+size.y-1,p.min.z+(rotation & 1 ? size.x : size.z)-1};
    p.entranceRoll = type == BEDROCK_SH_START || type == BEDROCK_SH_PORTAL_ROOM ||
        type == BEDROCK_SH_SMALL_CORRIDOR ? -1 : 0;
    return p;
}

static int vectors(void)
{
    for (unsigned i = 0; i < sizeof(populationFixtures)/sizeof(*populationFixtures); i++)
        for (int rotation = 0; rotation < 4; rotation++)
        {
            const PopulationFixture *f = populationFixtures+i;
            BedrockStrongholdPiece p = makePiece(f->type,f->variant,f->size,rotation);
            BedrockRandom rng, expected;
            bedrockSetSeed(&rng,f->seed); bedrockSkip(&rng,f->skip); expected = rng;
            BedrockStrongholdPieceRng out;
            CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,f->chestMask,&rng,&out) == BEDROCK_OK);
            CHECK(memcmp(&out.shellSize,&f->size,sizeof(f->size)) == 0);
            CHECK(out.draws == f->draws && out.shellDraws == f->shellDraws);
            size_t volume = (size_t)f->size.x*f->size.y*f->size.z;
            CHECK(hashBytes(out.stones,volume) == f->shellHash);
            CHECK(out.detailDraws == (f->type == BEDROCK_SH_PORTAL_ROOM ? 108u :
                f->type == BEDROCK_SH_PRISON_HALL ? 12u : f->type == BEDROCK_SH_FIVE_WAY_CROSSING ? 109u : 0u));
            CHECK(hashBytes(out.detailStones,out.detailDraws) == f->detailHash);
            CHECK(out.webDraws == (f->type == BEDROCK_SH_LIBRARY ? 520u : 0u));
            CHECK(memcmp(out.webRollMask,f->webs,sizeof(f->webs)) == 0);
            CHECK(out.eyeRollMask == f->eyes && out.torchRollMask == f->torches);
            CHECK(out.chestCreatedMask == f->chestMask && memcmp(out.lootSeeds,f->loot,sizeof(f->loot)) == 0);
            for (size_t j = volume; j < sizeof(out.stones); j++) CHECK(out.stones[j] == 0);
            for (size_t j = out.detailDraws; j < sizeof(out.detailStones); j++) CHECK(out.detailStones[j] == 0);
            CHECK((out.webRollMask[8] & ~UINT64_C(255)) == 0);
            bedrockSkip(&expected,out.draws);
            CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0 && bedrockNextUInt(&rng) == f->next);
        }
    return 0;
}

static int errors(void)
{
    BedrockStrongholdPiece p = makePiece(BEDROCK_SH_LIBRARY,1,(Pos3){14,11,15},0);
    BedrockStrongholdPieceRng out, savedOut;
    memset(&out,0xa5,sizeof(out)); savedOut = out;
    BedrockRandom rng, saved;
    bedrockSetSeed(&rng,42); saved = rng;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_UNDEF,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,NULL,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,NULL,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,4,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p.rotation = 4;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p.rotation = 0; p.variant = 2;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p.variant = 1; p.entranceRoll = -1;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p.entranceRoll = 0; p.max.y--;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p.max.y++; p.min.x = INT_MIN; p.max.x = INT_MAX;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    const int badTypes[] = {-1,BEDROCK_SH_SMALL_CORRIDOR+1,INT_MAX};
    for (unsigned i = 0; i < sizeof(badTypes)/sizeof(*badTypes); i++)
    {
        p = makePiece(badTypes[i],0,(Pos3){5,5,5},0);
        CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    }
    p = makePiece(BEDROCK_SH_CHEST_CORRIDOR,0,(Pos3){5,5,7},0);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,2,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p.type = BEDROCK_SH_CORRIDOR;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,1,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p = makePiece(BEDROCK_SH_SMALL_CORRIDOR,0,(Pos3){5,5,4},0);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    p = makePiece(BEDROCK_SH_PORTAL_ROOM,0,(Pos3){11,8,16},0); p.entranceRoll = 0;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&rng,&saved,sizeof(rng)) == 0 && memcmp(&out,&savedOut,sizeof(out)) == 0);
    rng.index = 625;
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index == 625 && memcmp(&out,&savedOut,sizeof(out)) == 0);
    return 0;
}

static int floatThresholds(void)
{
    // Synthetic MT words, independently untempered from raw values bordering
    // the float32 cutoffs. All untouched state words are zero. The one-twist
    // fixtures use post-twist word i = original word i+397 when i<227 and
    // original words i/i+1 are zero. They exercise comparisons after real
    // shell traversal rather than replacing the population stage with a skip.
    BedrockRandom rng = {0}, probe;
    BedrockStrongholdPieceRng out;
    BedrockStrongholdPiece p = makePiece(BEDROCK_SH_CORRIDOR,0,(Pos3){5,5,7},0);
    rng.state[130] = UINT32_C(0x4b76a322); // raw 429496720 -> just below 0.1f
    rng.state[131] = UINT32_C(0x5b54e7eb); // raw 429496721 -> exactly 0.1f
    rng.state[133] = UINT32_C(0x12dd9bb3); // raw UINT32_MAX -> 1.0f
    probe = rng; bedrockSkip(&probe,130);
    CHECK(bedrockNextUInt(&probe) == 429496720U && bedrockNextUInt(&probe) == 429496721U);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_OK);
    CHECK(out.draws == 134 && out.torchRollMask == 5);
    memset(&rng,0,sizeof(rng));
    rng.state[409] = UINT32_C(0x55436bb8); // post-twist 12: raw 300647727 -> exactly 0.07f
    rng.state[410] = UINT32_C(0xc4770bab); // post-twist 13: raw 300647728 -> next float
    probe = rng; bedrockSkip(&probe,636);
    CHECK(bedrockNextUInt(&probe) == 300647727U && bedrockNextUInt(&probe) == 300647728U);
    p = makePiece(BEDROCK_SH_LIBRARY,0,(Pos3){14,6,15},0);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_OK);
    CHECK(out.draws == 1156 && (out.webRollMask[0] & 3) == 1);
    memset(&rng,0,sizeof(rng));
    rng.state[533] = UINT32_C(0xdcf58529); // post-twist 136: raw 3865470592 -> exactly 0.9f
    rng.state[534] = UINT32_C(0xccd7c1e0); // post-twist 137: raw 3865470593 -> next float
    rng.state[535] = UINT32_C(0xcc97c9e0); // post-twist 138: raw 3865470464 -> exactly 0.9f
    rng.state[536] = UINT32_C(0x12dd9bb3); // post-twist 139: raw UINT32_MAX -> 1.0f
    probe = rng; bedrockSkip(&probe,760);
    CHECK(bedrockNextUInt(&probe) == 3865470592U && bedrockNextUInt(&probe) == 3865470593U);
    p = makePiece(BEDROCK_SH_PORTAL_ROOM,0,(Pos3){11,8,16},0);
    CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,&p,0,&rng,&out) == BEDROCK_OK);
    CHECK(out.draws == 772 && out.eyeRollMask == 10);
    return 0;
}

int main(void)
{
    CHECK(vectors() == 0);
    CHECK(errors() == 0);
    CHECK(floatThresholds() == 0);
    puts("Bedrock stronghold population stages passed");
    return 0;
}
