#include "bedrock_noise.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct NoiseFixture { int mode, variant; uint32_t xyz[3], value; } NoiseFixture;
#include "bedrock_noise_fixtures.h"
typedef struct PerlinInitFixture { uint64_t state[4]; uint32_t offsets[3]; uint8_t permutation[256]; } PerlinInitFixture;
#include "bedrock_perlin_init_fixtures.h"
typedef struct ClimateOctaveFixture { uint32_t values[5]; uint8_t permutation[256]; } ClimateOctaveFixture;
typedef struct ClimateFixture { uint64_t seed; int kind,count; uint32_t amplitude; ClimateOctaveFixture octaves[18]; } ClimateFixture;
typedef struct ClimateSampleFixture { uint64_t seed; int kind; uint32_t xyz[3],value; } ClimateSampleFixture;
#include "bedrock_climate_fixtures.h"
typedef struct ClimatePointFixture { uint64_t seed; int xyz[3]; int64_t parameters[6]; } ClimatePointFixture;
#include "bedrock_climate_point_fixtures.h"
typedef struct TreeFixture { int64_t point[7]; uint32_t cached,selected; } TreeFixture;
#include "bedrock_climate_tree_fixtures.h"
typedef struct SortFixture { int mode,axis,count,pattern; uint32_t sorted[129]; } SortFixture;
#include "bedrock_climate_sort_fixtures.h"

static int testNativeClimateSort(void)
{
    const size_t nodeCount=sizeof(sortNodes)/sizeof(*sortNodes);
    for(size_t i=0;i<sizeof(sortFixtures)/sizeof(*sortFixtures);i++)
    {
        const SortFixture *f=sortFixtures+i;
        uint32_t indices[129];
        for(int j=0;j<f->count;j++)
            indices[j]=(uint32_t)(f->pattern==0 ? j : f->pattern==1 ? f->count-1-j : (j+f->count/3)%f->count);
        int st=sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,nodeCount,
            indices,(size_t)f->count,f->axis,f->mode);
        if(st!=BEDROCK_OK || memcmp(indices,f->sorted,(size_t)f->count*sizeof(*indices)))
        {
            fprintf(stderr,"climate sort vector %zu differs (mode %d, axis %d, count %d, pattern %d)\n",
                i,f->mode,f->axis,f->count,f->pattern);
            return 1;
        }
    }
    uint32_t indices[]={2,1,0},saved[]={2,1,0};
    if(sortBedrockClimateTreeIndicesModel(-1,sortNodes,nodeCount,indices,3,0,0)!=BEDROCK_INVALID_ARGUMENT
        || sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,NULL,nodeCount,indices,3,0,0)!=BEDROCK_INVALID_ARGUMENT
        || sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,0,indices,3,0,0)!=BEDROCK_INVALID_ARGUMENT
        || sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,nodeCount,NULL,3,0,0)!=BEDROCK_INVALID_ARGUMENT
        || sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,nodeCount,indices,3,7,0)!=BEDROCK_INVALID_ARGUMENT
        || sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,nodeCount,indices,3,0,3)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(indices,saved,sizeof(indices))) return 1;
    indices[2]=UINT32_MAX; saved[2]=UINT32_MAX;
    if(sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,nodeCount,indices,3,0,0)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(indices,saved,sizeof(indices))) return 1;
    BedrockClimateTreeNode bad=sortNodes[0]; bad.range[6][0]=bad.range[6][1]+1;
    indices[0]=0;
    if(sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,&bad,1,indices,1,0,0)!=BEDROCK_INVALID_ARGUMENT
        || indices[0]!=0
        || sortBedrockClimateTreeIndicesModel(MCBE_1_18_30,sortNodes,nodeCount,NULL,0,0,0)!=BEDROCK_OK)
        return 1;
    return 0;
}

static int testNativeClimateTree(void)
{
    for(size_t i=0;i<sizeof(treeFixtures)/sizeof(*treeFixtures);i++)
    {
        const TreeFixture *f=treeFixtures+i;
        uint32_t selected=123;
        int st=findBedrockClimateTreeLeafModel(MCBE_1_18_30,treeNodes,
            sizeof(treeNodes)/sizeof(*treeNodes),f->point,f->cached,&selected);
        if(st!=BEDROCK_OK || selected!=f->selected)
        {
            fprintf(stderr,"climate tree vector %zu: %d leaf %u expected %u\n",
                i,st,(unsigned)selected,(unsigned)f->selected);
            return 1;
        }
    }
    BedrockClimateTreeNode nodes[3]={0};
    uint32_t selected=123;
    int64_t p[7]={0};
    if(findBedrockClimateTreeLeafModel(-1,nodes,1,p,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || findBedrockClimateTreeLeafModel(MCBE_1_18_30,NULL,1,p,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,0,p,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,NULL,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,p,UINT32_MAX,NULL)!=BEDROCK_INVALID_ARGUMENT
        || findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,p,0,&selected)!=BEDROCK_INVALID_ARGUMENT
        || findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,p,UINT32_MAX,&selected)!=BEDROCK_NO_CANDIDATE
        || selected!=123) return 1;
    // A cycle, an invalid child slice, and a malformed descendant after an
    // earlier leaf update must all leave the public output unchanged.
    nodes[0].childCount=1;
    if(findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,p,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || selected!=123) return 1;
    nodes[0].firstChild=1;
    if(findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,p,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || selected!=123) return 1;
    nodes[0].firstChild=0; nodes[0].isLeaf=1; nodes[0].childCount=0;
    if(findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,1,p,UINT32_MAX,&selected)!=BEDROCK_OK
        || selected!=0) return 1;
    selected=123; nodes[0].isLeaf=0; nodes[0].childCount=2;
    nodes[0].firstChild=1;
    nodes[1].isLeaf=1; nodes[2].range[0][0]=1;
    if(findBedrockClimateTreeLeafModel(MCBE_1_18_30,nodes,3,p,UINT32_MAX,&selected)!=BEDROCK_INVALID_ARGUMENT
        || selected!=123) return 1;
    return 0;
}

static int testNativeClimatePoints(void)
{
    BedrockGenerator g;
    if(setupBedrockGenerator(&g,MCBE_1_18_30,0)!=BEDROCK_OK) return 1;
    uint64_t last=0;
    for(size_t i=0;i<sizeof(climatePointFixtures)/sizeof(*climatePointFixtures);i++)
    {
        const ClimatePointFixture *f=climatePointFixtures+i;
        if(i==0 || f->seed!=last)
            if(applyBedrockSeed(&g,DIM_OVERWORLD,f->seed)!=BEDROCK_OK) return 1;
        last=f->seed;
        int64_t values[6];
        int st=sampleBedrockClimatePointModel(&g,f->xyz[0],f->xyz[1],f->xyz[2],values);
        if(st!=BEDROCK_OK || memcmp(values,f->parameters,sizeof(values)))
        {
            fprintf(stderr,"climate point %zu differs, status %d\n",i,st);
            return 1;
        }
    }
    int64_t values[]={1,2,3,4,5,6},saved[6];
    memcpy(saved,values,sizeof(values));
    if(sampleBedrockClimatePointModel(NULL,0,0,0,values)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockClimatePointModel(&g,30000001,0,0,values)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockClimatePointModel(&g,0,0,-30000001,values)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockClimatePointModel(&g,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(values,saved,sizeof(values))) return 1;
    g.dimension=DIM_NETHER;
    if(sampleBedrockClimatePointModel(&g,0,0,0,values)!=BEDROCK_UNSUPPORTED
        || memcmp(values,saved,sizeof(values))) return 1;
    g.dimension=DIM_OVERWORLD;
    g.terrainClimate.climate[NP_TEMPERATURE].amplitude=NAN;
    if(sampleBedrockClimatePointModel(&g,0,0,0,values)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(values,saved,sizeof(values))) return 1;
    g.terrainOffsetSpline=NULL;
    if(sampleBedrockClimatePointModel(&g,0,0,0,values)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(values,saved,sizeof(values))) return 1;
    return 0;
}

static int testAncientCityClimate(void)
{
    /* Independently generated by tests/bedrock_climate_point_export.py with
     * Y=-27; these are model fixtures, not native 1.19 game observations. */
    static const struct { uint64_t seed; int x,z; int64_t p[6]; } fixtures[]={
        {UINT64_C(1),-1760,-1840,{-7006,350,5123,-3824,13075,5722}},
        {UINT64_C(0),0,0,{1182,-13,-81,-1039,6228,111}},
        {UINT64_C(42),912,-944,{-1898,1829,-1095,-3913,7065,1327}},
        {UINT64_C(4294967297),2816,-1392,{7707,-4716,2236,-924,7255,-3200}}
    };
    BedrockAncientCityClimateModel model;
    int64_t out[6];
    Pos3 lattice={0};
    if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,1,
        -128,3616,&lattice)!=BEDROCK_OK || lattice.x!=-128 || lattice.y!=-24 || lattice.z!=3624)
        return 1;
    if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_26_30,1,
        -128,3616,&lattice)!=BEDROCK_OK || lattice.x!=-128 || lattice.y!=-24 || lattice.z!=3624)
        return 1;
    if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_26_50,1,
        -128,3616,&lattice)!=BEDROCK_OK || lattice.x!=-128 || lattice.y!=-24 || lattice.z!=3624)
        return 1;
    if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,1,
        -1760,-1840,&lattice)!=BEDROCK_OK || lattice.x!=-1760 || lattice.y!=-32 || lattice.z!=-1840)
        return 1;
    if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,1,
        3200,-4400,&lattice)!=BEDROCK_OK || lattice.x!=3200 || lattice.y!=-24 || lattice.z!=-4392)
        return 1;
    Pos3 savedLattice=lattice;
    if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,1,
        30000001,0,&lattice)!=BEDROCK_INVALID_ARGUMENT || memcmp(&lattice,&savedLattice,sizeof(lattice)))
        return 1;
    for(size_t i=0;i<sizeof(fixtures)/sizeof(*fixtures);i++)
    {
        if(initBedrockAncientCityClimateModel(MCBE_1_19_0,&model,fixtures[i].seed)!=BEDROCK_OK ||
           sampleBedrockAncientCityClimateModel(&model,fixtures[i].x,fixtures[i].z,out)!=BEDROCK_OK ||
           memcmp(out,fixtures[i].p,sizeof(out))) return 1;
        if(i==0)
        {
            /* The supplied seed-1 city's origin lands inside the sufficient
             * region in this experimental climate model. The biome and
             * structure were observed in game; climate values were not. */
            int certified=0;
            if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,out,&certified)!=BEDROCK_OK || !certified)
                return 1;
        }
    }
    /* A saved seed-1 biome-volume observation at (-128,-27,3616) is ID 29.
     * The modeled 8-block lattice selects (-128,-24,3624), for which the
     * 1.18-derived classifier returns project biome ID 29. This is one
     * observation, not proof that the 1.19 classifier is identical. */
    if(initBedrockAncientCityClimateModel(MCBE_1_19_0,&model,1)!=BEDROCK_OK ||
       selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,1,-128,3616,&lattice)!=BEDROCK_OK)
        return 1;
    int observedModelBiome=-1;
    if(getBedrockNativeBiomeModel(&model.backing,lattice.x,lattice.y,lattice.z,&observedModelBiome)!=BEDROCK_OK ||
       observedModelBiome!=29 ||
       sampleBedrockClimatePointModel(&model.backing,lattice.x,lattice.y,lattice.z,out)!=BEDROCK_OK)
        return 1;
    int latticeCertificate=17;
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,out,&latticeCertificate)!=BEDROCK_UNSUPPORTED ||
       latticeCertificate!=17) return 1;
    /* Saved 1.19 Data3D observations at chunk origins, Y=-27, world seed 1.
     * Numeric 190 is Deep Dark in the observed Bedrock world. The SST scan
     * is not a consistent snapshot; these fixtures are evidence, not proof
     * for other seeds, caches, or changed worlds. */
    static const struct { int chunkX,chunkZ,savedBiome,expected; } savedBiomeSamples[]={
        {-264,-220,16,0},{-256,-148,16,0},{-256,-140,16,0},
        {-252,-159,16,0},{-251,-171,16,0},
        {-200,-182,190,1},{-198,-177,190,1},{-197,-183,190,1},
        {-197,-178,190,1},{-196,-186,190,1}
    };
    for(size_t i=0;i<sizeof(savedBiomeSamples)/sizeof(*savedBiomeSamples);i++)
    {
        const int x=savedBiomeSamples[i].chunkX*16,z=savedBiomeSamples[i].chunkZ*16;
        int isDark=-1;
        if(selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,1,x,z,&lattice)!=BEDROCK_OK ||
           sampleBedrockClimatePointModel(&model.backing,lattice.x,lattice.y,lattice.z,out)!=BEDROCK_OK ||
           certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,out,&isDark)!=BEDROCK_OK ||
           isDark!=savedBiomeSamples[i].expected || isDark!=(savedBiomeSamples[i].savedBiome==190))
            return 1;
    }
    /* A saved non-Deep-Dark sample that the conservative certificate cannot
     * decide, plus both observed ancient-city origins. This exercises the
     * reference-guided estimate and its explicit tie/error behavior. */
    static const struct { int x,z,expected; } estimateSamples[]={
        {-128,3616,0},{-4352,-3312,0},{-4288,-3136,0},
        {-1760,-1840,1},{3200,-4400,1},
        /* Adjacent saved chunk origins on Deep Dark boundaries. The other
         * saved biome IDs here are 186, 1 and 4, respectively. */
        {-3184,-2944,0},{-3168,-2944,1},{-3184,-2928,1},
        {-3184,-2832,0},{-3168,-2832,1},{-3168,-2816,0},
        {-3136,-2992,0},{-3120,-2992,1},{-3136,-2976,1},
        {-3120,-3008,0},{-3104,-3008,0},{-3088,-3008,1},
        {-3088,-3120,0},{-3072,-3120,1},{-3072,-3008,0}
    };
    for(size_t i=0;i<sizeof(estimateSamples)/sizeof(*estimateSamples);i++)
    {
        int estimated=-1;
        if(estimateBedrockAncientCityStoredDeepDarkModel(&model,1,
            estimateSamples[i].x,estimateSamples[i].z,&estimated)!=BEDROCK_OK ||
           estimated!=estimateSamples[i].expected) return 1;
    }
    static const struct { int rx,rz,x,z; } cityCandidates[]={
        {-5,-5,-1760,-1840},{8,-12,3200,-4400},
        {-8,-8,-3008,-2960},{-1,9,-272,3584}
    };
    for(size_t i=0;i<sizeof(cityCandidates)/sizeof(*cityCandidates);i++)
    {
        BedrockAncientCityCandidateEstimate candidate;
        if(estimateBedrockAncientCityCandidateBiomeModel(&model,cityCandidates[i].rx,
            cityCandidates[i].rz,&candidate)!=BEDROCK_OK ||
           candidate.candidate.x!=cityCandidates[i].x || candidate.candidate.z!=cityCandidates[i].z ||
           !candidate.deepDark || !candidate.climateCertified) return 1;
    }
    BedrockAncientCityCandidateEstimate candidateSentinel={ {17,19}, 23, 29 };
    BedrockAncientCityCandidateEstimate savedCandidate=candidateSentinel;
    if(estimateBedrockAncientCityCandidateBiomeModel(&model,INT_MAX,INT_MAX,&candidateSentinel)!=BEDROCK_INVALID_ARGUMENT ||
       memcmp(&candidateSentinel,&savedCandidate,sizeof(candidateSentinel))) return 1;
    int64_t estimatedTie[]={-7000,0,-7000,-5000,10500,0};
    int estimated=17;
    if(estimateBedrockAncientCityDeepDarkClimateModel(MCBE_1_19_0,estimatedTie,&estimated)!=BEDROCK_UNSUPPORTED ||
       estimated!=17) return 1;
    estimatedTie[0]=30001;
    if(estimateBedrockAncientCityDeepDarkClimateModel(MCBE_1_19_0,estimatedTie,&estimated)!=BEDROCK_UNSUPPORTED ||
       estimateBedrockAncientCityStoredDeepDarkModel(&model,1,30000001,0,&estimated)!=BEDROCK_INVALID_ARGUMENT ||
       estimated!=17) return 1;
    int64_t saved[]={1,2,3,4,5,6}; memcpy(out,saved,sizeof(out));
    if(initBedrockAncientCityClimateModel(MCBE_1_18_30,&model,0)!=BEDROCK_INVALID_ARGUMENT ||
       sampleBedrockAncientCityClimateModel(&model,30000001,0,out)!=BEDROCK_INVALID_ARGUMENT ||
       memcmp(out,saved,sizeof(out))) return 1;
    int64_t threshold[]={0,0,0,-3750,10500,0}; int certified=17;
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,threshold,&certified)!=BEDROCK_UNSUPPORTED || certified!=17)
        return 1;
    threshold[4]=10501;
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,threshold,&certified)!=BEDROCK_OK || certified!=1)
        return 1;
    certified=17; threshold[3]=-3650;
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,threshold,&certified)!=BEDROCK_UNSUPPORTED || certified!=17)
        return 1;
    threshold[3]=-3750; threshold[0]=30001;
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,threshold,&certified)!=BEDROCK_UNSUPPORTED ||
       certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,0,threshold,&certified)!=BEDROCK_UNSUPPORTED ||
       certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,2,threshold,&certified)!=BEDROCK_INVALID_ARGUMENT || certified!=17)
        return 1;
    int64_t cave[]={0,0,8000,0,8999,0};
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,cave,&certified)!=BEDROCK_OK || certified!=0)
        return 1;
    cave[1]=6999; cave[2]=0;
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,cave,&certified)!=BEDROCK_OK || certified!=0)
        return 1;
    int64_t mushroom[]={0,0,-11000,-5000,8000,0};
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,mushroom,&certified)!=BEDROCK_OK || certified!=0)
        return 1;
    int64_t frozenOcean[]={-7000,0,-7000,-4000,10000,0};
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,frozenOcean,&certified)!=BEDROCK_OK || certified!=0)
        return 1;
    /* Each native temperature band contributes a non-Deep-Dark ocean leaf.
     * The previous single-band certificate could not decide the warmer ones. */
    int64_t ocean[]={0,0,-5000,0,11000,0};
    static const int temperatures[]={-7000,-3000,0,3000,8000};
    for(size_t i=0;i<sizeof(temperatures)/sizeof(*temperatures);i++)
    {
        ocean[0]=temperatures[i]; certified=17;
        if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,ocean,&certified)!=BEDROCK_OK || certified!=0)
            return 1;
    }
    ocean[2]=-3000;
    for(size_t i=0;i<sizeof(temperatures)/sizeof(*temperatures);i++)
    {
        ocean[0]=temperatures[i]; certified=17;
        if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,ocean,&certified)!=BEDROCK_OK || certified!=0)
            return 1;
    }
    int64_t river[]={0,0,-500,-3000,10200,0};
    for(size_t i=0;i<sizeof(temperatures)/sizeof(*temperatures);i++)
    {
        river[0]=temperatures[i]; certified=17;
        if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,river,&certified)!=BEDROCK_OK || certified!=0)
            return 1;
    }
    int64_t coast[]={0,0,-1500,-3000,10200,0};
    static const int weirdness[]={-3500,-1800,0,1800,3500};
    for(size_t i=0;i<sizeof(weirdness)/sizeof(*weirdness);i++)
    {
        coast[5]=weirdness[i]; certified=17;
        if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,coast,&certified)!=BEDROCK_OK || certified!=0)
            return 1;
    }
    int64_t swamp[]={0,0,3000,1000,11000,0};
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,swamp,&certified)!=BEDROCK_OK || certified!=0)
        return 1;
    int64_t nearEdge[]={0,0,0,-3749,10501,0};
    if(certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,nearEdge,&certified)!=BEDROCK_OK || certified!=1)
        return 1;
    /* With zero octaves the gate consists only of the supplied column term.
     * Exercise both sides of the native 0.5 threshold and output atomicity. */
    DoublePerlinNoise gateNoise={0};
    float gate=-7; int accepted=-1;
    if(checkBedrockAncientCityBiomeCacheGateModel(MCBE_1_19_0,&gateNoise,
        -32,904,14.0f,&gate,&accepted)!=BEDROCK_OK || gate!=0.5f || !accepted)
        return 1;
    if(checkBedrockAncientCityBiomeCacheGateModel(MCBE_1_19_0,&gateNoise,
        -32,904,14.01f,&gate,&accepted)!=BEDROCK_OK || gate<=0.5f || accepted)
        return 1;
    gate=-7; accepted=-1;
    if(checkBedrockAncientCityBiomeCacheGateModel(MCBE_1_19_0,&gateNoise,
        -32,904,NAN,&gate,&accepted)!=BEDROCK_INVALID_ARGUMENT || gate!=-7 || accepted!=-1)
        return 1;
    /* Native perimeter order, sentinel handling, strict ties and 28-quart
     * cutoff. These fixtures use explicit boundary data, not a game cache. */
    int16_t boundary[16];
    for(int i=0;i<16;i++) boundary[i]=INT16_MAX;
    boundary[4]=boundary[2]=0;
    float distance=-1; int nearest=-2;
    if(updateBedrockAncientCityCacheDistanceModel(MCBE_1_19_0,0,0,0,0,
        boundary,0,FLT_MAX,&distance,&nearest)!=BEDROCK_OK || distance!=1 || nearest!=4)
        return 1;
    if(updateBedrockAncientCityCacheDistanceModel(MCBE_1_19_0,0,0,0,0,
        boundary,1,FLT_MAX,&distance,&nearest)!=BEDROCK_OK || distance!=FLT_MAX || nearest!=-1)
        return 1;
    for(int i=0;i<16;i++) boundary[i]=INT16_MAX;
    boundary[3]=0;
    if(updateBedrockAncientCityCacheDistanceModel(MCBE_1_19_0,12,80,10,20,
        boundary,0,FLT_MAX,&distance,&nearest)!=BEDROCK_OK || distance!=28 || nearest!=3)
        return 1;
    if(updateBedrockAncientCityCacheDistanceModel(MCBE_1_19_0,11,80,10,20,
        boundary,0,FLT_MAX,&distance,&nearest)!=BEDROCK_OK || distance!=FLT_MAX || nearest!=-1)
        return 1;
    distance=7; nearest=13;
    if(updateBedrockAncientCityCacheDistanceModel(MCBE_1_19_0,0,0,0,0,
        boundary,0,NAN,&distance,&nearest)!=BEDROCK_INVALID_ARGUMENT || distance!=7 || nearest!=13)
        return 1;
    BedrockAncientCityBoundaryBiomes boundaryBiomes[16]={{0}};
    uint8_t biomeRow[10]={2,3,4,5,6,7,8,9,10,42};
    boundaryBiomes[3].values=biomeRow;
    boundaryBiomes[3].count=sizeof(biomeRow);
    BedrockAncientCityCacheBoundaryUpdate update;
    if(updateBedrockAncientCityCacheBoundaryModel(MCBE_1_19_0,40,80,10,20,
        -64,boundary,boundaryBiomes,0,FLT_MAX,7,&update)!=BEDROCK_OK ||
        update.distance!=0 || update.nearestBoundary!=3 || update.paletteIndex!=42)
        return 1;
    if(updateBedrockAncientCityCacheBoundaryModel(MCBE_1_19_0,40,80,10,20,
        -27,boundary,boundaryBiomes,0,FLT_MAX,7,&update)!=BEDROCK_OK || update.paletteIndex!=2)
        return 1;
    boundaryBiomes[3].count=9;
    if(updateBedrockAncientCityCacheBoundaryModel(MCBE_1_19_0,40,80,10,20,
        -64,boundary,boundaryBiomes,0,FLT_MAX,7,&update)!=BEDROCK_OK || update.paletteIndex!=255)
        return 1;
    if(updateBedrockAncientCityCacheBoundaryModel(MCBE_1_19_0,40,80,10,20,
        -64,boundary,boundaryBiomes,1,1,7,&update)!=BEDROCK_OK ||
        update.distance!=1 || update.nearestBoundary!=-1 || update.paletteIndex!=7)
        return 1;
    BedrockAncientCityCacheBoundaryUpdate savedUpdate=update;
    boundaryBiomes[3].values=NULL;
    if(updateBedrockAncientCityCacheBoundaryModel(MCBE_1_19_0,40,80,10,20,
        -64,boundary,boundaryBiomes,0,FLT_MAX,7,&update)!=BEDROCK_INVALID_ARGUMENT ||
        memcmp(&update,&savedUpdate,sizeof(update))) return 1;
    /* A caller-provided cache entry can override the direct climate estimate;
     * a missing or rejected entry must instead use that estimate. */
    BedrockAncientCityCacheEstimate cacheResult;
    if(estimateBedrockAncientCityCandidateBiomeWithCacheModel(&model,-5,-5,
        1,0,&gateNoise,14.0f,&cacheResult)!=BEDROCK_OK || !cacheResult.usedCache ||
        cacheResult.candidate.deepDark || cacheResult.candidate.climateCertified ||
        cacheResult.candidate.candidate.x!=-1760 || cacheResult.candidate.candidate.z!=-1840)
        return 1;
    if(estimateBedrockAncientCityCandidateBiomeWithCacheModel(&model,-5,-5,
        1,0,&gateNoise,14.01f,&cacheResult)!=BEDROCK_OK || cacheResult.usedCache ||
        !cacheResult.candidate.deepDark || !cacheResult.candidate.climateCertified)
        return 1;
    if(estimateBedrockAncientCityCandidateBiomeWithCacheModel(&model,-5,-5,
        0,0,NULL,NAN,&cacheResult)!=BEDROCK_OK || cacheResult.usedCache ||
        !cacheResult.candidate.deepDark)
        return 1;
    /* NULL noise uses the model's seeded shift field. Compare the selected
     * branch with the standalone gate on the exact candidate quart position. */
    for(int i=0;i<2;i++)
    {
        float column=i ? 100.0f : -100.0f;
        if(checkBedrockAncientCityBiomeCacheGateModel(MCBE_1_19_0,
            &model.backing.terrainClimate.climate[NP_SHIFT],-440,-460,column,
            &gate,&accepted)!=BEDROCK_OK || accepted!=(i==0)) return 1;
        if(estimateBedrockAncientCityCandidateBiomeWithCacheModel(&model,-5,-5,
            1,0,NULL,column,&cacheResult)!=BEDROCK_OK || cacheResult.usedCache!=accepted ||
            cacheResult.candidate.deepDark!=!accepted) return 1;
    }
    /* Compose two supplied source chunks: the second is closer and its
     * palette byte replaces the first. A missing palette uses the fallback. */
    uint8_t plainRow[10]={0},darkRow[10]={0};
    darkRow[9]=1;
    BedrockAncientCityBoundaryBiomes rowsA[16]={{0}},rowsB[16]={{0}};
    rowsA[3].values=plainRow; rowsA[3].count=sizeof(plainRow);
    rowsB[3].values=darkRow; rowsB[3].count=sizeof(darkRow);
    const BedrockAncientCityBoundarySource sources[]={
        {-109,-115,-64,boundary,rowsA,0}, {-110,-115,-64,boundary,rowsB,0}
    };
    const int palette[]={plains,deep_dark};
    BedrockAncientCityBoundaryEstimate composed;
    if(estimateBedrockAncientCityCandidateFromBoundariesModel(&model,-5,-5,
        sources,2,FLT_MAX,255,palette,2,&gateNoise,&composed)!=BEDROCK_OK ||
        !composed.estimate.usedCache || !composed.estimate.candidate.deepDark ||
        composed.distance!=0 || composed.paletteIndex!=1) return 1;
    /* A registry can have more than 255 entries even though the cache byte
     * reserves 255 as missing. Valid lower indices must still resolve. */
    int largerPalette[256]={0}; largerPalette[1]=deep_dark;
    if(estimateBedrockAncientCityCandidateFromBoundariesModel(&model,-5,-5,
        sources,2,FLT_MAX,255,largerPalette,256,&gateNoise,&composed)!=BEDROCK_OK ||
        !composed.estimate.usedCache || !composed.estimate.candidate.deepDark) return 1;
    if(estimateBedrockAncientCityCandidateFromBoundariesModel(&model,-5,-5,
        sources,2,FLT_MAX,255,NULL,0,&gateNoise,&composed)!=BEDROCK_OK ||
        composed.estimate.usedCache || !composed.estimate.candidate.deepDark ||
        composed.paletteIndex!=1) return 1;
    BedrockAncientCityBoundaryEstimate savedComposed=composed;
    if(estimateBedrockAncientCityCandidateFromBoundariesModel(&model,-5,-5,
        NULL,1,FLT_MAX,255,palette,2,&gateNoise,&composed)!=BEDROCK_INVALID_ARGUMENT ||
        memcmp(&composed,&savedComposed,sizeof(composed))) return 1;
    BedrockAncientCityCacheSourceChunk sourceChunks[193];
    size_t sourceCount=0;
    if(getBedrockAncientCityCacheSourceChunksModel(MCBE_1_19_0,-110,-115,
        NULL,0,&sourceCount)!=BEDROCK_OK || sourceCount!=193) return 1;
    memset(sourceChunks,0x5a,sizeof(sourceChunks));
    BedrockAncientCityCacheSourceChunk sourceSentinel=sourceChunks[0];
    if(getBedrockAncientCityCacheSourceChunksModel(MCBE_1_19_0,-110,-115,
        sourceChunks,192,&sourceCount)!=BEDROCK_INSUFFICIENT_CAPACITY || sourceCount!=193 ||
        memcmp(sourceChunks,&sourceSentinel,sizeof(sourceSentinel))) return 1;
    if(getBedrockAncientCityCacheSourceChunksModel(MCBE_1_19_0,-110,-115,
        sourceChunks,193,&sourceCount)!=BEDROCK_OK || sourceCount!=193) return 1;
    size_t index=0; int nearCount=0;
    for(int dx=-7;dx<=7;dx++) for(int dz=-7;dz<=7;dz++)
    {
        if(dx*dx+dz*dz>64) continue;
        int near=dx>=-1 && dx<=1 && dz>=-1 && dz<=1;
        if(sourceChunks[index].chunkX!=-110+dx || sourceChunks[index].chunkZ!=-115+dz ||
           sourceChunks[index].near!=near) return 1;
        nearCount+=near; index++;
    }
    if(index!=193 || nearCount!=9 || sourceChunks[0].chunkX!=-117 ||
       sourceChunks[0].chunkZ!=-118 || sourceChunks[192].chunkX!=-103 ||
       sourceChunks[192].chunkZ!=-112) return 1;
    /* Native neighbor enumeration can extend past the world border even
     * when the destination lies at it. Sources still fit the model bounds. */
    if(getBedrockAncientCityCacheSourceChunksModel(MCBE_1_19_0,1875000,0,
        sourceChunks,193,&sourceCount)!=BEDROCK_OK ||
        sourceChunks[192].chunkX!=1875007) return 1;
    if(updateBedrockAncientCityCacheDistanceModel(MCBE_1_19_0,7500000,0,
        1875007,0,boundary,0,FLT_MAX,&distance,&nearest)!=BEDROCK_OK ||
        distance!=28 || nearest!=3) return 1;
    BedrockAncientCityCacheEstimate savedCache=cacheResult;
    if(estimateBedrockAncientCityCandidateBiomeWithCacheModel(&model,-5,-5,
        1,0,&gateNoise,NAN,&cacheResult)!=BEDROCK_INVALID_ARGUMENT ||
       estimateBedrockAncientCityCandidateBiomeWithCacheModel(&model,-5,-5,
        1,2,&gateNoise,0,&cacheResult)!=BEDROCK_INVALID_ARGUMENT ||
       memcmp(&cacheResult,&savedCache,sizeof(cacheResult)))
        return 1;
    return 0;
}

static int testNativeClimate(void)
{
    BedrockClimateNoise noise;
    for(size_t n=0;n<sizeof(climateFixtures)/sizeof(*climateFixtures);n++)
    {
        const ClimateFixture *f=climateFixtures+n;
        if(initBedrockClimateNoiseModel(MCBE_1_18_30,&noise,f->seed)!=BEDROCK_OK) return 1;
        DoublePerlinNoise *dp=&noise.climate[f->kind];
        float amp=(float)dp->amplitude;
        if(memcmp(&amp,&f->amplitude,4) || dp->amplitude!=amp
            || dp->octA.octcnt!=f->count || dp->octB.octcnt!=f->count) return 1;
        for(int i=0;i<2*f->count;i++)
        {
            PerlinNoise *p=(i<f->count ? dp->octA.octaves+i : dp->octB.octaves+i-f->count);
            float v[]={(float)p->a,(float)p->b,(float)p->c,
                (float)p->amplitude,(float)p->lacunarity};
            if(memcmp(v,f->octaves[i].values,sizeof(v))
                || memcmp(p->d,f->octaves[i].permutation,256) || p->d[256]!=p->d[0]
                || p->a!=v[0] || p->b!=v[1] || p->c!=v[2]
                || p->amplitude!=v[3] || p->lacunarity!=v[4])
            {
                fprintf(stderr,"climate construction vector %zu octave %d differs\n",n,i);
                return 1;
            }
        }
    }
    for(size_t n=0;n<sizeof(climateSampleFixtures)/sizeof(*climateSampleFixtures);n++)
    {
        const ClimateSampleFixture *f=climateSampleFixtures+n;
        float xyz[3],v=0;
        memcpy(xyz,f->xyz,sizeof(xyz));
        if(initBedrockClimateNoiseModel(MCBE_1_18_30,&noise,f->seed)!=BEDROCK_OK
            || sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&noise.climate[f->kind],
                xyz[0],xyz[1],xyz[2],&v)!=BEDROCK_OK
            || memcmp(&v,&f->value,4))
        {
            fprintf(stderr,"seeded climate sample %zu differs\n",n);
            return 1;
        }
    }
    BedrockClimateNoise saved;
    memset(&noise,0x36,sizeof(noise)); memcpy(&saved,&noise,sizeof(noise));
    if(initBedrockClimateNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
        || initBedrockClimateNoiseModel(MCBE_1_18_30,NULL,0)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(&noise,&saved,sizeof(noise))) return 1;
    return 0;
}

static int testNativeInitialization(void)
{
    for(size_t i=0;i<sizeof(perlinInitFixtures)/sizeof(*perlinInitFixtures);i++)
    {
        const PerlinInitFixture *f=perlinInitFixtures+i;
        Xoroshiro rng={f->state[0],f->state[1]};
        PerlinNoise p;
        if(initBedrockPerlinFloatModel(MCBE_1_18_30,&p,&rng)!=BEDROCK_OK
            || rng.lo!=f->state[2] || rng.hi!=f->state[3]
            || memcmp(p.d,f->permutation,256) || p.d[256]!=p.d[0]) return 1;
        float offsets[]={(float)p.a,(float)p.b,(float)p.c};
        if(memcmp(offsets,f->offsets,sizeof(offsets))) return 1;
        if(p.a!=offsets[0] || p.b!=offsets[1] || p.c!=offsets[2]) return 1;
    }
    PerlinNoise p,saved;
    memset(&p,0x35,sizeof(p)); saved=p;
    Xoroshiro rng={1,2},zero={0,0};
    if(initBedrockPerlinFloatModel(-1,&p,&rng)!=BEDROCK_INVALID_ARGUMENT
        || initBedrockPerlinFloatModel(MCBE_1_18_30,NULL,&rng)!=BEDROCK_INVALID_ARGUMENT
        || initBedrockPerlinFloatModel(MCBE_1_18_30,&p,NULL)!=BEDROCK_INVALID_ARGUMENT
        || initBedrockPerlinFloatModel(MCBE_1_18_30,&p,&zero)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(&p,&saved,sizeof(p)) || rng.lo!=1 || rng.hi!=2
        || zero.lo || zero.hi) return 1;
    return 0;
}

static void init(PerlinNoise *p, int variant)
{
    memset(p,0,sizeof(*p));
    for (int i=0;i<256;i++) p->d[i]=(uint8_t)(i*73+variant*29);
    p->d[256]=p->d[0];
    p->a=variant*.125+.25; p->b=variant*1.5+17.125; p->c=variant*3.25+63.5;
}

int main(void)
{
    if(testNativeInitialization()) return 1;
    if(testNativeClimate()) return 1;
    if(testNativeClimatePoints()) return 1;
    if(testAncientCityClimate()) return 1;
    if(testNativeClimateTree()) return 1;
    if(testNativeClimateSort()) return 1;
    for (size_t n=0;n<sizeof(noiseFixtures)/sizeof(*noiseFixtures);n++)
    {
        const NoiseFixture *f=noiseFixtures+n;
        PerlinNoise p[5];
        for (int i=0;i<5;i++)
        {
            init(p+i,f->variant+i);
            p[i].amplitude=i<3 ? (i+1)/6.0 : .25*(i-2);
            if(i==2) p[i].amplitude=0;
            p[i].lacunarity=ldexp(1,i<3 ? -6+i : -7+i);
        }
        DoublePerlinNoise dp={10.0/6.0,{3,p},{2,p+3}};
        float xyz[3],v=0;
        memcpy(xyz,f->xyz,sizeof(xyz));
        int st=f->mode ? sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,
            xyz[0],xyz[1],xyz[2],&v) : sampleBedrockPerlinFloatModel(MCBE_1_18_30,p,
            xyz[0],xyz[1],xyz[2],&v);
        uint32_t raw;
        memcpy(&raw,&v,sizeof(raw));
        if(st!=BEDROCK_OK || raw!=f->value)
        {
            fprintf(stderr,"float-noise vector %zu: status %d, %08x expected %08x\n",
                n,st,(unsigned)raw,(unsigned)f->value);
            return 1;
        }
    }
    PerlinNoise p;
    init(&p,0);
    float v=123;
    if(sampleBedrockPerlinFloatModel(-1,&p,0,0,0,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockPerlinFloatModel(MCBE_1_18_30,NULL,0,0,0,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockPerlinFloatModel(MCBE_1_18_30,&p,NAN,0,0,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockPerlinFloatModel(MCBE_1_18_30,&p,FLT_MAX,0,0,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockPerlinFloatModel(MCBE_1_18_30,&p,0,INFINITY,0,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockPerlinFloatModel(MCBE_1_18_30,&p,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
        || v!=123) return 1;
    DoublePerlinNoise dp={1,{1,&p},{-1,NULL}};
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,0,0,0,&v)
        !=BEDROCK_INVALID_ARGUMENT || v!=123) return 1;
    dp.octB.octcnt=65;
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,0,0,0,&v)
        !=BEDROCK_INVALID_ARGUMENT || v!=123) return 1;
    dp.octB.octcnt=1;
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,0,0,0,&v)
        !=BEDROCK_INVALID_ARGUMENT || v!=123) return 1;
    dp.octB.octcnt=0;
    p.amplitude=INFINITY;
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,0,0,0,&v)
        !=BEDROCK_INVALID_ARGUMENT || v!=123) return 1;
    p.amplitude=1; p.lacunarity=INFINITY;
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,0,0,0,&v)
        !=BEDROCK_INVALID_ARGUMENT || v!=123) return 1;
    dp.octA.octcnt=0; dp.amplitude=NAN;
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,0,0,0,&v)
        !=BEDROCK_INVALID_ARGUMENT || v!=123) return 1;
    dp.amplitude=1;
    if(sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,&dp,1,2,3,&v)
        !=BEDROCK_OK || v!=0) return 1;
    puts("56 synthetic noise, 8 Perlin initialization, 36 climate construction and 144 seeded sample vectors passed");
    return 0;
}
