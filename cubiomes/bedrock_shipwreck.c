#include "bedrock_shipwreck.h"
#include <limits.h>
#include <string.h>
#include "tables/bedrock_shipwreck_1_18_30.h"

// Resource order observed in the installed 1.18.30.4 initializer. Beaches use
// the first fourteen entries, excluding all upside-down variants.
static const int nativeShipwreckOrder[20] = {
    BEDROCK_WRECK_WITH_MAST, BEDROCK_WRECK_WITH_MAST_DEGRADED,
    BEDROCK_WRECK_SIDEWAYS_FULL, BEDROCK_WRECK_SIDEWAYS_FRONT,
    BEDROCK_WRECK_SIDEWAYS_BACK, BEDROCK_WRECK_SIDEWAYS_FULL_DEGRADED,
    BEDROCK_WRECK_SIDEWAYS_FRONT_DEGRADED, BEDROCK_WRECK_SIDEWAYS_BACK_DEGRADED,
    BEDROCK_WRECK_RIGHTSIDEUP_FULL, BEDROCK_WRECK_RIGHTSIDEUP_FRONT,
    BEDROCK_WRECK_RIGHTSIDEUP_BACK, BEDROCK_WRECK_RIGHTSIDEUP_FULL_DEGRADED,
    BEDROCK_WRECK_RIGHTSIDEUP_FRONT_DEGRADED, BEDROCK_WRECK_RIGHTSIDEUP_BACK_DEGRADED,
    BEDROCK_WRECK_UPSIDEDOWN_FULL, BEDROCK_WRECK_UPSIDEDOWN_FRONT,
    BEDROCK_WRECK_UPSIDEDOWN_BACK, BEDROCK_WRECK_UPSIDEDOWN_FULL_DEGRADED,
    BEDROCK_WRECK_UPSIDEDOWN_FRONT_DEGRADED, BEDROCK_WRECK_UPSIDEDOWN_BACK_DEGRADED,
};

int selectBedrockShipwreckTemplateModel(int release, int beached,
    BedrockRandom *rng, BedrockShipwreckSelection *selection)
{
    if(release!=MCBE_1_18_30 || !rng || !selection || rng->index>624
        || (beached!=0 && beached!=1)) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state=*rng;
    BedrockShipwreckSelection out;
    out.rotation=bedrockNextInt(&state,4);
    int index=bedrockNextInt(&state,20);
    if(beached) index=bedrockNextInt(&state,14);
    out.templateId=nativeShipwreckOrder[index];out.draws=2+(uint32_t)beached;
    *rng=state;*selection=out;
    return BEDROCK_OK;
}

int rollBedrockShipwreckTemplateRngModel(int release, int seedlessPlacedChests,
    BedrockRandom *rng, BedrockShipwreckTemplateRng *result)
{
    if(release!=MCBE_1_18_30 || !rng || !result || rng->index>624
        || seedlessPlacedChests<0 || seedlessPlacedChests>3)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state=*rng;
    BedrockShipwreckTemplateRng out={0};
    out.woodPalette=bedrockNextInt(&state,9);
    out.provisionalSeedCount=seedlessPlacedChests;
    out.draws=1+(uint32_t)seedlessPlacedChests;
    for(int i=0;i<seedlessPlacedChests;i++)
        out.provisionalSeeds[i]=(uint32_t)bedrockNextInt31(&state);
    *rng=state;*result=out;
    return BEDROCK_OK;
}

static uint64_t shipwreckMarkerCoordinateHash(int value)
{
    uint32_t bits=(uint32_t)value;
    uint64_t hash=UINT64_C(0xcbf29ce484222325);
    for(int i=0;i<4;i++)
    {
        hash^=(bits>>(8*i))&255;
        hash*=UINT64_C(0x100000001b3);
    }
    return hash;
}

static uint64_t shipwreckMarkerPositionHash(Pos3 pos)
{
    uint64_t hash=shipwreckMarkerCoordinateHash(pos.x)+UINT64_C(0x9e3779b9);
    hash^=shipwreckMarkerCoordinateHash(pos.y)+UINT64_C(0x9e3779b9)+(hash<<6)+(hash>>2);
    hash^=shipwreckMarkerCoordinateHash(pos.z)+UINT64_C(0x9e3779b9)+(hash<<6)+(hash>>2);
    return hash;
}

int getBedrockShipwreckMarkerOrderModel(int release, const Pos3 *markers,
    int count, BedrockShipwreckMarkerOrder *result)
{
    if(release!=MCBE_1_18_30 || !result || count<0 || count>3 || (count && !markers))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockShipwreckMarkerOrder out={0};
    unsigned buckets[3]={0};
    for(int i=0;i<count;i++)
    {
        for(int j=0;j<i;j++)
            if(markers[i].x==markers[j].x && markers[i].y==markers[j].y
                && markers[i].z==markers[j].z) return BEDROCK_INVALID_ARGUMENT;
        buckets[i]=(unsigned)(shipwreckMarkerPositionHash(markers[i])&7);
        int at=out.count;
        for(int j=0;j<out.count;j++)
            if(buckets[out.indices[j]]==buckets[i]) { at=j;break; }
        for(int j=out.count;j>at;j--) out.indices[j]=out.indices[j-1];
        out.indices[at]=i;out.count++;
    }
    *result=out;
    return BEDROCK_OK;
}

int rollBedrockShipwreckChestSeedModel(int release, int lootType, int hasChest,
    BedrockRandom *rng, BedrockShipwreckChestSeed *chest)
{
    if(release!=MCBE_1_18_30 || !rng || !chest || rng->index>624
        || (hasChest!=0 && hasChest!=1)) return BEDROCK_INVALID_ARGUMENT;
    if(lootType<BEDROCK_SHIPWRECK_MAP || lootType>BEDROCK_SHIPWRECK_TREASURE)
        return BEDROCK_UNSUPPORTED;
    BedrockRandom state=*rng;
    BedrockShipwreckChestSeed out={0,0,0};
    int allowed=1;
    if(lootType!=BEDROCK_SHIPWRECK_MAP)
    {
        allowed=bedrockNextInt(&state,10)>=5;
        out.draws++;
    }
    if(allowed && hasChest)
    {
        out.present=1;out.lootSeed=(uint32_t)bedrockNextInt31(&state);out.draws++;
    }
    *rng=state;*chest=out;
    return BEDROCK_OK;
}

int getBedrockShipwreckTemplate(int release, int templateId,
    const BedrockShipwreckTemplate **templateInfo)
{
    if(release!=MCBE_1_18_30 || !templateInfo) return BEDROCK_INVALID_ARGUMENT;
    if(templateId<0 || templateId>=BEDROCK_WRECK_TEMPLATE_COUNT)
        return BEDROCK_UNSUPPORTED;
    *templateInfo=shipwreckTemplates+templateId;
    return BEDROCK_OK;
}

static int transformShipwreckPoint(Pos3 local, Pos3 origin, int rotation, Pos3 *out)
{
    int64_t x=local.x,z=local.z;
    switch(rotation)
    {
    case 1: x=-(int64_t)local.z;z=local.x;break;
    case 2: x=-(int64_t)local.x;z=-(int64_t)local.z;break;
    case 3: x=local.z;z=-(int64_t)local.x;break;
    }
    x+=origin.x;z+=origin.z;
    int64_t y=(int64_t)local.y+origin.y;
    if(x<INT_MIN || x>INT_MAX || y<INT_MIN || y>INT_MAX || z<INT_MIN || z>INT_MAX)
        return BEDROCK_INVALID_ARGUMENT;
    *out=(Pos3){(int)x,(int)y,(int)z};
    return BEDROCK_OK;
}

int placeBedrockShipwreckTemplate(int release, int templateId, int rotation,
    Pos3 origin, BedrockShipwreckLayout *layout)
{
    if(!layout || rotation<0 || rotation>3) return BEDROCK_INVALID_ARGUMENT;
    const BedrockShipwreckTemplate *info;
    int status=getBedrockShipwreckTemplate(release,templateId,&info);
    if(status!=BEDROCK_OK) return status;
    BedrockShipwreckLayout result;
    memset(&result,0,sizeof(result));
    result.templateInfo=info;result.rotation=rotation;result.origin=origin;
    result.min=(Pos3){INT_MAX,INT_MAX,INT_MAX};
    result.max=(Pos3){INT_MIN,INT_MIN,INT_MIN};
    for(int i=0;i<8;i++)
    {
        Pos3 corner={(i&1)?info->sx-1:0,(i&2)?info->sy-1:0,(i&4)?info->sz-1:0};
        Pos3 p;
        status=transformShipwreckPoint(corner,origin,rotation,&p);
        if(status!=BEDROCK_OK) return status;
        if(p.x<result.min.x) result.min.x=p.x;
        if(p.y<result.min.y) result.min.y=p.y;
        if(p.z<result.min.z) result.min.z=p.z;
        if(p.x>result.max.x) result.max.x=p.x;
        if(p.y>result.max.y) result.max.y=p.y;
        if(p.z>result.max.z) result.max.z=p.z;
    }
    result.chestCount=info->chestCount;
    for(int i=0;i<info->chestCount;i++)
    {
        result.chests[i].lootType=info->chests[i].lootType;
        status=transformShipwreckPoint(info->chests[i].pos,origin,rotation,&result.chests[i].pos);
        if(status!=BEDROCK_OK) return status;
    }
    *layout=result;
    return BEDROCK_OK;
}
