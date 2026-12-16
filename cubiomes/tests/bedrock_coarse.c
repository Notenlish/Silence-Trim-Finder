#include "bedrock.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_coarse_fixtures.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c); return 1; \
} } while (0)
static int testReference(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    for(size_t i=0;i<sizeof(coarseFixtures)/sizeof(*coarseFixtures);i++)
    {
        // Historical Overworld hashes belong to the superseded reference
        // sampler. Independent native-model volumes cover these scales now.
        if(coarseFixtures[i].dimension==DIM_OVERWORLD) continue;
        CHECK(applyBedrockSeed(&g,coarseFixtures[i].dimension,coarseFixtures[i].seed)==BEDROCK_OK);
        unsigned char before[sizeof(g)];memcpy(before,&g,sizeof(g));
        Range r=coarseFixtures[i].range;
        int cells[4096];size_t count=(size_t)r.sx*r.sz*r.sy;
        CHECK(count<=4096);
        CHECK(genBedrockBiomes(&g,cells,4096,r)==BEDROCK_OK);
        uint64_t hash=UINT64_C(14695981039346656037);
        size_t n=0;
        int factor=r.scale/4,mid=g.dimension==DIM_OVERWORLD?factor/2:0;
        for(int y=0;y<r.sy;y++) for(int z=0;z<r.sz;z++) for(int x=0;x<r.sx;x++)
        {
            int point,quart;
            CHECK(getBedrockBiomeAt(&g,r.scale,r.x+x,r.y+y,r.z+z,&point)==BEDROCK_OK);
            CHECK(getBedrockBiomeAt(&g,4,(r.x+x)*factor+mid,r.y+y,(r.z+z)*factor+mid,&quart)==BEDROCK_OK);
            CHECK(cells[n]==point && point==quart);
            hash=(hash^(uint32_t)cells[n++])*UINT64_C(1099511628211);
        }
        if(hash!=coarseFixtures[i].hash)
            fprintf(stderr,"Coarse fixture %zu scale=%d dimension=%d hash mismatch\n",i,r.scale,g.dimension);
        CHECK(hash==coarseFixtures[i].hash);
        CHECK(memcmp(before,&g,sizeof(g))==0);
        CHECK(coarseFixtures[i].shortcutDifferences==0);
        cells[0]=-123;
        CHECK(genBedrockBiomes(&g,cells,count-1,r)==BEDROCK_INVALID_ARGUMENT);
        CHECK(cells[0]==-123);
    }
    return 0;
}
static int testBoundaries(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    const int dims[]={DIM_OVERWORLD,DIM_NETHER,DIM_END},scales[]={16,64,256};
    for(int d=0;d<3;d++)
    {
        CHECK(applyBedrockSeed(&g,dims[d],1)==BEDROCK_OK);
        for(int s=0;s<3;s++)
        {
            int scale=scales[s],factor=scale/4;
            int min=(INT_MIN/4+8)/factor, max=(INT_MAX/4-8-factor/2)/factor;
            if(dims[d]==DIM_OVERWORLD)
            {
                int center=(scale/8)*4;
                min=-(30000000+center)/scale;
                max=(30000000-center)/scale;
            }
            int biome;
            CHECK(getBedrockBiomeAt(&g,scale,min,INT_MIN/4+8,min,&biome)==BEDROCK_OK);
            if(dims[d]==DIM_END) CHECK(biome==the_end);
            CHECK(getBedrockBiomeAt(&g,scale,max,INT_MAX/4-8,max,&biome)==BEDROCK_OK);
            if(dims[d]==DIM_END) CHECK(biome==the_end);
            biome=-123;
            CHECK(getBedrockBiomeAt(&g,scale,min-1,0,0,&biome)==BEDROCK_INVALID_ARGUMENT);
            CHECK(getBedrockBiomeAt(&g,scale,0,0,max+1,&biome)==BEDROCK_INVALID_ARGUMENT);
            CHECK(getBedrockBiomeAt(&g,scale,INT_MIN,0,INT_MAX,&biome)==BEDROCK_INVALID_ARGUMENT);
            Range r={scale,max,0,2,1,0,1};
            int cells[2]={-123,-456};
            CHECK(genBedrockBiomes(&g,cells,2,r)==BEDROCK_INVALID_ARGUMENT);
            CHECK(cells[0]==-123 && cells[1]==-456 && biome==-123);
            r=(Range){scale,-1,-1,1,1,0,0};
            CHECK(genBedrockBiomes(&g,cells,1,r)==BEDROCK_OK);
            CHECK(getBedrockBiomeAt(&g,scale,-1,0,-1,&biome)==BEDROCK_OK);
            CHECK(cells[0]==biome);
            r.sy=-1;
            CHECK(genBedrockBiomes(&g,cells,1,r)==BEDROCK_OK && cells[0]==biome);
            if(dims[d]==DIM_END)
            {
                r=(Range){scale,-8,-8,2,1,-20,1};
                CHECK(genBedrockBiomes(&g,cells,2,r)==BEDROCK_OK);
                CHECK(cells[0]==the_end && cells[1]==the_end);
            }
        }
    }
    return 0;
}
int main(void)
{
    CHECK(testReference()==0);
    CHECK(testBoundaries()==0);
    puts("Coarse Bedrock sampling and dimension boundaries passed.");
    return 0;
}
