/* External pinned reference 294c72ab0392dd818a91d293dbd5774d4874d64b.
 * Independently ranks the union of both paths by chunk-origin distance.
 * NOT an oracle for /locate or actual Bedrock structure existence. */
#include "finders.h"
#include <stdio.h>
#include <math.h>

typedef struct { Pos p; unsigned sources,indices; } Entry;
static int divfloor(int x,int n) { return x/n-(x%n<0); }
static uint64_t distance(Pos a,Pos b)
{
    int64_t dx=(int64_t)a.x-b.x,dz=(int64_t)a.z-b.z;
    return dx*dx+dz*dz;
}
static int collect(uint64_t seed,const Pos linked[3],int x0,int z0,int x1,int z1,Entry entries[1024])
{
    int count=0;
    for(int rz=divfloor(z0,3200);rz<=divfloor(z1,3200);rz++)
        for(int rx=divfloor(x0,3200);rx<=divfloor(x1,3200);rx++)
        {
            Pos p;
            if(!getStructurePos(Stronghold,MC_1_18,seed,rx,rz,&p)) continue;
            p.x-=4;p.z-=4;
            if(p.x>=x0 && p.x<=x1 && p.z>=z0 && p.z<=z1)
                entries[count++]=(Entry){p,1,0};
        }
    for(int i=0;i<3;i++)
    {
        Pos p=linked[i];
        if(p.x<x0 || p.x>x1 || p.z<z0 || p.z>z1) continue;
        int j;
        for(j=0;j<count;j++)
            if(entries[j].p.x==p.x && entries[j].p.z==p.z) break;
        if(j==count) entries[count++]=(Entry){p,0,0};
        entries[j].sources|=2; entries[j].indices|=1u<<i;
    }
    return count;
}
static void emit(uint64_t seed,const Pos linked[3],int x,int z,int radius)
{
    Entry entries[1024];
    int n=collect(seed,linked,x-radius,z-radius,x+radius,z+radius,entries);
    Pos center={x,z};
    uint64_t best=UINT64_MAX,limit=(uint64_t)radius*radius;
    int index=-1,ties=0;
    for(int i=0;i<n;i++)
    {
        uint64_t d=distance(entries[i].p,center);
        if(d>limit || d>best) continue;
        if(d<best) { best=d;index=i;ties=1; }
        else
        {
            ties++;
            if(entries[i].p.x<entries[index].p.x ||
                (entries[i].p.x==entries[index].p.x && entries[i].p.z<entries[index].p.z)) index=i;
        }
    }
    Entry e=index>=0 ? entries[index] : (Entry){{0,0},0,0};
    printf("{UINT64_C(0x%016" PRIx64 "),%d,%d,%d,%d,%d,%d,%u,%u,UINT64_C(0x%016" PRIx64 "),%d},\n",
        seed,x,z,radius,index>=0,e.p.x,e.p.z,e.sources,e.indices,index>=0?best:0,ties);
}
int main(void)
{
    const uint64_t seeds[]={0,1,262,26377,UINT64_MAX,UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),UINT64_C(0x100000001),UINT64_C(0x1000000000001)};
    const int queries[][3]={{0,0,0},{0,0,1000},{0,0,10000},{4096,-4096,12000},
        {100000,-100000,8000},{-100000,100000,8000},{-536870904,-536870904,0},
        {536870903,536870903,0},{300000000,-300000000,9000},{-300000000,300000000,9000}};
    puts("/* Pinned reference union, chunk-origin distance. NOT game observations. */");
    puts("static const struct { uint64_t seed; int x,z,radius,selected,px,pz; unsigned sources,indices; uint64_t distance; int ties; } nearestStrongholdFixtures[] = {");
    for(size_t s=0;s<sizeof(seeds)/sizeof(*seeds);s++)
    {
        Generator g;
        setupGenerator(&g,MC_1_18,0); applySeed(&g,DIM_OVERWORLD,seeds[s]);
        StrongholdIter sh={0}; Pos linked[3];
        for(int i=0;i<3;i++) { nextVillageStronghold(&sh,&g);linked[i]=(Pos){sh.pos.x-4,sh.pos.z-4}; }
        for(size_t i=0;i<sizeof(queries)/sizeof(*queries);i++)
            emit(seeds[s],linked,queries[i][0],queries[i][1],queries[i][2]);
        for(int i=0;i<3;i++)
        {
            emit(seeds[s],linked,linked[i].x,linked[i].z,0);
            emit(seeds[s],linked,linked[i].x+3,linked[i].z+4,5);
            emit(seeds[s],linked,linked[i].x+3,linked[i].z+4,4);
        }
        // A closest pair has no third point nearer its midpoint. Both chunk
        // coordinates are multiples of 16, so their midpoint is integral.
        Entry entries[1024]; int n=collect(seeds[s],linked,-25000,-25000,25000,25000,entries);
        uint64_t closest=UINT64_MAX; int a=-1,b=-1;
        for(int i=0;i<n;i++) for(int j=i+1;j<n;j++)
        {
            if(abs(entries[i].p.x)>10000 || abs(entries[i].p.z)>10000 ||
                abs(entries[j].p.x)>10000 || abs(entries[j].p.z)>10000) continue;
            uint64_t d=distance(entries[i].p,entries[j].p);
            if(d<closest) { closest=d;a=i;b=j; }
        }
        if(a>=0) emit(seeds[s],linked,(entries[a].p.x+entries[b].p.x)/2,
            (entries[a].p.z+entries[b].p.z)/2,(int)ceil(sqrt((double)closest)/2));
    }
    puts("};");
    return 0;
}
