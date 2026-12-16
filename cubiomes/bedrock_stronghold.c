/* Stronghold child rules adapted from FragrantResult186/cubiomes-bedrock
 * 294c72ab0392dd818a91d293dbd5774d4874d64b, finders.c/util.h.
 * Copyright (c) 2020 Cubitect. MIT license; see LICENSE.
 * Explicit-state integration and native audit: docs/bedrock-strongholds.md.
 */
#include "bedrock_stronghold.h"
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static int acceptEstimatedVillage(void *context, Pos chunk, int *accepted)
{
    const BedrockGenerator *g = context;
    int height;
    int status = estimateBedrockVillageHeight(g, chunk.x, chunk.z, &height);
    if (status != BEDROCK_OK) return status;
    return checkBedrockVillageBiomeVolumeModel(g, chunk.x, chunk.z, height,
        -64, 320, accepted);
}

int initializeBedrockStrongholdEligibilityEstimate(const BedrockGenerator *g,
    BedrockRandom *rng, BedrockStrongholdEligibility *result)
{
    if (!g || g->release != MCBE_1_18_30 || !rng || !result
        || g->dimension == DIM_UNDEF)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD) return BEDROCK_UNSUPPORTED;
    return initializeBedrockStrongholdEligibilityModel(g->release, g->seed,
        acceptEstimatedVillage, (void *)g, rng, result);
}

int initializeBedrockStrongholdEligibilityModel(int release, uint64_t worldSeed,
    BedrockStrongholdVillageAcceptance acceptance, void *context,
    BedrockRandom *rng, BedrockStrongholdEligibility *result)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) ||
        !acceptance || !rng || !result)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom work;
    BedrockStrongholdEligibility out = {0};
    bedrockSetSeed(&work, (uint32_t)worldSeed);
    float angle = bedrockNextFloat(&work) * 6.283185482025146484375f;
    int distance = 40 + bedrockNextInt(&work, 16);
    for (unsigned attempt = 0; attempt < 1000; attempt++)
    {
        // Evaluate only the two needed entries of the native 65536-float table.
        // Native initializer 0x5640 calls sinf(float(index)*float(2*pi/65536)).
        float scaled = angle * 10430.3779296875f;
        float cosineIndex = scaled + 16384.0f;
        unsigned ci = (unsigned)(int)cosineIndex & 65535;
        unsigned si = (unsigned)(int)scaled & 65535;
        float cosine = sinf((float)ci * 0.0000958738019107840955257415771484375f);
        float sine = sinf((float)si * 0.0000958738019107840955257415771484375f);
        float xf = (float)distance * cosine, zf = (float)distance * sine;
        int x = (int)floorf(xf), z = (int)floorf(zf);
        int placed = 0;
        // Cache regional placement results, but retain the full native query
        // count/order and last reset. No shared draws occur between queries.
        int cachedRX = INT_MAX, cachedRZ = INT_MAX;
        Pos candidate = {0};
        for (int qx = x - 8; qx < x + 8 && !placed; qx++)
            for (int qz = z - 8; qz < z + 8; qz++)
            {
                int rx = qx / 34 - (qx < 0 && qx % 34 != 0);
                int rz = qz / 34 - (qz < 0 && qz % 34 != 0);
                if (rx != cachedRX || rz != cachedRZ)
                {
                    int status = getBedrockStructureCandidate(MCBE_1_18_30, Village,
                        worldSeed, rx, rz, &candidate);
                    if (status != BEDROCK_OK) return status;
                    cachedRX = rx;
                    cachedRZ = rz;
                }
                out.lastQuery = (Pos){qx, qz};
                out.villageQueries++;
                if (candidate.x / 16 != qx || candidate.z / 16 != qz)
                    continue;
                int accepted = 0;
                out.candidateQueries++;
                int status = acceptance(context, out.lastQuery, &accepted);
                if (status != BEDROCK_OK) return status;
                if (accepted != 0 && accepted != 1)
                    return BEDROCK_INVALID_ARGUMENT;
                if (accepted)
                {
                    out.chunks[out.count++] = out.lastQuery;
                    placed = 1;
                    break;
                }
            }
        out.attempts++;
        angle += placed ? 1.88495576381683349609375f : 0.785398185253143310546875f;
        distance += placed ? 8 : 4;
        if (out.count == 3) break;
    }
    int rx = out.lastQuery.x / 34 - (out.lastQuery.x < 0 && out.lastQuery.x % 34 != 0);
    int rz = out.lastQuery.z / 34 - (out.lastQuery.z < 0 && out.lastQuery.z % 34 != 0);
    bedrockSetSeed(&work, bedrockRegionSeed(worldSeed, rx, rz, 10387312));
    bedrockSkip(&work, 4);
    *rng = work;
    *result = out;
    return BEDROCK_OK;
}

int checkBedrockAncientCityPriorStrongholdStartModel(int release,
    uint64_t sourceSeed, Pos chunk, const BedrockStrongholdEligibility *eligibility,
    int *selected)
{
    if (release != MCBE_1_19_0 || !eligibility || !selected ||
        eligibility->count < 0 || eligibility->count > 3 ||
        chunk.x < -1875000 || chunk.x > 1875000 ||
        chunk.z < -1875000 || chunk.z > 1875000)
        return BEDROCK_INVALID_ARGUMENT;
    for (int i = 0; i < eligibility->count; i++)
        if (eligibility->chunks[i].x == chunk.x && eligibility->chunks[i].z == chunk.z)
        {
            *selected = 1;
            return BEDROCK_OK;
        }
    /* Native signed comparison follows wrapping 32-bit multiply/add. */
    uint32_t x = (uint32_t)chunk.x, z = (uint32_t)chunk.z;
    uint32_t distance = x*x + z*z;
    if ((distance & UINT32_C(0x80000000)) || distance < 100)
    {
        *selected = 0;
        return BEDROCK_OK;
    }
    /* SSE converts the chunk to float before multiplying by float32(1/200). */
    float scaledX = (float)chunk.x * 0.005f;
    float scaledZ = (float)chunk.z * 0.005f;
    int regionX = (int)floorf(scaledX), regionZ = (int)floorf(scaledZ);
    /* The helper repeats its signed-radius test on the regional center. */
    uint32_t centerX = (uint32_t)(regionX * 200 + 100);
    uint32_t centerZ = (uint32_t)(regionZ * 200 + 100);
    uint32_t centerDistance = centerX*centerX + centerZ*centerZ;
    if ((centerDistance & UINT32_C(0x80000000)) || centerDistance < 100)
    {
        *selected = 0;
        return BEDROCK_OK;
    }
    Pos candidate;
    int status = getBedrockStaticStrongholdCandidate(release, sourceSeed,
        regionX, regionZ, &candidate);
    if (status == BEDROCK_NO_CANDIDATE)
    {
        *selected = 0;
        return BEDROCK_OK;
    }
    if (status != BEDROCK_OK) return status;
    *selected = candidate.x / 16 == chunk.x && candidate.z / 16 == chunk.z;
    return BEDROCK_OK;
}

typedef struct StrongBox
{
    int minX, minY, minZ, maxX, maxY, maxZ;
} StrongBox;

typedef struct StrongPiece
{
    StrongBox bb;
    Pos3 pos;
    const char *name;
    int rot, depth, type, entranceRoll;
    struct StrongPiece *next;
} StrongPiece;

static StrongBox bb3(int x, int y, int z, int xx, int yy, int zz)
{
    return (StrongBox){x,y,z,xx,yy,zz};
}

static int intersects(const StrongBox *a, const StrongBox *b)
{
    return a->maxX >= b->minX && a->minX <= b->maxX &&
        a->maxY >= b->minY && a->minY <= b->maxY &&
        a->maxZ >= b->minZ && a->minZ <= b->maxZ;
}

static StrongBox orientedBB3(int x, int y, int z, int ox, int oy, int oz,
    int sx, int sy, int sz, int rot)
{
    switch (rot)
    {
    case 0: return bb3(x+ox,y+oy,z-sz+1+oz,x+sx-1+ox,y+sy-1+oy,z+oz);
    case 2: return bb3(x+ox,y+oy,z+oz,x+sx-1+ox,y+sy-1+oy,z+sz-1+oz);
    case 3: return bb3(x-sz+1+oz,y+oy,z+ox,x+oz,y+sy-1+oy,z+sx-1+ox);
    default: return bb3(x+oz,y+oy,z+ox,x+sz-1+oz,y+sy-1+oy,z+sx-1+ox);
    }
}

typedef struct
{
    StrongPiece *list;
    int count;
    int nmax;
    uint8_t *data;
    StrongPiece *pending;
    StrongPiece *pending_tail;
    int pending_count;
    int ntyp[11];
    int typlast;
    int typcur;
    BedrockRandom rng;
    uint64_t draws;
    int status, portalIndex;
} StrongholdEnv;

static int strongInt(StrongholdEnv *env, int bound)
{
    env->draws++;
    return bedrockNextInt(&env->rng, bound);
}

static int strongBoolean(StrongholdEnv *env)
{
    env->draws++;
    return (bedrockNextUInt(&env->rng) & UINT32_C(0x08000000)) != 0;
}


static
const struct
{
    const char *name;
    int weight;
    int max;
}
stronghold_info[] = {
    {"Start",            0, 0},
    {"Corridor",        40, 0},
    {"PrisonHall",       5, 5},
    {"LeftTurn",        20, 0},
    {"RightTurn",       20, 0},
    {"RoomCrossing",    10, 6},
    {"Stairs",           5, 5},
    {"SpiralStaircase",  5, 5},
    {"FiveWayCrossing",  5, 4},
    {"ChestCorridor",    5, 4},
    {"Library",         10, 2},
    {"PortalRoom",      10, 1},
    {"SmallCorridor",    0, 0},
};

static
const int stronghold_weights[11] = {
    BEDROCK_SH_CORRIDOR,
    BEDROCK_SH_PRISON_HALL,
    BEDROCK_SH_LEFT_TURN,
    BEDROCK_SH_RIGHT_TURN,
    BEDROCK_SH_ROOM_CROSSING,
    BEDROCK_SH_STAIRS,
    BEDROCK_SH_SPIRAL_STAIRCASE,
    BEDROCK_SH_FIVE_WAY_CROSSING,
    BEDROCK_SH_CHEST_CORRIDOR,
    BEDROCK_SH_LIBRARY,
    BEDROCK_SH_PORTAL_ROOM,
};


static
StrongPiece *getNextIntersectingPiece(
        const StrongPiece *list, int count, const StrongBox *bb)
{
    int i;
    for (i = 0; i < count; i++)
    {
        const StrongPiece *p = list + i;
        if (intersects(&p->bb, bb))
            return (StrongPiece *) p;
    }
    return NULL;
}

static
int strongholdIsHighEnough(int minY)
{
    return minY > 10;
}

static
int canStrongholdTypeSpawn(int typ, int spawned, int pieceId)
{
    int max = stronghold_info[typ].max;
    if (max > 0 && spawned >= max)
        return 0;
    if (typ == BEDROCK_SH_LIBRARY)
        return pieceId > 4;
    if (typ == BEDROCK_SH_PORTAL_ROOM)
        return pieceId > 5;
    return 1;
}

static
int canAddStrongholdPieces(const StrongholdEnv *env, int *totalWeight)
{
    int i, flag = 0, total = 0;
    for (i = 0; i < 11; i++)
    {
        int typ = stronghold_weights[i];
        int max = stronghold_info[typ].max;
        if (max > 0 && env->ntyp[i] >= max)
            continue;
        if (stronghold_info[typ].max > 0 && env->ntyp[i] < stronghold_info[typ].max)
            flag = 1;
        total += stronghold_info[typ].weight;
    }
    *totalWeight = total;
    return flag;
}

static
StrongPiece *addStrongholdPiece(StrongholdEnv *env, int typ,
        int x, int y, int z, int facing, int pieceId)
{
    StrongPiece piece;
    StrongBox bb;
    StrongPiece *intersect;
    uint8_t data = 0;

    if (env->status) return NULL;

    memset(&piece, 0, sizeof(piece));
    piece.name = stronghold_info[typ].name;
    piece.pos = (Pos3){x, y, z};
    piece.rot = facing;
    piece.depth = pieceId;
    piece.type = typ;
    piece.next = NULL;
    piece.entranceRoll = -1;

    switch (typ)
    {
    case BEDROCK_SH_START:
        piece.bb = bb3(x, 64, z, x + 5 - 1, 64 + 11 - 1, z + 5 - 1);
        break;
    case BEDROCK_SH_CORRIDOR:
        bb = orientedBB3(x, y, z, -1, -1, 0, 5, 5, 7, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        if (strongInt(env, 2) == 0) data |= 0x01;
        if (strongInt(env, 2) == 0) data |= 0x02;
        piece.bb = bb;
        break;
    case BEDROCK_SH_PRISON_HALL:
        bb = orientedBB3(x, y, z, -1, -1, 0, 9, 5, 11, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        piece.bb = bb;
        break;
    case BEDROCK_SH_LEFT_TURN:
    case BEDROCK_SH_RIGHT_TURN:
        bb = orientedBB3(x, y, z, -1, -1, 0, 5, 5, 5, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        piece.bb = bb;
        break;
    case BEDROCK_SH_ROOM_CROSSING:
        bb = orientedBB3(x, y, z, -4, -1, 0, 11, 7, 11, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        data = (uint8_t) strongInt(env, 5); // room type
        piece.bb = bb;
        break;
    case BEDROCK_SH_STAIRS:
        bb = orientedBB3(x, y, z, -1, -7, 0, 5, 11, 8, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        piece.bb = bb;
        break;
    case BEDROCK_SH_SPIRAL_STAIRCASE:
        bb = orientedBB3(x, y, z, -1, -7, 0, 5, 11, 5, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        piece.bb = bb;
        break;
    case BEDROCK_SH_FIVE_WAY_CROSSING:
        bb = orientedBB3(x, y, z, -4, -3, 0, 10, 9, 11, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        if (strongBoolean(env)) data |= 0x01;
        if (strongBoolean(env)) data |= 0x02;
        if (strongBoolean(env)) data |= 0x04;
        if (strongInt(env, 3) > 0) data |= 0x08;
        piece.bb = bb;
        break;
    case BEDROCK_SH_CHEST_CORRIDOR:
        bb = orientedBB3(x, y, z, -1, -1, 0, 5, 5, 7, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.entranceRoll = strongInt(env, 5); // entrance type
        piece.bb = bb;
        break;
    case BEDROCK_SH_LIBRARY:
        bb = orientedBB3(x, y, z, -4, -1, 0, 14, 11, 15, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
        {
            bb = orientedBB3(x, y, z, -4, -1, 0, 14, 6, 15, facing);
            if (!strongholdIsHighEnough(bb.minY) ||
                getNextIntersectingPiece(env->list, env->count, &bb))
                return NULL;
        }
        piece.entranceRoll = strongInt(env, 5); // entrance type
        if (bb.maxY - bb.minY + 1 > 6)
            data = 1;
        piece.bb = bb;
        break;
    case BEDROCK_SH_PORTAL_ROOM:
        bb = orientedBB3(x, y, z, -4, -1, 0, 11, 8, 16, facing);
        if (!strongholdIsHighEnough(bb.minY) ||
            getNextIntersectingPiece(env->list, env->count, &bb))
            return NULL;
        piece.bb = bb;
        break;
    case BEDROCK_SH_SMALL_CORRIDOR:
        bb = orientedBB3(x, y, z, -1, -1, 0, 5, 5, 4, facing);
        intersect = getNextIntersectingPiece(env->list, env->count, &bb);
        if (intersect != NULL && intersect->bb.minY == bb.minY)
        {
            int len;
            for (len = 3; len >= 1; len--)
            {
                StrongBox test = orientedBB3(x, y, z, -1, -1, 0, 5, 5, len - 1, facing);
                if (!intersects(&intersect->bb, &test))
                {
                    bb = orientedBB3(x, y, z, -1, -1, 0, 5, 5, len, facing);
                    piece.bb = bb;
                    goto L_accept_piece;
                }
            }
        }
        return NULL;
    default:
        abort();
    }

L_accept_piece:
    if (env->count >= env->nmax)
    {
        env->status = BEDROCK_INSUFFICIENT_CAPACITY;
        return NULL;
    }
    env->list[env->count] = piece;
    env->data[env->count] = data;
    return env->list + env->count++;
}

static void strongholdAppendPending(StrongholdEnv *env, StrongPiece *p)
{
    p->next = NULL;
    if (env->pending_tail)
        env->pending_tail->next = p;
    else
        env->pending = p;
    env->pending_tail = p;
    env->pending_count++;
}

static StrongPiece *getNextStrongholdPiece(StrongholdEnv *env,
        int x, int y, int z, int facing, int parentDepth)
{
    int totalWeight, attempt;

    if (!canAddStrongholdPieces(env, &totalWeight))
        return NULL;

    if (env->typcur >= 0)
    {
        StrongPiece *piece = addStrongholdPiece(env, env->typcur, x, y, z, facing, parentDepth + 1);
        env->typcur = -1;
        if (piece != NULL)
            return piece;
    }

    for (attempt = 0; attempt < 5; attempt++)
    {
        int i, n = strongInt(env, totalWeight);
        for (i = 0; i < 11; i++)
        {
            int typ = stronghold_weights[i];
            int max = stronghold_info[typ].max;
            if (max > 0 && env->ntyp[i] >= max)
                continue;
            n -= stronghold_info[typ].weight;
            if (n >= 0)
                continue;
            if (!canStrongholdTypeSpawn(typ, env->ntyp[i], parentDepth + 1) ||
                env->typlast == typ)
                break;

            StrongPiece *piece = addStrongholdPiece(env, typ, x, y, z, facing, parentDepth + 1);
            if (piece != NULL)
            {
                env->ntyp[i]++;
                env->typlast = typ;
                return piece;
            }
        }
    }

    return addStrongholdPiece(env, BEDROCK_SH_SMALL_CORRIDOR, x, y, z, facing, parentDepth + 1);
}

static
StrongPiece *extendStronghold(StrongholdEnv *env,
        int x, int y, int z, int facing, int parentDepth)
{
    BedrockRandom saved;
    uint64_t savedDraws;
    StrongPiece *piece;

    if (env->status || parentDepth > 50)
        return NULL;
    if (abs(x - env->list[0].bb.minX) > 112 || abs(z - env->list[0].bb.minZ) > 112)
        return NULL;

    saved = env->rng; savedDraws = env->draws;
    piece = getNextStrongholdPiece(env, x, y, z, facing, parentDepth);
    env->rng = saved; env->draws = savedDraws;

    if (piece != NULL)
        strongholdAppendPending(env, piece);
    return piece;
}

static
StrongPiece *extendStrongholdForward(
        StrongholdEnv *env, const StrongPiece *p, int a, int b)
{
    switch (p->rot)
    {
    case 0: return extendStronghold(env, p->bb.minX + a, p->bb.minY + b, p->bb.minZ - 1, 0, p->depth);
    case 2: return extendStronghold(env, p->bb.minX + a, p->bb.minY + b, p->bb.maxZ + 1, 2, p->depth);
    case 3: return extendStronghold(env, p->bb.minX - 1, p->bb.minY + b, p->bb.minZ + a, 3, p->depth);
    case 1: return extendStronghold(env, p->bb.maxX + 1, p->bb.minY + b, p->bb.minZ + a, 1, p->depth);
    default:
        abort();
    }
}

static
StrongPiece *extendStrongholdLeft(
        StrongholdEnv *env, const StrongPiece *p, int a, int b)
{
    switch (p->rot)
    {
    case 0: return extendStronghold(env, p->bb.minX - 1, p->bb.minY + a, p->bb.minZ + b, 3, p->depth);
    case 2: return extendStronghold(env, p->bb.minX - 1, p->bb.minY + a, p->bb.minZ + b, 3, p->depth);
    case 3: return extendStronghold(env, p->bb.minX + b, p->bb.minY + a, p->bb.minZ - 1, 0, p->depth);
    case 1: return extendStronghold(env, p->bb.minX + b, p->bb.minY + a, p->bb.minZ - 1, 0, p->depth);
    default:
        abort();
    }
}

static
StrongPiece *extendStrongholdRight(
        StrongholdEnv *env, const StrongPiece *p, int a, int b)
{
    switch (p->rot)
    {
    case 0: return extendStronghold(env, p->bb.maxX + 1, p->bb.minY + a, p->bb.minZ + b, 1, p->depth);
    case 2: return extendStronghold(env, p->bb.maxX + 1, p->bb.minY + a, p->bb.minZ + b, 1, p->depth);
    case 3: return extendStronghold(env, p->bb.minX + b, p->bb.minY + a, p->bb.maxZ + 1, 2, p->depth);
    case 1: return extendStronghold(env, p->bb.minX + b, p->bb.minY + a, p->bb.maxZ + 1, 2, p->depth);
    default:
        abort();
    }
}

static
void extendStrongholdPiece(StrongholdEnv *env, StrongPiece *p)
{
    if (env->status) return;
    uint8_t data = env->data[p - env->list];

    switch (p->type)
    {
    case BEDROCK_SH_START:
        env->typcur = BEDROCK_SH_FIVE_WAY_CROSSING;
        extendStrongholdForward(env, p, 1, 1);
        break;
    case BEDROCK_SH_CORRIDOR:
        extendStrongholdForward(env, p, 1, 1);
        if (data & 0x01)
            extendStrongholdLeft(env, p, 1, 2);
        if (data & 0x02)
            extendStrongholdRight(env, p, 1, 2);
        break;
    case BEDROCK_SH_PRISON_HALL:
    case BEDROCK_SH_STAIRS:
    case BEDROCK_SH_SPIRAL_STAIRCASE:
    case BEDROCK_SH_CHEST_CORRIDOR:
        extendStrongholdForward(env, p, 1, 1);
        break;
    case BEDROCK_SH_LEFT_TURN:
        if (p->rot != 0 && p->rot != 1)
            extendStrongholdRight(env, p, 1, 1);
        else
            extendStrongholdLeft(env, p, 1, 1);
        break;
    case BEDROCK_SH_RIGHT_TURN:
        if (p->rot != 0 && p->rot != 1)
            extendStrongholdLeft(env, p, 1, 1);
        else
            extendStrongholdRight(env, p, 1, 1);
        break;
    case BEDROCK_SH_ROOM_CROSSING:
        extendStrongholdForward(env, p, 4, 1);
        extendStrongholdLeft(env, p, 1, 4);
        extendStrongholdRight(env, p, 1, 4);
        break;
    case BEDROCK_SH_FIVE_WAY_CROSSING:
    {
        int a = 3, b = 5;
        if (p->rot == 3 || p->rot == 0)
        {
            a = 8 - a;
            b = 8 - b;
        }
        extendStrongholdForward(env, p, 5, 1);
        if (data & 0x01) extendStrongholdLeft(env, p, a, 1);
        if (data & 0x02) extendStrongholdLeft(env, p, b, 7);
        if (data & 0x04) extendStrongholdRight(env, p, a, 1);
        if (data & 0x08) extendStrongholdRight(env, p, b, 7);
        break;
    }
    case BEDROCK_SH_LIBRARY:
        break;
    case BEDROCK_SH_PORTAL_ROOM:
        env->portalIndex = (int)(p - env->list);
        break;
    case BEDROCK_SH_SMALL_CORRIDOR:
        break;
    default:
        abort();
    }
}

int buildBedrockStrongholdLayoutModel(int release, Pos anchor,
    int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockStrongholdPiece *pieces, size_t capacity, BedrockStrongholdLayout *layout)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) ||
        !rng || !pieces || !layout || rng->index > 624 ||
        !capacity || capacity > 4096 || anchor.x < -16000000 || anchor.x > 16000000 ||
        anchor.z < -16000000 || anchor.z > 16000000 || buildMinY < INT16_MIN ||
        buildMinY > INT16_MAX - 5 || seaLevel < INT16_MIN || seaLevel > INT16_MAX ||
        seaLevel <= buildMinY)
        return BEDROCK_INVALID_ARGUMENT;

    StrongholdEnv env = {0};
    env.list = (StrongPiece *)calloc(capacity, sizeof(*env.list));
    env.data = (uint8_t *)calloc(capacity, sizeof(*env.data));
    if (!env.list || !env.data)
    {
        free(env.list); free(env.data);
        return BEDROCK_OUT_OF_MEMORY;
    }
    env.nmax = (int)capacity; env.rng = *rng;
    env.typlast = env.typcur = env.portalIndex = -1;
    int rotation = (strongInt(&env, 4) + 2) % 4;
    StrongPiece *p = addStrongholdPiece(&env, BEDROCK_SH_START,
        anchor.x,64,anchor.z,rotation,0);
    extendStrongholdPiece(&env, p);
    while (env.pending && !env.status)
    {
        int pick = strongInt(&env, env.pending_count);
        StrongPiece *prev = NULL;
        p = env.pending;
        while (pick-- > 0) { prev = p; p = p->next; }
        if (prev) prev->next = p->next;
        else env.pending = p->next;
        if (env.pending_tail == p) env.pending_tail = prev;
        env.pending_count--; p->next = NULL;
        extendStrongholdPiece(&env, p);
    }

    BedrockStrongholdLayout out = {0};
    if (!env.status)
    {
        out.count = env.count; out.portalIndex = env.portalIndex;
        StrongBox bounds = env.list[0].bb;
        for (int i = 1; i < env.count; i++)
        {
            const StrongBox *b = &env.list[i].bb;
            if (b->minX < bounds.minX) bounds.minX = b->minX;
            if (b->minY < bounds.minY) bounds.minY = b->minY;
            if (b->minZ < bounds.minZ) bounds.minZ = b->minZ;
            if (b->maxX > bounds.maxX) bounds.maxX = b->maxX;
            if (b->maxY > bounds.maxY) bounds.maxY = b->maxY;
            if (b->maxZ > bounds.maxZ) bounds.maxZ = b->maxZ;
        }
        // Native stronghold constructor 0x33df2c6, not reference moveBelowSeaLevel.
        int top = bounds.maxY - bounds.minY + 1 + buildMinY + 5;
        int limit = seaLevel - 5;
        if (top < limit) top += strongInt(&env, limit - top);
        out.offsetY = top - bounds.maxY; out.draws = env.draws;
        out.min = (Pos3){bounds.minX,bounds.minY + out.offsetY,bounds.minZ};
        out.max = (Pos3){bounds.maxX,top,bounds.maxZ};
        for (int i = 0; i < env.count; i++)
        {
            const StrongPiece *q = env.list + i;
            BedrockStrongholdPiece piece = {0};
            piece.type = q->type; piece.rotation = q->rot; piece.depth = q->depth;
            piece.min = (Pos3){q->bb.minX,q->bb.minY + out.offsetY,q->bb.minZ};
            piece.max = (Pos3){q->bb.maxX,q->bb.maxY + out.offsetY,q->bb.maxZ};
            piece.variant = env.data[i]; piece.entranceRoll = q->entranceRoll;
            pieces[i] = piece;
        }
        *rng = env.rng; *layout = out;
    }
    free(env.list); free(env.data);
    return env.status;
}

int buildBedrockSelectedStrongholdLayoutModel(int release, uint64_t worldSeed,
    int chunkX, int chunkZ, int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockStrongholdPiece *pieces, size_t capacity, BedrockStrongholdLayout *layout)
{
    int64_t x = (int64_t)chunkX*16+2, z = (int64_t)chunkZ*16+2;
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) || !rng ||
        x < -16000000 || x > 16000000 || z < -16000000 || z > 16000000)
        return BEDROCK_INVALID_ARGUMENT;
    uint32_t seed;
    int status = getBedrockStructurePopulationSeedModel(MCBE_1_18_30,worldSeed,chunkX,chunkZ,&seed);
    if (status != BEDROCK_OK) return status;
    BedrockRandom state;
    bedrockSetSeed(&state,seed);
    // Shared start wrapper 0x2e1a761..0x2e1a767 burns nextInt31 before eligibility.
    (void)bedrockNextInt31(&state);
    status = buildBedrockStrongholdLayoutModel(release,(Pos){(int)x,(int)z},
        buildMinY,seaLevel,&state,pieces,capacity,layout);
    if (status == BEDROCK_OK) *rng = state;
    return status;
}

int getBedrockStrongholdChestPositionsModel(int release,
    const BedrockStrongholdPiece *piece, Pos3 positions[2], int *count)
{
    if (release != MCBE_1_18_30 || !piece || !positions || !count ||
        piece->type < BEDROCK_SH_START || piece->type > BEDROCK_SH_SMALL_CORRIDOR ||
        piece->rotation < 0 || piece->rotation > 3 || piece->min.x > piece->max.x ||
        piece->min.y > piece->max.y || piece->min.z > piece->max.z)
        return BEDROCK_INVALID_ARGUMENT;
    int sx = 0, sy = 0, sz = 0, n = 0;
    Pos3 local[2];
    if (piece->type == BEDROCK_SH_CHEST_CORRIDOR)
    {
        if (piece->variant != 0) return BEDROCK_INVALID_ARGUMENT;
        sx = 5; sy = 5; sz = 7;
        local[n++] = (Pos3){3,2,3};
    }
    if (piece->type == BEDROCK_SH_ROOM_CROSSING)
    {
        if (piece->variant < 0 || piece->variant > 4) return BEDROCK_INVALID_ARGUMENT;
        sx = 11; sy = 7; sz = 11;
        if (piece->variant == 2) local[n++] = (Pos3){3,4,8};
    }
    if (piece->type == BEDROCK_SH_LIBRARY)
    {
        if (piece->variant < 0 || piece->variant > 1) return BEDROCK_INVALID_ARGUMENT;
        sx = 14; sy = piece->variant ? 11 : 6; sz = 15;
        local[n++] = (Pos3){3,3,5};
        if (piece->variant) local[n++] = (Pos3){12,8,1};
    }
    int rot = piece->rotation;
    if (sx && ((int64_t)piece->max.x-piece->min.x+1 != (rot & 1 ? sz : sx) ||
        (int64_t)piece->max.z-piece->min.z+1 != (rot & 1 ? sx : sz) ||
        (int64_t)piece->max.y-piece->min.y+1 != sy))
        return BEDROCK_INVALID_ARGUMENT;
    Pos3 out[2];
    for (int i = 0; i < n; i++)
    {
        int64_t x = rot == 3 ? (int64_t)piece->max.x-local[i].z :
            (int64_t)piece->min.x+(rot == 1 ? local[i].z : local[i].x);
        int64_t y = (int64_t)piece->min.y+local[i].y;
        int64_t z = rot == 0 ? (int64_t)piece->max.z-local[i].z :
            (int64_t)piece->min.z+(rot & 1 ? local[i].x : local[i].z);
        if (x < INT_MIN || x > INT_MAX || y < INT_MIN || y > INT_MAX ||
            z < INT_MIN || z > INT_MAX)
            return BEDROCK_INVALID_ARGUMENT;
        out[i] = (Pos3){(int)x,(int)y,(int)z};
    }
    if (n) memcpy(positions,out,(size_t)n*sizeof(*out));
    *count = n;
    return BEDROCK_OK;
}

int rollBedrockStrongholdStoneShellModel(int release, Pos3 size, BedrockRandom *rng,
    uint8_t *stones, size_t capacity, uint32_t *draws)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) ||
        !rng || !stones || !draws || rng->index > 624 ||
        size.x < 1 || size.x > 64 || size.y < 1 || size.y > 64 || size.z < 1 || size.z > 64)
        return BEDROCK_INVALID_ARGUMENT;
    size_t volume = (size_t)size.x*size.y*size.z;
    if (capacity < volume) return BEDROCK_INSUFFICIENT_CAPACITY;
    BedrockRandom state = *rng;
    uint32_t count = 0;
    uint8_t *p = stones;
    for (int y = 0; y < size.y; y++)
        for (int x = 0; x < size.x; x++)
            for (int z = 0; z < size.z; z++, p++)
            {
                if (x != 0 && x != size.x-1 && y != 0 && y != size.y-1 && z != 0 && z != size.z-1)
                {
                    *p = BEDROCK_SH_STONE_INTERIOR;
                    continue;
                }
                float value = bedrockNextFloat(&state);
                count++;
                *p = value < 0.2f ? BEDROCK_SH_STONE_CRACKED :
                    value < 0.5f ? BEDROCK_SH_STONE_MOSSY :
                    value < 0.55f ? BEDROCK_SH_STONE_INFESTED : BEDROCK_SH_STONE_NORMAL;
            }
    *rng = state; *draws = count;
    return BEDROCK_OK;
}

int rollBedrockStrongholdPieceRngModel(int release,
    const BedrockStrongholdPiece *piece, uint32_t chestCreatedMask,
    BedrockRandom *rng, BedrockStrongholdPieceRng *result)
{
    if (release != MCBE_1_18_30 || !piece || !rng || !result || rng->index > 624 ||
        piece->type < BEDROCK_SH_START || piece->type > BEDROCK_SH_SMALL_CORRIDOR ||
        piece->rotation < 0 || piece->rotation > 3 || piece->min.x > piece->max.x ||
        piece->min.y > piece->max.y || piece->min.z > piece->max.z)
        return BEDROCK_INVALID_ARGUMENT;
    Pos3 size;
    int variantMax = 0, noEntrance = 0;
    switch (piece->type)
    {
    case BEDROCK_SH_START:
    case BEDROCK_SH_SPIRAL_STAIRCASE:
        noEntrance = piece->type == BEDROCK_SH_START;
        size = (Pos3){5,11,5}; break;
    case BEDROCK_SH_CORRIDOR:
        size = (Pos3){5,5,7}; variantMax = 3; break;
    case BEDROCK_SH_LEFT_TURN:
    case BEDROCK_SH_RIGHT_TURN:
        size = (Pos3){5,5,5}; break;
    case BEDROCK_SH_CHEST_CORRIDOR:
        size = (Pos3){5,5,7}; break;
    case BEDROCK_SH_STAIRS:
        size = (Pos3){5,11,8}; break;
    case BEDROCK_SH_ROOM_CROSSING:
        size = (Pos3){11,7,11}; variantMax = 4; break;
    case BEDROCK_SH_PRISON_HALL:
        size = (Pos3){9,5,11}; break;
    case BEDROCK_SH_FIVE_WAY_CROSSING:
        size = (Pos3){10,9,11}; variantMax = 15; break;
    case BEDROCK_SH_LIBRARY:
        size = (Pos3){14,piece->variant ? 11 : 6,15}; variantMax = 1; break;
    case BEDROCK_SH_PORTAL_ROOM:
        size = (Pos3){11,8,16}; noEntrance = 1; break;
    case BEDROCK_SH_SMALL_CORRIDOR:
    {
        int64_t length = piece->rotation & 1 ?
            (int64_t)piece->max.x-piece->min.x+1 : (int64_t)piece->max.z-piece->min.z+1;
        if (length < 1 || length > 3) return BEDROCK_INVALID_ARGUMENT;
        size = (Pos3){5,5,(int)length}; noEntrance = 1; break;
    }
    default:
        return BEDROCK_UNSUPPORTED;
    }
    if (piece->variant < 0 || piece->variant > variantMax ||
        (noEntrance ? piece->entranceRoll != -1 : piece->entranceRoll < 0 || piece->entranceRoll > 4))
        return BEDROCK_INVALID_ARGUMENT;
    int rot = piece->rotation;
    if ((int64_t)piece->max.x-piece->min.x+1 != (rot & 1 ? size.z : size.x) ||
        (int64_t)piece->max.z-piece->min.z+1 != (rot & 1 ? size.x : size.z) ||
        (int64_t)piece->max.y-piece->min.y+1 != size.y)
        return BEDROCK_INVALID_ARGUMENT;
    Pos3 chests[2]; int chestCount;
    int status = getBedrockStrongholdChestPositionsModel(release,piece,chests,&chestCount);
    if (status != BEDROCK_OK) return status;
    if (chestCreatedMask & ~((1u << chestCount)-1)) return BEDROCK_INVALID_ARGUMENT;

    BedrockRandom state = *rng;
    BedrockStrongholdPieceRng out = {0};
    out.shellSize = size; out.chestCreatedMask = chestCreatedMask;
    if (piece->type != BEDROCK_SH_SMALL_CORRIDOR)
    {
        status = rollBedrockStrongholdStoneShellModel(release,size,&state,out.stones,
            sizeof(out.stones),&out.shellDraws);
        if (status != BEDROCK_OK) return status;
        out.draws = out.shellDraws;
    }
    if (piece->type == BEDROCK_SH_CORRIDOR)
    {
        for (int i = 0; i < 4; i++)
            if (bedrockNextFloat(&state) < 0.1f) out.torchRollMask |= 1u << i;
        out.draws += 4;
    }
    if (piece->type == BEDROCK_SH_LIBRARY)
    {
        for (int i = 0; i < 520; i++)
            if (bedrockNextFloat(&state) <= 0.07f)
                out.webRollMask[i/64] |= UINT64_C(1) << (i%64);
        out.webDraws = 520; out.draws += 520;
    }
    if (piece->type == BEDROCK_SH_PORTAL_ROOM || piece->type == BEDROCK_SH_PRISON_HALL ||
        piece->type == BEDROCK_SH_FIVE_WAY_CROSSING)
    {
        // Every box has a unit extent, so every cell is marked boundary.
        // Dense-box Y/X/Z traversal matches each native loop's varying axes.
        static const Pos3 portalSizes[] = {
            {1,1,14},{1,1,14},{7,1,2},{7,1,1},{2,1,4},
            {2,1,4},{5,1,5},{3,1,3},{3,1,2},{3,1,1},
        };
        static const Pos3 prisonSizes[] = {{1,3,1},{1,3,1},{1,3,1},{1,3,1}};
        static const Pos3 fiveSizes[] = {{8,1,6},{1,4,5},{1,4,5},{3,1,3},{3,1,2},{3,1,2}};
        const Pos3 *sizes = piece->type == BEDROCK_SH_PORTAL_ROOM ? portalSizes :
            piece->type == BEDROCK_SH_PRISON_HALL ? prisonSizes : fiveSizes;
        int boxCount = piece->type == BEDROCK_SH_PORTAL_ROOM ? 10 :
            piece->type == BEDROCK_SH_PRISON_HALL ? 4 : 6;
        for (int i = 0; i < boxCount; i++)
        {
            uint32_t count;
            status = rollBedrockStrongholdStoneShellModel(release,sizes[i],&state,
                out.detailStones+out.detailDraws,sizeof(out.detailStones)-out.detailDraws,&count);
            if (status != BEDROCK_OK) return status;
            out.detailDraws += count;
        }
        out.draws += out.detailDraws;
    }
    if (piece->type == BEDROCK_SH_PORTAL_ROOM)
    {
        for (int i = 0; i < 12; i++)
            if (bedrockNextFloat(&state) > 0.9f) out.eyeRollMask |= 1u << i;
        out.draws += 12;
    }
    for (int i = 0; i < chestCount; i++)
        if (chestCreatedMask & (1u << i))
        {
            out.lootSeeds[i] = (uint32_t)bedrockNextInt31(&state);
            out.draws++;
        }
    *rng = state; *result = out;
    return BEDROCK_OK;
}

