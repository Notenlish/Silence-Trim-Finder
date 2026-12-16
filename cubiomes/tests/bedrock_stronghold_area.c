#include "bedrock.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_stronghold_area_fixtures.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c); return 1; \
} } while (0)
static uint64_t mix(uint64_t hash, uint32_t v)
{
    return (hash ^ v) * UINT64_C(1099511628211);
}
static int testFixtures(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    unsigned sourceMask = 0;
    int empty = 0, merged = 0;
    for (size_t i=0; i<sizeof(strongholdAreaFixtures)/sizeof(*strongholdAreaFixtures); i++)
    {
        CHECK(applyBedrockSeed(&g,DIM_OVERWORLD,strongholdAreaFixtures[i].seed) == BEDROCK_OK);
        int x0=strongholdAreaFixtures[i].minX, z0=strongholdAreaFixtures[i].minZ;
        int x1=strongholdAreaFixtures[i].maxX, z1=strongholdAreaFixtures[i].maxZ;
        uint32_t regions=(floordiv(x1,3200)-floordiv(x0,3200)+1)
            * (floordiv(z1,3200)-floordiv(z0,3200)+1);
        BedrockStrongholdCandidate output[256];
        memset(output,0xa5,sizeof(output));
        unsigned char before[sizeof(output)], generatorBefore[sizeof(g)];
        memcpy(before,output,sizeof(output)); memcpy(generatorBefore,&g,sizeof(g));
        size_t count=999;
        CHECK(findBedrockStrongholdsInArea(&g,x0,z0,x1,z1,regions,10000,NULL,0,&count) == BEDROCK_OK);
        CHECK(count == (size_t)strongholdAreaFixtures[i].count);
        CHECK(count < 256);
        if (count)
        {
            size_t required=0;
            CHECK(findBedrockStrongholdsInArea(&g,x0,z0,x1,z1,regions,10000,
                output,count-1,&required) == BEDROCK_INSUFFICIENT_CAPACITY);
            CHECK(required == count && memcmp(before,output,sizeof(output)) == 0);
        }
        else empty++;
        CHECK(findBedrockStrongholdsInArea(&g,x0,z0,x1,z1,regions,10000,
            output,count,&count) == BEDROCK_OK);
        CHECK(memcmp(before+count*sizeof(*output),output+count,
            sizeof(output)-count*sizeof(*output)) == 0);
        uint64_t hash=UINT64_C(14695981039346656037);
        int linkedOnly=0;
        for(size_t j=0;j<count;j++)
        {
            BedrockStrongholdCandidate *r=output+j;
            CHECK(r->candidate.x>=x0 && r->candidate.x<=x1);
            CHECK(r->candidate.z>=z0 && r->candidate.z<=z1);
            CHECK(r->sources && !(r->sources & ~3u));
            sourceMask |= r->sources;
            merged += r->sources == 3;
            CHECK(!(r->villageIndices & ~7u));
            if (r->sources & BEDROCK_STRONGHOLD_VILLAGE)
            {
                CHECK(r->villageIndices != 0);
                CHECK(r->village.state == BEDROCK_VIABILITY_POSSIBLE);
                CHECK(r->village.approximate & BEDROCK_CHECK_BIOME_AREA);
                CHECK(r->village.pending & BEDROCK_CHECK_TERRAIN);
                CHECK(r->village.candidate.x == r->candidate.x && r->village.candidate.z == r->candidate.z);
            }
            else CHECK(r->villageIndices == 0 && r->village.biome == none);
            if (!(r->sources & BEDROCK_STRONGHOLD_STATIC)) linkedOnly=1;
            else CHECK(!linkedOnly);
            for(size_t k=0;k<j;k++)
                CHECK(output[k].candidate.x != r->candidate.x || output[k].candidate.z != r->candidate.z);
            hash=mix(hash,r->candidate.x); hash=mix(hash,r->candidate.z);
            hash=mix(hash,r->sources); hash=mix(hash,r->villageIndices);
        }
        if(hash != strongholdAreaFixtures[i].hash)
            fprintf(stderr,"Area fixture %zu got=%016" PRIx64 " expected=%016" PRIx64 "\n",
                i,hash,strongholdAreaFixtures[i].hash);
        CHECK(hash == strongholdAreaFixtures[i].hash);
        CHECK(memcmp(generatorBefore,&g,sizeof(g)) == 0);
    }
    CHECK(sourceMask==3 && empty>0);
    CHECK(merged>0);
    return 0;
}
static int testErrors(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    CHECK(applyBedrockSeed(&g,DIM_OVERWORLD,1)==BEDROCK_OK);
    BedrockStrongholdCandidate output[3];
    memset(output,0xa5,sizeof(output));
    unsigned char saved[sizeof(output)]; memcpy(saved,output,sizeof(output));
    size_t count=123;
    CHECK(findBedrockStrongholdsInArea(NULL,0,0,0,0,1,10000,output,3,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,1,0,0,0,1,10000,output,3,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,0,1,0,0,1,10000,output,3,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,INT_MIN,0,0,0,1,10000,output,3,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,INT_MAX,0,1,10000,output,3,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,10000,NULL,1,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,10000,output,3,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,0,10000,output,3,&count)==BEDROCK_SEARCH_LIMIT);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,0,output,3,&count)==BEDROCK_SEARCH_LIMIT);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,42,output,3,&count)==BEDROCK_SEARCH_LIMIT);
    CHECK(findBedrockStrongholdsInArea(&g,-536870904,-536870904,536870903,536870903,
        UINT32_MAX,10000,output,3,&count)==BEDROCK_SEARCH_LIMIT);
    CHECK(applyBedrockSeed(&g,DIM_NETHER,1)==BEDROCK_OK);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,10000,output,3,&count)==BEDROCK_UNSUPPORTED);
    CHECK(applyBedrockSeed(&g,DIM_END,1)==BEDROCK_OK);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,10000,output,3,&count)==BEDROCK_UNSUPPORTED);
    CHECK(setupBedrockGenerator(&g,MCBE_1_18_30,0)==BEDROCK_OK);
    CHECK(findBedrockStrongholdsInArea(&g,0,0,0,0,1,10000,output,3,&count)==BEDROCK_INVALID_ARGUMENT);
    CHECK(count==123 && memcmp(saved,output,sizeof(output))==0);
    return 0;
}
int main(void)
{
    CHECK(testFixtures()==0);
    CHECK(testErrors()==0);
    puts("Combined stronghold areas match independent reference unions.");
    return 0;
}
