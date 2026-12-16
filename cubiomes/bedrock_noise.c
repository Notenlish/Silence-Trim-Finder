#include "bedrock_noise.h"
#include <math.h>
#include <float.h>
#include <string.h>
#include <stdlib.h>
#include "tables/bedrock_surface_parameters_1_18_30.h"
#include "tables/bedrock_biome_temperatures_1_18_30.h"
#include "tables/bedrock_surface_builder_assets_1_18_30.h"
#include "tables/bedrock_capped_surface_parameters_1_18_30.h"
#include "tables/bedrock_mesa_surface_parameters_1_18_30.h"
#include "tables/bedrock_steep_surface_parameters_1_18_30.h"
#include "tables/bedrock_surface_adjustments_1_18_30.h"
#include "tables/bedrock_surface_biome_names_1_18_30.h"

int getBedrockSurfaceAdjustmentRulesModel(int release,const char *biome,
    const BedrockSurfaceAdjustmentRule **rules,size_t *count)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !rules || !count)
        return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    const BedrockSurfaceAdjustmentRule *first=NULL;size_t n=0;
    for(size_t i=0;i<sizeof(bedrockAdjustmentRules)/sizeof(*bedrockAdjustmentRules);i++)
        if(strcmp(biome,bedrockAdjustmentRules[i].biome)==0) {
            if(!first) first=bedrockAdjustmentRules+i;
            n++;
        }
    *rules=first;*count=n;return BEDROCK_OK;
}

int getBedrockSteepSurfaceParametersModel(int release,const char *biome,BedrockSteepSurfaceParameters *output)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !output) return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockSteepParameters)/sizeof(*bedrockSteepParameters);i++)
        if(strcmp(biome,bedrockSteepParameters[i].biome)==0)
        { *output=bedrockSteepParameters[i];return BEDROCK_OK; }
    return BEDROCK_UNSUPPORTED;
}

int getBedrockMesaSurfaceParametersModel(int release,const char *biome,BedrockMesaSurfaceParameters *output)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !output) return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockMesaParameters)/sizeof(*bedrockMesaParameters);i++)
        if(strcmp(biome,bedrockMesaParameters[i].surface.biome)==0)
        { *output=bedrockMesaParameters[i];return BEDROCK_OK; }
    return BEDROCK_UNSUPPORTED;
}

int selectBedrockMesaBand118Model(int release,const uint8_t bands[192],int y,
    float normalizedNoise,uint8_t *output)
{
    if(release!=MCBE_1_18_30 || !bands || !output || !isfinite(normalizedNoise)
        || fabsf(normalizedNoise)>32768) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<192;i++) if(bands[i]>16) return BEDROCK_INVALID_ARGUMENT;
    int offset=(int)roundf(normalizedNoise*4.0f);
    uint32_t sum=(uint32_t)y+(uint32_t)offset;
    int64_t signedSum=sum<=INT32_MAX?(int64_t)sum:(int64_t)sum-INT64_C(4294967296);
    uint64_t index=((uint64_t)signedSum+UINT64_C(192))%UINT64_C(192);
    *output=bands[index];return BEDROCK_OK;
}

int generateBedrockLegacyMesaBandsModel(int release,BedrockRandom *rng,uint8_t output[64])
{
    if(release!=MCBE_1_18_30 || !rng || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;uint8_t bands[64];memset(bands,16,sizeof(bands));
    for(int i=0;i<64;i++)
    {
        i+=bedrockNextInt(&stream,5)+1;
        if(i<64) bands[i]=1;
    }
    const uint8_t colors[]={4,12,14};
    for(int pass=0;pass<3;pass++)
    {
        int count=bedrockNextInt(&stream,4)+2;
        for(int i=0;i<count;i++)
        {
            int width=bedrockNextInt(&stream,3)+(pass==1?2:1);
            int start=bedrockNextInt(&stream,64);
            for(int j=0;j<width && start+j<64;j++) bands[start+j]=colors[pass];
        }
    }
    int count=bedrockNextInt(&stream,3)+3,index=0;
    for(int i=0;i<count;i++)
    {
        index+=bedrockNextInt(&stream,16)+4;
        if(index>=64) continue;
        bands[index]=0;
        if(index>1 && (bedrockNextUInt(&stream)&UINT32_C(0x08000000))) bands[index-1]=8;
        if(index<63 && (bedrockNextUInt(&stream)&UINT32_C(0x08000000))) bands[index+1]=8;
    }
    memcpy(output,bands,sizeof(bands));*rng=stream;return BEDROCK_OK;
}

int selectBedrockLegacyMesaBandModel(int release,const uint8_t bands[64],int y,
    float sampledNoise,uint8_t *output)
{
    if(release!=MCBE_1_18_30 || !bands || !output || !isfinite(sampledNoise)
        || fabsf(sampledNoise)>32768) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<64;i++) if(bands[i]>16) return BEDROCK_INVALID_ARGUMENT;
    int offset=(int)nearbyintf(sampledNoise*2.0f);
    uint32_t sum=(uint32_t)y+64u+(uint32_t)offset;
    int64_t signedSum=sum<=INT32_MAX?(int64_t)sum:(int64_t)sum-INT64_C(4294967296);
    int index=(int)(signedSum%64);
    if(index<0) return BEDROCK_INVALID_ARGUMENT;
    *output=bands[index];return BEDROCK_OK;
}

int generateBedrockMesaBands118Model(int release,BedrockRandom *rng,uint8_t output[192])
{
    if(release!=MCBE_1_18_30 || !rng || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;uint8_t bands[192];memset(bands,16,sizeof(bands));
    for(int i=0;i<192;i++)
    {
        i+=bedrockNextInt(&stream,5)+1;
        if(i<192) bands[i]=1;
    }
    const uint8_t colors[]={4,12,14};
    for(int color=0;color<3;color++)
    {
        int count=bedrockNextUInt(&stream)%10+6;
        for(int i=0;i<count;i++)
        {
            int width=bedrockNextInt(&stream,3)+(color==1?2:1);
            int start=bedrockNextInt(&stream,192);
            for(int j=0;j<width && start+j<192;j++) bands[start+j]=colors[color];
        }
    }
    int count=bedrockNextUInt(&stream)%7+9,index=0;
    for(int i=0;i<count && index<192;i++)
    {
        bands[index]=0;
        if(index>1 && (bedrockNextUInt(&stream)&UINT32_C(0x08000000))) bands[index-1]=8;
        if(index+1<192 && (bedrockNextUInt(&stream)&UINT32_C(0x08000000))) bands[index+1]=8;
        index+=bedrockNextInt(&stream,16)+4;
    }
    memcpy(output,bands,sizeof(bands));*rng=stream;return BEDROCK_OK;
}

int getBedrockCappedSurfaceParametersModel(int release,const char *biome,
    BedrockCappedSurfaceParameters *output)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !output) return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockCappedParameters)/sizeof(*bedrockCappedParameters);i++)
        if(strcmp(biome,bedrockCappedParameters[i].biome)==0)
        { *output=bedrockCappedParameters[i];return BEDROCK_OK; }
    return BEDROCK_UNSUPPORTED;
}

static int equalSurfaceName(const char *a,const char *b)
{
    if(!strncmp(a,"minecraft:",10)) a+=10;
    if(!strncmp(b,"minecraft:",10)) b+=10;
    return strcmp(a,b)==0;
}

static int bindCappedMaterial(const BedrockSurfaceMaterialName *material,
    const BedrockSurfaceNamedState *states,size_t count,int optional,uint32_t *output)
{
    if(!material->name || !material->statesJson)
    {
        if(optional && !material->name && !material->statesJson)
        { *output=UINT32_MAX;return BEDROCK_OK; }
        return BEDROCK_INVALID_ARGUMENT;
    }
    uint32_t matched=UINT32_MAX;
    for(size_t i=0;i<count;i++)
        if(equalSurfaceName(material->name,states[i].material.name)
            && strcmp(material->statesJson,states[i].material.statesJson)==0)
        {
            if(matched!=UINT32_MAX && matched!=states[i].state) return BEDROCK_INVALID_ARGUMENT;
            matched=states[i].state;
        }
    if(matched==UINT32_MAX) return BEDROCK_UNSUPPORTED;
    *output=matched;return BEDROCK_OK;
}

int bindBedrockSteepSurfaceMaterialModel(int release,const BedrockSteepSurfaceParameters *p,
    const BedrockSurfaceNamedState *states,size_t count,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !p || !output || (count && !states)
        || count>SIZE_MAX/sizeof(*states) || (unsigned)p->directions.north>1
        || (unsigned)p->directions.south>1 || (unsigned)p->directions.west>1
        || (unsigned)p->directions.east>1) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<count;i++)
        if(!states[i].material.name || !*states[i].material.name || !states[i].material.statesJson
            || !*states[i].material.statesJson || states[i].state==UINT32_MAX)
            return BEDROCK_INVALID_ARGUMENT;
    return bindCappedMaterial(&p->material,states,count,0,output);
}

int prepareBedrockSteepChunkAssetsModel(int release,const int biomeIds[256],
    const BedrockSurfaceNamedState *states,size_t count,
    BedrockSurfaceSlopeDirections directions[256],uint32_t materials[256])
{
    if(release!=MCBE_1_18_30 || !biomeIds || !directions || !materials || (count && !states))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceSlopeDirections dirs[256]={{0}};uint32_t values[256];
    for(int i=0;i<256;i++) {
        const char *name;BedrockSteepSurfaceParameters p;
        int status=getBedrockSurfaceBiomeNameModel(release,biomeIds[i],&name);
        if(status) return status;
        values[i]=UINT32_MAX;
        status=getBedrockSteepSurfaceParametersModel(release,name,&p);
        if(status==BEDROCK_UNSUPPORTED) continue;
        if(!status) status=bindBedrockSteepSurfaceMaterialModel(release,&p,states,count,values+i);
        if(status) return status;
        dirs[i]=p.directions;
    }
    memcpy(directions,dirs,sizeof(dirs));memcpy(materials,values,sizeof(values));return BEDROCK_OK;
}

int bindBedrockMesaSurfaceMaterialsModel(int release,const BedrockMesaSurfaceParameters *p,
    const BedrockSurfaceNamedState *states,size_t count,BedrockMesaSurfaceMaterials *output)
{
    if(release!=MCBE_1_18_30 || !p || !output || (count && !states)
        || count>SIZE_MAX/sizeof(*states) || (unsigned)p->brycePillars>1 || (unsigned)p->hasForest>1)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockMesaSurfaceMaterials r={0};
    int status=bindBedrockSurfaceMaterialsModel(release,&p->surface,states,count,&r.surface);
    if(!status) status=bindCappedMaterial(&p->clay,states,count,0,&r.clay);
    if(!status) status=bindCappedMaterial(&p->hardClay,states,count,0,&r.hardClay);
    if(status) return status;
    r.brycePillars=p->brycePillars;r.hasForest=p->hasForest;*output=r;return BEDROCK_OK;
}

int bindBedrockCappedSurfaceMaterialsModel(int release,const BedrockCappedSurfaceParameters *p,
    const BedrockSurfaceNamedState *states,size_t count,BedrockCappedSurfaceBindings *output)
{
    if(release!=MCBE_1_18_30 || !p || !output || (count && !states)
        || count>SIZE_MAX/sizeof(*states) || p->floorCount>2 || p->ceilingCount>2)
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<count;i++)
        if(!states[i].material.name || !*states[i].material.name || !states[i].material.statesJson
            || states[i].state==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
    BedrockCappedSurfaceBindings r={0};r.floorCount=p->floorCount;r.ceilingCount=p->ceilingCount;
    for(int i=0;i<2;i++) r.floor[i]=r.ceiling[i]=UINT32_MAX;
    for(size_t i=0;i<p->floorCount;i++)
    {
        int status=bindCappedMaterial(p->floor+i,states,count,0,r.floor+i);
        if(status) return status;
    }
    for(size_t i=0;i<p->ceilingCount;i++)
    {
        int status=bindCappedMaterial(p->ceiling+i,states,count,0,r.ceiling+i);
        if(status) return status;
    }
    int status=bindCappedMaterial(&p->sea,states,count,1,&r.waterReplacement);
    if(!status) status=bindCappedMaterial(&p->foundation,states,count,1,&r.stoneReplacement);
    if(!status) status=bindCappedMaterial(&p->beach,states,count,1,&r.patchMaterial);
    if(status) return status;
    *output=r;return BEDROCK_OK;
}

int getBedrockSurfaceAssetComponentsModel(int release,const char *biome,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !output) return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockSurfaceAssetComponents)/sizeof(*bedrockSurfaceAssetComponents);i++)
        if(strcmp(biome,bedrockSurfaceAssetComponents[i].biome)==0)
        { *output=bedrockSurfaceAssetComponents[i].mask;return BEDROCK_OK; }
    return BEDROCK_UNSUPPORTED;
}

int getBedrockBiomeBaseTemperatureModel(int release,const char *biome,float *output)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !output) return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockBiomeTemperatures)/sizeof(*bedrockBiomeTemperatures);i++)
        if(strcmp(biome,bedrockBiomeTemperatures[i].biome)==0)
        { memcpy(output,&bedrockBiomeTemperatures[i].bits,sizeof(float));return BEDROCK_OK; }
    return BEDROCK_UNSUPPORTED;
}

int selectBedrockSurfaceBuilderModel(int release,const BedrockSurfaceBuilderCandidate *candidates,
    size_t count,BedrockSurfaceBuilderSelection *output)
{
    if(release!=MCBE_1_18_30 || !output || (count && !candidates)
        || count>SIZE_MAX/sizeof(*candidates)) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceBuilderSelection result={0,0,SIZE_MAX,0};
    for(size_t i=0;i<count;i++) if(candidates[i].priority>result.priority)
    {
        result.priority=candidates[i].priority;result.builder=candidates[i].builder;
        result.selectedIndex=i;
    }
    if(result.builder) for(size_t i=0;i<count;i++)
        if(candidates[i].builder!=result.builder && candidates[i].priority==result.priority)
            result.conflictingTies++;
    *output=result;
    return BEDROCK_OK;
}

int getBedrockSurfaceParametersModel(int release, const char *biome, BedrockSurfaceParameters *output)
{
    if(release!=MCBE_1_18_30 || !biome || !*biome || !output) return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    if(!*biome) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockSurfaceParameters)/sizeof(*bedrockSurfaceParameters);i++)
        if(strcmp(biome,bedrockSurfaceParameters[i].biome)==0)
        { *output=bedrockSurfaceParameters[i];return BEDROCK_OK; }
    return BEDROCK_UNSUPPORTED;
}

int getBedrockMesaBuilderVersionModel(int release,const BedrockHeightVersionModel *v,int *output)
{
    if(release!=MCBE_1_18_30 || !v || !output) return BEDROCK_INVALID_ARGUMENT;
    int modern;
    if(v->nativeFlag70) modern=0;
    else if(v->nativeFlag69) modern=1;
    else if(v->major!=1) modern=v->major>1;
    else if(v->minor!=18) modern=v->minor>18;
    else modern=v->patch>0 || !v->hasPrerelease;
    *output=modern;
    return BEDROCK_OK;
}

int resolveBedrockSurfaceBuilderModel(int release,uint32_t components,int mesa118,
    BedrockSurfaceBuilderSelection *output)
{
    if((components&~UINT32_C(127)) || (mesa118!=0 && mesa118!=1)) return BEDROCK_INVALID_ARGUMENT;
    int data=(components&BEDROCK_SURFACE_DATA)!=0;
    BedrockSurfaceBuilderCandidate candidates[]={
        {BEDROCK_BUILDER_DEFAULT,(uint32_t)data},
        {BEDROCK_BUILDER_SWAMP, data && (components&BEDROCK_SURFACE_SWAMP)?2u:0u},
        {BEDROCK_BUILDER_FROZEN_OCEAN,data && (components&BEDROCK_SURFACE_FROZEN_OCEAN)?2u:0u},
        {BEDROCK_BUILDER_NETHER,(components&BEDROCK_SURFACE_NETHER)?1u:0u},
        {BEDROCK_BUILDER_CAPPED,(components&BEDROCK_SURFACE_CAPPED)?1u:0u},
        {BEDROCK_BUILDER_END,(components&BEDROCK_SURFACE_END)?1u:0u},
        {mesa118?BEDROCK_BUILDER_MESA_118:BEDROCK_BUILDER_MESA_PRE_118,
            data && (components&BEDROCK_SURFACE_MESA)?2u:0u}
    };
    return selectBedrockSurfaceBuilderModel(release,candidates,7,output);
}

int getBedrockBiomeTemperatureParametersModel(int release,const char *biome,
    BedrockBiomeTemperatureParameters *output)
{
    if(!output) return BEDROCK_INVALID_ARGUMENT;
    BedrockBiomeTemperatureParameters result;
    int status=getBedrockBiomeBaseTemperatureModel(release,biome,&result.baseTemperature);
    if(status) return status;
    if(strncmp(biome,"minecraft:",10)==0) biome+=10;
    result.useFrozenModifier=strcmp(biome,"frozen_ocean")==0 || strcmp(biome,"deep_frozen_ocean")==0;
    *output=result;
    return BEDROCK_OK;
}

int getBedrockBiomeTemperatureChunkParametersModel(int release,const int biomeIds[256],
    BedrockBiomeTemperatureParameters output[256])
{
    if(release!=MCBE_1_18_30 || !biomeIds || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockBiomeTemperatureParameters result[256];
    for(int i=0;i<256;i++) {
        const char *name;int status=getBedrockSurfaceBiomeNameModel(release,biomeIds[i],&name);
        if(!status) status=getBedrockBiomeTemperatureParametersModel(release,name,result+i);
        if(status) return status;
    }
    memcpy(output,result,sizeof(result));return BEDROCK_OK;
}

static int bedrockVersionComponent(const char **cursor, uint16_t *output)
{
    const char *p=*cursor;
    if(*p<'0' || *p>'9') return 0;
    int leadingZero=*p=='0';
    uint32_t value=0;
    const char *start=p;
    do {
        unsigned digit=(unsigned)(*p-'0');
        value=value>(UINT32_C(2147483647)-digit)/10?UINT32_C(2147483647):value*10+digit;
        p++;
    } while(*p>='0' && *p<='9');
    if(leadingZero && p-start>1) return 0;
    *output=(uint16_t)value;*cursor=p;
    return 1;
}

static int bedrockVersionSuffix(const char **cursor, int prerelease)
{
    const char *p=*cursor;
    for(;;)
    {
        const char *start=p;int numeric=1;
        while((*p>='0' && *p<='9') || (*p>='A' && *p<='Z')
            || (*p>='a' && *p<='z') || *p=='-')
        { if(*p<'0' || *p>'9') numeric=0;p++; }
        if(p==start || (prerelease && numeric && p-start>1 && *start=='0')) return 0;
        if(*p!='.') break;
        p++;
    }
    *cursor=p;
    return 1;
}

int parseBedrockBaseGameVersionModel(int release, const char *text,
    BedrockHeightVersionModel *output, int *parseStatus)
{
    if(release!=MCBE_1_18_30 || !text || !output || !parseStatus) return BEDROCK_INVALID_ARGUMENT;
    BedrockHeightVersionModel result={0};
    int status=2;
    if(strcmp(text,"*")==0) { result.nativeFlag68=result.nativeFlag69=1;status=0; }
    else
    {
        const char *p=text;
        uint16_t values[3]={0};int count=0,valid=1;
        while(count<3)
        {
            if(!bedrockVersionComponent(&p,values+count)) { valid=0;break; }
            count++;
            if(count==3 || *p!='.') break;
            p++;
        }
        if(count==3 && *p=='-') { p++;valid=bedrockVersionSuffix(&p,1); }
        if(valid && count==3 && *p=='+') { p++;valid=bedrockVersionSuffix(&p,0); }
        if(valid && !*p)
        {
            result.major=values[0];result.minor=values[1];result.patch=values[2];
            result.nativeFlag68=1;status=count==3?0:1;
        }
    }
    *output=result;*parseStatus=status;
    return BEDROCK_OK;
}

int getBedrockModernHeightPredicateModel(int release,
    const BedrockHeightVersionModel *version, int *output)
{
    if(release!=MCBE_1_18_30 || !version || !output) return BEDROCK_INVALID_ARGUMENT;
    int modern;
    if(version->nativeFlag70) modern=0;
    else if(!version->nativeFlag68 || version->nativeFlag69) modern=1;
    else if(version->major!=1) modern=version->major>1;
    else if(version->minor!=18) modern=version->minor>18;
    else modern=version->patch>0 || !version->hasPrerelease;
    *output=modern;
    return BEDROCK_OK;
}

int selectBedrockOverworldHeightsModel(int release, int generatorMode, int modernHeights,
    const int16_t configuredBounds[2], BedrockOverworldHeightsModel *output)
{
    if(release!=MCBE_1_18_30 || !output || generatorMode<0 || (modernHeights!=0 && modernHeights!=1)
        || (configuredBounds && configuredBounds[0]>=configuredBounds[1])) return BEDROCK_INVALID_ARGUMENT;
    BedrockOverworldHeightsModel result={0,256,generatorMode==2?5:63};
    if(configuredBounds) { result.minimumY=configuredBounds[0];result.maximumY=configuredBounds[1]; }
    else if(generatorMode==0) result.maximumY=128;
    else if((generatorMode==1 || generatorMode==2) && modernHeights)
    { result.minimumY=-64;result.maximumY=320; }
    *output=result;
    return BEDROCK_OK;
}

int resolveBedrockOverworldHeightsModel(int release,
    const BedrockOverworldHeightSettingsModel *settings, BedrockOverworldHeightsModel *output)
{
    if(release!=MCBE_1_18_30 || !settings || !output || settings->generatorMode<0
        || (settings->initialTemplate!=0 && settings->initialTemplate!=1)
        || (settings->hasPrid!=0 && settings->hasPrid!=1)
        || settings->storedTemplate < -1 || settings->storedTemplate>1) return BEDROCK_INVALID_ARGUMENT;
    BedrockHeightVersionModel version=settings->initialVersion;
    int fromTemplate=settings->storedTemplate<0?
        (settings->hasPrid?1:settings->initialTemplate):settings->storedTemplate;
    if(settings->baseGameVersion)
    {
        int status;
        int priorWildcard=version.nativeFlag69;
        int error=parseBedrockBaseGameVersionModel(release,settings->baseGameVersion,&version,&status);
        if(error) return error;
        /* Native ordinary parser leaves69 intact; wrapper branches on it.
         * Its retained suffix cannot affect the wildcard height predicate.
         * A malformed parse instead resets the entire version in the wrapper.
         */
        if(status!=2 && priorWildcard) version.nativeFlag69=(uint8_t)priorWildcard;
    }
    else if(fromTemplate)
    {
        BedrockHeightVersionModel fallback={1,13,0,1,0,0,0};
        if(!settings->hasPrid) { fallback.major=fallback.minor=0;fallback.nativeFlag69=1; }
        version=fallback;
    }
    int modern;
    int error=getBedrockModernHeightPredicateModel(release,&version,&modern);
    if(error) return error;
    /* Modes1/2 have wildcard B, so accessor selects A. Other modes choose
     * fixed bounds regardless of the predicate (including mode0's old cap).
     */
    return selectBedrockOverworldHeightsModel(release,settings->generatorMode,modern,
        settings->configuredBounds,output);
}

int getBedrockSurfaceLowerBoundModel(int release, int providerPresent,
    int16_t providerHeight, int16_t minimumY, int *output)
{
    if(release!=MCBE_1_18_30 || !output || (providerPresent!=0 && providerPresent!=1))
        return BEDROCK_INVALID_ARGUMENT;
    uint16_t bits=(uint16_t)((uint16_t)providerHeight-8);
    int worldBound=bits<32768?bits:(int)bits-65536;
    *output=providerPresent?worldBound-minimumY:0;
    return BEDROCK_OK;
}

int buildBedrockSurfaceHeightMapModel(int release, const uint32_t *blocks,
    size_t height, int16_t firstWorldY, uint32_t airState, uint16_t output[256])
{
    if(release!=MCBE_1_18_30 || !blocks || !height || height>32768 || airState==UINT32_MAX
        || !output) return BEDROCK_INVALID_ARGUMENT;
    uint16_t result[256]={0};
    for(size_t x=0;x<16;x++) for(size_t z=0;z<16;z++) for(size_t y=0;y<height;y++)
    {
        uint32_t token=blocks[(x*16+z)*height+y];
        if(token==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
        uint16_t candidate=(uint16_t)((uint16_t)firstWorldY+y+1);
        if(token!=airState && candidate<32768 && candidate>result[z*16+x])
            result[z*16+x]=candidate;
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int getBedrockSurfaceScanStartModel(int release, size_t bufferHeight,
    const uint16_t *heightMap, size_t heightCount, int16_t origin,
    int blockX, int blockZ, int *output)
{
    if(release!=MCBE_1_18_30 || !bufferHeight || bufferHeight>32768 || !output
        || (!heightMap && heightCount)) return BEDROCK_INVALID_ARGUMENT;
    int start=(int)bufferHeight-1;
    if(heightCount)
    {
        size_t index=(((unsigned)blockZ&15)*16)+((unsigned)blockX&15);
        if(index>=heightCount) return BEDROCK_INVALID_ARGUMENT;
        uint16_t bits=(uint16_t)(heightMap[index]-(uint16_t)origin);
        int cap=bits<32768?bits:(int)bits-65536;
        if(cap<start) start=cap;
    }
    *output=start;
    return BEDROCK_OK;
}

int bindBedrockSurfaceMaterialsModel(int release, const BedrockSurfaceParameters *parameters,
    const BedrockSurfaceNamedState *states, size_t count, BedrockSurfaceMaterials *output)
{
    if(release!=MCBE_1_18_30 || !parameters || !output || (count && !states)
        || parameters->seaFloorDepth < -32768 || parameters->seaFloorDepth>32767)
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<count;i++)
        if(!states[i].material.name || !states[i].material.statesJson || states[i].state==UINT32_MAX)
            return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceMaterials result;
    result.depth=parameters->seaFloorDepth;
    for(int field=0;field<5;field++)
    {
        const BedrockSurfaceMaterialName *material=parameters->materials+field;
        if(!material->name || !material->statesJson) return BEDROCK_INVALID_ARGUMENT;
        uint32_t matched=UINT32_MAX;
        for(size_t i=0;i<count;i++)
            if(equalSurfaceName(material->name,states[i].material.name)
                && strcmp(material->statesJson,states[i].material.statesJson)==0)
            {
                if(matched!=UINT32_MAX && matched!=states[i].state) return BEDROCK_INVALID_ARGUMENT;
                matched=states[i].state;
            }
        if(matched==UINT32_MAX) return BEDROCK_UNSUPPORTED;
        result.states[field]=matched;
    }
    *output=result;
    return BEDROCK_OK;
}

int prepareBedrockSurfaceAssetModel(int release,const char *biome,int mesa118,
    const BedrockSurfaceNamedState *states,size_t count,int *builder,
    BedrockSurfaceMaterials *materials)
{
    if(!builder || !materials) return BEDROCK_INVALID_ARGUMENT;
    uint32_t mask;BedrockSurfaceBuilderSelection selection;
    BedrockSurfaceParameters parameters;BedrockSurfaceMaterials bound;
    int status=getBedrockSurfaceAssetComponentsModel(release,biome,&mask);
    if(!status) status=resolveBedrockSurfaceBuilderModel(release,mask,mesa118,&selection);
    if(!status && selection.builder!=BEDROCK_BUILDER_DEFAULT
        && selection.builder!=BEDROCK_BUILDER_SWAMP && selection.builder!=BEDROCK_BUILDER_FROZEN_OCEAN
        && selection.builder!=BEDROCK_BUILDER_MESA_PRE_118 && selection.builder!=BEDROCK_BUILDER_MESA_118)
        status=BEDROCK_UNSUPPORTED;
    if(!status) status=getBedrockSurfaceParametersModel(release,biome,&parameters);
    if(!status) status=bindBedrockSurfaceMaterialsModel(release,&parameters,states,count,&bound);
    if(status) return status;
    *builder=(int)selection.builder;*materials=bound;return BEDROCK_OK;
}

int configureBedrockSurfaceChunkRegistryModel(int release,const BedrockSurfaceNamedState *states,
    size_t stateCount,const BedrockSurfaceColumnContext input[256],BedrockSurfaceBlockFacts *facts,
    BedrockSurfaceRegistryBindings *bindings,BedrockSurfaceColumnContext output[256])
{
    if(!input || !facts || !bindings || !output || !stateCount || stateCount>SIZE_MAX/sizeof(*facts))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceBlockFacts *temp=malloc(stateCount*sizeof(*temp));
    BedrockSurfaceColumnContext *contexts=malloc(256*sizeof(*contexts));
    if(!temp || !contexts) { free(temp);free(contexts);return BEDROCK_OUT_OF_MEMORY; }
    BedrockSurfaceRegistryBindings b;
    int status=bindBedrockSurfaceRegistryModel(release,states,stateCount,temp,&b);
    if(!status) {
        memcpy(contexts,input,256*sizeof(*contexts));
        for(int i=0;i<256;i++) {
            contexts[i].facts=facts;contexts[i].stateCount=stateCount;
            memcpy(contexts[i].globals,b.globals,sizeof(b.globals));
        }
        memcpy(facts,temp,stateCount*sizeof(*facts));*bindings=b;
        memcpy(output,contexts,256*sizeof(*contexts));
    }
    free(temp);free(contexts);return status;
}

int prepareBedrockSurfaceChunkAssetsModel(int release,const char *const biomes[256],int mesa118,
    const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],int builders[256],
    BedrockSurfaceColumnContext output[256])
{
    if(!biomes || !input || !builders || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *result=malloc(256*sizeof(*result));
    if(!result) return BEDROCK_OUT_OF_MEMORY;
    int selected[256];memcpy(result,input,256*sizeof(*result));
    for(int i=0;i<256;i++) {
        int status=prepareBedrockSurfaceAssetModel(release,biomes[i],mesa118,states,stateCount,
            selected+i,&result[i].materials);
        if(status) { free(result);return status; }
        if(!result[i].stateCount || result[i].stateCount>UINT32_MAX) {
            free(result);return BEDROCK_INVALID_ARGUMENT;
        }
        for(int j=0;j<5;j++) if(result[i].materials.states[j]>=result[i].stateCount) {
            free(result);return BEDROCK_INVALID_ARGUMENT;
        }
    }
    memcpy(output,result,256*sizeof(*result));memcpy(builders,selected,sizeof(selected));
    free(result);return BEDROCK_OK;
}

int getBedrockSurfaceBiomeNameModel(int release,int biome,const char **name)
{
    if(release!=MCBE_1_18_30 || !name) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(bedrockSurfaceBiomeNames)/sizeof(*bedrockSurfaceBiomeNames);i++)
        if(bedrockSurfaceBiomeNames[i].id==biome) {
            *name=bedrockSurfaceBiomeNames[i].name;return BEDROCK_OK;
        }
    return BEDROCK_UNSUPPORTED;
}

int prepareBedrockSurfaceChunkBiomeAssetsModel(int release,const int biomes[256],int mesa118,
    const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],int builders[256],
    BedrockSurfaceColumnContext output[256])
{
    if(!biomes) return BEDROCK_INVALID_ARGUMENT;
    const char *names[256];
    for(int i=0;i<256;i++) {
        int status=getBedrockSurfaceBiomeNameModel(release,biomes[i],names+i);
        if(status) return status;
    }
    return prepareBedrockSurfaceChunkAssetsModel(release,names,mesa118,states,stateCount,input,builders,output);
}

int selectBedrockSurfaceBiomeVolumeModel(int release,const int *biomeVolume,size_t bufferHeight,
    const int16_t sampleY[256],int output[256])
{
    if(release!=MCBE_1_18_30 || !biomeVolume || !sampleY || !output || !bufferHeight
        || bufferHeight>32768 || (bufferHeight&15)) return BEDROCK_INVALID_ARGUMENT;
    int selected[256];
    for(int i=0;i<256;i++) {
        int y=sampleY[i];
        if(y<0 || (size_t)y>=bufferHeight) y=(int)bufferHeight-1;
        selected[i]=biomeVolume[(size_t)y*256+i];
    }
    memcpy(output,selected,sizeof(selected));return BEDROCK_OK;
}

int getBedrockSurfaceBiomeSampleYModel(int release,const uint16_t heightMap[256],
    int bufferOriginY,int externalMap,int16_t output[256])
{
    if(release!=MCBE_1_18_30 || !heightMap || !output || (externalMap!=0 && externalMap!=1))
        return BEDROCK_INVALID_ARGUMENT;
    int16_t selected[256];
    for(int i=0;i<256;i++) {
        uint16_t v=(uint16_t)(heightMap[i]-(externalMap?(uint16_t)bufferOriginY:0));
        selected[i]=(int16_t)(v<32768?v:(int)v-65536);
    }
    memcpy(output,selected,sizeof(selected));return BEDROCK_OK;
}

int prepareBedrockSurfaceVolumeAssetsModel(int release,const int *biomeVolume,size_t bufferHeight,
    const int16_t sampleY[256],int mesa118,const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],int builders[256],BedrockSurfaceColumnContext output[256],
    int selectedBiomes[256])
{
    if(!selectedBiomes) return BEDROCK_INVALID_ARGUMENT;
    int selected[256];
    int status=selectBedrockSurfaceBiomeVolumeModel(release,biomeVolume,bufferHeight,sampleY,selected);
    if(!status) status=prepareBedrockSurfaceChunkBiomeAssetsModel(release,selected,mesa118,
        states,stateCount,input,builders,output);
    if(status) return status;
    memcpy(selectedBiomes,selected,sizeof(selected));return BEDROCK_OK;
}

int getBedrockTerrainSurfaceFactsModel(int release, int block, BedrockSurfaceBlockFacts *output)
{
    static const BedrockSurfaceBlockFacts facts[]={
        {0x53fd928,3,0,0}, /* stone */
        {0x53feca0,3,0,0}, /* deepslate */
        {0x53fd8b8,0,0,0}, /* air */
        {0x53fd9a8,5,0,1}, /* water */
        {0x53fd9b8,6,0,1}, /* lava */
        {0x53fd9a0,5,0,1}, /* flowing_water */
        {0x53fd9b0,6,0,1}, /* flowing_lava */
        {0x53feae0,3,0,0}, /* copper_ore */
        {0x53fedb0,3,0,0}, /* raw_copper_block */
        {0x53fd928,3,0,0}, /* stone[stone_type=granite] */
        {0x53fed68,3,0,0}, /* deepslate_iron_ore */
        {0x53feda8,3,0,0}, /* raw_iron_block */
        {0x53fedf0,3,0,0}, /* tuff */
    };
    if(release!=MCBE_1_18_30 || !output || block<0
        || (size_t)block>=sizeof(facts)/sizeof(*facts)) return BEDROCK_INVALID_ARGUMENT;
    *output=facts[block];
    return BEDROCK_OK;
}

int getBedrockSurfaceTypeFactsModel(int release, const char *name, int sandVariant,
    BedrockSurfaceBlockFacts *output)
{
    static const char *terrainNames[]={
        "stone","deepslate","air","water","lava","flowing_water","flowing_lava",
        "copper_ore","raw_copper_block",NULL,"deepslate_iron_ore","raw_iron_block","tuff"
    };
    static const struct { const char *name;uint32_t type;int kind; } surfaceTypes[]={
        {"grass",0x53fd970,1}, {"dirt",0x53fd978,1}, {"mycelium",0x53fdd08,1},
        {"snow",0x53fdc08,22}, {"crimson_nylium",0x53fe868,3},
        {"warped_nylium",0x53fe870,3}, {"ice",0x53fdc00,19},
        {"netherrack",0x53fdc58,3}, {"sand",0x53fd9c0,15}, {"gravel",0x53fd9c8,15},
        {"bedrock",0x53fd998,3}, {"sandstone",0x53fda38,3}, {"red_sandstone",0x53fdf58,3},
        {"waterlily",0x53fdd10,9}, {"packed_ice",0x53fdf40,20}, {"end_stone",0x53fdd40,3},
        {"soul_sand",0x53fdc60,15}, {"basalt",0x53fe878,3},
        {"blackstone",0x53fe9c8,3}, {"soul_soil",0x53fe888,15},
        {"hardened_clay",0x53fdf38,3}, {"stained_hardened_clay",0x53fdef0,3}
    };
    if(release!=MCBE_1_18_30 || !name || !*name || !output || sandVariant<0 || sandVariant>1)
        return BEDROCK_INVALID_ARGUMENT;
    if(strncmp(name,"minecraft:",10)==0) name+=10;
    if(!*name || (sandVariant && strcmp(name,"sand"))) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<sizeof(terrainNames)/sizeof(*terrainNames);i++)
        if(terrainNames[i] && strcmp(name,terrainNames[i])==0)
            return getBedrockTerrainSurfaceFactsModel(release,(int)i,output);
    for(size_t i=0;i<sizeof(surfaceTypes)/sizeof(*surfaceTypes);i++)
        if(strcmp(name,surfaceTypes[i].name)==0)
        {
            BedrockSurfaceBlockFacts result={surfaceTypes[i].type,surfaceTypes[i].kind,sandVariant,0};
            *output=result;
            return BEDROCK_OK;
        }
    return BEDROCK_UNSUPPORTED;
}

int getBedrockSurfaceStateFactsModel(int release, const BedrockSurfaceMaterialName *material,
    BedrockSurfaceBlockFacts *output)
{
    if(release!=MCBE_1_18_30 || !material || !material->name || !*material->name
        || !material->statesJson || !*material->statesJson || !output)
        return BEDROCK_INVALID_ARGUMENT;
    const char *name=material->name;
    if(strncmp(name,"minecraft:",10)==0) name+=10;
    if(!*name) return BEDROCK_INVALID_ARGUMENT;
    if(strcmp(material->statesJson,"{}")==0)
        return getBedrockSurfaceTypeFactsModel(release,name,0,output);
    if(strcmp(name,"dirt")==0)
    {
        int variant=strcmp(material->statesJson,"{\"dirt_type\":\"normal\"}")==0?0:
            strcmp(material->statesJson,"{\"dirt_type\":\"coarse\"}")==0?1:-1;
        if(variant>=0)
        {
            BedrockSurfaceBlockFacts result;
            int status=getBedrockSurfaceTypeFactsModel(release,name,0,&result);
            if(status) return status;
            result.variant=variant;*output=result;return BEDROCK_OK;
        }
    }
    if(strcmp(name,"stained_hardened_clay")==0)
    {
        static const char *colors[]={"white","orange","magenta","light_blue","yellow","lime","pink","gray",
            "silver","cyan","purple","blue","brown","green","red","black"};
        const char *json=material->statesJson;
        for(int i=0;i<16;i++)
        {
            size_t length=strlen(colors[i]);
            if(strncmp(json,"{\"color\":\"",10)==0 && strlen(json)==length+12
                && strncmp(json+10,colors[i],length)==0 && strcmp(json+10+length,"\"}")==0)
            {
                BedrockSurfaceBlockFacts result;
                int status=getBedrockSurfaceTypeFactsModel(release,name,0,&result);
                if(status) return status;
                result.variant=i;*output=result;return BEDROCK_OK;
            }
        }
    }
    if(strcmp(name,"sand")==0)
    {
        if(strcmp(material->statesJson,"{\"sand_type\":\"normal\"}")==0)
            return getBedrockSurfaceTypeFactsModel(release,name,0,output);
        if(strcmp(material->statesJson,"{\"sand_type\":\"red\"}")==0)
            return getBedrockSurfaceTypeFactsModel(release,name,1,output);
    }
    if(strcmp(name,"stone")==0 && strcmp(material->statesJson,"{\"stone_type\":\"granite\"}")==0)
        return getBedrockTerrainSurfaceFactsModel(release,BEDROCK_TERRAIN_GRANITE,output);
    return BEDROCK_UNSUPPORTED;
}

int bindBedrockMesaSurfaceStates118Model(int release,const BedrockSurfaceNamedState *states,
    size_t count,BedrockMesaSurfaceStates118 *output)
{
    if(release!=MCBE_1_18_30 || !states || !count || !output
        || count>SIZE_MAX/sizeof(BedrockSurfaceBlockFacts)) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceBlockFacts *facts=malloc(count*sizeof(*facts));
    if(!facts) return BEDROCK_OUT_OF_MEMORY;
    BedrockSurfaceRegistryBindings bindings;
    int status=bindBedrockSurfaceRegistryModel(release,states,count,facts,&bindings);
    BedrockMesaSurfaceStates118 r;
    r.air=r.stone=r.bedrock=r.clay=r.hardClay=r.grass=r.dirtVariant1=UINT32_MAX;
    for(int i=0;i<16;i++) r.colors[i]=UINT32_MAX;
    for(size_t i=0;!status && i<count;i++)
    {
        const char *name=states[i].material.name;
        if(strncmp(name,"minecraft:",10)==0) name+=10;
        uint32_t token=states[i].state;
        if(strcmp(name,"stained_hardened_clay")==0)
        {
            r.colors[facts[token].variant]=token;
            if(strcmp(states[i].material.statesJson,"{}")==0) r.clay=token;
        }
        if(strcmp(name,"dirt")==0 && facts[token].variant==1) r.dirtVariant1=token;
        if(strcmp(states[i].material.statesJson,"{}")) continue;
        if(strcmp(name,"air")==0) r.air=token;
        if(strcmp(name,"stone")==0) r.stone=token;
        if(strcmp(name,"bedrock")==0) r.bedrock=token;
        if(strcmp(name,"hardened_clay")==0) r.hardClay=token;
        if(strcmp(name,"grass")==0) r.grass=token;
    }
    if(!status)
    {
        if(r.air==UINT32_MAX || r.stone==UINT32_MAX || r.bedrock==UINT32_MAX
            || r.clay==UINT32_MAX || r.hardClay==UINT32_MAX || r.grass==UINT32_MAX
            || r.dirtVariant1==UINT32_MAX) status=BEDROCK_UNSUPPORTED;
        for(int i=0;i<16;i++) if(r.colors[i]==UINT32_MAX) status=BEDROCK_UNSUPPORTED;
    }
    free(facts);
    if(!status) *output=r;
    return status;
}

int bindBedrockSurfaceRegistryModel(int release, const BedrockSurfaceNamedState *states,
    size_t count, BedrockSurfaceBlockFacts *facts, BedrockSurfaceRegistryBindings *bindings)
{
    if(release!=MCBE_1_18_30 || !states || !count || count>UINT32_MAX
        || count>SIZE_MAX/sizeof(*facts) || !facts || !bindings)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceBlockFacts *generated=malloc(count*sizeof(*generated));
    uint8_t *seen=calloc(count,1);
    if(!generated || !seen) { free(generated);free(seen);return BEDROCK_OUT_OF_MEMORY; }
    BedrockSurfaceRegistryBindings result;
    for(int j=0;j<7;j++) result.globals[j]=UINT32_MAX;
    result.floorState=UINT32_MAX;
    const char *globalNames[]={"air","water","ice","sandstone","red_sandstone","sand","gravel"};
    int status=BEDROCK_OK;
    for(size_t i=0;i<count;i++)
    {
        uint32_t token=states[i].state;
        if(token>=count || seen[token]) { status=BEDROCK_INVALID_ARGUMENT;break; }
        status=getBedrockSurfaceStateFactsModel(release,&states[i].material,generated+token);
        if(status) break;
        seen[token]=1;
        const char *name=states[i].material.name;
        if(strncmp(name,"minecraft:",10)==0) name+=10;
        for(size_t j=0;j<i;j++)
        {
            const char *other=states[j].material.name;
            if(strncmp(other,"minecraft:",10)==0) other+=10;
            if(strcmp(name,other)) continue;
            if(strcmp(states[i].material.statesJson,states[j].material.statesJson)==0
                || ((strcmp(name,"sand")==0 || strcmp(name,"dirt")==0 || strcmp(name,"stained_hardened_clay")==0)
                    && generated[token].variant==generated[states[j].state].variant))
            { status=BEDROCK_INVALID_ARGUMENT;break; }
        }
        if(status) break;
        if(strcmp(states[i].material.statesJson,"{}")) continue;
        for(int j=0;j<7;j++) if(strcmp(name,globalNames[j])==0) result.globals[j]=token;
        if(strcmp(name,"bedrock")==0) result.floorState=token;
    }
    if(!status)
    {
        if(result.floorState==UINT32_MAX) status=BEDROCK_UNSUPPORTED;
        for(int j=0;j<7;j++) if(result.globals[j]==UINT32_MAX) status=BEDROCK_UNSUPPORTED;
    }
    if(!status) { memcpy(facts,generated,count*sizeof(*facts));*bindings=result; }
    free(generated);free(seen);
    return status;
}

static int steepColumnHeight(int release,const BedrockSurfaceColumnContext *c,
    const uint32_t *blocks,size_t height,const uint16_t *map,size_t mapCount,int16_t origin,
    int x,int z,int *output)
{
    int start;
    int status=getBedrockSurfaceScanStartModel(release,height,map,mapCount,origin,x,z,&start);
    if(status) return status;
    size_t offset=(size_t)(x*16+z)*height;
    for(int y=start;y>0;y--)
    {
        uint32_t state=blocks[offset+y];
        if(state>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
        if(c->facts[state].type!=UINT32_C(0x53fd8b8)) { *output=y;return BEDROCK_OK; }
    }
    *output=0;return BEDROCK_OK;
}

int selectBedrockSteepSurfaceOverrideModel(int release,const BedrockSurfaceColumnContext *c,
    const BedrockSurfaceSlopeDirections *directions,const uint32_t *blocks,size_t height,
    const uint16_t *heightMap,size_t heightCount,int16_t origin,int x,int z,
    uint32_t materialState,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !c || !c->facts || !c->stateCount || !directions || !blocks || !output
        || !height || height>32768 || x < -30000000 || x>30000000 || z < -30000000 || z>30000000
        || (unsigned)directions->north>1 || (unsigned)directions->south>1
        || (unsigned)directions->west>1 || (unsigned)directions->east>1
        || (materialState!=UINT32_MAX && materialState>=c->stateCount)) return BEDROCK_INVALID_ARGUMENT;
    uint32_t result=UINT32_MAX;
    int lx=(int)((unsigned)x&15),lz=(int)((unsigned)z&15),a,b,status;
    if(materialState!=UINT32_MAX && (directions->north || directions->south))
    {
        status=steepColumnHeight(release,c,blocks,height,heightMap,heightCount,origin,lx,lz>0?lz-1:0,&a);
        if(status) return status;
        status=steepColumnHeight(release,c,blocks,height,heightMap,heightCount,origin,lx,lz<15?lz+1:15,&b);
        if(status) return status;
        if((directions->north && b-a>3) || (directions->south && a-b>3)) result=materialState;
    }
    if(materialState!=UINT32_MAX && result==UINT32_MAX && (directions->west || directions->east))
    {
        status=steepColumnHeight(release,c,blocks,height,heightMap,heightCount,origin,lx>0?lx-1:0,lz,&a);
        if(status) return status;
        status=steepColumnHeight(release,c,blocks,height,heightMap,heightCount,origin,lx<15?lx+1:15,lz,&b);
        if(status) return status;
        if((directions->west && b-a>3) || (directions->east && a-b>3)) result=materialState;
    }
    *output=result;return BEDROCK_OK;
}

// Volatile stores retain the native SSE operation boundaries under contraction.
static float add(float a, float b) { volatile float r = a + b; return r; }
static float sub(float a, float b) { volatile float r = a - b; return r; }
static float mul(float a, float b) { volatile float r = a * b; return r; }

int sampleBedrockBiomeLatticeOffsetModel(int release,uint32_t providerSeed,
    int32_t cellX,int32_t cellY,int32_t cellZ,float output[3])
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    uint32_t x=(uint32_t)cellX*UINT32_C(0x2fc20f);
    uint64_t sx=x&UINT32_C(0x80000000)?UINT64_C(0xffffffff00000000)|x:x;
    uint64_t z=(uint64_t)(int64_t)cellZ*UINT64_C(0x6ebfff5);
    uint64_t y=(uint64_t)(int64_t)cellY;
    uint64_t h=sx^z^y;
    h=(h*UINT64_C(0x285b825)+11)*h;
    h=(h>>16)|((h>>63)?UINT64_C(0xffff000000000000):0);
    uint64_t state=(h^providerSeed^UINT64_C(0x5deece66d))&UINT64_C(0xffffffffffff);
    float result[3];
    for(int i=0;i<3;i++) {
        state=(state*UINT64_C(0x5deece66d)+11)&UINT64_C(0xffffffffffff);
        result[i]=sub(mul((float)(state>>24),5.364417887676609e-08f),.45f);
    }
    memcpy(output,result,sizeof(result));return BEDROCK_OK;
}

int selectBedrockBiomeLatticeCornerModel(int release,int32_t x,int32_t y,int32_t z,
    const float offsets[8][3],int *corner)
{
    if(release!=MCBE_1_18_30 || !offsets || !corner) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<8;i++) for(int j=0;j<3;j++)
        if(!isfinite(offsets[i][j]) || fabsf(offsets[i][j])>.5f) return BEDROCK_INVALID_ARGUMENT;
    float px=mul((float)((uint32_t)x&7),.125f);
    float py=mul((float)((uint32_t)y&7),.125f);
    float pz=mul((float)((uint32_t)z&7),.125f);
    float best=FLT_MAX;int chosen=0;
    for(int i=0;i<8;i++) {
        float dx=add((i&4)?sub(px,1):px,offsets[i][0]);
        float dy=add((i&2)?sub(py,1):py,offsets[i][1]);
        float dz=add((i&1)?sub(pz,1):pz,offsets[i][2]);
        float distance=add(add(mul(dy,dy),mul(dx,dx)),mul(dz,dz));
        if(distance<best) { best=distance;chosen=i; }
    }
    *corner=chosen;return BEDROCK_OK;
}

int selectBedrockSeededBiomeLatticeModel(int release,uint32_t providerSeed,
    int32_t x,int32_t y,int32_t z,int32_t cell[3])
{
    if(release!=MCBE_1_18_30 || !cell) return BEDROCK_INVALID_ARGUMENT;
    int32_t xyz[]={x,y,z},base[3];float offsets[8][3];
    for(int j=0;j<3;j++) {
        int64_t v=xyz[j];base[j]=(int32_t)((v-(v<0?7:0))/8);
    }
    for(int i=0;i<8;i++) {
        int status=sampleBedrockBiomeLatticeOffsetModel(release,providerSeed,
            base[0]+((i>>2)&1),base[1]+((i>>1)&1),base[2]+(i&1),offsets[i]);
        if(status) return status;
    }
    int corner;int status=selectBedrockBiomeLatticeCornerModel(release,x,y,z,offsets,&corner);
    if(status) return status;
    int32_t result[]={base[0]+((corner>>2)&1),base[1]+((corner>>1)&1),base[2]+(corner&1)};
    memcpy(cell,result,sizeof(result));return BEDROCK_OK;
}

int getBedrockSurfaceProviderBiomeModel(const BedrockGenerator *g,uint32_t providerSeed,
    int blockX,int blockY,int blockZ,int *biome)
{
    if(!g || !biome) return BEDROCK_INVALID_ARGUMENT;
    int32_t cell[3];int result;
    int status=selectBedrockSeededBiomeLatticeModel(MCBE_1_18_30,providerSeed,
        blockX,blockY,blockZ,cell);
    if(status) return status;
    int64_t x=(int64_t)cell[0]*8,y=(int64_t)cell[1]*8,z=(int64_t)cell[2]*8;
    if(x<INT32_MIN || x>INT32_MAX || y<INT32_MIN || y>INT32_MAX || z<INT32_MIN || z>INT32_MAX)
        return BEDROCK_INVALID_ARGUMENT;
    status=getBedrockNativeBiomeModel(g,(int)x,(int)y,(int)z,&result);
    if(status) return status;
    *biome=result;return BEDROCK_OK;
}

static int buildSurfaceBiomeLattice(const BedrockGenerator *g,int originX,int originY,int originZ,
    size_t height,int **output)
{
    if(!g || !output || !height || height>32768 || (height&15)
        || originX%16 || originY%8 || originZ%16 || originX>INT32_MAX-15 || originZ>INT32_MAX-15
        || (int64_t)originY+(int64_t)height-1>INT32_MAX)
        return BEDROCK_INVALID_ARGUMENT;
    size_t levels=height/8+2;
    int *lattice=malloc(16*levels*sizeof(*lattice));
    if(!lattice) return BEDROCK_OUT_OF_MEMORY;
    int64_t baseX=(int64_t)originX/8-1,baseY=(int64_t)originY/8-1,baseZ=(int64_t)originZ/8-1;
    for(int x=0;x<4;x++) for(int z=0;z<4;z++) {
        uint32_t cached=UINT32_MAX;
        for(size_t y=0;y<levels;y++) {
            int64_t bx=(baseX+x)*8,by=(baseY+(int64_t)y)*8,bz=(baseZ+z)*8;
            if(bx<INT32_MIN || bx>INT32_MAX || by<INT32_MIN || by>INT32_MAX || bz<INT32_MIN || bz>INT32_MAX) {
                free(lattice);return BEDROCK_INVALID_ARGUMENT;
            }
            int status=getBedrockNativeBiomeCachedModel(g,(int)bx,(int)by,(int)bz,&cached,
                &lattice[((size_t)x*4+z)*levels+y]);
            if(status) { free(lattice);return status; }
        }
    }
    *output=lattice;return BEDROCK_OK;
}

int sampleBedrockSurfaceProviderBiomesModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,const int16_t sampleY[256],int output[256])
{
    if(!sampleY || !output) return BEDROCK_INVALID_ARGUMENT;
    int *lattice;int status=buildSurfaceBiomeLattice(g,originX,originY,originZ,height,&lattice);
    if(status) return status;
    size_t levels=height/8+2;
    int64_t baseX=(int64_t)originX/8-1,baseY=(int64_t)originY/8-1,baseZ=(int64_t)originZ/8-1;
    int selected[256];
    for(int z=0;z<16;z++) for(int x=0;x<16;x++) {
        int i=z*16+x,y=sampleY[i];
        if(y<0 || (size_t)y>=height) y=(int)height-1;
        int32_t cell[3];
        status=selectBedrockSeededBiomeLatticeModel(MCBE_1_18_30,providerSeed,
            originX+x,originY+y,originZ+z,cell);
        if(status) { free(lattice);return status; }
        int64_t lx=(int64_t)cell[0]-baseX,ly=(int64_t)cell[1]-baseY,lz=(int64_t)cell[2]-baseZ;
        if(lx<0 || lx>=4 || lz<0 || lz>=4 || ly<0 || (uint64_t)ly>=levels) {
            free(lattice);return BEDROCK_INVALID_ARGUMENT;
        }
        selected[i]=lattice[((size_t)lx*4+(size_t)lz)*levels+(size_t)ly];
    }
    memcpy(output,selected,sizeof(selected));free(lattice);return BEDROCK_OK;
}

int genBedrockSurfaceProviderVolumeModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,int *output,size_t outputCount)
{
    if(!output || !height || height>32768 || outputCount<256*height)
        return BEDROCK_INVALID_ARGUMENT;
    int *lattice;int status=buildSurfaceBiomeLattice(g,originX,originY,originZ,height,&lattice);
    if(status) return status;
    size_t levels=height/8+2,count=height*256;
    int *result=malloc(count*sizeof(*result));
    float (*jitter)[3]=malloc(16*levels*sizeof(*jitter));
    if(!result || !jitter) { free(jitter);free(result);free(lattice);return BEDROCK_OUT_OF_MEMORY; }
    int64_t bx=(int64_t)originX/8-1,by=(int64_t)originY/8-1,bz=(int64_t)originZ/8-1;
    for(int x=0;x<4;x++) for(int z=0;z<4;z++) for(size_t y=0;y<levels;y++) {
        size_t i=((size_t)x*4+z)*levels+y;
        status=sampleBedrockBiomeLatticeOffsetModel(MCBE_1_18_30,providerSeed,
            (int32_t)(bx+x),(int32_t)(by+(int64_t)y),(int32_t)(bz+z),jitter[i]);
        if(status) { free(jitter);free(result);free(lattice);return status; }
    }
    for(int cx=0;cx<2;cx++) for(int cz=0;cz<2;cz++) for(size_t cy=0;cy<height/8;cy++) {
        int values[8],uniform=1;float offsets[8][3];
        for(int corner=0;corner<8;corner++) {
            size_t i=((size_t)(cx+1+((corner>>2)&1))*4+(size_t)(cz+1+(corner&1)))*levels
                +cy+1+((corner>>1)&1);
            values[corner]=lattice[i];memcpy(offsets[corner],jitter[i],sizeof(offsets[corner]));
            if(corner && values[corner]!=values[0]) uniform=0;
        }
        for(int y=0;y<8;y++) for(int z=0;z<8;z++) for(int x=0;x<8;x++) {
            int corner=0;
            if(!uniform) {
                status=selectBedrockBiomeLatticeCornerModel(MCBE_1_18_30,originX+cx*8+x,
                    originY+(int)(cy*8)+y,originZ+cz*8+z,offsets,&corner);
                if(status) { free(jitter);free(result);free(lattice);return status; }
            }
            result[(cy*8+y)*256+(cz*8+z)*16+cx*8+x]=values[corner];
        }
    }
    memcpy(output,result,count*sizeof(*result));free(jitter);free(result);free(lattice);return BEDROCK_OK;
}

int sampleBedrockSeededSurfaceProviderBiomesModel(const BedrockGenerator *g,
    int originX,int originY,int originZ,size_t height,const int16_t sampleY[256],int output[256])
{
    if(!g) return BEDROCK_INVALID_ARGUMENT;
    return sampleBedrockSurfaceProviderBiomesModel(g,(uint32_t)g->seed,
        originX,originY,originZ,height,sampleY,output);
}

int prepareBedrockSurfaceProviderAssetsModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,const int16_t sampleY[256],int mesa118,
    const BedrockSurfaceNamedState *states,size_t stateCount,const BedrockSurfaceColumnContext input[256],
    int builders[256],BedrockSurfaceColumnContext output[256],int selectedBiomes[256])
{
    if(!selectedBiomes) return BEDROCK_INVALID_ARGUMENT;
    int selected[256];
    int status=sampleBedrockSurfaceProviderBiomesModel(g,providerSeed,originX,originY,originZ,height,sampleY,selected);
    if(!status) status=prepareBedrockSurfaceChunkBiomeAssetsModel(MCBE_1_18_30,selected,mesa118,
        states,stateCount,input,builders,output);
    if(status) return status;
    memcpy(selectedBiomes,selected,sizeof(selected));return BEDROCK_OK;
}

int prepareBedrockTerrainSurfaceProviderModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,const uint32_t *blocks,uint32_t airState,
    int mesa118,const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],uint16_t heightMap[256],int selectedBiomes[256],
    int builders[256],BedrockSurfaceColumnContext output[256])
{
    if(!g || !blocks || !input || !heightMap || !selectedBiomes || !builders || !output
        || originY<INT16_MIN || originY>INT16_MAX || originX>INT32_MAX-15 || originZ>INT32_MAX-15)
        return BEDROCK_INVALID_ARGUMENT;
    uint16_t map[256];int16_t sampleY[256];int biomes[256],chosen[256];
    BedrockSurfaceColumnContext *contexts=malloc(256*sizeof(*contexts));
    BedrockSurfaceColumnContext *prepared=malloc(256*sizeof(*prepared));
    if(!contexts || !prepared) { free(contexts);free(prepared);return BEDROCK_OUT_OF_MEMORY; }
    memcpy(contexts,input,256*sizeof(*contexts));
    int status=buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,blocks,height,(int16_t)originY,airState,map);
    if(!status) status=getBedrockSurfaceBiomeSampleYModel(MCBE_1_18_30,map,originY,1,sampleY);
    for(int z=0;z<16 && !status;z++) for(int x=0;x<16 && !status;x++)
        status=getBedrockSurfaceScanStartModel(MCBE_1_18_30,height,map,256,(int16_t)originY,
            originX+x,originZ+z,&contexts[z*16+x].startY);
    if(!status) status=prepareBedrockSurfaceProviderAssetsModel(g,providerSeed,originX,originY,originZ,
        height,sampleY,mesa118,states,stateCount,contexts,chosen,prepared,biomes);
    if(!status) {
        memcpy(heightMap,map,sizeof(map));memcpy(selectedBiomes,biomes,sizeof(biomes));
        memcpy(builders,chosen,sizeof(chosen));memcpy(output,prepared,256*sizeof(*prepared));
    }
    free(prepared);free(contexts);return status;
}
static float divide(float a, float b) { volatile float r = a / b; return r; }
static int surfaceSub(int a, int b)
{
    uint32_t value=(uint32_t)a-(uint32_t)b;
    return value<=INT32_MAX ? (int)value : -1-(int)(UINT32_MAX-value);
}

static void initSurfaceNoiseRecord(BedrockRandom *rng,float offsets[3],uint8_t permutation[512],int reverse)
{
    for(int draw=0;draw<3;draw++) offsets[reverse?2-draw:draw]=mul(bedrockNextFloat(rng),256);
    for(int i=0;i<256;i++) permutation[i]=(uint8_t)i;
    for(int i=0;i<256;i++)
    {
        int j=i+bedrockNextInt(rng,256-i);
        uint8_t saved=permutation[i];
        permutation[i]=permutation[j];permutation[j]=saved;
        permutation[i+256]=permutation[i];
    }
}

int initBedrockSurfaceAdjustmentNoiseModel(int release,uint32_t seed,BedrockSurfaceAdjustmentNoise *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceAdjustmentNoise result;BedrockRandom rng;bedrockSetSeed(&rng,seed);
    bedrockSkip(&rng,20202);
    for(int i=0;i<3;i++) initSurfaceNoiseRecord(&rng,result.offsets[i],result.permutation[i],1);
    result.amplitude=divide(1,7);
    *output=result;return BEDROCK_OK;
}

int initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel(int release,uint64_t generatorSeed,
    BedrockSurfaceAdjustmentNoise *output)
{
    return initBedrockSurfaceAdjustmentNoiseModel(release,(uint32_t)generatorSeed,output);
}

int initBedrockLegacyMesaSurfaceModel(int release,uint32_t seed,BedrockLegacyMesaSurface *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockLegacyMesaSurface result;BedrockRandom rng;bedrockSetSeed(&rng,seed);
    for(int i=0;i<5;i++) initSurfaceNoiseRecord(&rng,result.offsets[i],result.permutation[i],1);
    bedrockSetSeed(&rng,seed);
    initSurfaceNoiseRecord(&rng,result.offsets[5],result.permutation[5],1);
    int status=generateBedrockLegacyMesaBandsModel(release,&rng,result.bands);
    if(!status) *output=result;
    return status;
}

int initBedrockNetherSurfaceNoiseModel(int release,uint32_t seed,BedrockNetherSurfaceNoise *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom rng;bedrockSetSeed(&rng,seed);
    /* Native discarded records always consume3 floats and256 bounded draws,
     * including the final bound1. MT modulo bounds do not reject any words. */
    bedrockSkip(&rng,40*259);
    BedrockNetherSurfaceNoise result;
    for(int record=0;record<4;record++)
        initSurfaceNoiseRecord(&rng,result.offsets[record],result.permutation[record],0);
    *output=result;
    return BEDROCK_OK;
}

int initBedrockCappedSurfaceNoiseModel(int release,uint32_t seed,BedrockCappedSurfaceNoise *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom rng;bedrockSetSeed(&rng,seed);
    BedrockCappedSurfaceNoise result;
    initSurfaceNoiseRecord(&rng,result.offset,result.permutation,0);
    *output=result;
    return BEDROCK_OK;
}

int initBedrockFrozenSurfaceNoiseModel(int release,uint32_t seed,BedrockFrozenSurfaceNoise *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockFrozenSurfaceNoise result;
    BedrockRandom rng;bedrockSetSeed(&rng,seed);
    for(int record=0;record<5;record++)
        initSurfaceNoiseRecord(&rng,result.offsets[record],result.permutation[record],1);
    *output=result;
    return BEDROCK_OK;
}

int initBedrockBiomeTemperatureNoiseModel(int release, BedrockBiomeTemperatureNoise *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockBiomeTemperatureNoise result;
    const uint32_t seeds[]={1234,3456,2345};
    const int counts[]={1,3,1};
    int record=0;
    for(int group=0;group<3;group++)
    {
        BedrockRandom rng;bedrockSetSeed(&rng,seeds[group]);
        for(int octave=0;octave<counts[group];octave++,record++)
            initSurfaceNoiseRecord(&rng,result.offsets[record],result.permutation[record],1);
    }
    *output=result;
    return BEDROCK_OK;
}

static float temperatureSimplexCorner(float x,float z,int gradient)
{
    static const int gradients[12][2]={{1,1},{-1,1},{1,-1},{-1,-1},
        {1,0},{-1,0},{1,0},{-1,0},{0,1},{0,-1},{0,1},{0,-1}};
    float t=sub(sub(.5f,mul(x,x)),mul(z,z));
    if(t<0) return 0;
    float cube=mul(mul(t,t),t);
    float dot=add(mul(z,(float)gradients[gradient][1]),mul(x,(float)gradients[gradient][0]));
    return mul(mul(dot,t),cube);
}

static float sampleSurfaceSimplex(const uint8_t permutation[][512],int count,float x,float z)
{
    const float g=.21132487058639526f,f=.3660253882408142f;
    float result=0,frequency=1;
    for(int octave=0;octave<count;octave++)
    {
        const uint8_t *p=permutation[octave];
        float a=mul(frequency,x),b=mul(frequency,z),skew=mul(add(b,a),f);
        float si=add(skew,a),sj=add(skew,b);
        /* Native fastfloor decrements exact nonpositive integers too. The
         * coordinate bound above keeps conversions and i+j inside int32. */
        int i=(int)si-(si<=0),j=(int)sj-(sj<=0);
        float unskew=mul((float)(i+j),g);
        a=sub(a,sub((float)i,unskew));b=sub(b,sub((float)j,unskew));
        int i1=a>b,j1=!i1,ii=(int)((unsigned)i&255),jj=(int)((unsigned)j&255);
        float a1=add(sub(a,(float)i1),g),b1=add(sub(b,(float)j1),g);
        float a2=sub(add(mul(g,2),a),1),b2=sub(add(mul(g,2),b),1);
        float c0=temperatureSimplexCorner(a,b,p[ii+p[jj]]%12);
        float c1=temperatureSimplexCorner(a1,b1,p[ii+i1+p[jj+j1]]%12);
        float c2=temperatureSimplexCorner(a2,b2,p[ii+1+p[jj+1]]%12);
        float value=divide(add(add(mul(c1,70),mul(c0,70)),mul(c2,70)),frequency);
        frequency=mul(frequency,.5f);result=add(result,value);
    }
    return result;
}

int sampleBedrockLegacyMesaNoiseModel(int release,const BedrockLegacyMesaSurface *surface,
    int group,float x,float z,float *output)
{
    if(release!=MCBE_1_18_30 || !surface || !output || group<0 || group>2
        || !isfinite(x) || !isfinite(z) || fabsf(x)>30000000 || fabsf(z)>30000000)
        return BEDROCK_INVALID_ARGUMENT;
    int start=group==0?0:group==1?4:5;
    *output=sampleSurfaceSimplex(surface->permutation+start,group==0?4:1,x,z);
    return BEDROCK_OK;
}

int sampleBedrockBiomeTemperatureNoiseModel(int release,const BedrockBiomeTemperatureNoise *noise,
    int group,float x,float z,float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !output || group<0 || group>2
        || !isfinite(x) || !isfinite(z) || fabsf(x)>30000000 || fabsf(z)>30000000)
        return BEDROCK_INVALID_ARGUMENT;
    const int starts[]={0,1,4},counts[]={1,3,1};
    *output=sampleSurfaceSimplex(noise->permutation+starts[group],counts[group],x,z);
    return BEDROCK_OK;
}

int sampleBedrockFrozenSurfaceNoiseModel(int release,const BedrockFrozenSurfaceNoise *noise,
    int group,float x,float z,float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !output || group<0 || group>1
        || !isfinite(x) || !isfinite(z) || fabsf(x)>30000000 || fabsf(z)>30000000)
        return BEDROCK_INVALID_ARGUMENT;
    *output=sampleSurfaceSimplex(noise->permutation+(group?4:0),group?1:4,x,z);
    return BEDROCK_OK;
}

int getBedrockSurfaceTemperatureModel(int release, const BedrockSurfaceTemperatureInput *input,
    BedrockSurfaceTemperatureResult *output)
{
    if(release!=MCBE_1_18_30 || !input || !output || !isfinite(input->baseTemperature)
        || !isfinite(input->altitudeNoise) || fabsf(input->altitudeNoise)>32768
        || (input->useFrozenModifier!=0 && input->useFrozenModifier!=1)) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++) if(!isfinite(input->frozenNoise[i]) || fabsf(input->frozenNoise[i])>32768)
        return BEDROCK_INVALID_ARGUMENT;
    float temperature=input->baseTemperature;
    if(input->useFrozenModifier && add(input->frozenNoise[0],input->frozenNoise[1])<.30000001192092896f
        && input->frozenNoise[2]<.800000011920929f) temperature=.20000000298023224f;
    uint16_t bits=(uint16_t)((uint16_t)input->seaLevel+1);
    int threshold=bits<32768?bits:(int)bits-65536;
    if(input->positionY>threshold)
    {
        float delta=sub(add(mul(input->altitudeNoise,4),(float)input->positionY),(float)threshold);
        temperature=sub(temperature,mul(delta,.0016666668234393f));
    }
    BedrockSurfaceTemperatureResult result={temperature,temperature<.15000000596046448f};
    *output=result;
    return BEDROCK_OK;
}

int sampleBedrockBiomeTemperatureModel(int release, const BedrockBiomeTemperatureNoise *noise,
    const BedrockBiomeTemperatureInput *input, BedrockSurfaceTemperatureResult *output)
{
    if(release!=MCBE_1_18_30 || !noise || !input || !output
        || !isfinite(input->baseTemperature)
        || (input->useFrozenModifier!=0 && input->useFrozenModifier!=1)
        || input->positionX < -30000000 || input->positionX>30000000
        || input->positionZ < -30000000 || input->positionZ>30000000)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceTemperatureInput sampled={0};
    sampled.baseTemperature=input->baseTemperature;
    sampled.useFrozenModifier=input->useFrozenModifier;
    sampled.positionY=input->positionY;sampled.seaLevel=input->seaLevel;
    float x=(float)input->positionX,z=(float)input->positionZ;
    if(input->useFrozenModifier)
    {
        sampleBedrockBiomeTemperatureNoiseModel(release,noise,1,mul(x,.05f),mul(z,.05f),sampled.frozenNoise);
        sampleBedrockBiomeTemperatureNoiseModel(release,noise,2,mul(x,.2f),mul(z,.2f),sampled.frozenNoise+1);
        if(add(sampled.frozenNoise[0],sampled.frozenNoise[1])<.3f)
            sampleBedrockBiomeTemperatureNoiseModel(release,noise,2,mul(x,.09f),mul(z,.09f),sampled.frozenNoise+2);
    }
    uint16_t thresholdBits=(uint16_t)((uint16_t)input->seaLevel+1);
    int threshold=thresholdBits<32768 ? thresholdBits : (int)thresholdBits-65536;
    if(input->positionY>threshold)
        sampleBedrockBiomeTemperatureNoiseModel(release,noise,0,mul(x,.125f),mul(z,.125f),&sampled.altitudeNoise);
    return getBedrockSurfaceTemperatureModel(release,&sampled,output);
}

int sampleBedrockVanillaBiomeTemperatureModel(int release,const BedrockBiomeTemperatureNoise *noise,
    const char *biome,int x,int y,int z,int16_t seaLevel,BedrockSurfaceTemperatureResult *output)
{
    if(!noise || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockBiomeTemperatureParameters parameters;
    int status=getBedrockBiomeTemperatureParametersModel(release,biome,&parameters);
    if(status) return status;
    BedrockBiomeTemperatureInput input={parameters.baseTemperature,parameters.useFrozenModifier,x,y,z,seaLevel};
    return sampleBedrockBiomeTemperatureModel(release,noise,&input,output);
}

int configureBedrockSurfaceColumnTemperatureModel(int release,const BedrockBiomeTemperatureNoise *noise,
    const char *biome,int x,int z,int chunkOriginY,int16_t minimumY,int16_t worldSeaLevel,
    BedrockSurfaceColumnContext *context)
{
    if(!context) return BEDROCK_INVALID_ARGUMENT;
    uint16_t seaBits=(uint16_t)((uint16_t)worldSeaLevel-(uint16_t)minimumY);
    int16_t relativeSea=(int16_t)(seaBits<32768 ? (int)seaBits : (int)seaBits-65536);
    BedrockSurfaceTemperatureResult result;
    int status=sampleBedrockVanillaBiomeTemperatureModel(release,noise,biome,x,
        surfaceSub(chunkOriginY,minimumY),z,relativeSea,&result);
    if(status) return status;
    context->seaLevel=relativeSea;context->cold=result.cold;
    return BEDROCK_OK;
}

int configureBedrockSurfaceChunkTemperatureModel(int release,const BedrockBiomeTemperatureNoise *noise,
    const int biomeIds[256],int originX,int originZ,int chunkOriginY,int16_t minimumY,int16_t worldSeaLevel,
    const BedrockSurfaceColumnContext input[256],BedrockSurfaceColumnContext output[256])
{
    if(release!=MCBE_1_18_30 || !noise || !biomeIds || !input || !output
        || originX%16 || originZ%16 || originX < -30000000 || originX>29999985
        || originZ < -30000000 || originZ>29999985) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *result=malloc(256*sizeof(*result));
    if(!result) return BEDROCK_OUT_OF_MEMORY;
    memcpy(result,input,256*sizeof(*result));
    for(int z=0;z<16;z++) for(int x=0;x<16;x++) {
        int i=z*16+x;const char *name;
        int status=getBedrockSurfaceBiomeNameModel(release,biomeIds[i],&name);
        if(!status) status=configureBedrockSurfaceColumnTemperatureModel(release,noise,name,originX+x,originZ+z,
            chunkOriginY,minimumY,worldSeaLevel,result+i);
        if(status) { free(result);return status; }
    }
    memcpy(output,result,256*sizeof(*result));free(result);return BEDROCK_OK;
}

int initBedrockSurfaceRandomModel(int release, BedrockRandom *rng, int chunkX, int chunkZ)
{
    if(release!=MCBE_1_18_30 || !rng || chunkX < -1875000 || chunkX>1875000
        || chunkZ < -1875000 || chunkZ>1875000) return BEDROCK_INVALID_ARGUMENT;
    uint32_t seed=(uint32_t)chunkX*UINT32_C(341872712)+(uint32_t)chunkZ*UINT32_C(132899541);
    bedrockSetSeed(rng,seed);
    return BEDROCK_OK;
}

int applyBedrockSwampSurfacePrepassModel(int release,const BedrockSurfaceColumnContext *c,
    const uint32_t *column,size_t height,float noise,uint32_t upperState,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !c || !c->facts || !c->stateCount || !column || !output
        || !height || height>32768 || !isfinite(noise) || fabsf(noise)>32768
        || c->seaLevel < -32768 || c->seaLevel>32767
        || upperState>=c->stateCount || c->globals[1]>=c->stateCount)
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<height;i++) if(column[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    size_t hit=SIZE_MAX;
    if(noise>0) for(size_t y=height;y-->0;)
        if(c->facts[column[y]].materialKind==0) { hit=y;break; }
    int replace=hit!=SIZE_MAX && (int)hit==c->seaLevel-1
        && c->facts[column[hit]].type!=UINT32_C(0x53fd9a8);
    int upper=replace && noise<.11999999731779099f;
    if(upper && hit+1>=height) return BEDROCK_INVALID_ARGUMENT;
    memmove(output,column,height*sizeof(*output));
    if(replace) output[hit]=c->globals[1];
    if(upper) output[hit+1]=upperState;
    return BEDROCK_OK;
}

int applyBedrockFrozenSurfacePrepassModel(int release,const BedrockSurfaceColumnContext *c,
    const uint32_t *column,size_t height,float surfaceNoise,float firstNoise,float secondNoise,
    float temperature,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !c || !c->facts || !c->stateCount || !column || !output || !rng
        || !height || height>32768 || c->seaLevel < -32768 || c->seaLevel>32767
        || floorState>=c->stateCount || packedIceState>=c->stateCount || snowState>=c->stateCount
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768
        || !isfinite(firstNoise) || fabsf(firstNoise)>32768
        || !isfinite(secondNoise) || fabsf(secondNoise)>32768
        || !isfinite(temperature) || fabsf(temperature)>32768) return BEDROCK_INVALID_ARGUMENT;
    for(size_t y=0;y<height;y++) if(column[y]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    float lower=0,upper=0;
    float value=firstNoise<fabsf(surfaceNoise)?firstNoise:fabsf(surfaceNoise);
    if(value>1.7999999523162842f)
    {
        float amplitude=add((float)ceilf(mul(fabsf(secondNoise),40)),14);
        float limit=mul(mul(value,value),.800000011920929f);
        if(amplitude>limit) amplitude=limit;
        if(temperature>.10000000149011612f) amplitude=add(amplitude,-2);
        float base=(float)(c->seaLevel+1);
        lower=sub(sub(base,amplitude),7);upper=add(amplitude,base);
    }
    uint32_t *generated=malloc(height*sizeof(*generated));
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    memcpy(generated,column,height*sizeof(*generated));
    BedrockRandom stream=*rng;
    int snowLimit=bedrockNextInt(&stream,4)+2;
    int snowY=bedrockNextInt(&stream,10)+c->seaLevel+18,snowCount=0;
    for(int y=(int)height-1;y>=0;y--)
    {
        uint32_t state=generated[y];
        const BedrockSurfaceBlockFacts *facts=c->facts+state;
        if(facts->type==UINT32_C(0x53fd998)) break;
        int inside=y<(int)upper && y>(int)lower;
        int replace=0;
        if(facts->materialKind==0 && inside)
            replace=bedrockNextFloat(&stream)>.009999999776482582f;
        if(!replace && facts->materialKind==5 && inside && y<c->seaLevel && lower!=0)
            replace=bedrockNextFloat(&stream)>.15000000596046448f;
        if(replace) state=generated[y]=packedIceState;
        int floor=bedrockNextInt(&stream,5);
        if(y<=floor) generated[y]=floorState;
        else if(c->facts[state].type==UINT32_C(0x53fdf40) && snowCount<=snowLimit && y>snowY)
        {
            generated[y]=snowState;snowCount++;
        }
    }
    memcpy(output,generated,height*sizeof(*generated));*rng=stream;
    free(generated);
    return BEDROCK_OK;
}

typedef struct FrozenSurfaceInput {
    float first,second,temperature;
    uint32_t packedIce,snow;
} FrozenSurfaceInput;
typedef struct SteepSurfaceInput {
    const BedrockSteepSurfaceChunkInput *metadata;
    uint32_t *blocks;
    size_t offset;
    int index,x,z;
} SteepSurfaceInput;

static int seededSurfaceColumn(int release, const BedrockSurfaceColumnContext *context,
    const uint32_t *column, size_t height, float surfaceNoise, uint32_t floorState,
    BedrockRandom *rng, uint32_t *output, BedrockSurfaceColumnRandomResult *result,
    int swamp,float swampNoise,uint32_t upperState,const FrozenSurfaceInput *frozen,const SteepSurfaceInput *steep)
{
    if(release!=MCBE_1_18_30 || !context || !column || !rng || !output || !result
        || !height || height>32768 || floorState>=context->stateCount
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    BedrockSurfaceColumnRandomResult chosen={0};
    chosen.floorDepth=2+(bedrockNextUInt(&stream)&3);
    if(height<(size_t)chosen.floorDepth) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *blocks=malloc(height*sizeof(*blocks));
    uint8_t *draws=malloc(height);
    if(!blocks || !draws) { free(blocks);free(draws);return BEDROCK_OUT_OF_MEMORY; }
    memcpy(blocks,column,height*sizeof(*blocks));
    for(int i=0;i<chosen.floorDepth;i++) blocks[i]=floorState;
    if(swamp)
    {
        int status=applyBedrockSwampSurfacePrepassModel(release,context,blocks,height,swampNoise,upperState,blocks);
        if(status) { free(blocks);free(draws);return status; }
    }
    if(frozen)
    {
        int status=applyBedrockFrozenSurfacePrepassModel(release,context,blocks,height,surfaceNoise,
            frozen->first,frozen->second,frozen->temperature,floorState,frozen->packedIce,frozen->snow,&stream,blocks);
        if(status) { free(blocks);free(draws);return status; }
    }
    BedrockSurfaceColumnContext c=*context;
    if(steep)
    {
        /* Private chunk storage: publish floor/prepass there before querying
         * neighbors, including self at clamped edges. Outer transaction owns it. */
        memcpy(steep->blocks+steep->offset,blocks,height*sizeof(*blocks));
        const BedrockSteepSurfaceChunkInput *m=steep->metadata;
        int status=selectBedrockSteepSurfaceOverrideModel(release,&c,m->directions+steep->index,
            steep->blocks,height,m->heightMap,m->heightCount,m->origin,steep->x,steep->z,
            m->materials[steep->index],&c.steepOverride);
        if(status) { free(blocks);free(draws);return status; }
    }
    float random=mul(bedrockNextFloat(&stream),.25f);
    chosen.thickness=(int)add(add(mul(surfaceNoise,.3333333432674408f),random),3);
    BedrockRandom trial=stream;
    for(size_t i=0;i<height;i++) draws[i]=(uint8_t)bedrockNextInt(&trial,4);
    c.thickness=chosen.thickness;c.bounded4Draws=draws;c.drawCount=height;
    int status=applyBedrockSurfaceColumnModel(release,&c,blocks,height,blocks,&chosen.sandDraws);
    if(!status)
    {
        bedrockSkip(&stream,chosen.sandDraws);
        memcpy(output,blocks,height*sizeof(*blocks));
        *rng=stream;*result=chosen;
    }
    free(blocks);free(draws);
    return status;
}

int applyBedrockSeededSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,uint32_t floorState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    return seededSurfaceColumn(release,context,column,height,surfaceNoise,floorState,rng,output,result,0,0,0,NULL,NULL);
}

int applyBedrockSeededSwampSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,float swampNoise,uint32_t floorState,
    uint32_t upperState,BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    return seededSurfaceColumn(release,context,column,height,surfaceNoise,floorState,rng,output,result,1,swampNoise,upperState,NULL,NULL);
}

int applyBedrockSeededFrozenSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,float firstNoise,float secondNoise,
    float temperature,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    const FrozenSurfaceInput frozen={firstNoise,secondNoise,temperature,packedIceState,snowState};
    return seededSurfaceColumn(release,context,column,height,surfaceNoise,floorState,rng,output,result,0,0,0,&frozen,NULL);
}

int sampleBedrockSwampSurfaceNoiseModel(int release,const BedrockBiomeTemperatureNoise *noise,
    int x,int z,float *output)
{
    if(x < -30000000 || x>30000000 || z < -30000000 || z>30000000) return BEDROCK_INVALID_ARGUMENT;
    return sampleBedrockBiomeTemperatureNoiseModel(release,noise,2,mul((float)x,.25f),mul((float)z,.25f),output);
}

static int sampledFrozenSurfaceColumn(int release,const BedrockFrozenSurfaceNoise *noise,
    const BedrockBiomeTemperatureNoise *fixedNoise,const BedrockBiomeTemperatureParameters *temperature,
    int x,int z,const BedrockSurfaceColumnContext *context,const uint32_t *column,size_t height,
    float surfaceNoise,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result,const SteepSurfaceInput *steep)
{
    if(!noise || !fixedNoise || !temperature || !context || context->seaLevel < -32768
        || context->seaLevel>32767 || x < -30000000 || x>30000000 || z < -30000000 || z>30000000
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768) return BEDROCK_INVALID_ARGUMENT;
    BedrockBiomeTemperatureInput input={temperature->baseTemperature,temperature->useFrozenModifier,
        x,context->seaLevel,z,(int16_t)context->seaLevel};
    BedrockSurfaceTemperatureResult sampled;
    int status=sampleBedrockBiomeTemperatureModel(release,fixedNoise,&input,&sampled);
    if(status) return status;
    float first,second=0;
    status=sampleBedrockFrozenSurfaceNoiseModel(release,noise,0,mul((float)x,.1f),mul((float)z,.1f),&first);
    if(status) return status;
    if(first>1.7999999523162842f && fabsf(surfaceNoise)>1.7999999523162842f)
    {
        status=sampleBedrockFrozenSurfaceNoiseModel(release,noise,1,
            mul((float)x,.9765624403953552f),mul((float)z,.9765624403953552f),&second);
        if(status) return status;
    }
    const FrozenSurfaceInput frozen={first,second,sampled.temperature,packedIceState,snowState};
    return seededSurfaceColumn(release,context,column,height,surfaceNoise,floorState,rng,output,result,0,0,0,&frozen,steep);
}

int applyBedrockSampledFrozenSurfaceColumnModel(int release,const BedrockFrozenSurfaceNoise *noise,
    const BedrockBiomeTemperatureNoise *fixedNoise,const BedrockBiomeTemperatureParameters *temperature,
    int x,int z,const BedrockSurfaceColumnContext *context,const uint32_t *column,size_t height,
    float surfaceNoise,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    return sampledFrozenSurfaceColumn(release,noise,fixedNoise,temperature,x,z,context,column,height,
        surfaceNoise,floorState,packedIceState,snowState,rng,output,result,NULL);
}

int applyBedrockSampledSwampSurfaceColumnModel(int release,const BedrockBiomeTemperatureNoise *noise,
    int x,int z,const BedrockSurfaceColumnContext *context,const uint32_t *column,size_t height,
    float surfaceNoise,uint32_t floorState,uint32_t upperState,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    float sampled;
    int status=sampleBedrockSwampSurfaceNoiseModel(release,noise,x,z,&sampled);
    if(status) return status;
    return applyBedrockSeededSwampSurfaceColumnModel(release,context,column,height,surfaceNoise,
        sampled,floorState,upperState,rng,output,result);
}

int applyBedrockNetherSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockNetherSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,float firstNoise,float secondNoise,BedrockRandom *rng,
    uint32_t *output,int *thickness)
{
    if(release!=MCBE_1_18_30 || !context || !context->facts || !context->stateCount || !states
        || !column || !rng || !output || !thickness || !height || height>32768
        || context->seaLevel < -32768 || context->seaLevel>32767
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768
        || !isfinite(firstNoise) || fabsf(firstNoise)>32768
        || !isfinite(secondNoise) || fabsf(secondNoise)>32768
        || states->netherrack>=context->stateCount || states->air>=context->stateCount
        || states->gravel>=context->stateCount || states->soulSand>=context->stateCount
        || states->lava>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(size_t y=0;y<height;y++) if(column[y]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    int soul=add(mul(bedrockNextFloat(&stream),.2f),firstNoise)>0;
    int gravel=add(mul(bedrockNextFloat(&stream),.2f),secondNoise)>0;
    float random=mul(bedrockNextFloat(&stream),.25f);
    int depth=(int)add(add(mul(surfaceNoise,.3333333432674408f),random),3);
    int remaining=-1,sea=context->seaLevel;
    uint32_t top=states->netherrack,filler=states->netherrack;
    memmove(output,column,height*sizeof(*output));
    for(int y=(int)height-1;y>=0;y--)
    {
        uint32_t type=context->facts[output[y]].type;
        if(type==UINT32_C(0x53fd8b8)) { remaining=-1;continue; }
        if(type!=UINT32_C(0x53fdc58)) continue;
        if(remaining==-1)
        {
            if(depth<=0) { top=states->air;filler=states->netherrack; }
            else if(y>=sea-4 && y<=sea+1)
            {
                top=filler=states->netherrack;
                if(gravel) top=states->gravel;
                if(soul) top=filler=states->soulSand;
            }
            if(y<sea && (context->facts[top].type==UINT32_C(0x53fd8b8)
                || context->facts[top].materialKind==0)) top=states->lava;
            remaining=depth;
            output[y]=y>=sea-1?top:filler;
        }
        else if(remaining>0) { remaining--;output[y]=filler; }
    }
    *rng=stream;*thickness=depth;
    return BEDROCK_OK;
}

int applyBedrockSampledNetherSurfaceColumnModel(int release,const BedrockNetherSurfaceNoise *noise,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockNetherSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,BedrockRandom *rng,
    uint32_t *output,int *thickness)
{
    if(x < -30000000 || x>30000000 || z < -30000000 || z>30000000) return BEDROCK_INVALID_ARGUMENT;
    float first,second;
    int status=sampleBedrockNetherSurfaceNoiseModel(release,noise,(float)x,(float)z,0,&first);
    if(status) return status;
    status=sampleBedrockNetherSurfaceNoiseModel(release,noise,(float)x,109,(float)z,&second);
    if(status) return status;
    return applyBedrockNetherSurfaceColumnModel(release,context,states,column,height,
        surfaceNoise,first,second,rng,output,thickness);
}

static int netherBedrockStage(const BedrockSurfaceColumnContext *context,const uint32_t *column,
    size_t height,uint32_t bedrockState,BedrockRandom *rng,int *floor,int *ceiling,uint32_t **output)
{
    if(!context || !column || !height || height>32768 || bedrockState>=context->stateCount)
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t y=0;y<height;y++) if(column[y]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    int floorDepth=2+(bedrockNextUInt(&stream)&3),ceilingDepth=bedrockNextInt(&stream,5)+1;
    if(height<(size_t)floorDepth || height<(size_t)ceilingDepth) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *generated=malloc(height*sizeof(*generated));
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    memcpy(generated,column,height*sizeof(*generated));
    for(int y=0;y<floorDepth;y++) generated[y]=bedrockState;
    for(size_t y=height-ceilingDepth;y<height;y++) generated[y]=bedrockState;
    *rng=stream;*floor=floorDepth;*ceiling=ceilingDepth;*output=generated;
    return BEDROCK_OK;
}

int applyBedrockSeededNetherSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockNetherSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,float firstNoise,float secondNoise,uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockNetherSurfaceColumnResult *result)
{
    if(release!=MCBE_1_18_30 || !context || !column || !rng || !output || !result
        || !height || height>32768 || bedrockState>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    BedrockNetherSurfaceColumnResult chosen={0};
    uint32_t *generated;
    int status=netherBedrockStage(context,column,height,bedrockState,&stream,&chosen.floorDepth,&chosen.ceilingDepth,&generated);
    if(status) return status;
    status=applyBedrockNetherSurfaceColumnModel(release,context,states,generated,height,
        surfaceNoise,firstNoise,secondNoise,&stream,generated,&chosen.thickness);
    if(!status)
    {
        memcpy(output,generated,height*sizeof(*output));*rng=stream;*result=chosen;
    }
    free(generated);
    return status;
}

int applyBedrockSeededSampledNetherSurfaceColumnModel(int release,const BedrockNetherSurfaceNoise *noise,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockNetherSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockNetherSurfaceColumnResult *result)
{
    if(x < -30000000 || x>30000000 || z < -30000000 || z>30000000) return BEDROCK_INVALID_ARGUMENT;
    float first,second;
    int status=sampleBedrockNetherSurfaceNoiseModel(release,noise,(float)x,(float)z,0,&first);
    if(status) return status;
    status=sampleBedrockNetherSurfaceNoiseModel(release,noise,(float)x,109,(float)z,&second);
    if(status) return status;
    return applyBedrockSeededNetherSurfaceColumnModel(release,context,states,column,height,
        surfaceNoise,first,second,bedrockState,rng,output,result);
}

int applyBedrockNetherSurfaceChunkModel(int release,const BedrockNetherSurfaceNoise *noise,
    int originX,int originZ,const BedrockSurfaceColumnContext contexts[256],
    const BedrockNetherSurfaceStates *states,const uint32_t *blocks,size_t height,
    const float surfaceNoise[256],uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockNetherSurfaceColumnResult results[256])
{
    if(release!=MCBE_1_18_30 || !noise || !contexts || !states || !blocks || !surfaceNoise
        || !rng || !output || !results || !height || height>32768
        || originX < -30000000 || originX>29999985 || originZ < -30000000 || originZ>29999985)
        return BEDROCK_INVALID_ARGUMENT;
    size_t bytes=256*height*sizeof(*blocks);
    uint32_t *generated=malloc(bytes);
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    BedrockRandom stream=*rng;BedrockNetherSurfaceColumnResult chosen[256];
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int i=z*16+x;size_t offset=(size_t)(x*16+z)*height;
        int status=applyBedrockSeededSampledNetherSurfaceColumnModel(release,noise,originX+x,originZ+z,
            contexts+i,states,blocks+offset,height,surfaceNoise[i],bedrockState,&stream,generated+offset,chosen+i);
        if(status) { free(generated);return status; }
    }
    memcpy(output,generated,bytes);memcpy(results,chosen,sizeof(chosen));*rng=stream;
    free(generated);
    return BEDROCK_OK;
}

static int netherDefaultSurfaceColumn(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockCappedSurfaceColumnResult *result)
{
    if(!context || !rng || !output || !result || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;BedrockCappedSurfaceColumnResult chosen={0};uint32_t *blocks;
    int status=netherBedrockStage(context,column,height,bedrockState,&stream,
        &chosen.floorDepth,&chosen.ceilingDepth,&blocks);
    if(status) return status;
    uint8_t *draws=malloc(height);
    if(!draws) { free(blocks);return BEDROCK_OUT_OF_MEMORY; }
    float random=mul(bedrockNextFloat(&stream),.25f);
    chosen.floorThickness=(int)add(add(mul(surfaceNoise,.3333333432674408f),random),3);
    BedrockRandom trial=stream;
    for(size_t i=0;i<height;i++) draws[i]=(uint8_t)bedrockNextInt(&trial,4);
    BedrockSurfaceColumnContext c=*context;size_t used=0;
    c.thickness=chosen.floorThickness;c.bounded4Draws=draws;c.drawCount=height;
    status=applyBedrockSurfaceColumnModel(release,&c,blocks,height,blocks,&used);
    if(!status) {
        bedrockSkip(&stream,used);memcpy(output,blocks,height*sizeof(*blocks));
        *rng=stream;*result=chosen;
    }
    free(draws);free(blocks);return status;
}

int applyBedrockMixedNetherSurfaceChunkModel(int release,
    const BedrockNetherSurfaceBuilder builders[256],int originX,int originZ,
    const BedrockSurfaceColumnContext contexts[256],const uint32_t *blocks,size_t height,
    const float surfaceNoise[256],uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceColumnResult results[256])
{
    if(release!=MCBE_1_18_30 || !builders || !contexts || !blocks || !surfaceNoise
        || !rng || !output || !results || !height || height>32768
        || originX < -30000000 || originX>29999985 || originZ < -30000000 || originZ>29999985)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<256;i++)
    {
        int kind=builders[i].kind;
        if(kind< BEDROCK_BUILDER_NONE || kind>BEDROCK_BUILDER_MESA_118)
            return BEDROCK_INVALID_ARGUMENT;
        if(kind!=BEDROCK_BUILDER_NETHER && kind!=BEDROCK_BUILDER_CAPPED && kind!=BEDROCK_BUILDER_DEFAULT)
            return BEDROCK_UNSUPPORTED;
    }
    size_t bytes=256*height*sizeof(*blocks);
    uint32_t *generated=malloc(bytes);
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    BedrockRandom stream=*rng;BedrockCappedSurfaceColumnResult chosen[256];
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int i=z*16+x,status;size_t offset=(size_t)(x*16+z)*height;
        const BedrockNetherSurfaceBuilder *b=builders+i;
        if(b->kind==BEDROCK_BUILDER_DEFAULT)
            status=netherDefaultSurfaceColumn(release,contexts+i,blocks+offset,height,
                surfaceNoise[i],bedrockState,&stream,generated+offset,chosen+i);
        else if(b->kind==BEDROCK_BUILDER_CAPPED)
            status=applyBedrockSeededSampledCappedSurfaceColumnModel(release,b->materials,
                originX+x,originZ+z,contexts+i,b->capped,blocks+offset,height,
                surfaceNoise[i],bedrockState,&stream,generated+offset,chosen+i);
        else
        {
            BedrockNetherSurfaceColumnResult r;
            status=applyBedrockSeededSampledNetherSurfaceColumnModel(release,b->noise,
                originX+x,originZ+z,contexts+i,b->nether,blocks+offset,height,
                surfaceNoise[i],bedrockState,&stream,generated+offset,&r);
            if(!status) chosen[i]=(BedrockCappedSurfaceColumnResult){r.floorDepth,r.ceilingDepth,r.thickness,0};
        }
        if(status) { free(generated);return status; }
    }
    memcpy(output,generated,bytes);memcpy(results,chosen,sizeof(chosen));*rng=stream;
    free(generated);return BEDROCK_OK;
}

static int cappedBindingsValid(const BedrockCappedSurfaceBindings *b)
{
    if(!b || b->floorCount>2 || b->ceilingCount>2) return 0;
    for(size_t i=0;i<b->floorCount;i++) if(b->floor[i]==UINT32_MAX) return 0;
    for(size_t i=0;i<b->ceilingCount;i++) if(b->ceiling[i]==UINT32_MAX) return 0;
    return 1;
}

int initBedrockBoundCappedSurfaceModel(int release,const BedrockCappedSurfaceBindings *bindings,
    uint32_t seed,BedrockBoundCappedSurface *output)
{
    if(release!=MCBE_1_18_30 || !output || !cappedBindingsValid(bindings)) return BEDROCK_INVALID_ARGUMENT;
    BedrockBoundCappedSurface r={0};r.bindings=*bindings;
    uint32_t next=seed;
    for(size_t i=0;i<bindings->floorCount;i++)
    {
        int status=initBedrockCappedSurfaceNoiseModel(release,next++,r.floor+i);
        if(status) return status;
    }
    for(size_t i=0;i<bindings->ceilingCount;i++)
    {
        int status=initBedrockCappedSurfaceNoiseModel(release,next++,r.ceiling+i);
        if(status) return status;
    }
    int status=initBedrockCappedSurfaceNoiseModel(release,seed,&r.patch);
    if(status) return status;
    *output=r;return BEDROCK_OK;
}

int viewBedrockBoundCappedSurfaceModel(int release,const BedrockBoundCappedSurface *owner,
    const BedrockCappedSurfaceStates *defaults,BedrockCappedSurfaceCandidate floor[2],
    BedrockCappedSurfaceCandidate ceiling[2],BedrockCappedSurfaceMaterialSet *materials,
    BedrockCappedSurfaceStates *states)
{
    if(release!=MCBE_1_18_30 || !owner || !defaults || !floor || !ceiling || !materials || !states
        || !cappedBindingsValid(&owner->bindings)) return BEDROCK_INVALID_ARGUMENT;
    BedrockCappedSurfaceStates chosen=*defaults;
    chosen.floorMaterial=chosen.ceilingMaterial=UINT32_MAX;
    chosen.waterReplacement=owner->bindings.waterReplacement;
    chosen.stoneReplacement=owner->bindings.stoneReplacement;
    chosen.patchMaterial=owner->bindings.patchMaterial;
    for(int i=0;i<2;i++)
    {
        floor[i]=(BedrockCappedSurfaceCandidate){i<(int)owner->bindings.floorCount?owner->bindings.floor[i]:UINT32_MAX,owner->floor+i};
        ceiling[i]=(BedrockCappedSurfaceCandidate){i<(int)owner->bindings.ceilingCount?owner->bindings.ceiling[i]:UINT32_MAX,owner->ceiling+i};
    }
    *materials=(BedrockCappedSurfaceMaterialSet){floor,ceiling,owner->bindings.floorCount,
        owner->bindings.ceilingCount,owner->bindings.patchMaterial==UINT32_MAX?NULL:&owner->patch};
    *states=chosen;return BEDROCK_OK;
}

static int cappedSolid(const BedrockCappedSurfaceStates *states,uint32_t state)
{
    return state!=states->air && state!=states->water && state!=states->lava;
}

static int cappedLayer(const BedrockCappedSurfaceStates *states,uint32_t *blocks,int height,
    int start,int end,uint32_t material,int patch,int sea)
{
    if(end>height) end=height;
    else if(end < -1) end=-1;
    if(start==end) return BEDROCK_OK;
    int step=end>start?1:-1;
    for(int y=start;y!=end;y+=step)
    {
        if(y<0 || y>=height) return BEDROCK_INVALID_ARGUMENT;
        if(!cappedSolid(states,blocks[y])) break;
        uint32_t chosen=patch && y>=sea-5 && y<=sea?states->patchMaterial:material;
        if(chosen==UINT32_MAX) return BEDROCK_UNSUPPORTED;
        blocks[y]=chosen;
    }
    return BEDROCK_OK;
}

int applyBedrockCappedSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockCappedSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,int patchActive,BedrockRandom *rng,uint32_t *output,BedrockCappedSurfaceResult *result)
{
    if(release!=MCBE_1_18_30 || !context || !states || !column || !rng || !output || !result
        || !context->stateCount || !height || height>32768 || (unsigned)patchActive>1
        || context->seaLevel < -32768 || context->seaLevel>32767
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768) return BEDROCK_INVALID_ARGUMENT;
    uint32_t required[]={states->air,states->water,states->lava,states->stone};
    uint32_t optional[]={states->floorMaterial,states->ceilingMaterial,states->stoneReplacement,
        states->waterReplacement,states->patchMaterial};
    for(int i=0;i<4;i++) if(required[i]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<5;i++) if(optional[i]!=UINT32_MAX && optional[i]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(size_t y=0;y<height;y++) if(column[y]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *generated=malloc(height*sizeof(*generated));
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    memcpy(generated,column,height*sizeof(*generated));
    BedrockRandom stream=*rng;BedrockCappedSurfaceResult chosen;
    chosen.floorThickness=(int)add(add(mul(surfaceNoise,.3333333432674408f),mul(bedrockNextFloat(&stream),.25f)),3);
    chosen.ceilingThickness=(int)add(add(mul(surfaceNoise,.3333333432674408f),mul(bedrockNextFloat(&stream),.25f)),3);
    int previous=cappedSolid(states,generated[0]);
    for(int y=0;y<(int)height;y++)
    {
        int solid=cappedSolid(states,generated[y]);
        int status=BEDROCK_OK;
        if(solid!=previous)
        {
            if(solid) status=cappedLayer(states,generated,(int)height,y,y+chosen.ceilingThickness,
                states->ceilingMaterial,0,context->seaLevel);
            else status=cappedLayer(states,generated,(int)height,y-1,y-1-chosen.floorThickness,
                states->floorMaterial,patchActive && states->patchMaterial!=UINT32_MAX,context->seaLevel);
            if(status) { free(generated);return status; }
            previous=solid;
        }
        uint32_t state=generated[y];
        if(state==states->stone && states->stoneReplacement!=UINT32_MAX) generated[y]=states->stoneReplacement;
        else if(state==states->water && states->waterReplacement!=UINT32_MAX) generated[y]=states->waterReplacement;
    }
    memcpy(output,generated,height*sizeof(*output));*rng=stream;*result=chosen;
    free(generated);
    return BEDROCK_OK;
}

int applyBedrockSampledCappedSurfaceColumnModel(int release,const BedrockCappedSurfaceMaterialSet *materials,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockCappedSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceResult *result)
{
    if(!materials || !context || !states || context->seaLevel < -32768 || context->seaLevel>32767
        || x < -30000000 || x>30000000 || z < -30000000 || z>30000000) return BEDROCK_INVALID_ARGUMENT;
    BedrockCappedSurfaceStates selected=*states;
    int status=selectBedrockCappedSurfaceMaterialModel(release,materials->floor,materials->floorCount,
        mul((float)x,.0625f),(float)context->seaLevel,mul((float)z,.0625f),&selected.floorMaterial);
    if(status) return status;
    status=selectBedrockCappedSurfaceMaterialModel(release,materials->ceiling,materials->ceilingCount,
        mul((float)x,.0625f),(float)context->seaLevel,mul((float)z,.0625f),&selected.ceilingMaterial);
    if(status) return status;
    int patch=0;
    if(selected.patchMaterial!=UINT32_MAX && materials->patch)
    {
        float sampled;
        status=sampleBedrockCappedSurfaceNoiseModel(release,materials->patch,
            mul((float)x,.03125f),109,mul((float)z,.03125f),&sampled);
        if(status) return status;
        patch=sampled>0;
    }
    return applyBedrockCappedSurfaceColumnModel(release,context,&selected,column,height,surfaceNoise,
        patch,rng,output,result);
}

static int seededCappedColumn(int release,const BedrockSurfaceColumnContext *context,
    const BedrockCappedSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,int patchActive,uint32_t bedrockState,BedrockRandom *rng,uint32_t *output,
    BedrockCappedSurfaceColumnResult *result,const BedrockCappedSurfaceMaterialSet *materials,int x,int z)
{
    if(release!=MCBE_1_18_30 || !rng || !output || !result) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;BedrockCappedSurfaceColumnResult chosen={0};uint32_t *generated;
    int status=netherBedrockStage(context,column,height,bedrockState,&stream,&chosen.floorDepth,&chosen.ceilingDepth,&generated);
    if(status) return status;
    BedrockCappedSurfaceResult cap;
    if(materials) status=applyBedrockSampledCappedSurfaceColumnModel(release,materials,x,z,context,states,
        generated,height,surfaceNoise,&stream,generated,&cap);
    else status=applyBedrockCappedSurfaceColumnModel(release,context,states,generated,height,surfaceNoise,
        patchActive,&stream,generated,&cap);
    if(!status)
    {
        chosen.floorThickness=cap.floorThickness;chosen.ceilingThickness=cap.ceilingThickness;
        memcpy(output,generated,height*sizeof(*output));*rng=stream;*result=chosen;
    }
    free(generated);
    return status;
}

int applyBedrockSeededCappedSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockCappedSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,int patchActive,uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceColumnResult *result)
{
    return seededCappedColumn(release,context,states,column,height,surfaceNoise,patchActive,bedrockState,
        rng,output,result,NULL,0,0);
}

int applyBedrockSeededSampledCappedSurfaceColumnModel(int release,const BedrockCappedSurfaceMaterialSet *materials,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockCappedSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceColumnResult *result)
{
    if(!materials) return BEDROCK_INVALID_ARGUMENT;
    return seededCappedColumn(release,context,states,column,height,surfaceNoise,0,bedrockState,
        rng,output,result,materials,x,z);
}

int applyBedrockEndSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,uint32_t endState,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !context || !context->facts || !context->stateCount
        || !column || !output || !height || height>32768 || endState>=context->stateCount)
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t y=0;y<height;y++) if(column[y]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    memmove(output,column,height*sizeof(*output));
    int remaining=-1;
    for(size_t y=height;y-->0;)
    {
        const BedrockSurfaceBlockFacts *facts=context->facts+output[y];
        if(facts->materialKind==0) remaining=-1;
        else if(facts->type==UINT32_C(0x53fd928))
        {
            if(remaining==-1) remaining=1;
            else if(remaining>0) remaining--;
            else continue;
            output[y]=endState;
        }
    }
    return BEDROCK_OK;
}

static int floorOnlyColumn(const BedrockSurfaceColumnContext *context,const uint32_t *column,
    size_t height,uint32_t floorState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult *result)
{
    if(!context->stateCount || floorState>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(size_t y=0;y<height;y++) if(column[y]>=context->stateCount) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    BedrockSurfaceColumnRandomResult chosen={2+(bedrockNextUInt(&stream)&3),0,0};
    if(height<(size_t)chosen.floorDepth) return BEDROCK_INVALID_ARGUMENT;
    memmove(output,column,height*sizeof(*output));
    for(int y=0;y<chosen.floorDepth;y++) output[y]=floorState;
    *rng=stream;*result=chosen;
    return BEDROCK_OK;
}

int applyBedrockSeededSampledLegacyMesaSurfaceColumnModel(int release,const BedrockLegacyMesaSurface *surface,
    int x,int z,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint32_t *column,size_t height,
    float surfaceNoise,int hasForest,uint32_t floorState,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    if(release!=MCBE_1_18_30 || !surface || !context || !column || !rng || !output || !result
        || !height || height>32768) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *generated=malloc(height*sizeof(*generated));
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    BedrockRandom stream=*rng;BedrockSurfaceColumnRandomResult chosen;
    int status=floorOnlyColumn(context,column,height,floorState,&stream,generated,&chosen);
    if(!status) status=applyBedrockSampledLegacyMesaSurfaceColumnModel(release,surface,x,z,brycePillars,
        context,states,generated,height,surfaceNoise,hasForest,&stream,generated,&chosen.thickness);
    if(!status) { memcpy(output,generated,height*sizeof(*output));*rng=stream;*result=chosen; }
    free(generated);return status;
}

static int seededMesaColumn(int release,const BedrockMesaNoise118 *noise,int x,int z,
    int bufferMinY,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,int pillarCeiling,int hasForest,uint32_t floorState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    if(release!=MCBE_1_18_30 || !context || !column || !rng || !output || !result
        || !height || height>32768) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *generated=malloc(height*sizeof(*generated));
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    BedrockRandom stream=*rng;BedrockSurfaceColumnRandomResult chosen;
    int status=floorOnlyColumn(context,column,height,floorState,&stream,generated,&chosen);
    if(!status)
    {
        if(noise) status=applyBedrockSampledMesaSurfaceColumn118Model(release,noise,x,z,bufferMinY,brycePillars,
            context,states,bands,generated,height,surfaceNoise,hasForest,&stream,generated,&chosen.thickness);
        else status=applyBedrockMesaSurfaceColumn118Model(release,context,states,bands,generated,height,
            surfaceNoise,bandNoise,pillarCeiling,hasForest,&stream,generated,&chosen.thickness);
    }
    if(!status) { memcpy(output,generated,height*sizeof(*output));*rng=stream;*result=chosen; }
    free(generated);return status;
}

int applyBedrockSeededMesaSurfaceColumn118Model(int release,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,int pillarCeiling,int hasForest,uint32_t floorState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    return seededMesaColumn(release,NULL,0,0,0,0,context,states,bands,column,height,surfaceNoise,
        bandNoise,pillarCeiling,hasForest,floorState,rng,output,result);
}

int applyBedrockSeededSampledMesaSurfaceColumn118Model(int release,const BedrockMesaNoise118 *noise,
    int x,int z,int bufferMinY,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,int hasForest,uint32_t floorState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    if(!noise) return BEDROCK_INVALID_ARGUMENT;
    return seededMesaColumn(release,noise,x,z,bufferMinY,brycePillars,context,states,bands,column,height,
        surfaceNoise,0,0,hasForest,floorState,rng,output,result);
}

int applyBedrockFloorThenEndSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,uint32_t floorState,uint32_t endState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result)
{
    if(release!=MCBE_1_18_30 || !context || !column || !rng || !output || !result
        || !height || height>32768) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *generated=malloc(height*sizeof(*generated));
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    BedrockRandom stream=*rng;BedrockSurfaceColumnRandomResult chosen;
    int status=floorOnlyColumn(context,column,height,floorState,&stream,generated,&chosen);
    if(!status) status=applyBedrockEndSurfaceColumnModel(release,context,generated,height,endState,generated);
    if(!status)
    {
        memcpy(output,generated,height*sizeof(*output));*rng=stream;*result=chosen;
    }
    free(generated);
    return status;
}

static int surfaceChunk(int release,
    const BedrockSurfaceColumnContext contexts[256], const uint32_t *blocks,
    size_t height, const float noise[256], uint32_t floorState,
    BedrockRandom *rng, uint32_t *output, BedrockSurfaceColumnRandomResult results[256],
    const int *builders,const BedrockBiomeTemperatureNoise *fixedNoise,int originX,int originZ,uint32_t upperState,
    const BedrockFrozenSurfaceChunkInput *frozen,const uint32_t *endState,
    const BedrockMesaSurfaceChunkColumn118 *mesa,const BedrockLegacyMesaSurfaceChunkColumn *legacy,
    const BedrockSteepSurfaceChunkInput *steep)
{
    if(release!=MCBE_1_18_30 || !contexts || !blocks || !noise || !rng
        || !output || !results || !height || height>32768)
        return BEDROCK_INVALID_ARGUMENT;
    if(builders)
    {
        if(originX < -30000000 || originX>29999985 || originZ < -30000000 || originZ>29999985)
            return BEDROCK_INVALID_ARGUMENT;
        for(int i=0;i<256;i++)
        {
            if(builders[i]<BEDROCK_BUILDER_NONE || builders[i]>BEDROCK_BUILDER_MESA_118)
                return BEDROCK_INVALID_ARGUMENT;
            if(builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN && frozen)
            {
                if(!fixedNoise || !frozen->noise || !frozen->temperatures) return BEDROCK_INVALID_ARGUMENT;
            }
            else if(builders[i]==BEDROCK_BUILDER_MESA_118 && mesa)
            {
                if(!mesa[i].noise || !mesa[i].states || !mesa[i].bands) return BEDROCK_INVALID_ARGUMENT;
            }
            else if(builders[i]==BEDROCK_BUILDER_MESA_PRE_118 && legacy)
            {
                if(!legacy[i].surface || !legacy[i].states) return BEDROCK_INVALID_ARGUMENT;
            }
            else if(builders[i]==BEDROCK_BUILDER_END && endState) { /* Explicit End state supplied. */ }
            else if(builders[i]!=BEDROCK_BUILDER_NONE && builders[i]!=BEDROCK_BUILDER_DEFAULT && builders[i]!=BEDROCK_BUILDER_SWAMP)
                return BEDROCK_UNSUPPORTED;
            if(builders[i]==BEDROCK_BUILDER_SWAMP && !fixedNoise) return BEDROCK_INVALID_ARGUMENT;
            if(steep && (builders[i]==BEDROCK_BUILDER_DEFAULT || builders[i]==BEDROCK_BUILDER_SWAMP
                || builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN) && (!steep->directions || !steep->materials))
                return BEDROCK_INVALID_ARGUMENT;
        }
    }
    size_t bytes=256*height*sizeof(*blocks);
    uint32_t *generated=malloc(bytes);
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    if(steep) memcpy(generated,blocks,bytes);
    BedrockRandom stream=*rng;
    BedrockSurfaceColumnRandomResult chosen[256];
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int i=z*16+x;
        size_t offset=(size_t)(x*16+z)*height;
        const uint32_t *current=steep?generated:blocks;
        int status;
        if(steep && builders && (builders[i]==BEDROCK_BUILDER_DEFAULT || builders[i]==BEDROCK_BUILDER_SWAMP
            || builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN))
        {
            SteepSurfaceInput selection={steep,generated,offset,i,originX+x,originZ+z};
            if(builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN)
                status=sampledFrozenSurfaceColumn(release,frozen->noise,fixedNoise,frozen->temperatures+i,
                    originX+x,originZ+z,contexts+i,current+offset,height,noise[i],floorState,
                    frozen->packedIceState,frozen->snowState,&stream,generated+offset,chosen+i,&selection);
            else
            {
                float swampNoise=0;
                status=BEDROCK_OK;
                if(builders[i]==BEDROCK_BUILDER_SWAMP)
                    status=sampleBedrockSwampSurfaceNoiseModel(release,fixedNoise,originX+x,originZ+z,&swampNoise);
                if(!status) status=seededSurfaceColumn(release,contexts+i,current+offset,height,noise[i],floorState,
                    &stream,generated+offset,chosen+i,builders[i]==BEDROCK_BUILDER_SWAMP,swampNoise,upperState,NULL,&selection);
            }
        }
        else if(builders && builders[i]==BEDROCK_BUILDER_NONE)
            status=floorOnlyColumn(contexts+i,current+offset,height,floorState,&stream,generated+offset,chosen+i);
        else if(builders && builders[i]==BEDROCK_BUILDER_END)
        {
            status=applyBedrockEndSurfaceColumnModel(release,contexts+i,current+offset,height,*endState,generated+offset);
            chosen[i]=(BedrockSurfaceColumnRandomResult){0};
        }
        else if(builders && builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN)
            status=applyBedrockSampledFrozenSurfaceColumnModel(release,frozen->noise,fixedNoise,
                frozen->temperatures+i,originX+x,originZ+z,contexts+i,current+offset,height,noise[i],
                floorState,frozen->packedIceState,frozen->snowState,&stream,generated+offset,chosen+i);
        else if(builders && builders[i]==BEDROCK_BUILDER_MESA_118)
            status=applyBedrockSeededSampledMesaSurfaceColumn118Model(release,mesa[i].noise,
                originX+x,originZ+z,mesa[i].bufferMinY,mesa[i].brycePillars,contexts+i,
                mesa[i].states,mesa[i].bands,current+offset,height,noise[i],mesa[i].hasForest,
                floorState,&stream,generated+offset,chosen+i);
        else if(builders && builders[i]==BEDROCK_BUILDER_MESA_PRE_118)
            status=applyBedrockSeededSampledLegacyMesaSurfaceColumnModel(release,legacy[i].surface,
                originX+x,originZ+z,legacy[i].brycePillars,contexts+i,legacy[i].states,
                current+offset,height,noise[i],legacy[i].hasForest,floorState,&stream,generated+offset,chosen+i);
        else if(builders && builders[i]==BEDROCK_BUILDER_SWAMP)
            status=applyBedrockSampledSwampSurfaceColumnModel(release,fixedNoise,originX+x,originZ+z,
                contexts+i,current+offset,height,noise[i],floorState,upperState,
                &stream,generated+offset,chosen+i);
        else status=applyBedrockSeededSurfaceColumnModel(release,contexts+i,
                current+offset,height,noise[i],floorState,&stream,generated+offset,chosen+i);
        if(status) { free(generated);return status; }
    }
    memcpy(output,generated,bytes);
    memcpy(results,chosen,sizeof(chosen));
    *rng=stream;
    free(generated);
    return BEDROCK_OK;
}

int applyBedrockDefaultSurfaceChunkModel(int release,
    const BedrockSurfaceColumnContext contexts[256],const uint32_t *blocks,size_t height,
    const float noise[256],uint32_t floorState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256])
{
    return surfaceChunk(release,contexts,blocks,height,noise,floorState,rng,output,results,NULL,NULL,0,0,0,NULL,NULL,NULL,NULL,NULL);
}

int applyBedrockSurfaceChunkModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256])
{
    if(!builders) return BEDROCK_INVALID_ARGUMENT;
    return surfaceChunk(release,contexts,blocks,height,noise,floorState,rng,output,results,
        builders,fixedNoise,originX,originZ,upperState,NULL,NULL,NULL,NULL,NULL);
}

int applyBedrockSurfaceChunkWithFrozenModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256])
{
    if(!builders) return BEDROCK_INVALID_ARGUMENT;
    if(!frozen) for(int i=0;i<256;i++)
        if(builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN) return BEDROCK_INVALID_ARGUMENT;
    return surfaceChunk(release,contexts,blocks,height,noise,floorState,rng,output,results,
        builders,fixedNoise,originX,originZ,upperState,frozen,NULL,NULL,NULL,NULL);
}

int applyBedrockEndSurfaceChunkModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const uint32_t *blocks,size_t height,uint32_t endState,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult results[256])
{
    int builders[256];float noise[256]={0};
    for(int i=0;i<256;i++) builders[i]=BEDROCK_BUILDER_END;
    return surfaceChunk(release,contexts,blocks,height,noise,0,rng,output,results,
        builders,NULL,0,0,0,NULL,&endState,NULL,NULL,NULL);
}

int applyBedrockSurfaceChunkWithMesa118Model(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    int originX,int originZ,const uint32_t *blocks,size_t height,const float noise[256],
    uint32_t floorState,uint32_t upperState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256])
{
    if(!builders) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<256;i++)
        if((builders[i]==BEDROCK_BUILDER_MESA_118 && !mesa)
            || (builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN && !frozen)) return BEDROCK_INVALID_ARGUMENT;
    return surfaceChunk(release,contexts,blocks,height,noise,floorState,rng,output,results,
        builders,fixedNoise,originX,originZ,upperState,frozen,NULL,mesa,NULL,NULL);
}

int applyBedrockSurfaceChunkWithMesaModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    const BedrockLegacyMesaSurfaceChunkColumn legacy[256],int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256])
{
    if(!builders) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<256;i++)
        if((builders[i]==BEDROCK_BUILDER_MESA_118 && !mesa)
            || (builders[i]==BEDROCK_BUILDER_MESA_PRE_118 && !legacy)
            || (builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN && !frozen)) return BEDROCK_INVALID_ARGUMENT;
    return surfaceChunk(release,contexts,blocks,height,noise,floorState,rng,output,results,
        builders,fixedNoise,originX,originZ,upperState,frozen,NULL,mesa,legacy,NULL);
}

int applyBedrockSurfaceChunkWithSteepModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    const BedrockLegacyMesaSurfaceChunkColumn legacy[256],const BedrockSteepSurfaceChunkInput *steep,
    int originX,int originZ,const uint32_t *blocks,size_t height,const float noise[256],
    uint32_t floorState,uint32_t upperState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256])
{
    if(!builders) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<256;i++)
        if((builders[i]==BEDROCK_BUILDER_MESA_118 && !mesa)
            || (builders[i]==BEDROCK_BUILDER_MESA_PRE_118 && !legacy)
            || (builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN && !frozen)) return BEDROCK_INVALID_ARGUMENT;
    return surfaceChunk(release,contexts,blocks,height,noise,floorState,rng,output,results,
        builders,fixedNoise,originX,originZ,upperState,frozen,NULL,mesa,legacy,steep);
}

int applyBedrockSurfaceChunkWithAdjustmentsModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    const BedrockLegacyMesaSurfaceChunkColumn legacy[256],const BedrockSteepSurfaceChunkInput *steep,
    const BedrockSurfaceAdjustmentChunkInput *adjustment,int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256])
{
    if(release!=MCBE_1_18_30 || !contexts || !builders || !adjustment || !adjustment->noise
        || !adjustment->biomes || (adjustment->stateCount && !adjustment->states)
        || !height || height>32768 || originX < -30000000 || originX>29999985
        || originZ < -30000000 || originZ>29999985) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *copy=malloc(256*sizeof(*copy));
    BedrockSurfaceAdjustment *storage=malloc(256*32*sizeof(*storage));
    if(!copy || !storage) { free(copy);free(storage);return BEDROCK_OUT_OF_MEMORY; }
    memcpy(copy,contexts,256*sizeof(*copy));
    int status=BEDROCK_OK;
    for(int x=0;x<16 && !status;x++) for(int z=0;z<16 && !status;z++) {
        int i=z*16+x;
        if(builders[i]!=BEDROCK_BUILDER_DEFAULT && builders[i]!=BEDROCK_BUILDER_SWAMP
            && builders[i]!=BEDROCK_BUILDER_FROZEN_OCEAN) continue;
        if(copy[i].adjustmentCount || copy[i].adjustments) { status=BEDROCK_INVALID_ARGUMENT;break; }
        size_t count=0;BedrockSurfaceAdjustment *resolved=storage+i*32;
        status=resolveBedrockSurfaceAdjustmentsModel(release,adjustment->biomes[i],adjustment->noise,
            originX+x,adjustment->samplingY,originZ+z,copy[i].seaLevel,(int)height,
            adjustment->states,adjustment->stateCount,resolved,32,&count);
        if(!status) status=foldBedrockSurfaceAdjustmentsModel(release,&copy[i].materials,resolved,count,
            (int)height,copy[i].stateCount,&copy[i].materials);
        if(!status) { copy[i].adjustments=resolved;copy[i].adjustmentCount=count; }
    }
    if(!status) status=applyBedrockSurfaceChunkWithSteepModel(release,copy,builders,fixedNoise,
        frozen,mesa,legacy,steep,originX,originZ,blocks,height,noise,floorState,upperState,rng,output,results);
    free(storage);free(copy);return status;
}

int applyBedrockMixedNetherSurfaceChunkWithAdjustmentsModel(int release,
    const BedrockNetherSurfaceBuilder builders[256],int originX,int originZ,
    const BedrockSurfaceColumnContext contexts[256],const BedrockSurfaceAdjustmentChunkInput *adjustment,
    const uint32_t *blocks,size_t height,const float surfaceNoise[256],uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockCappedSurfaceColumnResult results[256])
{
    if(release!=MCBE_1_18_30 || !contexts || !builders || !adjustment || !adjustment->noise
        || !adjustment->biomes || (adjustment->stateCount && !adjustment->states)
        || !height || height>32768 || originX < -30000000 || originX>29999985
        || originZ < -30000000 || originZ>29999985) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *copy=malloc(256*sizeof(*copy));
    BedrockSurfaceAdjustment *storage=malloc(256*32*sizeof(*storage));
    if(!copy || !storage) { free(copy);free(storage);return BEDROCK_OUT_OF_MEMORY; }
    memcpy(copy,contexts,256*sizeof(*copy));int status=BEDROCK_OK;
    for(int x=0;x<16 && !status;x++) for(int z=0;z<16 && !status;z++) {
        int i=z*16+x;if(builders[i].kind!=BEDROCK_BUILDER_DEFAULT) continue;
        if(copy[i].adjustmentCount || copy[i].adjustments) { status=BEDROCK_INVALID_ARGUMENT;break; }
        size_t count=0;BedrockSurfaceAdjustment *resolved=storage+i*32;
        status=resolveBedrockSurfaceAdjustmentsModel(release,adjustment->biomes[i],adjustment->noise,
            originX+x,adjustment->samplingY,originZ+z,copy[i].seaLevel,(int)height,
            adjustment->states,adjustment->stateCount,resolved,32,&count);
        if(!status) status=foldBedrockSurfaceAdjustmentsModel(release,&copy[i].materials,resolved,count,
            (int)height,copy[i].stateCount,&copy[i].materials);
        if(!status) { copy[i].adjustments=resolved;copy[i].adjustmentCount=count; }
    }
    if(!status) status=applyBedrockMixedNetherSurfaceChunkModel(release,builders,originX,originZ,
        copy,blocks,height,surfaceNoise,bedrockState,rng,output,results);
    free(storage);free(copy);return status;
}

int applyBedrockSurfaceChunkWithBiomeAdjustmentsModel(int release,const int biomeIds[256],
    const BedrockSurfaceColumnContext contexts[256],const int builders[256],
    const BedrockBiomeTemperatureNoise *fixedNoise,const BedrockFrozenSurfaceChunkInput *frozen,
    const BedrockMesaSurfaceChunkColumn118 mesa[256],const BedrockLegacyMesaSurfaceChunkColumn legacy[256],
    const BedrockSteepSurfaceChunkInput *steep,const BedrockSurfaceAdjustmentChunkInput *adjustment,
    int originX,int originZ,const uint32_t *blocks,size_t height,const float noise[256],
    uint32_t floorState,uint32_t upperState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256])
{
    if(!biomeIds || !adjustment) return BEDROCK_INVALID_ARGUMENT;
    const char *names[256];
    for(int i=0;i<256;i++) {
        int status=getBedrockSurfaceBiomeNameModel(release,biomeIds[i],names+i);
        if(status) return status;
    }
    BedrockSurfaceAdjustmentChunkInput resolved=*adjustment;resolved.biomes=names;
    return applyBedrockSurfaceChunkWithAdjustmentsModel(release,contexts,builders,fixedNoise,
        frozen,mesa,legacy,steep,&resolved,originX,originZ,blocks,height,noise,floorState,
        upperState,rng,output,results);
}

int foldBedrockSurfaceAdjustmentsModel(int release,const BedrockSurfaceMaterials *base,
    const BedrockSurfaceAdjustment *adjustments,size_t count,int bufferHeight,
    size_t stateCount,BedrockSurfaceMaterials *output)
{
    if(release!=MCBE_1_18_30 || !base || !output || bufferHeight<1 || bufferHeight>32768
        || !stateCount || stateCount>UINT32_MAX || (count && !adjustments))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceMaterials result=*base;
    for(int j=0;j<5;j++) if(result.states[j]>=stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<count;i++) {
        const BedrockSurfaceAdjustment *a=adjustments+i;
        for(int j=0;j<5;j++) if(a->states[j]!=UINT32_MAX && a->states[j]>=stateCount)
            return BEDROCK_INVALID_ARGUMENT;
        if(bufferHeight-1<a->minY || bufferHeight-1>a->maxY) continue;
        for(int j=0;j<5;j++) if(a->states[j]!=UINT32_MAX) result.states[j]=a->states[j];
    }
    *output=result;
    return BEDROCK_OK;
}

int applyBedrockSurfaceColumnModel(int release, const BedrockSurfaceColumnContext *c,
    const uint32_t *column, size_t height, uint32_t *output, size_t *drawsUsed)
{
    if(release!=MCBE_1_18_30 || !c || !column || !output || !drawsUsed || !c->facts
        || !height || height>32768 || !c->stateCount || c->stateCount>UINT32_MAX
        || c->startY>=(int)height
        || (c->startY>c->lowerScanBound && (c->startY<0 || c->lowerScanBound < -1))
        || c->seaLevel < -32768 || c->seaLevel>32767
        || c->thickness < -32768 || c->thickness>32767
        || c->materials.depth < -32768 || c->materials.depth>32767
        || (c->adjustmentCount && !c->adjustments) || (c->drawCount && !c->bounded4Draws)
        || (c->steepOverride!=UINT32_MAX && c->steepOverride>=c->stateCount))
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<height;i++) if(column[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<7;i++) if(c->globals[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<5;i++) if(c->materials.states[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<c->adjustmentCount;i++)
    {
        for(int j=0;j<5;j++) if(c->adjustments[i].states[j]!=UINT32_MAX
            && c->adjustments[i].states[j]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    }
    uint32_t *result=malloc(height*sizeof(*result));
    if(!result) return BEDROCK_OUT_OF_MEMORY;
    memcpy(result,column,height*sizeof(*result));
    uint32_t current[5]; memcpy(current,c->materials.states,sizeof(current));
    uint32_t top=current[0],filler=current[1];
    int remaining=-1,reference=INT32_MIN+1000;
    size_t used=0;
    for(int y=c->startY;y>c->lowerScanBound;y--)
    {
        uint32_t original=result[y];
        const BedrockSurfaceBlockFacts *b=c->facts+original;
        if(b->type==0x53fd998) continue;
        if(c->aboveGapUpdates && c->facts[current[3]].type!=0x53fdc58 && remaining>=0
            && (b->type==0x53fd8b8 || b->aboveGapFlag))
        {
            if((size_t)(y+1)>=height) goto invalid;
            uint32_t above=result[y+1];
            if(above==c->globals[5])
            {
                int variant=c->facts[above].variant;
                if(variant==0) result[y+1]=c->globals[3];
                else if(variant==1) result[y+1]=c->globals[4];
            }
            else if(above==c->globals[6]) result[y+1]=current[3];
        }
        if(b->type==0x53fd8b8) { remaining=-1;reference=INT32_MIN+1000;continue; }
        if(c->adjustmentCount)
        {
            memcpy(current,c->materials.states,sizeof(current));
            for(size_t i=0;i<c->adjustmentCount;i++)
            {
                const BedrockSurfaceAdjustment *a=c->adjustments+i;
                if(y<a->minY || y>a->maxY) continue;
                for(int j=0;j<5;j++) if(a->states[j]!=UINT32_MAX) current[j]=a->states[j];
            }
        }
        if(c->steepOverride!=UINT32_MAX)
            top=filler=current[0]=current[1]=c->steepOverride;
        int level=c->useSeaLevel ? c->seaLevel : reference;
        if(b->type==0x53fd928)
        {
            if(remaining==-1)
            {
                if(c->thickness<=0) { top=c->globals[0];filler=current[3]; }
                else if(y>=level-4 && y<=level+1) { top=current[0];filler=current[1]; }
                if(y<level && c->facts[top].type==0x53fd8b8)
                {
                    top=current[4];
                    if(top==c->globals[1] && c->cold) top=c->globals[2];
                }
                remaining=c->thickness;
                if(y>=level-1) result[y]=top;
                else if(y<surfaceSub(surfaceSub(level,c->materials.depth),c->thickness))
                { result[y]=current[2];top=c->globals[0];filler=current[3]; }
                else result[y]=filler;
            }
            else if(remaining>0)
            {
                result[y]=filler;
                if(--remaining==0 && c->facts[filler].type==0x53fd9c0)
                {
                    if(used>=c->drawCount || c->bounded4Draws[used]>3) goto invalid;
                    int distance=surfaceSub(y,level);
                    remaining=surfaceSub(distance>0 ? distance : 0,-(int)c->bounded4Draws[used++]);
                    filler=c->globals[3];
                }
            }
            else result[y]=current[3];
        }
        else
        {
            if(b->type==0x53fd9a8) result[y]=current[4];
            if(b->materialKind==5 || b->materialKind==19 || b->materialKind==20)
                if(y+1>reference) reference=y+1;
        }
    }
    memcpy(output,result,height*sizeof(*result));
    *drawsUsed=used;
    free(result);
    return BEDROCK_OK;
invalid:
    free(result);
    return BEDROCK_INVALID_ARGUMENT;
}

int shapeBedrockCaveDensityModel(int release, float density, float scale,
    const BedrockCaveTerms *terms, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(density))
        return BEDROCK_INVALID_ARGUMENT;
    if(density < -150) { *output=density; return BEDROCK_OK; }
    if(!terms || !isfinite(scale) || !isfinite(terms->roughness)
        || !isfinite(terms->spaghetti3D) || !isfinite(terms->entrances))
        return BEDROCK_INVALID_ARGUMENT;
    float initial=add(terms->spaghetti3D,terms->roughness);
    if(terms->entrances<=initial) initial=terms->entrances;
    float value;
    if(density<200)
    {
        value=mul(mul(initial,scale),5);
        if(density<=value) value=density;
    }
    else
    {
        if(!isfinite(terms->cheese) || !isfinite(terms->spaghetti2D)
            || !isfinite(terms->pillars) || !isfinite(terms->layerNoise))
            return BEDROCK_INVALID_ARGUMENT;
        float t=mul(sub(density,200),1.28f),fade=0;
        if(t<0) fade=.5f;
        else if(t<=1) fade=sub(.5f,mul(t,.5f));
        float layer=mul(mul(terms->layerNoise,terms->layerNoise),4);
        layer=add(layer,add(fade,terms->cheese));
        value=add(terms->spaghetti2D,terms->roughness);
        if(initial<=value) value=initial;
        if(layer<=value) value=layer;
        if(terms->pillars>=value) value=terms->pillars;
        value=mul(value,scale);
    }
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int initBedrockTerrainPerlinModel(int release, BedrockTerrainPerlin *noise,
    Xoroshiro *rng, int quantizeY, int initialY, float referenceY, int use2D)
{
    if(release!=MCBE_1_18_30 || !noise || !rng || !(rng->lo|rng->hi)
        || (unsigned)quantizeY>1 || (unsigned)initialY>1
        || (unsigned)use2D>1 || !isfinite(referenceY))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockTerrainPerlin result;
    memset(&result,0,sizeof(result));
    Xoroshiro stream=*rng;
    for(int i=0;i<3;i++) result.offset[i]=mul(xNextFloat(&stream),256);
    for(int i=0;i<256;i++) result.permutation[i]=(uint8_t)i;
    for(int i=0;i<256;i++)
    {
        int j=i+xNextInt(&stream,256-i);
        uint8_t old=result.permutation[i];
        result.permutation[i]=result.permutation[j];
        result.permutation[j]=old;
        result.permutation[i+256]=result.permutation[i];
    }
    result.quantizeY=(uint8_t)quantizeY;
    result.initialY=(uint8_t)initialY;
    result.referenceY=referenceY;
    result.use2D=(uint8_t)use2D;
    *noise=result;
    *rng=stream;
    return BEDROCK_OK;
}

int applyBedrockDensitySlidesModel(int release, float density,
    int16_t bottom, int16_t top, int verticalIndex, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(density)
        || verticalIndex<0 || verticalIndex>255) return BEDROCK_INVALID_ARGUMENT;
    int low=bottom/8-(bottom<0 && bottom%8!=0);
    int high=top/8-(top<0 && top%8!=0);
    float weight=mul((float)(high-low-verticalIndex-8),.5f),value=density;
    if(weight<0) value=-10;
    else if(weight<=1) value=sub(mul(sub(value,-10),weight),10);
    weight=mul((float)verticalIndex,.3333333432674408f);
    if(weight<0) value=15;
    else if(weight<=1) value=add(mul(sub(value,15),weight),15);
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int finishBedrockDensityGridModel(int release, const float *density,
    int16_t bottom, int16_t top, const BedrockCachedDensityEntry *entries,
    float *output, size_t capacity)
{
    if(release!=MCBE_1_18_30 || !density || !output || capacity<1025)
        return BEDROCK_INVALID_ARGUMENT;
    float result[1025];
    for(int i=0;i<1025;i++)
    {
        int status=applyBedrockDensitySlidesModel(release,density[i],bottom,top,i%41,result+i);
        if(status) return status;
        if(!entries) continue;
        if(entries[i].present>1) return BEDROCK_INVALID_ARGUMENT;
        if(entries[i].present)
        {
            status=blendBedrockCachedDensityModel(release,result[i],entries[i].distance,
                entries[i].density,result+i);
            if(status) return status;
        }
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int blendBedrockCachedDensityModel(int release, float density, float distance,
    float cachedDensity, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(density)
        || !isfinite(distance) || !isfinite(cachedDensity))
        return BEDROCK_INVALID_ARGUMENT;
    float weight=mul(distance,.3333333432674408f);
    if(weight>1) weight=1;
    if(weight<0) weight=0;
    float cached=mul(cachedDensity,64);
    *output=add(mul(sub(density,cached),weight),cached);
    return BEDROCK_OK;
}

static int truncateInt32(float value, int32_t *out)
{
    if(!isfinite(value) || (double)value < -2147483648.0
        || (double)value >= 2147483648.0) return 0;
    *out=(int32_t)value;
    return 1;
}

static int signedShort(unsigned value)
{
    value &=65535u;
    return value<32768u ? (int)value : (int)value-65536;
}

int applyBedrockLegacyTerrainPatchModel(int release, const BedrockBlendingNoise *noise,
    const float parameters[3], const float *corners, int quartX, int quartZ,
    int originQuartX, int originQuartZ, int16_t heightBias, float output[3])
{
    if(release!=MCBE_1_18_30 || !parameters || !output
        || quartX < -7500032 || quartX > 7500032
        || quartZ < -7500032 || quartZ > 7500032) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++) if(!isfinite(parameters[i])) return BEDROCK_INVALID_ARGUMENT;
    float shifted[3]={add(parameters[0],.518750011920929f),parameters[1],parameters[2]};
    float result[3];
    if(corners)
    {
        int64_t x=(int64_t)quartX-originQuartX,z=(int64_t)quartZ-originQuartZ;
        if(!noise || x<0 || x>3 || z<0 || z>3) return BEDROCK_INVALID_ARGUMENT;
        float sx=add(mul((float)(quartX+(int)x),3),1.5f);
        float sz=add(mul((float)(quartZ+(int)z),3),1.5f);
        float perturbation,sample[2];
        int status=sampleBedrockBlendingNoiseModel(release,noise,sx,sz,&perturbation);
        if(status) return status;
        perturbation=mul(mul(perturbation,1.0f/255.0f),.15f);
        status=sampleBedrockTerrainPatchModel(release,corners,(int)x,(int)z,perturbation,sample);
        if(status) return status;
        status=convertBedrockTerrainPatchModel(release,shifted,sample,heightBias,result);
        if(status) return status;
    }
    else memcpy(result,shifted,sizeof(result));
    result[0]=add(result[0],-.518750011920929f);
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int convertBedrockTerrainPatchModel(int release, const float parameters[3],
    const float patchSample[2], int16_t heightBias, float output[3])
{
    if(release!=MCBE_1_18_30 || !parameters || !patchSample || !output)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++) if(!isfinite(parameters[i])) return BEDROCK_INVALID_ARGUMENT;
    if(!isfinite(patchSample[0]) || !isfinite(patchSample[1])
        || patchSample[1]<0 || patchSample[1]>1) return BEDROCK_INVALID_ARGUMENT;
    int32_t rawBase,rawHeight,correction;
    float baseValue=parameters[0]<0 ? mul(add(parameters[0],1),128)
        : mul(parameters[0],-126);
    if(!truncateInt32(baseValue,&rawBase)) return BEDROCK_INVALID_ARGUMENT;
    unsigned base=parameters[0]<0 ? (unsigned)rawBase&65535u
        : (128u-(unsigned)rawBase)&65535u;
    float height=add(mul(mul(patchSample[0],4),4.25f),63.75f);
    if(!truncateInt32(height,&rawHeight)) return BEDROCK_INVALID_ARGUMENT;
    unsigned difference=(base-(unsigned)rawHeight)&65535u;
    int delta=signedShort((unsigned)(int)heightBias+difference);
    float weight=patchSample[1];
    if(!truncateInt32(mul((float)delta,sub(weight,1)),&correction))
        return BEDROCK_INVALID_ARGUMENT;
    int finalHeight=signedShort(base+(unsigned)correction);
    float result[3];
    result[0]=mul(sub((float)finalHeight,128),
        finalHeight<128 ? .0078125f : .007936508394777775f);
    result[1]=add(mul(weight,parameters[1]),mul(sub(1,weight),600));
    result[2]=parameters[2];
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int buildBedrockTerrainPatchModel(int release, const float heights[121],
    const uint8_t present[121], float corners[8], int *hasPatch)
{
    if(release!=MCBE_1_18_30 || !heights || !present || !corners || !hasPatch)
        return BEDROCK_INVALID_ARGUMENT;
    for(int x=-5;x<=5;x++) for(int z=-5;z<=5;z++)
        if(x*x+z*z<=36 && present[(x+5)*11+z+5]
            && !isfinite(heights[(x+5)*11+z+5])) return BEDROCK_INVALID_ARGUMENT;
    float result[8]={FLT_MAX,0,FLT_MAX,0,FLT_MAX,0,FLT_MAX,0};
    float sums[4]={0},weights[4]={0};
    int found=0;
    for(int x=-5;x<=5;x++) for(int z=-5;z<=5;z++)
    {
        int index=(x+5)*11+z+5;
        if(x*x+z*z>36 || !present[index]) continue;
        found=1;
        for(int cx=0;cx<2;cx++) for(int cz=0;cz<2;cz++)
        {
            int c=cx*2+cz;
            for(int sx=0;sx<2;sx++) for(int sz=0;sz<2;sz++)
            {
                float dx=(float)(x+sx-cx),dz=(float)(z+sz-cz);
                float distance=sqrtf(add(mul(dz,dz),mul(dx,dx)));
                if(distance<result[c*2]) result[c*2]=distance;
                float weight=mul(sub(4,distance),.25f);
                if(weight>1) weight=1;
                if(weight<0) weight=0;
                sums[c]=add(mul(weight,heights[index]),sums[c]);
                weights[c]=add(weight,weights[c]);
            }
        }
    }
    for(int c=0;c<4;c++) if(weights[c]>0) result[c*2+1]=divide(sums[c],weights[c]);
    if(!found) memset(result,0,sizeof(result));
    memcpy(corners,result,sizeof(result));
    *hasPatch=found;
    return BEDROCK_OK;
}

int getBedrockStoredHeightModel(int release, const uint8_t biomeIds[256],
    const float *properties, const uint8_t *present, size_t registryCount,
    float *height)
{
    if(release!=MCBE_1_18_30 || !biomeIds || !height || registryCount>256
        || (registryCount && (!properties || !present)))
        return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<registryCount;i++)
        if(present[i] && !isfinite(properties[i])) return BEDROCK_INVALID_ARGUMENT;
    float sum=0;
    for(int i=0;i<256;i++)
    {
        unsigned id=biomeIds[i];
        if(id<registryCount && present[id]) sum=add(sum,properties[id]);
    }
    *height=mul(sum,.00390625f);
    return BEDROCK_OK;
}

int sampleBedrockTerrainPatchModel(int release, const float corners[8],
    int localX, int localZ, float perturbation, float output[2])
{
    if(release!=MCBE_1_18_30 || !corners || !output || !isfinite(perturbation)
        || localX<0 || localX>3 || localZ<0 || localZ>3)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<8;i++) if(!isfinite(corners[i])) return BEDROCK_INVALID_ARGUMENT;
    float u=add(mul((float)localX,.25f),.125f);
    float v=add(mul((float)localZ,.25f),.125f);
    float a=sub(1,u),b=sub(1,v);
    // SSE computes the Z-high row before the Z-low row for the weight.
    float w=add(mul(add(mul(a,corners[2]),mul(u,corners[6])),v),
        mul(add(mul(u,corners[4]),mul(a,corners[0])),b));
    w=add(mul(w,.2f),perturbation);
    if(w>1) w=1;
    if(w<0) w=0;
    float smooth=sub(mul(mul(w,3),w),mul(mul(add(w,w),w),w));
    float height=add(mul(add(mul(a,corners[3]),mul(u,corners[7])),v),
        mul(add(mul(a,corners[1]),mul(u,corners[5])),b));
    output[0]=height;
    output[1]=smooth;
    return BEDROCK_OK;
}

int blendBedrockTerrainParametersModel(int release, const float parameters[3],
    float cachedWeight, float cachedHeight, float output[3])
{
    if(release!=MCBE_1_18_30 || !parameters || !output
        || !isfinite(cachedWeight) || !isfinite(cachedHeight)
        || (double)cachedHeight < -2147483648.0 || (double)cachedHeight >= 2147483648.0)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++) if(!isfinite(parameters[i])) return BEDROCK_INVALID_ARGUMENT;
    float w=mul(cachedWeight,0.0357142873108387f);
    if(w>1) w=1;
    if(w<0) w=0;
    float cube=mul(mul(add(w,w),w),w);
    float smooth=sub(mul(mul(w,3),w),cube);
    unsigned bits=(unsigned)(int32_t)cachedHeight&65535u;
    int shortHeight=bits<32768u ? (int)bits : (int)bits-65536;
    float h=add((float)shortHeight,.5f);
    float phase=fmodf(add(fmodf(h,8),8),8);
    float triple=mul(phase,3);
    float numerator=sub(mul(sub(h,128),32),mul(mul(sub(h,120),3),phase));
    numerator=add(numerator,mul(triple,phase));
    float oldOffset=mul(numerator,divide(.0078125f,sub(32,triple)));
    float result[3];
    result[0]=add(mul(sub(parameters[0],oldOffset),smooth),oldOffset);
    result[1]=add(mul(sub(parameters[1],1280),smooth),1280);
    result[2]=mul(smooth,parameters[2]);
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int initBedrockPerlinFloatModel(int release, PerlinNoise *noise, Xoroshiro *rng)
{
    if(release!=MCBE_1_18_30 || !noise || !rng || !(rng->lo | rng->hi))
        return BEDROCK_INVALID_ARGUMENT;
    memset(noise,0,sizeof(*noise));
    // Shared helper has identical stream consumption and permutation math.
    xPerlinInit(noise,rng);
    noise->a=(float)noise->a;
    noise->b=(float)noise->b;
    noise->c=(float)noise->c;
    // Keep the shared representation's auxiliary Y cache consistent too.
    noise->h2=(uint8_t)(int)floor(noise->b);
    noise->d2=noise->b-floor(noise->b);
    double y=noise->d2;
    noise->t2=y*y*y*(y*(y*6-15)+10);
    return BEDROCK_OK;
}

static Xoroshiro namedStream(uint64_t lo, uint64_t hi, const uint64_t digest[2])
{
    Xoroshiro result={lo^digest[0],hi^digest[1]};
    if(!(result.lo | result.hi))
    {
        result.lo=UINT64_C(0x9e3779b97f4a7c15);
        result.hi=UINT64_C(0x6a09e667f3bcc909);
    }
    return result;
}

int initBedrockTerrainNoiseModel(int release, BedrockTerrainNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    const uint64_t digest[2]={UINT64_C(0x1ee555222ef96f14),UINT64_C(0xe2bedfdbebe43d33)};
    Xoroshiro root;
    xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    Xoroshiro rng=namedStream(lo,hi,digest);
    BedrockTerrainNoise result;
    memset(&result,0,sizeof(result));
    for(int group=0;group<3;group++)
    {
        BedrockTerrainPerlin *records=group==0?result.first:group==1?result.second:result.selector;
        for(int i=0;i<(group==2?8:16);i++)
            initBedrockTerrainPerlinModel(release,records+i,&rng,1,1,0,1);
    }
    *noise=result;
    return BEDROCK_OK;
}

static void initCaveSingleOctavePair(PerlinNoise pair[2], uint64_t lo, uint64_t hi,
    const uint64_t digest[2], const uint64_t octaveHash[2], int first)
{
    Xoroshiro stream=namedStream(lo,hi,digest);
    for(int half=0;half<2;half++)
    {
        uint64_t a=xNextLong(&stream),b=xNextLong(&stream);
        Xoroshiro rng=namedStream(a,b,octaveHash);
        initBedrockPerlinFloatModel(MCBE_1_18_30,pair+half,&rng);
        pair[half].amplitude=1; pair[half].lacunarity=ldexpf(1,first);
    }
}

static int sampleCaveSingleOctavePair(int release, const PerlinNoise pair[2],
    const float coordinates[3], float *output)
{
    DoublePerlinNoise dp; memset(&dp,0,sizeof(dp));
    dp.octA.octaves=(PerlinNoise*)pair; dp.octA.octcnt=1;
    dp.octB.octaves=(PerlinNoise*)pair+1; dp.octB.octcnt=1;
    float denominator=mul(.1f,2);
    volatile double normalization=(1.0/6.0)/(double)denominator;
    dp.amplitude=(float)normalization;
    return sampleBedrockDoublePerlinFloatModel(release,&dp,
        coordinates[0],coordinates[1],coordinates[2],output);
}

int initBedrockSpaghetti3DNoiseModel(int release, BedrockSpaghetti3DNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digest[4][2]={
        {UINT64_C(0xa5053f53ce3f5840),UINT64_C(0x834fa38a3ded87b7)},
        {UINT64_C(0xb9a6367335a0ceef),UINT64_C(0xd61ccfd0fac10ac3)},
        {UINT64_C(0xee4780c98d93a439),UINT64_C(0xbe45d334fdb76d2c)},
        {UINT64_C(0x897e1f20ad2d2b27),UINT64_C(0xf4142f5a58d1d5ab)}};
    static const uint64_t octaveHash[4][2]={
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)},
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)},
        {UINT64_C(0x0fd787bfbc403ec3),UINT64_C(0x74a4a31ca21b48b8)},
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)}};
    const int first[4]={-7,-7,-11,-8};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockSpaghetti3DNoise result; memset(&result,0,sizeof(result));
    for(int field=0;field<4;field++)
        initCaveSingleOctavePair(result.fields[field],lo,hi,digest[field],octaveHash[field],first[field]);
    *noise=result;
    return BEDROCK_OK;
}

int initBedrockSpaghetti2DNoiseModel(int release, BedrockSpaghetti2DNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digest[4][2]={
        {UINT64_C(0x34748c98fa19c477),UINT64_C(0x2a02051eb9e9b9cd)},
        {UINT64_C(0x29dd5fcf38d9edcd),UINT64_C(0x5bb1d7a839f6d4ab)},
        {UINT64_C(0x95e07097e4685522),UINT64_C(0x0232deaf95eb5fed)},
        {UINT64_C(0x37e5cb432b85f4c8),UINT64_C(0xe5e16b35b407aebc)}};
    static const uint64_t octaveHash[4][2]={
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)},
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)},
        {UINT64_C(0x0fd787bfbc403ec3),UINT64_C(0x74a4a31ca21b48b8)},
        {UINT64_C(0x0fd787bfbc403ec3),UINT64_C(0x74a4a31ca21b48b8)}};
    const int first[4]={-7,-8,-11,-11};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockSpaghetti2DNoise result; memset(&result,0,sizeof(result));
    for(int i=0;i<4;i++)
        initCaveSingleOctavePair(result.fields[i],lo,hi,digest[i],octaveHash[i],first[i]);
    *noise=result;
    return BEDROCK_OK;
}

static float spaghetti2DRarity(float value)
{
    return value<-.75f ? .5f : value<-.5f ? .75f : value<.5f ? 1 : value<.75f ? 2 : 3;
}

int combineBedrockSpaghetti2DModel(int release, float modulator, float thickness,
    float shape, float elevation, float y, float baseElevation, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(modulator) || !isfinite(thickness)
        || !isfinite(shape) || !isfinite(y) || !isfinite(baseElevation))
        return BEDROCK_INVALID_ARGUMENT;
    float width=add(mul(thickness,.34999996423721313f),.949999988079071f);
    float horizontal=sub(fabsf(mul(shape,spaghetti2DRarity(modulator))),
        mul(width,.08299999684095383f));
    float target=baseElevation;
    if(fabsf(sub(baseElevation,8))>FLT_EPSILON)
    {
        if(!isfinite(elevation)) return BEDROCK_INVALID_ARGUMENT;
        target=add(mul(mul(add(elevation,1),.5f),sub(8,baseElevation)),baseElevation);
    }
    float vertical=sub(fabsf(sub(target,mul(y,.125f))),width);
    float value=mul(mul(vertical,vertical),vertical);
    if(horizontal>=value) value=horizontal;
    if(value>1) value=1;
    if(value < -1) value=-1;
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int sampleBedrockSpaghetti2DModel(int release, const BedrockSpaghetti2DNoise *noise,
    const float coordinates[3], float baseElevation, float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !coordinates || !output || !isfinite(baseElevation))
        return BEDROCK_INVALID_ARGUMENT;
    float doubled[3]={add(coordinates[0],coordinates[0]),coordinates[1],add(coordinates[2],coordinates[2])};
    float modulator,thickness,shape,elevation=0;
    int status=sampleCaveSingleOctavePair(release,noise->fields[2],doubled,&modulator);
    if(status) return status;
    status=sampleCaveSingleOctavePair(release,noise->fields[3],doubled,&thickness);
    if(status) return status;
    float inverse=divide(1,spaghetti2DRarity(modulator)),pos[3];
    for(int i=0;i<3;i++) pos[i]=mul(coordinates[i],inverse);
    status=sampleCaveSingleOctavePair(release,noise->fields[0],pos,&shape);
    if(status) return status;
    if(fabsf(sub(baseElevation,8))>FLT_EPSILON)
    {
        float elevationPos[3]={coordinates[0],0,coordinates[2]};
        status=sampleCaveSingleOctavePair(release,noise->fields[1],elevationPos,&elevation);
        if(status) return status;
    }
    return combineBedrockSpaghetti2DModel(release,modulator,thickness,shape,elevation,
        coordinates[1],baseElevation,output);
}

static float spaghetti3DRarity(float value)
{
    return value<-.5f ? .75f : value<0 ? 1 : value<.5f ? 1.5f : 2;
}

int combineBedrockSpaghetti3DModel(int release, float rarityNoise,
    float thicknessNoise, float shape1, float shape2, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(rarityNoise)
        || !isfinite(thicknessNoise) || !isfinite(shape1) || !isfinite(shape2))
        return BEDROCK_INVALID_ARGUMENT;
    float rarity=spaghetti3DRarity(rarityNoise);
    float thickness=add(mul(thicknessNoise,.011500000953674316f),.07649999856948853f);
    float a=sub(fabsf(mul(shape1,rarity)),thickness);
    float b=sub(fabsf(mul(shape2,rarity)),thickness);
    float value=a>=b?a:b;
    if(value>1) value=1;
    if(value < -1) value=-1;
    *output=value;
    return BEDROCK_OK;
}

int sampleBedrockSpaghetti3DModel(int release, const BedrockSpaghetti3DNoise *noise,
    const float coordinates[3], float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !coordinates || !output)
        return BEDROCK_INVALID_ARGUMENT;
    float rarityPos[3]={add(coordinates[0],coordinates[0]),coordinates[1],add(coordinates[2],coordinates[2])};
    float rarity,thickness,shape1,shape2;
    int status=sampleCaveSingleOctavePair(release,noise->fields[2],rarityPos,&rarity);
    if(status) return status;
    status=sampleCaveSingleOctavePair(release,noise->fields[3],coordinates,&thickness);
    if(status) return status;
    float inverse=divide(1,spaghetti3DRarity(rarity)),shapePos[3];
    for(int i=0;i<3;i++) shapePos[i]=mul(coordinates[i],inverse);
    status=sampleCaveSingleOctavePair(release,noise->fields[1],shapePos,&shape2);
    if(status) return status;
    status=sampleCaveSingleOctavePair(release,noise->fields[0],shapePos,&shape1);
    if(status) return status;
    return combineBedrockSpaghetti3DModel(release,rarity,thickness,shape1,shape2,output);
}

static void initCaveOctaveField(PerlinNoise *records, uint64_t lo, uint64_t hi,
    const uint64_t digest[2], int first, const float *amplitudes, int length)
{
    // MD5 big-endian halves of octave_-8..octave_1.
    static const uint64_t hashes[10][2]={
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)},
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)},
        {UINT64_C(0xe51c98ce7d1de664),UINT64_C(0x5f9478a733040c45)},
        {UINT64_C(0x6d7b49e7e429850a),UINT64_C(0x2e3063c622a24777)},
        {UINT64_C(0xbd90d5377ba1b762),UINT64_C(0xc07317d419a7548d)},
        {UINT64_C(0x53d39c6752dac858),UINT64_C(0xbcd1c5a80ab65b3e)},
        {UINT64_C(0xb4a24d7a84e7677b),UINT64_C(0x023ff9668e89b5c4)},
        {UINT64_C(0xdffa22b534c5f608),UINT64_C(0xb9b67517d3665ca9)},
        {UINT64_C(0xd50708086cef4d7c),UINT64_C(0x6e1651ecc7f43309)},
        {UINT64_C(0x0398cb4009cd6fdb),UINT64_C(0x01dc5b7dc977a2ec)}};
    Xoroshiro field=namedStream(lo,hi,digest);
    int used=0;
    for(int half=0;half<2;half++)
    {
        uint64_t a=xNextLong(&field),b=xNextLong(&field);
        for(int i=0;i<length;i++)
        {
            if(amplitudes[i]==0) continue;
            Xoroshiro rng=namedStream(a,b,hashes[first+i+8]);
            PerlinNoise *p=records+used++;
            initBedrockPerlinFloatModel(MCBE_1_18_30,p,&rng);
            p->amplitude=mul(divide((float)(1U<<(length-1-i)),(float)((1U<<length)-1)),amplitudes[i]);
            p->lacunarity=ldexpf(1,first+i);
        }
    }
}

int combineBedrockLegacyMesaPillarModel(int release,float surface,float pillar,float roof,float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(surface) || !isfinite(pillar) || !isfinite(roof)
        || fabsf(surface)>32768 || fabsf(pillar)>32768 || fabsf(roof)>32768)
        return BEDROCK_INVALID_ARGUMENT;
    float value=pillar<fabsf(surface)?pillar:fabsf(surface),result=0;
    if(value>0)
    {
        float cap=add(ceilf(mul(fabsf(roof),50)),14);
        float shape=mul(mul(value,value),2.5f);
        result=add(cap<shape?cap:shape,64);
    }
    *output=result;return BEDROCK_OK;
}

int combineBedrockMesaPillar118Model(int release,float surface,float pillar,float roof,float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(surface) || !isfinite(pillar) || !isfinite(roof)
        || fabsf(surface)>32768 || fabsf(pillar)>32768 || fabsf(roof)>32768) return BEDROCK_INVALID_ARGUMENT;
    float a=fabsf(mul(surface,8.25f)),b=mul(pillar,15);
    float value=a<b?a:b,height=0;
    if(value>0)
    {
        float cap=add(ceilf(mul(fabsf(mul(roof,1.5f)),50)),24);
        float squared=mul(mul(value,value),2.5f);
        height=add(cap<squared?cap:squared,64);
    }
    *output=height;return BEDROCK_OK;
}

int applyBedrockLegacyMesaSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *c,
    const BedrockMesaSurfaceStates118 *s,const uint8_t bands[64],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,float pillarHeight,int hasForest,
    BedrockRandom *rng,uint32_t *output,int *thickness)
{
    if(release!=MCBE_1_18_30 || !c || !c->facts || !c->stateCount || !s || !bands
        || !column || !rng || !output || !thickness || !height || height>32768
        || c->lowerScanBound < -1
        || c->seaLevel < -32768 || c->seaLevel>32767 || (unsigned)hasForest>1
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768
        || !isfinite(bandNoise) || fabsf(bandNoise)>32768
        || !isfinite(pillarHeight) || pillarHeight<0 || pillarHeight>32768)
        return BEDROCK_INVALID_ARGUMENT;
    const uint32_t required[]={s->air,s->stone,s->bedrock,s->clay,s->hardClay,s->grass,s->dirtVariant1};
    for(size_t i=0;i<sizeof(required)/sizeof(*required);i++)
        if(required[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<16;i++) if(s->colors[i]!=UINT32_MAX && s->colors[i]>=c->stateCount)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<64;i++) if(bands[i]>16) return BEDROCK_INVALID_ARGUMENT;
    const int usedMaterials[]={0,1,3};
    for(int i=0;i<3;i++) if(c->materials.states[usedMaterials[i]]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<height;i++) if(column[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    float scaled=mul(surfaceNoise,.3333333432674408f);
    int depth=(int)add(add(mul(bedrockNextFloat(&stream),.25f),scaled),3);
    int positive=cosf(mul(scaled,3.1415927410125732f))>0;
    uint32_t *blocks=malloc(height*sizeof(*blocks));if(!blocks) return BEDROCK_OUT_OF_MEMORY;
    memcpy(blocks,column,height*sizeof(*blocks));
    int remaining=-1,processed=0,top=0;
    int fillBelow=c->lowerScanBound >= (int)height-1 ? 0 : c->lowerScanBound-35+(int)pillarHeight;
    uint32_t clay=s->clay,filler=c->materials.states[1];
    for(int y=(int)height-1;y>c->lowerScanBound;y--)
    {
        uint32_t state=blocks[y];const BedrockSurfaceBlockFacts *f=c->facts+state;
        if(f->type==c->facts[s->bedrock].type) break;
        int filled=0;
        if((f->materialKind==0 || f->materialKind==5) && y<fillBelow)
        { blocks[y]=state=s->stone;filled=1; }
        if(processed>=15) continue;
        f=c->facts+state;
        if(f->type==c->facts[s->air].type) { remaining=-1;continue; }
        if(f->type!=c->facts[s->stone].type) continue;
        int color=-1;
        if(remaining==-1)
        {
            top=0;
            if(depth<=0) filler=c->materials.states[3];
            else if(y>=c->seaLevel-4 && y<=c->seaLevel+1) filler=c->materials.states[1];
            remaining=depth+(y>c->seaLevel?y-c->seaLevel:0);
            if(y>=c->seaLevel-1)
            {
                if(hasForest && y>c->seaLevel+23+depth*2) blocks[y]=positive?s->dirtVariant1:s->grass;
                else if(y>c->seaLevel+3+depth)
                {
                    color=1;
                    if(y>=c->seaLevel+1 && y<=c->seaLevel+64)
                    {
                        if(positive) color=16;
                        else
                        {
                            uint8_t chosen;
                            if(selectBedrockLegacyMesaBandModel(release,bands,y,bandNoise,&chosen)) goto invalid;
                            color=chosen;
                        }
                    }
                }
                else { blocks[y]=c->materials.states[0];top=1; }
            }
            else if(filler==clay) color=1;
            else blocks[y]=filler;
        }
        else if(remaining>0)
        {
            remaining--;color=1;
            if(!top)
            {
                uint8_t chosen;
                if(selectBedrockLegacyMesaBandModel(release,bands,y,bandNoise,&chosen)) goto invalid;
                color=chosen;
            }
        }
        if(color>=16) blocks[y]=s->hardClay;
        else if(color>=0)
        {
            if(s->colors[color]!=UINT32_MAX) clay=s->colors[color];
            blocks[y]=clay;
        }
        if(!filled) processed++;
    }
    memcpy(output,blocks,height*sizeof(*blocks));free(blocks);*rng=stream;*thickness=depth;
    return BEDROCK_OK;
invalid:
    free(blocks);return BEDROCK_INVALID_ARGUMENT;
}

int applyBedrockMesaSurfaceColumn118Model(int release,const BedrockSurfaceColumnContext *c,
    const BedrockMesaSurfaceStates118 *s,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,int pillarCeiling,int hasForest,
    BedrockRandom *rng,uint32_t *output,int *thickness)
{
    if(release!=MCBE_1_18_30 || !c || !s || !bands || !column || !rng || !output || !thickness
        || !c->facts || !c->stateCount || !height || height>32768 || (unsigned)hasForest>1
        || c->lowerScanBound<0
        || c->seaLevel < -32768 || c->seaLevel>32767
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768
        || !isfinite(bandNoise) || fabsf(bandNoise)>32768) return BEDROCK_INVALID_ARGUMENT;
    uint32_t tokens[]={s->air,s->stone,s->bedrock,s->clay,s->hardClay,s->grass,s->dirtVariant1,
        c->materials.states[0],c->materials.states[1],c->materials.states[3]};
    for(size_t i=0;i<sizeof(tokens)/sizeof(*tokens);i++) if(tokens[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<16;i++) if(s->colors[i]!=UINT32_MAX && s->colors[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<192;i++) if(bands[i]>16) return BEDROCK_INVALID_ARGUMENT;
    for(size_t i=0;i<height;i++) if(column[i]>=c->stateCount) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom stream=*rng;
    float scaled=mul(surfaceNoise,.3333333432674408f);
    int depth=(int)add(mul(bedrockNextFloat(&stream),.25f),add(scaled,3));
    int positive=cosf(mul(scaled,3.1415927410125732f))>0;
    uint32_t *blocks=malloc(height*sizeof(*blocks));if(!blocks) return BEDROCK_OUT_OF_MEMORY;
    memcpy(blocks,column,height*sizeof(*blocks));
    int abort=0;
    for(int y=(int)height-1;y>=c->lowerScanBound;y--)
    {
        if(c->facts[blocks[y]].aboveGapFlag) { abort=1;break; }
        if(blocks[y]!=s->air) break;
    }
    int remaining=-1,seen=0,processed=0,top=0;
    uint32_t clay=s->clay,filler=c->materials.states[1];
    if(!abort) for(int y=(int)height-1;y>=c->lowerScanBound;y--)
    {
        uint32_t state=blocks[y];const BedrockSurfaceBlockFacts *f=c->facts+state;
        if(f->type==c->facts[s->bedrock].type) break;
        int filled=0;
        if(f->materialKind==0)
        {
            if(y<=pillarCeiling && !seen) { blocks[y]=state=s->stone;filled=1; }
        }
        else seen=1;
        if(processed>=15) continue;
        f=c->facts+state;
        if(f->type==c->facts[s->air].type) { remaining=-1;continue; }
        if(f->type!=c->facts[s->stone].type) continue;
        if(remaining==-1)
        {
            top=0;
            if(depth<=0) filler=c->materials.states[3];
            else if(y>=c->seaLevel-4 && y<=c->seaLevel+1) filler=c->materials.states[1];
            remaining=depth+(y>c->seaLevel?y-c->seaLevel:0);
            if(y>=c->seaLevel-1)
            {
                if(hasForest && y>c->seaLevel+33+depth*2) blocks[y]=positive?s->dirtVariant1:s->grass;
                else if(y>c->seaLevel+10+depth)
                {
                    uint8_t color=1;
                    if(y>=c->seaLevel+1 && y<=c->seaLevel+192)
                    {
                        if(positive) color=16;
                        else selectBedrockMesaBand118Model(release,bands,y,bandNoise,&color);
                    }
                    if(color>=16) blocks[y]=s->hardClay;
                    else { if(s->colors[color]!=UINT32_MAX) clay=s->colors[color];blocks[y]=clay; }
                }
                else { blocks[y]=c->materials.states[0];top=1; }
            }
            else if(filler==clay)
            { if(s->colors[1]!=UINT32_MAX) clay=s->colors[1];blocks[y]=clay; }
            else blocks[y]=filler;
        }
        else if(remaining>0)
        {
            remaining--;uint8_t color=1;
            if(!top) selectBedrockMesaBand118Model(release,bands,y,bandNoise,&color);
            if(color>=16) blocks[y]=s->hardClay;
            else { if(s->colors[color]!=UINT32_MAX) clay=s->colors[color];blocks[y]=clay; }
        }
        if(!filled) processed++;
    }
    memcpy(output,blocks,height*sizeof(*blocks));free(blocks);*rng=stream;*thickness=depth;
    return BEDROCK_OK;
}

int applyBedrockSampledLegacyMesaSurfaceColumnModel(int release,const BedrockLegacyMesaSurface *surface,
    int x,int z,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint32_t *column,size_t height,
    float surfaceNoise,int hasForest,BedrockRandom *rng,uint32_t *output,int *thickness)
{
    if(release!=MCBE_1_18_30 || !surface || x < -30000000 || x>30000000
        || z < -30000000 || z>30000000 || (unsigned)brycePillars>1
        || !isfinite(surfaceNoise) || fabsf(surfaceNoise)>32768) return BEDROCK_INVALID_ARGUMENT;
    float band,pillarHeight=0;
    int status=sampleBedrockLegacyMesaNoiseModel(release,surface,2,
        mul((float)x,.001953125f),mul((float)z,.001953125f),&band);
    if(!status && brycePillars)
    {
        float pillar,roof=0;
        status=sampleBedrockLegacyMesaNoiseModel(release,surface,0,mul((float)x,.25f),mul((float)z,.25f),&pillar);
        if(!status && pillar>0 && fabsf(surfaceNoise)>0)
            status=sampleBedrockLegacyMesaNoiseModel(release,surface,1,
                mul((float)x,.001953125f),mul((float)z,.001953125f),&roof);
        if(!status) status=combineBedrockLegacyMesaPillarModel(release,surfaceNoise,pillar,roof,&pillarHeight);
    }
    if(status) return status;
    return applyBedrockLegacyMesaSurfaceColumnModel(release,context,states,surface->bands,column,height,
        surfaceNoise,band,pillarHeight,hasForest,rng,output,thickness);
}

int applyBedrockSampledMesaSurfaceColumn118Model(int release,const BedrockMesaNoise118 *noise,
    int x,int z,int bufferMinY,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,int hasForest,BedrockRandom *rng,uint32_t *output,int *thickness)
{
    if(release!=MCBE_1_18_30 || !noise || x < -30000000 || x>30000000
        || z < -30000000 || z>30000000 || bufferMinY < -32768 || bufferMinY>32767
        || (unsigned)brycePillars>1) return BEDROCK_INVALID_ARGUMENT;
    float bandNoise,pillarHeight=0;
    int status=sampleBedrockMesaNoise118Model(release,noise,0,(float)x,0,(float)z,&bandNoise);
    if(status) return status;
    if(brycePillars)
    {
        float surface,pillar,roof=0;
        status=sampleBedrockMesaNoise118Model(release,noise,1,(float)x,0,(float)z,&surface);
        if(!status) status=sampleBedrockMesaNoise118Model(release,noise,2,mul((float)x,.2f),0,mul((float)z,.2f),&pillar);
        if(!status && fabsf(mul(surface,8.25f))>0 && mul(pillar,15)>0)
            status=sampleBedrockMesaNoise118Model(release,noise,3,mul((float)x,.75f),0,mul((float)z,.75f),&roof);
        if(!status) status=combineBedrockMesaPillar118Model(release,surface,pillar,roof,&pillarHeight);
        if(status) return status;
    }
    if(!isfinite(pillarHeight) || pillarHeight>INT32_MAX-32768.0f) return BEDROCK_INVALID_ARGUMENT;
    int relative=(int)floorf(pillarHeight)-bufferMinY;
    return applyBedrockMesaSurfaceColumn118Model(release,context,states,bands,column,height,
        surfaceNoise,bandNoise,relative,hasForest,rng,output,thickness);
}

int initBedrockMesaNoise118Model(int release,uint32_t seed,BedrockMesaNoise118 *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digest[4][2]={
        {UINT64_C(0x64b4c74e13c7f75e),UINT64_C(0x9adbd23210c35425)},
        {UINT64_C(0xfcf6fc6970f25434),UINT64_C(0x734c6bec840906c7)},
        {UINT64_C(0xbb4375a497aa6bbc),UINT64_C(0x2f58a6a3242fc1dd)},
        {UINT64_C(0x6c2ff8dd7d6714af),UINT64_C(0x3f5f14fd315e519d)}};
    static const int first[]={-8,-6,-2,-8},length[]={1,3,4,1};
    const float amplitudes[]={1,1,1,1};
    int64_t signedSeed=seed<=INT32_MAX?(int64_t)seed:(int64_t)seed-INT64_C(4294967296);
    Xoroshiro root;xSetSeed(&root,(uint64_t)signedSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockMesaNoise118 result;memset(&result,0,sizeof(result));
    for(int i=0;i<4;i++) initCaveOctaveField(result.fields[i],lo,hi,digest[i],first[i],amplitudes,length[i]);
    *output=result;return BEDROCK_OK;
}

int sampleBedrockMesaNoise118Model(int release,const BedrockMesaNoise118 *noise,int field,
    float x,float y,float z,float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !output || (unsigned)field>3) return BEDROCK_INVALID_ARGUMENT;
    const int counts[]={1,3,4,1};int count=counts[field];
    DoublePerlinNoise dp;memset(&dp,0,sizeof(dp));
    dp.octA.octaves=(PerlinNoise*)noise->fields[field];dp.octA.octcnt=count;
    dp.octB.octaves=(PerlinNoise*)noise->fields[field]+count;dp.octB.octcnt=count;
    float denominator=mul(.1f,add(1,divide(1,(float)count)));
    volatile double normalized=(1.0/6.0)/(double)denominator;
    dp.amplitude=(float)normalized;
    return sampleBedrockDoublePerlinFloatModel(release,&dp,x,y,z,output);
}

int initBedrockCaveBodyNoiseModel(int release, BedrockCaveBodyNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    const uint64_t digest[3][2]={
        {UINT64_C(0xf1008a17493d9a65),UINT64_C(0xbd1ce09e8bc70ea0)},
        {UINT64_C(0x4dfe67be2ef51a83),UINT64_C(0x5a4ae8c4423e7206)},
        {UINT64_C(0xb159093bc7baaa50),UINT64_C(0x53abc45424417c20)}};
    const float entrance[3]={.4f,.5f,1},cheese[9]={.5f,1,2,1,2,1,0,2,0};
    const uint64_t octave8[2]={UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockCaveBodyNoise result; memset(&result,0,sizeof(result));
    initCaveOctaveField(result.entrance,lo,hi,digest[0],-7,entrance,3);
    initCaveSingleOctavePair(result.layer,lo,hi,digest[1],octave8,-8);
    initCaveOctaveField(result.cheese,lo,hi,digest[2],-8,cheese,9);
    *noise=result;
    return BEDROCK_OK;
}

int sampleBedrockCaveBodyNoiseModel(int release, const BedrockCaveBodyNoise *noise,
    int field, const float coordinates[3], float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !coordinates || !output || (unsigned)field>2)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++) if(!isfinite(coordinates[i])) return BEDROCK_INVALID_ARGUMENT;
    const PerlinNoise *records=field==0?noise->entrance:field==1?noise->layer:noise->cheese;
    int count=field==0?3:field==1?1:7,span=field==0?3:field==1?1:8;
    DoublePerlinNoise dp; memset(&dp,0,sizeof(dp));
    dp.octA.octaves=(PerlinNoise*)records; dp.octA.octcnt=count;
    dp.octB.octaves=(PerlinNoise*)records+count; dp.octB.octcnt=count;
    float denominator=mul(.1f,add(1,divide(1,(float)span)));
    volatile double normalized=(1.0/6.0)/(double)denominator;
    dp.amplitude=(float)normalized;
    float pos[3]={coordinates[0],coordinates[1],coordinates[2]};
    if(field==BEDROCK_CAVE_ENTRANCE)
    { pos[0]=mul(pos[0],.75f); pos[1]=mul(pos[1],.5f); pos[2]=mul(pos[2],.75f); }
    else pos[1]=mul(pos[1],field==BEDROCK_CAVE_LAYER?8:.6666666865348816f);
    float value;
    int status=sampleBedrockDoublePerlinFloatModel(release,&dp,pos[0],pos[1],pos[2],&value);
    if(status) return status;
    if(field==BEDROCK_CAVE_ENTRANCE)
    {
        float t=mul(sub(coordinates[1],-10),.025f),fade=0;
        if(t<0) fade=.3f;
        else if(t<=1) fade=sub(.3f,mul(t,.3f));
        value=add(add(value,fade),.37f);
    }
    else if(field==BEDROCK_CAVE_CHEESE)
    {
        value=add(value,.27f);
        if(value>1) value=1;
        if(value < -1) value=-1;
    }
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int initBedrockPillarNoiseModel(int release, BedrockPillarNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    const uint64_t digest[3][2]={
        {UINT64_C(0xd4defd1400fa5347),UINT64_C(0xccb6785451feaa1c)},
        {UINT64_C(0x8ddd6be7cd4b24d0),UINT64_C(0x0485e8665333197a)},
        {UINT64_C(0x1a28cb2542f8308d),UINT64_C(0xc4bba10b7fc7168c)}};
    const uint64_t octave8[2]={UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)};
    const float amplitudes[2]={1,1};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockPillarNoise result; memset(&result,0,sizeof(result));
    initCaveOctaveField(result.pillar,lo,hi,digest[0],-7,amplitudes,2);
    initCaveSingleOctavePair(result.rarity,lo,hi,digest[1],octave8,-8);
    initCaveSingleOctavePair(result.thickness,lo,hi,digest[2],octave8,-8);
    *noise=result;
    return BEDROCK_OK;
}

int combineBedrockPillarModel(int release, float pillar, float rarity,
    float thickness, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(pillar) || !isfinite(rarity)
        || !isfinite(thickness)) return BEDROCK_INVALID_ARGUMENT;
    float r=mul(add(rarity,1),.5f); r=add(r,r);
    float width=mul(add(thickness,1),.55f);
    float cube=mul(mul(width,width),width);
    float doubled=add(pillar,pillar);
    float value=mul(cube,sub(doubled,r));
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value>.03f ? value : -FLT_MAX;
    return BEDROCK_OK;
}

int sampleBedrockPillarModel(int release, const BedrockPillarNoise *noise,
    const float coordinates[3], float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !coordinates || !output)
        return BEDROCK_INVALID_ARGUMENT;
    float rarity,thickness,pillar;
    int status=sampleCaveSingleOctavePair(release,noise->rarity,coordinates,&rarity);
    if(status) return status;
    status=sampleCaveSingleOctavePair(release,noise->thickness,coordinates,&thickness);
    if(status) return status;
    DoublePerlinNoise dp; memset(&dp,0,sizeof(dp));
    dp.octA.octaves=(PerlinNoise*)noise->pillar; dp.octA.octcnt=2;
    dp.octB.octaves=(PerlinNoise*)noise->pillar+2; dp.octB.octcnt=2;
    float denominator=mul(.1f,add(1,divide(1,2)));
    volatile double normalized=(1.0/6.0)/(double)denominator;
    dp.amplitude=(float)normalized;
    status=sampleBedrockDoublePerlinFloatModel(release,&dp,
        mul(coordinates[0],25),mul(coordinates[1],.3f),mul(coordinates[2],25),&pillar);
    if(status) return status;
    return combineBedrockPillarModel(release,pillar,rarity,thickness,output);
}

int initBedrockCaveNoiseModel(int release, BedrockCaveNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    BedrockCaveNoise result;
    memset(&result,0,sizeof(result));
    initBedrockCaveRoughnessNoiseModel(release,&result.roughness,worldSeed);
    initBedrockSpaghetti3DNoiseModel(release,&result.spaghetti3D,worldSeed);
    initBedrockSpaghetti2DNoiseModel(release,&result.spaghetti2D,worldSeed);
    initBedrockCaveBodyNoiseModel(release,&result.body,worldSeed);
    initBedrockPillarNoiseModel(release,&result.pillars,worldSeed);
    *noise=result;
    return BEDROCK_OK;
}

int sampleBedrockCaveDensityModel(int release, const BedrockCaveNoise *noise,
    const float coordinates[3], int16_t heightBias, float density, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(density)) return BEDROCK_INVALID_ARGUMENT;
    if(density < -150) { *output=density; return BEDROCK_OK; }
    if(!noise || !coordinates) return BEDROCK_INVALID_ARGUMENT;
    BedrockCaveTerms terms={0};
    int status=sampleBedrockCaveRoughnessModel(release,&noise->roughness,coordinates,&terms.roughness);
    if(status) return status;
    status=sampleBedrockSpaghetti3DModel(release,&noise->spaghetti3D,coordinates,&terms.spaghetti3D);
    if(status) return status;
    status=sampleBedrockCaveBodyNoiseModel(release,&noise->body,BEDROCK_CAVE_ENTRANCE,coordinates,&terms.entrances);
    if(status) return status;
    if(density>=200)
    {
        status=sampleBedrockCaveBodyNoiseModel(release,&noise->body,BEDROCK_CAVE_CHEESE,coordinates,&terms.cheese);
        if(status) return status;
        status=sampleBedrockCaveBodyNoiseModel(release,&noise->body,BEDROCK_CAVE_LAYER,coordinates,&terms.layerNoise);
        if(status) return status;
        status=sampleBedrockSpaghetti2DModel(release,&noise->spaghetti2D,coordinates,
            mul((float)heightBias,.125f),&terms.spaghetti2D);
        if(status) return status;
        status=sampleBedrockPillarModel(release,&noise->pillars,coordinates,&terms.pillars);
        if(status) return status;
    }
    return shapeBedrockCaveDensityModel(release,density,128,&terms,output);
}

int shapeBedrockCaveGridModel(int release, const BedrockCaveNoise *noise,
    int chunkX, int chunkZ, int16_t heightBias, const float *density,
    float *output, size_t capacity)
{
    if(release!=MCBE_1_18_30 || !density || !output || capacity<1025
        || chunkX < -1875000 || chunkX > 1875000 || chunkZ < -1875000 || chunkZ > 1875000)
        return BEDROCK_INVALID_ARGUMENT;
    int originY=heightBias/8-(heightBias<0 && heightBias%8!=0);
    float originX=(float)(chunkX*4),originZ=(float)(chunkZ*4),baseY=(float)originY;
    float result[1025];
    for(int x=0;x<5;x++) for(int z=0;z<5;z++) for(int y=0;y<41;y++)
    {
        float coordinates[3]={mul(add((float)x,originX),4),
            mul(add(baseY,(float)y),8),mul(add((float)z,originZ),4)};
        int i=(x*5+z)*41+y;
        int status=sampleBedrockCaveDensityModel(release,noise,coordinates,heightBias,density[i],result+i);
        if(status) return status;
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int initBedrockDensityNoiseModel(int release, BedrockDensityNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    // Interior pointers are initialized directly at the caller's final address.
    setupBedrockGenerator(&noise->generator,release,0);
    applyBedrockSeed(&noise->generator,DIM_OVERWORLD,worldSeed);
    initBedrockJaggedNoiseModel(release,&noise->jagged,worldSeed);
    noise->jaggedSpline=createBedrockJaggednessSplineModel(&noise->jaggedStorage);
    initBedrockTerrainNoiseModel(release,&noise->terrain,worldSeed);
    initBedrockCaveNoiseModel(release,&noise->caves,worldSeed);
    initBedrockBlendingNoiseModel(release,&noise->blending,worldSeed);
    return BEDROCK_OK;
}

int sampleBedrockRawDensityGridModel(int release, const BedrockDensityNoise *noise,
    int chunkX, int chunkZ, int16_t bottom, int16_t top,
    const BedrockTerrainColumnBlend *blends, const BedrockCachedDensityEntry *entries,
    float *output, size_t capacity)
{
    if(release!=MCBE_1_18_30 || !noise || !output || capacity<1025
        || noise->generator.release!=release || noise->generator.dimension!=DIM_OVERWORLD)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockTerrainColumnGrid columns;
    BedrockTerrainDensityInputs inputs;
    float result[1025];
    int status=sampleBedrockTerrainColumnGridModel(&noise->generator,&noise->jagged,
        noise->jaggedSpline,chunkX,chunkZ,blends,&noise->blending,&columns);
    if(status) return status;
    status=sampleBedrockTerrainDensityInputsModel(release,&noise->terrain,chunkX,chunkZ,bottom,&inputs);
    if(status) return status;
    status=combineBedrockTerrainDensityGridModel(release,&inputs,&columns,chunkX,chunkZ,bottom,result,1025);
    if(status) return status;
    status=shapeBedrockCaveGridModel(release,&noise->caves,chunkX,chunkZ,bottom,result,result,1025);
    if(status) return status;
    return finishBedrockDensityGridModel(release,result,bottom,top,entries,output,capacity);
}

int initBedrockNoodleNoiseModel(int release, BedrockNoodleNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digest[4][2]={
        {UINT64_C(0xd23ce12b0c37e44b),UINT64_C(0x66b1fdfbf6a474f3)},
        {UINT64_C(0x2fa49bbe949d4212),UINT64_C(0x5f82c95251d19891)},
        {UINT64_C(0x86172ac1315f6026),UINT64_C(0x4a664470c7d7205f)},
        {UINT64_C(0xeb232b4b89fdde91),UINT64_C(0x031ee565ead84e5c)}};
    const uint64_t hashes[2][2]={
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)},
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)}};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockNoodleNoise result; memset(&result,0,sizeof(result));
    for(int i=0;i<4;i++)
        initCaveSingleOctavePair(result.fields[i],lo,hi,digest[i],hashes[i>=2],i>=2?-7:-8);
    *noise=result;
    return BEDROCK_OK;
}

int sampleBedrockNoodleNoiseModel(int release, const BedrockNoodleNoise *noise,
    const float coordinates[3], float density, float output[4])
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(density)) return BEDROCK_INVALID_ARGUMENT;
    float result[4]={1,1,1,1};
    if(density>=-150)
    {
        if(!noise || !coordinates) return BEDROCK_INVALID_ARGUMENT;
        float scaled[3];
        for(int d=0;d<3;d++) scaled[d]=mul(coordinates[d],2.6666667461395264f);
        for(int i=0;i<4;i++)
        {
            int status=sampleCaveSingleOctavePair(release,noise->fields[i],i>=2?scaled:coordinates,result+i);
            if(status) return status;
            if(result[i]>1) result[i]=1;
            if(result[i]<-1) result[i]=-1;
        }
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockBlockDensityGridModel(int release, const BedrockDensityNoise *noise,
    const BedrockNoodleNoise *noodle, int chunkX, int chunkZ,
    int16_t bottom, int16_t top, const BedrockTerrainColumnBlend *blends,
    const BedrockCachedDensityEntry *entries, BedrockBlockDensityGrid *output)
{
    if (!output || !noodle) return BEDROCK_INVALID_ARGUMENT;
    BedrockBlockDensityGrid result;
    int status = sampleBedrockRawDensityGridModel(release,noise,chunkX,chunkZ,
        bottom,top,blends,entries,result.raw,1025);
    if (status) return status;
    int baseY = bottom / 8 - (bottom % 8 < 0);
    for (int x=0; x<5; x++) for (int z=0; z<5; z++) for (int y=0; y<41; y++)
    {
        int i=(x*5+z)*41+y;
        float p[3]={mul(add((float)x,(float)(chunkX*4)),4),
            mul(add((float)baseY,(float)y),8),
            mul(add((float)z,(float)(chunkZ*4)),4)};
        float fields[4];
        status=sampleBedrockNoodleNoiseModel(release,noodle,p,result.raw[i],fields);
        if (status) return status;
        for (int f=0; f<4; f++) result.noodle[f][i]=fields[f];
    }
    result.heightBias=bottom;
    memcpy(output,&result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockBlockDensityModel(int release, const BedrockBlockDensityGrid *grid,
    int localX, int localY, int localZ, float *output)
{
    if (!grid || !output) return BEDROCK_INVALID_ARGUMENT;
    float raw, fields[4];
    int status=interpolateBedrockDensityGridModel(release,grid->raw,localX,localY,localZ,&raw);
    if (status) return status;
    for (int f=0; f<4; f++)
    {
        status=interpolateBedrockDensityGridModel(release,grid->noodle[f],localX,localY,localZ,fields+f);
        if (status) return status;
    }
    int blockY=(grid->heightBias/8-(grid->heightBias%8<0))*8+localY;
    return applyBedrockNoodleDensityModel(release,raw,blockY,grid->heightBias,fields,output);
}

int initBedrockOreNoiseModel(int release, BedrockOreNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digests[4][2]={
        {UINT64_C(7748099570268139889),UINT64_C(15600382243457734180)},
        {UINT64_C(5537411705652647497),UINT64_C(14832111794027820525)},
        {UINT64_C(7720896042651600585),UINT64_C(12540131182595714753)},
        {UINT64_C(11262595240165106875),UINT64_C(13644046979728391006)}};
    static const uint64_t hashes[2][2]={
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)},
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)}};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockOreNoise result; memset(&result,0,sizeof(result));
    for(int i=0;i<3;i++)
        initCaveSingleOctavePair(result.fields[i],lo,hi,digests[i],hashes[i?1:0],i?-7:-8);
    const float amplitude[1]={1};
    initCaveOctaveField(result.fields[3],lo,hi,digests[3],-5,amplitude,1);
    const uint64_t factoryDigest[2]={UINT64_C(11207227798492025197),UINT64_C(3091299299654006625)};
    Xoroshiro factoryStream=namedStream(lo,hi,factoryDigest);
    result.factory[0]=xNextLong(&factoryStream);
    result.factory[1]=xNextLong(&factoryStream);
    *noise=result;
    return BEDROCK_OK;
}

static int sampleOreField(int release, const BedrockOreNoise *noise,
    const float coordinates[3], int field, float *output)
{
    const float scales[4]={1.5f,4,4,1};
    float p[3],result;
    for(int d=0;d<3;d++) p[d]=mul(coordinates[d],scales[field]);
    int status=sampleCaveSingleOctavePair(release,noise->fields[field],p,&result);
    if(status) return status;
    if(result>1) result=1;
    if(result<-1) result=-1;
    *output=result;
    return BEDROCK_OK;
}

int sampleBedrockOreNoiseModel(int release, const BedrockOreNoise *noise,
    const float coordinates[3], float output[4])
{
    if(release!=MCBE_1_18_30 || !noise || !coordinates || !output)
        return BEDROCK_INVALID_ARGUMENT;
    float result[4];
    for(int i=0;i<4;i++)
    {
        int status=sampleOreField(release,noise,coordinates,i,result+i);
        if(status) return status;
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockOreGridModel(int release, const BedrockOreNoise *noise,
    int chunkX, int chunkZ, int16_t heightBias, const float density[1025],
    float output[3][1025])
{
    if(release!=MCBE_1_18_30 || !density || !output || chunkX < -1875000 || chunkX>1875000
        || chunkZ < -1875000 || chunkZ>1875000) return BEDROCK_INVALID_ARGUMENT;
    float result[3][1025];
    int baseY=heightBias/8-(heightBias%8<0);
    for(int x=0;x<5;x++) for(int z=0;z<5;z++) for(int y=0;y<41;y++)
    {
        int i=(x*5+z)*41+y;
        if(!isfinite(density[i])) return BEDROCK_INVALID_ARGUMENT;
        for(int f=0;f<3;f++) result[f][i]=1;
        if(density[i]<-150) continue;
        if(!noise) return BEDROCK_INVALID_ARGUMENT;
        float p[3]={mul(add((float)x,(float)(chunkX*4)),4),
            mul(add((float)baseY,(float)y),8),mul(add((float)z,(float)(chunkZ*4)),4)};
        for(int f=0;f<3;f++)
        {
            int status=sampleOreField(release,noise,p,f,&result[f][i]);
            if(status) return status;
        }
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockSolidDensityGridModel(int release, const BedrockDensityNoise *noise,
    const BedrockNoodleNoise *noodle, const BedrockOreNoise *ore,
    int chunkX, int chunkZ, int16_t bottom, int16_t top,
    const BedrockTerrainColumnBlend *blends, const BedrockCachedDensityEntry *entries,
    BedrockSolidDensityGrid *output)
{
    if(!output || !ore) return BEDROCK_INVALID_ARGUMENT;
    BedrockSolidDensityGrid result;
    int status=sampleBedrockBlockDensityGridModel(release,noise,noodle,chunkX,chunkZ,
        bottom,top,blends,entries,&result.density);
    if(status) return status;
    status=sampleBedrockOreGridModel(release,ore,chunkX,chunkZ,bottom,result.density.raw,result.ore);
    if(status) return status;
    result.chunkX=chunkX; result.chunkZ=chunkZ;
    memcpy(output,&result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockSolidDensityModel(int release, const BedrockSolidDensityGrid *grid,
    const BedrockOreNoise *ore, int localX, int localY, int localZ,
    float *density, int *oreChoice)
{
    if(!grid || !density || !oreChoice || grid->chunkX < -1875000 || grid->chunkX>1875000
        || grid->chunkZ < -1875000 || grid->chunkZ>1875000) return BEDROCK_INVALID_ARGUMENT;
    float value;
    int status=sampleBedrockBlockDensityModel(release,&grid->density,localX,localY,localZ,&value);
    if(status) return status;
    int choice=0;
    if(value>0)
    {
        if(!ore) return BEDROCK_INVALID_ARGUMENT;
        float fields[3],gap;
        for(int f=0;f<3;f++)
        {
            status=interpolateBedrockDensityGridModel(release,grid->ore[f],localX,localY,localZ,fields+f);
            if(status) return status;
        }
        int x=grid->chunkX*16+localX,z=grid->chunkZ*16+localZ;
        int bias=grid->density.heightBias;
        int y=(bias/8-(bias%8<0))*8+localY;
        float p[3]={(float)x,(float)y,(float)z};
        status=sampleOreField(release,ore,p,3,&gap);
        if(status) return status;
        const int bounds[2][2]={{0,50},{-60,-8}};
        status=selectBedrockOreVeinModel(release,ore->factory,bounds,x,y,z,fields,gap,&choice);
        if(status) return status;
    }
    *density=value; *oreChoice=choice;
    return BEDROCK_OK;
}

int initBedrockStructureKernelModel(int release, float *kernel, size_t capacity)
{
    if(release!=MCBE_1_18_30 || !kernel || capacity<24*24*24) return BEDROCK_INVALID_ARGUMENT;
    for(int z=-12;z<12;z++) for(int x=-12;x<12;x++) for(int y=-12;y<12;y++)
    {
        float horizontal=(float)(x*x+z*z);
        float vertical=(float)((double)y+.5);
        float square=mul(vertical,vertical);
        float total=add(square,horizontal);
        float half=mul(total,.5f);
        uint32_t inverseBits; memcpy(&inverseBits,&half,sizeof(inverseBits));
        inverseBits=UINT32_C(0x5f3759df)-(inverseBits>>1);
        float inverse; memcpy(&inverse,&inverseBits,sizeof(inverse));
        float exponent=sub(mul(horizontal,-.0625f),mul(square,.0625f));
        float exponential=powf(2.7182817459106445f,exponent);
        float correction=mul(mul(mul(total,.25f),inverse),inverse);
        float gradient=mul(mul(sub(1.5f,correction),inverse),vertical);
        kernel[((z+12)*24+x+12)*24+y+12]=mul(mul(exponential,gradient),-.5f);
    }
    return BEDROCK_OK;
}

static int validDensityBox(const BedrockDensityBox *box, int x, int y, int z)
{
    if(!box || x < -30000000 || x>30000000 || z < -30000000 || z>30000000
        || y < -32768 || y>32767) return 0;
    for(int i=0;i<3;i++)
    {
        int low=i==1?-32768:-30000000,high=i==1?32767:30000000;
        if(box->min[i]<low || box->max[i]>high || box->min[i]>box->max[i]) return 0;
    }
    return 1;
}

static int outsideBox(int value, int low, int high)
{
    return value<low?low-value:value>high?value-high:0;
}

int initBedrockStructureGeometryModel(int release, const BedrockDensityBox *piece,
    int groundDelta, const float *kernel, BedrockRadialDensityRecord *output)
{
    if(release!=MCBE_1_18_30 || !output || !validDensityBox(piece,0,0,0)
        || piece->min[0] < -29999998 || piece->min[2] < -29999998
        || piece->max[0]>29999998 || piece->max[2]>29999998)
        return BEDROCK_INVALID_ARGUMENT;
    int64_t anchor=(int64_t)piece->min[1]+groundDelta;
    if(anchor < -32768 || anchor>piece->max[1]) return BEDROCK_INVALID_ARGUMENT;
    BedrockRadialDensityRecord result={0};
    result.box=*piece;
    result.box.min[0]-=2; result.box.min[2]-=2;
    result.box.max[0]+=2; result.box.max[2]+=2;
    int width=result.box.max[0]-result.box.min[0]+1;
    int depth=result.box.max[2]-result.box.min[2]+1;
    result.anchorY=(int)anchor;
    result.pivotX=result.box.min[0]+width/2;
    result.pivotZ=result.box.min[2]+depth/2;
    result.radius=mul((float)(width>depth?width:depth),.5f);
    result.kernel=kernel;
    *output=result;
    return BEDROCK_OK;
}

int sampleBedrockStructureKernelModel(int release, const BedrockDensityBox *box,
    int anchorY, const float *kernel, int blockX, int blockY, int blockZ, float *output)
{
    if(release!=MCBE_1_18_30 || !output || anchorY < -32768 || anchorY>32767
        || !validDensityBox(box,blockX,blockY,blockZ)) return BEDROCK_INVALID_ARGUMENT;
    int dx=outsideBox(blockX,box->min[0],box->max[0]);
    int dz=outsideBox(blockZ,box->min[2],box->max[2]);
    int dy=blockY-anchorY;
    float value=0;
    if(dx<12 && dz<12 && dy>=-12 && dy<12)
    {
        if(!kernel) return BEDROCK_INVALID_ARGUMENT;
        value=kernel[((dz+12)*24+dx+12)*24+dy+12];
        if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    }
    value=mul(value,.8f);
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int sampleBedrockStructureBuryModel(int release, const BedrockDensityBox *box,
    int blockX, int blockY, int blockZ, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !validDensityBox(box,blockX,blockY,blockZ))
        return BEDROCK_INVALID_ARGUMENT;
    uint32_t x=(uint32_t)outsideBox(blockX,box->min[0],box->max[0]);
    uint32_t z=(uint32_t)outsideBox(blockZ,box->min[2],box->max[2]);
    int clamped=blockY<box->min[1]?box->min[1]:blockY>box->max[1]?box->max[1]:blockY;
    int y=(int)mul((float)(blockY-clamped),.5f);
    uint32_t sum=x*x+z*z+(uint32_t)y*(uint32_t)y;
    int32_t signedSum; memcpy(&signedSum,&sum,sizeof(sum));
    float distance=mul(sqrtf((float)signedSum),.1666666716337204f);
    if(!(distance>0)) distance=0; /* Native MAXSS picks0 for NaN and ties. */
    if(distance>1) distance=1;
    *output=sub(1,distance);
    return BEDROCK_OK;
}

int sampleBedrockStructureRadialModel(int release, const BedrockRadialDensityRecord *record,
    int blockX, int blockY, int blockZ, float *output)
{
    if(release!=MCBE_1_18_30 || !record || !output
        || !validDensityBox(&record->box,blockX,blockY,blockZ)
        || record->anchorY < -32768 || record->anchorY>record->box.max[1]
        || record->pivotX < -30000000 || record->pivotX>30000000
        || record->pivotZ < -30000000 || record->pivotZ>30000000
        || !isfinite(record->radius)) return BEDROCK_INVALID_ARGUMENT;
    float addition=blockY>record->anchorY?record->upperRadius:record->lowerRadius;
    if(!isfinite(addition)) return BEDROCK_INVALID_ARGUMENT;
    int reference=blockY>record->box.max[1]?record->box.max[1]
        :blockY>record->anchorY?blockY:record->anchorY;
    int dy=blockY-reference;
    float x=(float)(blockX-record->pivotX),y=(float)dy,z=(float)(blockZ-record->pivotZ);
    float distance=sqrtf(add(add(mul(y,y),mul(x,x)),mul(z,z)));
    float radius=add(record->radius,addition);
    if(!isfinite(radius)) return BEDROCK_INVALID_ARGUMENT;
    float weight=distance<=radius && radius>0?sub(1.5f,divide(distance,radius)):0;
    int dx=outsideBox(blockX,record->box.min[0],record->box.max[0]);
    int dz=outsideBox(blockZ,record->box.min[2],record->box.max[2]);
    float value=0;
    if(dx<12 && dz<12 && dy>=-12 && dy<12)
    {
        if(!record->kernel) return BEDROCK_INVALID_ARGUMENT;
        value=record->kernel[((dz+12)*24+dx+12)*24+dy+12];
        if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    }
    value=mul(value,weight);
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int sampleBedrockStructureAdaptationModel(int release, float inputDensity,
    int blockX, int blockY, int blockZ,
    const BedrockRadialDensityRecord *radial, size_t radialCount,
    const BedrockKernelDensityRecord *kernels, size_t kernelCount,
    const BedrockDensityBox *bury, size_t buryCount, float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(inputDensity)
        || (radialCount && !radial) || (kernelCount && !kernels)) return BEDROCK_INVALID_ARGUMENT;
    float sum=0,value;
    for(size_t i=0;i<radialCount;i++)
    {
        int status=sampleBedrockStructureRadialModel(release,radial+i,blockX,blockY,blockZ,&value);
        if(status) return status;
        sum=add(sum,value);
    }
    for(size_t i=0;i<kernelCount;i++)
    {
        int status=sampleBedrockStructureKernelModel(release,&kernels[i].box,kernels[i].anchorY,
            kernels[i].kernel,blockX,blockY,blockZ,&value);
        if(status) return status;
        sum=add(sum,value);
    }
    if(add(sum,inputDensity)<=0)
    {
        if(buryCount && !bury) return BEDROCK_INVALID_ARGUMENT;
        for(size_t i=0;i<buryCount;i++)
        {
            int status=sampleBedrockStructureBuryModel(release,bury+i,blockX,blockY,blockZ,&value);
            if(status) return status;
            sum=add(sum,value);
        }
    }
    if(!isfinite(sum)) return BEDROCK_INVALID_ARGUMENT;
    *output=sum;
    return BEDROCK_OK;
}

int sampleBedrockPieceAdaptationModel(int release, const BedrockDensityPiece *pieces,
    size_t count, const float *kernel, float inputDensity,
    int blockX, int blockY, int blockZ, float *output)
{
    if(release!=MCBE_1_18_30 || !output || (count && !pieces) || !isfinite(inputDensity))
        return BEDROCK_INVALID_ARGUMENT;
    float sum=0,value;
    const int modes[3]={1,0,2};
    for(int group=0;group<3;group++)
    {
        if(group==2 && add(sum,inputDensity)>0) break;
        for(size_t i=0;i<count;i++)
        {
            const BedrockDensityPiece *piece=pieces+i;
            if(piece->mode!=modes[group]) continue;
            int status;
            if(group==2)
                status=sampleBedrockStructureBuryModel(release,&piece->box,blockX,blockY,blockZ,&value);
            else
            {
                BedrockRadialDensityRecord record;
                status=initBedrockStructureGeometryModel(release,&piece->box,piece->groundDelta,kernel,&record);
                if(status) return status;
                if(group==0)
                {
                    record.lowerRadius=1; record.upperRadius=5;
                    status=sampleBedrockStructureRadialModel(release,&record,blockX,blockY,blockZ,&value);
                }
                else status=sampleBedrockStructureKernelModel(release,&record.box,record.anchorY,
                    record.kernel,blockX,blockY,blockZ,&value);
            }
            if(status) return status;
            sum=add(sum,value);
        }
    }
    if(!isfinite(sum)) return BEDROCK_INVALID_ARGUMENT;
    *output=sum;
    return BEDROCK_OK;
}

int selectBedrockDensityFluidModel(int release, float cutDensity, float structureDelta,
    int blockY, const BedrockAquiferResult *aquifer, int allowFluidUpdate,
    BedrockFluidSelectionResult *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(cutDensity) || !isfinite(structureDelta)
        || (allowFluidUpdate!=0 && allowFluidUpdate!=1)) return BEDROCK_INVALID_ARGUMENT;
    BedrockFluidSelectionResult result={0};
    result.density=add(cutDensity,structureDelta);
    if(!isfinite(result.density)) return BEDROCK_INVALID_ARGUMENT;
    if(result.density<=0)
    {
        if(!aquifer || !isfinite(aquifer->densityCorrection) || aquifer->densityCorrection<0
            || aquifer->lava>1 || aquifer->needsUpdate>1) return BEDROCK_INVALID_ARGUMENT;
        result.density=add(result.density,aquifer->densityCorrection);
        if(!isfinite(result.density)) return BEDROCK_INVALID_ARGUMENT;
        if(result.density<=0)
        {
            result.selection=BEDROCK_SELECT_AIR;
            if(blockY<aquifer->fluidLevel)
            {
                result.needsUpdate=allowFluidUpdate && aquifer->needsUpdate;
                result.selection=result.needsUpdate
                    ? (aquifer->lava?BEDROCK_SELECT_UPDATING_LAVA:BEDROCK_SELECT_UPDATING_FLUID)
                    : (aquifer->lava?BEDROCK_SELECT_LAVA_FLUID:BEDROCK_SELECT_NORMAL_FLUID);
            }
        }
    }
    *output=result;
    return BEDROCK_OK;
}

int getBedrockPreliminaryHeightModel(int release, float offset, float factor,
    int16_t bottom, int16_t top, int16_t *height)
{
    if(release!=MCBE_1_18_30 || !height || !isfinite(offset) || !isfinite(factor))
        return BEDROCK_INVALID_ARGUMENT;
    int base=bottom/8-(bottom%8<0);
    int16_t result=32767;
    for(int i=39;i>=0;i--)
    {
        int y=(base+i)*8;
        float gradient=mul(add(sub(1,mul((float)y,.0078125f)),offset),factor);
        float density=sub(mul(gradient,gradient>0?4:1),90);
        if(!isfinite(density)) return BEDROCK_INVALID_ARGUMENT;
        int status=applyBedrockDensitySlidesModel(release,density,bottom,top,i,&density);
        if(status) return status;
        if(density>50) { result=(int16_t)signedShort((unsigned)y); break; }
    }
    *height=result;
    return BEDROCK_OK;
}

int initBedrockAquiferNoiseModel(int release, BedrockAquiferNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digest[4][2]={
        {UINT64_C(16244762748638791999),UINT64_C(1391399305011792652)},
        {UINT64_C(1971819648764795038),UINT64_C(2506222294934710214)},
        {UINT64_C(644356645385251490),UINT64_C(3919847117419490415)},
        {UINT64_C(1031642243090684786),UINT64_C(2820617609049802170)}};
    const int first[4]={-3,-7,-5,-1};
    const float amplitude[1]={1};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockAquiferNoise result; memset(&result,0,sizeof(result));
    for(int i=0;i<4;i++) initCaveOctaveField(result.fields[i],lo,hi,digest[i],first[i],amplitude,1);
    const uint64_t factoryDigest[2]={UINT64_C(8913007134489619686),UINT64_C(854934872360429201)};
    Xoroshiro stream=namedStream(lo,hi,factoryDigest);
    result.factory[0]=xNextLong(&stream); result.factory[1]=xNextLong(&stream);
    *noise=result;
    return BEDROCK_OK;
}

static int sampleAquiferFields(int release, const BedrockAquiferNoise *noise,
    int blockX, int blockY, int blockZ, float output[4])
{
    int x16=blockX/16-(blockX%16<0),z16=blockZ/16-(blockZ%16<0);
    int x64=blockX/64-(blockX%64<0),z64=blockZ/64-(blockZ%64<0);
    int y40=blockY/40-(blockY%40<0);
    float coordinates[4][3]={
        {(float)blockX,mul((float)blockY,.5f),(float)blockZ},
        {(float)blockX,mul((float)blockY,.6700000166893005f),(float)blockZ},
        {(float)x16,mul((float)y40,.7142857313156128f),(float)z16},
        {(float)x64,(float)y40,(float)z64}};
    float result[4];
    for(int i=0;i<4;i++)
    {
        int status=sampleCaveSingleOctavePair(release,noise->fields[i],coordinates[i],result+i);
        if(status) return status;
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockAquiferNoiseModel(int release, const BedrockAquiferNoise *noise,
    int blockX, int blockY, int blockZ, float output[4])
{
    if(release!=MCBE_1_18_30 || !noise || !output || blockX < -30000000 || blockX>30000000
        || blockZ < -30000000 || blockZ>30000000 || blockY < -32768 || blockY>32767)
        return BEDROCK_INVALID_ARGUMENT;
    return sampleAquiferFields(release,noise,blockX,blockY,blockZ,output);
}

int sampleBedrockAquiferModel(int release, const BedrockAquiferNoise *noise,
    int blockX, int blockY, int blockZ, int16_t seaLevel,
    const int16_t heights[3][13], BedrockAquiferResult *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    if(blockY < -54) return combineBedrockAquiferModel(release,blockY,NULL,NAN,output);
    if(!noise || !heights) return BEDROCK_INVALID_ARGUMENT;
    BedrockAquiferPoint points[3];
    int status=findBedrockAquiferSitesModel(release,noise->factory,blockX,blockY,blockZ,points);
    if(status) return status;
    BedrockAquiferSite sites[3];
    for(int i=0;i<3;i++)
    {
        sites[i].distanceSquared=points[i].distanceSquared;
        sites[i].fluidLevel=0; sites[i].lava=0;
        /* Native does not query remaining status entries when similarity<=-1. */
        if(i && sub(1,mul((float)(points[1].distanceSquared-points[0].distanceSquared),.04f))<=-1)
            continue;
        BedrockAquiferResult fluid;
        status=getBedrockAquiferStatusModel(release,points[i].y,seaLevel,heights[i],NULL,&fluid);
        if(status)
        {
            float fields[4];
            status=sampleAquiferFields(release,noise,points[i].x,points[i].y,points[i].z,fields);
            if(status) return status;
            status=getBedrockAquiferStatusModel(release,points[i].y,seaLevel,heights[i],fields+1,&fluid);
            if(status) return status;
        }
        sites[i].fluidLevel=fluid.fluidLevel; sites[i].lava=fluid.lava;
    }
    BedrockAquiferResult result;
    status=combineBedrockAquiferModel(release,blockY,sites,NAN,&result);
    if(status)
    {
        float p[3]={(float)blockX,mul((float)blockY,.5f),(float)blockZ},barrier;
        status=sampleCaveSingleOctavePair(release,noise->fields[0],p,&barrier);
        if(status) return status;
        status=combineBedrockAquiferModel(release,blockY,sites,barrier,&result);
        if(status) return status;
    }
    *output=result;
    return BEDROCK_OK;
}

int getBedrockAquiferStatusModel(int release, int blockY, int16_t seaLevel,
    const int16_t heights[13], const float noises[3], BedrockAquiferResult *output)
{
    if(release!=MCBE_1_18_30 || !heights || !output || blockY < -32768 || blockY>32767)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockAquiferResult result={0};
    result.fluidLevel=seaLevel;
    int minimum=32767,hasCenterWater=0;
    for(int i=0;i<13;i++)
    {
        int h=heights[i],above=h+8,center=i==7;
        if(center && blockY-12>above) { *output=result; return BEDROCK_OK; }
        if((blockY+12>above || center) && above<seaLevel)
        {
            if(center) hasCenterWater=1;
            if(blockY+12>above) { *output=result; return BEDROCK_OK; }
        }
        if(h<minimum) minimum=h;
    }
    float influence=0;
    if(hasCenterWater)
    {
        int shifted=signedShort((unsigned)(minimum+8));
        float t=mul((float)(shifted-blockY),.015625f);
        influence=t<0?1:t>1?0:sub(1,t);
    }
    if(!noises || !isfinite(noises[0])) return BEDROCK_INVALID_ARGUMENT;
    float flood=noises[0];
    if(flood<-1) flood=-1;
    if(flood>1) flood=1;
    float weight=sub(1,influence);
    if(flood>sub(mul(weight,1.1f),.3f)) { *output=result; return BEDROCK_OK; }
    if(flood<=sub(mul(weight,1.2f),.8f))
    {
        result.fluidLevel=-4096; *output=result; return BEDROCK_OK;
    }
    if(!isfinite(noises[1])) return BEDROCK_INVALID_ARGUMENT;
    float spread=mul(noises[1],3.3333334922790527f);
    if(!isfinite(spread) || (double)spread < -2147483648.0 || (double)spread>=2147483648.0)
        return BEDROCK_INVALID_ARGUMENT;
    int64_t quantized=(int64_t)floorf(spread);
    int band=blockY/40-(blockY%40<0);
    int64_t candidate=(int64_t)band*40+20+quantized*3;
    if(candidate<INT32_MIN || candidate>INT32_MAX) return BEDROCK_INVALID_ARGUMENT;
    result.fluidLevel=candidate<minimum?(int)candidate:minimum;
    if(candidate<=-10)
    {
        if(!isfinite(noises[2])) return BEDROCK_INVALID_ARGUMENT;
        result.lava=fabsf(noises[2])>.3f;
    }
    *output=result;
    return BEDROCK_OK;
}

static float aquiferPairShape(int y, int difference, float midpoint)
{
    float dy=sub(add((float)y,.5f),midpoint);
    float thickness=sub(mul((float)difference,.5f),fabsf(dy));
    if(dy>0) return mul(thickness,thickness>0?.6666666865348816f:.4f);
    thickness=add(thickness,3);
    return mul(thickness,thickness>0?.3333333432674408f:.1f);
}

int combineBedrockAquiferModel(int release, int blockY,
    const BedrockAquiferSite sites[3], float barrier, BedrockAquiferResult *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockAquiferResult result={0};
    if(blockY < -54)
    {
        result.fluidLevel=-54; result.lava=1; result.needsUpdate=blockY==-55;
        *output=result; return BEDROCK_OK;
    }
    if(!sites) return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++)
        if(sites[i].distanceSquared<0 || sites[i].fluidLevel < -32768
            || sites[i].fluidLevel>32767 || sites[i].lava>1
            || (i && sites[i].distanceSquared<sites[i-1].distanceSquared))
            return BEDROCK_INVALID_ARGUMENT;
    result.fluidLevel=sites[0].fluidLevel; result.lava=sites[0].lava;
    float weights[3],pressures[3];
    const int pairs[3][2]={{0,1},{0,2},{1,2}};
    for(int i=0;i<3;i++)
    {
        int a=pairs[i][0],b=pairs[i][1];
        int64_t delta=(int64_t)sites[a].distanceSquared-sites[b].distanceSquared;
        if(delta<0) delta=-delta;
        weights[i]=sub(1,mul((float)delta,.04f));
    }
    result.needsUpdate=weights[0]>-.4f;
    if(weights[0]>-1)
    {
        for(int i=0;i<3;i++)
        {
            const BedrockAquiferSite *a=sites+pairs[i][0],*b=sites+pairs[i][1];
            if(blockY<a->fluidLevel && blockY<b->fluidLevel && a->lava!=b->lava)
            { pressures[i]=1; continue; }
            int difference=a->fluidLevel-b->fluidLevel;
            if(difference<0) difference=-difference;
            if(!difference) { pressures[i]=0; continue; }
            float shape=aquiferPairShape(blockY,difference,
                mul((float)(a->fluidLevel+b->fluidLevel),.5f));
            if(shape>=-2 && shape<=2)
            {
                if(!isfinite(barrier)) return BEDROCK_INVALID_ARGUMENT;
                shape=add(shape,barrier);
            }
            pressures[i]=shape;
        }
        float b=mul(weights[1]>0?weights[1]:0,pressures[1]);
        float c=mul(weights[2]>0?weights[2]:0,pressures[2]);
        float value=b>c?b:c;
        value=value>pressures[0]?value:pressures[0];
        value=mul(value,add(weights[0]>0?weights[0]:0,weights[0]>0?weights[0]:0));
        result.densityCorrection=value>0?value:0;
        if(!isfinite(result.densityCorrection)) return BEDROCK_INVALID_ARGUMENT;
    }
    *output=result;
    return BEDROCK_OK;
}

static Xoroshiro stonePositionStream(const uint64_t factory[2], int blockX, int blockY, int blockZ)
{
    uint32_t x=(uint32_t)blockX*UINT32_C(3129871);
    uint64_t sx=(uint64_t)x;
    if(x & UINT32_C(0x80000000)) sx |= UINT64_C(0xffffffff00000000);
    uint64_t h=((uint64_t)(int64_t)blockZ*UINT64_C(116129781)) ^ sx ^ (uint64_t)(int64_t)blockY;
    h=(h*UINT64_C(42317861)+11)*h;
    h=(h>>16) | ((h>>63)?UINT64_C(0xffff000000000000):0);
    Xoroshiro rng={factory[0]^h,factory[1]};
    if(!(rng.lo|rng.hi))
    {
        rng.lo=UINT64_C(0x9e3779b97f4a7c15);
        rng.hi=UINT64_C(0x6a09e667f3bcc909);
    }
    return rng;
}

int findBedrockAquiferSitesModel(int release, const uint64_t factory[2],
    int blockX, int blockY, int blockZ, BedrockAquiferPoint output[3])
{
    if(release!=MCBE_1_18_30 || !factory || !output || blockX < -30000000 || blockX>30000000
        || blockZ < -30000000 || blockZ>30000000 || blockY < -32768 || blockY>32767)
        return BEDROCK_INVALID_ARGUMENT;
    int x=blockX-5,y=blockY+1,z=blockZ-5;
    x=x/16-(x%16<0); y=y/12-(y%12<0); z=z/16-(z%16<0);
    BedrockAquiferPoint result[3]={{0,0,0,INT32_MAX},{0,0,0,INT32_MAX},{0,0,0,INT32_MAX}};
    for(int dx=0;dx<2;dx++) for(int dy=-1;dy<2;dy++) for(int dz=0;dz<2;dz++)
    {
        int cx=x+dx,cy=y+dy,cz=z+dz;
        Xoroshiro rng=stonePositionStream(factory,cx,cy,cz);
        BedrockAquiferPoint point;
        point.x=cx*16+xNextInt(&rng,10);
        point.y=cy*12+xNextInt(&rng,9);
        point.z=cz*16+xNextInt(&rng,10);
        int a=point.x-blockX,b=point.y-blockY,c=point.z-blockZ;
        point.distanceSquared=a*a+b*b+c*c;
        int rank=0;
        while(rank<3 && result[rank].distanceSquared<point.distanceSquared) rank++;
        if(rank==3) continue;
        for(int i=2;i>rank;i--) result[i]=result[i-1];
        result[rank]=point;
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int selectBedrockOreVeinModel(int release, const uint64_t factory[2],
    const int bounds[2][2], int blockX, int blockY, int blockZ,
    const float fields[3], float gap, int *choice)
{
    if(release!=MCBE_1_18_30 || !factory || !bounds || !fields || !choice || !isfinite(fields[0]))
        return BEDROCK_INVALID_ARGUMENT;
    int record=fields[0]>0?0:1;
    float lower=sub((float)blockY,(float)bounds[record][0]);
    float upper=sub((float)bounds[record][1],(float)blockY);
    if(lower<0 || upper<0) { *choice=0; return BEDROCK_OK; }
    float edge=mul(lower<upper?lower:upper,.05f);
    edge=edge<0?-.2f:edge>1?0:sub(mul(edge,.2f),.2f);
    float magnitude=fabsf(fields[0]);
    if(add(magnitude,edge)<.4f) { *choice=0; return BEDROCK_OK; }
    /* Native ore consumer receives float positions and floors them before
     * hashing, unlike the integer-position base-stone consumer. */
    float px=(float)blockX,py=(float)blockY,pz=(float)blockZ;
    if((double)px>=2147483648.0 || (double)py>=2147483648.0 || (double)pz>=2147483648.0)
        return BEDROCK_INVALID_ARGUMENT;
    Xoroshiro rng=stonePositionStream(factory,(int)px,(int)py,(int)pz);
    float first=mul((float)(xNextLong(&rng)>>40),0x1p-24f);
    if(first>.7f) { *choice=0; return BEDROCK_OK; }
    if(!isfinite(fields[1]) || !isfinite(fields[2])) return BEDROCK_INVALID_ARGUMENT;
    float a=sub(fabsf(fields[1]),.08f),b=sub(fabsf(fields[2]),.08f);
    if((a>b?a:b)>=0) { *choice=0; return BEDROCK_OK; }
    float second=mul((float)(xNextLong(&rng)>>40),0x1p-24f);
    float t=mul(sub(magnitude,.4f),4.999999523162842f);
    float richness=t<0?.1f:t>1?.3f:add(t,.1f);
    if(!isfinite(gap)) return BEDROCK_INVALID_ARGUMENT;
    int slot=3;
    if(second<richness && gap>-.3f)
    {
        float third=mul((float)(xNextLong(&rng)>>40),0x1p-24f);
        slot=third<.02f?2:1;
    }
    *choice=record*3+slot;
    return BEDROCK_OK;
}

int initBedrockBaseStoneFactoryModel(int release, uint64_t factory[2], uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !factory) return BEDROCK_INVALID_ARGUMENT;
    const uint64_t digest[2]={UINT64_C(17846409543766909324),UINT64_C(12885891150208185640)};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    Xoroshiro stream=namedStream(lo,hi,digest);
    factory[0]=xNextLong(&stream);
    factory[1]=xNextLong(&stream);
    return BEDROCK_OK;
}

int selectBedrockBaseStoneModel(int release, const uint64_t factory[2],
    int blockX, int blockY, int blockZ, int *alternate)
{
    if (release!=MCBE_1_18_30 || !factory || !alternate)
        return BEDROCK_INVALID_ARGUMENT;
    int result=blockY<0;
    if (blockY>=0 && blockY<=8)
    {
        Xoroshiro rng=stonePositionStream(factory,blockX,blockY,blockZ);
        float draw=mul((float)(xNextLong(&rng)>>40),0x1p-24f);
        result=sub(1,mul((float)blockY,.125f))>draw;
    }
    *alternate=result;
    return BEDROCK_OK;
}

int interpolateBedrockDensityGridModel(int release, const float grid[1025],
    int localX, int localY, int localZ, float *output)
{
    if (release != MCBE_1_18_30 || !grid || !output ||
        localX < 0 || localX >= 16 || localZ < 0 || localZ >= 16 ||
        localY < 0 || localY >= 320)
        return BEDROCK_INVALID_ARGUMENT;
    int base = (localX / 4) * 205 + (localZ / 4) * 41 + localY / 8;
    float rows[2][2];
    float z = mul((float)(localZ % 4), .25f);
    float x = mul((float)(localX % 4), .25f);
    float y = mul((float)(localY % 8), .125f);
    for (int h = 0; h < 2; h++)
        for (int a = 0; a < 2; a++)
        {
            float lo = grid[base + a * 205 + h];
            float hi = grid[base + a * 205 + 41 + h];
            if (!isfinite(lo) || !isfinite(hi)) return BEDROCK_INVALID_ARGUMENT;
            rows[h][a] = add(mul(sub(hi, lo), z), lo);
        }
    float lo = add(mul(sub(rows[0][1], rows[0][0]), x), rows[0][0]);
    float hi = add(mul(sub(rows[1][1], rows[1][0]), x), rows[1][0]);
    float value = add(mul(sub(hi, lo), y), lo);
    if (!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output = value;
    return BEDROCK_OK;
}

int applyBedrockNoodleDensityModel(int release, float rawDensity, int blockY,
    int16_t heightBias, const float fields[4], float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(rawDensity)) return BEDROCK_INVALID_ARGUMENT;
    float x=mul(rawDensity,.005f);
    if(x < -1) x=-1;
    if(x>1) x=1;
    float value=sub(mul(x,.5f),mul(mul(x,x),mul(x,.0416666679084301f)));
    int cutoff=signedShort((unsigned)heightBias+4);
    if(blockY>=cutoff && value>0)
    {
        if(!fields || !isfinite(fields[0])) return BEDROCK_INVALID_ARGUMENT;
        if(fields[0]>=0)
        {
            for(int i=1;i<4;i++) if(!isfinite(fields[i])) return BEDROCK_INVALID_ARGUMENT;
            float t=mul(sub(fields[1],-1),.5f),width;
            if(t<0) width=.05f;
            else if(t>1) width=.1f;
            else width=mul(add(t,1),.05f);
            float b=sub(fabsf(mul(fields[3],1.5f)),width);
            float a=sub(fabsf(mul(fields[2],1.5f)),width);
            float cut=b>a?b:a;
            value=cut<value?cut:value;
        }
    }
    *output=value;
    return BEDROCK_OK;
}

int initBedrockCaveRoughnessNoiseModel(int release,
    BedrockCaveRoughnessNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t digest[2][2]={
        {UINT64_C(0x7aed57fd327d6591),UINT64_C(0xd495a3593e4d67bd)},
        {UINT64_C(0xe19387d2ceaf4eaa),UINT64_C(0xcacdcd34e1bc2003)}};
    static const uint64_t octaveHash[2][2]={
        {UINT64_C(0x6d7b49e7e429850a),UINT64_C(0x2e3063c622a24777)},
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)}};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    BedrockCaveRoughnessNoise result;
    memset(&result,0,sizeof(result));
    for(int field=0;field<2;field++)
        initCaveSingleOctavePair(result.fields[field],lo,hi,digest[field],octaveHash[field],field?-8:-5);
    *noise=result;
    return BEDROCK_OK;
}

int sampleBedrockCaveRoughnessModel(int release,
    const BedrockCaveRoughnessNoise *noise, const float coordinates[3], float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !coordinates || !output)
        return BEDROCK_INVALID_ARGUMENT;
    float values[2];
    for(int field=1;field>=0;field--)
    {
        int status=sampleCaveSingleOctavePair(release,noise->fields[field],coordinates,values+field);
        if(status) return status;
    }
    float modulation=mul(add(values[1],1),.05f);
    float result=mul(sub(.4f,fabsf(values[0])),modulation);
    if(!isfinite(result)) return BEDROCK_INVALID_ARGUMENT;
    *output=result;
    return BEDROCK_OK;
}

int initBedrockJaggedNoiseModel(int release, BedrockJaggedNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    static const uint64_t hashes[16][2]={
        {UINT64_C(0xc613bf766619f992),UINT64_C(0x954753f86691b86a)},
        {UINT64_C(0x7eee475a921c6cf5),UINT64_C(0xf2bd39426f8da413)},
        {UINT64_C(0xfc0027cef9683114),UINT64_C(0xb758d3954dcbfdd3)},
        {UINT64_C(0xd1fc8a05be565eca),UINT64_C(0xdc2a3915cbdda25b)},
        {UINT64_C(0xb198de63a8012672),UINT64_C(0x7b84cad43ef7b5a8)},
        {UINT64_C(0x0fd787bfbc403ec3),UINT64_C(0x74a4a31ca21b48b8)},
        {UINT64_C(0x36d326eed40efeb2),UINT64_C(0x5be9ce18223c636a)},
        {UINT64_C(0x082fe255f8be6631),UINT64_C(0x4e96119e22dedc81)},
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)},
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)},
        {UINT64_C(0xe51c98ce7d1de664),UINT64_C(0x5f9478a733040c45)},
        {UINT64_C(0x6d7b49e7e429850a),UINT64_C(0x2e3063c622a24777)},
        {UINT64_C(0xbd90d5377ba1b762),UINT64_C(0xc07317d419a7548d)},
        {UINT64_C(0x53d39c6752dac858),UINT64_C(0xbcd1c5a80ab65b3e)},
        {UINT64_C(0xb4a24d7a84e7677b),UINT64_C(0x023ff9668e89b5c4)},
        {UINT64_C(0xdffa22b534c5f608),UINT64_C(0xb9b67517d3665ca9)},
    };
    const uint64_t digest[2]={UINT64_C(0xf902c0a7c9daa994),UINT64_C(0x71ecd96a8da5e503)};
    Xoroshiro root;
    xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    Xoroshiro field=namedStream(lo,hi,digest);
    BedrockJaggedNoise result;
    memset(&result,0,sizeof(result));
    for(int half=0;half<2;half++)
    {
        uint64_t a=xNextLong(&field),b=xNextLong(&field);
        for(int i=0;i<16;i++)
        {
            Xoroshiro rng=namedStream(a,b,hashes[i]);
            PerlinNoise *p=result.octaves+half*16+i;
            initBedrockPerlinFloatModel(release,p,&rng);
            p->amplitude=divide((float)(1U<<(15-i)),65535.f);
            p->lacunarity=ldexpf(1,i-16);
        }
    }
    *noise=result;
    return BEDROCK_OK;
}

int sampleBedrockJaggedContributionModel(int release,
    const BedrockJaggedNoise *noise, int quartX, int quartZ,
    float coefficient, float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !output || !isfinite(coefficient)
        || quartX < -7500000 || quartX > 7500000
        || quartZ < -7500000 || quartZ > 7500000) return BEDROCK_INVALID_ARGUMENT;
    if(coefficient<=0) { *output=0; return BEDROCK_OK; }
    DoublePerlinNoise dp;
    memset(&dp,0,sizeof(dp));
    // The sampling API is read-only despite OctaveNoise's mutable pointer type.
    dp.octA.octaves=(PerlinNoise*)noise->octaves; dp.octA.octcnt=16;
    dp.octB.octaves=(PerlinNoise*)noise->octaves+16; dp.octB.octcnt=16;
    float denominator=mul(.1f,add(1,divide(1,16)));
    volatile double amplitude=(1.0/6.0)/(double)denominator;
    dp.amplitude=(float)amplitude;
    float value;
    int status=sampleBedrockDoublePerlinFloatModel(release,&dp,
        mul((float)quartX,6000),0,mul((float)quartZ,6000),&value);
    if(status) return status;
    if(value<=0) coefficient=mul(coefficient,.5f);
    value=mul(coefficient,value);
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int initBedrockBlendingNoiseModel(int release, BedrockBlendingNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    const uint64_t digest[2]={UINT64_C(0xaad48cc8cd3e8fa7),UINT64_C(0xda8adc34c4bc5743)};
    Xoroshiro root;
    xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    Xoroshiro rng=namedStream(lo,hi,digest);
    for(int octave=0;octave<8;octave++)
    {
        // The 2D sampler ignores offsets; their three float draws still count.
        for(int d=0;d<3;d++) xNextFloat(&rng);
        uint8_t *p=noise->permutation[octave];
        for(int i=0;i<256;i++) p[i]=(uint8_t)i;
        for(int i=0;i<256;i++)
        {
            int j=i+xNextInt(&rng,256-i);
            uint8_t t=p[i]; p[i]=p[j]; p[j]=t;
        }
    }
    return BEDROCK_OK;
}

static float adjustmentCorner(const uint8_t *p,int i,int j,int k,
    int a,int b,int c,float x,float y,float z)
{
    static const int8_t g[12][3]={{1,1,0},{-1,1,0},{1,-1,0},{-1,-1,0},
        {1,0,1},{-1,0,1},{1,0,-1},{-1,0,-1},
        {0,1,1},{0,-1,1},{0,1,-1},{0,-1,-1}};
    int index=p[((unsigned)i&255)+a+p[((unsigned)j&255)+b+p[((unsigned)k&255)+c]]]%12;
    float t=sub(sub(sub(.6f,mul(x,x)),mul(y,y)),mul(z,z));
    if(t<0) return 0;
    float dot=add(add(mul(y,(float)g[index][1]),mul(x,(float)g[index][0])),mul(z,(float)g[index][2]));
    return mul(mul(dot,t),mul(mul(t,t),t));
}

static float adjustmentSimplex(const uint8_t *p,float x,float y,float z)
{
    const float f=1.0f/3.0f,g=1.0f/6.0f;
    float skew=mul(add(add(x,y),z),f);
    float sx=add(x,skew),sy=add(y,skew),sz=add(z,skew);
    int i=(int)sx-(sx<=0),j=(int)sy-(sy<=0),k=(int)sz-(sz<=0);
    float u=mul((float)((k+j)+i),g);
    float dx=sub(x,sub((float)i,u)),dy=sub(y,sub((float)j,u)),dz=sub(z,sub((float)k,u));
    int a,b,c,d,e,h;
    if(dx>=dy) {
        if(dy>=dz) {a=1;b=0;c=0;d=1;e=1;h=0;}
        else if(dx>=dz) {a=1;b=0;c=0;d=1;e=0;h=1;}
        else {a=0;b=0;c=1;d=1;e=0;h=1;}
    } else {
        if(dy<dz) {a=0;b=0;c=1;d=0;e=1;h=1;}
        else if(dx<dz) {a=0;b=1;c=0;d=0;e=1;h=1;}
        else {a=0;b=1;c=0;d=1;e=1;h=0;}
    }
    float v0=adjustmentCorner(p,i,j,k,0,0,0,dx,dy,dz);
    float v1=adjustmentCorner(p,i,j,k,a,b,c,add(sub(dx,(float)a),g),add(sub(dy,(float)b),g),add(sub(dz,(float)c),g));
    float v2=adjustmentCorner(p,i,j,k,d,e,h,add(sub(dx,(float)d),f),add(sub(dy,(float)e),f),add(sub(dz,(float)h),f));
    float v3=adjustmentCorner(p,i,j,k,1,1,1,sub(dx,.5f),sub(dy,.5f),sub(dz,.5f));
    return mul(add(add(v2,v3),add(v1,v0)),32);
}

int sampleBedrockSurfaceAdjustmentNoiseModel(int release,const BedrockSurfaceAdjustmentNoise *noise,
    float x,float y,float z,float *output)
{
    if(release!=MCBE_1_18_30 || !noise || !output || !isfinite(x) || !isfinite(y) || !isfinite(z)
        || fabsf(x)>30000000 || fabsf(y)>30000000 || fabsf(z)>30000000)
        return BEDROCK_INVALID_ARGUMENT;
    float sum=0,frequency=1;
    for(int n=0;n<3;n++) {
        float sample=adjustmentSimplex(noise->permutation[n],mul(x,frequency),mul(y,frequency),mul(z,frequency));
        sum=add(sum,divide(sample,frequency));
        frequency=mul(frequency,.5f);
    }
    *output=mul(sum,noise->amplitude);
    return BEDROCK_OK;
}

int resolveBedrockSurfaceAdjustmentsModel(int release,const char *biome,
    const BedrockSurfaceAdjustmentNoise *noise,int x,int y,int z,int seaLevel,int bufferHeight,
    const BedrockSurfaceNamedState *states,size_t stateCount,
    BedrockSurfaceAdjustment *output,size_t capacity,size_t *outputCount)
{
    if(!noise || !outputCount || (stateCount && !states) || (capacity && !output)
        || bufferHeight<1 || bufferHeight>32768 || seaLevel < -32768 || seaLevel>32767)
        return BEDROCK_INVALID_ARGUMENT;
    const BedrockSurfaceAdjustmentRule *rules;size_t count;
    int status=getBedrockSurfaceAdjustmentRulesModel(release,biome,&rules,&count);
    if(status) return status;
    for(size_t i=0;i<stateCount;i++)
        if(!states[i].material.name || !states[i].material.statesJson || states[i].state==UINT32_MAX)
            return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceAdjustment result[32];size_t used=0;
    if(count>32) return BEDROCK_UNSUPPORTED;
    for(size_t i=0;i<count;i++) {
        const BedrockSurfaceAdjustmentRule *r=rules+i;float value;
        status=sampleBedrockSurfaceAdjustmentNoiseModel(release,noise,mul((float)x,r->frequency),
            mul((float)y,r->frequency),mul((float)z,r->frequency),&value);
        if(status) return status;
        if(value<r->noiseMin || value>=r->noiseMax) continue;
        BedrockSurfaceAdjustment *a=result+used++;
        a->minY=r->heightKind ? seaLevel-3 : 0;
        a->maxY=r->heightKind ? seaLevel+2 : bufferHeight-1;
        if(a->minY<0) a->minY=0;
        if(a->maxY>=bufferHeight) a->maxY=bufferHeight-1;
        for(int j=0;j<5;j++) {
            a->states[j]=UINT32_MAX;
            if(!r->materials[j].name) continue;
            for(size_t k=0;k<stateCount;k++)
                if(equalSurfaceName(r->materials[j].name,states[k].material.name)
                    && strcmp(r->materials[j].statesJson,states[k].material.statesJson)==0) {
                    if(a->states[j]!=UINT32_MAX && a->states[j]!=states[k].state)
                        return BEDROCK_INVALID_ARGUMENT;
                    a->states[j]=states[k].state;
                }
            if(a->states[j]==UINT32_MAX) return BEDROCK_UNSUPPORTED;
        }
    }
    if(used>capacity) return BEDROCK_INSUFFICIENT_CAPACITY;
    if(used) memcpy(output,result,used*sizeof(*output));
    *outputCount=used;return BEDROCK_OK;
}

static float simplexCorner(int gradient, float x, float z)
{
    static const int8_t gradients[12][2]={
        {1,1},{-1,1},{1,-1},{-1,-1},{1,0},{-1,0},
        {1,0},{-1,0},{0,1},{0,-1},{0,1},{0,-1}};
    float t=sub(sub(.5f,mul(x,x)),mul(z,z));
    if(t<0) return 0;
    float dot=add(mul(z,(float)gradients[gradient][1]),
        mul(x,(float)gradients[gradient][0]));
    float cube=mul(mul(t,t),t);
    return mul(mul(dot,t),cube);
}

static float simplex2D(const uint8_t p[256], float px, float pz)
{
    const float G=.21132487058639526f,F=.3660253882408142f;
    float skew=mul(add(pz,px),F);
    float sx=add(skew,px),sz=add(skew,pz);
    int i=(int)sx-(sx<=0),j=(int)sz-(sz<=0);
    float unskew=mul((float)(i+j),G);
    float dx=sub(px,sub((float)i,unskew));
    float dz=sub(pz,sub((float)j,unskew));
    int ix=dx>dz,iz=!ix;
    float mx=add(sub(dx,(float)ix),G),mz=add(sub(dz,(float)iz),G);
    float tx=sub(add(mul(G,2),dx),1),tz=sub(add(mul(G,2),dz),1);
    unsigned a=(unsigned)i&255,b=(unsigned)j&255;
    int g0=p[(a+p[b])&255]%12;
    int g1=p[(a+ix+p[(b+iz)&255])&255]%12;
    int g2=p[(a+1+p[(b+1)&255])&255]%12;
    float first=mul(simplexCorner(g0,dx,dz),70);
    float middle=mul(simplexCorner(g1,mx,mz),70);
    float last=mul(simplexCorner(g2,tx,tz),70);
    return add(add(middle,first),last);
}

int sampleBedrockBlendingNoiseModel(int release, const BedrockBlendingNoise *noise,
    float x, float z, float *value)
{
    if(release!=MCBE_1_18_30 || !noise || !value || !isfinite(x) || !isfinite(z)
        || fabsf(x)>30000000 || fabsf(z)>30000000)
        return BEDROCK_INVALID_ARGUMENT;
    float frequency=1,result=0;
    for(int octave=0;octave<8;octave++)
    {
        result=add(result,divide(simplex2D(noise->permutation[octave],
            mul(frequency,x),mul(frequency,z)),frequency));
        frequency=mul(frequency,.5f);
    }
    *value=result;
    return BEDROCK_OK;
}

int initBedrockSurfaceNoiseModel(int release, BedrockSurfaceNoise *noise, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    const uint64_t digest[2]={UINT64_C(5417997184927261100),UINT64_C(17624099743590321640)};
    Xoroshiro root; xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    Xoroshiro rng=namedStream(lo,hi,digest);
    BedrockSurfaceNoise result;
    for(int octave=0;octave<4;octave++)
    {
        for(int d=0;d<3;d++) result.offsets[octave][d]=mul(xNextFloat(&rng),256);
        uint8_t *p=result.permutation[octave];
        for(int i=0;i<256;i++) p[i]=(uint8_t)i;
        for(int i=0;i<256;i++)
        {
            int j=i+xNextInt(&rng,256-i);
            uint8_t t=p[i];p[i]=p[j];p[j]=t;
        }
    }
    *noise=result;
    return BEDROCK_OK;
}

int sampleBedrockSurfaceGridModel(int release, const BedrockSurfaceNoise *noise,
    int chunkX, int chunkZ, float output[256])
{
    if(release!=MCBE_1_18_30 || !noise || !output || chunkX < -1875000 || chunkX>1875000
        || chunkZ < -1875000 || chunkZ>1875000) return BEDROCK_INVALID_ARGUMENT;
    float result[256]={0},frequency=1;
    for(int octave=0;octave<4;octave++)
    {
        if(!isfinite(noise->offsets[octave][0]) || !isfinite(noise->offsets[octave][1])
            || fabsf(noise->offsets[octave][0])>256 || fabsf(noise->offsets[octave][1])>256)
            return BEDROCK_INVALID_ARGUMENT;
        float scale=mul(frequency,.125f),amplitude=divide(.55f,frequency);
        for(int z=0;z<16;z++) for(int x=0;x<16;x++)
        {
            float px=add(mul(add((float)(chunkX*16),(float)x),scale),noise->offsets[octave][0]);
            float pz=add(mul(add((float)(chunkZ*16),(float)z),scale),noise->offsets[octave][1]);
            int i=z*16+x;
            result[i]=add(mul(simplex2D(noise->permutation[octave],px,pz),amplitude),result[i]);
        }
        frequency=mul(frequency,.5f);
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int initBedrockClimateNoiseModel(int release, BedrockClimateNoise *noise,
    uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !noise) return BEDROCK_INVALID_ARGUMENT;
    // MD5 big-endian halves of octave_-10 through octave_0.
    static const uint64_t octaveHash[11][2]={
        {UINT64_C(0x36d326eed40efeb2),UINT64_C(0x5be9ce18223c636a)},
        {UINT64_C(0x082fe255f8be6631),UINT64_C(0x4e96119e22dedc81)},
        {UINT64_C(0x0ef68ec68504005e),UINT64_C(0x48b6bf93a2789640)},
        {UINT64_C(0xf11268128982754f),UINT64_C(0x257a1d670430b0aa)},
        {UINT64_C(0xe51c98ce7d1de664),UINT64_C(0x5f9478a733040c45)},
        {UINT64_C(0x6d7b49e7e429850a),UINT64_C(0x2e3063c622a24777)},
        {UINT64_C(0xbd90d5377ba1b762),UINT64_C(0xc07317d419a7548d)},
        {UINT64_C(0x53d39c6752dac858),UINT64_C(0xbcd1c5a80ab65b3e)},
        {UINT64_C(0xb4a24d7a84e7677b),UINT64_C(0x023ff9668e89b5c4)},
        {UINT64_C(0xdffa22b534c5f608),UINT64_C(0xb9b67517d3665ca9)},
        {UINT64_C(0xd50708086cef4d7c),UINT64_C(0x6e1651ecc7f43309)},
    };
    static const struct {
        uint64_t hash[2]; int first, length; float amp[9];
    } config[NP_MAX]={
        {{UINT64_C(0x5c7e6b29735f0d7f),UINT64_C(0xf7d86f1bbc734988)},-10,6,{1.5f,0,1,0,0,0}},
        {{UINT64_C(0x81bb4d22e8dc168e),UINT64_C(0xf1c8b4bea16303cd)},-8,6,{1,1,0,0,0,0}},
        {{UINT64_C(0x83886c9d0ae3a662),UINT64_C(0xafa638a61b42e8ad)},-9,9,{1,1,2,2,2,1,1,1,1}},
        {{UINT64_C(0xd02491e6058f6fd8),UINT64_C(0x4792512c94c17a80)},-9,5,{1,1,0,1,1}},
        {{UINT64_C(0x080518cf6af25384),UINT64_C(0x3f3dfb40a54febd5)},-3,4,{1,1,1,0}},
        {{UINT64_C(0xefc8ef4d36102b34),UINT64_C(0x1beeeb324a0f24ea)},-7,6,{1,2,1,0,0,0}},
    };
    Xoroshiro root;
    xSetSeed(&root,worldSeed);
    uint64_t lo=xNextLong(&root),hi=xNextLong(&root);
    memset(noise,0,sizeof(*noise));
    int used=0;
    for(int kind=0;kind<NP_MAX;kind++)
    {
        int length=config[kind].length,first=config[kind].first;
        Xoroshiro field=namedStream(lo,hi,config[kind].hash);
        DoublePerlinNoise *dp=&noise->climate[kind];
        for(int half=0;half<2;half++)
        {
            OctaveNoise *oct=half ? &dp->octB : &dp->octA;
            uint64_t a=xNextLong(&field),b=xNextLong(&field);
            oct->octaves=noise->octaves+used;
            for(int i=0;i<length;i++)
            {
                if(config[kind].amp[i]==0) continue;
                Xoroshiro rng=namedStream(a,b,octaveHash[first+i+10]);
                PerlinNoise *p=noise->octaves+used++;
                initBedrockPerlinFloatModel(release,p,&rng);
                p->amplitude=mul(divide((float)(1U<<(length-1-i)),
                    (float)((1U<<length)-1)),config[kind].amp[i]);
                p->lacunarity=ldexpf(1,first+i);
                oct->octcnt++;
            }
        }
        int start=0,end=length-1;
        while(config[kind].amp[start]==0) start++;
        while(config[kind].amp[end]==0) end--;
        float denominator=mul(.1f,add(1,divide(1,(float)(end-start+1))));
        volatile double normalized=(1.0/6.0)/(double)denominator;
        dp->amplitude=(float)normalized;
    }
    return BEDROCK_OK;
}

static int sampleTerrainColumn(const BedrockGenerator *g,
    const BedrockJaggedNoise *jaggedNoise, const Spline *jaggedSpline,
    int quartX, int quartZ, BedrockTerrainColumn *output, int preliminary)
{
    if(!g || g->release!=MCBE_1_18_30 || !output || (!preliminary && (!jaggedNoise || !jaggedSpline))
        || !g->terrainOffsetSpline || !g->terrainFactorSpline
        || quartX < -(preliminary?7500032:7500000) || quartX > (preliminary?7500032:7500000)
        || quartZ < -(preliminary?7500032:7500000) || quartZ > (preliminary?7500032:7500000)) return BEDROCK_INVALID_ARGUMENT;
    if(g->dimension!=DIM_OVERWORLD)
        return g->dimension==DIM_NETHER || g->dimension==DIM_END
            ? BEDROCK_UNSUPPORTED : BEDROCK_INVALID_ARGUMENT;
    const DoublePerlinNoise *climate=g->terrainClimate.climate;
    BedrockTerrainColumn column;
    float x=(float)quartX,z=(float)quartZ,sx,sz;
    int status=sampleBedrockDoublePerlinFloatModel(g->release,climate+NP_SHIFT,x,0,z,&sx);
    if(status) return status;
    status=sampleBedrockDoublePerlinFloatModel(g->release,climate+NP_SHIFT,z,x,0,&sz);
    if(status) return status;
    column.warpedX=x=add(mul(sx,4),x);
    column.warpedZ=z=add(mul(sz,4),z);
    const int fields[5]={NP_CONTINENTALNESS,NP_WEIRDNESS,NP_EROSION,NP_TEMPERATURE,NP_HUMIDITY};
    float values[5];
    for(int i=0;i<5;i++)
    {
        status=sampleBedrockDoublePerlinFloatModel(g->release,climate+fields[i],x,0,z,values+i);
        if(status) return status;
    }
    column.continentalness=values[0]; column.weirdness=values[1]; column.erosion=values[2];
    column.temperature=values[3]; column.humidity=values[4];
    float ridge=mul(-3,sub(fabsf(sub(fabsf(values[1]),.6666667f)),.33333334f));
    float coords[4]={values[0],values[2],ridge,values[1]},offset,factor,coefficient;
    status=sampleBedrockSplineFloatModel(g->release,g->terrainOffsetSpline,coords,&offset);
    if(status) return status;
    status=sampleBedrockSplineFloatModel(g->release,g->terrainFactorSpline,coords,&factor);
    if(status) return status;
    column.offset=sub(offset,.50375f);
    column.factor=mul(factor,128);
    column.jagged=0;
    if(!preliminary)
    {
        status=sampleBedrockSplineFloatModel(g->release,jaggedSpline,coords,&coefficient);
        if(status) return status;
        status=sampleBedrockJaggedContributionModel(g->release,jaggedNoise,quartX,quartZ,
            coefficient,&column.jagged);
        if(status) return status;
    }
    if(!isfinite(column.offset) || !isfinite(column.factor)) return BEDROCK_INVALID_ARGUMENT;
    *output=column;
    return BEDROCK_OK;
}

int sampleBedrockTerrainColumnModel(const BedrockGenerator *g,
    const BedrockJaggedNoise *jaggedNoise, const Spline *jaggedSpline,
    int quartX, int quartZ, BedrockTerrainColumn *output)
{
    return sampleTerrainColumn(g,jaggedNoise,jaggedSpline,quartX,quartZ,output,0);
}

int sampleBedrockPreliminaryHeightModel(const BedrockGenerator *g,
    const BedrockBlendingNoise *blendingNoise, int quartX, int quartZ,
    int16_t bottom, int16_t top, const BedrockTerrainColumnBlend *blend, int16_t *height)
{
    if(!height) return BEDROCK_INVALID_ARGUMENT;
    BedrockTerrainColumn column;
    int status=sampleTerrainColumn(g,NULL,NULL,quartX,quartZ,&column,1);
    if(status) return status;
    float parameters[3]={column.offset,column.factor,0},values[3];
    if(blend)
    {
        switch(blend->mode)
        {
        case BEDROCK_COLUMN_CONTEXT_ABSENT: memcpy(values,parameters,sizeof(values)); break;
        case BEDROCK_COLUMN_CONTEXT_CACHED:
            status=blendBedrockTerrainParametersModel(g->release,parameters,blend->distance,blend->height,values);
            break;
        case BEDROCK_COLUMN_LEGACY_ABSENT:
        case BEDROCK_COLUMN_LEGACY_PATCH:
            status=applyBedrockLegacyTerrainPatchModel(g->release,blendingNoise,parameters,
                blend->mode==BEDROCK_COLUMN_LEGACY_PATCH?blend->corners:NULL,quartX,quartZ,
                blend->originQuartX,blend->originQuartZ,blend->heightBias,values);
            break;
        default: return BEDROCK_INVALID_ARGUMENT;
        }
        if(status) return status;
        parameters[0]=values[0]; parameters[1]=values[1];
    }
    return getBedrockPreliminaryHeightModel(g->release,parameters[0],parameters[1],bottom,top,height);
}

int sampleBedrockSurfaceLowerBoundsModel(const BedrockGenerator *g,
    const BedrockBlendingNoise *blendingNoise,int originX,int originZ,int16_t bottom,int16_t top,
    const BedrockTerrainColumnBlend blends[16],int lowerBounds[256])
{
    if(!g || !lowerBounds || originX%16 || originZ%16) return BEDROCK_INVALID_ARGUMENT;
    int grid[16],result[256];
    int qx=originX/4,qz=originZ/4;
    for(int x=0;x<4;x++) for(int z=0;z<4;z++) {
        int index=x*4+z;int16_t height;
        int status=sampleBedrockPreliminaryHeightModel(g,blendingNoise,qx+x,qz+z,bottom,top,
            blends?blends+index:NULL,&height);
        if(!status) status=getBedrockSurfaceLowerBoundModel(g->release,1,height,bottom,grid+index);
        if(status) return status;
    }
    for(int z=0;z<16;z++) for(int x=0;x<16;x++) result[z*16+x]=grid[(x/4)*4+z/4];
    memcpy(lowerBounds,result,sizeof(result));return BEDROCK_OK;
}

int prepareBedrockTerrainSurfaceWithLowerBoundsModel(const BedrockGenerator *g,uint32_t providerSeed,
    const BedrockBlendingNoise *blendingNoise,int originX,int16_t bottom,int originZ,int16_t top,
    size_t height,const uint32_t *blocks,uint32_t airState,int mesa118,
    const BedrockTerrainColumnBlend blends[16],const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],uint16_t heightMap[256],int selectedBiomes[256],
    int builders[256],BedrockSurfaceColumnContext output[256])
{
    if(!heightMap || !selectedBiomes || !builders || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *contexts=malloc(256*sizeof(*contexts));
    if(!contexts) return BEDROCK_OUT_OF_MEMORY;
    uint16_t map[256];int biomes[256],chosen[256],lower[256];
    int status=prepareBedrockTerrainSurfaceProviderModel(g,providerSeed,originX,bottom,originZ,height,
        blocks,airState,mesa118,states,stateCount,input,map,biomes,chosen,contexts);
    if(!status) status=sampleBedrockSurfaceLowerBoundsModel(g,blendingNoise,originX,originZ,bottom,top,blends,lower);
    if(!status) {
        for(int i=0;i<256;i++) contexts[i].lowerScanBound=lower[i];
        memcpy(heightMap,map,sizeof(map));memcpy(selectedBiomes,biomes,sizeof(biomes));
        memcpy(builders,chosen,sizeof(chosen));memcpy(output,contexts,256*sizeof(*contexts));
    }
    free(contexts);return status;
}

int prepareBedrockTerrainSurfaceWithTemperatureModel(const BedrockGenerator *g,uint32_t providerSeed,
    const BedrockBlendingNoise *blendingNoise,const BedrockBiomeTemperatureNoise *temperatureNoise,
    int originX,int16_t bottom,int originZ,int16_t top,int16_t worldSeaLevel,size_t height,
    const uint32_t *blocks,uint32_t airState,int mesa118,const BedrockTerrainColumnBlend blends[16],
    const BedrockSurfaceNamedState *states,size_t stateCount,const BedrockSurfaceColumnContext input[256],
    uint16_t heightMap[256],int selectedBiomes[256],int builders[256],BedrockSurfaceColumnContext output[256])
{
    if(!temperatureNoise || !heightMap || !selectedBiomes || !builders || !output)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *contexts=malloc(256*sizeof(*contexts));
    if(!contexts) return BEDROCK_OUT_OF_MEMORY;
    uint16_t map[256];int biomes[256],chosen[256];
    int status=prepareBedrockTerrainSurfaceWithLowerBoundsModel(g,providerSeed,blendingNoise,
        originX,bottom,originZ,top,height,blocks,airState,mesa118,blends,states,stateCount,input,
        map,biomes,chosen,contexts);
    if(!status) status=configureBedrockSurfaceChunkTemperatureModel(MCBE_1_18_30,temperatureNoise,
        biomes,originX,originZ,bottom,bottom,worldSeaLevel,contexts,contexts);
    if(!status) {
        memcpy(heightMap,map,sizeof(map));memcpy(selectedBiomes,biomes,sizeof(biomes));
        memcpy(builders,chosen,sizeof(chosen));memcpy(output,contexts,256*sizeof(*contexts));
    }
    free(contexts);return status;
}

int initBedrockOverworldSurfaceSetupModel(int release,uint32_t builderSeed,uint64_t generatorSeed,
    BedrockOverworldSurfaceSetup *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    BedrockOverworldSurfaceSetup *temp=malloc(sizeof(*temp));
    if(!temp) return BEDROCK_OUT_OF_MEMORY;
    int status=initBedrockBiomeTemperatureNoiseModel(release,&temp->temperature);
    if(!status) status=initBedrockFrozenSurfaceNoiseModel(release,builderSeed,&temp->frozen);
    if(!status) status=initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel(release,generatorSeed,&temp->adjustment);
    if(!status) status=initBedrockMesaNoise118Model(release,builderSeed,&temp->mesa);
    if(!status) { BedrockRandom rng;bedrockSetSeed(&rng,builderSeed);
        status=generateBedrockMesaBands118Model(release,&rng,temp->mesaBands); }
    if(!status) *output=*temp;
    free(temp);return status;
}

int prepareBedrockMesaChunkColumns118Model(int release,const int biomes[256],
    const BedrockMesaNoise118 *noise,const BedrockMesaSurfaceStates118 *states,
    const uint8_t bands[192],int bufferMinY,BedrockMesaSurfaceChunkColumn118 output[256])
{
    if(release!=MCBE_1_18_30 || !biomes || !noise || !states || !bands || !output
        || bufferMinY < -32768 || bufferMinY > 32767) return BEDROCK_INVALID_ARGUMENT;
    BedrockMesaSurfaceChunkColumn118 result[256]={0};
    for(int i=0;i<256;i++) {
        const char *name;BedrockMesaSurfaceParameters parameters;
        int status=getBedrockSurfaceBiomeNameModel(release,biomes[i],&name);
        if(status) return status;
        status=getBedrockMesaSurfaceParametersModel(release,name,&parameters);
        if(status==BEDROCK_UNSUPPORTED) continue;
        if(status) return status;
        result[i]=(BedrockMesaSurfaceChunkColumn118){noise,states,bands,bufferMinY,
            parameters.brycePillars,parameters.hasForest};
    }
    memcpy(output,result,sizeof(result));return BEDROCK_OK;
}

static int bindSurfaceDefaultState(const BedrockSurfaceNamedState *states,size_t count,
    const char *name,uint32_t *output)
{
    uint32_t value=UINT32_MAX;
    for(size_t i=0;i<count;i++) {
        if(!states[i].material.name || !states[i].material.statesJson) return BEDROCK_INVALID_ARGUMENT;
        const char *n=states[i].material.name;if(!strncmp(n,"minecraft:",10)) n+=10;
        if(strcmp(n,name) || strcmp(states[i].material.statesJson,"{}")) continue;
        if(states[i].state>=count || (value!=UINT32_MAX && value!=states[i].state)) return BEDROCK_INVALID_ARGUMENT;
        value=states[i].state;
    }
    if(value==UINT32_MAX) return BEDROCK_UNSUPPORTED;
    *output=value;return BEDROCK_OK;
}

int applyBedrockTerrainSurfacePipelineModel(const BedrockTerrainSurfacePipeline *p,
    const uint32_t *blocks,size_t height,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256])
{
    if(!p || !p->generator || !p->surfaceNoise
        || !p->contexts || !blocks || !rng || !output || !results
        || (p->surfaceSetup ? (p->adjustmentNoise || p->temperatureNoise)
                            : (!p->adjustmentNoise || !p->temperatureNoise))
        || (p->stateCount && !p->states) || (unsigned)p->deriveVanillaSteep>1
        || (unsigned)p->deriveVanillaFrozenTemperature>1 || (p->deriveVanillaSteep && p->steep)
        || (unsigned)p->deriveVanillaSpecialized>1
        || (p->deriveVanillaFrozenTemperature && (!p->frozen || p->frozen->temperatures))
        || (p->deriveVanillaSpecialized && (!p->surfaceSetup || p->mesa118!=1 || p->frozen || p->mesa
            || p->vanillaMesa || p->legacy || p->deriveVanillaFrozenTemperature))
        || (p->vanillaMesa && (p->mesa || p->mesa118!=1)))
        return BEDROCK_INVALID_ARGUMENT;
    const BedrockBiomeTemperatureNoise *temperature=p->surfaceSetup?&p->surfaceSetup->temperature:p->temperatureNoise;
    const BedrockSurfaceAdjustmentNoise *adjustNoise=p->surfaceSetup?&p->surfaceSetup->adjustment:p->adjustmentNoise;
    int64_t wx=(int64_t)p->chunkX*16,wz=(int64_t)p->chunkZ*16;
    if(wx < -30000000 || wx>29999985 || wz < -30000000 || wz>29999985)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSurfaceColumnContext *contexts=malloc(256*sizeof(*contexts));
    if(!contexts) return BEDROCK_OUT_OF_MEMORY;
    uint16_t map[256];int biomes[256],builders[256];float surface[256];
    int status=prepareBedrockTerrainSurfaceWithTemperatureModel(p->generator,p->providerSeed,
        p->blendingNoise,temperature,(int)wx,p->bottom,(int)wz,p->top,p->worldSeaLevel,
        height,blocks,p->airState,p->mesa118,p->blends,p->states,p->stateCount,p->contexts,
        map,biomes,builders,contexts);
    if(!status) status=sampleBedrockSurfaceGridModel(MCBE_1_18_30,p->surfaceNoise,p->chunkX,p->chunkZ,surface);
    BedrockSurfaceAdjustmentChunkInput adjustment={adjustNoise,NULL,p->states,p->stateCount,0};
    BedrockSteepSurfaceChunkInput steep;BedrockSurfaceSlopeDirections dirs[256];uint32_t materials[256];
    const BedrockSteepSurfaceChunkInput *useSteep=p->steep;
    if(!status && p->deriveVanillaSteep) {
        status=prepareBedrockSteepChunkAssetsModel(MCBE_1_18_30,biomes,p->states,p->stateCount,dirs,materials);
        if(!status) { steep.directions=dirs;steep.materials=materials;useSteep=&steep; }
    }
    if(useSteep) {
        if(useSteep!=&steep) steep=*useSteep;
        steep.heightMap=map;steep.heightCount=256;steep.origin=p->bottom;
    }
    BedrockBiomeTemperatureParameters temperatures[256];BedrockFrozenSurfaceChunkInput frozen;
    const BedrockFrozenSurfaceChunkInput *useFrozen=p->frozen;
    if(useFrozen && p->surfaceSetup && !useFrozen->noise) {
        frozen=*useFrozen;frozen.noise=&p->surfaceSetup->frozen;useFrozen=&frozen;
    }
    if(!status && p->deriveVanillaFrozenTemperature) {
        status=getBedrockBiomeTemperatureChunkParametersModel(MCBE_1_18_30,biomes,temperatures);
        if(!status) { if(useFrozen!=&frozen) frozen=*useFrozen;frozen.temperatures=temperatures;useFrozen=&frozen; }
    }
    BedrockMesaSurfaceChunkColumn118 mesa[256];
    const BedrockMesaSurfaceChunkColumn118 *useMesa=p->mesa;
    BedrockMesaSurfaceStates118 mesaStates;uint32_t upperState=p->upperState;
    if(!status && p->deriveVanillaSpecialized) {
        int hasFrozen=0,hasMesa=0,hasSwamp=0;
        for(int i=0;i<256;i++) { hasFrozen|=builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN;
            hasMesa|=builders[i]==BEDROCK_BUILDER_MESA_118;hasSwamp|=builders[i]==BEDROCK_BUILDER_SWAMP; }
        if(hasFrozen) {
            uint32_t ice,snow;
            status=bindSurfaceDefaultState(p->states,p->stateCount,"packed_ice",&ice);
            if(!status) status=bindSurfaceDefaultState(p->states,p->stateCount,"snow",&snow);
            if(!status) status=getBedrockBiomeTemperatureChunkParametersModel(MCBE_1_18_30,biomes,temperatures);
            if(!status) { frozen=(BedrockFrozenSurfaceChunkInput){&p->surfaceSetup->frozen,temperatures,ice,snow};useFrozen=&frozen; }
        }
        if(!status && hasMesa) {
            status=bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,p->states,p->stateCount,&mesaStates);
            if(!status) status=prepareBedrockMesaChunkColumns118Model(MCBE_1_18_30,biomes,&p->surfaceSetup->mesa,
                &mesaStates,p->surfaceSetup->mesaBands,p->bottom,mesa);
            if(!status) useMesa=mesa;
        }
        if(!status && hasSwamp) status=bindSurfaceDefaultState(p->states,p->stateCount,"waterlily",&upperState);
    }
    if(!status && p->vanillaMesa) {
        const BedrockMesaNoise118 *noise=p->vanillaMesa->noise;
        const uint8_t *bands=p->vanillaMesa->bands;
        if(p->surfaceSetup) { if(!noise) noise=&p->surfaceSetup->mesa; if(!bands) bands=p->surfaceSetup->mesaBands; }
        status=prepareBedrockMesaChunkColumns118Model(MCBE_1_18_30,biomes,noise,
            p->vanillaMesa->states,bands,p->bottom,mesa);
        if(!status) useMesa=mesa;
    }
    if(!status) status=applyBedrockSurfaceChunkWithBiomeAdjustmentsModel(MCBE_1_18_30,biomes,
        contexts,builders,temperature,useFrozen,useMesa,p->legacy,useSteep?&steep:NULL,
        &adjustment,(int)wx,(int)wz,blocks,height,surface,p->floorState,upperState,rng,output,results);
    free(contexts);return status;
}

int sampleBedrockTerrainAquiferModel(const BedrockGenerator *g,
    const BedrockAquiferNoise *noise, const BedrockBlendingNoise *blendingNoise,
    int blockX, int blockY, int blockZ, int16_t bottom, int16_t top, int16_t seaLevel,
    const BedrockTerrainColumnBlend blends[3][13], BedrockAquiferResult *output)
{
    if(!output) return BEDROCK_INVALID_ARGUMENT;
    if(blockY < -54)
        return sampleBedrockAquiferModel(MCBE_1_18_30,NULL,blockX,blockY,blockZ,seaLevel,NULL,output);
    if(!g || !noise) return BEDROCK_INVALID_ARGUMENT;
    BedrockAquiferPoint points[3];
    int status=findBedrockAquiferSitesModel(g->release,noise->factory,blockX,blockY,blockZ,points);
    if(status) return status;
    const int offsets[13][2]={{-2,-1},{-1,-1},{0,-1},{1,-1},{-3,0},{-2,0},{-1,0},
        {0,0},{1,0},{-2,1},{-1,1},{0,1},{1,1}};
    int16_t heights[3][13]={{0}};
    for(int i=0;i<3;i++)
    {
        if(i && sub(1,mul((float)(points[1].distanceSquared-points[0].distanceSquared),.04f))<=-1)
            break;
        for(int j=0;j<13;j++)
        {
            int x=points[i].x+offsets[j][0]*16,z=points[i].z+offsets[j][1]*16;
            int qx=x/4-(x%4<0),qz=z/4-(z%4<0);
            status=sampleBedrockPreliminaryHeightModel(g,blendingNoise,qx,qz,bottom,top,
                blends?&blends[i][j]:NULL,&heights[i][j]);
            if(status) return status;
            int above=heights[i][j]+8,y=points[i].y;
            if((j==7 && y-12>above) || (y+12>above && above<seaLevel)) break;
        }
    }
    return sampleBedrockAquiferModel(g->release,noise,blockX,blockY,blockZ,seaLevel,heights,output);
}

int initBedrockTerrainStateModel(int release, BedrockTerrainState *state, uint64_t worldSeed)
{
    if(release!=MCBE_1_18_30 || !state) return BEDROCK_INVALID_ARGUMENT;
    // Do not build a temporary: density has pointers into its own storage.
    initBedrockDensityNoiseModel(release,&state->density,worldSeed);
    initBedrockSurfaceNoiseModel(release,&state->surface,worldSeed);
    initBedrockNoodleNoiseModel(release,&state->noodle,worldSeed);
    initBedrockOreNoiseModel(release,&state->ore,worldSeed);
    initBedrockAquiferNoiseModel(release,&state->aquifer,worldSeed);
    initBedrockBaseStoneFactoryModel(release,state->baseFactory,worldSeed);
    return BEDROCK_OK;
}

int generateBedrockTerrainGridModel(const BedrockTerrainState *state,
    int chunkX, int chunkZ, int16_t bottom, int16_t top,
    const BedrockTerrainColumnBlend *blends, const BedrockCachedDensityEntry *entries,
    BedrockSolidDensityGrid *output)
{
    if(!state) return BEDROCK_INVALID_ARGUMENT;
    return sampleBedrockSolidDensityGridModel(state->density.generator.release,&state->density,
        &state->noodle,&state->ore,chunkX,chunkZ,bottom,top,blends,entries,output);
}

int sampleBedrockTerrainBlockModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid, const BedrockTerrainMetadata *metadata,
    int localX, int localY, int localZ, BedrockTerrainBlockResult *output)
{
    if(!state || !metadata || !output) return BEDROCK_INVALID_ARGUMENT;
    const BedrockTerrainSelectionContext context={
        &state->density.generator,&state->ore,&state->aquifer,&state->density.blending,
        metadata->pieces,metadata->pieceCount,metadata->structureKernel,state->baseFactory,
        metadata->heightBlends,metadata->top,metadata->seaLevel,metadata->allowFluidUpdate};
    BedrockTerrainBlockResult result={0};
    int release=state->density.generator.release;
    int status=sampleBedrockTerrainSelectionModel(release,grid,&context,localX,localY,localZ,&result.selection);
    if(status) return status;
    status=resolveBedrockTerrainBlockModel(release,&result.selection,&result.block);
    if(status) return status;
    *output=result;
    return BEDROCK_OK;
}

int bindBedrockTerrainStatesModel(int release, const BedrockSurfaceNamedState *states,
    size_t count, uint32_t tokens[13])
{
    if(release!=MCBE_1_18_30 || !tokens || (count && !states)) return BEDROCK_INVALID_ARGUMENT;
    static const char *names[]={"stone","deepslate","air","water","lava","flowing_water",
        "flowing_lava","copper_ore","raw_copper_block","stone","deepslate_iron_ore",
        "raw_iron_block","tuff"};
    for(size_t i=0;i<count;i++)
        if(!states[i].material.name || !*states[i].material.name
            || !states[i].material.statesJson || !*states[i].material.statesJson
            || states[i].state==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
    uint32_t result[13];
    for(int block=0;block<13;block++)
    {
        result[block]=UINT32_MAX;
        const char *properties=block==BEDROCK_TERRAIN_GRANITE?"{\"stone_type\":\"granite\"}":"{}";
        for(size_t i=0;i<count;i++)
        {
            const char *name=states[i].material.name;
            if(strncmp(name,"minecraft:",10)==0) name+=10;
            if(strcmp(name,names[block]) || strcmp(states[i].material.statesJson,properties)) continue;
            if(result[block]!=UINT32_MAX && result[block]!=states[i].state) return BEDROCK_INVALID_ARGUMENT;
            result[block]=states[i].state;
        }
        if(result[block]==UINT32_MAX) return BEDROCK_UNSUPPORTED;
        for(int j=0;j<block;j++) if(result[j]==result[block]) return BEDROCK_INVALID_ARGUMENT;
    }
    memcpy(tokens,result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockTerrainBlockVolumeModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid, const BedrockTerrainMetadata *metadata,
    const BedrockSurfaceNamedState *states, size_t count, int firstY, size_t height,
    uint32_t *output)
{
    if(!state || !grid || !metadata || !output || firstY<0 || firstY>=320
        || !height || height>(size_t)(320-firstY)) return BEDROCK_INVALID_ARGUMENT;
    uint32_t tokens[13];
    int status=bindBedrockTerrainStatesModel(state->density.generator.release,states,count,tokens);
    if(status) return status;
    size_t bytes=256*height*sizeof(*output);
    uint32_t *generated=malloc(bytes);
    if(!generated) return BEDROCK_OUT_OF_MEMORY;
    for(int x=0;x<16;x++) for(int z=0;z<16;z++) for(size_t y=0;y<height;y++)
    {
        BedrockTerrainBlockResult block;
        status=sampleBedrockTerrainBlockModel(state,grid,metadata,x,firstY+(int)y,z,&block);
        if(status) { free(generated);return status; }
        generated[((size_t)x*16+z)*height+y]=tokens[block.block];
    }
    memcpy(output,generated,bytes);
    free(generated);
    return BEDROCK_OK;
}

int applyBedrockTerrainGridSurfaceModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid,const BedrockTerrainMetadata *metadata,
    const BedrockTerrainSurfacePipeline *pipeline,size_t height,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult results[256])
{
    if(!state || !grid || !metadata || !pipeline || !pipeline->generator || !rng || !output || !results
        || !height || height>320 || grid->chunkX!=pipeline->chunkX || grid->chunkZ!=pipeline->chunkZ
        || grid->density.heightBias!=pipeline->bottom || pipeline->bottom%8
        || pipeline->top<=pipeline->bottom || height>(size_t)((int)pipeline->top-pipeline->bottom)
        || metadata->top!=pipeline->top || metadata->seaLevel!=pipeline->worldSeaLevel
        || state->density.generator.release!=pipeline->generator->release
        || state->density.generator.dimension!=pipeline->generator->dimension
        || state->density.generator.seed!=pipeline->generator->seed)
        return BEDROCK_INVALID_ARGUMENT;
    uint32_t tokens[13];
    int status=bindBedrockTerrainStatesModel(state->density.generator.release,pipeline->states,
        pipeline->stateCount,tokens);
    if(status) return status;
    if(tokens[BEDROCK_TERRAIN_AIR]!=pipeline->airState) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *terrain=malloc(256*height*sizeof(*terrain));
    if(!terrain) return BEDROCK_OUT_OF_MEMORY;
    status=sampleBedrockTerrainBlockVolumeModel(state,grid,metadata,pipeline->states,
        pipeline->stateCount,0,height,terrain);
    if(!status) status=applyBedrockTerrainSurfacePipelineModel(pipeline,terrain,height,rng,output,results);
    free(terrain);return status;
}

int buildBedrockSubchunkPaletteModel(int release, const uint32_t *blocks,
    size_t height, int firstY, BedrockSubchunkPaletteModel *output)
{
    if(release!=MCBE_1_18_30 || !blocks || !output || height<16 || height>32768
        || firstY<0 || (size_t)firstY>height-16) return BEDROCK_INVALID_ARGUMENT;
    BedrockSubchunkPaletteModel result={0};
    for(int column=0;column<256;column++) for(int y=0;y<16;y++)
    {
        uint32_t state=blocks[(size_t)column*height+firstY+y];
        if(state==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
        uint32_t index=0;
        while(index<result.paletteCount && result.palette[index]!=state) index++;
        if(index==result.paletteCount) result.palette[result.paletteCount++]=state;
        result.indices[column*16+y]=(uint16_t)index;
    }
    uint32_t n=result.paletteCount;
    result.bitsPerBlock=n<=1?0:n<=2?1:n<=4?2:n<=8?3:n<=16?4:n<=32?5:n<=64?6:n<=256?8:16;
    *output=result;
    return BEDROCK_OK;
}

int countBedrockGeneratedSubchunksModel(int release, const uint32_t *blocks,
    size_t height, uint32_t airState, size_t *output)
{
    if(release!=MCBE_1_18_30 || !blocks || !output || height<16 || height>32768
        || height%16 || airState==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
    size_t highest=0;
    for(int column=0;column<256;column++) for(size_t y=0;y<height;y++)
    {
        uint32_t state=blocks[(size_t)column*height+y];
        if(state==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
        if(state!=airState && y>highest) highest=y;
    }
    *output=highest/16+1;
    return BEDROCK_OK;
}

int getBedrockChunkInitialFillModel(int release,int mode,uint32_t airState,
    uint32_t placeholderState,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !output) return BEDROCK_INVALID_ARGUMENT;
    uint32_t state;
    if(mode==0 || mode==1 || mode==4) state=airState;
    else if(mode==3) state=placeholderState;
    else return BEDROCK_UNSUPPORTED;
    if(state==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
    *output=state;return BEDROCK_OK;
}

int initializeBedrockChunkVolumeModel(int release,const BedrockOverworldHeightsModel *heights,
    int mode,uint32_t airState,uint32_t placeholderState,uint32_t *output)
{
    if(!heights || !output || heights->minimumY%16 || heights->maximumY%16)
        return BEDROCK_INVALID_ARGUMENT;
    int span=(int)heights->maximumY-heights->minimumY;
    if(span<=0 || span>=32768 || heights->minimumY/16 < -128 || heights->maximumY/16 > 127)
        return BEDROCK_INVALID_ARGUMENT;
    uint32_t fill;int status=getBedrockChunkInitialFillModel(release,mode,airState,placeholderState,&fill);
    if(status) return status;
    for(size_t i=0;i<(size_t)span*256;i++) output[i]=fill;
    return BEDROCK_OK;
}

int transferBedrockGeneratedVolumeModel(int release, const BedrockOverworldHeightsModel *heights,
    const uint32_t *generated, size_t generatedHeight, uint32_t airState,
    const uint32_t *initialVolume, uint32_t *output, size_t *transferredSubchunks)
{
    if(release!=MCBE_1_18_30 || !heights || !generated || !initialVolume || !output
        || !transferredSubchunks || heights->minimumY%16 || heights->maximumY%16)
        return BEDROCK_INVALID_ARGUMENT;
    int span=(int)heights->maximumY-heights->minimumY;
    if(span<=0 || span>=32768 || generatedHeight>(size_t)span) return BEDROCK_INVALID_ARGUMENT;
    size_t count;
    int status=countBedrockGeneratedSubchunksModel(release,generated,generatedHeight,airState,&count);
    if(status) return status;
    size_t total=(size_t)span*256,copyHeight=count*16;
    for(size_t i=0;i<total;i++) if(initialVolume[i]==UINT32_MAX) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *result=malloc(total*sizeof(*result));
    if(!result) return BEDROCK_OUT_OF_MEMORY;
    memcpy(result,initialVolume,total*sizeof(*result));
    for(int column=0;column<256;column++)
        memcpy(result+(size_t)column*span,generated+(size_t)column*generatedHeight,copyHeight*sizeof(*result));
    memcpy(output,result,total*sizeof(*result));
    *transferredSubchunks=count;
    free(result);
    return BEDROCK_OK;
}

int applyBedrockTerrainGridDimensionModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid,const BedrockTerrainMetadata *metadata,
    const BedrockTerrainSurfacePipeline *pipeline,const BedrockOverworldHeightsModel *heights,
    size_t generatedHeight,const uint32_t *initialVolume,BedrockRandom *rng,
    uint32_t *output,size_t *transferredSubchunks,BedrockSurfaceColumnRandomResult results[256])
{
    if(!pipeline || !heights || !rng || !output || !transferredSubchunks || !results
        || !generatedHeight || generatedHeight>320 || generatedHeight%16
        || heights->minimumY!=pipeline->bottom || heights->maximumY!=pipeline->top
        || heights->seaLevel!=pipeline->worldSeaLevel) return BEDROCK_INVALID_ARGUMENT;
    uint32_t *fresh=NULL;
    if(!initialVolume) {
        int span=(int)heights->maximumY-heights->minimumY;
        if(span<=0 || span>=32768 || heights->minimumY%16 || heights->maximumY%16)
            return BEDROCK_INVALID_ARGUMENT;
        fresh=malloc((size_t)span*256*sizeof(*fresh));
        if(!fresh) return BEDROCK_OUT_OF_MEMORY;
        int status=initializeBedrockChunkVolumeModel(MCBE_1_18_30,heights,0,pipeline->airState,UINT32_MAX,fresh);
        if(status) { free(fresh);return status; }
        initialVolume=fresh;
    }
    uint32_t *generated=malloc(256*generatedHeight*sizeof(*generated));
    if(!generated) { free(fresh);return BEDROCK_OUT_OF_MEMORY; }
    BedrockRandom stream=*rng;BedrockSurfaceColumnRandomResult staged[256];size_t count;
    int status=applyBedrockTerrainGridSurfaceModel(state,grid,metadata,pipeline,generatedHeight,
        &stream,generated,staged);
    if(!status) status=transferBedrockGeneratedVolumeModel(MCBE_1_18_30,heights,generated,
        generatedHeight,pipeline->airState,initialVolume,output,&count);
    if(!status) { *rng=stream;*transferredSubchunks=count;memcpy(results,staged,sizeof(staged)); }
    free(generated);free(fresh);return status;
}

int generateBedrockTerrainDimensionModel(const BedrockTerrainState *state,
    const BedrockTerrainColumnBlend *gridBlends,const BedrockCachedDensityEntry *gridEntries,
    const BedrockTerrainMetadata *metadata,const BedrockTerrainSurfacePipeline *pipeline,
    const BedrockOverworldHeightsModel *heights,size_t generatedHeight,const uint32_t *initialVolume,
    BedrockRandom *rng,uint32_t *output,size_t *transferredSubchunks,
    BedrockSurfaceColumnRandomResult results[256])
{
    if(!state || !metadata || !pipeline || !heights || !rng || !output || !transferredSubchunks || !results)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockSolidDensityGrid *grid=malloc(sizeof(*grid));
    if(!grid) return BEDROCK_OUT_OF_MEMORY;
    int status=generateBedrockTerrainGridModel(state,pipeline->chunkX,pipeline->chunkZ,
        pipeline->bottom,pipeline->top,gridBlends,gridEntries,grid);
    if(!status) status=applyBedrockTerrainGridDimensionModel(state,grid,metadata,pipeline,heights,
        generatedHeight,initialVolume,rng,output,transferredSubchunks,results);
    free(grid);return status;
}

int packBedrockSubchunkIndicesModel(int release, const BedrockSubchunkPaletteModel *palette,
    const uint32_t *initialWords, size_t initialCount, BedrockPackedSubchunkModel *output)
{
    if(release!=MCBE_1_18_30 || !palette || !output || !palette->paletteCount
        || palette->paletteCount>4096 || (!initialWords && initialCount)) return BEDROCK_INVALID_ARGUMENT;
    uint32_t n=palette->paletteCount;
    unsigned bits=n<=1?0:n<=2?1:n<=4?2:n<=8?3:n<=16?4:n<=32?5:n<=64?6:n<=256?8:16;
    if(palette->bitsPerBlock!=bits) return BEDROCK_INVALID_ARGUMENT;
    unsigned lanes=bits?32/bits:0;
    size_t count=bits?(4096+lanes-1)/lanes:0;
    if(initialWords && initialCount!=count) return BEDROCK_INVALID_ARGUMENT;
    BedrockPackedSubchunkModel result={0};
    result.wordCount=(uint32_t)count;result.bitsPerBlock=(uint8_t)bits;
    if(initialWords && count) memcpy(result.words,initialWords,count*sizeof(*initialWords));
    uint32_t indexMask=bits==16?0xfff:bits?((UINT32_C(1)<<bits)-1):0;
    for(unsigned i=0;i<4096;i++)
    {
        uint32_t index=palette->indices[i];
        if(index>=n) return BEDROCK_INVALID_ARGUMENT;
        if(!bits) continue;
        unsigned shift=(i%lanes)*bits,word=i/lanes;
        uint32_t mask=indexMask<<shift;
        result.words[word]=(result.words[word]&~mask)|(index<<shift);
    }
    *output=result;
    return BEDROCK_OK;
}

int resolveBedrockTerrainBlockModel(int release, const BedrockTerrainSelectionResult *selection,
    int *block)
{
    if(release!=MCBE_1_18_30 || !selection || !block) return BEDROCK_INVALID_ARGUMENT;
    static const int fluids[]={BEDROCK_TERRAIN_AIR,BEDROCK_TERRAIN_WATER,
        BEDROCK_TERRAIN_LAVA,BEDROCK_TERRAIN_FLOWING_WATER,BEDROCK_TERRAIN_FLOWING_LAVA};
    static const int ores[]={BEDROCK_TERRAIN_COPPER_ORE,BEDROCK_TERRAIN_RAW_COPPER_BLOCK,
        BEDROCK_TERRAIN_GRANITE,BEDROCK_TERRAIN_DEEPSLATE_IRON_ORE,
        BEDROCK_TERRAIN_RAW_IRON_BLOCK,BEDROCK_TERRAIN_TUFF};
    int kind=selection->fluid.selection,result;
    if(kind==BEDROCK_SELECT_SOLID)
    {
        if(selection->baseAlternate<0 || selection->baseAlternate>1
            || selection->oreChoice<0 || selection->oreChoice>6) return BEDROCK_INVALID_ARGUMENT;
        result=selection->oreChoice ? ores[selection->oreChoice-1]
            : selection->baseAlternate ? BEDROCK_TERRAIN_DEEPSLATE : BEDROCK_TERRAIN_STONE;
    }
    else
    {
        if(kind<BEDROCK_SELECT_AIR || kind>BEDROCK_SELECT_UPDATING_LAVA)
            return BEDROCK_INVALID_ARGUMENT;
        result=fluids[kind-BEDROCK_SELECT_AIR];
    }
    *block=result;
    return BEDROCK_OK;
}

int sampleBedrockTerrainSelectionModel(int release, const BedrockSolidDensityGrid *grid,
    const BedrockTerrainSelectionContext *context, int localX, int localY, int localZ,
    BedrockTerrainSelectionResult *output)
{
    if(release!=MCBE_1_18_30 || !grid || !context || !output
        || grid->chunkX < -1875000 || grid->chunkX>1875000
        || grid->chunkZ < -1875000 || grid->chunkZ>1875000)
        return BEDROCK_INVALID_ARGUMENT;
    float cut,delta;
    int status=sampleBedrockBlockDensityModel(release,&grid->density,localX,localY,localZ,&cut);
    if(status) return status;
    int x=grid->chunkX*16+localX,z=grid->chunkZ*16+localZ;
    int bias=grid->density.heightBias,y=(bias/8-(bias%8<0))*8+localY;
    status=sampleBedrockPieceAdaptationModel(release,context->pieces,context->pieceCount,
        context->structureKernel,cut,x,y,z,&delta);
    if(status) return status;
    BedrockAquiferResult aquifer;
    const BedrockAquiferResult *fluid=NULL;
    if(add(cut,delta)<=0)
    {
        status=sampleBedrockTerrainAquiferModel(context->generator,context->aquifer,context->blending,
            x,y,z,grid->density.heightBias,context->top,context->seaLevel,context->heightBlends,&aquifer);
        if(status) return status;
        fluid=&aquifer;
    }
    BedrockTerrainSelectionResult result={0};
    status=selectBedrockDensityFluidModel(release,cut,delta,y,fluid,context->allowFluidUpdate,&result.fluid);
    if(status) return status;
    if(result.fluid.selection==BEDROCK_SELECT_SOLID)
    {
        if(!context->ore || !context->baseFactory) return BEDROCK_INVALID_ARGUMENT;
        status=selectBedrockBaseStoneModel(release,context->baseFactory,x,y,z,&result.baseAlternate);
        if(status) return status;
        float fields[3],gap,p[3]={(float)x,(float)y,(float)z};
        for(int f=0;f<3;f++)
        {
            status=interpolateBedrockDensityGridModel(release,grid->ore[f],localX,localY,localZ,fields+f);
            if(status) return status;
        }
        status=sampleOreField(release,context->ore,p,3,&gap);
        if(status) return status;
        const int bounds[2][2]={{0,50},{-60,-8}};
        status=selectBedrockOreVeinModel(release,context->ore->factory,bounds,x,y,z,fields,gap,&result.oreChoice);
        if(status) return status;
    }
    *output=result;
    return BEDROCK_OK;
}

int sampleBedrockTerrainColumnGridModel(const BedrockGenerator *g,
    const BedrockJaggedNoise *jaggedNoise, const Spline *jaggedSpline,
    int chunkX, int chunkZ, const BedrockTerrainColumnBlend *blends,
    const BedrockBlendingNoise *blendingNoise, BedrockTerrainColumnGrid *output)
{
    if(!g || !output || chunkX < -1875000 || chunkX > 1875000
        || chunkZ < -1875000 || chunkZ > 1875000) return BEDROCK_INVALID_ARGUMENT;
    BedrockTerrainColumnGrid result;
    result.originQuartX=chunkX*4-2; result.originQuartZ=chunkZ*4-2;
    for(int x=0;x<8;x++) for(int z=0;z<8;z++)
    {
        int index=x*8+z,qx=result.originQuartX+x,qz=result.originQuartZ+z;
        BedrockTerrainColumn *column=result.columns+index;
        int status=sampleBedrockTerrainColumnModel(g,jaggedNoise,jaggedSpline,qx,qz,column);
        if(status) return status;
        if(!blends) continue;
        const BedrockTerrainColumnBlend *blend=blends+index;
        float parameters[3]={column->offset,column->factor,column->jagged},values[3];
        switch(blend->mode)
        {
        case BEDROCK_COLUMN_CONTEXT_ABSENT: continue;
        case BEDROCK_COLUMN_CONTEXT_CACHED:
            status=blendBedrockTerrainParametersModel(g->release,parameters,
                blend->distance,blend->height,values);
            break;
        case BEDROCK_COLUMN_LEGACY_ABSENT:
        case BEDROCK_COLUMN_LEGACY_PATCH:
            status=applyBedrockLegacyTerrainPatchModel(g->release,blendingNoise,parameters,
                blend->mode==BEDROCK_COLUMN_LEGACY_PATCH ? blend->corners : NULL,
                qx,qz,blend->originQuartX,blend->originQuartZ,blend->heightBias,values);
            break;
        default: return BEDROCK_INVALID_ARGUMENT;
        }
        if(status) return status;
        column->offset=values[0]; column->factor=values[1]; column->jagged=values[2];
    }
    *output=result;
    return BEDROCK_OK;
}

int initBedrockAncientCityClimateModel(int release,
    BedrockAncientCityClimateModel *model, uint64_t worldSeed)
{
    if((release!=MCBE_1_19_0 && release!=MCBE_1_20_0 &&
         release!=MCBE_1_21_0 && release!=MCBE_1_21_90 &&
         release!=MCBE_1_21_130 && release!=MCBE_1_26_10 &&
         release!=MCBE_1_26_30 && release!=MCBE_1_26_50) || !model)
        return BEDROCK_INVALID_ARGUMENT;
    int status=setupBedrockGenerator(&model->backing,MCBE_1_18_30,0);
    if(status!=BEDROCK_OK) return status;
    return applyBedrockSeed(&model->backing,DIM_OVERWORLD,worldSeed);
}

int sampleBedrockAncientCityClimateModel(const BedrockAncientCityClimateModel *model,
    int blockX, int blockZ, int64_t parameters[6])
{
    if(!model || !parameters) return BEDROCK_INVALID_ARGUMENT;
    return sampleBedrockClimatePointModel(&model->backing,blockX,-27,blockZ,parameters);
}

int selectBedrockAncientCityStoredBiomeLatticeModel(int release, uint32_t providerSeed,
    int blockX, int blockZ, Pos3 *samplePosition)
{
    if((release!=MCBE_1_19_0 && release!=MCBE_1_20_0 &&
         release!=MCBE_1_21_0 && release!=MCBE_1_21_90 &&
         release!=MCBE_1_21_130 && release!=MCBE_1_26_10 &&
         release!=MCBE_1_26_30 && release!=MCBE_1_26_50) || !samplePosition ||
       blockX < -30000000 || blockX > 30000000 ||
       blockZ < -30000000 || blockZ > 30000000) return BEDROCK_INVALID_ARGUMENT;
    int32_t cell[3];
    int status=selectBedrockSeededBiomeLatticeModel(MCBE_1_18_30,providerSeed,
        blockX,-27,blockZ,cell);
    if(status!=BEDROCK_OK) return status;
    Pos3 out={cell[0]*8,cell[1]*8,cell[2]*8};
    *samplePosition=out;
    return BEDROCK_OK;
}

int estimateBedrockAncientCityStoredDeepDarkModel(const BedrockAncientCityClimateModel *model,
    uint32_t providerSeed, int blockX, int blockZ, int *isDeepDark)
{
    if(!model || !isDeepDark) return BEDROCK_INVALID_ARGUMENT;
    Pos3 sample;
    int status=selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,
        providerSeed,blockX,blockZ,&sample);
    if(status!=BEDROCK_OK) return status;
    int64_t parameters[6];
    status=sampleBedrockClimatePointModel(&model->backing,sample.x,sample.y,sample.z,parameters);
    if(status!=BEDROCK_OK) return status;
    return estimateBedrockAncientCityDeepDarkClimateModel(MCBE_1_19_0,parameters,isDeepDark);
}

int estimateBedrockAncientCityCandidateBiomeModel(const BedrockAncientCityClimateModel *model,
    int regionX, int regionZ, BedrockAncientCityCandidateEstimate *result)
{
    if(!model || !result) return BEDROCK_INVALID_ARGUMENT;
    BedrockAncientCityCandidateEstimate out={0};
    int status=getBedrockStructureCandidate(MCBE_1_19_0,Ancient_City,
        model->backing.seed,regionX,regionZ,&out.candidate);
    if(status!=BEDROCK_OK) return status;
    int64_t parameters[6];
    status=sampleBedrockAncientCityClimateModel(model,out.candidate.x,out.candidate.z,parameters);
    if(status!=BEDROCK_OK) return status;
    status=certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,parameters,&out.deepDark);
    if(status==BEDROCK_OK) out.climateCertified=1;
    else if(status==BEDROCK_UNSUPPORTED)
        status=estimateBedrockAncientCityDeepDarkClimateModel(MCBE_1_19_0,parameters,&out.deepDark);
    if(status!=BEDROCK_OK) return status;
    *result=out;
    return BEDROCK_OK;
}

int checkBedrockAncientCityBiomeCacheGateModel(int release,
    const DoublePerlinNoise *noise, int quartX, int quartZ, float columnValue,
    float *gateValue, int *acceptCache)
{
    if(release!=MCBE_1_19_0 || !noise || !gateValue || !acceptCache ||
       !isfinite(columnValue) || quartX < -7500000 || quartX > 7500000 ||
       quartZ < -7500000 || quartZ > 7500000) return BEDROCK_INVALID_ARGUMENT;
    float x=mul((float)quartX,0.2f), z=mul((float)quartZ,0.2f), sampled;
    int status=sampleBedrockDoublePerlinFloatModel(MCBE_1_18_30,noise,x,0,z,&sampled);
    if(status!=BEDROCK_OK) return status;
    float value=add(mul(sampled,0.2857142984867096f),
        mul(columnValue,0.0357142873108387f));
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *gateValue=value;
    *acceptCache=value<=0.5f;
    return BEDROCK_OK;
}

int updateBedrockAncientCityCacheDistanceModel(int release, int targetQuartX,
    int targetQuartZ, int sourceChunkX, int sourceChunkZ,
    const int16_t boundary[16], int destinationResolved, float currentDistance,
    float *distance, int *nearestBoundary)
{
    if(release!=MCBE_1_19_0 || !boundary || !distance || !nearestBoundary ||
       (destinationResolved!=0 && destinationResolved!=1) ||
       !isfinite(currentDistance) || currentDistance<0 ||
       targetQuartX < -7500000 || targetQuartX > 7500000 ||
       targetQuartZ < -7500000 || targetQuartZ > 7500000 ||
       sourceChunkX < -1875007 || sourceChunkX > 1875007 ||
       sourceChunkZ < -1875007 || sourceChunkZ > 1875007)
        return BEDROCK_INVALID_ARGUMENT;
    float best=currentDistance;
    int nearest=-1;
    if(!destinationResolved)
    {
        for(int x=0;x<=4;x++) for(int z=0;z<=4;z++)
        {
            int index=x==4 ? 15-z : z==4 ? x+7 : x==0 ? z+3 : z==0 ? 3-x : -1;
            if(index<0 || boundary[index]==INT16_MAX) continue;
            float dx=sub((float)(sourceChunkX*4+x),(float)targetQuartX);
            float dz=sub((float)(sourceChunkZ*4+z),(float)targetQuartZ);
            float candidate=sqrtf(add(mul(dz,dz),mul(dx,dx)));
            if(candidate<=28.0f && candidate<best)
            {
                best=candidate;
                nearest=index;
            }
        }
    }
    *distance=best;
    *nearestBoundary=nearest;
    return BEDROCK_OK;
}

int updateBedrockAncientCityCacheBoundaryModel(int release, int targetQuartX,
    int targetQuartZ, int sourceChunkX, int sourceChunkZ, int sourceMinY,
    const int16_t boundary[16], const BedrockAncientCityBoundaryBiomes biomes[16],
    int destinationResolved, float currentDistance, uint8_t currentPaletteIndex,
    BedrockAncientCityCacheBoundaryUpdate *result)
{
    if(!biomes || !result || sourceMinY < -32768 || sourceMinY > 32767)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<16;i++)
        if(biomes[i].count && !biomes[i].values) return BEDROCK_INVALID_ARGUMENT;
    BedrockAncientCityCacheBoundaryUpdate out={0};
    int status=updateBedrockAncientCityCacheDistanceModel(release,targetQuartX,
        targetQuartZ,sourceChunkX,sourceChunkZ,boundary,destinationResolved,
        currentDistance,&out.distance,&out.nearestBoundary);
    if(status!=BEDROCK_OK) return status;
    out.paletteIndex=currentPaletteIndex;
    if(out.nearestBoundary>=0)
    {
        int sourceQuart=sourceMinY/4-(sourceMinY%4<0);
        int index=-7-sourceQuart;
        const BedrockAncientCityBoundaryBiomes *row=biomes+out.nearestBoundary;
        out.paletteIndex=index>=0 && (size_t)index<row->count ? row->values[index] : 255;
    }
    *result=out;
    return BEDROCK_OK;
}

int estimateBedrockAncientCityCandidateBiomeWithCacheModel(
    const BedrockAncientCityClimateModel *model, int regionX, int regionZ,
    int hasCachedBiome, int cachedDeepDark, const DoublePerlinNoise *noise,
    float columnValue, BedrockAncientCityCacheEstimate *result)
{
    if(!model || !result || (hasCachedBiome!=0 && hasCachedBiome!=1) ||
       (cachedDeepDark!=0 && cachedDeepDark!=1))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockAncientCityCacheEstimate out={0};
    int status=getBedrockStructureCandidate(MCBE_1_19_0,Ancient_City,
        model->backing.seed,regionX,regionZ,&out.candidate.candidate);
    if(status!=BEDROCK_OK) return status;
    if(hasCachedBiome)
    {
        float gate;
        int accepted;
        if(!noise)
        {
            if(model->backing.release!=MCBE_1_18_30 ||
               model->backing.dimension!=DIM_OVERWORLD ||
               !model->backing.terrainOffsetSpline)
                return BEDROCK_INVALID_ARGUMENT;
            noise=&model->backing.terrainClimate.climate[NP_SHIFT];
        }
        /* Candidate origins are chunk-aligned, including at negative X/Z. */
        status=checkBedrockAncientCityBiomeCacheGateModel(MCBE_1_19_0,noise,
            out.candidate.candidate.x/4,out.candidate.candidate.z/4,columnValue,
            &gate,&accepted);
        if(status!=BEDROCK_OK) return status;
        if(accepted)
        {
            out.candidate.deepDark=cachedDeepDark;
            out.usedCache=1;
            *result=out;
            return BEDROCK_OK;
        }
    }
    status=estimateBedrockAncientCityCandidateBiomeModel(model,regionX,regionZ,&out.candidate);
    if(status!=BEDROCK_OK) return status;
    *result=out;
    return BEDROCK_OK;
}

int estimateBedrockAncientCityCandidateFromBoundariesModel(
    const BedrockAncientCityClimateModel *model, int regionX, int regionZ,
    const BedrockAncientCityBoundarySource *sources, size_t sourceCount,
    float initialDistance, uint8_t initialPaletteIndex,
    const int *palette, size_t paletteCount, const DoublePerlinNoise *noise,
    BedrockAncientCityBoundaryEstimate *result)
{
    if(!model || !result || (sourceCount && !sources) ||
       (paletteCount && !palette) ||
       !isfinite(initialDistance) || initialDistance<0)
        return BEDROCK_INVALID_ARGUMENT;
    Pos candidate;
    int status=getBedrockStructureCandidate(MCBE_1_19_0,Ancient_City,
        model->backing.seed,regionX,regionZ,&candidate);
    if(status!=BEDROCK_OK) return status;
    BedrockAncientCityBoundaryEstimate out={0};
    out.distance=initialDistance;
    out.paletteIndex=initialPaletteIndex;
    for(size_t i=0;i<sourceCount;i++)
    {
        const BedrockAncientCityBoundarySource *s=sources+i;
        BedrockAncientCityCacheBoundaryUpdate update;
        status=updateBedrockAncientCityCacheBoundaryModel(MCBE_1_19_0,
            candidate.x/4,candidate.z/4,s->chunkX,s->chunkZ,s->minY,
            s->heights,s->biomes,s->destinationResolved,out.distance,
            out.paletteIndex,&update);
        if(status!=BEDROCK_OK) return status;
        out.distance=update.distance;
        out.paletteIndex=update.paletteIndex;
    }
    int hasBiome=out.paletteIndex!=255 && out.paletteIndex<paletteCount &&
        palette[out.paletteIndex]>=0;
    int cachedDeepDark=hasBiome && palette[out.paletteIndex]==deep_dark;
    status=estimateBedrockAncientCityCandidateBiomeWithCacheModel(model,
        regionX,regionZ,hasBiome,cachedDeepDark,noise,out.distance,&out.estimate);
    if(status!=BEDROCK_OK) return status;
    *result=out;
    return BEDROCK_OK;
}

int getBedrockAncientCityCacheSourceChunksModel(int release, int chunkX, int chunkZ,
    BedrockAncientCityCacheSourceChunk *chunks, size_t capacity, size_t *count)
{
    if(release!=MCBE_1_19_0 || !count || (!chunks && capacity) ||
       chunkX < -1875000 || chunkX > 1875000 ||
       chunkZ < -1875000 || chunkZ > 1875000)
        return BEDROCK_INVALID_ARGUMENT;
    const size_t required=193;
    if(!chunks || capacity<required)
    {
        *count=required;
        return chunks ? BEDROCK_INSUFFICIENT_CAPACITY : BEDROCK_OK;
    }
    size_t n=0;
    for(int dx=-7;dx<=7;dx++) for(int dz=-7;dz<=7;dz++)
    {
        if(dx*dx+dz*dz>64) continue;
        chunks[n++]=(BedrockAncientCityCacheSourceChunk){chunkX+dx,chunkZ+dz,
            dx>=-1 && dx<=1 && dz>=-1 && dz<=1};
    }
    *count=n;
    return BEDROCK_OK;
}

int sampleBedrockClimatePointModel(const BedrockGenerator *g, int blockX,
    int blockY, int blockZ, int64_t parameters[6])
{
    if(!g || g->release!=MCBE_1_18_30 || !parameters || !g->terrainOffsetSpline
        || blockX < -30000000 || blockX > 30000000
        || blockZ < -30000000 || blockZ > 30000000)
        return BEDROCK_INVALID_ARGUMENT;
    if(g->dimension!=DIM_OVERWORLD)
        return g->dimension==DIM_NETHER || g->dimension==DIM_END
            ? BEDROCK_UNSUPPORTED : BEDROCK_INVALID_ARGUMENT;
    int qx=blockX/4-(blockX%4<0),qz=blockZ/4-(blockZ%4<0);
    unsigned shortY=(unsigned)blockY&65535u;
    int y=shortY<32768u ? (int)shortY : (int)shortY-65536;
    const DoublePerlinNoise *climate=g->terrainClimate.climate;
    float x=(float)qx,z=(float)qz,sx,sz;
    int status=sampleBedrockDoublePerlinFloatModel(g->release,climate+NP_SHIFT,x,0,z,&sx);
    if(status!=BEDROCK_OK) return status;
    status=sampleBedrockDoublePerlinFloatModel(g->release,climate+NP_SHIFT,z,x,0,&sz);
    if(status!=BEDROCK_OK) return status;
    x=add(mul(sx,4),x); z=add(mul(sz,4),z);
    float values[6];
    const int fields[]={NP_TEMPERATURE,NP_HUMIDITY,NP_CONTINENTALNESS,NP_EROSION,NP_WEIRDNESS};
    for(int i=0;i<5;i++)
    {
        status=sampleBedrockDoublePerlinFloatModel(g->release,climate+fields[i],x,0,z,
            &values[i<4 ? i : 5]);
        if(status!=BEDROCK_OK) return status;
    }
    float w=values[5];
    float ridge=mul(-3,sub(fabsf(sub(fabsf(w),.6666667f)),.33333334f));
    float coords[]={values[2],values[3],ridge,w},rawOffset;
    status=sampleBedrockSplineFloatModel(g->release,g->terrainOffsetSpline,coords,&rawOffset);
    if(status!=BEDROCK_OK) return status;
    float offset=sub(rawOffset,.50375f);
    values[4]=add(sub(1,mul((float)y,.0078125f)),offset);
    int64_t result[6];
    for(int i=0;i<6;i++)
    {
        float scaled=mul(values[i],10000);
        if(!isfinite(scaled) || scaled < -9223372036854775808.0f
            || scaled >= 9223372036854775808.0f) return BEDROCK_INVALID_ARGUMENT;
        result[i]=(int64_t)scaled;
    }
    memcpy(parameters,result,sizeof(result));
    return BEDROCK_OK;
}

static int validClimateNode(const BedrockClimateTreeNode *n, size_t count)
{
    if(n->isLeaf>1 || (n->isLeaf && n->childCount)) return 0;
    if(!n->isLeaf && (n->firstChild>count || n->childCount>count-n->firstChild)) return 0;
    for(int i=0;i<7;i++) if(n->range[i][0]>n->range[i][1]) return 0;
    return 1;
}
static uint64_t climateDistance(const BedrockClimateTreeNode *n, const int64_t p[7])
{
    uint64_t total=0;
    for(int i=0;i<7;i++)
    {
        uint64_t d=0;
        if(p[i]>=n->range[i][1]) d=(uint64_t)p[i]-(uint64_t)n->range[i][1];
        else if(p[i]<n->range[i][0]) d=(uint64_t)n->range[i][0]-(uint64_t)p[i];
        total+=d*d;
    }
    return total;
}
static int signedDistanceLess(uint64_t a, uint64_t b)
{
    const uint64_t sign=UINT64_C(0x8000000000000000);
    return (a^sign)<(b^sign);
}
static int climateTreeWalk(const BedrockClimateTreeNode *nodes, size_t count,
    uint32_t index, const int64_t point[7], unsigned depth, unsigned *budget,
    uint32_t *best, uint64_t *distance)
{
    if(depth>64 || !*budget) return BEDROCK_INVALID_ARGUMENT;
    --*budget;
    const BedrockClimateTreeNode *n=nodes+index;
    if(!validClimateNode(n,count)) return BEDROCK_INVALID_ARGUMENT;
    for(uint32_t i=0;i<n->childCount;i++)
    {
        if(!*budget) return BEDROCK_INVALID_ARGUMENT;
        --*budget;
        uint32_t child=n->firstChild+i;
        const BedrockClimateTreeNode *c=nodes+child;
        if(!validClimateNode(c,count)) return BEDROCK_INVALID_ARGUMENT;
        uint64_t ds=climateDistance(c,point);
        if(!signedDistanceLess(ds,*distance)) continue;
        if(c->isLeaf) { *best=child; *distance=ds; }
        else
        {
            int status=climateTreeWalk(nodes,count,child,point,depth+1,budget,best,distance);
            if(status!=BEDROCK_OK) return status;
        }
    }
    return BEDROCK_OK;
}
int findBedrockClimateTreeLeafModel(int release,
    const BedrockClimateTreeNode *nodes, size_t nodeCount,
    const int64_t point[7], uint32_t cachedLeaf, uint32_t *leaf)
{
    if(release!=MCBE_1_18_30 || !nodes || !point || !leaf
        || !nodeCount || nodeCount>UINT32_MAX || !validClimateNode(nodes,nodeCount))
        return BEDROCK_INVALID_ARGUMENT;
    if(cachedLeaf!=UINT32_MAX && (cachedLeaf>=nodeCount || !nodes[cachedLeaf].isLeaf
        || !validClimateNode(nodes+cachedLeaf,nodeCount))) return BEDROCK_INVALID_ARGUMENT;
    if(nodes[0].isLeaf) { *leaf=0; return BEDROCK_OK; }
    uint32_t best=cachedLeaf;
    uint64_t distance=best==UINT32_MAX ? UINT64_C(0x7fffffffffffffff)
        : climateDistance(nodes+best,point);
    unsigned budget=1000000;
    int status=climateTreeWalk(nodes,nodeCount,0,point,0,&budget,&best,&distance);
    if(status!=BEDROCK_OK) return status;
    if(best==UINT32_MAX) return BEDROCK_NO_CANDIDATE;
    *leaf=best;
    return BEDROCK_OK;
}

static Spline *offsetNode(SplineStack *ss, int axis)
{
    Spline *sp = &ss->stack[ss->len++];
    sp->typ = axis;
    return sp;
}
static void offsetValue(SplineStack *ss, Spline *sp, float knot, float value, float derivative)
{
    addSplineVal(sp,knot,createFixSpline(ss,value),derivative);
}
// Native 0x3214510: the multiply and add are distinct SSE operations.
static float ridgeOffset(float w, float f)
{
    float b=mul(sub(1,f),.5f), a=sub(1,b);
    float v=sub(mul(add(mul(w,.460829496383667f),.539170503616333f),a),b);
    float floor=w < -.7f ? -.2222f : 0;
    return v > floor ? v : floor;
}
// Native 0x3214570, including independently simplified endpoints and knee.
static Spline *offsetRidge(SplineStack *ss, float f, int raised)
{
    Spline *sp=offsetNode(ss,SP_RIDGES);
    float b=mul(sub(1,f),.5f), a=sub(1,b);
    float lo=sub(mul(a,.07834099233150482f),b);
    if(lo < -.2222f) lo=-.2222f;
    float hi=sub(a,b); if(hi < 0) hi=0;
    float knee=sub(mul(divide(2.17f,a),b),1.17f);
    if(knee > -.65f && knee < 1)
    {
        float v75=ridgeOffset(-.75f,f), v65=ridgeOffset(-.65f,f);
        float at=ridgeOffset(knee,f), slope=divide(sub(hi,at),sub(1,knee));
        offsetValue(ss,sp,-1,lo,mul(sub(v75,lo),4));
        offsetValue(ss,sp,-.75f,v75,0);
        offsetValue(ss,sp,-.65f,v65,0);
        offsetValue(ss,sp,sub(knee,.01f),at,0);
        offsetValue(ss,sp,knee,at,slope);
        offsetValue(ss,sp,1,hi,slope);
    }
    else
    {
        float slope=mul(sub(hi,lo),.5f);
        if(raised)
        {
            offsetValue(ss,sp,-1,lo > .2f ? lo : .2f,0);
            offsetValue(ss,sp,0,add(lo,slope),slope);
        }
        else offsetValue(ss,sp,-1,lo,slope);
        offsetValue(ss,sp,1,hi,slope);
    }
    return sp;
}
// Native 0x32174a0.
static Spline *offsetFlat(SplineStack *ss, float f, float g, float h,
    float i, float j, float minSlope)
{
    Spline *sp=offsetNode(ss,SP_RIDGES);
    float l=mul(sub(g,f),.5f); if(l < minSlope) l=minSlope;
    float m=mul(sub(h,g),5);
    offsetValue(ss,sp,-1,f,l);
    offsetValue(ss,sp,-.4f,g,m < l ? m : l);
    offsetValue(ss,sp,0,h,m);
    float d=sub(i,h);
    offsetValue(ss,sp,.4f,i,add(d,d));
    offsetValue(ss,sp,1,j,mul(sub(j,i),.7f));
    return sp;
}
// Native 0x3216220, default (unamplified) terrain branch.
static Spline *offsetLand(SplineStack *ss, float f, float g, float h,
    float i, float j, float k, int raised)
{
    Spline *r1=offsetRidge(ss,add(mul(i,.8999999761581421f),.6f),raised);
    Spline *r2=offsetRidge(ss,add(mul(i,.3999999761581421f),.6f),raised);
    Spline *r3=offsetRidge(ss,i,raised);
    float half=mul(i,.5f), top=mul(i,.6f);
    Spline *r4=offsetFlat(ss,sub(f,.15f),half,half,half,top,.5f);
    Spline *r5=offsetFlat(ss,f,mul(j,i),mul(g,i),half,top,.5f);
    Spline *r6=offsetFlat(ss,f,j,j,g,h,.5f);
    Spline *r7=offsetFlat(ss,f,j,j,g,h,.5f);
    Spline *r8=offsetNode(ss,SP_RIDGES);
    offsetValue(ss,r8,-1,f,0);
    addSplineVal(r8,-.4f,r6,0);
    offsetValue(ss,r8,0,add(h,.07f),0);
    Spline *r9=offsetFlat(ss,-.02f,k,k,g,h,0);
    Spline *sp=offsetNode(ss,SP_EROSION);
    addSplineVal(sp,-.85f,r1,0); addSplineVal(sp,-.7f,r2,0);
    addSplineVal(sp,-.4f,r3,0); addSplineVal(sp,-.35f,r4,0);
    addSplineVal(sp,-.1f,r5,0); addSplineVal(sp,.2f,r6,0);
    if(raised)
    {
        addSplineVal(sp,.4f,r7,0); addSplineVal(sp,.45f,r8,0);
        addSplineVal(sp,.55f,r8,0); addSplineVal(sp,.58f,r7,0);
    }
    addSplineVal(sp,.7f,r9,0);
    return sp;
}

Spline *createBedrockTerrainOffsetSplineModel(SplineStack *ss)
{
    if(!ss) return NULL;
    memset(ss,0,sizeof(*ss));
    Spline *sp=offsetNode(ss,SP_CONTINENTALNESS);
    Spline *land1=offsetLand(ss,-.15f,0,0,.1f,0,-.03f,0);
    Spline *land2=offsetLand(ss,-.1f,.03f,.1f,.1f,.01f,-.03f,0);
    Spline *land3=offsetLand(ss,-.1f,.03f,.1f,.7f,.01f,-.03f,1);
    Spline *land4=offsetLand(ss,-.05f,.03f,.1f,1,.01f,.01f,1);
    offsetValue(ss,sp,-1.1f,.044f,0);
    offsetValue(ss,sp,-1.02f,-.2222f,0);
    offsetValue(ss,sp,-.51f,-.2222f,0);
    offsetValue(ss,sp,-.44f,-.12f,0);
    offsetValue(ss,sp,-.18f,-.12f,0);
    addSplineVal(sp,-.16f,land1,0); addSplineVal(sp,-.15f,land1,0);
    addSplineVal(sp,-.1f,land2,0); addSplineVal(sp,.25f,land3,0);
    addSplineVal(sp,1,land4,0);
    return sp;
}
static Spline *jaggedWeirdness(SplineStack *ss, float magnitude)
{
    Spline *sp=offsetNode(ss,SP_WEIRDNESS);
    offsetValue(ss,sp,-.01f,mul(magnitude,.63f),0);
    offsetValue(ss,sp,.01f,mul(magnitude,.3f),0);
    return sp;
}

static Spline *jaggedRidge(SplineStack *ss, float high, float mid)
{
    Spline *sp=offsetNode(ss,SP_RIDGES);
    // Decoded global floats 526bbe0/526bbe4, midpoint initialized at321819f.
    float low=.19999998807907104f;
    float middle=mul(add(low,.6999999284744263f),.5f);
    offsetValue(ss,sp,low,0,0);
    if(mid>0) addSplineVal(sp,middle,jaggedWeirdness(ss,mid),0);
    else offsetValue(ss,sp,middle,0,0);
    if(high>0) addSplineVal(sp,1,jaggedWeirdness(ss,high),0);
    else offsetValue(ss,sp,1,0,0);
    return sp;
}

static Spline *jaggedErosion(SplineStack *ss, float lowHigh, float highMid)
{
    Spline *sp=offsetNode(ss,SP_EROSION);
    Spline *first=jaggedRidge(ss,1,highMid),*second=jaggedRidge(ss,lowHigh,0);
    addSplineVal(sp,-1,first,0);
    addSplineVal(sp,-.78f,second,0);
    addSplineVal(sp,-.5775f,second,0);
    offsetValue(ss,sp,-.375f,0,0);
    return sp;
}

Spline *createBedrockJaggednessSplineModel(SplineStack *ss)
{
    if(!ss) return NULL;
    memset(ss,0,sizeof(*ss));
    Spline *sp=offsetNode(ss,SP_CONTINENTALNESS);
    offsetValue(ss,sp,-.11f,0,0);
    addSplineVal(sp,.03f,jaggedErosion(ss,.5f,0),0);
    addSplineVal(sp,.65f,jaggedErosion(ss,1,1),0);
    return sp;
}

static float blend(float t, float a, float b) { return add(mul(sub(b,a),t),a); }
static float fade(float x)
{
    float p = add(mul(sub(mul(x,6.0f),15.0f),x),10.0f);
    return mul(mul(p,x),mul(x,x));
}
static float gradient(unsigned h, float x, float y, float z)
{
    // Native integer gradient triples at RVA 0x427b620. Dot order Y+X+Z.
    static const int g[16][3] = {
        {1,1,0},{-1,1,0},{1,-1,0},{-1,-1,0},
        {1,0,1},{-1,0,1},{1,0,-1},{-1,0,-1},
        {0,1,1},{0,-1,1},{0,1,-1},{0,-1,-1},
        {1,1,0},{0,-1,1},{-1,1,0},{0,-1,-1},
    };
    const int *v = g[h & 15];
    return add(add(mul((float)v[1],y),mul((float)v[0],x)),mul((float)v[2],z));
}

static int sampleLegacySurfaceNoise(int release,const float offsets[][3],const uint8_t permutation[][512],
    int count,float x,float y,float z,float *output)
{
    if(release!=MCBE_1_18_30 || !output || !isfinite(x) || !isfinite(y) || !isfinite(z)
        || fabsf(x)>30000000 || fabsf(y)>30000000 || fabsf(z)>30000000) return BEDROCK_INVALID_ARGUMENT;
    float frequency=1,total=0;
    for(int octave=0;octave<count;octave++)
    {
        float input[3]={x,y,z},fraction[3];unsigned cell[3];
        for(int axis=0;axis<3;axis++)
        {
            float offset=offsets[octave][axis];
            if(!isfinite(offset) || fabsf(offset)>256) return BEDROCK_INVALID_ARGUMENT;
            float position=add(mul(input[axis],frequency),offset);
            float base=floorf(position);
            fraction[axis]=sub(position,base);cell[axis]=(unsigned)(int)base&255;
        }
        const uint8_t *p=permutation[octave];
        float row[2][2],fx=fade(fraction[0]),fy=fade(fraction[1]),fz=fade(fraction[2]);
        for(int iz=0;iz<2;iz++) for(int iy=0;iy<2;iy++)
        {
            float values[2];
            for(int ix=0;ix<2;ix++)
            {
                unsigned hash=p[p[p[cell[0]+ix]+cell[1]+iy]+cell[2]+iz];
                values[ix]=gradient(hash,sub(fraction[0],(float)ix),
                    sub(fraction[1],(float)iy),sub(fraction[2],(float)iz));
            }
            row[iz][iy]=blend(fx,values[0],values[1]);
        }
        float first=blend(fy,row[0][0],row[0][1]);
        float second=blend(fy,row[1][0],row[1][1]);
        total=add(total,divide(blend(fz,first,second),frequency));
        frequency=mul(frequency,.5f);
    }
    *output=total;
    return BEDROCK_OK;
}

int sampleBedrockNetherSurfaceNoiseModel(int release,const BedrockNetherSurfaceNoise *noise,
    float x,float y,float z,float *output)
{
    if(!noise) return BEDROCK_INVALID_ARGUMENT;
    return sampleLegacySurfaceNoise(release,noise->offsets,noise->permutation,4,x,y,z,output);
}

int sampleBedrockCappedSurfaceNoiseModel(int release,const BedrockCappedSurfaceNoise *noise,
    float x,float y,float z,float *output)
{
    if(!noise) return BEDROCK_INVALID_ARGUMENT;
    return sampleLegacySurfaceNoise(release,&noise->offset,&noise->permutation,1,x,y,z,output);
}

int selectBedrockCappedSurfaceMaterialModel(int release,const BedrockCappedSurfaceCandidate *candidates,
    size_t count,float x,float y,float z,uint32_t *output)
{
    if(release!=MCBE_1_18_30 || !output || (count && !candidates)) return BEDROCK_INVALID_ARGUMENT;
    uint32_t chosen=count?candidates[0].state:UINT32_MAX;
    if(count>1)
    {
        float maximum=-1;
        for(size_t i=0;i<count;i++)
        {
            float score;
            int status=sampleBedrockCappedSurfaceNoiseModel(release,candidates[i].noise,x,y,z,&score);
            if(status) return status;
            if(score>maximum) { maximum=score;chosen=candidates[i].state; }
        }
    }
    *output=chosen;
    return BEDROCK_OK;
}

// Native cvttss2si sentinel branch leaves the float argument unchanged.
// This is not mathematical floor outside the signed-int32 conversion domain.
static int32_t terrainTruncate(float value)
{
    int32_t result;
    return truncateInt32(value,&result) ? result : INT32_MIN;
}

static float terrainFloor(float value)
{
    int32_t integer=terrainTruncate(value);
    if(integer==INT32_MIN) return value;
    return floorf(value);
}

static int terrainGridCoordinate(float origin, int index, float step,
    float offset, unsigned *cell, float *fraction)
{
    float pos=add(mul(add((float)index,origin),step),offset);
    if(!isfinite(pos)) return 0;
    float base=terrainFloor(pos);
    int32_t integer=terrainTruncate(base);
    *cell=(unsigned)integer&255;
    *fraction=sub(pos,base);
    return 1;
}

int addBedrockTerrainPerlinGridModel(int release,
    const BedrockTerrainPerlin *noise, const float origin[3],
    const int size[3], const float step[3], float frequency,
    float *output, size_t capacity)
{
    if(release!=MCBE_1_18_30 || !noise || !origin || !size || !step || !output
        || !isfinite(frequency) || frequency<=0 || noise->quantizeY>1
        || noise->initialY>1 || noise->use2D>1 || !isfinite(noise->referenceY))
        return BEDROCK_INVALID_ARGUMENT;
    size_t count=1;
    for(int d=0;d<3;d++)
    {
        if(size[d]<=0 || (size_t)size[d]>SIZE_MAX/count
            || !isfinite(origin[d]) || !isfinite(step[d])
            || !isfinite(noise->offset[d])) return BEDROCK_INVALID_ARGUMENT;
        count*=size[d];
    }
    if(count>capacity || count>SIZE_MAX/sizeof(float)) return BEDROCK_INVALID_ARGUMENT;
    unsigned seen[256]={0};
    for(int i=0;i<256;i++)
        if(seen[noise->permutation[i]]++
            || noise->permutation[i]!=noise->permutation[i+256])
            return BEDROCK_INVALID_ARGUMENT;
    int twoD=noise->use2D && size[1]==1;
    if(!twoD && noise->quantizeY && step[1]<=0) return BEDROCK_INVALID_ARGUMENT;
    float amplitude=divide(1,frequency);
    int32_t referenceInt=0;
    float referenceFrac=0;
    if(!twoD)
    {
        float ref=add(mul(step[1],noise->referenceY),noise->offset[1]);
        if(!isfinite(ref)) return BEDROCK_INVALID_ARGUMENT;
        referenceInt=terrainTruncate(ref);
        referenceFrac=sub(ref,(float)referenceInt);
    }
    float *result=(float*)malloc(count*sizeof(float));
    if(!result) return BEDROCK_INVALID_ARGUMENT;
    const uint8_t *p=noise->permutation;
    int previousY=-1,valid=1;
    float cache[2][2]={{0,0},{0,0}}; // Z,Y; native cache survives columns
    size_t at=0;
    for(int x=0;x<size[0] && valid;x++)
    {
        unsigned cx; float fx;
        if(!terrainGridCoordinate(origin[0],x,step[0],noise->offset[0],&cx,&fx))
        { valid=0; break; }
        float fadeX=fade(fx);
        for(int z=0;z<size[2] && valid;z++)
        {
            unsigned cz; float fz;
            if(!terrainGridCoordinate(origin[2],z,step[2],noise->offset[2],&cz,&fz))
            { valid=0; break; }
            if(twoD)
            {
                float row[2];
                for(unsigned iz=0;iz<2;iz++)
                {
                    float v[2];
                    for(unsigned ix=0;ix<2;ix++)
                    {
                        unsigned h=p[p[p[cx+ix]]+cz+iz];
                        // 2D native dot omits Y multiplication/addition.
                        static const int gx[16]={1,-1,1,-1,1,-1,1,-1,0,0,0,0,1,0,-1,0};
                        static const int gz[16]={0,0,0,0,1,1,-1,-1,1,1,-1,-1,0,1,0,-1};
                        v[ix]=add(mul(sub(fz,(float)iz),(float)gz[h&15]),
                            mul(sub(fx,(float)ix),(float)gx[h&15]));
                    }
                    row[iz]=blend(fadeX,v[0],v[1]);
                }
                // Native 2D distributes Z fade across the interpolation delta.
                float poly=add(mul(sub(mul(fz,6),15),fz),10);
                float cube=mul(mul(fz,fz),fz);
                float value=add(mul(mul(sub(row[1],row[0]),poly),cube),row[0]);
                result[at]=add(mul(value,amplitude),output[at]);
                if(!isfinite(result[at])) valid=0;
                at++;
                continue;
            }
            for(int y=0;y<size[1];y++)
            {
                unsigned cy; float fy;
                if(!terrainGridCoordinate(origin[1],y,step[1],noise->offset[1],&cy,&fy))
                { valid=0; break; }
                float gy=fy;
                int recompute=1;
                if(noise->quantizeY)
                {
                    float pos=add(mul(add((float)y,origin[1]),step[1]),noise->offset[1]);
                    int32_t truncated=terrainTruncate(pos);
                    if(noise->initialY && truncated==referenceInt)
                        gy=referenceFrac;
                    else if((int)cy==previousY) recompute=0;
                    else
                    {
                        float quotient=divide(fy,step[1]);
                        if(!isfinite(quotient)) { valid=0; break; }
                        float q=terrainFloor(quotient);
                        gy=sub(fy,mul(q,step[1]));
                    }
                    previousY=(int)cy;
                }
                if(recompute)
                    for(unsigned iz=0;iz<2;iz++)
                        for(unsigned iy=0;iy<2;iy++)
                        {
                            float v[2];
                            for(unsigned ix=0;ix<2;ix++)
                            {
                                unsigned h=p[p[p[cx+ix]+cy+iy]+cz+iz];
                                v[ix]=gradient(h,sub(fx,(float)ix),sub(gy,(float)iy),sub(fz,(float)iz));
                            }
                            cache[iz][iy]=blend(fadeX,v[0],v[1]);
                        }
                float value=blend(fade(fz),blend(fade(fy),cache[0][0],cache[0][1]),
                    blend(fade(fy),cache[1][0],cache[1][1]));
                result[at]=add(mul(value,amplitude),output[at]);
                if(!isfinite(result[at])) { valid=0; break; }
                at++;
            }
        }
    }
    if(valid) memcpy(output,result,count*sizeof(float));
    free(result);
    return valid ? BEDROCK_OK : BEDROCK_INVALID_ARGUMENT;
}

int sampleBedrockTerrainOctaveGridModel(int release,
    const BedrockTerrainPerlin *records, int count, int skip,
    const float origin[3], const int size[3], const float step[3],
    float *output, size_t capacity)
{
    if(release!=MCBE_1_18_30 || count<0 || count>64 || skip<0 || skip>count
        || (skip<count && !records) || !origin || !size || !step || !output)
        return BEDROCK_INVALID_ARGUMENT;
    size_t cells=1;
    for(int d=0;d<3;d++)
    {
        if(size[d]<=0 || (size_t)size[d]>SIZE_MAX/cells
            || !isfinite(origin[d]) || !isfinite(step[d])) return BEDROCK_INVALID_ARGUMENT;
        cells*=size[d];
    }
    if(cells>capacity || cells>SIZE_MAX/sizeof(float)) return BEDROCK_INVALID_ARGUMENT;
    float *result=(float*)calloc(cells,sizeof(float));
    if(!result) return BEDROCK_INVALID_ARGUMENT;
    float frequency=1;
    for(int i=0;i<skip;i++) frequency=mul(frequency,.5f);
    int status=BEDROCK_OK;
    for(int i=skip;i<count;i++)
    {
        float scaled[3];
        for(int d=0;d<3;d++) scaled[d]=mul(step[d],frequency);
        status=addBedrockTerrainPerlinGridModel(release,records+i,origin,size,
            scaled,frequency,result,cells);
        if(status) break;
        frequency=mul(frequency,.5f);
    }
    if(!status) memcpy(output,result,cells*sizeof(float));
    free(result);
    return status;
}

int sampleBedrockTerrainDensityInputsModel(int release,
    const BedrockTerrainNoise *noise, int chunkX, int chunkZ, int16_t heightBias,
    BedrockTerrainDensityInputs *output)
{
    if(release!=MCBE_1_18_30 || !noise || !output
        || chunkX < -1875000 || chunkX > 1875000
        || chunkZ < -1875000 || chunkZ > 1875000) return BEDROCK_INVALID_ARGUMENT;
    int cellY=heightBias/8-(heightBias<0 && heightBias%8!=0);
    float origin[3]={(float)(chunkX*4),(float)cellY,(float)(chunkZ*4)};
    const int size[3]={5,41,5};
    const float mainStep[3]={684.4119873046875f,684.4119873046875f,684.4119873046875f};
    const float selectorStep[3]={8.555150032043457f,4.2775750160217285f,8.555150032043457f};
    BedrockTerrainDensityInputs result;
    int status=sampleBedrockTerrainOctaveGridModel(release,noise->selector,8,0,
        origin,size,selectorStep,result.selector,1025);
    if(!status) status=sampleBedrockTerrainOctaveGridModel(release,noise->first,16,0,
        origin,size,mainStep,result.first,1025);
    if(!status) status=sampleBedrockTerrainOctaveGridModel(release,noise->second,16,0,
        origin,size,mainStep,result.second,1025);
    if(status) return status;
    *output=result;
    return BEDROCK_OK;
}

int combineBedrockTerrainDensityModel(int release, float first, float second,
    float selector, int cellY, const float columnFields[3], float *output)
{
    if(release!=MCBE_1_18_30 || !columnFields || !output || !isfinite(first)
        || !isfinite(second) || !isfinite(selector)
        || cellY < INT32_MIN/8 || cellY > INT32_MAX/8)
        return BEDROCK_INVALID_ARGUMENT;
    for(int i=0;i<3;i++) if(!isfinite(columnFields[i])) return BEDROCK_INVALID_ARGUMENT;
    float a=mul(first,1.0f/512),b=mul(second,1.0f/512);
    float alpha=add(mul(selector,.05f),.5f);
    float mixed=alpha<0?a:alpha>1?b:blend(alpha,a,b);
    float gradient=mul(add(add(sub(1,mul((float)(cellY*8),1.0f/128)),
        columnFields[0]),columnFields[2]),columnFields[1]);
    float value=add(mul(gradient,gradient>0?4:1),mixed);
    if(!isfinite(value)) return BEDROCK_INVALID_ARGUMENT;
    *output=value;
    return BEDROCK_OK;
}

int combineBedrockTerrainDensityGridModel(int release,
    const BedrockTerrainDensityInputs *inputs, const BedrockTerrainColumnGrid *columns,
    int chunkX, int chunkZ, int16_t heightBias, float *output, size_t capacity)
{
    if(release!=MCBE_1_18_30 || !inputs || !columns || !output || capacity<1025)
        return BEDROCK_INVALID_ARGUMENT;
    int64_t dx=(int64_t)chunkX*4-columns->originQuartX;
    int64_t dz=(int64_t)chunkZ*4-columns->originQuartZ;
    if(dx<0 || dx>3 || dz<0 || dz>3) return BEDROCK_INVALID_ARGUMENT;
    int originY=heightBias/8-(heightBias<0 && heightBias%8!=0);
    float result[1025];
    for(int x=0;x<5;x++) for(int z=0;z<5;z++)
    {
        const BedrockTerrainColumn *column=columns->columns+(dx+x)*8+dz+z;
        float fields[3]={column->offset,column->factor,column->jagged};
        for(int y=0;y<41;y++)
        {
            int i=(x*5+z)*41+y;
            int status=combineBedrockTerrainDensityModel(release,inputs->first[i],
                inputs->second[i],inputs->selector[i],originY+y,fields,result+i);
            if(status) return status;
        }
    }
    memcpy(output,result,sizeof(result));
    return BEDROCK_OK;
}

int sampleBedrockPerlinFloatModel(int release, const PerlinNoise *noise,
    float x, float y, float z, float *value)
{
    if (release != MCBE_1_18_30 || !noise || !value)
        return BEDROCK_INVALID_ARGUMENT;
    float pos[] = {add(x,(float)noise->a), add(y,(float)noise->b), add(z,(float)noise->c)};
    unsigned cell[3];
    float frac[3];
    for (int i = 0; i < 3; i++)
    {
        // 2147483520 is the last float below the upper cvttss2si limit.
        if (!isfinite(pos[i]) || pos[i] < -2147483648.0f || pos[i] > 2147483520.0f)
            return BEDROCK_INVALID_ARGUMENT;
        float base = floorf(pos[i]);
        cell[i] = (unsigned)(int32_t)base & 255;
        frac[i] = sub(pos[i],base);
    }
    const uint8_t *p = noise->d;
    float corners[2][2][2]; // Y,Z,X
    for (unsigned iy = 0; iy < 2; iy++)
        for (unsigned iz = 0; iz < 2; iz++)
            for (unsigned ix = 0; ix < 2; ix++)
            {
                unsigned h = p[(cell[0]+ix)&255];
                h = p[(h+cell[1]+iy)&255];
                h = p[(h+cell[2]+iz)&255];
                corners[iy][iz][ix] = gradient(h,sub(frac[0],(float)ix),
                    sub(frac[1],(float)iy),sub(frac[2],(float)iz));
            }
    float fx = fade(frac[0]), fy = fade(frac[1]), fz = fade(frac[2]);
    float planes[2];
    for (int iz = 0; iz < 2; iz++)
    {
        float a = blend(fx,corners[0][iz][0],corners[0][iz][1]);
        float b = blend(fx,corners[1][iz][0],corners[1][iz][1]);
        planes[iz] = blend(fy,a,b);
    }
    *value = blend(fz,planes[0],planes[1]);
    return BEDROCK_OK;
}

static int octave(const OctaveNoise *noise, float x, float y, float z, float *value)
{
    if (noise->octcnt < 0 || noise->octcnt > 64 || (noise->octcnt && !noise->octaves))
        return BEDROCK_INVALID_ARGUMENT;
    float sum = 0;
    for (int i = 0; i < noise->octcnt; i++)
    {
        const PerlinNoise *p = noise->octaves + i;
        float amp = (float)p->amplitude, frequency = (float)p->lacunarity;
        if (!isfinite(amp) || !isfinite(frequency)) return BEDROCK_INVALID_ARGUMENT;
        if (amp == 0) continue;
        float v;
        int status = sampleBedrockPerlinFloatModel(MCBE_1_18_30, p,
            mul(x,frequency),mul(y,frequency),mul(z,frequency),&v);
        if (status != BEDROCK_OK) return status;
        sum = add(sum,mul(v,amp));
        if (!isfinite(sum)) return BEDROCK_INVALID_ARGUMENT;
    }
    *value = sum;
    return BEDROCK_OK;
}

int sampleBedrockDoublePerlinFloatModel(int release, const DoublePerlinNoise *noise,
    float x, float y, float z, float *value)
{
    if (release != MCBE_1_18_30 || !noise || !value
        || !isfinite(x) || !isfinite(y) || !isfinite(z)
        || !isfinite((float)noise->amplitude)) return BEDROCK_INVALID_ARGUMENT;
    float a, b;
    int status = octave(&noise->octA,x,y,z,&a);
    if (status != BEDROCK_OK) return status;
    const float scale = 1.01812684535980224609375f;
    status = octave(&noise->octB,mul(x,scale),mul(y,scale),mul(z,scale),&b);
    if (status != BEDROCK_OK) return status;
    float v = mul(add(a,b),(float)noise->amplitude);
    if (!isfinite(v)) return BEDROCK_INVALID_ARGUMENT;
    *value = v;
    return BEDROCK_OK;
}

static int spline(const Spline *sp, const float coords[4], unsigned depth,
    unsigned *budget, float *out)
{
    if (!sp || depth > 64 || !*budget) return BEDROCK_INVALID_ARGUMENT;
    --*budget;
    if (sp->len == 1)
    {
        float v = ((const FixSpline *)sp)->val;
        if (!isfinite(v)) return BEDROCK_INVALID_ARGUMENT;
        *out = v;
        return BEDROCK_OK;
    }
    if (sp->len < 2 || sp->len > 12 || sp->typ < 0 || sp->typ > 3)
        return BEDROCK_INVALID_ARGUMENT;
    for (int j = 0; j < sp->len; j++)
        if (!isfinite(sp->loc[j]) || !isfinite(sp->der[j])
            || (j && sp->loc[j-1] >= sp->loc[j])) return BEDROCK_INVALID_ARGUMENT;
    float x = coords[sp->typ];
    int next = 0;
    while (next < sp->len && x >= sp->loc[next]) next++;
    float v;
    if (next == 0 || next == sp->len)
    {
        int i = next ? next-1 : 0;
        int st = spline(sp->val[i],coords,depth+1,budget,&v);
        if (st != BEDROCK_OK) return st;
        v = add(mul(sub(x,sp->loc[i]),sp->der[i]),v);
    }
    else
    {
        float a, b;
        int st = spline(sp->val[next-1],coords,depth+1,budget,&a);
        if (st != BEDROCK_OK) return st;
        st = spline(sp->val[next],coords,depth+1,budget,&b);
        if (st != BEDROCK_OK) return st;
        float width = sub(sp->loc[next],sp->loc[next-1]);
        volatile float t = sub(x,sp->loc[next-1]) / width;
        float delta = sub(b,a);
        float p = sub(mul(width,sp->der[next-1]),delta);
        float q = sub(delta,mul(width,sp->der[next]));
        float base = add(mul(delta,t),a);
        float correction = add(mul(sub(q,p),t),p);
        float weight = mul(sub(1.0f,t),t);
        v = add(mul(correction,weight),base);
    }
    if (!isfinite(v)) return BEDROCK_INVALID_ARGUMENT;
    *out = v;
    return BEDROCK_OK;
}

int sampleBedrockSplineFloatModel(int release, const Spline *sp,
    const float coords[4], float *value)
{
    if (release != MCBE_1_18_30 || !sp || !coords || !value)
        return BEDROCK_INVALID_ARGUMENT;
    for (int i = 0; i < 4; i++)
        if (!isfinite(coords[i])) return BEDROCK_INVALID_ARGUMENT;
    unsigned budget = 4096;
    float result;
    int status = spline(sp,coords,0,&budget,&result);
    if (status == BEDROCK_OK) *value = result;
    return status;
}
