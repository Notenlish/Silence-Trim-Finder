/* External pinned reference 294c72ab0392dd818a91d293dbd5774d4874d64b.
 * Exact quart-point oracle at coarse-map sample coordinates; deliberately
 * avoids genBiomes' coarse shortcuts. NOT game observations. */
#include "generator.h"
#include <stdio.h>

int main(void)
{
    const uint64_t seeds[]={0,1,262,UINT64_MAX,UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),UINT64_C(0x100000001),UINT64_C(0x1000000000001)};
    const int scales[]={16,64,256};
    puts("/* Exact mapped quart reference queries; NOT game observations. */");
    puts("static const struct { uint64_t seed; int dimension; Range range; uint64_t hash; int shortcutDifferences; } coarseFixtures[] = {");
    for(int dim=0;dim>=-1;dim--)
        for(size_t s=0;s<sizeof(seeds)/sizeof(*seeds);s++)
        {
            Generator g;
            setupGenerator(&g,MC_1_18,0);applySeed(&g,dim,seeds[s]);
            for(int k=0;k<3;k++)
            {
                int factor=scales[k]/4,mid=dim==DIM_OVERWORLD?factor/2:0;
                const Range ranges[]={
                    {scales[k],-8,-7,17,13,-16,16},
                    {scales[k],-3,-2,11,9,12,32},
                    {scales[k],-30000000/scales[k],30000000/scales[k],7,7,63,4},
                    {scales[k],12345,-23456,9,7,300,3}};
                for(size_t r=0;r<sizeof(ranges)/sizeof(*ranges);r++)
                {
                    Range a=ranges[r];
                    uint64_t hash=UINT64_C(14695981039346656037);
                    int differences=0;
                    for(int y=0;y<a.sy;y++) for(int z=0;z<a.sz;z++) for(int x=0;x<a.sx;x++)
                    {
                        int biome=getBiomeAt(&g,4,(a.x+x)*factor+mid,a.y+y,(a.z+z)*factor+mid);
                        hash=(hash^(uint32_t)biome)*UINT64_C(1099511628211);
                        differences+=biome!=getBiomeAt(&g,a.scale,a.x+x,a.y+y,a.z+z);
                    }
                    printf("{UINT64_C(0x%016" PRIx64 "),%d,{%d,%d,%d,%d,%d,%d,%d},UINT64_C(0x%016" PRIx64 "),%d},\n",
                        seeds[s],dim,a.scale,a.x,a.z,a.sx,a.sz,a.y,a.sy,hash,differences);
                }
            }
        }
    puts("};");
    return 0;
}
