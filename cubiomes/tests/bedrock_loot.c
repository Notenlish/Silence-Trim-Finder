#include "bedrock_loot.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "bedrock_loot_asset_fixtures.h"
#include "bedrock_ancient_city_chest_observations.h"
#include "bedrock_ancient_city_second_chest_observations.h"
#include "bedrock_ancient_city_additional_positions.h"
#include "bedrock_ancient_city_1_20_observations.h"
#include "bedrock_ancient_city_1_21_observations.h"
#include "bedrock_ancient_city_1_21_90_observations.h"
#include "bedrock_ancient_city_1_21_130_observations.h"
#include "bedrock_ancient_city_1_26_10_observations.h"
#include "bedrock_ancient_city_1_26_30_observations.h"
#include "bedrock_ancient_city_1_26_50_observations.h"
#include "bedrock_shipwreck_chest_observations.h"
#include "bedrock_shipwreck_opened_observation.h"
#include "bedrock_supply_model_fixtures.h"
#include "bedrock_map_model_fixtures.h"
#include "bedrock_shipwreck_opened_map_observation.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c); return 1; \
} } while (0)

static int testAssets(void)
{
    for(size_t i=0;i<sizeof(shipwreckChestObservations)/sizeof(*shipwreckChestObservations);i++)
    {
        const BedrockLootTable *table;
        CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,shipwreckChestObservations[i].tableType,&table)==BEDROCK_OK);
        static const char *paths[]={"loot_tables/chests/shipwreck.json",
            "loot_tables/chests/shipwrecksupply.json","loot_tables/chests/shipwrecktreasure.json"};
        CHECK(strcmp(table->path,paths[shipwreckChestObservations[i].tableType])==0);
    }
    for(size_t i=0;i<sizeof(lootPoolFixtures)/sizeof(*lootPoolFixtures);i++)
    {
        const BedrockLootTable *table;
        CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,lootPoolFixtures[i].type,&table)==BEDROCK_OK);
        CHECK(table->release==MCBE_1_18_30 && table->type==lootPoolFixtures[i].type);
        CHECK((size_t)lootPoolFixtures[i].pool<table->poolCount);
        const BedrockLootPool *p=table->pools+lootPoolFixtures[i].pool;
        CHECK(p->minRolls==lootPoolFixtures[i].min && p->maxRolls==lootPoolFixtures[i].max);
        CHECK(p->totalWeight==lootPoolFixtures[i].weight && p->entryCount==(size_t)lootPoolFixtures[i].entries);
        int total=0;
        for(size_t j=0;j<p->entryCount;j++) total+=p->entries[j].weight;
        CHECK(total==p->totalWeight);
    }
    for(size_t i=0;i<sizeof(lootEntryFixtures)/sizeof(*lootEntryFixtures);i++)
    {
        const BedrockLootTable *table;
        CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,lootEntryFixtures[i].type,&table)==BEDROCK_OK);
        const BedrockLootEntry *e=table->pools[lootEntryFixtures[i].pool].entries+lootEntryFixtures[i].entry;
        CHECK(strcmp(e->item,lootEntryFixtures[i].item)==0 && e->weight==lootEntryFixtures[i].weight);
        CHECK(e->minCount==lootEntryFixtures[i].minCount && e->maxCount==lootEntryFixtures[i].maxCount);
        CHECK(e->minData==lootEntryFixtures[i].minData && e->maxData==lootEntryFixtures[i].maxData);
        CHECK(e->functions==lootEntryFixtures[i].functions);
        if(lootEntryFixtures[i].destination)
            CHECK(e->mapDestination && strcmp(e->mapDestination,lootEntryFixtures[i].destination)==0);
        else CHECK(!e->mapDestination);
    }
    const BedrockLootTable *table;
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,&table)==BEDROCK_OK);
    CHECK(strcmp(table->path,"loot_tables/chests/shipwreck.json")==0 && table->poolCount==2);
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,&table)==BEDROCK_OK);
    CHECK(table->poolCount==1);
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,&table)==BEDROCK_OK);
    CHECK(table->poolCount==2);
    const BedrockLootTable *saved=table;
    CHECK(getBedrockShipwreckLootTable(MCBE_UNDEF,0,&table)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,-1,&table)==BEDROCK_UNSUPPORTED);
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,3,&table)==BEDROCK_UNSUPPORTED);
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,0,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(table==saved);
    return 0;
}

static int testTreasureModel(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,&table)==BEDROCK_OK);
    unsigned entries[2]={0},rolls[2]={0};
    unsigned long iron=0,valuables=0;
    for(uint32_t seed=0;seed<4096;seed++)
    {
        BedrockRandom rng,before,repeat;
        bedrockSetSeed(&rng,seed);before=rng;repeat=rng;
        BedrockLootResult out,again;
        CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,&rng,&out)==BEDROCK_OK);
        CHECK(out.stackCount>=5 && out.stackCount<=11);
        CHECK(out.draws>=11 && out.draws<=31);
        bedrockSkip(&before,out.draws);
        CHECK(memcmp(&before,&rng,sizeof(rng))==0);
        CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,&repeat,&again)==BEDROCK_OK);
        CHECK(again.stackCount==out.stackCount && again.draws==out.draws);
        unsigned counts[2]={0};
        int previous=0;
        for(size_t i=0;i<out.stackCount;i++)
        {
            BedrockLootStack *s=out.stacks+i;
            CHECK(!s->mapDestination);
            CHECK(s->poolIndex>=previous && s->poolIndex<2);
            previous=s->poolIndex;
            CHECK(s->entryIndex>=0 && (size_t)s->entryIndex<table->pools[s->poolIndex].entryCount);
            const BedrockLootEntry *e=table->pools[s->poolIndex].entries+s->entryIndex;
            const int lapis=strcmp(e->item,"minecraft:dye")==0 && e->minData==4;
            CHECK(strcmp(s->item,lapis ? "minecraft:lapis_lazuli" : e->item)==0
                && s->count>=e->minCount && s->count<=e->maxCount);
            CHECK(s->data==(lapis ? 0 : e->minData) && s->data==(lapis ? 0 : e->maxData));
            CHECK(again.stacks[i].item==s->item && again.stacks[i].count==s->count
                && again.stacks[i].data==s->data && again.stacks[i].entryIndex==s->entryIndex);
            counts[s->poolIndex]++;
            entries[s->poolIndex]|=1u<<s->entryIndex;
            if(!s->poolIndex) { valuables++;iron+=s->entryIndex==0; }
        }
        CHECK(counts[0]>=3 && counts[0]<=6 && counts[1]>=2 && counts[1]<=5);
        rolls[0]|=1u<<counts[0];rolls[1]|=1u<<counts[1];
    }
    CHECK(entries[0]==31 && entries[1]==7 && rolls[0]==120 && rolls[1]==60);
    // Fixed-seed distribution catches accidentally uniform item selection.
    CHECK(iron*100>valuables*55 && iron*100<valuables*65);
    return 0;
}

static int testErrors(void)
{
    BedrockRandom rng;
    bedrockSetSeed(&rng,1);
    unsigned char saved[sizeof(rng)];memcpy(saved,&rng,sizeof(rng));
    BedrockLootResult result;
    memset(&result,0xa5,sizeof(result));
    unsigned char output[sizeof(result)];memcpy(output,&result,sizeof(result));
    CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,99,&rng,&result)==BEDROCK_UNSUPPORTED);
    CHECK(generateBedrockShipwreckLootModel(MCBE_UNDEF,2,&rng,&result)==BEDROCK_INVALID_ARGUMENT);
    CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,2,NULL,&result)==BEDROCK_INVALID_ARGUMENT);
    CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,2,&rng,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(saved,&rng,sizeof(rng))==0 && memcmp(output,&result,sizeof(result))==0);
    rng.index=625;
    CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,2,&rng,&result)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index==625 && memcmp(output,&result,sizeof(result))==0);
    return 0;
}

static int testOpenedGameChest(void)
{
    BedrockRandom rng;
    bedrockSetSeed(&rng,UINT32_C(1545921123));
    BedrockLootResult result;
    CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,
        &rng,&result)==BEDROCK_OK);
    // Compare independently of inventory splitting/shuffling. Require both
    // directions so unexpected model items or missing game items cannot pass.
    for(size_t i=0;i<result.stackCount;i++)
    {
        int actual=0,predicted=0;
        for(size_t j=0;j<27;j++)
            if(strcmp(openedTreasureSlots[j].item,result.stacks[i].item)==0)
                actual+=openedTreasureSlots[j].count;
        for(size_t j=0;j<result.stackCount;j++)
            if(strcmp(result.stacks[j].item,result.stacks[i].item)==0)
                predicted+=result.stacks[j].count;
        CHECK(actual>0 && predicted==actual && result.stacks[i].data==0);
    }
    for(size_t i=0;i<27;i++)
    {
        int actual=0,predicted=0;
        for(size_t j=0;j<27;j++)
            if(strcmp(openedTreasureSlots[j].item,openedTreasureSlots[i].item)==0)
                actual+=openedTreasureSlots[j].count;
        for(size_t j=0;j<result.stackCount;j++)
            if(strcmp(result.stacks[j].item,openedTreasureSlots[i].item)==0)
                predicted+=result.stacks[j].count;
        CHECK(predicted==actual);
    }
    BedrockLootInventory inventory;
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,
        UINT32_C(1545921123),&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==27 && inventory.discardedStacks==0 && inventory.discardedItems==0);
    for(size_t i=0;i<27;i++)
    {
        CHECK(inventory.slots[i].item && strcmp(inventory.slots[i].item,openedTreasureSlots[i].item)==0);
        CHECK(inventory.slots[i].count==openedTreasureSlots[i].count && inventory.slots[i].data==0);
    }
    return 0;
}

static int testInventoryModel(void)
{
    int sawEmpty=0,sawDiscard=0;
    for(uint32_t seed=1;seed<=1024;seed++)
    {
        BedrockRandom rng;
        bedrockSetSeed(&rng,seed);
        BedrockLootResult raw;
        CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,&rng,&raw)==BEDROCK_OK);
        BedrockLootInventory a,b;
        CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,seed,&a)==BEDROCK_OK);
        CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,seed,&b)==BEDROCK_OK);
        CHECK(a.occupiedSlots<=27 && a.occupiedSlots>0);
        CHECK(a.occupiedSlots==b.occupiedSlots && a.discardedItems==b.discardedItems);
        CHECK(a.generationDraws==b.generationDraws && a.generationDraws>=raw.draws);
        CHECK(a.slotShuffleDraws==b.slotShuffleDraws && a.itemShuffleDraws==b.itemShuffleDraws);
        int sourceTotal=0,placedTotal=0;size_t occupied=0;
        for(size_t i=0;i<raw.stackCount;i++) sourceTotal+=raw.stacks[i].count;
        for(int i=0;i<27;i++)
        {
            CHECK(a.slots[i].item==b.slots[i].item && a.slots[i].count==b.slots[i].count
                && a.slots[i].data==b.slots[i].data);
            if(a.slots[i].item)
            {
                CHECK(a.slots[i].count>0 && a.slots[i].count<=10 && a.slots[i].data==0);
                placedTotal+=a.slots[i].count;occupied++;
            }
            else CHECK(a.slots[i].count==0);
        }
        CHECK(occupied==a.occupiedSlots && placedTotal+a.discardedItems==sourceTotal);
        CHECK((a.discardedStacks==0)==(a.discardedItems==0));
        if(a.discardedStacks) CHECK(a.occupiedSlots==27);
        sawEmpty|=a.occupiedSlots<27;sawDiscard|=a.discardedStacks>0;
    }
    CHECK(sawEmpty && sawDiscard);
    BedrockLootInventory out;
    memset(&out,0xa5,sizeof(out));
    unsigned char saved[sizeof(out)];memcpy(saved,&out,sizeof(out));
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_UNDEF,2,1,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,2,0,&out)==BEDROCK_UNSUPPORTED);
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,1,3,&out)==BEDROCK_UNSUPPORTED);
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,99,1,&out)==BEDROCK_UNSUPPORTED);
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,2,1,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(saved,&out,sizeof(out))==0);
    return 0;
}

static int testMapModel(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,&table)==BEDROCK_OK);
    for(size_t i=0;i<sizeof(mapModelFixtures)/sizeof(*mapModelFixtures);i++)
    {
        const struct MapModelFixture *f=mapModelFixtures+i;
        BedrockRandom rng;bedrockSetSeed(&rng,f->seed);
        BedrockLootResult out;
        CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,&rng,&out)==BEDROCK_OK);
        CHECK(out.stackCount==(size_t)f->count && out.draws==f->draws && bedrockNextUInt(&rng)==f->nextWord);
        for(size_t j=0;j<out.stackCount;j++)
        {
            CHECK(out.stacks[j].poolIndex==(j!=0) && out.stacks[j].entryIndex==f->stacks[j].entry);
            CHECK(out.stacks[j].count==f->stacks[j].count && out.stacks[j].data==f->stacks[j].data);
        }
    }
    unsigned entries=0;int sawPlainMap=0,sawEmpty=0;
    for(uint32_t seed=1;seed<=1024;seed++)
    {
        BedrockRandom rng,before;bedrockSetSeed(&rng,seed);before=rng;
        BedrockLootResult raw;
        CHECK(generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,&rng,&raw)==BEDROCK_OK);
        CHECK(raw.stackCount==4 && raw.draws>=9 && raw.draws<=12);
        bedrockSkip(&before,raw.draws);CHECK(memcmp(&before,&rng,sizeof(rng))==0);
        CHECK(raw.stacks[0].data==5 && raw.stacks[0].count==1 && raw.stacks[0].mapDestination);
        CHECK(strcmp(raw.stacks[0].mapDestination,"buriedtreasure")==0);
        for(size_t j=1;j<4;j++)
        {
            const BedrockLootStack *s=raw.stacks+j;
            CHECK(s->poolIndex==1 && s->entryIndex>=0 && s->entryIndex<6);
            const BedrockLootEntry *e=table->pools[1].entries+s->entryIndex;
            CHECK(strcmp(s->item,s->entryIndex==1 ? "minecraft:filled_map" : e->item)==0
                && s->count>=e->minCount && s->count<=e->maxCount);
            CHECK(s->data==0 && !s->mapDestination);
            entries|=1u<<s->entryIndex;sawPlainMap|=s->entryIndex==1;
        }
        BedrockLootInventory inventory,repeat;
        CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,seed,&inventory)==BEDROCK_OK);
        CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,seed,&repeat)==BEDROCK_OK);
        int sourceTotal=0,placedTotal=0,maps=0;size_t occupied=0;
        for(size_t j=0;j<4;j++)
        {
            const BedrockLootStack *s=raw.stacks+j;
            int generated=0,placed=0;sourceTotal+=s->count;
            for(size_t k=0;k<4;k++)
                if(raw.stacks[k].poolIndex==s->poolIndex && raw.stacks[k].entryIndex==s->entryIndex)
                    generated+=raw.stacks[k].count;
            for(size_t k=0;k<27;k++)
                if(inventory.slots[k].item && inventory.slots[k].poolIndex==s->poolIndex
                    && inventory.slots[k].entryIndex==s->entryIndex)
                    placed+=inventory.slots[k].count;
            CHECK(placed<=generated);
            if(!inventory.discardedItems) CHECK(placed==generated);
        }
        for(size_t j=0;j<27;j++)
        {
            const BedrockLootStack *s=inventory.slots+j,*r=repeat.slots+j;
            CHECK(s->item==r->item && s->count==r->count && s->data==r->data && s->mapDestination==r->mapDestination);
            if(!s->item) { CHECK(!s->count && !s->mapDestination);continue; }
            occupied++;placedTotal+=s->count;
            if(s->mapDestination)
            {
                maps++;CHECK(s->count==1 && s->data==5 && s->poolIndex==0);
                CHECK(strcmp(s->item,"minecraft:filled_map")==0 && strcmp(s->mapDestination,"buriedtreasure")==0);
            }
            else CHECK(s->poolIndex==1 && s->data==0);
        }
        CHECK(maps<=1 && occupied==inventory.occupiedSlots && placedTotal+inventory.discardedItems==sourceTotal);
        if(!inventory.discardedItems) CHECK(maps==1);
        sawEmpty|=occupied<27;
    }
    CHECK(entries==63 && sawPlainMap && sawEmpty);
    return 0;
}

static int testOpenedMapChest(void)
{
    BedrockLootInventory out;
    CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,
        UINT32_C(665211772),&out)==BEDROCK_OK);
    CHECK(out.occupiedSlots==11 && !out.discardedItems && !out.discardedStacks);
    for(int slot=0;slot<27;slot++)
    {
        size_t i=0;
        while(i<sizeof(openedMapSlots)/sizeof(*openedMapSlots) && openedMapSlots[i].slot!=slot) i++;
        const BedrockLootStack *s=out.slots+slot;
        if(i==sizeof(openedMapSlots)/sizeof(*openedMapSlots))
        {
            CHECK(!s->item && !s->count && !s->mapDestination);
            continue;
        }
        CHECK(s->item && strcmp(s->item,openedMapSlots[i].item)==0);
        CHECK(s->count==openedMapSlots[i].count && s->data==openedMapSlots[i].data);
        if(slot==12) CHECK(s->mapDestination && strcmp(s->mapDestination,"buriedtreasure")==0);
        else CHECK(!s->mapDestination);
    }
    return 0;
}

static int testSupplyModel(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,&table)==BEDROCK_OK);
    for(size_t i=0;i<sizeof(supplyModelFixtures)/sizeof(*supplyModelFixtures);i++)
    {
        const struct SupplyModelFixture *f=supplyModelFixtures+i;
        BedrockRandom rng;bedrockSetSeed(&rng,f->seed);
        BedrockLootResult out;
        int status=generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,&rng,&out);
        if(f->count<0) { CHECK(status==BEDROCK_UNSUPPORTED);continue; }
        CHECK(status==BEDROCK_OK && out.stackCount==(size_t)f->count && out.draws==f->draws);
        CHECK(bedrockNextUInt(&rng)==f->nextWord);
        for(size_t j=0;j<out.stackCount;j++)
        {
            CHECK(out.stacks[j].poolIndex==0 && out.stacks[j].entryIndex==f->stacks[j].entry);
            CHECK(out.stacks[j].count==f->stacks[j].count && out.stacks[j].data==f->stacks[j].data);
            CHECK(strcmp(out.stacks[j].item,table->pools[0].entries[f->stacks[j].entry].item)==0);
        }
    }
    unsigned entries=0,stewData=0,rolls=0;int accepted=0,rejected=0,sawDiscard=0;
    for(uint32_t seed=1;seed<=4096;seed++)
    {
        BedrockRandom rng,before;bedrockSetSeed(&rng,seed);before=rng;
        BedrockLootResult raw;memset(&raw,0xa5,sizeof(raw));
        unsigned char saved[sizeof(raw)];memcpy(saved,&raw,sizeof(raw));
        BedrockLootInventory inventory,repeat;memset(&inventory,0xa5,sizeof(inventory));
        unsigned char savedInventory[sizeof(inventory)];memcpy(savedInventory,&inventory,sizeof(inventory));
        int status=generateBedrockShipwreckLootModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,&rng,&raw);
        int inventoryStatus=generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,seed,&inventory);
        CHECK(status==inventoryStatus);
        if(status==BEDROCK_UNSUPPORTED)
        {
            rejected++;
            CHECK(memcmp(&before,&rng,sizeof(rng))==0 && memcmp(saved,&raw,sizeof(raw))==0);
            CHECK(memcmp(savedInventory,&inventory,sizeof(inventory))==0);
            continue;
        }
        accepted++;
        CHECK(status==BEDROCK_OK && raw.stackCount>=3 && raw.stackCount<=10);
        CHECK(raw.draws==2+2*raw.stackCount);
        bedrockSkip(&before,raw.draws);CHECK(memcmp(&before,&rng,sizeof(rng))==0);
        CHECK(generateBedrockShipwreckInventoryModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,seed,&repeat)==BEDROCK_OK);
        rolls|=1u<<raw.stackCount;
        for(size_t i=0;i<raw.stackCount;i++)
        {
            const BedrockLootStack *s=raw.stacks+i;
            CHECK(!s->mapDestination);
            CHECK(s->poolIndex==0 && s->entryIndex>=0 && s->entryIndex<17);
            const BedrockLootEntry *e=table->pools[0].entries+s->entryIndex;
            CHECK(!(e->functions & BEDROCK_LOOT_ENCHANT_RANDOMLY));
            CHECK(strcmp(s->item,e->item)==0 && s->count>=e->minCount && s->count<=e->maxCount);
            CHECK(s->data>=e->minData && s->data<=e->maxData);
            entries|=1u<<s->entryIndex;
            if(s->entryIndex==16) stewData|=1u<<s->data;
            // Per-item/data conservation also prevents merging stew variants.
            int generated=0,placed=0;
            for(size_t j=0;j<raw.stackCount;j++)
                if(raw.stacks[j].entryIndex==s->entryIndex && raw.stacks[j].data==s->data)
                    generated+=raw.stacks[j].count;
            for(size_t j=0;j<27;j++)
                if(inventory.slots[j].item && inventory.slots[j].entryIndex==s->entryIndex && inventory.slots[j].data==s->data)
                    placed+=inventory.slots[j].count;
            CHECK(placed<=generated);
            if(!inventory.discardedItems) CHECK(placed==generated);
        }
        int generated=0,placed=0;size_t occupied=0;
        for(size_t j=0;j<raw.stackCount;j++) generated+=raw.stacks[j].count;
        for(size_t j=0;j<27;j++)
        {
            const BedrockLootStack *s=inventory.slots+j,*r=repeat.slots+j;
            CHECK(s->item==r->item && s->count==r->count && s->data==r->data);
            if(s->item) { CHECK(s->count>0 && s->count<=24);placed+=s->count;occupied++; }
            else CHECK(s->count==0);
        }
        CHECK(occupied==inventory.occupiedSlots && placed+inventory.discardedItems==generated);
        sawDiscard|=inventory.discardedItems>0;
    }
    CHECK(accepted>100 && rejected>100 && sawDiscard);
    CHECK(entries==((1u<<12)-1u+(1u<<16)) && stewData==127 && rolls==2040);
    return 0;
}

static int testAncientCity(void)
{
    BedrockRandom stewRng, beforeStew;
    BedrockAncientCityStewEffectRoll stew;
    bedrockSetSeed(&stewRng,1); beforeStew=stewRng;
    CHECK(rollBedrockAncientCityStewEffectModel(MCBE_1_19_0,0,&stewRng,&stew)==BEDROCK_OK);
    CHECK(!stew.applied && !stew.draws && memcmp(&stewRng,&beforeStew,sizeof(stewRng))==0);
    static const int expectedEffects[]={3,3,0};
    for(size_t i=0;i<sizeof(expectedEffects)/sizeof(*expectedEffects);i++)
    {
        CHECK(rollBedrockAncientCityStewEffectModel(MCBE_1_19_0,1,&stewRng,&stew)==BEDROCK_OK);
        CHECK(stew.applied && stew.draws==1 && stew.effectData==expectedEffects[i]);
    }
    beforeStew=stewRng;
    BedrockAncientCityStewEffectRoll savedStew=stew;
    CHECK(rollBedrockAncientCityStewEffectModel(MCBE_1_19_0,2,&stewRng,&stew)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&stewRng,&beforeStew,sizeof(stewRng))==0 && memcmp(&stew,&savedStew,sizeof(stew))==0);
    static const int iceEntries[2][7]={{0,4,2,4,2,1,3},{0,1,4,0,1,3,3}};
    static const int iceCounts[2][7]={{5,5,2,4,10,4,2},{5,2,6,6,4,2,3}};
    for(int context=0;context<2;context++)
    {
        BedrockAncientCityPartialLootResult rawIce;
        bedrockSetSeed(&stewRng,1);
        CHECK(generateBedrockAncientCityPartialLootWithContextModel(MCBE_1_19_0,
            BEDROCK_ANCIENT_CITY_ICE_BOX,context,&stewRng,&rawIce)==BEDROCK_OK);
        CHECK(rawIce.raw.stackCount==7 && rawIce.raw.draws==(context ? 18u : 16u));
        for(int i=0;i<7;i++)
        {
            CHECK(rawIce.raw.stacks[i].entryIndex==iceEntries[context][i]);
            CHECK(rawIce.raw.stacks[i].count==iceCounts[context][i]);
            CHECK(rawIce.stewEffectApplied[i]==(context && iceEntries[context][i]==0));
            CHECK(rawIce.raw.stacks[i].data==0);
            CHECK(rawIce.raw.stacks[i].stewEffectApplied==rawIce.stewEffectApplied[i]);
        }
        bedrockSetSeed(&beforeStew,1); bedrockSkip(&beforeStew,rawIce.raw.draws);
        CHECK(memcmp(&stewRng,&beforeStew,sizeof(stewRng))==0);
        if(context)
        {
            BedrockRandom defaultRng;
            BedrockLootResult defaultRaw;
            BedrockAncientCityPartialLootResult defaultPartial;
            bedrockSetSeed(&defaultRng,1);
            CHECK(generateBedrockAncientCityLootModel(MCBE_1_19_0,
                BEDROCK_ANCIENT_CITY_ICE_BOX,&defaultRng,&defaultRaw)==BEDROCK_OK);
            CHECK(memcmp(&defaultRaw,&rawIce.raw,sizeof(defaultRaw))==0 &&
                memcmp(&defaultRng,&stewRng,sizeof(defaultRng))==0);
            bedrockSetSeed(&defaultRng,1);
            CHECK(generateBedrockAncientCityPartialLootModel(MCBE_1_19_0,
                BEDROCK_ANCIENT_CITY_ICE_BOX,&defaultRng,&defaultPartial)==BEDROCK_OK);
            CHECK(memcmp(&defaultPartial,&rawIce,sizeof(rawIce))==0 &&
                memcmp(&defaultRng,&stewRng,sizeof(defaultRng))==0);
        }
    }
    /* Aggregate items from the opened ice-box chest with saved seed
     * 177918990: three effect-3 stews and fifteen packed ice blocks. */
    BedrockLootResult observedRaw;
    bedrockSetSeed(&stewRng,UINT32_C(177918990));
    CHECK(generateBedrockAncientCityLootModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,&stewRng,&observedRaw)==BEDROCK_OK);
    int observedStew=0,observedIceItems=0;
    for(size_t i=0;i<observedRaw.stackCount;i++)
    {
        const BedrockLootStack *stack=observedRaw.stacks+i;
        if(strcmp(stack->item,"minecraft:suspicious_stew")==0)
        {
            observedStew+=stack->count;
            CHECK(stack->data==3 && stack->stewEffectApplied && stack->stewEffectId==3);
        }
        else if(strcmp(stack->item,"minecraft:packed_ice")==0) observedIceItems+=stack->count;
        else CHECK(0);
    }
    CHECK(observedStew==3 && observedIceItems==15);
    BedrockRandom enchantRng, enchantBefore;
    bedrockSetSeed(&enchantRng,1);
    static const int expectedLevels[]={2,3,1};
    for(size_t i=0;i<sizeof(expectedLevels)/sizeof(*expectedLevels);i++)
    {
        int level=0;
        CHECK(rollBedrockAncientCitySwiftSneakLevelModel(MCBE_1_19_0,&enchantRng,&level)==BEDROCK_OK);
        CHECK(level==expectedLevels[i]);
    }
    enchantBefore=enchantRng;
    int savedLevel=123;
    CHECK(rollBedrockAncientCitySwiftSneakLevelModel(MCBE_1_18_30,&enchantRng,&savedLevel)==BEDROCK_INVALID_ARGUMENT);
    CHECK(savedLevel==123 && memcmp(&enchantBefore,&enchantRng,sizeof(enchantRng))==0);
    BedrockAncientCityPartialLootResult partial, savedPartial;
    bedrockSetSeed(&enchantRng,UINT32_C(733926776));
    CHECK(generateBedrockAncientCityPartialLootModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,&enchantRng,&partial)==BEDROCK_OK);
    static const int expectedEntries[]={14,12,3,22,27};
    CHECK(partial.raw.stackCount==sizeof(expectedEntries)/sizeof(*expectedEntries));
    for(size_t i=0;i<partial.raw.stackCount;i++)
    {
        CHECK(partial.raw.stacks[i].entryIndex==expectedEntries[i]);
        CHECK(partial.swiftSneakLevel[i]==(i==1 ? 1 : 0));
    }
    CHECK(strcmp(partial.raw.stacks[1].item,"minecraft:book")==0);
    BedrockLootResult swiftRaw;
    BedrockRandom swiftRawRng;
    bedrockSetSeed(&swiftRawRng,UINT32_C(733926776));
    CHECK(generateBedrockAncientCityLootModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,&swiftRawRng,&swiftRaw)==BEDROCK_OK);
    CHECK(swiftRaw.stackCount==partial.raw.stackCount && swiftRaw.draws==partial.raw.draws);
    CHECK(strcmp(swiftRaw.stacks[1].item,"minecraft:enchanted_book")==0);
    CHECK(swiftRaw.stacks[1].enchantmentId==37 && swiftRaw.stacks[1].enchantmentLevel==1);
    CHECK(memcmp(&swiftRawRng,&enchantRng,sizeof(swiftRawRng))==0);
    bedrockSetSeed(&enchantBefore,UINT32_C(733926776));
    bedrockSkip(&enchantBefore,partial.raw.draws);
    CHECK(memcmp(&enchantBefore,&enchantRng,sizeof(enchantRng))==0);
    bedrockSetSeed(&enchantRng,UINT32_C(1907252808));
    CHECK(generateBedrockAncientCityPartialLootModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,&enchantRng,&partial)==BEDROCK_OK);
    static const int armorEntries[]={24,26,22,21,7,19,7};
    static const int armorCounts[]={8,5,1,3,1,1,1};
    /* Aggregate counts independently observed in the opened chest at
     * (-1847,-47,-1813), including all split inventory stacks. The saved
     * enchantment was id 4 level 4, but is not predicted by this model. */
    static const struct { const char *item; int count; } observedArmorItems[]={
        {"minecraft:book",8},{"minecraft:soul_torch",5},{"minecraft:potion",1},
        {"minecraft:disc_fragment_5",3},{"minecraft:diamond_horse_armor",2},
        {"minecraft:iron_leggings",1}
    };
    CHECK(partial.raw.stackCount==7);
    for(size_t i=0;i<7;i++)
    {
        CHECK(partial.raw.stacks[i].entryIndex==armorEntries[i]);
        CHECK(partial.raw.stacks[i].count==armorCounts[i]);
        CHECK(partial.leggingsEnchantLevel[i]==(i==5 ? 20 : 0));
    }
    for(size_t j=0;j<sizeof(observedArmorItems)/sizeof(*observedArmorItems);j++)
    {
        int count=0;
        for(size_t i=0;i<partial.raw.stackCount;i++)
            if(strcmp(partial.raw.stacks[i].item,observedArmorItems[j].item)==0)
                count+=partial.raw.stacks[i].count;
        CHECK(count==observedArmorItems[j].count);
    }
    bedrockSetSeed(&enchantBefore,UINT32_C(1907252808));
    bedrockSkip(&enchantBefore,partial.raw.draws);
    CHECK(memcmp(&enchantRng,&enchantBefore,sizeof(enchantRng))==0);
    memset(&partial,0x5a,sizeof(partial)); savedPartial=partial;
    bedrockSetSeed(&enchantRng,1); enchantBefore=enchantRng;
    CHECK(generateBedrockAncientCityPartialLootModel(MCBE_1_19_0,
        99,&enchantRng,&partial)==BEDROCK_UNSUPPORTED);
    CHECK(memcmp(&partial,&savedPartial,sizeof(partial))==0 &&
        memcmp(&enchantRng,&enchantBefore,sizeof(enchantRng))==0);
    BedrockAncientCityChestPrediction predicted[128]; size_t predictedCount=0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_19_0,1,-5,-5,NULL,0,&predictedCount)==BEDROCK_OK);
    CHECK(predictedCount==29);
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_19_0,1,-5,-5,predicted,128,&predictedCount)==BEDROCK_OK);
    int positionMatches=0,offsetMatches=0;
    for(size_t i=0;i<sizeof(cityChestSeeds)/sizeof(*cityChestSeeds);i++)
        for(size_t j=0;j<predictedCount;j++)
            if(predicted[j].pos.x==cityChestSeeds[i].x && predicted[j].pos.y==cityChestSeeds[i].y &&
               predicted[j].pos.z==cityChestSeeds[i].z)
            {
                positionMatches++;
                offsetMatches+=predicted[j].earlierCityChests==cityChestSeeds[i].offset;
            }
    CHECK(positionMatches==28 && offsetMatches==24);
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_19_0,1,8,-12,predicted,128,&predictedCount)==BEDROCK_OK);
    CHECK(predictedCount==27);
    positionMatches=0; offsetMatches=0;
    for(size_t i=0;i<sizeof(secondCityChestSeeds)/sizeof(*secondCityChestSeeds);i++)
    {
        uint32_t actualSeed=0;
        /* All recorded X coordinates are positive and Z coordinates negative. */
        int cz=-1-((-1-secondCityChestSeeds[i].z)/16);
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_19_0,1,
            secondCityChestSeeds[i].x/16,cz,
            secondCityChestSeeds[i].offset,&actualSeed)==BEDROCK_OK);
        CHECK(actualSeed==secondCityChestSeeds[i].seed);
        for(size_t j=0;j<predictedCount;j++)
            if(predicted[j].pos.x==secondCityChestSeeds[i].x &&
               predicted[j].pos.y==secondCityChestSeeds[i].y &&
               predicted[j].pos.z==secondCityChestSeeds[i].z)
            {
                positionMatches++;
                offsetMatches+=predicted[j].earlierCityChests==secondCityChestSeeds[i].offset;
            }
    }
    CHECK(positionMatches==25 && offsetMatches==17);
    int observedIce=0;
    for(size_t j=0;j<predictedCount;j++)
        if(predicted[j].pos.x==3137 && predicted[j].pos.y==-50 && predicted[j].pos.z==-4416 &&
           predicted[j].lootType==BEDROCK_ANCIENT_CITY_ICE_BOX) observedIce++;
    CHECK(observedIce==1);
    const struct { int rx,rz; const Pos3 *positions; size_t observed,predicted; } moreCities[]={
        {-8,-8,thirdCityChestPositions,sizeof(thirdCityChestPositions)/sizeof(*thirdCityChestPositions),38},
        {-1,9,fourthCityChestPositions,sizeof(fourthCityChestPositions)/sizeof(*fourthCityChestPositions),23}
    };
    for(size_t city=0;city<sizeof(moreCities)/sizeof(*moreCities);city++)
    {
        CHECK(getBedrockAncientCityChestsModel(MCBE_1_19_0,1,moreCities[city].rx,
            moreCities[city].rz,predicted,128,&predictedCount)==BEDROCK_OK);
        CHECK(predictedCount==moreCities[city].predicted);
        for(size_t i=0;i<moreCities[city].observed;i++)
        {
            int matches=0;
            for(size_t j=0;j<predictedCount;j++)
                if(predicted[j].pos.x==moreCities[city].positions[i].x &&
                   predicted[j].pos.y==moreCities[city].positions[i].y &&
                   predicted[j].pos.z==moreCities[city].positions[i].z &&
                   predicted[j].lootType==BEDROCK_ANCIENT_CITY_CHEST) matches++;
            CHECK(matches==1);
        }
    }
    BedrockAncientCityChestPrediction sentinel;
    memset(&sentinel,0x5a,sizeof(sentinel));
    BedrockAncientCityChestPrediction savedChest=sentinel; size_t required=0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_19_0,1,-5,-5,&sentinel,1,&required)==BEDROCK_INSUFFICIENT_CAPACITY);
    CHECK(required==29 && memcmp(&sentinel,&savedChest,sizeof(sentinel))==0);
    int early=0;
    for(size_t i=0;i<sizeof(cityChestSeeds)/sizeof(*cityChestSeeds);i++)
    {
        int x=cityChestSeeds[i].x, z=cityChestSeeds[i].z;
        int cx=x>=0 ? x/16 : -1-((-1-x)/16);
        int cz=z>=0 ? z/16 : -1-((-1-z)/16);
        uint32_t seed=0;
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_19_0,1,cx,cz,
            cityChestSeeds[i].offset,&seed)==BEDROCK_OK);
        CHECK(seed==cityChestSeeds[i].seed);
        early+=cityChestSeeds[i].offset<4;
    }
    CHECK(early==28);
    uint32_t seedSentinel=123;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_18_30,1,0,0,0,&seedSentinel)==BEDROCK_INVALID_ARGUMENT);
    CHECK(seedSentinel==123);
    BedrockRandom stream, savedStream;
    BedrockAncientCityChestSeedRoll roll;
    bedrockSetSeed(&stream,UINT32_C(4179819339));
    savedStream=stream;
    CHECK(rollBedrockAncientCityChestSeedModel(MCBE_1_19_0,0,&stream,&roll)==BEDROCK_OK);
    CHECK(!roll.assigned && !roll.draws && memcmp(&stream,&savedStream,sizeof(stream))==0);
    static const uint32_t expectedSeeds[]={74127770,1907252808,1376910688};
    for(size_t i=0;i<sizeof(expectedSeeds)/sizeof(*expectedSeeds);i++)
    {
        CHECK(rollBedrockAncientCityChestSeedModel(MCBE_1_19_0,1,&stream,&roll)==BEDROCK_OK);
        CHECK(roll.assigned && roll.draws==1 && roll.lootSeed==expectedSeeds[i]);
    }
    savedStream=stream;
    BedrockAncientCityChestSeedRoll savedRoll=roll;
    CHECK(rollBedrockAncientCityChestSeedModel(MCBE_1_19_0,2,&stream,&roll)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&stream,&savedStream,sizeof(stream))==0 && memcmp(&roll,&savedRoll,sizeof(roll))==0);
    /* NumPy MT19937 fixture crossing a state twist between support draws. */
    BedrockAncientCityPriorSupportRoll priorSupport;
    bedrockSetSeed(&stream,42); bedrockSkip(&stream,623); savedStream=stream;
    CHECK(rollBedrockAncientCityPriorSupportRngModel(MCBE_1_19_0,0,&stream,&priorSupport)==BEDROCK_OK);
    CHECK(!priorSupport.present && !priorSupport.draws && memcmp(&stream,&savedStream,sizeof(stream))==0);
    CHECK(rollBedrockAncientCityPriorSupportRngModel(MCBE_1_19_0,1,&stream,&priorSupport)==BEDROCK_OK);
    CHECK(priorSupport.present && priorSupport.fullBeam && priorSupport.torchBefore &&
        !priorSupport.torchAfter && priorSupport.draws==3);
    bedrockSkip(&savedStream,3);
    CHECK(memcmp(&stream,&savedStream,sizeof(stream))==0);
    BedrockAncientCityPriorSupportRoll savedSupport=priorSupport;
    CHECK(rollBedrockAncientCityPriorSupportRngModel(MCBE_1_19_0,2,&stream,&priorSupport)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&stream,&savedStream,sizeof(stream))==0 &&
        memcmp(&priorSupport,&savedSupport,sizeof(priorSupport))==0);
    /* Opened 1.19.0.5 chest, seed 1 world, at (-1747,-50,-1932).
     * The saved pre-open loot seed was 919697499. Unlisted slots are empty. */
    static const struct { int slot, count; const char *item; } observed[] = {
        {1,5,"minecraft:bone"}, {3,1,"minecraft:book"},
        {5,2,"minecraft:amethyst_shard"}, {6,1,"minecraft:saddle"},
        {8,1,"minecraft:bone"}, {9,1,"minecraft:sculk_sensor"},
        {18,5,"minecraft:book"}, {19,4,"minecraft:amethyst_shard"},
        {20,9,"minecraft:bone"}, {22,3,"minecraft:amethyst_shard"},
    };
    BedrockLootInventory inventory;
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,919697499,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(observed)/sizeof(*observed));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0;
        for(size_t j=0;j<sizeof(observed)/sizeof(*observed);j++)
            if(observed[j].slot==slot) { item=observed[j].item;count=observed[j].count; }
        CHECK(inventory.slots[slot].count==count);
        CHECK(inventory.slots[slot].data==0);
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    /* A second opened chest from the same world, at (-1854,-48,-1821). */
    static const struct { int slot, count; const char *item; } observed2[] = {
        {0,6,"minecraft:bone"}, {1,2,"minecraft:sculk"},
        {5,4,"minecraft:amethyst_shard"}, {9,1,"minecraft:disc_fragment_5"},
        {11,1,"minecraft:sculk"}, {14,7,"minecraft:amethyst_shard"},
        {15,5,"minecraft:bone"}, {20,1,"minecraft:book"},
        {21,1,"minecraft:sculk"}, {22,2,"minecraft:book"},
        {24,1,"minecraft:disc_fragment_5"},
    };
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,1376910688,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(observed2)/sizeof(*observed2));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0;
        for(size_t j=0;j<sizeof(observed2)/sizeof(*observed2);j++)
            if(observed2[j].slot==slot) { item=observed2[j].item;count=observed2[j].count; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==0);
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    /* Opened potion chest at (-1698,-50,-1786), saved seed 115684204. */
    static const struct { int slot, count, data; const char *item; } potionChest[]={
        {0,1,0,"minecraft:bone"},{2,2,0,"minecraft:book"},{3,1,0,"minecraft:book"},
        {4,1,0,"minecraft:experience_bottle"},{5,1,0,"minecraft:compass"},
        {6,1,0,"minecraft:bone"},{7,1,0,"minecraft:bone"},
        {8,1,0,"minecraft:sculk_sensor"},{9,1,0,"minecraft:sculk_sensor"},
        {10,1,0,"minecraft:bone"},{14,2,0,"minecraft:sculk_sensor"},
        {15,1,30,"minecraft:potion"},{16,1,0,"minecraft:bone"},
        {17,1,30,"minecraft:potion"},{19,1,0,"minecraft:enchanted_golden_apple"},
        {23,1,0,"minecraft:book"},{25,1,0,"minecraft:bone"},
        {26,1,0,"minecraft:experience_bottle"}
    };
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,115684204,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(potionChest)/sizeof(*potionChest));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0,data=0;
        for(size_t j=0;j<sizeof(potionChest)/sizeof(*potionChest);j++)
            if(potionChest[j].slot==slot) { item=potionChest[j].item;count=potionChest[j].count;data=potionChest[j].data; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==data);
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    /* Opened seed-1 chests with inferred population offset 3, in chunks
     * (-107,-110), (-107,-109), and (-106,-112). The saved enchantments
     * on the leggings are outside the partial model. */
    static const struct { uint32_t seed; int slot, count; const char *item; } offsetThreeChests[]={
        {1942821930,0,1,"minecraft:sculk_catalyst"},{1942821930,1,5,"minecraft:soul_torch"},
        {1942821930,2,1,"minecraft:soul_torch"},{1942821930,5,7,"minecraft:amethyst_shard"},
        {1942821930,6,1,"minecraft:amethyst_shard"},{1942821930,8,1,"minecraft:sculk_catalyst"},
        {1942821930,12,1,"minecraft:amethyst_shard"},{1942821930,13,1,"minecraft:bone"},
        {1942821930,16,1,"minecraft:sculk_catalyst"},{1942821930,20,3,"minecraft:bone"},
        {1942821930,21,1,"minecraft:amethyst_shard"},{1942821930,22,1,"minecraft:bone"},
        {1942821930,23,1,"minecraft:amethyst_shard"},{1942821930,24,3,"minecraft:amethyst_shard"},
        {1942821930,25,1,"minecraft:amethyst_shard"},{1942821930,26,1,"minecraft:soul_torch"},
        {483030004,1,1,"minecraft:amethyst_shard"},{483030004,2,1,"minecraft:echo_shard"},
        {483030004,3,1,"minecraft:diamond_leggings"},{483030004,5,1,"minecraft:amethyst_shard"},
        {483030004,6,1,"minecraft:amethyst_shard"},{483030004,8,1,"minecraft:echo_shard"},
        {483030004,10,1,"minecraft:disc_fragment_5"},{483030004,11,1,"minecraft:compass"},
        {483030004,12,1,"minecraft:amethyst_shard"},{483030004,13,8,"minecraft:coal"},
        {483030004,17,1,"minecraft:disc_fragment_5"},{483030004,19,5,"minecraft:amethyst_shard"},
        {483030004,20,1,"minecraft:amethyst_shard"},{483030004,22,1,"minecraft:amethyst_shard"},
        {483030004,24,1,"minecraft:amethyst_shard"},{483030004,26,4,"minecraft:coal"},
        {76207506,0,1,"minecraft:glow_berries"},{76207506,1,1,"minecraft:sculk"},
        {76207506,2,1,"minecraft:book"},{76207506,3,1,"minecraft:glow_berries"},
        {76207506,4,1,"minecraft:amethyst_shard"},{76207506,5,1,"minecraft:sculk_catalyst"},
        {76207506,6,3,"minecraft:book"},{76207506,7,1,"minecraft:amethyst_shard"},
        {76207506,9,2,"minecraft:candle"},{76207506,10,2,"minecraft:glow_berries"},
        {76207506,11,1,"minecraft:glow_berries"},{76207506,12,5,"minecraft:glow_berries"},
        {76207506,13,3,"minecraft:book"},{76207506,14,1,"minecraft:glow_berries"},
        {76207506,15,1,"minecraft:glow_berries"},{76207506,16,1,"minecraft:sculk"},
        {76207506,17,4,"minecraft:book"},{76207506,18,1,"minecraft:amethyst_shard"},
        {76207506,19,1,"minecraft:sculk_catalyst"},{76207506,20,1,"minecraft:amethyst_shard"},
        {76207506,21,1,"minecraft:amethyst_shard"},{76207506,22,7,"minecraft:sculk"},
        {76207506,23,1,"minecraft:book"},{76207506,24,1,"minecraft:candle"},
        {76207506,25,1,"minecraft:amethyst_shard"},{76207506,26,1,"minecraft:iron_leggings"},
    };
    static const uint32_t offsetThreeSeeds[]={1942821930,483030004,76207506};
    for(size_t i=0;i<sizeof(offsetThreeSeeds)/sizeof(*offsetThreeSeeds);i++)
    {
        CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
            BEDROCK_ANCIENT_CITY_CHEST,offsetThreeSeeds[i],&inventory)==BEDROCK_OK);
        for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
        {
            const char *item=NULL; int count=0;
            for(size_t j=0;j<sizeof(offsetThreeChests)/sizeof(*offsetThreeChests);j++)
                if(offsetThreeChests[j].seed==offsetThreeSeeds[i] && offsetThreeChests[j].slot==slot)
                { item=offsetThreeChests[j].item; count=offsetThreeChests[j].count; }
            CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==0);
            CHECK((!item && !inventory.slots[slot].item) ||
                (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
            if(item && strstr(item,"_leggings")) CHECK(inventory.slots[slot].enchantmentsUnresolved);
        }
    }
    /* Opened ice-box chest (3137,-50,-4416), seed 1 world. The seed below is
     * inferred as the first chunk population draw, not recovered from an
     * unopened record. The saved stew items had data 0 and no effect NBT. */
    static const struct { int slot,count; const char *item; } stewChest[]={
        {0,1,"minecraft:packed_ice"},{1,3,"minecraft:packed_ice"},
        {2,1,"minecraft:snowball"},{3,1,"minecraft:snowball"},
        {5,1,"minecraft:snowball"},{6,1,"minecraft:packed_ice"},
        {8,1,"minecraft:suspicious_stew"},{11,1,"minecraft:snowball"},
        {14,1,"minecraft:suspicious_stew"},{18,1,"minecraft:suspicious_stew"},
        {19,1,"minecraft:suspicious_stew"},{20,1,"minecraft:suspicious_stew"},
        {21,1,"minecraft:packed_ice"},{22,1,"minecraft:suspicious_stew"},
        {23,1,"minecraft:packed_ice"},{24,1,"minecraft:snowball"},
        {26,1,"minecraft:packed_ice"}
    };
    uint32_t inferredStewSeed=0;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_19_0,1,196,-276,0,&inferredStewSeed)==BEDROCK_OK);
    CHECK(inferredStewSeed==UINT32_C(543307791));
    CHECK(generateBedrockAncientCityPartialInventoryWithContextModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,inferredStewSeed,1,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(stewChest)/sizeof(*stewChest));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0;
        for(size_t j=0;j<sizeof(stewChest)/sizeof(*stewChest);j++)
            if(stewChest[j].slot==slot) { item=stewChest[j].item;count=stewChest[j].count; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==0);
        CHECK((!item && !inventory.slots[slot].item) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
        if(item && strcmp(item,"minecraft:suspicious_stew")==0)
            CHECK(inventory.slots[slot].stewEffectApplied && inventory.slots[slot].stewEffectId==0);
    }
    BedrockLootInventory savedStewInventory=inventory;
    CHECK(generateBedrockAncientCityPartialInventoryWithContextModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,inferredStewSeed,2,&inventory)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&inventory,&savedStewInventory,sizeof(inventory))==0);
    /* Opened ice-box chest (3225,-50,-4462), saved seed 177918990. */
    static const struct { int slot,count,data; const char *item; } stewChest3[]={
        {1,1,0,"minecraft:packed_ice"},{5,2,0,"minecraft:packed_ice"},
        {7,4,0,"minecraft:packed_ice"},{8,1,3,"minecraft:suspicious_stew"},
        {11,1,0,"minecraft:packed_ice"},{15,4,0,"minecraft:packed_ice"},
        {18,1,3,"minecraft:suspicious_stew"},{23,1,0,"minecraft:packed_ice"},
        {24,1,0,"minecraft:packed_ice"},{25,1,0,"minecraft:packed_ice"},
        {26,1,3,"minecraft:suspicious_stew"}
    };
    CHECK(generateBedrockAncientCityPartialInventoryWithContextModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,UINT32_C(177918990),1,&inventory)==BEDROCK_OK);
    BedrockLootInventory standardStew;
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,UINT32_C(177918990),&standardStew)==BEDROCK_OK);
    CHECK(memcmp(&standardStew,&inventory,sizeof(inventory))==0);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,UINT32_C(177918990),&standardStew)==BEDROCK_OK);
    CHECK(memcmp(&standardStew,&inventory,sizeof(inventory))==0);
    CHECK(inventory.occupiedSlots==sizeof(stewChest3)/sizeof(*stewChest3));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0,data=0;
        for(size_t j=0;j<sizeof(stewChest3)/sizeof(*stewChest3);j++)
            if(stewChest3[j].slot==slot)
            { item=stewChest3[j].item;count=stewChest3[j].count;data=stewChest3[j].data; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==data);
        CHECK((!item && !inventory.slots[slot].item) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
        if(item && strcmp(item,"minecraft:suspicious_stew")==0)
            CHECK(inventory.slots[slot].stewEffectApplied && inventory.slots[slot].stewEffectId==3);
    }
    CHECK(generateBedrockAncientCityPartialInventoryWithContextModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,UINT32_C(177918990),0,&inventory)==BEDROCK_OK);
    int noContextStews=0;
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
        if(inventory.slots[slot].item &&
           strcmp(inventory.slots[slot].item,"minecraft:suspicious_stew")==0)
        {
            noContextStews++;
            CHECK(inventory.slots[slot].count==1 && inventory.slots[slot].data==0 &&
                !inventory.slots[slot].stewEffectApplied);
        }
    CHECK(noContextStews==5);
    /* Opened ice-box chest at (-1803,-50,-1853), saved seed 70831195. */
    static const struct { int slot,count; const char *item; } iceChest[]={
        {0,1,"minecraft:packed_ice"},{1,1,"minecraft:packed_ice"},
        {2,1,"minecraft:packed_ice"},{5,1,"minecraft:packed_ice"},
        {6,1,"minecraft:snowball"},{9,1,"minecraft:packed_ice"},
        {10,1,"minecraft:snowball"},{11,1,"minecraft:snowball"},
        {14,5,"minecraft:snowball"},{16,1,"minecraft:baked_potato"},
        {18,5,"minecraft:packed_ice"},{19,1,"minecraft:packed_ice"},
        {21,1,"minecraft:packed_ice"}
    };
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX,70831195,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(iceChest)/sizeof(*iceChest));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0;
        for(size_t j=0;j<sizeof(iceChest)/sizeof(*iceChest);j++)
            if(iceChest[j].slot==slot) { item=iceChest[j].item;count=iceChest[j].count; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==0);
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    /* Opened Swift Sneak chest at (-1678,-50,-1862), seed 733926776. */
    static const struct { int slot,count,data; const char *item; } swiftChest[]={
        {1,1,30,"minecraft:potion"},{2,1,0,"minecraft:coal"},
        {4,1,0,"minecraft:coal"},{8,1,30,"minecraft:potion"},
        {12,2,0,"minecraft:coal"},{14,1,0,"minecraft:sculk_sensor"},
        {15,6,0,"minecraft:coal"},{18,1,0,"minecraft:coal"},
        {23,1,0,"minecraft:enchanted_book"},{24,1,0,"minecraft:coal"},
        {26,1,0,"minecraft:sculk_catalyst"}
    };
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,733926776,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(swiftChest)/sizeof(*swiftChest));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0,data=0;
        for(size_t j=0;j<sizeof(swiftChest)/sizeof(*swiftChest);j++)
            if(swiftChest[j].slot==slot) { item=swiftChest[j].item;count=swiftChest[j].count;data=swiftChest[j].data; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==data);
        CHECK(inventory.slots[slot].enchantmentLevel==(slot==23 ? 1 : 0));
        CHECK(inventory.slots[slot].enchantmentId==(slot==23 ? 37 : 0));
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    static const struct { int slot,count,data; const char *item; } armorChest[]={
        {1,2,0,"minecraft:soul_torch"},{4,1,0,"minecraft:soul_torch"},
        {7,2,0,"minecraft:book"},{8,1,0,"minecraft:book"},
        {9,1,0,"minecraft:disc_fragment_5"},{15,1,0,"minecraft:soul_torch"},
        {16,1,0,"minecraft:diamond_horse_armor"},{17,1,0,"minecraft:iron_leggings"},
        {19,1,30,"minecraft:potion"},{20,1,0,"minecraft:disc_fragment_5"},
        {21,1,0,"minecraft:diamond_horse_armor"},{22,1,0,"minecraft:soul_torch"},
        {24,1,0,"minecraft:book"},{25,1,0,"minecraft:disc_fragment_5"},
        {26,4,0,"minecraft:book"}
    };
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,1907252808,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(armorChest)/sizeof(*armorChest));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0,data=0;
        for(size_t j=0;j<sizeof(armorChest)/sizeof(*armorChest);j++)
            if(armorChest[j].slot==slot) { item=armorChest[j].item;count=armorChest[j].count;data=armorChest[j].data; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==data);
        CHECK(inventory.slots[slot].enchantmentsUnresolved==(slot==17));
        CHECK(inventory.slots[slot].enchantmentInputLevel==(slot==17 ? 20 : 0));
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    BedrockLootInventory partialBefore=inventory;
    /* Opened random-book/hoe chest at (-1714,-50,-1789). An unresolved
     * input book is compared with the observed enchanted book separately. */
    static const struct { int slot,count,data; const char *item; } randomChest[]={
        {0,2,0,"minecraft:glow_berries"},{2,4,0,"minecraft:glow_berries"},
        {3,1,0,"minecraft:book"},{4,1,0,"minecraft:coal"},{5,2,0,"minecraft:coal"},
        {7,1,0,"minecraft:coal"},{8,1,0,"minecraft:coal"},{9,1,0,"minecraft:book"},
        {10,1,0,"minecraft:disc_fragment_5"},{11,1,0,"minecraft:coal"},
        {12,1,0,"minecraft:music_disc_cat"},{13,2,0,"minecraft:coal"},
        {14,1,30,"minecraft:potion"},{15,3,0,"minecraft:coal"},
        {16,1,0,"minecraft:diamond_hoe"},{17,6,0,"minecraft:glow_berries"},
        {18,1,0,"minecraft:disc_fragment_5"},{19,1,0,"minecraft:echo_shard"},
        {21,4,0,"minecraft:book"},{22,1,30,"minecraft:potion"},
        {23,1,30,"minecraft:potion"},{24,1,0,"minecraft:glow_berries"},
        {25,1,0,"minecraft:coal"},{26,9,0,"minecraft:coal"}
    };
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,1043008549,&inventory)==BEDROCK_OK);
    CHECK(inventory.occupiedSlots==sizeof(randomChest)/sizeof(*randomChest));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0,data=0;
        for(size_t j=0;j<sizeof(randomChest)/sizeof(*randomChest);j++)
            if(randomChest[j].slot==slot) { item=randomChest[j].item;count=randomChest[j].count;data=randomChest[j].data; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==data);
        CHECK(inventory.slots[slot].itemIdentityUnresolved==(slot==9));
        CHECK(inventory.slots[slot].enchantmentsUnresolved==(slot==9 || slot==16));
        CHECK(inventory.slots[slot].itemDamage==(slot==16 ? 18 : 0));
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,1801863345,&inventory)==BEDROCK_OK);
    /* Opened chest at (-1669,-50,-1849). The two observed enchanted books
     * remain input books in this partial result, with identity unresolved. */
    static const struct { int slot,count; const char *item; } randomChest2[]={
        {1,1,"minecraft:echo_shard"},{2,1,"minecraft:amethyst_shard"},
        {3,1,"minecraft:diamond_hoe"},{4,1,"minecraft:bone"},
        {9,1,"minecraft:saddle"},{10,1,"minecraft:book"},
        {11,1,"minecraft:music_disc_cat"},{12,2,"minecraft:amethyst_shard"},
        {13,1,"minecraft:name_tag"},{14,2,"minecraft:bone"},
        {15,7,"minecraft:amethyst_shard"},{18,3,"minecraft:bone"},
        {19,1,"minecraft:bone"},{20,1,"minecraft:amethyst_shard"},
        {21,1,"minecraft:book"},{24,1,"minecraft:bone"},
        {26,1,"minecraft:echo_shard"}
    };
    CHECK(inventory.occupiedSlots==sizeof(randomChest2)/sizeof(*randomChest2));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0;
        for(size_t j=0;j<sizeof(randomChest2)/sizeof(*randomChest2);j++)
            if(randomChest2[j].slot==slot) { item=randomChest2[j].item;count=randomChest2[j].count; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==0);
        CHECK(inventory.slots[slot].itemIdentityUnresolved==(slot==10 || slot==21));
        CHECK(inventory.slots[slot].enchantmentsUnresolved==(slot==3 || slot==10 || slot==21));
        CHECK(inventory.slots[slot].itemDamage==(slot==3 ? 227 : 0));
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    CHECK(inventory.slots[3].itemDamage==227 && inventory.slots[3].enchantmentsUnresolved);
    CHECK(inventory.slots[10].itemIdentityUnresolved && inventory.slots[21].itemIdentityUnresolved);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,124253520,&inventory)==BEDROCK_OK);
    /* Opened chest at (-1640,-48,-1820), with one unresolved book. */
    static const struct { int slot,count,data; const char *item; } randomChest3[]={
        {1,1,0,"minecraft:name_tag"},{4,1,0,"minecraft:sculk_catalyst"},
        {7,1,0,"minecraft:saddle"},{8,1,0,"minecraft:book"},
        {12,1,0,"minecraft:diamond_hoe"},{14,1,0,"minecraft:diamond_horse_armor"},
        {16,1,0,"minecraft:music_disc_13"},{17,1,30,"minecraft:potion"},
        {18,1,0,"minecraft:sculk_catalyst"},{23,1,0,"minecraft:disc_fragment_5"},
        {24,1,30,"minecraft:potion"}
    };
    CHECK(inventory.occupiedSlots==sizeof(randomChest3)/sizeof(*randomChest3));
    for(int slot=0;slot<BEDROCK_LOOT_CHEST_SLOTS;slot++)
    {
        const char *item=NULL; int count=0,data=0;
        for(size_t j=0;j<sizeof(randomChest3)/sizeof(*randomChest3);j++)
            if(randomChest3[j].slot==slot) { item=randomChest3[j].item;count=randomChest3[j].count;data=randomChest3[j].data; }
        CHECK(inventory.slots[slot].count==count && inventory.slots[slot].data==data);
        CHECK(inventory.slots[slot].itemIdentityUnresolved==(slot==8));
        CHECK(inventory.slots[slot].enchantmentsUnresolved==(slot==8 || slot==12));
        CHECK(inventory.slots[slot].itemDamage==(slot==12 ? 187 : 0));
        CHECK((item==NULL && inventory.slots[slot].item==NULL) ||
            (item && inventory.slots[slot].item && strcmp(item,inventory.slots[slot].item)==0));
    }
    CHECK(inventory.slots[12].itemDamage==187 && inventory.slots[12].enchantmentsUnresolved);
    CHECK(inventory.slots[8].itemIdentityUnresolved);
    inventory=partialBefore;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,3,&inventory)==BEDROCK_OK);
    CHECK(inventory.slots[20].itemIdentityUnresolved && inventory.slots[20].enchantmentsUnresolved);
    CHECK(inventory.slots[20].enchantmentInputLevel==15);
    CHECK(strcmp(inventory.slots[20].item,"minecraft:book")==0);
    inventory=partialBefore;
    CHECK(generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
        BEDROCK_ANCIENT_CITY_CHEST,1907252808,&inventory)==BEDROCK_UNSUPPORTED);
    CHECK(memcmp(&inventory,&partialBefore,sizeof(inventory))==0);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_19_0)==11);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_18_30)==0);
    int totalChests=0, fixed=0, ice=0;
    for(size_t i=0;i<getBedrockAncientCityChestTemplateCount(MCBE_1_19_0);i++)
    {
        const BedrockAncientCityTemplate *t;
        CHECK(getBedrockAncientCityChestTemplate(MCBE_1_19_0,i,&t)==BEDROCK_OK);
        CHECK(t->chestCount>=1 && t->chestCount<=3);
        for(int j=0;j<t->chestCount;j++)
        {
            const BedrockAncientCityChest *c=t->chests+j;
            CHECK(c->pos.x>=0 && c->pos.x<t->sx && c->pos.y>=0 && c->pos.y<t->sy
                && c->pos.z>=0 && c->pos.z<t->sz);
            fixed+=c->lootType==BEDROCK_ANCIENT_CITY_FIXED_GOLDEN_APPLE;
            ice+=c->lootType==BEDROCK_ANCIENT_CITY_ICE_BOX;
            totalChests++;
        }
    }
    CHECK(totalChests==15 && fixed==1 && ice==1);
    BedrockAncientCityTemplatePlacement placed, savedPlacement;
    CHECK(placeBedrockAncientCityChestTemplate(MCBE_1_19_0,0,1,
        (Pos3){100,20,200},&placed)==BEDROCK_OK);
    CHECK(placed.chestCount==1 && placed.chests[0].pos.x==80 &&
        placed.chests[0].pos.y==28 && placed.chests[0].pos.z==209);
    CHECK(placed.min.x==60 && placed.max.x==100 && placed.min.z==200 && placed.max.z==217);
    savedPlacement=placed;
    CHECK(placeBedrockAncientCityChestTemplate(MCBE_1_19_0,0,0,
        (Pos3){INT_MAX,0,0},&placed)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&placed,&savedPlacement,sizeof(placed))==0);
    for (int type=0; type<2; type++)
    {
        const BedrockLootTable *table;
        CHECK(getBedrockAncientCityLootTable(MCBE_1_19_0,type,&table)==BEDROCK_OK);
        CHECK(table->poolCount==1);
        const BedrockLootPool *pool=table->pools;
        CHECK(pool->entryCount==(type ? 5u : 28u));
        CHECK(pool->totalWeight==(type ? 9 : 86));
        int total=0,accepted=0,rejected=0;
        for(size_t i=0;i<pool->entryCount;i++) total+=pool->entries[i].weight;
        CHECK(total==pool->totalWeight);
        for(uint32_t seed=0;seed<256;seed++)
        {
            BedrockRandom rng,before;
            BedrockLootResult result,saved;
            bedrockSetSeed(&rng,seed); before=rng;
            memset(&result,0x5a,sizeof(result)); saved=result;
            int status=generateBedrockAncientCityLootModel(MCBE_1_19_0,type,&rng,&result);
            if(status==BEDROCK_UNSUPPORTED)
            {
                rejected++;
                CHECK(memcmp(&rng,&before,sizeof(rng))==0);
                CHECK(memcmp(&result,&saved,sizeof(result))==0);
            }
            else
            {
                CHECK(status==BEDROCK_OK); accepted++;
                CHECK(result.stackCount >= (type ? 4u : 5u) && result.stackCount <= 10);
                bedrockSkip(&before,result.draws);
                CHECK(memcmp(&rng,&before,sizeof(rng))==0);
            }
        }
        CHECK(accepted && (type ? !rejected : rejected));
    }
    return 0;
}

static int testAncientCity120(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_20_0,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2);
    CHECK(table->pools[0].entryCount == 28 && table->pools[0].totalWeight == 86);
    CHECK(table->pools[1].minRolls == 1 && table->pools[1].maxRolls == 1);
    CHECK(table->pools[1].entryCount == 3 && table->pools[1].totalWeight == 80);
    CHECK(!table->pools[1].entries[0].item && table->pools[1].entries[0].weight == 75);
    CHECK(table->pools[1].entries[1].weight == 4 &&
        strcmp(table->pools[1].entries[1].item,
            "minecraft:ward_armor_trim_smithing_template") == 0);
    CHECK(table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_20_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_20_0) == 11);

    /* 1.19 has no trim pool; 1.20 can select empty/ward/silence once. */
    BedrockLootInventory inventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_20_0,
        BEDROCK_ANCIENT_CITY_CHEST, 29, &inventory) == BEDROCK_OK);
    int silence=0, ward=0;
    for (int slot = 0; slot < BEDROCK_LOOT_CHEST_SLOTS; slot++)
    {
        const char *item = inventory.slots[slot].item;
        if (item && strcmp(item,
            "minecraft:silence_armor_trim_smithing_template") == 0) silence++;
        if (item && strcmp(item,
            "minecraft:ward_armor_trim_smithing_template") == 0) ward++;
    }
    CHECK(silence == 1 && ward == 0);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_20_0,
        BEDROCK_ANCIENT_CITY_CHEST, 1, &inventory) == BEDROCK_OK);
    silence = ward = 0;
    for (int slot = 0; slot < BEDROCK_LOOT_CHEST_SLOTS; slot++)
    {
        const char *item = inventory.slots[slot].item;
        if (item && strcmp(item,
            "minecraft:silence_armor_trim_smithing_template") == 0) silence++;
        if (item && strcmp(item,
            "minecraft:ward_armor_trim_smithing_template") == 0) ward++;
    }
    CHECK(silence == 0 && ward == 1);

    /* Opened seed-1 1.20.0.1 chest at (-1741,-44,-1928). Its chunk stream's
     * first draw is 334633487 and each of the 23 occupied slots, including the
     * silence trim and Swift Sneak books, matches the observed inventory. */
    uint32_t lootSeed = 0;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_20_0, 1, -109, -121,
        0, &lootSeed) == BEDROCK_OK);
    CHECK(lootSeed == CITY_1_20_TARGET_SEED);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_20_0,
        BEDROCK_ANCIENT_CITY_CHEST, lootSeed, &inventory) == BEDROCK_OK);
    CHECK(inventory.occupiedSlots ==
        sizeof(city1_20TargetChest)/sizeof(*city1_20TargetChest));
    for (int slot = 0; slot < BEDROCK_LOOT_CHEST_SLOTS; slot++)
    {
        const char *item = NULL; int count = 0, data = 0, enchantId = 0, enchantLevel = 0;
        for (size_t i = 0; i < sizeof(city1_20TargetChest)/sizeof(*city1_20TargetChest); i++)
            if (city1_20TargetChest[i].slot == slot)
            {
                item = city1_20TargetChest[i].item;
                count = city1_20TargetChest[i].count;
                data = city1_20TargetChest[i].data;
                enchantId = city1_20TargetChest[i].enchantId;
                enchantLevel = city1_20TargetChest[i].enchantLevel;
            }
        BedrockLootStack *s = inventory.slots + slot;
        CHECK(s->count == count && s->data == data);
        CHECK(!item ? !s->item : (s->item && strcmp(s->item, item) == 0));
        if (item)
        {
            CHECK(s->enchantmentId == enchantId && s->enchantmentLevel == enchantLevel);
            if (strcmp(item, "minecraft:diamond_leggings") == 0)
            {
                CHECK(s->enchantmentsUnresolved && s->enchantmentInputLevel == 45);
            }
        }
    }

    /* Saved unopened 1.20.0.1 chest positions also match modeled positions.
     * Population offsets 0/3 are the inferred stream positions, not a general
     * city-only offset rule. */
    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_20_0, 1, -5, -5,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 26);
    for (size_t i = 0; i < sizeof(city1_20ObservedChests)/sizeof(*city1_20ObservedChests); i++)
    {
        int matches = 0;
        for (size_t j = 0; j < chestCount; j++)
            if (chests[j].pos.x == city1_20ObservedChests[i].x &&
                chests[j].pos.y == city1_20ObservedChests[i].y &&
                chests[j].pos.z == city1_20ObservedChests[i].z &&
                chests[j].lootType == city1_20ObservedChests[i].lootType) matches++;
        CHECK(matches == 1);
    }
    for (size_t i = 0; i < sizeof(city1_20ChestSeeds)/sizeof(*city1_20ChestSeeds); i++)
    {
        const int x=city1_20ChestSeeds[i].x, z=city1_20ChestSeeds[i].z;
        int cx=x>=0 ? x/16 : -1-((-1-x)/16);
        int cz=z>=0 ? z/16 : -1-((-1-z)/16);
        uint32_t seed = 0;
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_20_0, 1, cx, cz,
            city1_20ChestSeeds[i].offset, &seed) == BEDROCK_OK);
        CHECK(seed == city1_20ChestSeeds[i].seed);
    }
    CHECK(getBedrockAncientCityLootTable(MCBE_1_18_30,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_INVALID_ARGUMENT);
    return 0;
}

static int testAncientCity121(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_21_0,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2 && table->pools[1].entryCount == 3);
    CHECK(table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_21_0,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_21_0) == 11);

    uint32_t lootSeed = 0;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_0, 1, -109, -121,
        0, &lootSeed) == BEDROCK_OK);
    CHECK(lootSeed == CITY_1_21_TARGET_SEED);
    BedrockLootInventory inventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_21_0,
        BEDROCK_ANCIENT_CITY_CHEST, lootSeed, &inventory) == BEDROCK_OK);
    CHECK(inventory.occupiedSlots ==
        sizeof(city1_21TargetChest)/sizeof(*city1_21TargetChest));
    CHECK(inventory.generationDraws == 35 && inventory.slotShuffleDraws == 26 &&
        inventory.itemShuffleDraws == 14);
    for (int slot = 0; slot < BEDROCK_LOOT_CHEST_SLOTS; slot++)
    {
        const char *item = NULL; int count = 0, data = 0, enchantId = 0, enchantLevel = 0;
        for (size_t i = 0; i < sizeof(city1_21TargetChest)/sizeof(*city1_21TargetChest); i++)
            if (city1_21TargetChest[i].slot == slot)
            {
                item = city1_21TargetChest[i].item;
                count = city1_21TargetChest[i].count;
                data = city1_21TargetChest[i].data;
                enchantId = city1_21TargetChest[i].enchantId;
                enchantLevel = city1_21TargetChest[i].enchantLevel;
            }
        BedrockLootStack *s = inventory.slots + slot;
        CHECK(s->count == count && s->data == data);
        CHECK(!item ? !s->item : (s->item && strcmp(s->item, item) == 0));
        if (item)
        {
            CHECK(s->enchantmentId == enchantId && s->enchantmentLevel == enchantLevel);
            if (strcmp(item, "minecraft:diamond_leggings") == 0)
                CHECK(s->enchantmentsUnresolved && s->enchantmentInputLevel == 45);
        }
    }

    /* Opened chest at (-1885,-47,-1821), chunk (-118,-114), offset 0 seed
     * 1449953756; also checks the 1.21 single-stream inventory layout. */
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_0, 1, -118, -114,
        0, &lootSeed) == BEDROCK_OK);
    CHECK(lootSeed == UINT32_C(1449953756));
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_21_0,
        BEDROCK_ANCIENT_CITY_CHEST, lootSeed, &inventory) == BEDROCK_OK);
    CHECK(inventory.occupiedSlots ==
        sizeof(city1_21SecondChest)/sizeof(*city1_21SecondChest));
    CHECK(inventory.generationDraws == 43 && inventory.slotShuffleDraws == 26 &&
        inventory.itemShuffleDraws == 14);
    for (int slot = 0; slot < BEDROCK_LOOT_CHEST_SLOTS; slot++)
    {
        const char *item = NULL; int count = 0, data = 0, enchantId = 0, enchantLevel = 0;
        for (size_t i = 0; i < sizeof(city1_21SecondChest)/sizeof(*city1_21SecondChest); i++)
            if (city1_21SecondChest[i].slot == slot)
            {
                item = city1_21SecondChest[i].item;
                count = city1_21SecondChest[i].count;
                data = city1_21SecondChest[i].data;
                enchantId = city1_21SecondChest[i].enchantId;
                enchantLevel = city1_21SecondChest[i].enchantLevel;
            }
        BedrockLootStack *s = inventory.slots + slot;
        CHECK(s->count == count && s->data == data);
        CHECK(!item ? !s->item : (s->item && strcmp(s->item, item) == 0));
        if (item)
            CHECK(s->enchantmentId == enchantId && s->enchantmentLevel == enchantLevel);
    }

    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_21_0, 1, -5, -5,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 26);
    for (size_t i = 0; i < sizeof(city1_21ObservedChests)/sizeof(*city1_21ObservedChests); i++)
    {
        int matches = 0;
        for (size_t j = 0; j < chestCount; j++)
            if (chests[j].pos.x == city1_21ObservedChests[i].x &&
                chests[j].pos.y == city1_21ObservedChests[i].y &&
                chests[j].pos.z == city1_21ObservedChests[i].z &&
                chests[j].lootType == city1_21ObservedChests[i].lootType) matches++;
        CHECK(matches == 1);
    }
    for (size_t i = 0; i < sizeof(city1_21ChestSeeds)/sizeof(*city1_21ChestSeeds); i++)
    {
        const int x=city1_21ChestSeeds[i].x, z=city1_21ChestSeeds[i].z;
        int cx=x>=0 ? x/16 : -1-((-1-x)/16);
        int cz=z>=0 ? z/16 : -1-((-1-z)/16);
        uint32_t seed = 0;
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_0, 1, cx, cz,
            city1_21ChestSeeds[i].offset, &seed) == BEDROCK_OK);
        CHECK(seed == city1_21ChestSeeds[i].seed);
    }
    return 0;
}

static int checkCityInventory(const BedrockAncientCityObservedSlot *expected,
    size_t expectedCount, const BedrockLootInventory *inventory)
{
    if (inventory->occupiedSlots != expectedCount) return 0;
    for (int slot = 0; slot < BEDROCK_LOOT_CHEST_SLOTS; slot++)
    {
        const char *item = NULL; int count = 0, data = 0, enchantId = 0, enchantLevel = 0;
        for (size_t i = 0; i < expectedCount; i++)
            if (expected[i].slot == slot)
            {
                item = expected[i].item;
                count = expected[i].count;
                data = expected[i].data;
                enchantId = expected[i].enchantId;
                enchantLevel = expected[i].enchantLevel;
            }
        const BedrockLootStack *s = inventory->slots + slot;
        if (s->count != count || s->data != data) return 0;
        if (!item)
        {
            if (s->item) return 0;
        }
        else
        {
            if (!s->item || strcmp(s->item, item) != 0) return 0;
            if (s->enchantmentId != enchantId ||
                s->enchantmentLevel != enchantLevel) return 0;
        }
    }
    return 1;
}

static int testAncientCity12190(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_21_90,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2);
    CHECK(table->pools[0].entryCount == 28 &&
        table->pools[0].totalWeight == 86);
    const BedrockLootEntry *leather = table->pools[0].entries + 8;
    CHECK(strcmp(leather->item, "minecraft:leather") == 0 &&
        leather->weight == 2 && leather->minCount == 1 &&
        leather->maxCount == 5 &&
        leather->functions == BEDROCK_LOOT_SET_COUNT);
    const BedrockLootEntry *potion = table->pools[0].entries + 22;
    CHECK(strcmp(potion->item, "minecraft:potion") == 0 &&
        potion->minCount == 1 && potion->maxCount == 3 &&
        (potion->functions & BEDROCK_LOOT_SET_POTION));
    CHECK(table->pools[1].entryCount == 3 &&
        table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_21_90,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_21_90) == 11);

    uint32_t lootSeed = 0;
    BedrockLootInventory inventory;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_90, 6754, 653, 183,
        0, &lootSeed) == BEDROCK_OK);
    CHECK(lootSeed == CITY_1_21_90_TARGET_SEED);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_21_90,
        BEDROCK_ANCIENT_CITY_CHEST, lootSeed, &inventory) == BEDROCK_OK);
    CHECK(checkCityInventory(city1_21_90TargetChest,
        sizeof(city1_21_90TargetChest)/sizeof(*city1_21_90TargetChest),
        &inventory));

    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_90, 6754, -713, 60,
        0, &lootSeed) == BEDROCK_OK);
    CHECK(lootSeed == CITY_1_21_90_POTION_SEED);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_21_90,
        BEDROCK_ANCIENT_CITY_CHEST, lootSeed, &inventory) == BEDROCK_OK);
    CHECK(checkCityInventory(city1_21_90PotionLeatherChest,
        sizeof(city1_21_90PotionLeatherChest)/sizeof(*city1_21_90PotionLeatherChest),
        &inventory));

    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_21_90, 6754, 27, 7,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 17);
    for (size_t i = 0; i < sizeof(city1_21_90ChestSeeds)/sizeof(*city1_21_90ChestSeeds); i++)
    {
        const int x = city1_21_90ChestSeeds[i].x, z = city1_21_90ChestSeeds[i].z;
        int cx = x >= 0 ? x/16 : -1-((-1-x)/16);
        int cz = z >= 0 ? z/16 : -1-((-1-z)/16);
        uint32_t seed = 0;
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_90, 6754,
            cx, cz, 0, &seed) == BEDROCK_OK);
        CHECK(seed == city1_21_90ChestSeeds[i].seed);
    }
    return 0;
}

static int testAncientCity121130(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_21_130,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2 &&
        table->pools[0].entryCount == 28 &&
        table->pools[0].totalWeight == 86 &&
        strcmp(table->pools[0].entries[8].item, "minecraft:leather") == 0 &&
        table->pools[0].entries[8].maxCount == 5 &&
        (table->pools[0].entries[22].functions & BEDROCK_LOOT_SET_POTION));
    CHECK(table->pools[1].entryCount == 3 &&
        table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_21_130,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_21_130) == 11);

    uint32_t lootSeed = 0;
    BedrockLootInventory inventory;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_130, 89, -371, -150,
        0, &lootSeed) == BEDROCK_OK);
    CHECK(lootSeed == CITY_1_21_130_TARGET_SEED);
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_21_130,
        BEDROCK_ANCIENT_CITY_CHEST, lootSeed, &inventory) == BEDROCK_OK);
    CHECK(checkCityInventory(city1_21_130TargetChest,
        sizeof(city1_21_130TargetChest)/sizeof(*city1_21_130TargetChest),
        &inventory));

    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_21_130, 89, -16, -7,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 22);
    for (size_t i = 0; i < sizeof(city1_21_130ObservedChests)/sizeof(*city1_21_130ObservedChests); i++)
    {
        int matches = 0;
        for (size_t j = 0; j < chestCount; j++)
            if (chests[j].pos.x == city1_21_130ObservedChests[i].x &&
                chests[j].pos.y == city1_21_130ObservedChests[i].y &&
                chests[j].pos.z == city1_21_130ObservedChests[i].z &&
                chests[j].lootType == city1_21_130ObservedChests[i].lootType) matches++;
        CHECK(matches == 1);
    }
    for (size_t i = 0; i < sizeof(city1_21_130ChestSeeds)/sizeof(*city1_21_130ChestSeeds); i++)
    {
        const int x = city1_21_130ChestSeeds[i].x, z = city1_21_130ChestSeeds[i].z;
        int cx = x >= 0 ? x/16 : -1-((-1-x)/16);
        int cz = z >= 0 ? z/16 : -1-((-1-z)/16);
        uint32_t seed = 0;
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_21_130, 89,
            cx, cz, 0, &seed) == BEDROCK_OK);
        CHECK(seed == city1_21_130ChestSeeds[i].seed);
    }
    return 0;
}

static int testAncientCity12610(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_26_10,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2);
    CHECK(table->pools[0].entryCount == 27 &&
        table->pools[0].totalWeight == 84);
    CHECK(strcmp(table->pools[0].entries[4].item, "minecraft:diamond_hoe") == 0);
    CHECK(strcmp(table->pools[0].entries[7].item, "minecraft:leather") == 0 &&
        table->pools[0].entries[7].maxCount == 5);
    CHECK(strcmp(table->pools[0].entries[11].item, "minecraft:book") == 0 &&
        table->pools[0].entries[11].weight == 3);
    CHECK(strcmp(table->pools[0].entries[21].item, "minecraft:potion") == 0 &&
        (table->pools[0].entries[21].functions & BEDROCK_LOOT_SET_POTION));
    /* name_tag was removed in 1.26.10. */
    for (size_t i = 0; i < table->pools[0].entryCount; i++)
        CHECK(!table->pools[0].entries[i].item ||
            strcmp(table->pools[0].entries[i].item, "minecraft:name_tag") != 0);
    CHECK(table->pools[1].entryCount == 3 &&
        table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_26_10,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_26_10) == 11);

    /* The saved seed is at population offset 532 for chunk (-300,-454). */
    uint32_t seed = 0;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_26_10, 45,
        -300, -454, 532, &seed) == BEDROCK_OK);
    CHECK(seed == CITY_1_26_10_TARGET_SEED);
    BedrockLootInventory inventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_26_10,
        BEDROCK_ANCIENT_CITY_CHEST, CITY_1_26_10_TARGET_SEED,
        &inventory) == BEDROCK_OK);
    CHECK(checkCityInventory(city1_26_10TargetChest,
        sizeof(city1_26_10TargetChest)/sizeof(*city1_26_10TargetChest),
        &inventory));

    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_26_10, 45, -13, -19,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 23);
    for (size_t i = 0; i < sizeof(city1_26_10ObservedChests)/sizeof(*city1_26_10ObservedChests); i++)
    {
        int matches = 0;
        for (size_t j = 0; j < chestCount; j++)
            if (chests[j].pos.x == city1_26_10ObservedChests[i].x &&
                chests[j].pos.y == city1_26_10ObservedChests[i].y &&
                chests[j].pos.z == city1_26_10ObservedChests[i].z &&
                chests[j].lootType == city1_26_10ObservedChests[i].lootType) matches++;
        CHECK(matches == 1);
    }
    return 0;
}

static int testAncientCity12630(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_26_30,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2);
    CHECK(table->pools[0].entryCount == 27 &&
        table->pools[0].totalWeight == 84);
    CHECK(strcmp(table->pools[0].entries[4].item, "minecraft:diamond_hoe") == 0);
    CHECK(strcmp(table->pools[0].entries[11].item, "minecraft:book") == 0 &&
        table->pools[0].entries[11].weight == 3);
    CHECK(table->pools[1].entryCount == 3 &&
        table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_26_30,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_26_30) == 11);

    /* The opened target chest at (4417,-49,3488), chunk (276,218), matches
     * population offset 509 and the 1.26.30 roll-before-bonus pool order. */
    uint32_t seed = 0;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_26_30, 98,
        276, 218, 509, &seed) == BEDROCK_OK);
    CHECK(seed == CITY_1_26_30_TARGET_SEED);
    BedrockLootInventory inventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_26_30,
        BEDROCK_ANCIENT_CITY_CHEST, CITY_1_26_30_TARGET_SEED,
        &inventory) == BEDROCK_OK);
    CHECK(checkCityInventory(city1_26_30TargetChest,
        sizeof(city1_26_30TargetChest)/sizeof(*city1_26_30TargetChest),
        &inventory));

    /* The same seed under 1.26.10 uses the older float-before-rolls order
     * and therefore generates a different inventory. */
    BedrockLootInventory oldInventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_26_10,
        BEDROCK_ANCIENT_CITY_CHEST, CITY_1_26_30_TARGET_SEED,
        &oldInventory) == BEDROCK_OK);
    CHECK(oldInventory.occupiedSlots == 14);
    CHECK(oldInventory.occupiedSlots != inventory.occupiedSlots);

    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_26_30, 98, 11, 9,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 30);
    for (size_t i = 0; i < sizeof(city1_26_30ObservedChests)/sizeof(*city1_26_30ObservedChests); i++)
    {
        int matches = 0;
        for (size_t j = 0; j < chestCount; j++)
            if (chests[j].pos.x == city1_26_30ObservedChests[i].x &&
                chests[j].pos.y == city1_26_30ObservedChests[i].y &&
                chests[j].pos.z == city1_26_30ObservedChests[i].z &&
                chests[j].lootType == city1_26_30ObservedChests[i].lootType) matches++;
        CHECK(matches == 1);
    }
    for (size_t i = 0; i < sizeof(city1_26_30ChestSeeds)/sizeof(*city1_26_30ChestSeeds); i++)
    {
        const int x = city1_26_30ChestSeeds[i].x, z = city1_26_30ChestSeeds[i].z;
        int cx = x >= 0 ? x/16 : -1-((-1-x)/16);
        int cz = z >= 0 ? z/16 : -1-((-1-z)/16);
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_26_30, 98,
            cx, cz, 0, &seed) == BEDROCK_OK);
        CHECK(seed == city1_26_30ChestSeeds[i].seed);
    }
    return 0;
}

static int testAncientCity12650(void)
{
    const BedrockLootTable *table;
    CHECK(getBedrockAncientCityLootTable(MCBE_1_26_50,
        BEDROCK_ANCIENT_CITY_CHEST, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 2);
    CHECK(table->pools[0].entryCount == 27 &&
        table->pools[0].totalWeight == 84);
    CHECK(strcmp(table->pools[0].entries[4].item, "minecraft:diamond_hoe") == 0);
    CHECK(strcmp(table->pools[0].entries[11].item, "minecraft:book") == 0 &&
        table->pools[0].entries[11].weight == 3);
    CHECK(strcmp(table->pools[0].entries[21].item, "minecraft:potion") == 0 &&
        (table->pools[0].entries[21].functions & BEDROCK_LOOT_SET_POTION));
    CHECK(table->pools[1].entryCount == 3 &&
        table->pools[1].entries[2].weight == 1 &&
        strcmp(table->pools[1].entries[2].item,
            "minecraft:silence_armor_trim_smithing_template") == 0);
    CHECK(getBedrockAncientCityLootTable(MCBE_1_26_50,
        BEDROCK_ANCIENT_CITY_ICE_BOX, &table) == BEDROCK_OK);
    CHECK(table->poolCount == 1 && table->pools[0].entryCount == 5);
    CHECK(getBedrockAncientCityChestTemplateCount(MCBE_1_26_50) == 11);

    /* The opened target chest at (-4852,-47,1660), chunk (-304,103), matches
     * population offset 1 and the 1.26.30+ roll-before-bonus pool order. Its
     * chunk's earlier modeled city chest retains offset-0 seed 325051378. */
    uint32_t seed = 0;
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_26_50, 14,
        -304, 103, 1, &seed) == BEDROCK_OK);
    CHECK(seed == CITY_1_26_50_TARGET_SEED);
    CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_26_50, 14,
        -304, 103, 0, &seed) == BEDROCK_OK);
    CHECK(seed == UINT32_C(325051378));
    BedrockLootInventory inventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_26_50,
        BEDROCK_ANCIENT_CITY_CHEST, CITY_1_26_50_TARGET_SEED,
        &inventory) == BEDROCK_OK);
    CHECK(checkCityInventory(city1_26_50TargetChest,
        sizeof(city1_26_50TargetChest)/sizeof(*city1_26_50TargetChest),
        &inventory));
    CHECK(inventory.slots[10].enchantmentsUnresolved &&
        inventory.slots[10].enchantmentInputLevel >= 20 &&
        inventory.slots[10].enchantmentInputLevel <= 39);

    /* The same seed under 1.26.10 uses the older float-before-rolls order
     * and therefore generates a different inventory. */
    BedrockLootInventory oldInventory;
    CHECK(generateBedrockAncientCityPartialInventoryModel(MCBE_1_26_10,
        BEDROCK_ANCIENT_CITY_CHEST, CITY_1_26_50_TARGET_SEED,
        &oldInventory) == BEDROCK_OK);
    CHECK(oldInventory.occupiedSlots != inventory.occupiedSlots);

    BedrockAncientCityChestPrediction chests[64]; size_t chestCount = 0;
    CHECK(getBedrockAncientCityChestsModel(MCBE_1_26_50, 14, -13, 4,
        chests, 64, &chestCount) == BEDROCK_OK);
    CHECK(chestCount == 30);
    int targetMatches = 0;
    for (size_t i = 0; i < sizeof(city1_26_50ObservedChests)/sizeof(*city1_26_50ObservedChests); i++)
    {
        int matches = 0;
        for (size_t j = 0; j < chestCount; j++)
            if (chests[j].pos.x == city1_26_50ObservedChests[i].x &&
                chests[j].pos.y == city1_26_50ObservedChests[i].y &&
                chests[j].pos.z == city1_26_50ObservedChests[i].z &&
                chests[j].lootType == city1_26_50ObservedChests[i].lootType) matches++;
        CHECK(matches == 1);
    }
    for (size_t j = 0; j < chestCount; j++)
        if (chests[j].pos.x == -4852 && chests[j].pos.y == -47 &&
            chests[j].pos.z == 1660 && chests[j].earlierCityChests == 1)
            targetMatches++;
    CHECK(targetMatches == 1);
    for (size_t i = 0; i < sizeof(city1_26_50ChestSeeds)/sizeof(*city1_26_50ChestSeeds); i++)
    {
        const int x = city1_26_50ChestSeeds[i].x, z = city1_26_50ChestSeeds[i].z;
        int cx = x >= 0 ? x/16 : -1-((-1-x)/16);
        int cz = z >= 0 ? z/16 : -1-((-1-z)/16);
        CHECK(getBedrockAncientCityChestSeedModel(MCBE_1_26_50, 14,
            cx, cz, city1_26_50ChestSeeds[i].offset, &seed) == BEDROCK_OK);
        CHECK(seed == city1_26_50ChestSeeds[i].seed);
    }
    return 0;
}

int main(void)
{
    CHECK(testAncientCity()==0);
    CHECK(testAncientCity120()==0);
    CHECK(testAncientCity121()==0);
    CHECK(testAncientCity12190()==0);
    CHECK(testAncientCity121130()==0);
    CHECK(testAncientCity12610()==0);
    CHECK(testAncientCity12630()==0);
    CHECK(testAncientCity12650()==0);
    CHECK(testAssets()==0);
    CHECK(testTreasureModel()==0);
    CHECK(testOpenedGameChest()==0);
    CHECK(testInventoryModel()==0);
    CHECK(testSupplyModel()==0);
    CHECK(testMapModel()==0);
    CHECK(testOpenedMapChest()==0);
    CHECK(testErrors()==0);
    puts("Bedrock shipwreck tables match assets; corrected treasure model matches all 27 saved game slots; broader game parity remains pending.");
    return 0;
}
