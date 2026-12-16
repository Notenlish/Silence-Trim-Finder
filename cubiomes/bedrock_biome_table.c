/* Decoded native default parameter entries; provenance/limits in
 * docs/bedrock-noise.md. Public biome generation is not switched by this model.
 */
#include "bedrock_noise.h"
#include <string.h>

typedef struct BedrockBiomeEntry {
    int16_t range[7][2];
    int biome;
} BedrockBiomeEntry;
#include "tables/bedrock_biomes_1_18_30.h"
#include "tables/bedrock_climate_tree_1_18_30.h"

int getBedrockAncientCityDeepDarkClimateLeaf(int release,
    BedrockClimateTreeNode *leaf)
{
    if(release!=MCBE_1_19_0 || !leaf) return BEDROCK_INVALID_ARGUMENT;
    BedrockClimateTreeNode out={0};
    for(int i=0;i<6;i++) { out.range[i][0]=-10000; out.range[i][1]=10000; }
    out.range[3][1]=-3750;
    out.range[4][0]=out.range[4][1]=11000;
    out.isLeaf=1;
    *leaf=out;
    return BEDROCK_OK;
}

static int64_t climateBoxDistance(const int64_t p[6], const int64_t lo[6],
    const int64_t hi[6])
{
    int64_t distance=0;
    for(int i=0;i<6;i++)
    {
        int64_t delta=p[i]<lo[i] ? lo[i]-p[i] : p[i]>hi[i] ? p[i]-hi[i] : 0;
        distance+=delta*delta;
    }
    return distance;
}

int estimateBedrockAncientCityDeepDarkClimateModel(int release,
    const int64_t parameters[6], int *isDeepDark)
{
    if(release!=MCBE_1_19_0 || !parameters || !isDeepDark)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<6;i++)
        if(parameters[i]<-30000 || parameters[i]>30000) return BEDROCK_UNSUPPORTED;
    static const int64_t darkLo[]={-10000,-10000,-10000,-10000,11000,-10000};
    static const int64_t darkHi[]={10000,10000,10000,-3750,11000,10000};
    int64_t dark=climateBoxDistance(parameters,darkLo,darkHi);
    int64_t nearest=INT64_MAX;
    for(size_t i=0;i<sizeof(bedrockBiomeEntries)/sizeof(*bedrockBiomeEntries);i++)
    {
        const BedrockBiomeEntry *entry=bedrockBiomeEntries+i;
        int64_t distance=0;
        for(int axis=0;axis<7;axis++)
        {
            int64_t v=axis<6 ? parameters[axis] : 0;
            int64_t lo=entry->range[axis][0],hi=entry->range[axis][1];
            int64_t delta=v<lo ? lo-v : v>hi ? v-hi : 0;
            distance+=delta*delta;
        }
        if(distance<nearest) nearest=distance;
    }
    if(dark==nearest) return BEDROCK_UNSUPPORTED;
    *isDeepDark=dark<nearest;
    return BEDROCK_OK;
}

int certifyBedrockAncientCityDeepDarkModel(int release, int deepDarkEnabled,
    const int64_t parameters[6], int *isDeepDark)
{
    if(release!=MCBE_1_19_0 || !parameters || !isDeepDark ||
       (deepDarkEnabled!=0 && deepDarkEnabled!=1)) return BEDROCK_INVALID_ARGUMENT;
    if(!deepDarkEnabled) return BEDROCK_UNSUPPORTED;
    static const int64_t darkLo[]={-10000,-10000,-10000,-10000,11000,-10000};
    static const int64_t darkHi[]={10000,10000,10000,-3750,11000,10000};
    static const int64_t dripLo[]={-10000,-10000,8000,-10000,2000,-10000};
    static const int64_t dripHi[]={10000,10000,10000,10000,8999,10000};
    static const int64_t lushLo[]={-10000,6999,-10000,-10000,2000,-10000};
    static const int64_t lushHi[]={10000,10000,10000,10000,8999,10000};
    static const int64_t mushroomLo[]={-10000,-10000,-12000,-10000,10000,-10000};
    static const int64_t mushroomHi[]={10000,10000,-10499,10000,10000,10000};
    /* Two five-temperature ocean rows have identical remaining ranges;
     * their adjacent continentalness intervals form one distance box. */
    static const int64_t deepOceanLo[]={-10000,-10000,-10499,-10000,10000,-10000};
    static const int64_t deepOceanHi[]={10000,10000,-1899,10000,10000,10000};
    /* The central-weirdness valley emits frozen river and river in adjacent
     * temperature bands over this same near-inland climate box. */
    static const int64_t riverLo[]={-10000,-10000,-1099,-10000,10000,-500};
    static const int64_t riverHi[]={10000,10000,299,-3750,10000,500};
    /* The five central weirdness slices emit stone beach or river over this
     * shared coast and erosion interval, for every temperature/humidity. */
    static const int64_t coastLo[]={-10000,-10000,-1899,-10000,10000,-4000};
    static const int64_t coastHi[]={10000,10000,-1099,-3750,10000,4000};
    /* The default 1.19 factory may split this temperature range between
     * swamp and mangrove swamp; their union still covers this box. */
    static const int64_t swampLo[]={-4499,-10000,-1099,5500,10000,-4000};
    static const int64_t swampHi[]={10000,10000,10000,10000,10000,4000};
    for(int i=0;i<6;i++)
        if(parameters[i]<-30000 || parameters[i]>30000) return BEDROCK_UNSUPPORTED;
    int64_t dark=climateBoxDistance(parameters,darkLo,darkHi);
    if(parameters[4]>10000)
    {
        int64_t delta=parameters[4]-10000;
        if(dark<delta*delta) { *isDeepDark=1; return BEDROCK_OK; }
    }
    if(climateBoxDistance(parameters,mushroomLo,mushroomHi)<dark ||
       climateBoxDistance(parameters,deepOceanLo,deepOceanHi)<dark ||
       climateBoxDistance(parameters,riverLo,riverHi)<dark ||
       climateBoxDistance(parameters,coastLo,coastHi)<dark ||
       climateBoxDistance(parameters,swampLo,swampHi)<dark ||
       climateBoxDistance(parameters,dripLo,dripHi)<dark ||
       climateBoxDistance(parameters,lushLo,lushHi)<dark)
    {
        *isDeepDark=0;
        return BEDROCK_OK;
    }
    return BEDROCK_UNSUPPORTED;
}

int getBedrockNativeBiomeCachedModel(const BedrockGenerator *g,int blockX,int blockY,int blockZ,
    uint32_t *cachedLeaf,int *biome)
{
    if(!g || !biome || !cachedLeaf) return BEDROCK_INVALID_ARGUMENT;
    int64_t point[7]={0};
    int status=sampleBedrockClimatePointModel(g,blockX,blockY,blockZ,point);
    if(status!=BEDROCK_OK) return status;
    uint32_t leaf;
    status=findBedrockClimateTreeLeafModel(g->release,defaultClimateTree,
        sizeof(defaultClimateTree)/sizeof(*defaultClimateTree),point,*cachedLeaf,&leaf);
    if(status!=BEDROCK_OK) return status;
    *biome=defaultClimateTreeBiomes[leaf];*cachedLeaf=leaf;
    return BEDROCK_OK;
}

int getBedrockNativeBiomeModel(const BedrockGenerator *g, int blockX,
    int blockY, int blockZ, int *biome)
{
    uint32_t cached=UINT32_MAX;
    return getBedrockNativeBiomeCachedModel(g,blockX,blockY,blockZ,&cached,biome);
}

int getBedrockClimateLeavesModel(int release, BedrockClimateTreeNode *leaves,
    int *biomeIds, size_t capacity, size_t *leafCount)
{
    if(release!=MCBE_1_18_30 || !leafCount
        || ((!leaves || !biomeIds) && (leaves || biomeIds || capacity)))
        return BEDROCK_INVALID_ARGUMENT;
    const size_t count=sizeof(bedrockBiomeEntries)/sizeof(*bedrockBiomeEntries);
    if(leaves && capacity<count)
    {
        *leafCount=count;
        return BEDROCK_INSUFFICIENT_CAPACITY;
    }
    if(leaves) for(size_t i=0;i<count;i++)
    {
        memset(leaves+i,0,sizeof(*leaves));
        for(int d=0;d<7;d++) for(int k=0;k<2;k++)
            leaves[i].range[d][k]=bedrockBiomeEntries[i].range[d][k];
        leaves[i].isLeaf=1;
        biomeIds[i]=bedrockBiomeEntries[i].biome;
    }
    *leafCount=count;
    return BEDROCK_OK;
}
