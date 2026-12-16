#include "bedrock_noise.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct BuildFixture { size_t leafOffset,leafCount,nodeOffset,nodeCount; } BuildFixture;
typedef struct BuildHashFixture { size_t leafCount,nodeCount; uint64_t hash; } BuildHashFixture;
#include "bedrock_climate_tree_build_fixtures.h"

static uint64_t hashWord(uint64_t hash, uint64_t value, unsigned bytes)
{
    for(unsigned i=0;i<bytes;i++)
    {
        hash=(hash^(value&255))*UINT64_C(1099511628211);
        value>>=8;
    }
    return hash;
}

static int filled(const void *buffer,size_t size,unsigned char value)
{
    const unsigned char *p=(const unsigned char*)buffer;
    for(size_t i=0;i<size;i++) if(p[i]!=value) return 0;
    return 1;
}

int main(void)
{
    for(size_t i=0;i<sizeof(buildFixtures)/sizeof(*buildFixtures);i++)
    {
        const BuildFixture *f=buildFixtures+i;
        size_t count=123;
        int st=buildBedrockClimateTreeModel(MCBE_1_18_30,builderLeaves+f->leafOffset,
            f->leafCount,NULL,NULL,0,&count);
        if(st!=BEDROCK_OK || count!=f->nodeCount) return 1;
        BedrockClimateTreeNode *nodes=(BedrockClimateTreeNode*)malloc(count*sizeof(*nodes));
        uint32_t *sources=(uint32_t*)malloc(count*sizeof(*sources));
        if(!nodes || !sources) return 1;
        memset(nodes,0x39,count*sizeof(*nodes)); memset(sources,0x39,count*sizeof(*sources));
        size_t required=0;
        st=buildBedrockClimateTreeModel(MCBE_1_18_30,builderLeaves+f->leafOffset,
            f->leafCount,nodes,sources,count-1,&required);
        if(st!=BEDROCK_INSUFFICIENT_CAPACITY || required!=count
            || !filled(nodes,count*sizeof(*nodes),0x39)
            || !filled(sources,count*sizeof(*sources),0x39)) return 1;
        st=buildBedrockClimateTreeModel(MCBE_1_18_30,builderLeaves+f->leafOffset,
            f->leafCount,nodes,sources,count,&required);
        if(st!=BEDROCK_OK || required!=count) return 1;
        for(size_t j=0;j<count;j++)
        {
            const BedrockClimateTreeNode *want=builtNodes+f->nodeOffset+j;
            if(memcmp(nodes[j].range,want->range,sizeof(want->range))
                || nodes[j].firstChild!=want->firstChild || nodes[j].childCount!=want->childCount
                || nodes[j].isLeaf!=want->isLeaf || sources[j]!=builtSources[f->nodeOffset+j])
            {
                fprintf(stderr,"tree build case %zu node %zu differs\n",i,j);
                return 1;
            }
        }
        free(sources); free(nodes);
    }
    for(size_t i=0;i<sizeof(buildHashFixtures)/sizeof(*buildHashFixtures);i++)
    {
        const BuildHashFixture *f=buildHashFixtures+i;
        BedrockClimateTreeNode *leaves=malloc(f->leafCount*sizeof(*leaves));
        BedrockClimateTreeNode *nodes=malloc(f->nodeCount*sizeof(*nodes));
        uint32_t *sources=malloc(f->nodeCount*sizeof(*sources));
        if(!leaves || !nodes || !sources) return 1;
        /* The natural-order 129-leaf fixture supplies the same 125-leaf period. */
        for(size_t j=0;j<f->leafCount;j++) leaves[j]=builderLeaves[buildFixtures[8].leafOffset+j%125];
        size_t count=0;
        int st=buildBedrockClimateTreeModel(MCBE_1_18_30,leaves,f->leafCount,
            nodes,sources,f->nodeCount,&count);
        if(st!=BEDROCK_OK || count!=f->nodeCount) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(size_t j=0;j<count;j++)
        {
            for(int d=0;d<7;d++) for(int k=0;k<2;k++)
                hash=hashWord(hash,(uint64_t)nodes[j].range[d][k],8);
            hash=hashWord(hash,nodes[j].firstChild,4);
            hash=hashWord(hash,nodes[j].childCount,4);
            hash=hashWord(hash,nodes[j].isLeaf,1);
            hash=hashWord(hash,sources[j],4);
        }
        if(hash!=f->hash)
        {
            fprintf(stderr,"large tree %zu checksum differs\n",f->leafCount);
            return 1;
        }
        free(sources); free(nodes); free(leaves);
    }
    BedrockClimateTreeNode leaf=builderLeaves[0],out;
    memset(&out,0x37,sizeof(out));
    uint32_t source=123; size_t count=456;
    if(buildBedrockClimateTreeModel(-1,&leaf,1,&out,&source,1,&count)!=BEDROCK_INVALID_ARGUMENT
        || buildBedrockClimateTreeModel(MCBE_1_18_30,NULL,1,&out,&source,1,&count)!=BEDROCK_INVALID_ARGUMENT
        || buildBedrockClimateTreeModel(MCBE_1_18_30,&leaf,0,&out,&source,1,&count)!=BEDROCK_INVALID_ARGUMENT
        || buildBedrockClimateTreeModel(MCBE_1_18_30,&leaf,1,&out,NULL,1,&count)!=BEDROCK_INVALID_ARGUMENT
        || buildBedrockClimateTreeModel(MCBE_1_18_30,&leaf,1,&out,&source,1,NULL)!=BEDROCK_INVALID_ARGUMENT
        || source!=123 || count!=456 || ((unsigned char*)&out)[0]!=0x37) return 1;
    leaf.isLeaf=0;
    if(buildBedrockClimateTreeModel(MCBE_1_18_30,&leaf,1,&out,&source,1,&count)!=BEDROCK_INVALID_ARGUMENT
        || source!=123 || count!=456 || ((unsigned char*)&out)[0]!=0x37) return 1;
    puts("16 complete native-model trees and 3 large-tree checksums passed");
    return 0;
}
