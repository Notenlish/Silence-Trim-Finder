#include "bedrock_shipwreck.h"
#include "bedrock_mineshaft.h"
#include "bedrock_stronghold.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_shipwreck_layout_fixtures.h"
#include "bedrock_shipwreck_chest_observations.h"
#include "bedrock_shipwreck_marker_fixtures.h"

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c); return 1; \
} } while (0)
static int same(Pos3 a,Pos3 b) { return a.x==b.x && a.y==b.y && a.z==b.z; }

static int testMarkerOrder(void)
{
    int reordered=0;
    for(size_t i=0;i<sizeof(shipwreckMarkerFixtures)/sizeof(*shipwreckMarkerFixtures);i++)
    {
        BedrockShipwreckMarkerOrder out;
        CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,
            shipwreckMarkerFixtures[i].markers,shipwreckMarkerFixtures[i].count,&out)==BEDROCK_OK);
        CHECK(out.count==shipwreckMarkerFixtures[i].count);
        CHECK(memcmp(out.indices,shipwreckMarkerFixtures[i].order,sizeof(out.indices))==0);
        for(int j=0;j<out.count;j++) reordered+=out.indices[j]!=j;
        // Inputs may share result storage: the model must finish reading first.
        union { Pos3 markers[3]; BedrockShipwreckMarkerOrder result; } overlapping;
        memcpy(overlapping.markers,shipwreckMarkerFixtures[i].markers,sizeof(overlapping.markers));
        CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,overlapping.markers,
            out.count,&overlapping.result)==BEDROCK_OK);
        CHECK(overlapping.result.count==out.count);
        CHECK(memcmp(overlapping.result.indices,out.indices,sizeof(out.indices))==0);
    }
    CHECK(reordered>0);
    BedrockShipwreckMarkerOrder out;memset(&out,0xa5,sizeof(out));
    unsigned char saved[sizeof(out)];memcpy(saved,&out,sizeof(out));
    const Pos3 duplicate[3]={{1,2,3},{4,5,6},{1,2,3}};
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_UNDEF,NULL,0,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,NULL,-1,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,duplicate,4,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,NULL,1,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,duplicate,3,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,NULL,0,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(saved,&out,sizeof(out))==0);
    CHECK(getBedrockShipwreckMarkerOrderModel(MCBE_1_18_30,NULL,0,&out)==BEDROCK_OK);
    CHECK(out.count==0 && !out.indices[0] && !out.indices[1] && !out.indices[2]);
    return 0;
}

static int testTemplateRng(void)
{
    // Independently step the external stream, including a twist boundary.
    for(int count=0;count<=3;count++) for(int skip=0;skip<=623;skip+=623)
    {
        BedrockRandom rng,expected;bedrockSetSeed(&rng,42);
        bedrockSkip(&rng,skip);expected=rng;
        unsigned palette=bedrockNextUInt(&expected)%9;
        uint32_t seeds[3]={0};
        for(int i=0;i<count;i++) seeds[i]=bedrockNextUInt(&expected)>>1;
        BedrockShipwreckTemplateRng out;
        CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,count,&rng,&out)==BEDROCK_OK);
        CHECK(out.woodPalette==(int)palette && out.provisionalSeedCount==count);
        CHECK(out.draws==(uint32_t)(1+count));
        CHECK(memcmp(seeds,out.provisionalSeeds,sizeof(seeds))==0);
        CHECK(memcmp(&expected,&rng,sizeof(rng))==0);
    }
    BedrockRandom rng,before;bedrockSetSeed(&rng,1);before=rng;
    BedrockShipwreckTemplateRng out;memset(&out,0xa5,sizeof(out));
    unsigned char saved[sizeof(out)];memcpy(saved,&out,sizeof(out));
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_UNDEF,2,&rng,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,-1,&rng,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,4,&rng,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,2,NULL,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,2,&rng,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&rng,&before,sizeof(rng))==0 && memcmp(&out,saved,sizeof(out))==0);
    rng.index=625;
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,2,&rng,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index==625 && memcmp(&out,saved,sizeof(out))==0);
    return 0;
}

static int testPlacementStages(void)
{
    // NumPy MT19937 words cross-checked with the installed native resource
    // order, not with the catalog enum order. These are model fixtures.
    static const struct { uint32_t seed; int rotation; const char *sunken,*beached; } cases[]={
        {0,0,"swupsidedownbackhalfdegraded","swsidewaysbackhalfdegraded"},
        {1,1,"swupsidedownbackhalfdegraded","swsidewaysbackhalf"},
        {2,0,"swsidewaysbackhalfdegraded","swrightsideupfulldegraded"},
        {3,2,"swrightsideupfull","swsidewaysfronthalf"},
        {42,2,"swsidewaysbackhalfdegraded","swsidewaysbackhalf"},
        {1609374607,1,"swrightsideupbackhalf","swwithmast"},
    };
    for(size_t i=0;i<sizeof(cases)/sizeof(*cases);i++)
        for(int beach=0;beach<2;beach++)
        {
            BedrockRandom rng;bedrockSetSeed(&rng,cases[i].seed);
            BedrockShipwreckSelection out;
            CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,beach,&rng,&out)==BEDROCK_OK);
            const BedrockShipwreckTemplate *info;
            CHECK(getBedrockShipwreckTemplate(MCBE_1_18_30,out.templateId,&info)==BEDROCK_OK);
            CHECK(strcmp(info->name+strlen("shipwreck/"),beach?cases[i].beached:cases[i].sunken)==0);
            CHECK(out.rotation==cases[i].rotation && out.draws==(uint32_t)(2+beach));
        }
    unsigned templates[2]={0},rotations[2]={0};int present=0,removed=0;
    for(uint32_t seed=0;seed<1024;seed++)
    {
        for(int beach=0;beach<2;beach++)
        {
            BedrockRandom rng,before;bedrockSetSeed(&rng,seed);before=rng;
            BedrockShipwreckSelection out;
            CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,beach,&rng,&out)==BEDROCK_OK);
            CHECK(out.templateId>=0 && out.templateId<20 && out.rotation>=0 && out.rotation<4);
            if(beach) CHECK(out.templateId<2 || out.templateId>=8);
            bedrockSkip(&before,out.draws);CHECK(memcmp(&before,&rng,sizeof(rng))==0);
            templates[beach]|=1u<<out.templateId;rotations[beach]|=1u<<out.rotation;
        }
        for(int type=0;type<3;type++) for(int hasChest=0;hasChest<2;hasChest++)
        {
            BedrockRandom rng,expected;bedrockSetSeed(&rng,seed);expected=rng;
            // Independent expectations use fixed MT words, not another call
            // to the API: notably an absent chest still consumes the chance
            // draw for supply/treasure, but an absent map chest consumes none.
            int allow=type==BEDROCK_SHIPWRECK_MAP || bedrockNextUInt(&expected)%10>=5;
            uint32_t expectedSeed=allow && hasChest ? bedrockNextUInt(&expected)>>1 : 0;
            BedrockShipwreckChestSeed out;
            CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,type,hasChest,&rng,&out)==BEDROCK_OK);
            CHECK(out.present==(allow && hasChest) && out.lootSeed==expectedSeed);
            CHECK(out.draws==(uint32_t)((type!=BEDROCK_SHIPWRECK_MAP)+(allow && hasChest)));
            CHECK(memcmp(&expected,&rng,sizeof(rng))==0);
            if(hasChest) { present+=out.present;removed+=!out.present; }
        }
    }
    CHECK(templates[0]==((1u<<20)-1) && templates[1]==(((1u<<20)-1)^(((1u<<6)-1)<<2)));
    CHECK(rotations[0]==15 && rotations[1]==15 && present && removed);
    // Conditional placement stages reproduce saved seeds without an arbitrary
    // skip: two selection words, one wood palette, two seedless placed chests.
    // Earlier structure consumption, placed-chest count and marker order remain
    // inputs; the initial population seed is now independently native-traced.
    uint32_t populationSeed;
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,
        UINT64_C(4294967297),-46,24,&populationSeed)==BEDROCK_OK);
    BedrockRandom rng,before;bedrockSetSeed(&rng,populationSeed);
    BedrockShipwreckSelection selected;
    BedrockShipwreckTemplateRng templateRng;
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,0,&rng,&selected)==BEDROCK_OK);
    CHECK(selected.templateId==BEDROCK_WRECK_RIGHTSIDEUP_BACK && selected.rotation==1);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,2,&rng,&templateRng)==BEDROCK_OK);
    CHECK(templateRng.woodPalette==2 && templateRng.draws==3);
    CHECK(templateRng.provisionalSeeds[0]==UINT32_C(1693334413));
    CHECK(templateRng.provisionalSeeds[1]==UINT32_C(1678671015));
    BedrockShipwreckChestSeed chest;
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,1,&rng,&chest)==BEDROCK_OK);
    CHECK(chest.present && chest.lootSeed==UINT32_C(665211772) && chest.draws==1);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_TREASURE,1,&rng,&chest)==BEDROCK_OK);
    CHECK(chest.present && chest.lootSeed==UINT32_C(1545921123) && chest.draws==2);
    // Three seedless chests and one rejected non-map marker explain the first
    // map offset. This explicit marker-order hypothesis is not game proof of
    // whether supply or treasure is processed first (both use the same gate).
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,
        UINT64_C(1),-12,-9,&populationSeed)==BEDROCK_OK);
    bedrockSetSeed(&rng,populationSeed);
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,0,&rng,&selected)==BEDROCK_OK);
    CHECK(selected.templateId==BEDROCK_WRECK_UPSIDEDOWN_FULL_DEGRADED && selected.rotation==2);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,3,&rng,&templateRng)==BEDROCK_OK);
    CHECK(templateRng.woodPalette==5 && templateRng.draws==4);
    CHECK(templateRng.provisionalSeeds[0]==UINT32_C(1272970036));
    CHECK(templateRng.provisionalSeeds[1]==UINT32_C(1890851485));
    CHECK(templateRng.provisionalSeeds[2]==UINT32_C(1037986646));
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,1,&rng,&chest)==BEDROCK_OK);
    CHECK(!chest.present && chest.draws==1);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_MAP,1,&rng,&chest)==BEDROCK_OK);
    CHECK(chest.present && chest.lootSeed==UINT32_C(1031213336) && chest.draws==1);
    // Third wreck: construct the selected stronghold and execute each
    // intersecting piece's population stages, then the mineshaft corridor.
    // Neither population exit 2949 nor shipwreck entry 3061 is a supplied skip.
    // The linked eligibility list is assumed initialized. Environment masks are
    // derived from saved roofs/floors and height maps; placement-time chunk
    // availability/map stability and full native layout parity remain unverified.
    // From these conditional inputs all named stages and the X/Z
    // geometry agree with the independent supply-chest observation. Y=45 is
    // inferred to fit the saved chest height, not a terrain-height prediction.
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,
        UINT64_C(1),-158,89,&populationSeed)==BEDROCK_OK);
    bedrockSetSeed(&rng,populationSeed);
    BedrockRandom strongConstruction;
    BedrockStrongholdPiece strongPieces[512]; BedrockStrongholdLayout strongLayout;
    CHECK(buildBedrockSelectedStrongholdLayoutModel(MCBE_1_18_30,UINT64_C(1),-158,85,-64,63,
        &strongConstruction,strongPieces,512,&strongLayout)==BEDROCK_OK);
    CHECK(strongLayout.count==122);
    int strongIntersections=0,strongChests=0; uint32_t strongDraws=0;
    for(int i=0;i<strongLayout.count;i++)
    {
        const BedrockStrongholdPiece *piece=strongPieces+i;
        if(piece->max.x < -2528 || piece->min.x > -2513 ||
            piece->max.z < 1424 || piece->min.z > 1439) continue;
        strongIntersections++;
        Pos3 chestPositions[2];int count;
        CHECK(getBedrockStrongholdChestPositionsModel(MCBE_1_18_30,piece,chestPositions,&count)==BEDROCK_OK);
        uint32_t created=0;
        for(int j=0;j<count;j++)
        {
            Pos3 p=chestPositions[j];
            if(p.x < -2528 || p.x > -2513 || p.z < 1424 || p.z > 1439) continue;
            // Successful creation is independently supported by this saved entity.
            CHECK(p.x==-2513 && p.y==-5 && p.z==1436);
            created|=1u<<j;strongChests++;
        }
        BedrockStrongholdPieceRng population;
        CHECK(rollBedrockStrongholdPieceRngModel(MCBE_1_18_30,piece,created,&rng,&population)==BEDROCK_OK);
        strongDraws+=population.draws;
        if(created) CHECK(population.lootSeeds[0]==UINT32_C(554390494));
    }
    CHECK(strongIntersections==10 && strongChests==1 && strongDraws==2949);
    // Construction and population have distinct streams. Derive the start
    // eligibility/construction RNG from the world seed using the native check.
    BedrockRandom construction;
    BedrockMineshaftStart mineStart;
    CHECK(getBedrockMineshaftStartModel(MCBE_1_18_30,UINT64_C(1),-156,92,
        &construction,&mineStart)==BEDROCK_OK);
    CHECK(mineStart.eligible && mineStart.seed==UINT32_C(2789127941));
    BedrockMineshaftPiece minePieces[256];BedrockMineshaftLayout mineLayout;
    CHECK(buildBedrockMineshaftLayoutModel(MCBE_1_18_30,(Pos){-2494,1474},-64,63,
        &construction,minePieces,256,&mineLayout)==BEDROCK_OK);
    CHECK(mineLayout.count==113);
    const BedrockMineshaftPiece *corridor=NULL;int intersecting=0;
    for(int i=0;i<mineLayout.count;i++)
    {
        const BedrockMineshaftPiece *piece=minePieces+i;
        if(piece->max.x < -2528 || piece->min.x > -2513 ||
            piece->max.z < 1424 || piece->min.z > 1439) continue;
        intersecting++;
        if(piece->type==BEDROCK_MINE_CORRIDOR) corridor=piece;
        else CHECK(piece->type==BEDROCK_MINE_CROSSING);
    }
    CHECK(intersecting==2 && corridor && corridor->hasRails && !corridor->hasSpider);
    CHECK(corridor->min.y==-8 && corridor->rotation==3);
    const BedrockMineshaftRailEnvironment mineEnv={corridor->sections,12,UINT32_MAX,0xfffc0,0};
    BedrockMineshaftRailRng mineRng;
    CHECK(rollBedrockMineshaftRailCorridorRngModel(MCBE_1_18_30,&mineEnv,&rng,&mineRng)==BEDROCK_OK);
    CHECK(mineRng.draws==112 && mineRng.railRollMask==UINT32_C(0xd0b00));
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,0,&rng,&selected)==BEDROCK_OK);
    CHECK(selected.templateId==BEDROCK_WRECK_SIDEWAYS_FRONT_DEGRADED && selected.rotation==1);
    CHECK(rollBedrockShipwreckTemplateRngModel(MCBE_1_18_30,1,&rng,&templateRng)==BEDROCK_OK);
    CHECK(templateRng.woodPalette==1 && templateRng.provisionalSeeds[0]==UINT32_C(1805976676));
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,BEDROCK_SHIPWRECK_SUPPLY,1,&rng,&chest)==BEDROCK_OK);
    CHECK(chest.present && chest.lootSeed==shipwreckChestObservations[3].lootSeed && chest.draws==2);
    Pos candidate;
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30,Shipwreck,1,-7,3,&candidate)==BEDROCK_OK);
    CHECK(candidate.x==-2528 && candidate.z==1424);
    BedrockShipwreckLayout supplyLayout;
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,selected.templateId,selected.rotation,
        (Pos3){candidate.x+15,45,candidate.z},&supplyLayout)==BEDROCK_OK);
    CHECK(supplyLayout.chestCount==1 && supplyLayout.chests[0].lootType==BEDROCK_SHIPWRECK_SUPPLY);
    CHECK(same(supplyLayout.chests[0].pos,shipwreckChestObservations[3].chest));
    before=rng;
    BedrockShipwreckSelection selection;memset(&selection,0xa5,sizeof(selection));
    unsigned char savedSelection[sizeof(selection)];memcpy(savedSelection,&selection,sizeof(selection));
    memset(&chest,0xa5,sizeof(chest));unsigned char savedChest[sizeof(chest)];memcpy(savedChest,&chest,sizeof(chest));
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_UNDEF,0,&rng,&selection)==BEDROCK_INVALID_ARGUMENT);
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,2,&rng,&selection)==BEDROCK_INVALID_ARGUMENT);
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,0,NULL,&selection)==BEDROCK_INVALID_ARGUMENT);
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,0,&rng,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_UNDEF,0,1,&rng,&chest)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,99,1,&rng,&chest)==BEDROCK_UNSUPPORTED);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,0,-1,&rng,&chest)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,0,1,NULL,&chest)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,0,1,&rng,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&before,&rng,sizeof(rng))==0);
    rng.index=625;
    CHECK(selectBedrockShipwreckTemplateModel(MCBE_1_18_30,0,&rng,&selection)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rollBedrockShipwreckChestSeedModel(MCBE_1_18_30,0,1,&rng,&chest)==BEDROCK_INVALID_ARGUMENT);
    CHECK(rng.index==625 && memcmp(savedSelection,&selection,sizeof(selection))==0 && memcmp(savedChest,&chest,sizeof(chest))==0);
    return 0;
}

int main(void)
{
    CHECK(testMarkerOrder()==0);
    CHECK(testTemplateRng()==0);
    CHECK(testPlacementStages()==0);
    unsigned ids=0,rotations=0,loot=0,chestCounts=0;
    for(size_t i=0;i<sizeof(shipwreckLayoutFixtures)/sizeof(*shipwreckLayoutFixtures);i++)
    {
        BedrockShipwreckLayout layout;
        CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,shipwreckLayoutFixtures[i].id,
            shipwreckLayoutFixtures[i].rotation,shipwreckLayoutFixtures[i].origin,&layout)==BEDROCK_OK);
        CHECK(same(layout.origin,shipwreckLayoutFixtures[i].origin));
        CHECK(same(layout.min,shipwreckLayoutFixtures[i].min) && same(layout.max,shipwreckLayoutFixtures[i].max));
        CHECK(layout.chestCount==shipwreckLayoutFixtures[i].count);
        CHECK(layout.rotation==shipwreckLayoutFixtures[i].rotation);
        ids|=1u<<shipwreckLayoutFixtures[i].id;rotations|=1u<<layout.rotation;
        chestCounts|=1u<<layout.chestCount;
        const BedrockShipwreckTemplate *info;
        CHECK(getBedrockShipwreckTemplate(MCBE_1_18_30,shipwreckLayoutFixtures[i].id,&info)==BEDROCK_OK);
        CHECK(layout.templateInfo==info && info->chestCount==layout.chestCount);
        for(int j=0;j<layout.chestCount;j++)
        {
            BedrockShipwreckChest chest=layout.chests[j];
            CHECK(same(chest.pos,shipwreckLayoutFixtures[i].chests[j].pos));
            CHECK(chest.lootType==shipwreckLayoutFixtures[i].chests[j].lootType);
            CHECK(chest.pos.x>=layout.min.x && chest.pos.x<=layout.max.x);
            CHECK(chest.pos.y>=layout.min.y && chest.pos.y<=layout.max.y);
            CHECK(chest.pos.z>=layout.min.z && chest.pos.z<=layout.max.z);
            const BedrockLootTable *table;
            CHECK(getBedrockShipwreckLootTable(MCBE_1_18_30,chest.lootType,&table)==BEDROCK_OK);
            loot|=1u<<chest.lootType;
        }
    }
    CHECK(ids==((1u<<20)-1) && rotations==15 && loot==7 && chestCounts==14);
    // One compatible explicit placement fits the saved map/treasure chests.
    // This does not identify the native variant: other shapes can share the
    // same chest offsets. World-to-template selection remains unimplemented.
    BedrockShipwreckLayout observed;
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,BEDROCK_WRECK_RIGHTSIDEUP_BACK,
        1,(Pos3){-721,46,384},&observed)==BEDROCK_OK);
    CHECK(observed.chestCount==2);
    CHECK(same(observed.chests[0].pos,shipwreckChestObservations[1].chest));
    CHECK(same(observed.chests[1].pos,shipwreckChestObservations[2].chest));
    CHECK(observed.chests[0].lootType==shipwreckChestObservations[1].tableType);
    CHECK(observed.chests[1].lootType==shipwreckChestObservations[2].tableType);
    const BedrockShipwreckTemplate *info;
    CHECK(getBedrockShipwreckTemplate(MCBE_1_18_30,0,&info)==BEDROCK_OK);
    const BedrockShipwreckTemplate *savedInfo=info;
    CHECK(getBedrockShipwreckTemplate(MCBE_UNDEF,0,&info)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockShipwreckTemplate(MCBE_1_18_30,-1,&info)==BEDROCK_UNSUPPORTED);
    CHECK(getBedrockShipwreckTemplate(MCBE_1_18_30,20,&info)==BEDROCK_UNSUPPORTED);
    CHECK(getBedrockShipwreckTemplate(MCBE_1_18_30,0,NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(info==savedInfo);
    BedrockShipwreckLayout layout;
    memset(&layout,0xa5,sizeof(layout));
    unsigned char before[sizeof(layout)];memcpy(before,&layout,sizeof(layout));
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,0,(Pos3){0,0,0},NULL)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,-1,(Pos3){0,0,0},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,4,(Pos3){0,0,0},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,0,(Pos3){INT_MAX,0,0},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,0,(Pos3){0,INT_MAX,0},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,0,(Pos3){0,0,INT_MAX},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,1,(Pos3){INT_MIN,0,0},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,2,(Pos3){0,0,INT_MIN},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_UNDEF,0,0,(Pos3){0,0,0},&layout)==BEDROCK_INVALID_ARGUMENT);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,20,0,(Pos3){0,0,0},&layout)==BEDROCK_UNSUPPORTED);
    CHECK(memcmp(before,&layout,sizeof(layout))==0);
    CHECK(placeBedrockShipwreckTemplate(MCBE_1_18_30,0,0,(Pos3){INT_MIN,INT_MIN,INT_MIN},&layout)==BEDROCK_OK);
    CHECK(same(layout.min,(Pos3){INT_MIN,INT_MIN,INT_MIN}));
    puts("All 20 installed Bedrock shipwreck templates pass 240 bounds/chest transform cases.");
    return 0;
}
