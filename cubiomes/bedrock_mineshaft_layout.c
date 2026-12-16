/* Normal mineshaft child rules adapted from FragrantResult186/cubiomes-bedrock
 * 294c72ab0392dd818a91d293dbd5774d4874d64b, finders.c/util.h.
 * Copyright (c) 2020 Cubitect. MIT license; see LICENSE.
 * Explicit-state integration and native height/flag audit: docs/bedrock-mineshafts.md.
 */
#include "bedrock_mineshaft.h"
#include <stdlib.h>
#include <string.h>

typedef struct MineBuild
{
    BedrockMineshaftPiece *pieces;
    size_t count, capacity;
    BedrockRandom rng;
    uint64_t draws;
    int status;
} MineBuild;

static int mineInt(MineBuild *b, int bound)
{
    b->draws++;
    return bedrockNextInt(&b->rng, bound);
}

static int mineBoolean(MineBuild *b)
{
    b->draws++;
    // Native MT boolean slot +0x20 -> 0xc3ede0 tests bit 27.
    return (bedrockNextUInt(&b->rng) & UINT32_C(0x08000000)) != 0;
}

static BedrockMineshaftPiece mineBox(int type, int rot, int depth,
    int x, int y, int z, int ox, int oy, int sx, int sy, int sz)
{
    BedrockMineshaftPiece p = {0};
    p.type = type; p.rotation = rot; p.depth = depth;
    p.min.y = y + oy; p.max.y = p.min.y + sy - 1;
    if (rot == 0 || rot == 2)
    {
        p.min.x = x + ox; p.max.x = p.min.x + sx - 1;
        p.min.z = rot == 0 ? z - sz + 1 : z;
        p.max.z = p.min.z + sz - 1;
    }
    else
    {
        p.min.z = z + ox; p.max.z = p.min.z + sx - 1;
        p.min.x = rot == 3 ? x - sz + 1 : x;
        p.max.x = p.min.x + sz - 1;
    }
    return p;
}

static int mineCollides(const MineBuild *b, const BedrockMineshaftPiece *p)
{
    for (size_t i = 0; i < b->count; i++)
    {
        const BedrockMineshaftPiece *q = b->pieces + i;
        if (p->min.x <= q->max.x && p->max.x >= q->min.x &&
            p->min.y <= q->max.y && p->max.y >= q->min.y &&
            p->min.z <= q->max.z && p->max.z >= q->min.z)
            return 1;
    }
    return 0;
}

static void mineChildren(MineBuild *b, BedrockMineshaftPiece p);

static void mineExtend(MineBuild *b, int x, int y, int z, int rot, int depth)
{
    if (b->status || depth > 8 || abs(x - b->pieces[0].min.x) > 80 ||
        abs(z - b->pieces[0].min.z) > 80)
        return;
    int choice = mineInt(b, 100);
    BedrockMineshaftPiece p;
    if (choice >= 80)
    {
        int sy = mineInt(b, 4) == 0 ? 7 : 3;
        p = mineBox(BEDROCK_MINE_CROSSING, rot, depth + 1,
            x, y, z, -1, 0, 5, sy, 5);
        if (mineCollides(b, &p)) return;
    }
    else if (choice >= 70)
    {
        p = mineBox(BEDROCK_MINE_STAIRS, rot, depth + 1,
            x, y, z, 0, -5, 3, 8, 9);
        if (mineCollides(b, &p)) return;
    }
    else
    {
        int sections = mineInt(b, 3) + 2;
        for (;; sections--)
        {
            if (!sections) return;
            p = mineBox(BEDROCK_MINE_CORRIDOR, rot, depth + 1,
                x, y, z, 0, 0, 3, 3, sections * 5);
            if (!mineCollides(b, &p)) break;
        }
        p.sections = sections;
        p.hasRails = mineInt(b, 3) == 0;
        if (!p.hasRails) p.hasSpider = mineInt(b, 23) == 0;
    }
    // A full buffer is only exhausted when a child actually survives the
    // collision checks. Rejected attempts still consume construction draws.
    if (b->count == b->capacity)
    {
        b->status = BEDROCK_INSUFFICIENT_CAPACITY;
        return;
    }
    b->pieces[b->count++] = p;
    mineChildren(b, p);
}

static void mineRoomChildren(MineBuild *b, BedrockMineshaftPiece p)
{
    // Normal room consumes the native float even though its probability is 1.
    bedrockNextFloat(&b->rng); b->draws++;
    int vertical = p.max.y - p.min.y - 3;
    if (vertical < 1) vertical = 1;
    for (int side = 0; side < 4 && !b->status; side++)
    {
        int length = side < 2 ? p.max.x - p.min.x + 1 : p.max.z - p.min.z + 1;
        for (int j = 0; j < length && !b->status; j += 4)
        {
            j += mineInt(b, length);
            if (j + 3 > length) break;
            int y = p.min.y + mineInt(b, vertical) + 1;
            if (side == 0) mineExtend(b, p.min.x + j, y, p.min.z - 1, 0, p.depth);
            if (side == 1) mineExtend(b, p.min.x + j, y, p.max.z + 1, 2, p.depth);
            if (side == 2) mineExtend(b, p.min.x - 1, y, p.min.z + j, 3, p.depth);
            if (side == 3) mineExtend(b, p.max.x + 1, y, p.min.z + j, 1, p.depth);
        }
    }
}

static void mineCorridorChildren(MineBuild *b, BedrockMineshaftPiece p)
{
    int branch = mineInt(b, 4);
    int y = p.min.y - 1 + mineInt(b, 3);
    int x, z, rot;
    if (branch <= 1)
    {
        rot = p.rotation;
        x = rot == 3 ? p.min.x - 1 : rot == 1 ? p.max.x + 1 : p.min.x;
        z = rot == 0 ? p.min.z - 1 : rot == 2 ? p.max.z + 1 : p.min.z;
    }
    else if (p.rotation == 0 || p.rotation == 2)
    {
        rot = branch == 2 ? 3 : 1;
        x = branch == 2 ? p.min.x - 1 : p.max.x + 1;
        z = p.rotation == 0 ? p.min.z : p.max.z - 3;
    }
    else
    {
        rot = branch == 2 ? 0 : 2;
        x = p.rotation == 3 ? p.min.x : p.max.x - 3;
        z = branch == 2 ? p.min.z - 1 : p.max.z + 1;
    }
    mineExtend(b, x, y, z, rot, p.depth);
    if (p.depth >= 8 || b->status) return;
    int alongZ = p.rotation == 0 || p.rotation == 2;
    int start = (alongZ ? p.min.z : p.min.x) + 3;
    int end = alongZ ? p.max.z : p.max.x;
    for (int at = start; at + 3 <= end && !b->status; at += 5)
    {
        int side = mineInt(b, 5);
        if (side > 1) continue;
        if (alongZ)
            mineExtend(b, side ? p.max.x + 1 : p.min.x - 1,
                p.min.y, at, side ? 1 : 3, p.depth + 1);
        else
            mineExtend(b, at, p.min.y, side ? p.max.z + 1 : p.min.z - 1,
                side ? 2 : 0, p.depth + 1);
    }
}

static void mineCrossChildren(MineBuild *b, BedrockMineshaftPiece p)
{
    // Incoming direction omits the entrance. Preserve native child order.
    if (p.rotation != 2)
        mineExtend(b, p.min.x + 1, p.min.y, p.min.z - 1, 0, p.depth);
    if (p.rotation >= 2 || p.rotation == 1)
        mineExtend(b, p.min.x + 1, p.min.y, p.max.z + 1, 2, p.depth);
    if (p.rotation != 1)
        mineExtend(b, p.min.x - 1, p.min.y, p.min.z + 1, 3, p.depth);
    if (p.rotation != 3)
        mineExtend(b, p.max.x + 1, p.min.y, p.min.z + 1, 1, p.depth);
    if (p.max.y - p.min.y + 1 <= 3 || b->status) return;
    for (int side = 0; side < 4 && !b->status; side++)
    {
        if (!mineBoolean(b)) continue;
        if (side == 0) mineExtend(b, p.min.x + 1, p.min.y + 4, p.min.z - 1, 0, p.depth);
        if (side == 1) mineExtend(b, p.min.x - 1, p.min.y + 4, p.min.z + 1, 3, p.depth);
        if (side == 2) mineExtend(b, p.max.x + 1, p.min.y + 4, p.min.z + 1, 1, p.depth);
        if (side == 3) mineExtend(b, p.min.x + 1, p.min.y + 4, p.max.z + 1, 2, p.depth);
    }
}

static void mineChildren(MineBuild *b, BedrockMineshaftPiece p)
{
    if (b->status) return;
    if (p.type == BEDROCK_MINE_ROOM) mineRoomChildren(b, p);
    if (p.type == BEDROCK_MINE_CORRIDOR) mineCorridorChildren(b, p);
    if (p.type == BEDROCK_MINE_CROSSING) mineCrossChildren(b, p);
    if (p.type == BEDROCK_MINE_STAIRS)
    {
        int rot = p.rotation;
        int x = rot == 3 ? p.min.x - 1 : rot == 1 ? p.max.x + 1 : p.min.x;
        int z = rot == 0 ? p.min.z - 1 : rot == 2 ? p.max.z + 1 : p.min.z;
        mineExtend(b, x, p.min.y, z, rot, p.depth);
    }
}

int buildBedrockMineshaftLayoutModel(int release, Pos anchor,
    int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockMineshaftPiece *pieces, size_t capacity, BedrockMineshaftLayout *layout)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) ||
        !rng || !pieces || !layout || rng->index > 624 ||
        !capacity || capacity > 4096 || anchor.x < -16000000 || anchor.x > 16000000 ||
        anchor.z < -16000000 || anchor.z > 16000000 || buildMinY < INT16_MIN ||
        buildMinY > INT16_MAX - 5 || seaLevel < INT16_MIN || seaLevel > INT16_MAX || seaLevel <= buildMinY)
        return BEDROCK_INVALID_ARGUMENT;
    MineBuild b = {0};
    b.pieces = (BedrockMineshaftPiece *)calloc(capacity, sizeof(*pieces));
    if (!b.pieces) return BEDROCK_OUT_OF_MEMORY;
    b.capacity = capacity; b.rng = *rng;
    BedrockMineshaftPiece room = {0};
    room.min = (Pos3){anchor.x, 50, anchor.z};
    room.max.z = anchor.z + 7 + mineInt(&b, 6);
    room.max.y = 54 + mineInt(&b, 6);
    room.max.x = anchor.x + 7 + mineInt(&b, 6);
    b.pieces[b.count++] = room;
    mineChildren(&b, room);
    BedrockMineshaftLayout out = {0};
    if (!b.status)
    {
        out.min = room.min; out.max = room.max;
        for (size_t i = 1; i < b.count; i++)
        {
            BedrockMineshaftPiece *p = b.pieces + i;
            if (p->min.x < out.min.x) out.min.x = p->min.x;
            if (p->min.y < out.min.y) out.min.y = p->min.y;
            if (p->min.z < out.min.z) out.min.z = p->min.z;
            if (p->max.x > out.max.x) out.max.x = p->max.x;
            if (p->max.y > out.max.y) out.max.y = p->max.y;
            if (p->max.z > out.max.z) out.max.z = p->max.z;
        }
        BedrockMineshaftHeight height;
        b.status = rollBedrockMineshaftHeightModel(MCBE_1_18_30, out.min.y, out.max.y,
            buildMinY, seaLevel, &b.rng, &height);
        if (!b.status)
        {
            out.offsetY = height.offsetY; out.min.y = height.minY; out.max.y = height.maxY;
            out.count = (int)b.count; out.draws = b.draws + height.draws;
            for (size_t i = 0; i < b.count; i++)
            {
                b.pieces[i].min.y += out.offsetY;
                b.pieces[i].max.y += out.offsetY;
            }
            memcpy(pieces, b.pieces, b.count * sizeof(*pieces));
            *layout = out; *rng = b.rng;
        }
    }
    free(b.pieces);
    return b.status;
}
