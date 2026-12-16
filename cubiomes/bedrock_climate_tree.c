/* Native construction 0x3212bb0 / 0x3212780 on explicit climate leaves.
 * See docs/bedrock-noise.md for pinned addresses and validation limits.
 */
#include "bedrock_noise.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct BuildNode {
    BedrockClimateTreeNode node;
    uint32_t source,children[9];
} BuildNode;
typedef struct Builder {
    const BedrockClimateTreeNode *leaves;
    size_t leafCount,used,limit;
    BuildNode *arena;
    int release;
} Builder;

static void bounds(const BedrockClimateTreeNode *leaves, const uint32_t *ids,
    size_t count, BedrockClimateTreeNode *node)
{
    memset(node,0,sizeof(*node));
    memcpy(node->range,leaves[ids[0]].range,sizeof(node->range));
    for(size_t j=1;j<count;j++) for(int d=0;d<7;d++)
    {
        const int64_t *r=leaves[ids[j]].range[d];
        if(r[0]<node->range[d][0]) node->range[d][0]=r[0];
        if(r[1]>node->range[d][1]) node->range[d][1]=r[1];
    }
}
static int signedLess(uint64_t a, uint64_t b)
{
    const uint64_t sign=UINT64_C(0x8000000000000000);
    return (a^sign)<(b^sign);
}
static int construct(Builder *b, uint32_t *ids, size_t count, unsigned depth,
    uint32_t *result)
{
    if(depth>64 || b->used>=b->limit) return BEDROCK_UNSUPPORTED;
    uint32_t index=(uint32_t)b->used++;
    BuildNode *out=b->arena+index;
    out->source=UINT32_MAX;
    bounds(b->leaves,ids,count,&out->node);
    if(count==1)
    {
        out->node.isLeaf=1; out->source=ids[0]; *result=index;
        return BEDROCK_OK;
    }
    if(count<=9)
    {
        int st=sortBedrockClimateTreeIndicesModel(b->release,b->leaves,b->leafCount,
            ids,count,0,BEDROCK_CLIMATE_SORT_CENTER_SUM);
        if(st!=BEDROCK_OK) return st;
        out->node.childCount=(uint32_t)count;
        for(size_t i=0;i<count;i++)
        {
            st=construct(b,ids+i,1,depth+1,out->children+i);
            if(st!=BEDROCK_OK) return st;
        }
        *result=index; return BEDROCK_OK;
    }
    // Preserve every native float boundary before the double pow call.
    volatile float n=(float)count;
    n=n-.01f;
    volatile float exponent=logf(n);
    exponent=exponent*.45511960983276367f;
    double size=pow(9.0,(double)floorf(exponent));
    if(!isfinite(size) || size<1 || size>=(double)count) return BEDROCK_UNSUPPORTED;
    size_t bucketSize=(size_t)size;
    size_t groups=(count+bucketSize-1)/bucketSize;
    if(groups>9) return BEDROCK_UNSUPPORTED;
    uint32_t *winning=(uint32_t*)malloc(count*sizeof(*winning));
    if(!winning) return BEDROCK_OUT_OF_MEMORY;
    BedrockClimateTreeNode boxes[9],bestBoxes[9];
    uint64_t best=UINT64_C(0x7fffffffffffffff);
    int selectedAxis=-1,st=BEDROCK_OK;
    for(int axis=0;axis<7;axis++)
    {
        st=sortBedrockClimateTreeIndicesModel(b->release,b->leaves,b->leafCount,
            ids,count,axis,BEDROCK_CLIMATE_SORT_MIDPOINT);
        if(st!=BEDROCK_OK) break;
        uint64_t score=0;
        for(size_t group=0;group<groups;group++)
        {
            size_t start=group*bucketSize,len=count-start;
            if(len>bucketSize) len=bucketSize;
            bounds(b->leaves,ids+start,len,boxes+group);
            for(int d=0;d<7;d++)
            {
                uint64_t width=(uint64_t)boxes[group].range[d][1]
                    -(uint64_t)boxes[group].range[d][0];
                if(width>>63) width=0-width;
                score+=width;
            }
        }
        if(signedLess(score,best))
        {
            selectedAxis=axis; best=score;
            memcpy(winning,ids,count*sizeof(*ids));
            memcpy(bestBoxes,boxes,groups*sizeof(*boxes));
        }
    }
    if(st==BEDROCK_OK && selectedAxis<0) st=BEDROCK_UNSUPPORTED;
    uint32_t order[9];
    for(size_t i=0;i<groups;i++) order[i]=(uint32_t)i;
    if(st==BEDROCK_OK)
        st=sortBedrockClimateTreeIndicesModel(b->release,bestBoxes,groups,order,groups,
            selectedAxis,BEDROCK_CLIMATE_SORT_ABSOLUTE_MIDPOINT);
    if(st==BEDROCK_OK)
    {
        out->node.childCount=(uint32_t)groups;
        for(size_t i=0;i<groups;i++)
        {
            size_t start=order[i]*bucketSize,len=count-start;
            if(len>bucketSize) len=bucketSize;
            st=construct(b,winning+start,len,depth+1,out->children+i);
            if(st!=BEDROCK_OK) break;
        }
    }
    free(winning);
    if(st==BEDROCK_OK) *result=index;
    return st;
}

int buildBedrockClimateTreeModel(int release,
    const BedrockClimateTreeNode *leaves, size_t leafCount,
    BedrockClimateTreeNode *nodes, uint32_t *leafSources,
    size_t capacity, size_t *nodeCount)
{
    if(release!=MCBE_1_18_30 || !leaves || !leafCount || !nodeCount
        || leafCount>UINT32_MAX/2 || leafCount>SIZE_MAX/(2*sizeof(BuildNode))
        || ((nodes==NULL || leafSources==NULL) && (nodes || leafSources || capacity)))
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<leafCount;i++)
    {
        if(leaves[i].isLeaf!=1 || leaves[i].childCount) return BEDROCK_INVALID_ARGUMENT;
        for(int d=0;d<7;d++) if(leaves[i].range[d][0]>leaves[i].range[d][1])
            return BEDROCK_INVALID_ARGUMENT;
    }
    Builder b={leaves,leafCount,0,2*leafCount,NULL,release};
    b.arena=(BuildNode*)calloc(b.limit,sizeof(*b.arena));
    uint32_t *ids=(uint32_t*)malloc(leafCount*sizeof(*ids));
    if(!b.arena || !ids) { free(ids); free(b.arena); return BEDROCK_OUT_OF_MEMORY; }
    for(size_t i=0;i<leafCount;i++) ids[i]=(uint32_t)i;
    uint32_t root;
    int st=construct(&b,ids,leafCount,0,&root);
    free(ids);
    if(st==BEDROCK_OK && nodes && capacity<b.used) st=BEDROCK_INSUFFICIENT_CAPACITY;
    if(st==BEDROCK_OK && nodes)
    {
        uint32_t *queue=(uint32_t*)malloc(b.used*sizeof(*queue));
        if(!queue) st=BEDROCK_OUT_OF_MEMORY;
        else
        {
            size_t tail=1; queue[0]=root;
            for(size_t i=0;i<b.used;i++)
            {
                const BuildNode *from=b.arena+queue[i];
                nodes[i]=from->node; leafSources[i]=from->source;
                if(from->node.childCount)
                {
                    nodes[i].firstChild=(uint32_t)tail;
                    for(uint32_t j=0;j<from->node.childCount;j++) queue[tail++]=from->children[j];
                }
            }
            free(queue);
        }
    }
    if(st==BEDROCK_OK || st==BEDROCK_INSUFFICIENT_CAPACITY) *nodeCount=b.used;
    free(b.arena);
    return st;
}
