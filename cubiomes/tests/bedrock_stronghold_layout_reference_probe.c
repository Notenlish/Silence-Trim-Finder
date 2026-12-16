/* Diagnostic against EXTERNAL cubiomes-bedrock commit
 * 294c72ab0392dd818a91d293dbd5774d4874d64b. Not game observations.
 * Compile with its include directory and source files, not this project's.
 * Including the external translation unit exposes its private RNG accounting
 * for comparison only; no external implementation is vendored here.
 */
#include "finders.c"
#include <stdio.h>

/* The final construction draw is the reference's height adjustment. Recover
 * its tempered value without advancing the external reference RNG. This is
 * reference evidence only; native height rules are checked separately. */
static void printHeightAudit(const char *name, const Piece *pieces, int count,
    int nativeMargin)
{
    MTRngState state;
    mt_get_state(&state);
    uint32_t raw = state.MT[state.index - 1];
    raw ^= raw >> 11;
    raw ^= (raw << 7) & UINT32_C(0x9d2c5680);
    raw ^= (raw << 15) & UINT32_C(0xefc60000);
    raw ^= raw >> 18;
    int minY = pieces[0].bb.minY, maxY = pieces[0].bb.maxY;
    for (int i = 1; i < count; i++)
    {
        if (pieces[i].bb.minY < minY) minY = pieces[i].bb.minY;
        if (pieces[i].bb.maxY > maxY) maxY = pieces[i].bb.maxY;
    }
    int height = maxY - minY + 1;
    int nativeTop = height - 64 + 5;
    int limit = 63 - nativeMargin;
    if (nativeTop < limit) nativeTop += raw % (limit - nativeTop);
    printf("{\"structure\":\"%s\",\"piece_count\":%d,\"height\":%d,"
           "\"reference_bounds_y\":[%d,%d],\"height_raw_word\":%u,"
           "\"native_margin\":%d,\"native_top\":%d,\"correction\":%d}",
           name, count, height, minY, maxY, raw, nativeMargin, nativeTop,
           nativeTop - maxY);
}

static int inspectHeights(void)
{
    StrongholdLayout layout;
    Piece mine[MINESHAFT_PIECES_MAX];
    int count = getStrongholdLayout(&layout, MC_1_18, UINT64_C(1), -158, 85);
    if (count <= 0 || count == SH_PIECES_MAX) return 1;
    printf("{\"reference_commit\":\"294c72ab0392dd818a91d293dbd5774d4874d64b\",\"stages\":[");
    printHeightAudit("stronghold", layout.pieces, count, 5);
    count = getMineshaftPieces(mine, MINESHAFT_PIECES_MAX,
        MC_1_18, UINT64_C(1), -156, 92, MINESHAFT_NORMAL);
    if (count <= 0 || count == MINESHAFT_PIECES_MAX) return 1;
    printf(",");
    printHeightAudit("mineshaft", mine, count, 10);
    puts("]}");
    return 0;
}

static uint64_t hashWord(uint64_t hash, int value)
{
    uint32_t word = (uint32_t)value;
    for (int byte = 0; byte < 4; byte++)
    {
        hash ^= (word >> (byte * 8)) & 255;
        hash *= UINT64_C(1099511628211);
    }
    return hash;
}

/* Explicit construction state, with native height correction only. All layout
 * fields still come from the pinned reference, not new game observations. */
static int inspectStrongholdConstructionFixtures(void)
{
    uint32_t overlapSeed = setPopulationSeed(UINT64_C(1), -158, 85);
    const uint32_t seeds[] = {0,1,2,3,4,5,42,UINT32_MAX,42,overlapSeed};
    puts("/* External reference 294c72ab0392dd818a91d293dbd5774d4874d64b. */");
    puts("/* Reference-guided stronghold pieces with native height; NOT game observations. */");
    puts("static const StrongLayoutFixture strongLayoutFixtures[] = {");
    for (int sample = 0; sample < 10; sample++)
    {
        Piece pieces[4096]; uint8_t data[4096]; StrongholdEnv env;
        memset(&env,0,sizeof(env)); memset(pieces,0,sizeof(pieces)); memset(data,0,sizeof(data));
        env.list = pieces; env.data = data; env.nmax = 4096;
        env.typlast = env.typcur = -1;
        int skip = sample == 9 ? 1 : sample == 8 ? 623 : 0;
        int x = sample == 9 ? -2526 : sample == 7 ? -16000000 : 0;
        int z = sample == 9 ? 1362 : sample == 7 ? 16000000 : 0;
        setSeed(seeds[sample]); skipNextN(skip);
        Piece *p = addStrongholdPiece(&env,SH_START,x,64,z,(nextInt(4)+2)%4,0);
        if (!p) return 1;
        extendStrongholdPiece(&env,p);
        while (env.pending)
        {
            int pick = nextInt(env.pending_count); Piece *prev = NULL;
            p = env.pending;
            while (pick-- > 0) { prev = p; p = p->next; }
            if (prev) prev->next = p->next; else env.pending = p->next;
            if (env.pending_tail == p) env.pending_tail = prev;
            env.pending_count--; p->next = NULL;
            extendStrongholdPiece(&env,p);
        }
        if (env.count == 4096) return 1;
        int minY = pieces[0].bb.minY, maxY = pieces[0].bb.maxY, portal = -1;
        for (int i = 0; i < env.count; i++)
        {
            if (pieces[i].bb.minY < minY) minY = pieces[i].bb.minY;
            if (pieces[i].bb.maxY > maxY) maxY = pieces[i].bb.maxY;
            if (pieces[i].type == SH_PORTAL_ROOM) portal = i;
        }
        int top = maxY - minY + 1 - 64 + 5;
        if (top < 58) top += mt_next() % (58-top);
        int offset = top-maxY;
        offsetPiecesVertically(pieces,env.count,offset);
        uint64_t hash = UINT64_C(14695981039346656037);
        for (int i = 0; i < env.count; i++)
        {
            const Piece *q = pieces+i;
            const int fields[] = {q->type,q->rot,q->depth,
                q->bb.minX,q->bb.minY,q->bb.minZ,q->bb.maxX,q->bb.maxY,q->bb.maxZ,data[i]};
            for (int j = 0; j < 10; j++) hash = hashWord(hash,fields[j]);
        }
        printf("    {%uU,%d,%d,%d,%d,%d,%d,UINT64_C(0x%llx),%uU},\n",
            seeds[sample],skip,x,z,env.count,offset,portal,(unsigned long long)hash,mt_next());
    }
    puts("};"); return 0;
}

/* Explicit-state construction comparisons, NOT game/native layout fixtures.
 * Native height corrections are applied after reference child construction.
 * Hash covers every piece in order: type/rotation/depth, bounds and sections.
 * Reference does not retain rail/spider flags, so they are not in this hash. */
static int inspectConstructionFixtures(void)
{
    uint32_t overlapSeed = setCarverSeed(UINT64_C(1), -156, 92);
    const uint32_t seeds[] = {0,1,2,3,4,5,42,UINT32_MAX,42,overlapSeed};
    puts("/* External reference 294c72ab0392dd818a91d293dbd5774d4874d64b. */");
    puts("/* Reference-guided pieces with native normal height correction; NOT game observations. */");
    puts("static const MineLayoutFixture mineLayoutFixtures[] = {");
    for (int sample = 0; sample < 10; sample++)
    {
        Piece pieces[MINESHAFT_PIECES_MAX];
        MineshaftEnv env;
        memset(&env, 0, sizeof(env)); memset(pieces, 0, sizeof(pieces));
        env.list = pieces; env.nmax = MINESHAFT_PIECES_MAX; env.type = MINESHAFT_NORMAL;
        int skip = sample == 9 ? 3 : sample == 8 ? 623 : 0;
        int x = sample == 9 ? -2494 : sample == 7 ? -16000000 : 0;
        int z = sample == 9 ? 1474 : sample == 7 ? 16000000 : 0;
        setSeed(seeds[sample]); skipNextN(skip);
        Piece *root = addMineshaftRoom(&env, x, 50, z);
        if (!root) return 1;
        addMineshaftChildren(&env, root);
        if (env.count == MINESHAFT_PIECES_MAX) return 1;
        int minY = pieces[0].bb.minY, maxY = pieces[0].bb.maxY;
        for (int i = 1; i < env.count; i++)
        {
            if (pieces[i].bb.minY < minY) minY = pieces[i].bb.minY;
            if (pieces[i].bb.maxY > maxY) maxY = pieces[i].bb.maxY;
        }
        int top = maxY - minY + 1 - 64 + 5;
        if (top < 53) top += mt_next() % (53 - top);
        int offset = top - maxY;
        offsetPiecesVertically(pieces, env.count, offset);
        uint64_t hash = UINT64_C(14695981039346656037);
        for (int i = 0; i < env.count; i++)
        {
            Piece *p = pieces + i;
            int sections = p->type == MSHFT_CORRIDOR ?
                ((p->rot == 0 || p->rot == 2) ? p->bb.maxZ - p->bb.minZ + 1 :
                    p->bb.maxX - p->bb.minX + 1) / 5 : 0;
            const int fields[] = {p->type,p->rot,p->depth,
                p->bb.minX,p->bb.minY,p->bb.minZ,p->bb.maxX,p->bb.maxY,p->bb.maxZ,sections};
            for (int j = 0; j < 10; j++) hash = hashWord(hash, fields[j]);
        }
        printf("    {%uU,%d,%d,%d,%d,%d,UINT64_C(0x%llx),%uU},\n",
            seeds[sample],skip,x,z,env.count,offset,(unsigned long long)hash,mt_next());
    }
    puts("};");
    return 0;
}

static int inspectMineshafts(void)
{
    Pos starts[128];
    Piece pieces[MINESHAFT_PIECES_MAX];
    int startsCount = getMineshafts(MC_1_18, UINT64_C(1), -174, 73, -142, 105,
                                  starts, 128);
    if (startsCount > 128) return 1;
    printf("{\"reference_commit\":\"294c72ab0392dd818a91d293dbd5774d4874d64b\","
           "\"limitation\":\"Reference candidates, normal mineshafts only, finite 33x33 start search\",\"pieces\":[");
    int selected = 0;
    for (int s = 0; s < startsCount; s++)
    {
        int cx = floordiv(starts[s].x, 16), cz = floordiv(starts[s].z, 16);
        int count = getMineshaftPieces(pieces, MINESHAFT_PIECES_MAX,
                                      MC_1_18, UINT64_C(1), cx, cz, MINESHAFT_NORMAL);
        if (count == MINESHAFT_PIECES_MAX) return 1;
        for (int i = 0; i < count; i++)
        {
            Piece *p = pieces + i;
            if (p->bb.maxX < -2528 || p->bb.minX > -2513 ||
                p->bb.maxZ < 1424 || p->bb.minZ > 1439) continue;
            printf("%s{\"start_chunk\":[%d,%d],\"layout_index\":%d,"
                   "\"name\":\"%s\",\"rotation\":%d,\"bounds\":[%d,%d,%d,%d,%d,%d]}",
                   selected++ ? "," : "", cx, cz, i, p->name, p->rot,
                   p->bb.minX, p->bb.minY, p->bb.minZ,
                   p->bb.maxX, p->bb.maxY, p->bb.maxZ);
        }
    }
    puts("]}");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--stronghold-construction-fixtures") == 0)
        return inspectStrongholdConstructionFixtures();
    if (argc == 2 && strcmp(argv[1], "--construction-fixtures") == 0)
        return inspectConstructionFixtures();
    if (argc == 2 && strcmp(argv[1], "--height-audit") == 0)
        return inspectHeights();
    if (argc == 2 && strcmp(argv[1], "--mineshafts") == 0)
        return inspectMineshafts();
    if (argc != 1) return 1;
    StrongholdLayout layout;
    int count = getStrongholdLayout(&layout, MC_1_18, UINT64_C(1), -158, 85);
    int cursor = 0, selected = 0;
    printf("{\"reference_commit\":\"294c72ab0392dd818a91d293dbd5774d4874d64b\","
           "\"world_seed\":\"1\",\"start_chunk\":[-158,85],"
           "\"population_chunk\":[-158,89],\"layout_piece_count\":%d,\"pieces\":[", count);
    for (int i = 0; i < count; i++)
    {
        const Piece *p = layout.pieces + i;
        int calls = strongholdPieceRngCountInChunk(p, layout.data[i], -158, 89);
        /* Include zero-draw intersecting filler pieces as well. */
        if (p->bb.maxX < -2528 || p->bb.minX > -2513 ||
            p->bb.maxZ < 1424 || p->bb.minZ > 1439)
            continue;
        printf("%s{\"layout_index\":%d,\"name\":\"%s\",\"rotation\":%d,"
               "\"data\":%u,\"bounds\":[%d,%d,%d,%d,%d,%d],"
               "\"reference_entry_word\":%d,\"reference_draw_count\":%d}",
               selected++ ? "," : "", i, p->name, p->rot, layout.data[i],
               p->bb.minX, p->bb.minY, p->bb.minZ,
               p->bb.maxX, p->bb.maxY, p->bb.maxZ, cursor, calls);
        cursor += calls;
    }
    printf("],\"reference_total_draws\":%d}\n", cursor);
    return count == SH_PIECES_MAX || count == 0;
}
