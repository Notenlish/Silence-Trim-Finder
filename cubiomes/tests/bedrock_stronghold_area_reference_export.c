/* Compile against external pinned reference 294c72ab0392dd818a91d293dbd5774d4874d64b.
 * Independent union of its two placement paths; not game observations. */
#include "finders.h"
#include <stdio.h>

typedef struct { Pos p; unsigned sources,indices; } Entry;
static uint64_t mix(uint64_t hash, uint32_t v)
{
    return (hash ^ v) * UINT64_C(1099511628211);
}
static int divfloor(int x, int n)
{
    int q=x/n;
    return q - (x%n < 0);
}
static void add(Entry *entries, int *count, Pos p, unsigned source, unsigned index)
{
    for (int i=0; i<*count; i++)
        if (entries[i].p.x==p.x && entries[i].p.z==p.z)
        {
            entries[i].sources |= source;
            entries[i].indices |= index;
            return;
        }
    entries[(*count)++] = (Entry){p,source,index};
}
static void emit(uint64_t seed, const Pos linked[3], int x0,int z0,int x1,int z1)
{
    Entry entries[512];
    int count=0;
    for (int rz=divfloor(z0,3200); rz<=divfloor(z1,3200); rz++)
        for (int rx=divfloor(x0,3200); rx<=divfloor(x1,3200); rx++)
        {
            Pos p;
            if (!getStructurePos(Stronghold,MC_1_18,seed,rx,rz,&p)) continue;
            p.x-=4; p.z-=4;
            if (p.x>=x0 && p.x<=x1 && p.z>=z0 && p.z<=z1)
                add(entries,&count,p,1,0);
        }
    for (int i=0;i<3;i++)
        if (linked[i].x>=x0 && linked[i].x<=x1 && linked[i].z>=z0 && linked[i].z<=z1)
            add(entries,&count,linked[i],2,1u<<i);
    uint64_t hash=UINT64_C(14695981039346656037);
    for(int i=0;i<count;i++)
    {
        hash=mix(hash,entries[i].p.x); hash=mix(hash,entries[i].p.z);
        hash=mix(hash,entries[i].sources); hash=mix(hash,entries[i].indices);
    }
    printf("{UINT64_C(0x%016" PRIx64 "),%d,%d,%d,%d,%d,UINT64_C(0x%016" PRIx64 ")},\n",
        seed,x0,z0,x1,z1,count,hash);
}
int main(int argc, char **argv)
{
    (void)argv;
    if (argc > 1)
    {
        // Optional fixture discovery, not part of the test suite.
        for (uint64_t seed=0;seed<100000;seed++)
        {
            Generator g;
            setupGenerator(&g,MC_1_18,0); applySeed(&g,DIM_OVERWORLD,seed);
            StrongholdIter sh={0};
            for(int i=0;i<3;i++)
            {
                nextVillageStronghold(&sh,&g);
                Pos p;
                if (getStructurePos(Stronghold,MC_1_18,seed,
                    divfloor(sh.pos.x-4,3200),divfloor(sh.pos.z-4,3200),&p)
                    && p.x==sh.pos.x && p.z==sh.pos.z)
                {
                    printf("overlap seed=%" PRIu64 " x=%d z=%d index=%d\n",
                        seed,p.x-4,p.z-4,i);
                    return 0;
                }
            }
        }
        return 1;
    }
    const uint64_t seeds[]={0,1,262,26377,UINT64_MAX,UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),UINT64_C(0x100000001),UINT64_C(0x1000000000001)};
    const int areas[][4]={{-10000,-10000,10000,10000},{0,0,3199,3199},
        {-3200,-3200,-1,-1},{100000,-100000,112345,-87654},
        {-17000,13000,-4100,27000},{0,0,0,0},
        {-536870904,-536870904,-536870800,-536870800},
        {536870800,536870800,536870903,536870903}};
    puts("/* Pinned reference union. NOT game observations. */");
    puts("static const struct { uint64_t seed; int minX,minZ,maxX,maxZ,count; uint64_t hash; } strongholdAreaFixtures[] = {");
    for(size_t s=0;s<sizeof(seeds)/sizeof(*seeds);s++)
    {
        Generator g;
        setupGenerator(&g,MC_1_18,0); applySeed(&g,DIM_OVERWORLD,seeds[s]);
        StrongholdIter sh={0};
        Pos linked[3];
        for(int i=0;i<3;i++)
        {
            nextVillageStronghold(&sh,&g);
            linked[i]=(Pos){sh.pos.x-4,sh.pos.z-4};
        }
        for(size_t a=0;a<sizeof(areas)/sizeof(*areas);a++)
            emit(seeds[s],linked,areas[a][0],areas[a][1],areas[a][2],areas[a][3]);
        for(int i=0;i<3;i++)
        {
            emit(seeds[s],linked,linked[i].x,linked[i].z,linked[i].x,linked[i].z);
            emit(seeds[s],linked,linked[i].x+1,linked[i].z+1,linked[i].x+15,linked[i].z+15);
        }
    }
    puts("};");
    return 0;
}
