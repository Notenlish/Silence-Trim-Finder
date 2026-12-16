/* Compile the actual portable ordering source into this isolated test binary
 * to exercise its private heap fallback directly. Public library integration
 * and normal introsort permutations are covered by bedrock_noise_tests.
 */
#include "../bedrock_climate_sort.c"
#include <stdio.h>
#include <string.h>
typedef struct SortFixture { int mode,axis,count,pattern; uint32_t sorted[129]; } SortFixture;
#include "bedrock_climate_sort_fixtures.h"

int main(void)
{
    for(size_t i=0;i<sizeof(heapFixtures)/sizeof(*heapFixtures);i++)
    {
        const SortFixture *f=heapFixtures+i;
        uint32_t indices[129];
        for(int j=0;j<f->count;j++)
            indices[j]=(uint32_t)(f->pattern==0 ? j : f->pattern==1 ? f->count-1-j : (j+f->count/3)%f->count);
        SortContext c={sortNodes,f->axis,f->mode};
        if(f->count>32) sort(indices,0,(size_t)f->count,0,&c);
        else heapSort(indices,(size_t)f->count,&c);
        if(memcmp(indices,f->sorted,(size_t)f->count*sizeof(*indices)))
        {
            fprintf(stderr,"native heap vector %zu differs\n",i);
            return 1;
        }
    }
    puts("630 independent versioned-Microsoft heap/fallback permutations passed");
    return 0;
}
