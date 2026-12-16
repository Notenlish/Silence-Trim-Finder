#include "bedrock.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_nearest_stronghold_fixtures.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c); return 1; \
} } while (0)
static int testFixtures(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    int empty=0,ties=0,merged=0,boundary=0;
    unsigned sources=0;
    for(size_t i=0;i<sizeof(nearestStrongholdFixtures)/sizeof(*nearestStrongholdFixtures);i++)
    {
        CHECK(applyBedrockSeed(&g,DIM_OVERWORLD,nearestStrongholdFixtures[i].seed)==BEDROCK_OK);
        int x=nearestStrongholdFixtures[i].x,z=nearestStrongholdFixtures[i].z;
        int radius=nearestStrongholdFixtures[i].radius;
        uint32_t regions=(floordiv(x+radius,3200)-floordiv(x-radius,3200)+1)
            *(floordiv(z+radius,3200)-floordiv(z-radius,3200)+1);
        BedrockStrongholdCandidate result;
        memset(&result,0xa5,sizeof(result));
        unsigned char before[sizeof(result)], generatorBefore[sizeof(g)];
        memcpy(before,&result,sizeof(result)); memcpy(generatorBefore,&g,sizeof(g));
        uint64_t distance=UINT64_MAX;
        int status=findNearestBedrockStronghold(&g,x,z,radius,regions,10000,&result,&distance);
        CHECK(status==(nearestStrongholdFixtures[i].selected ? BEDROCK_OK : BEDROCK_NO_CANDIDATE));
        if(status==BEDROCK_OK)
        {
            CHECK(result.candidate.x==nearestStrongholdFixtures[i].px);
            CHECK(result.candidate.z==nearestStrongholdFixtures[i].pz);
            CHECK(result.sources==nearestStrongholdFixtures[i].sources);
            CHECK(result.villageIndices==nearestStrongholdFixtures[i].indices);
            CHECK(distance==nearestStrongholdFixtures[i].distance);
            CHECK(distance<=(uint64_t)radius*radius);
            if(radius && distance==(uint64_t)radius*radius) boundary++;
            sources|=result.sources;
            merged+=result.sources==3;
            ties+=nearestStrongholdFixtures[i].ties>1;
            if(result.sources & BEDROCK_STRONGHOLD_VILLAGE)
            {
                CHECK(result.village.state==BEDROCK_VIABILITY_POSSIBLE);
                CHECK(result.village.approximate & BEDROCK_CHECK_BIOME_AREA);
                CHECK(result.village.pending & BEDROCK_CHECK_TERRAIN);
                CHECK(result.village.candidate.x==result.candidate.x);
                CHECK(result.village.candidate.z==result.candidate.z);
            }
            else CHECK(result.village.biome==none && result.villageIndices==0);
        }
        else
        {
            empty++;
            CHECK(memcmp(before,&result,sizeof(result))==0 && distance==UINT64_MAX);
        }
        CHECK(memcmp(generatorBefore,&g,sizeof(g))==0);
    }
    CHECK(empty && ties && merged && boundary && sources==3);
    return 0;
}
static int testErrors(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    CHECK(applyBedrockSeed(&g,DIM_OVERWORLD,1)==BEDROCK_OK);
    BedrockStrongholdCandidate result;
    memset(&result,0xa5,sizeof(result));
    unsigned char before[sizeof(result)];memcpy(before,&result,sizeof(result));
    uint64_t distance=123;
    CHECK(findNearestBedrockStronghold(NULL,0,0,10000,100,10000,&result,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,10000,NULL,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,10000,&result,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,0,0,-1,100,10000,&result,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,INT_MAX,INT_MIN,INT_MAX,100,10000,&result,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,-536870904,0,1,100,10000,&result,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,0,536870903,1,100,10000,&result,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,0,10000,&result,&distance)==BEDROCK_SEARCH_LIMIT);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,0,&result,&distance)==BEDROCK_SEARCH_LIMIT);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,42,&result,&distance)==BEDROCK_SEARCH_LIMIT);
    CHECK(findNearestBedrockStronghold(&g,0,0,536870903,UINT32_MAX,10000,&result,&distance)==BEDROCK_SEARCH_LIMIT);
    CHECK(applyBedrockSeed(&g,DIM_END,1)==BEDROCK_OK);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,10000,&result,&distance)==BEDROCK_UNSUPPORTED);
    CHECK(applyBedrockSeed(&g,DIM_NETHER,1)==BEDROCK_OK);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,10000,&result,&distance)==BEDROCK_UNSUPPORTED);
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    CHECK(findNearestBedrockStronghold(&g,0,0,10000,100,10000,&result,&distance)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(before,&result,sizeof(result))==0 && distance==123);
    return 0;
}
int main(void)
{
    CHECK(testFixtures()==0);
    CHECK(testErrors()==0);
    puts("Nearest reference strongholds match independent circle ranking, ties and provenance.");
    return 0;
}
