#include "bedrock_noise.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct SplineFixture { int graph; uint32_t coords[4], value; } SplineFixture;
#include "bedrock_spline_fixtures.h"
typedef struct FactorFixture { uint32_t coords[4], value; } FactorFixture;
#include "bedrock_factor_fixtures.h"
#include "bedrock_offset_fixtures.h"
#include "bedrock_jagged_spline_fixtures.h"

static int testNativeOffsetGraph(void)
{
    BedrockGenerator g;
    if(setupBedrockGenerator(&g,MCBE_1_18_30,0)!=BEDROCK_OK) return 1;
    if(createBedrockTerrainOffsetSplineModel(NULL)!=NULL
        || g.terrainOffsetStack.len!=41 || g.terrainOffsetStack.flen!=151) return 1;
    for(size_t i=0;i<sizeof(offsetFixtures)/sizeof(*offsetFixtures);i++)
    {
        float coords[4],v=0;
        memcpy(coords,offsetFixtures[i].coords,sizeof(coords));
        int st=sampleBedrockSplineFloatModel(MCBE_1_18_30,g.terrainOffsetSpline,coords,&v);
        uint32_t raw;
        memcpy(&raw,&v,sizeof(raw));
        if(st!=BEDROCK_OK || raw!=offsetFixtures[i].value)
        {
            fprintf(stderr,"native offset graph vector %zu: %d %08x expected %08x\n",
                i,st,(unsigned)raw,(unsigned)offsetFixtures[i].value);
            return 1;
        }
    }
    return 0;
}

static int testNativeFactorGraph(void)
{
    BedrockGenerator g;
    if(setupBedrockGenerator(&g,MCBE_1_18_30,0)!=BEDROCK_OK) return 1;
    for(size_t i=0;i<sizeof(factorFixtures)/sizeof(*factorFixtures);i++)
    {
        float coords[4],v=0;
        memcpy(coords,factorFixtures[i].coords,sizeof(coords));
        int st=sampleBedrockSplineFloatModel(MCBE_1_18_30,g.terrainFactorSpline,coords,&v);
        uint32_t raw;
        memcpy(&raw,&v,sizeof(raw));
        if(st!=BEDROCK_OK || raw!=factorFixtures[i].value)
        {
            fprintf(stderr,"native factor graph vector %zu: %d %08x expected %08x\n",
                i,st,(unsigned)raw,(unsigned)factorFixtures[i].value);
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    {
        SplineStack storage;
        Spline *sp=createBedrockJaggednessSplineModel(&storage);
        if(!sp || createBedrockJaggednessSplineModel(NULL)) return 1;
        for(size_t i=0;i<sizeof(jaggedSplineFixtures)/sizeof(*jaggedSplineFixtures);i++)
        {
            float coords[4],out; uint32_t raw;
            memcpy(coords,jaggedSplineFixtures[i].coords,sizeof(coords));
            if(sampleBedrockSplineFloatModel(MCBE_1_18_30,sp,coords,&out)) return 1;
            memcpy(&raw,&out,4);
            if(raw!=jaggedSplineFixtures[i].value)
            { fprintf(stderr,"jagged spline %zu differs: %08x != %08x\n",i,raw,jaggedSplineFixtures[i].value); return 1; }
        }
    }
    FixSpline f[]={{1,1e10f},{1,.125f},{1,2},{1,-20},{1,3},{1,-.7f},{1,10},{1,-4},{1,-3.25f}};
    Spline flat={3,0,{-1,0,1},{0,0,0},{(Spline*)&f[0],(Spline*)&f[1],(Spline*)&f[2]}};
    Spline inner={3,2,{-2,.4f,1.6f},{.5f,.1f,-.25f},{(Spline*)&f[0],(Spline*)&f[1],(Spline*)&f[3]}};
    Spline left={3,1,{-1,.2f,.9f},{.3f,-.8f,.125f},{(Spline*)&f[4],(Spline*)&f[5],(Spline*)&f[6]}};
    Spline right={3,3,{-1,.3f,1.5f},{0,.2f,-.5f},{(Spline*)&f[2],&inner,(Spline*)&f[7]}};
    Spline nested={3,0,{-.75f,0,1.25f},{.3f,-.8f,.125f},{&left,(Spline*)&f[8],&right}};
    for(size_t i=0;i<sizeof(splineFixtures)/sizeof(*splineFixtures);i++)
    {
        const SplineFixture *c=splineFixtures+i;
        float coords[4],v=0;
        memcpy(coords,c->coords,sizeof(coords));
        int st=sampleBedrockSplineFloatModel(MCBE_1_18_30,c->graph?&nested:&flat,coords,&v);
        uint32_t bits;
        memcpy(&bits,&v,sizeof(bits));
        if(st!=BEDROCK_OK || bits!=c->value)
        { fprintf(stderr,"spline vector %zu: %d %08x expected %08x\n",i,st,(unsigned)bits,(unsigned)c->value); return 1; }
    }
    float c[4]={0,0,0,0},v=73;
    if(sampleBedrockSplineFloatModel(-1,&flat,c,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockSplineFloatModel(MCBE_1_18_30,NULL,c,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockSplineFloatModel(MCBE_1_18_30,&flat,NULL,&v)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockSplineFloatModel(MCBE_1_18_30,&flat,c,NULL)!=BEDROCK_INVALID_ARGUMENT
        || v!=73) return 1;
    for(int kind=0;kind<7;kind++)
    {
        Spline bad=flat;
        if(kind==0) bad.typ=4;
        if(kind==1) bad.len=13;
        if(kind==2) bad.loc[1]=bad.loc[0];
        if(kind==3) bad.der[1]=INFINITY;
        if(kind==4) bad.val[1]=NULL;
        if(kind==5) bad.val[1]=&bad;
        if(kind==6) c[2]=NAN;
        if(sampleBedrockSplineFloatModel(MCBE_1_18_30,&bad,c,&v)!=BEDROCK_INVALID_ARGUMENT
            || v!=73) return 1;
    }
    c[2]=0;
    f[0].val=NAN;
    if(sampleBedrockSplineFloatModel(MCBE_1_18_30,(Spline*)f,c,&v)!=BEDROCK_INVALID_ARGUMENT
        || v!=73) return 1;
    if(testNativeFactorGraph()) return 1;
    if(testNativeOffsetGraph()) return 1;
    puts("144 Hermite, 1485 factor and 2688 offset graph vectors passed");
    return 0;
}
