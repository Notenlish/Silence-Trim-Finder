/* Adapted from FragrantResult186/cubiomes-bedrock, commit b790b76f54fdd3afd1cb99674eb3fea1923a1bd7. MIT; see LICENSES/cubiomes-bedrock-MIT.txt. */
#include "bedrock_ancient_city_jigsaw_private.h"
#include "bedrock_rng.h"
enum { AC_CITY_CENTER, AC_ENTRANCE, AC_STRUCTURES, AC_WALLS, AC_SCULK };
#include "tables/bedrock_ancient_city_jigsaw_1_19_reference.h"

#include <stdlib.h>
#include <string.h>

static BB bb3(int a,int b,int c,int d,int e,int f) { return (BB){a,b,c,d,e,f}; }
static int contains(const BB *a,const BB *b) { return a->minX<=b->minX && a->minY<=b->minY && a->minZ<=b->minZ && a->maxX>=b->maxX && a->maxY>=b->maxY && a->maxZ>=b->maxZ; }
static int intersects(const BB *a,const BB *b) { return a->maxX>=b->minX && a->minX<=b->maxX && a->maxY>=b->minY && a->minY<=b->maxY && a->maxZ>=b->minZ && a->minZ<=b->maxZ; }
static int inBB(const BB *a,Pos3 p) { return p.x>=a->minX && p.x<=a->maxX && p.y>=a->minY && p.y<=a->maxY && p.z>=a->minZ && p.z<=a->maxZ; }

static const Pos3    g_dir[6]       = {{0,-1,0}, {0,1,0}, {0,0,-1}, {0,0,1}, {-1,0,0}, {1,0,0}};
static const uint8_t g_opposite[6]  = {1, 0, 3, 2, 5, 4};
static const uint8_t g_cw[6]        = {0, 1, 5, 4, 2, 3};

// Fisher-Yates shuffle
static void shuffle(BedrockRandom *rng, void *arr, int n, size_t sz)
{
    char *a = (char*) arr;
    for (int i = 1; i < n; i++)
    {
        int j = bedrockNextInt(rng, i + 1);
        if (j == i)
            continue;
        for (size_t b = 0; b < sz; b++)
        {
            char t = a[i*sz + b];
            a[i*sz + b] = a[j*sz + b];
            a[j*sz + b] = t;
        }
    }
}



static BB jigsawBB(const JigsawTemplate *t, Pos3 pos, int rot)
{
    int dx = ((rot & 1) ? t->sz : t->sx) - 1;
    int dz = ((rot & 1) ? t->sx : t->sz) - 1;
    int x = (rot == 1 || rot == 2) ? pos.x - dx : pos.x;
    int z = (rot == 2 || rot == 3) ? pos.z - dz : pos.z;
    return bb3(x, pos.y, z, x + dx, pos.y + t->sy - 1, z + dz);
}

static int getJigsaws(Jigsaw *out, const JigsawSet *s, const JigsawTemplate *t, Pos3 pos, int rot)
{
    for (int i = 0; i < t->blockCnt; i++)
    {
        const JigsawBlock *b = &s->blocks[t->block + i];
        int x = b->x, z = b->z, f = b->facing;
        for (int r = 0; r < rot; r++)
        {
            int tmp = x;
            x = -z;
            z = tmp;
            f = g_cw[f];
        }
        out[i] = (Jigsaw) {{pos.x + x, pos.y + b->y, pos.z + z}, f, b->name, b->pool, b->target};
    }
    return t->blockCnt;
}

static Pos3 jigsawAnchor(BedrockRandom *rng, const JigsawSet *set, int tmpl, int rot, int name)
{
    Jigsaw js[BLOCK_MAX];
    int jn = getJigsaws(js, set, &set->tmpls[tmpl], (Pos3){0, 0, 0}, rot);
    shuffle(rng, js, jn, sizeof(*js));
    for (int i = 0; i < jn; i++) {
        if (js[i].name == name)
            return js[i].pos;
    }
    return (Pos3){0, 0, 0};
}

static int shuffledTemplates(BedrockRandom *rng, uint16_t *out, const JigsawSet *s, int pool)
{
    const JigsawPool *jp = &s->pools[pool];
    int cnt = 0;
    for (int i = 0; i < jp->entryCnt; i++)
    {
        const JigsawEntry *e = &s->entries[jp->entry + i];
        for (int w = 0; w < e->weight && cnt < TMPL_MAX; w++) {
            out[cnt++] = e->tmpl;
        }
    }
    shuffle(rng, out, cnt, sizeof(*out));
    return cnt;
}

static Pos3 target(const Jigsaw *j)
{
    Pos3 d = g_dir[j->facing];
    return (Pos3) {
        j->pos.x + d.x,
        j->pos.y + d.y,
        j->pos.z + d.z
    };
}

static int addSpace(Placer *pl, BB bb, int level, int used)
{
    if (pl->spN == pl->spCap)
    {
        int cap = pl->spCap ? 2 * pl->spCap : 256;
        Space *sp = (Space*) realloc(pl->sp, cap * sizeof(*sp));
        if (!sp)
        {
            pl->error = BEDROCK_OUT_OF_MEMORY;
            return 0;
        }
        pl->sp = sp;
        pl->spCap = cap;
    }
    pl->sp[pl->spN++] = (Space) { bb, level, used };
    return 1;
}

static int isFree(const Placer *pl, const BB *bb, int level)
{
    int in = 0;
    for (int i = 0; i < pl->spN; i++)
    {
        const Space *s = &pl->sp[i];
        if (s->level != level)
            continue;
        if (!s->used)
            in |= contains(&s->bb, bb);
        else if (intersects(&s->bb, bb))
            return 0;
    }
    return in;
}

static int tryPlace(Placer *pl, int par, const Jigsaw *pj, int pool, int level)
{
    const JigsawSet *s = pl->set;
    const JigsawPiece pa = pl->p[par];
    uint16_t tmpls[TMPL_MAX];
    int cnt = shuffledTemplates(pl->rng, tmpls, s, pool);
    Pos3 tgt = target(pj);
    int inside = inBB(&pa.bb, tgt);

    for (int i = 0; i < cnt; i++)
    {
        if (tmpls[i] == JIGSAW_EMPTY)
            return 1;
        const JigsawTemplate *t = &s->tmpls[tmpls[i]];
        uint8_t rots[4] = {1, 2, 3, 0};
        shuffle(pl->rng, rots, 4, 1);
        for (int r = 0; r < 4; r++)
        {
            Jigsaw js[BLOCK_MAX];
            int jn = getJigsaws(js, s, t, (Pos3){0, 0, 0}, rots[r]);
            shuffle(pl->rng, js, jn, sizeof(*js));
            for (int k = 0; k < jn; k++)
            {
                if (js[k].facing != g_opposite[pj->facing] || js[k].name != pj->target)
                    continue;
                Pos3 pos = {
                    tgt.x - js[k].pos.x,
                    tgt.y - js[k].pos.y,
                    tgt.z - js[k].pos.z
                };
                BB bb = jigsawBB(t, pos, rots[r]);
                if (inside && !addSpace(pl, pa.bb, ++level, 0))
                    return 1;
                if (!isFree(pl, &bb, level))
                    continue;
                if (pl->n >= pl->cap)
                {
                    /* Internal reference-model limit, not caller capacity. */
                    pl->error = BEDROCK_UNSUPPORTED;
                    return 1;
                }
                if (addSpace(pl, bb, level, 1))
                {
                    pl->level[pl->n] = level;
                    pl->p[pl->n++] = (JigsawPiece){pos, bb, tmpls[i], rots[r], pa.depth + 1, 0};
                }
                return 1;
            }
        }
    }
    return 0;
}

static void addPiece(Placer *pl, int idx)
{
    const JigsawSet *s = pl->set;
    const JigsawPiece p = pl->p[idx];
    if (p.depth > s->maxDepth)
        return;

    Jigsaw js[BLOCK_MAX];
    int jn = getJigsaws(js, s, &s->tmpls[p.tmpl], p.pos, p.rot);
    shuffle(pl->rng, js, jn, sizeof(*js));

    for (int k = 0; k < jn; k++)
    {
        int pool = js[k].pool;
        if (pool < 0)
            continue;
        int fallback = s->pools[pool].fallback;
        int ok = p.depth < s->maxDepth && tryPlace(pl, idx, &js[k], pool, pl->level[idx]);
        if (!ok && fallback >= 0)
            tryPlace(pl, idx, &js[k], fallback, pl->level[idx]);
    }
}

static int placeJigsaw(BedrockRandom *rng, JigsawPiece *out, int cap, const JigsawSet *set, int tmpl, Pos3 pos, int rot)
{
    if (cap <= 0)
        return 0;
    BB bb = jigsawBB(&set->tmpls[tmpl], pos, rot);
    int d = set->maxDist;
    int x = bb.minX + (bb.maxX - bb.minX+1)/2;
    int y = bb.minY + (bb.maxY - bb.minY+1)/2;
    int z = bb.minZ + (bb.maxZ - bb.minZ+1)/2;

    Placer pl = {set, out, 1, cap, (int*) calloc(cap, sizeof(int)), NULL, 0, 0, rng, 0};
    out[0] = (JigsawPiece) {pos, bb, tmpl, rot, 0, 0};
    if (!pl.level) pl.error=BEDROCK_OUT_OF_MEMORY;
    if (pl.level &&
        addSpace(&pl, bb3(x - d, y - d, z - d, x + d, y + d, z + d), 0, 0) &&
        addSpace(&pl, bb, 0, 1))
    {
        for (int i = 0; i < pl.n && !pl.error; i++) {
            addPiece(&pl, i);
        }
    }
    free(pl.level);
    free(pl.sp);
    return pl.error ? -pl.error : pl.n;
}

int getBedrockAncientCityPiecesModel(int release, uint64_t seed, int regionX,
    int regionZ, BedrockAncientCityPiece *pieces, size_t capacity, size_t *count)
{
    if (!count || (!pieces && capacity) ||
        (release!=MCBE_1_19_0 && release!=MCBE_1_20_0 &&
         release!=MCBE_1_21_0 && release!=MCBE_1_21_90 &&
         release!=MCBE_1_21_130 && release!=MCBE_1_26_10 &&
         release!=MCBE_1_26_30 && release!=MCBE_1_26_50))
        return BEDROCK_INVALID_ARGUMENT;
    const JigsawSet *set=release==MCBE_1_19_0 ? &g_ancient_city : &g_ancient_city_1_20;
    BedrockAncientCityStart start;
    int status=getBedrockAncientCityStartModel(release,seed,regionX,regionZ,&start);
    if(status!=BEDROCK_OK) return status;
    /* Jigsaw arithmetic has a bounded footprint. Keep all intermediate int
     * operations safely inside the representable range. */
    if(start.candidate.x < -30000000 || start.candidate.x > 30000000 ||
       start.candidate.z < -30000000 || start.candidate.z > 30000000)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom rng;
    bedrockSetSeed(&rng,bedrockRegionSeed(seed,regionX,regionZ,20083232));
    bedrockSkip(&rng,6);
    int tmpl=set->entries[set->pools[AC_POOL_CITY_CENTER].entry + start.center-1].tmpl;
    Pos3 anchor=jigsawAnchor(&rng,set,tmpl,start.rotation,AJ_CITY_ANCHOR);
    Pos3 origin={start.candidate.x-anchor.x,-28-anchor.y,start.candidate.z-anchor.z};
    JigsawPiece raw[512];
    int n=placeJigsaw(&rng,raw,512,set,tmpl,origin,start.rotation);
    if(n<0) return -n;
    if(!pieces || capacity<(size_t)n)
    {
        *count=(size_t)n;
        return pieces ? BEDROCK_INSUFFICIENT_CAPACITY : BEDROCK_OK;
    }
    for(int i=0;i<n;i++)
    {
        const JigsawPiece *p=raw+i;
        const JigsawTemplate *t=g_ancient_city_tmpls+p->tmpl;
        BedrockAncientCityPiece *out=pieces+i;
        out->name=t->name;
        out->origin=p->pos;
        out->min=t->sx ? (Pos3){p->bb.minX,p->bb.minY,p->bb.minZ} : p->pos;
        out->max=t->sx ? (Pos3){p->bb.maxX,p->bb.maxY,p->bb.maxZ} : p->pos;
        out->rotation=p->rot; out->depth=p->depth;
    }
    *count=(size_t)n;
    return BEDROCK_OK;
}
