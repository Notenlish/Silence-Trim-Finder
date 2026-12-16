/* Table facts from the Mojang/Microsoft vanilla 1.18.30.4 template pack,
 * archived in bedrock-dot-dev/packs at 2dcffd9933c803c6be5da6aa0ebbb04c362ab9cd.
 * See docs/bedrock-shipwreck-loot.md for provenance and model limitations.
 * No Java loot implementation or third-party source is copied here.
 */
#include "bedrock_loot.h"
#include "bedrock_mineshaft.h"
#include <string.h>
#include <limits.h>
#include "bedrock_ancient_city_loot_tables.inc"
#include "tables/bedrock_ancient_city_1_19_0.h"

#define COUNT BEDROCK_LOOT_SET_COUNT
#define DATA BEDROCK_LOOT_SET_DATA
#define AUX BEDROCK_LOOT_RANDOM_AUX
#define ENCHANT BEDROCK_LOOT_ENCHANT_RANDOMLY
#define MAP BEDROCK_LOOT_EXPLORATION_MAP

static const BedrockLootEntry mapEntries[] = {
    {"minecraft:map",1,1,1,0,0,MAP,"buriedtreasure"},
};
static const BedrockLootEntry mapExtras[] = {
    {"minecraft:compass",1,1,1,0,0,0,NULL},
    {"minecraft:map",1,1,1,0,0,0,NULL},
    {"minecraft:clock",1,1,1,0,0,0,NULL},
    {"minecraft:paper",20,1,10,0,0,COUNT,NULL},
    {"minecraft:feather",10,1,5,0,0,COUNT,NULL},
    {"minecraft:book",5,1,5,0,0,COUNT,NULL},
};
static const BedrockLootEntry supplyEntries[] = {
    {"minecraft:paper",8,1,12,0,0,COUNT,NULL},
    {"minecraft:potato",7,2,6,0,0,COUNT,NULL},
    {"minecraft:moss_block",7,1,4,0,0,COUNT,NULL},
    {"minecraft:poisonous_potato",7,2,6,0,0,COUNT,NULL},
    {"minecraft:carrot",7,4,8,0,0,COUNT,NULL},
    {"minecraft:wheat",7,8,21,0,0,COUNT,NULL},
    {"minecraft:coal",6,2,8,0,0,COUNT,NULL},
    {"minecraft:rotten_flesh",5,5,24,0,0,COUNT,NULL},
    {"minecraft:bamboo",2,1,3,0,0,COUNT,NULL},
    {"minecraft:pumpkin",2,1,3,0,0,COUNT,NULL},
    {"minecraft:gunpowder",3,1,5,0,0,COUNT,NULL},
    {"minecraft:tnt",1,1,2,0,0,COUNT,NULL},
    {"minecraft:leather_helmet",3,1,1,0,0,ENCHANT,NULL},
    {"minecraft:leather_chestplate",3,1,1,0,0,ENCHANT,NULL},
    {"minecraft:leather_leggings",3,1,1,0,0,ENCHANT,NULL},
    {"minecraft:leather_boots",3,1,1,0,0,ENCHANT,NULL},
    {"minecraft:suspicious_stew",10,1,1,0,6,AUX,NULL},
};
static const BedrockLootEntry valuables[] = {
    {"minecraft:iron_ingot",90,1,5,0,0,COUNT,NULL},
    {"minecraft:gold_ingot",10,1,5,0,0,COUNT,NULL},
    {"minecraft:emerald",40,1,5,0,0,COUNT,NULL},
    {"minecraft:diamond",5,1,1,0,0,0,NULL},
    {"minecraft:experience_bottle",5,1,1,0,0,0,NULL},
};
static const BedrockLootEntry nuggets[] = {
    {"minecraft:iron_nugget",50,1,10,0,0,COUNT,NULL},
    {"minecraft:gold_nugget",10,1,10,0,0,COUNT,NULL},
    {"minecraft:dye",20,1,10,4,4,COUNT|DATA,NULL},
};
#undef COUNT
#undef DATA
#undef AUX
#undef ENCHANT
#undef MAP

static const BedrockLootPool mapPools[] = {
    {1,1,1,1,mapEntries}, {3,3,38,6,mapExtras},
};
static const BedrockLootPool supplyPools[] = {
    {3,10,84,17,supplyEntries},
};
static const BedrockLootPool treasurePools[] = {
    {3,6,150,5,valuables}, {2,5,80,3,nuggets},
};
static const BedrockLootTable tables[] = {
    {MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,"loot_tables/chests/shipwreck.json",2,mapPools},
    {MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,"loot_tables/chests/shipwrecksupply.json",1,supplyPools},
    {MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,"loot_tables/chests/shipwrecktreasure.json",2,treasurePools},
};

int getBedrockShipwreckLootTable(int release, int type, const BedrockLootTable **table)
{
    if (release!=MCBE_1_18_30 || !table) return BEDROCK_INVALID_ARGUMENT;
    if (type<BEDROCK_SHIPWRECK_MAP || type>BEDROCK_SHIPWRECK_TREASURE)
        return BEDROCK_UNSUPPORTED;
    *table=tables+type;
    return BEDROCK_OK;
}

static int modelRange(BedrockRandom *rng, int min, int max, uint32_t *draws)
{
    (*draws)++;
    return min+bedrockNextInt(rng,max-min+1);
}

static int isAncientCityRelease(int release)
{
    return release == MCBE_1_19_0 || release == MCBE_1_20_0 ||
        release == MCBE_1_21_0 || release == MCBE_1_21_90 ||
        release == MCBE_1_21_130 || release == MCBE_1_26_10 ||
        release == MCBE_1_26_30 || release == MCBE_1_26_50;
}

int getBedrockAncientCityLootTable(int release, int type, const BedrockLootTable **table)
{
    if (!isAncientCityRelease(release) || !table) return BEDROCK_INVALID_ARGUMENT;
    if (type < BEDROCK_ANCIENT_CITY_CHEST || type > BEDROCK_ANCIENT_CITY_ICE_BOX)
        return BEDROCK_UNSUPPORTED;
    for (size_t i = 0; i < sizeof(ancientCityTables)/sizeof(*ancientCityTables); i++)
        if (ancientCityTables[i].release == release && ancientCityTables[i].type == type)
        {
            *table = ancientCityTables + i;
            return BEDROCK_OK;
        }
    return BEDROCK_UNSUPPORTED;
}

int getBedrockAncientCityChestSeedModel(int release, uint64_t worldSeed,
    int32_t chunkX, int32_t chunkZ, uint32_t priorDraws, uint32_t *lootSeed)
{
    if(!isAncientCityRelease(release) || !lootSeed) return BEDROCK_INVALID_ARGUMENT;
    uint32_t seed;
    int status=getBedrockStructurePopulationSeedModel(MCBE_1_18_30,worldSeed,
        chunkX,chunkZ,&seed);
    if(status!=BEDROCK_OK) return status;
    BedrockRandom rng;
    bedrockSetSeed(&rng,seed);
    bedrockSkip(&rng,priorDraws);
    *lootSeed=(uint32_t)bedrockNextInt31(&rng);
    return BEDROCK_OK;
}

int rollBedrockAncientCityChestSeedModel(int release, int seedlessPlacedChest,
    BedrockRandom *rng, BedrockAncientCityChestSeedRoll *result)
{
    if(!isAncientCityRelease(release) || !rng || !result || rng->index>624 ||
       (seedlessPlacedChest!=0 && seedlessPlacedChest!=1))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state=*rng;
    BedrockAncientCityChestSeedRoll out={0};
    if(seedlessPlacedChest)
    {
        out.assigned=1;
        out.lootSeed=(uint32_t)bedrockNextInt31(&state);
        out.draws=1;
    }
    *rng=state;
    *result=out;
    return BEDROCK_OK;
}

int rollBedrockAncientCityPriorSupportRngModel(int release, int roofPresent,
    BedrockRandom *rng, BedrockAncientCityPriorSupportRoll *result)
{
    if(!isAncientCityRelease(release) || !result) return BEDROCK_INVALID_ARGUMENT;
    BedrockMineshaftSupport support;
    int status=rollBedrockMineshaftSupportRngModel(MCBE_1_18_30,roofPresent,rng,&support);
    if(status!=BEDROCK_OK) return status;
    BedrockAncientCityPriorSupportRoll out={support.present,support.fullBeam,
        support.torchBefore,support.torchAfter,support.draws};
    *result=out;
    return BEDROCK_OK;
}

int rollBedrockAncientCitySwiftSneakLevelModel(int release, BedrockRandom *rng,
    int *level)
{
    if(!isAncientCityRelease(release) || !rng || !level || rng->index>624)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state=*rng;
    int value=1+bedrockNextInt(&state,3);
    *rng=state;
    *level=value;
    return BEDROCK_OK;
}

int rollBedrockAncientCityStewEffectModel(int release, int contextFieldPresent,
    BedrockRandom *rng, BedrockAncientCityStewEffectRoll *result)
{
    if(!isAncientCityRelease(release) || !rng || !result || rng->index>624 ||
       (contextFieldPresent!=0 && contextFieldPresent!=1))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state=*rng;
    BedrockAncientCityStewEffectRoll out={0};
    if(contextFieldPresent)
    {
        out.applied=1;
        out.effectData=bedrockNextInt(&state,2) ? 3 : 0;
        out.draws=1;
    }
    *rng=state; *result=out;
    return BEDROCK_OK;
}

size_t getBedrockAncientCityChestTemplateCount(int release)
{
    return isAncientCityRelease(release) ? sizeof(cityTemplates)/sizeof(*cityTemplates) : 0;
}

int getBedrockAncientCityChestTemplate(int release, size_t index,
    const BedrockAncientCityTemplate **templateInfo)
{
    if (!isAncientCityRelease(release) || !templateInfo) return BEDROCK_INVALID_ARGUMENT;
    if (index >= getBedrockAncientCityChestTemplateCount(release)) return BEDROCK_UNSUPPORTED;
    *templateInfo = cityTemplates + index;
    return BEDROCK_OK;
}

static int cityTransform(Pos3 local, Pos3 origin, int rotation, Pos3 *out)
{
    int64_t x=local.x, z=local.z, rx=x, rz=z;
    if(rotation==1) { rx=-z; rz=x; }
    else if(rotation==2) { rx=-x; rz=-z; }
    else if(rotation==3) { rx=z; rz=-x; }
    rx+=origin.x; rz+=origin.z;
    int64_t y=(int64_t)local.y+origin.y;
    if(rx<INT_MIN || rx>INT_MAX || y<INT_MIN || y>INT_MAX || rz<INT_MIN || rz>INT_MAX)
        return BEDROCK_INVALID_ARGUMENT;
    *out=(Pos3){(int)rx,(int)y,(int)rz};
    return BEDROCK_OK;
}

int placeBedrockAncientCityChestTemplate(int release, size_t index, int rotation,
    Pos3 origin, BedrockAncientCityTemplatePlacement *placement)
{
    if(!placement || rotation<0 || rotation>3) return BEDROCK_INVALID_ARGUMENT;
    const BedrockAncientCityTemplate *t;
    int status=getBedrockAncientCityChestTemplate(release,index,&t);
    if(status!=BEDROCK_OK) return status;
    BedrockAncientCityTemplatePlacement p={0};
    p.templateInfo=t; p.origin=origin; p.rotation=rotation; p.chestCount=t->chestCount;
    for(int i=0;i<8;i++)
    {
        Pos3 corner={(i&1)?t->sx-1:0,(i&2)?t->sy-1:0,(i&4)?t->sz-1:0},q;
        status=cityTransform(corner,origin,rotation,&q);
        if(status!=BEDROCK_OK) return status;
        if(i==0) p.min=p.max=q;
        if(q.x<p.min.x) p.min.x=q.x;
        if(q.x>p.max.x) p.max.x=q.x;
        if(q.y<p.min.y) p.min.y=q.y;
        if(q.y>p.max.y) p.max.y=q.y;
        if(q.z<p.min.z) p.min.z=q.z;
        if(q.z>p.max.z) p.max.z=q.z;
    }
    for(int i=0;i<t->chestCount;i++)
    {
        status=cityTransform(t->chests[i].pos,origin,rotation,&p.chests[i].pos);
        if(status!=BEDROCK_OK) return status;
        p.chests[i].lootType=t->chests[i].lootType;
    }
    *placement=p;
    return BEDROCK_OK;
}

static int cityChunkCoordinate(int block)
{
    return block>=0 ? block/16 : -1-((-1-block)/16);
}

int getBedrockAncientCityChestsModel(int release, uint64_t worldSeed,
    int regionX, int regionZ, BedrockAncientCityChestPrediction *chests,
    size_t capacity, size_t *count)
{
    if(!count || (!chests && capacity)) return BEDROCK_INVALID_ARGUMENT;
    BedrockAncientCityPiece pieces[512];
    size_t pieceCount;
    int status=getBedrockAncientCityPiecesModel(release,worldSeed,regionX,regionZ,
        pieces,512,&pieceCount);
    if(status!=BEDROCK_OK) return status;
    BedrockAncientCityChestPrediction pending[512*3];
    size_t n=0;
    for(size_t i=0;i<pieceCount;i++)
    {
        for(size_t j=0;j<getBedrockAncientCityChestTemplateCount(release);j++)
        {
            const BedrockAncientCityTemplate *t;
            status=getBedrockAncientCityChestTemplate(release,j,&t);
            if(status!=BEDROCK_OK) return status;
            if(strcmp(t->name+sizeof("ancient_city/")-1,pieces[i].name)!=0) continue;
            BedrockAncientCityTemplatePlacement placement;
            status=placeBedrockAncientCityChestTemplate(release,j,pieces[i].rotation,
                pieces[i].origin,&placement);
            if(status!=BEDROCK_OK) return status;
            for(int k=0;k<placement.chestCount;k++)
            {
                BedrockAncientCityChestPrediction p={0};
                p.pos=placement.chests[k].pos;
                p.lootType=placement.chests[k].lootType;
                int cx=cityChunkCoordinate(p.pos.x),cz=cityChunkCoordinate(p.pos.z);
                for(size_t l=0;l<n;l++)
                    if(pending[l].lootType!=BEDROCK_ANCIENT_CITY_FIXED_GOLDEN_APPLE &&
                       cityChunkCoordinate(pending[l].pos.x)==cx &&
                       cityChunkCoordinate(pending[l].pos.z)==cz)
                        p.earlierCityChests++;
                pending[n++]=p;
            }
        }
    }
    if(!chests || capacity<n)
    {
        *count=n;
        return chests ? BEDROCK_INSUFFICIENT_CAPACITY : BEDROCK_OK;
    }
    memcpy(chests,pending,n*sizeof(*chests));
    *count=n;
    return BEDROCK_OK;
}

static int generateLootModel(const BedrockLootTable *table, BedrockRandom *rng,
    BedrockLootResult *result, int *swiftLevels, int *leggingsLevels,
    int *randomBookLevels, int *hoeLevels, int *stewApplied, int contextPresent)
{
    if (!rng || !result || rng->index>624) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state=*rng;
    BedrockLootResult out;
    memset(&out,0,sizeof(out));
    for (size_t p=0;p<table->poolCount;p++)
    {
        const BedrockLootPool *pool=table->pools+p;
        int rolls;
        if(table->release==MCBE_1_26_30 || table->release==MCBE_1_26_50)
        {
            // 1.26.30+ opened-chest observations place the rolls range draw
            // before the zero bonus_rolls float draw. Both still consume one
            // word, so subsequent item draws are unchanged.
            rolls=modelRange(&state,pool->minRolls,pool->maxRolls,&out.draws);
            (void)bedrockNextFloat(&state);
            out.draws++;
        }
        else
        {
            // Even default zero bonus_rolls consumes a float before rolls.
            (void)bedrockNextFloat(&state);
            out.draws++;
            rolls=modelRange(&state,pool->minRolls,pool->maxRolls,&out.draws);
        }
        for (int roll=0;roll<rolls;roll++)
        {
            out.draws++;
            int weight=bedrockNextInt(&state,pool->totalWeight);
            size_t e=0;
            while (weight>=pool->entries[e].weight)
                weight-=pool->entries[e++].weight;
            const BedrockLootEntry *entry=pool->entries+e;
            int cityChest=table->type==BEDROCK_ANCIENT_CITY_CHEST;
            int cityIce=table->type==BEDROCK_ANCIENT_CITY_ICE_BOX;
            int newLayout=table->release==MCBE_1_26_10 ||
                table->release==MCBE_1_26_30 ||
                table->release==MCBE_1_26_50;
            int swift=swiftLevels && cityChest && p==0 &&
                e==(newLayout ? 11 : 12);
            int diamondLeggings=e==(newLayout ? 10 : 11);
            int ironLeggings=e==(newLayout ? 18 : 19);
            int leggings=leggingsLevels && cityChest && p==0 &&
                (diamondLeggings || ironLeggings);
            int randomBook=randomBookLevels && cityChest && p==0 &&
                e==(newLayout ? 22 : 23);
            int hoe=hoeLevels && cityChest && p==0 && e==(newLayout ? 4 : 5);
            int stew=stewApplied && cityIce && p==0 && e==0;
            if (!entry->item) continue; /* empty-table entry */
            if (out.stackCount >= BEDROCK_SHIPWRECK_LOOT_MAX_STACKS)
                return BEDROCK_UNSUPPORTED;
            // Armor enchanting also uses a thread-local native RNG. Reject
            // the entire draw atomically rather than return unenchanted armor
            // or invent a seed for that separate stream.
            if (!swift && !leggings && !randomBook && !hoe && !stew && (entry->functions & (BEDROCK_LOOT_ENCHANT_RANDOMLY|BEDROCK_LOOT_UNMODELED_FUNCTION)))
                return BEDROCK_UNSUPPORTED;
            BedrockLootStack *stack=out.stacks+out.stackCount++;
            stack->item=entry->item;
            /* The ice-box table applies stew effect before set_count. */
            if(stew && contextPresent)
            {
                stack->data=bedrockNextInt(&state,2) ? 3 : 0;
                out.draws++;
                stewApplied[out.stackCount-1]=1;
            }
            stack->count=(entry->functions & BEDROCK_LOOT_SET_COUNT)
                ? modelRange(&state,entry->minCount,entry->maxCount,&out.draws) : 1;
            if(entry->functions & (BEDROCK_LOOT_SET_DATA|BEDROCK_LOOT_RANDOM_AUX))
                stack->data=modelRange(&state,entry->minData,entry->maxData,&out.draws);
            else if(entry->functions & BEDROCK_LOOT_SET_POTION)
            {
                /* 1.21.30+ replaces fixed set_data with set_potion. The fixed
                 * strong_regeneration id still saves as potion data 30. */
                stack->data=30;
            }
            if(swift) swiftLevels[out.stackCount-1]=modelRange(&state,1,3,&out.draws);
            if(leggings) leggingsLevels[out.stackCount-1]=modelRange(&state,
                diamondLeggings ? 30 : 20,diamondLeggings ? 50 : 39,
                &out.draws);
            if(randomBook) { randomBookLevels[out.stackCount-1]=bedrockNextInt(&state,30)+1; out.draws++; }
            if(hoe)
            {
                /* Native set_damage rounds each operation to float before
                 * flooring (1 - uniform(0.8,1.0))*1561 durability. */
                volatile float width=1.0f-0.8f;
                volatile float random=bedrockNextFloat(&state);
                volatile float scaled=random*width;
                volatile float remaining=0.8f+scaled;
                volatile float damage=(1.0f-remaining)*1561.0f;
                stack->itemDamage=(int)damage;
                out.draws++;
                hoeLevels[out.stackCount-1]=modelRange(&state,30,50,&out.draws);
            }
            if (entry->functions & BEDROCK_LOOT_EXPLORATION_MAP)
            {
                // The native function does not use the supplied loot RNG.
                // Buried treasure maps have item data 5 even if target search
                // fails. This models the item, not world-owned map NBT.
                stack->data=5;
                stack->mapDestination=entry->mapDestination;
            }
            // Resolve the legacy table ID as observed in saved inventory NBT.
            if (stack->data==4 && strcmp(stack->item,"minecraft:dye")==0)
            {
                stack->item="minecraft:lapis_lazuli";
                stack->data=0;
            }
            if (strcmp(stack->item,"minecraft:map")==0)
                stack->item="minecraft:filled_map";
            stack->poolIndex=(int)p;
            stack->entryIndex=(int)e;
        }
    }
    *rng=state;
    *result=out;
    return BEDROCK_OK;
}

int generateBedrockShipwreckLootModel(int release, int type, BedrockRandom *rng,
    BedrockLootResult *result)
{
    if (!rng || !result || rng->index > 624) return BEDROCK_INVALID_ARGUMENT;
    const BedrockLootTable *table;
    int status = getBedrockShipwreckLootTable(release, type, &table);
    return status == BEDROCK_OK ? generateLootModel(table, rng, result, NULL, NULL, NULL, NULL, NULL, 0) : status;
}

static void applyCitySwiftSneak(BedrockLootResult *raw, const int *levels)
{
    for(size_t i=0;i<raw->stackCount;i++) if(levels[i])
    {
        raw->stacks[i].item="minecraft:enchanted_book";
        raw->stacks[i].enchantmentId=BEDROCK_ANCIENT_CITY_SWIFT_SNEAK_ENCHANT_ID;
        raw->stacks[i].enchantmentLevel=levels[i];
    }
}

static void applyCityStewMarkers(BedrockLootResult *raw, const int *applied)
{
    for(size_t i=0;i<raw->stackCount;i++) if(applied[i])
    {
        raw->stacks[i].stewEffectApplied=1;
        raw->stacks[i].stewEffectId=raw->stacks[i].data;
    }
}

int generateBedrockAncientCityLootModel(int release, int type, BedrockRandom *rng,
    BedrockLootResult *result)
{
    if (!rng || !result || rng->index > 624) return BEDROCK_INVALID_ARGUMENT;
    const BedrockLootTable *table;
    int status = getBedrockAncientCityLootTable(release, type, &table);
    if(status!=BEDROCK_OK) return status;
    int levels[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    int stewApplied[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    BedrockLootResult out;
    status=generateLootModel(table,rng,&out,levels,NULL,NULL,NULL,
        type==BEDROCK_ANCIENT_CITY_ICE_BOX ? stewApplied : NULL,1);
    if(status!=BEDROCK_OK) return status;
    applyCitySwiftSneak(&out,levels);
    applyCityStewMarkers(&out,stewApplied);
    *result=out;
    return BEDROCK_OK;
}

int generateBedrockAncientCityPartialLootModel(int release, int type,
    BedrockRandom *rng, BedrockAncientCityPartialLootResult *result)
{
    if(!rng || !result || rng->index>624) return BEDROCK_INVALID_ARGUMENT;
    const BedrockLootTable *table;
    int status=getBedrockAncientCityLootTable(release,type,&table);
    if(status!=BEDROCK_OK) return status;
    BedrockAncientCityPartialLootResult out;
    memset(&out,0,sizeof(out));
    status=generateLootModel(table,rng,&out.raw,out.swiftSneakLevel,out.leggingsEnchantLevel,
        out.randomBookLevelPlusOne,out.hoeEnchantLevel,
        type==BEDROCK_ANCIENT_CITY_ICE_BOX ? out.stewEffectApplied : NULL,1);
    if(status!=BEDROCK_OK) return status;
    applyCityStewMarkers(&out.raw,out.stewEffectApplied);
    *result=out;
    return BEDROCK_OK;
}

int generateBedrockAncientCityPartialLootWithContextModel(int release, int type,
    int contextFieldPresent, BedrockRandom *rng,
    BedrockAncientCityPartialLootResult *result)
{
    if(!rng || !result || rng->index>624 ||
       (contextFieldPresent!=0 && contextFieldPresent!=1)) return BEDROCK_INVALID_ARGUMENT;
    const BedrockLootTable *table;
    int status=getBedrockAncientCityLootTable(release,type,&table);
    if(status!=BEDROCK_OK) return status;
    BedrockAncientCityPartialLootResult out;
    memset(&out,0,sizeof(out));
    status=generateLootModel(table,rng,&out.raw,out.swiftSneakLevel,out.leggingsEnchantLevel,
        out.randomBookLevelPlusOne,out.hoeEnchantLevel,out.stewEffectApplied,contextFieldPresent);
    if(status!=BEDROCK_OK) return status;
    applyCityStewMarkers(&out.raw,out.stewEffectApplied);
    *result=out;
    return BEDROCK_OK;
}

/* The 1.18.30 fill path starts each std::shuffle from the original loot seed,
 * independently of the advancing gameplay Random used for loot and splitting.
 * MSVC's then-current uniform adapter uses unbiased unsigned modulo.
 */
static void shuffleIndicesWithRng(int *indices, int count, BedrockRandom *rng,
    uint32_t *draws)
{
    for(int i=0;i<count;i++) indices[i]=i;
    for(int i=1;i<count;i++)
    {
        uint32_t bound=(uint32_t)i+1,word;
        do
        {
            word=bedrockNextUInt(rng);
            (*draws)++;
        } while(word/bound>=UINT32_MAX/bound && UINT32_MAX%bound!=bound-1);
        int selected=(int)(word%bound),temporary=indices[i];
        indices[i]=indices[selected];
        indices[selected]=temporary;
    }
}

static void shuffleLootIndices(int *indices, int count, uint32_t seed, uint32_t *draws)
{
    BedrockRandom rng;
    bedrockSetSeed(&rng,seed);
    shuffleIndicesWithRng(indices,count,&rng,draws);
}

static int generateInventoryModel(int release, int type, uint32_t lootSeed,
    BedrockLootInventory *result, int ancientCity, int partialArmor, int stewContext)
{
    if(!result) return BEDROCK_INVALID_ARGUMENT;
    const BedrockLootTable *table;
    int status=ancientCity ? getBedrockAncientCityLootTable(release,type,&table)
        : getBedrockShipwreckLootTable(release,type,&table);
    if(status!=BEDROCK_OK) return status;
    // A zero saved seed is the native entropy-fallback sentinel, not a
    // reproducible seed-zero chest. Do not fabricate a deterministic result.
    if(!lootSeed) return BEDROCK_UNSUPPORTED;
    BedrockRandom rng;
    bedrockSetSeed(&rng,lootSeed);
    BedrockLootResult raw;
    int swiftLevels[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    int armorLevels[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    int bookLevels[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    int hoeLevels[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    int stewApplied[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS]={0};
    status=generateLootModel(table,&rng,&raw,ancientCity ? swiftLevels : NULL,
        partialArmor ? armorLevels : NULL,partialArmor ? bookLevels : NULL,
        partialArmor ? hoeLevels : NULL,stewContext>=0 ? stewApplied : NULL,
        stewContext>0);
    if(status!=BEDROCK_OK) return status;
    applyCitySwiftSneak(&raw,swiftLevels);
    for(size_t i=0;i<raw.stackCount;i++) if(armorLevels[i])
    {
        raw.stacks[i].enchantmentsUnresolved=1;
        raw.stacks[i].enchantmentInputLevel=armorLevels[i];
    }
    for(size_t i=0;i<raw.stackCount;i++) if(bookLevels[i])
    {
        raw.stacks[i].enchantmentsUnresolved=1;
        raw.stacks[i].itemIdentityUnresolved=1;
        raw.stacks[i].enchantmentInputLevel=bookLevels[i]-1;
    }
    for(size_t i=0;i<raw.stackCount;i++) if(hoeLevels[i])
    {
        raw.stacks[i].enchantmentsUnresolved=1;
        raw.stacks[i].enchantmentInputLevel=hoeLevels[i];
    }
    applyCityStewMarkers(&raw,stewApplied);
    // Supply has at most 10*24=240 units; treasure at most 6*5+5*10=80.
    // Every accepted item stacks to 64 (or has count one). All split stacks
    // therefore fit fixed workspace. No loop can produce more units.
    enum { MAX_UNITS = 240 };
    BedrockLootStack done[MAX_UNITS],work[MAX_UNITS];
    int doneCount=0,workCount=0;
    for(size_t i=0;i<raw.stackCount;i++)
    {
        if(ancientCity && (strcmp(raw.stacks[i].item,"minecraft:potion")==0 ||
            (stewContext>=0 && strcmp(raw.stacks[i].item,"minecraft:suspicious_stew")==0)))
        {
            /* The opened 1.19 potion chest agrees when unstackable potions
             * become individual stacks before randomized splitting. */
            for(int j=0;j<raw.stacks[i].count;j++) { done[doneCount]=raw.stacks[i]; done[doneCount++].count=1; }
            continue;
        }
        if(raw.stacks[i].count>1) work[workCount++]=raw.stacks[i];
        else if(raw.stacks[i].count==1) done[doneCount++]=raw.stacks[i];
    }
    int singleRngLayout = release == MCBE_1_21_0 || release == MCBE_1_21_90 ||
        release == MCBE_1_21_130 || release == MCBE_1_26_10 ||
        release == MCBE_1_26_30 || release == MCBE_1_26_50;
    uint32_t draws=raw.draws;
    BedrockLootInventory out;
    memset(&out,0,sizeof(out));
    int slots[BEDROCK_LOOT_CHEST_SLOTS],items[MAX_UNITS];
    /* 1.21 consumes both shuffles from the same advancing loot RNG: the
     * available-slot shuffle precedes splitting and the finalized-item
     * shuffle follows it. Earlier releases reseed each shuffle from lootSeed. */
    if(singleRngLayout)
        shuffleIndicesWithRng(slots,BEDROCK_LOOT_CHEST_SLOTS,&rng,
            &out.slotShuffleDraws);
    while(workCount)
    {
        int selected=modelRange(&rng,0,workCount-1,&draws);
        BedrockLootStack original=work[selected];
        // Erase in order, rather than swapping with the last stack.
        workCount--;
        for(int i=selected;i<workCount;i++) work[i]=work[i+1];
        int split=modelRange(&rng,1,original.count/2,&draws);
        BedrockLootStack parts[2]={original,original};
        parts[0].count-=split;
        parts[1].count=split;
        for(int p=0;p<2;p++)
        {
            int again=0;
            if(parts[p].count>1)
            {
                draws++;
                again=(bedrockNextUInt(&rng) & UINT32_C(0x08000000))!=0;
            }
            if(again)
            {
                if(workCount>=MAX_UNITS) return BEDROCK_UNSUPPORTED;
                work[workCount++]=parts[p];
            }
            else
            {
                if(doneCount>=MAX_UNITS) return BEDROCK_UNSUPPORTED;
                done[doneCount++]=parts[p];
            }
        }
    }
    out.generationDraws=draws;
    if(singleRngLayout)
        shuffleIndicesWithRng(items,doneCount,&rng,&out.itemShuffleDraws);
    else
    {
        shuffleLootIndices(slots,BEDROCK_LOOT_CHEST_SLOTS,lootSeed,&out.slotShuffleDraws);
        shuffleLootIndices(items,doneCount,lootSeed,&out.itemShuffleDraws);
    }
    for(int i=0;i<doneCount;i++)
    {
        if(i<BEDROCK_LOOT_CHEST_SLOTS)
        {
            out.slots[slots[BEDROCK_LOOT_CHEST_SLOTS-1-i]]=done[items[i]];
            out.occupiedSlots++;
        }
        else
        {
            out.discardedStacks++;
            out.discardedItems+=done[items[i]].count;
        }
    }
    *result=out;
    return BEDROCK_OK;
}

int generateBedrockShipwreckInventoryModel(int release, int type, uint32_t lootSeed,
    BedrockLootInventory *result)
{
    return generateInventoryModel(release,type,lootSeed,result,0,0,-1);
}

int generateBedrockAncientCityInventoryModel(int release, int type, uint32_t lootSeed,
    BedrockLootInventory *result)
{
    return generateInventoryModel(release,type,lootSeed,result,1,0,
        type==BEDROCK_ANCIENT_CITY_ICE_BOX ? 1 : -1);
}

int generateBedrockAncientCityPartialInventoryModel(int release, int type,
    uint32_t lootSeed, BedrockLootInventory *result)
{
    return generateInventoryModel(release,type,lootSeed,result,1,1,
        type==BEDROCK_ANCIENT_CITY_ICE_BOX ? 1 : -1);
}

int generateBedrockAncientCityPartialInventoryWithContextModel(int release, int type,
    uint32_t lootSeed, int contextFieldPresent, BedrockLootInventory *result)
{
    if(contextFieldPresent!=0 && contextFieldPresent!=1) return BEDROCK_INVALID_ARGUMENT;
    return generateInventoryModel(release,type,lootSeed,result,1,1,contextFieldPresent);
}
