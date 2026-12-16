#include "bedrock_noise.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct FullTreeFixture {
    int64_t point[7];
    uint32_t cache,leaf,source;
    int biome;
} FullTreeFixture;
typedef struct SeededBiomeFixture { uint64_t seed; int pos[3],biome; } SeededBiomeFixture;
#include "bedrock_biome_tree_fixtures.h"

static uint64_t hashWord(uint64_t hash,uint64_t value,unsigned bytes)
{
    for(unsigned i=0;i<bytes;i++)
    {
        hash=(hash^(value&255))*UINT64_C(1099511628211);
        value>>=8;
    }
    return hash;
}

int main(void)
{
    size_t count=0;
    if(getBedrockClimateLeavesModel(MCBE_1_18_30,NULL,NULL,0,&count)!=BEDROCK_OK
        || count!=7578) return 1;
    BedrockClimateTreeNode *leaves=malloc(count*sizeof(*leaves));
    int *biomes=malloc(count*sizeof(*biomes));
    unsigned char *seen=calloc(count,1);
    if(!leaves || !biomes || !seen) return 1;
    memset(leaves,0x39,count*sizeof(*leaves));
    memset(biomes,0x39,count*sizeof(*biomes));
    size_t required=0;
    if(getBedrockClimateLeavesModel(MCBE_1_18_30,leaves,biomes,count-1,&required)
        !=BEDROCK_INSUFFICIENT_CAPACITY || required!=count) return 1;
    for(size_t i=0;i<count*sizeof(*leaves);i++)
        if(((unsigned char*)leaves)[i]!=0x39) return 1;
    for(size_t i=0;i<count*sizeof(*biomes);i++)
        if(((unsigned char*)biomes)[i]!=0x39) return 1;
    if(getBedrockClimateLeavesModel(MCBE_1_18_30,leaves,biomes,count,&required)
        !=BEDROCK_OK || required!=count) return 1;
    if(biomes[0]!=mushroom_fields || biomes[1]!=mushroom_fields
        || biomes[18]!=warm_ocean || biomes[20]!=warm_ocean
        || biomes[count-2]!=dripstone_caves || biomes[count-1]!=lush_caves) return 1;
    for(size_t i=0;i<count;i++)
        if(!biomeExists(MC_1_18,biomes[i])) return 1;

    size_t nodesCount=0;
    if(buildBedrockClimateTreeModel(MCBE_1_18_30,leaves,count,NULL,NULL,0,&nodesCount)
        !=BEDROCK_OK || nodesCount!=fullTreeNodeCount) return 1;
    BedrockClimateTreeNode *nodes=malloc(nodesCount*sizeof(*nodes));
    uint32_t *sources=malloc(nodesCount*sizeof(*sources));
    if(!nodes || !sources) return 1;
    if(buildBedrockClimateTreeModel(MCBE_1_18_30,leaves,count,nodes,sources,
        nodesCount,&required)!=BEDROCK_OK || required!=nodesCount) return 1;
    size_t found=0;
    for(size_t i=0;i<nodesCount;i++)
    {
        if(!nodes[i].isLeaf) continue;
        uint32_t source=sources[i];
        if(source>=count || seen[source]++
            || memcmp(nodes[i].range,leaves[source].range,sizeof(nodes[i].range))) return 1;
        found++;
    }
    if(found!=count) return 1;
    uint64_t hash=UINT64_C(14695981039346656037);
    for(size_t i=0;i<nodesCount;i++)
    {
        for(int d=0;d<7;d++) for(int k=0;k<2;k++)
            hash=hashWord(hash,(uint64_t)nodes[i].range[d][k],8);
        hash=hashWord(hash,nodes[i].firstChild,4);
        hash=hashWord(hash,nodes[i].childCount,4);
        hash=hashWord(hash,nodes[i].isLeaf,1);
        hash=hashWord(hash,sources[i],4);
    }
    if(hash!=fullTreeHash)
    {
        fputs("Full default tree differs from independent oracle\n",stderr);
        return 1;
    }
    for(size_t i=0;i<sizeof(fullTreeFixtures)/sizeof(*fullTreeFixtures);i++)
    {
        const FullTreeFixture *f=fullTreeFixtures+i;
        uint32_t leaf=UINT32_MAX;
        if(findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,nodesCount,
            f->point,f->cache,&leaf)!=BEDROCK_OK || leaf!=f->leaf
            || sources[leaf]!=f->source || biomes[sources[leaf]]!=f->biome)
        {
            fprintf(stderr,"Full default classifier case %zu differs\n",i);
            return 1;
        }
    }
    BedrockGenerator *generator=malloc(sizeof(*generator));
    if(!generator || setupBedrockGenerator(generator,MCBE_1_18_30,0)!=BEDROCK_OK) return 1;
    for(size_t i=0;i<sizeof(seededBiomeFixtures)/sizeof(*seededBiomeFixtures);i++)
    {
        const SeededBiomeFixture *f=seededBiomeFixtures+i;
        if(i==0 || f->seed!=seededBiomeFixtures[i-1].seed)
            if(applyBedrockSeed(generator,DIM_OVERWORLD,f->seed)!=BEDROCK_OK) return 1;
        int biome=-123;
        if(getBedrockNativeBiomeModel(generator,f->pos[0],f->pos[1],f->pos[2],&biome)
            !=BEDROCK_OK || biome!=f->biome)
        {
            fprintf(stderr,"Seeded native biome case %zu differs\n",i);
            return 1;
        }
        if(f->pos[1]>=INT_MIN/4+8 && f->pos[1]<=INT_MAX/4-8)
        {
            if(getBedrockBiomeAt(generator,1,f->pos[0],f->pos[1],f->pos[2],&biome)
                !=BEDROCK_OK || biome!=f->biome) return 1;
        }
    }
    int unchanged=-123;
    if(getBedrockNativeBiomeModel(NULL,0,0,0,&unchanged)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockNativeBiomeModel(generator,30000001,0,0,&unchanged)!=BEDROCK_INVALID_ARGUMENT
        || unchanged!=-123) return 1;
    if(applyBedrockSeed(generator,DIM_NETHER,1)!=BEDROCK_OK
        || getBedrockNativeBiomeModel(generator,0,0,0,&unchanged)!=BEDROCK_UNSUPPORTED
        || unchanged!=-123) return 1;
    free(generator);
    free(sources); free(nodes); free(seen); free(biomes); free(leaves);
    puts("7578 mapped leaves, full independent tree hash and 612 lookups passed");
    return 0;
}
