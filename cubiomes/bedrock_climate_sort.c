/* Native climate ordering: 0x32124f0, 0x325b2b0, 0x3266ba0 and heap helpers.
 * Sort control flow cross-checked against Microsoft STL 17.1 algorithm.
 * Adapted algorithm structure: Copyright (c) Microsoft Corporation.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * See LICENSES/Microsoft-STL.txt and docs/bedrock-noise.md for provenance.
 */
#include "bedrock_noise.h"
#include <limits.h>

typedef struct SortContext {
    const BedrockClimateTreeNode *nodes;
    int axis, mode;
} SortContext;

static uint64_t midpoint(const int64_t range[2])
{
    uint64_t sum=(uint64_t)range[0]+(uint64_t)range[1];
    sum+=sum>>63;
    return (sum>>1)|(sum&UINT64_C(0x8000000000000000));
}
static uint64_t key(const SortContext *c, uint32_t index, int axis)
{
    const BedrockClimateTreeNode *n=c->nodes+index;
    if(c->mode==BEDROCK_CLIMATE_SORT_CENTER_SUM)
    {
        uint64_t value=0;
        for(int i=0;i<7;i++) value+=midpoint(n->range[i]);
        return value;
    }
    uint64_t value=midpoint(n->range[axis]);
    if(c->mode==BEDROCK_CLIMATE_SORT_ABSOLUTE_MIDPOINT && value>>63) value=0-value;
    return value;
}
static int less(const SortContext *c, uint32_t a, uint32_t b)
{
    const uint64_t sign=UINT64_C(0x8000000000000000);
    int dimensions=c->mode==BEDROCK_CLIMATE_SORT_CENTER_SUM ? 1 : 7;
    for(int i=0;i<dimensions;i++)
    {
        int axis=(c->axis+i)%7;
        uint64_t x=key(c,a,axis),y=key(c,b,axis);
        if(x!=y) return (x^sign)<(y^sign);
    }
    return 0;
}
static void exchange(uint32_t *a, uint32_t *b)
{
    uint32_t value=*a; *a=*b; *b=value;
}
static void median(uint32_t *a, size_t x, size_t y, size_t z, const SortContext *c)
{
    if(less(c,a[y],a[x])) exchange(a+y,a+x);
    if(less(c,a[z],a[y]))
    {
        exchange(a+z,a+y);
        if(less(c,a[y],a[x])) exchange(a+y,a+x);
    }
}
typedef struct Partition { size_t low,high; } Partition;
static Partition partition(uint32_t *a, size_t first, size_t last, const SortContext *c)
{
    size_t mid=first+(last-first)/2,tail=last-1;
    if(tail-first>40)
    {
        size_t step=(last-first)/8;
        median(a,first,first+step,first+2*step,c);
        median(a,mid-step,mid,mid+step,c);
        median(a,tail-2*step,tail-step,tail,c);
        median(a,first+step,mid,tail-step,c);
    }
    else median(a,first,mid,tail,c);
    size_t low=mid,high=mid+1;
    while(low>first && !less(c,a[low-1],a[low]) && !less(c,a[low],a[low-1])) --low;
    while(high<last && !less(c,a[high],a[low]) && !less(c,a[low],a[high])) ++high;
    size_t right=high,left=low;
    for(;;)
    {
        while(right<last)
        {
            if(less(c,a[low],a[right])) { ++right; continue; }
            if(less(c,a[right],a[low])) break;
            if(high!=right) exchange(a+high,a+right);
            ++high; ++right;
        }
        while(left>first)
        {
            if(less(c,a[left-1],a[low])) { --left; continue; }
            if(less(c,a[low],a[left-1])) break;
            --low;
            if(low!=left-1) exchange(a+low,a+left-1);
            --left;
        }
        if(left==first && right==last) return (Partition){low,high};
        if(left==first)
        {
            if(high!=right) exchange(a+low,a+high);
            ++high;
            exchange(a+low,a+right);
            ++low; ++right;
        }
        else if(right==last)
        {
            --left; --low;
            if(left!=low) exchange(a+left,a+low);
            --high;
            exchange(a+low,a+high);
        }
        else { --left; exchange(a+right,a+left); ++right; }
    }
}
static void heapHole(uint32_t *a, size_t hole, size_t count, uint32_t value,
    const SortContext *c)
{
    size_t top=hole;
    while(count>1 && hole<(count-1)/2)
    {
        size_t child=2*hole+2;
        // Native chooses the right child when both keys compare equal.
        if(less(c,a[child],a[child-1])) --child;
        a[hole]=a[child]; hole=child;
    }
    if(count>1 && count%2==0 && hole==(count-2)/2)
    {
        a[hole]=a[count-1]; hole=count-1;
    }
    while(hole>top)
    {
        size_t parent=(hole-1)/2;
        if(!less(c,a[parent],value)) break;
        a[hole]=a[parent]; hole=parent;
    }
    a[hole]=value;
}
static void heapSort(uint32_t *a, size_t count, const SortContext *c)
{
    for(size_t parent=count/2;parent;)
    {
        --parent;
        heapHole(a,parent,count,a[parent],c);
    }
    while(count>1)
    {
        --count;
        uint32_t value=a[count];
        a[count]=a[0];
        heapHole(a,0,count,value,c);
    }
}
static void sort(uint32_t *a, size_t first, size_t last, size_t allowance,
    const SortContext *c)
{
    while(last-first>32)
    {
        if(!allowance) { heapSort(a+first,last-first,c); return; }
        Partition p=partition(a,first,last,c);
        allowance=(allowance>>1)+(allowance>>2);
        if(p.low-first<last-p.high)
        {
            sort(a,first,p.low,allowance,c); first=p.high;
        }
        else { sort(a,p.high,last,allowance,c); last=p.low; }
    }
    for(size_t i=first;i<last;i++)
    {
        uint32_t value=a[i];
        size_t hole=i;
        while(hole>first && less(c,value,a[hole-1]))
        { a[hole]=a[hole-1]; --hole; }
        a[hole]=value;
    }
}
int sortBedrockClimateTreeIndicesModel(int release,
    const BedrockClimateTreeNode *nodes, size_t nodeCount,
    uint32_t *indices, size_t count, int axis, int mode)
{
    if(release!=MCBE_1_18_30 || !nodes || !nodeCount || nodeCount>UINT32_MAX
        || (!indices && count) || count>(size_t)PTRDIFF_MAX/sizeof(*indices)
        || axis<0 || axis>6 || mode<0 || mode>BEDROCK_CLIMATE_SORT_CENTER_SUM)
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<count;i++)
    {
        if(indices[i]>=nodeCount) return BEDROCK_INVALID_ARGUMENT;
        for(int axisIndex=0;axisIndex<7;axisIndex++)
            if(nodes[indices[i]].range[axisIndex][0]>nodes[indices[i]].range[axisIndex][1])
                return BEDROCK_INVALID_ARGUMENT;
    }
    SortContext c={nodes,axis,mode};
    sort(indices,0,count,count,&c);
    return BEDROCK_OK;
}
