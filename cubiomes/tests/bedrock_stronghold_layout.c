#include "bedrock_stronghold.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s\n", \
    __FILE__,__LINE__,#x); return 1; } } while (0)

typedef struct StrongLayoutFixture
{
    uint32_t seed;
    int skip,x,z,count,offset,portal;
    uint64_t hash;
    uint32_t next;
} StrongLayoutFixture;
#include "bedrock_stronghold_layout_fixtures.h"

static uint64_t layoutHash(const BedrockStrongholdPiece *pieces, int count)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (int i = 0; i < count; i++)
    {
        const BedrockStrongholdPiece *p = pieces+i;
        const int fields[] = {p->type,p->rotation,p->depth,
            p->min.x,p->min.y,p->min.z,p->max.x,p->max.y,p->max.z,p->variant};
        for (int j = 0; j < 10; j++) for (int byte = 0; byte < 4; byte++)
        {
            hash ^= ((uint32_t)fields[j] >> (8*byte)) & 255;
            hash *= UINT64_C(1099511628211);
        }
    }
    return hash;
}

static int construction(void)
{
    BedrockStrongholdPiece pieces[512];
    unsigned seenTypes = 0, seenDoors = 0;
    int totalPieces = 0;
    for (unsigned sample = 0; sample < sizeof(strongLayoutFixtures)/sizeof(*strongLayoutFixtures); sample++)
      for (int version = 0; version < 2; version++)
    {
        const StrongLayoutFixture *f = strongLayoutFixtures+sample;
        BedrockRandom rng, expected;
        BedrockStrongholdLayout layout;
        bedrockSetSeed(&rng,f->seed); bedrockSkip(&rng,f->skip); expected = rng;
        CHECK(buildBedrockStrongholdLayoutModel(version ? MCBE_1_19_0 : MCBE_1_18_30,(Pos){f->x,f->z},
            -64,63,&rng,pieces,512,&layout) == BEDROCK_OK);
        CHECK(layout.count == f->count && layout.offsetY == f->offset);
        CHECK(layout.portalIndex == f->portal && layoutHash(pieces,layout.count) == f->hash);
        // One root draw, one per pending piece, one aggregate-height draw.
        CHECK(layout.draws == (uint64_t)layout.count + 1);
        bedrockSkip(&expected,layout.draws);
        CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
        CHECK(bedrockNextUInt(&rng) == f->next);
        CHECK(pieces[0].type == BEDROCK_SH_START && pieces[0].min.y == 64 + layout.offsetY);
        int counts[13] = {0};
        Pos3 min = pieces[0].min, max = pieces[0].max;
        for (int i = 0; i < layout.count; i++)
        {
            const BedrockStrongholdPiece *p = pieces+i;
            CHECK(p->type >= 0 && p->type <= BEDROCK_SH_SMALL_CORRIDOR);
            seenTypes |= 1u << p->type; counts[p->type]++;
            CHECK(p->rotation >= 0 && p->rotation < 4 && p->depth >= 0 && p->depth <= 51);
            CHECK(p->min.x <= p->max.x && p->min.y <= p->max.y && p->min.z <= p->max.z);
            if (p->min.x < min.x) min.x = p->min.x;
            if (p->min.y < min.y) min.y = p->min.y;
            if (p->min.z < min.z) min.z = p->min.z;
            if (p->max.x > max.x) max.x = p->max.x;
            if (p->max.y > max.y) max.y = p->max.y;
            if (p->max.z > max.z) max.z = p->max.z;
            if (p->type == BEDROCK_SH_START || p->type == BEDROCK_SH_PORTAL_ROOM ||
                p->type == BEDROCK_SH_SMALL_CORRIDOR) CHECK(p->entranceRoll == -1);
            else
            {
                CHECK(p->entranceRoll >= 0 && p->entranceRoll <= 4);
                seenDoors |= 1u << p->entranceRoll;
            }
            if (p->type == BEDROCK_SH_CORRIDOR) CHECK(p->variant >= 0 && p->variant <= 3);
            else if (p->type == BEDROCK_SH_FIVE_WAY_CROSSING) CHECK(p->variant >= 0 && p->variant <= 15);
            else if (p->type == BEDROCK_SH_ROOM_CROSSING) CHECK(p->variant >= 0 && p->variant <= 4);
            else if (p->type == BEDROCK_SH_LIBRARY) CHECK(p->variant == (p->max.y-p->min.y+1 > 6));
            else CHECK(p->variant == 0);
        }
        CHECK(memcmp(&min,&layout.min,sizeof(min)) == 0 && memcmp(&max,&layout.max,sizeof(max)) == 0);
        CHECK(counts[BEDROCK_SH_PRISON_HALL] <= 5 && counts[BEDROCK_SH_ROOM_CROSSING] <= 6);
        CHECK(counts[BEDROCK_SH_STAIRS] <= 5 && counts[BEDROCK_SH_SPIRAL_STAIRCASE] <= 5);
        CHECK(counts[BEDROCK_SH_FIVE_WAY_CROSSING] <= 5); // forced first crossing plus weighted quota
        CHECK(counts[BEDROCK_SH_CHEST_CORRIDOR] <= 4 && counts[BEDROCK_SH_LIBRARY] <= 2);
        CHECK(counts[BEDROCK_SH_PORTAL_ROOM] <= 1);
        if (sample == 9)
        {
            // Independent saved evidence: wooden door at (-2516,0/1,1425)
            // and unopened chest at (-2513,-5,1436). See overlap observation.
            CHECK(pieces[81].type == BEDROCK_SH_LEFT_TURN && pieces[81].entranceRoll == 2);
            CHECK(pieces[81].rotation == 1 && pieces[81].min.x == -2516 &&
                pieces[81].min.y == -1 && pieces[81].min.z == 1423);
            Pos3 chests[2]; int count;
            CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,pieces+89,chests,&count) == BEDROCK_OK);
            CHECK(count == 1 && chests[0].x == -2513 && chests[0].y == -5 && chests[0].z == 1436);
        }
        totalPieces += layout.count;
        // Exact capacity must succeed; one fewer must fail atomically.
        bedrockSetSeed(&rng,f->seed); bedrockSkip(&rng,f->skip);
        CHECK(buildBedrockStrongholdLayoutModel(MCBE_1_18_30,(Pos){f->x,f->z},
            -64,63,&rng,pieces,f->count,&layout) == BEDROCK_OK);
        CHECK(layoutHash(pieces,layout.count) == f->hash);
        BedrockStrongholdPiece oldPieces[512]; memcpy(oldPieces,pieces,sizeof(pieces));
        BedrockStrongholdLayout oldLayout = layout;
        bedrockSetSeed(&rng,f->seed); bedrockSkip(&rng,f->skip); expected = rng;
        CHECK(buildBedrockStrongholdLayoutModel(MCBE_1_18_30,(Pos){f->x,f->z},
            -64,63,&rng,pieces,f->count-1,&layout) == BEDROCK_INSUFFICIENT_CAPACITY);
        CHECK(memcmp(pieces,oldPieces,sizeof(pieces)) == 0);
        CHECK(memcmp(&layout,&oldLayout,sizeof(layout)) == 0 && memcmp(&rng,&expected,sizeof(rng)) == 0);
    }
    CHECK(seenTypes == 8191 && seenDoors == 31);
    printf("Compared %d reference-guided stronghold pieces\n",totalPieces);
    return 0;
}

static int chestPositions(void)
{
    static const Pos3 library[4][2] = {
        {{13,23,39},{22,28,43}}, {{15,23,33},{11,28,42}},
        {{13,23,35},{22,28,31}}, {{19,23,33},{23,28,42}},
    };
    static const Pos3 crossing[4] = {{13,24,32},{18,24,33},{13,24,38},{12,24,33}};
    for (int rot = 0; rot < 4; rot++)
    {
        for (int tall = 0; tall < 2; tall++)
        {
            BedrockStrongholdPiece p = {0};
            p.type = BEDROCK_SH_LIBRARY; p.rotation = rot; p.variant = tall;
            p.min = (Pos3){10,20,30};
            p.max = (Pos3){rot & 1 ? 24 : 23,tall ? 30 : 25,rot & 1 ? 43 : 44};
            Pos3 out[2] = {{-1,-1,-1},{-1,-1,-1}}; int count;
            CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_OK);
            CHECK(count == 1+tall && memcmp(out,library[rot],count*sizeof(*out)) == 0);
            if (!tall) CHECK(out[1].x == -1 && out[1].y == -1 && out[1].z == -1);
        }
        BedrockStrongholdPiece p = {0};
        p.type = BEDROCK_SH_ROOM_CROSSING; p.rotation = rot;
        p.min = (Pos3){10,20,30}; p.max = (Pos3){20,26,40};
        for (int variant = 0; variant < 5; variant++)
        {
            p.variant = variant;
            Pos3 out[2] = {{-1,-1,-1},{-1,-1,-1}}; int count = -1;
            CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_OK);
            CHECK(count == (variant == 2));
            if (count) CHECK(memcmp(out,crossing+rot,sizeof(*out)) == 0);
            else CHECK(out[0].x == -1 && out[0].y == -1 && out[0].z == -1);
            CHECK(out[1].x == -1 && out[1].y == -1 && out[1].z == -1);
        }
        p.type = BEDROCK_SH_CHEST_CORRIDOR; p.variant = 0;
        p.max = (Pos3){rot & 1 ? 16 : 14,24,rot & 1 ? 34 : 36};
        Pos3 out[2]; int count;
        CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_OK);
        CHECK(count == 1 && out[0].x == 13 && out[0].y == 22 && out[0].z == 33);
    }
    BedrockStrongholdPiece p = {0};
    Pos3 out[2], saved[2]; memset(out,0x5a,sizeof(out)); memcpy(saved,out,sizeof(out));
    int count = -1;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_OK);
    CHECK(count == 0 && memcmp(out,saved,sizeof(out)) == 0);
    count = -1;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_UNDEF,&p,out,&count) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,NULL,out,&count) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,NULL,&count) == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,NULL) == BEDROCK_INVALID_ARGUMENT);
    p.type = 13;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_INVALID_ARGUMENT);
    p.type = BEDROCK_SH_CHEST_CORRIDOR; p.min = (Pos3){0,0,0}; p.max = (Pos3){4,4,6};
    p.variant = 1;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_INVALID_ARGUMENT);
    p.variant = 0; p.rotation = 4;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_INVALID_ARGUMENT);
    p.rotation = 0; p.max.x = 5;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_INVALID_ARGUMENT);
    p.max.x = 4; p.min.y = 5;
    CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,&p,out,&count) == BEDROCK_INVALID_ARGUMENT);
    CHECK(count == -1 && memcmp(out,saved,sizeof(out)) == 0);
    return 0;
}

static int errorsAndHeight(void)
{
    BedrockRandom rng, saved;
    BedrockStrongholdPiece pieces[512], oldPieces[512];
    BedrockStrongholdLayout layout, oldLayout;
    memset(pieces,0x5a,sizeof(pieces)); memcpy(oldPieces,pieces,sizeof(pieces));
    memset(&layout,0x5a,sizeof(layout)); oldLayout = layout;
    bedrockSetSeed(&rng,42); saved = rng;
#define BUILD(release,anchor,min,sea,r,p,n,l) buildBedrockStrongholdLayoutModel(release,anchor,min,sea,r,p,n,l)
    const Pos origin = {0,0};
    CHECK(BUILD(MCBE_UNDEF,origin,-64,63,&rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,NULL,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,&rng,NULL,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,&rng,pieces,512,NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,&rng,pieces,0,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,&rng,pieces,4097,&layout) == BEDROCK_INVALID_ARGUMENT);
    const Pos badAnchors[] = {{INT_MIN,0},{16000001,0},{0,-16000001},{0,INT_MAX}};
    for (unsigned i = 0; i < sizeof(badAnchors)/sizeof(*badAnchors); i++)
        CHECK(BUILD(MCBE_1_18_30,badAnchors[i],-64,63,&rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    const int badSettings[][2] = {{-32769,63},{32763,32767},{-64,32768},{-64,-64},{-64,-65}};
    for (unsigned i = 0; i < sizeof(badSettings)/sizeof(*badSettings); i++)
        CHECK(BUILD(MCBE_1_18_30,origin,badSettings[i][0],badSettings[i][1],&rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,&rng,pieces,1,&layout) == BEDROCK_INSUFFICIENT_CAPACITY);
    CHECK(memcmp(&rng,&saved,sizeof(rng)) == 0 && memcmp(pieces,oldPieces,sizeof(pieces)) == 0);
    CHECK(memcmp(&layout,&oldLayout,sizeof(layout)) == 0);
    rng.index = 625;
    CHECK(BUILD(MCBE_1_18_30,origin,-64,63,&rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index == 625 && memcmp(&layout,&oldLayout,sizeof(layout)) == 0);
    // Too little height room skips the final draw. Geometry is unchanged by settings.
    rng = saved;
    CHECK(BUILD(MCBE_1_18_30,origin,0,1,&rng,pieces,512,&layout) == BEDROCK_OK);
    CHECK(layout.count == 174 && layout.draws == 174);
    CHECK(layout.min.y == 6 && pieces[0].min.y == 64 + layout.offsetY);
    bedrockSkip(&saved,layout.draws);
    CHECK(memcmp(&rng,&saved,sizeof(rng)) == 0);
    int height = layout.max.y-layout.min.y+1;
    // Exact equality skips the draw, but a modulo-one interval still consumes it.
    bedrockSetSeed(&rng,42); saved = rng;
    CHECK(BUILD(MCBE_1_18_30,origin,0,height+10,&rng,pieces,512,&layout) == BEDROCK_OK);
    CHECK(layout.draws == 174 && layout.max.y == height+5);
    bedrockSkip(&saved,174); CHECK(memcmp(&rng,&saved,sizeof(rng)) == 0);
    bedrockSetSeed(&rng,42); saved = rng;
    CHECK(BUILD(MCBE_1_18_30,origin,0,height+11,&rng,pieces,512,&layout) == BEDROCK_OK);
    CHECK(layout.draws == 175 && layout.max.y == height+5);
    bedrockSkip(&saved,175); CHECK(memcmp(&rng,&saved,sizeof(rng)) == 0);
#undef BUILD
    return 0;
}

static int selectedConstruction(void)
{
    // Seed and root direction from independent NumPy MT vectors.
    static const struct {
        uint64_t world;
        int x,z;
        uint32_t seed;
        int direction;
    } cases[] = {
        {1,-158,85,1870958366U,2},
        {UINT64_C(4294967297),-158,85,1870958366U,2},
        {0,0,0,0,1}, {42,-1,1,906244236U,3},
        {UINT64_MAX,-1000000,999999,3167137936U,1},
    };
    BedrockStrongholdPiece pieces[512], oldPieces[512];
    BedrockStrongholdLayout layout, oldLayout;
    BedrockRandom rng, expected;
    for (unsigned i = 0; i < sizeof(cases)/sizeof(*cases); i++)
      for (int version = 0; version < 2; version++)
    {
        memset(&rng,0xa5,sizeof(rng)); // output need not be a valid input MT state
        CHECK(buildBedrockSelectedStrongholdLayoutModel(version ? MCBE_1_19_0 : MCBE_1_18_30,cases[i].world,
            cases[i].x,cases[i].z,-64,63,&rng,pieces,512,&layout) == BEDROCK_OK);
        CHECK(pieces[0].rotation == cases[i].direction);
        CHECK(pieces[0].min.x == cases[i].x*16+2 && pieces[0].min.z == cases[i].z*16+2);
        bedrockSetSeed(&expected,cases[i].seed); bedrockSkip(&expected,layout.draws+1);
        CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
        if (i < 2)
        {
            CHECK(layout.count == 122 && layout.portalIndex == 20 && layout.offsetY == -49);
            CHECK(layoutHash(pieces,layout.count) == strongLayoutFixtures[9].hash);
            CHECK(bedrockNextUInt(&expected) == 3263417344U);
        }
    }
    memcpy(oldPieces,pieces,sizeof(pieces)); oldLayout = layout; expected = rng;
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_UNDEF,1,0,0,-64,63,
        &rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    const Pos badChunks[] = {{INT_MIN,0},{1000000,0},{0,-1000001},{0,INT_MAX}};
    for (unsigned i = 0; i < sizeof(badChunks)/sizeof(*badChunks); i++)
        CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,badChunks[i].x,
            badChunks[i].z,-64,63,&rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,0,0,-64,63,
        NULL,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,0,0,-64,63,
        &rng,NULL,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,0,0,-64,63,
        &rng,pieces,512,NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,0,0,-64,63,
        &rng,pieces,0,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,0,0,-64,63,
        &rng,pieces,1,&layout) == BEDROCK_INSUFFICIENT_CAPACITY);
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,1,0,0,-64,-64,
        &rng,pieces,512,&layout) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(pieces,oldPieces,sizeof(pieces)) == 0 && memcmp(&layout,&oldLayout,sizeof(layout)) == 0);
    CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
    return 0;
}

static int stoneShells(void)
{
    // Independent NumPy dense-box FNV hashes, with zero for interior cells.
    static const struct {
        uint32_t seed;
        int skip;
        Pos3 size;
        uint32_t draws;
        uint64_t hash;
        uint32_t next;
    } cases[] = {
        {0,0,{1,1,1},1,UINT64_C(0xaf63b94c8601b113),2546248239U},
        {1,0,{5,5,7},130,UINT64_C(0x927b4dc81ece5d8a),2301657549U},
        {42,623,{5,11,5},194,UINT64_C(0x46dd483af22a46bc),3638452114U},
        {1846776050U,0,{11,8,16},652,UINT64_C(0x600504c77dba2fa4),467480370U},
        {1846776050U,772,{14,6,15},636,UINT64_C(0x5b264c6da11e9ae7),2009211925U},
        {1846776050U,2818,{5,5,7},130,UINT64_C(0x954ce368fc06da60),1108780989U},
    };
    uint8_t stones[4096], old[4096];
    BedrockRandom rng, expected;
    uint32_t draws;
    for (unsigned i = 0; i < sizeof(cases)/sizeof(*cases); i++)
      for (int version = 0; version < 2; version++)
    {
        const Pos3 d = cases[i].size;
        size_t volume = (size_t)d.x*d.y*d.z;
        memset(stones,0xa5,sizeof(stones));
        bedrockSetSeed(&rng,cases[i].seed); bedrockSkip(&rng,cases[i].skip); expected = rng;
        CHECK(rollBedrockStrongholdStoneShellModel(version ? MCBE_1_19_0 : MCBE_1_18_30,
            d,&rng,stones,volume,&draws) == BEDROCK_OK);
        CHECK(draws == cases[i].draws);
        uint64_t hash = UINT64_C(14695981039346656037);
        for (size_t j = 0; j < volume; j++)
        {
            hash ^= stones[j]; hash *= UINT64_C(1099511628211);
        }
        CHECK(hash == cases[i].hash && stones[volume] == 0xa5);
        bedrockSkip(&expected,draws);
        CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0 && bedrockNextUInt(&rng) == cases[i].next);
    }
    memcpy(old,stones,sizeof(stones)); expected = rng; draws = UINT32_MAX;
    const Pos3 size = {5,5,7};
    CHECK(rollBedrockStrongholdStoneShellModel(MCBE_UNDEF,size,&rng,stones,4096,&draws) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,size,NULL,stones,4096,&draws) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,size,&rng,NULL,4096,&draws) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,size,&rng,stones,4096,NULL) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,size,&rng,stones,174,&draws) == BEDROCK_INSUFFICIENT_CAPACITY);
    const Pos3 bad[] = {{0,5,7},{5,-1,7},{5,5,65},{INT_MAX,5,7}};
    for (unsigned i = 0; i < sizeof(bad)/sizeof(*bad); i++)
        CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,bad[i],&rng,stones,4096,&draws) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(stones,old,sizeof(stones)) == 0 && memcmp(&rng,&expected,sizeof(rng)) == 0);
    rng.index = 625;
    CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,size,&rng,stones,4096,&draws) == BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index == 625 && draws == UINT32_MAX && memcmp(stones,old,sizeof(stones)) == 0);
    // Synthetic tempered-word fixtures isolate float32 rounding at each native
    // comparison. The equality thresholds are reached by rounding before the
    // exact real-valued threshold; double comparisons would classify wrongly.
    static const struct { uint32_t state,raw; int variant; } thresholds[] = {
        {0,0,BEDROCK_SH_STONE_CRACKED},
        {0xb4c7f112U,858993440U,BEDROCK_SH_STONE_CRACKED},
        {0xa4e5b5dbU,858993441U,BEDROCK_SH_STONE_MOSSY},
        {0x92cdb9f7U,2147483583U,BEDROCK_SH_STONE_MOSSY},
        {0x07f14896U,2147483584U,BEDROCK_SH_STONE_INFESTED},
        {0x7b2f9ac0U,2362231936U,BEDROCK_SH_STONE_INFESTED},
        {0x6b0dde09U,2362231937U,BEDROCK_SH_STONE_NORMAL},
        {0x12dd9bb3U,UINT32_MAX,BEDROCK_SH_STONE_NORMAL},
    };
    for (unsigned i = 0; i < sizeof(thresholds)/sizeof(*thresholds); i++)
    {
        bedrockSetSeed(&rng,0); rng.index = 0; rng.state[0] = thresholds[i].state;
        expected = rng; CHECK(bedrockNextUInt(&expected) == thresholds[i].raw);
        CHECK(rollBedrockStrongholdStoneShellModel(MCBE_1_18_30,(Pos3){1,1,1},
            &rng,stones,1,&draws) == BEDROCK_OK);
        CHECK(stones[0] == thresholds[i].variant && draws == 1);
        CHECK(memcmp(&rng,&expected,sizeof(rng)) == 0);
    }
    return 0;
}

static int exportOverlap(void)
{
    static const char *names[] = {"Start","Corridor","PrisonHall","LeftTurn",
        "RightTurn","RoomCrossing","Stairs","SpiralStaircase","FiveWayCrossing",
        "ChestCorridor","Library","PortalRoom","SmallCorridor"};
    BedrockStrongholdPiece pieces[512]; BedrockStrongholdLayout layout;
    BedrockRandom rng;
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,UINT64_C(1),-158,85,
        -64,63,&rng,pieces,512,&layout) == BEDROCK_OK);
    uint32_t populationSeed;
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,UINT64_C(1),-158,89,&populationSeed) == BEDROCK_OK);
    BedrockRandom population; bedrockSetSeed(&population,populationSeed);
    uint32_t cursor = 0;
    printf("{\"world_seed\":1,\"start_chunk\":[-158,85],\"eligibility_initialized\":true,"
        "\"construction_seed\":1870958366,\"skip\":1,\"count\":%d,\"pieces\":[",layout.count);
    for (int i = 0; i < layout.count; i++)
    {
        const BedrockStrongholdPiece *p = pieces+i;
        printf("%s{\"layout_index\":%d,\"name\":\"%s\",\"rotation\":%d,\"data\":%d,"
            "\"entrance_roll\":%d,\"bounds\":[%d,%d,%d,%d,%d,%d]",
            i ? "," : "",i,names[p->type],p->rotation,p->variant,p->entranceRoll,
            p->min.x,p->min.y,p->min.z,p->max.x,p->max.y,p->max.z);
        if (p->max.x >= -2528 && p->min.x <= -2513 && p->max.z >= 1424 && p->min.z <= 1439)
        {
            Pos3 chestPositions[2]; int count;
            CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,p,chestPositions,&count) == BEDROCK_OK);
            uint32_t created = 0;
            for (int j = 0; j < count; j++)
            {
                Pos3 q = chestPositions[j];
                if (q.x < -2528 || q.x > -2513 || q.z < 1424 || q.z > 1439) continue;
                CHECK(q.x == -2513 && q.y == -5 && q.z == 1436);
                created |= 1u << j;
            }
            BedrockStrongholdPieceRng stage;
            CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,p,created,&population,&stage) == BEDROCK_OK);
            Pos3 size = stage.shellSize;
            printf(",\"shell_entry\":%u,\"draws\":%u,\"shell_size\":[%d,%d,%d],\"stones\":[",
                cursor,stage.draws,size.x,size.y,size.z);
            int volume = size.x*size.y*size.z;
            for (int k = 0; k < volume; k++) printf("%s%u",k ? "," : "",(unsigned)stage.stones[k]);
            printf("],\"detail_stones\":[");
            for (uint32_t k = 0; k < stage.detailDraws; k++)
                printf("%s%u",k ? "," : "",(unsigned)stage.detailStones[k]);
            printf("],\"web_mask\":[");
            for (int k = 0; k < 9; k++) printf("%s%llu",k ? "," : "",(unsigned long long)stage.webRollMask[k]);
            printf("],\"eye_mask\":%u,\"torch_mask\":%u,\"chest_mask\":%u,\"loot_seeds\":[%u,%u]",
                (unsigned)stage.eyeRollMask,(unsigned)stage.torchRollMask,stage.chestCreatedMask,
                stage.lootSeeds[0],stage.lootSeeds[1]);
            cursor += stage.draws;
        }
        printf("}");
    }
    printf("],\"population_draws\":%u}\n",cursor); return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1],"--overlap-layout") == 0) return exportOverlap();
    if (argc != 1) return 1;
    CHECK(construction() == 0);
    CHECK(chestPositions() == 0);
    CHECK(errorsAndHeight() == 0);
    CHECK(selectedConstruction() == 0);
    CHECK(stoneShells() == 0);
    puts("Bedrock stronghold layout model passed");
    return 0;
}
