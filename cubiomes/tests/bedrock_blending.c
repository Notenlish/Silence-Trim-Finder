#include "bedrock_noise.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "bedrock_structure_kernel_fixtures.h"
typedef struct StructureGeometryFixture {
    BedrockDensityBox piece; int delta; BedrockDensityBox box;
    int anchor,x,z; uint32_t radius;
} StructureGeometryFixture;
#include "bedrock_structure_geometry_fixtures.h"
typedef struct PieceAdaptationFixture { int x,y,z; uint32_t density,delta; } PieceAdaptationFixture;
#include "bedrock_piece_adaptation_fixtures.h"
typedef struct TerrainSelectionFixture {
    uint64_t seed; int x,y,z,mode; uint32_t density; int selection,update,alternate,ore;
} TerrainSelectionFixture;
#include "bedrock_terrain_selection_fixtures.h"
typedef struct TerrainBlockSample {
    uint32_t density; int selection,update,alternate,ore,block;
} TerrainBlockSample;
typedef struct TerrainBlockFixture {
    uint64_t seed; int x,z; TerrainBlockSample samples[64];
} TerrainBlockFixture;
#include "bedrock_terrain_block_fixtures.h"
typedef struct TerrainVolumeFixture { uint64_t seed;int x,z,firstY,height;uint64_t hash; } TerrainVolumeFixture;
#include "bedrock_terrain_volume_fixtures.h"
typedef struct SubchunkPaletteFixture { int count,bits;uint64_t hash,packedHash,preservedHash;unsigned words; } SubchunkPaletteFixture;
#include "bedrock_subchunk_palette_fixtures.h"
typedef struct VersionParseFixture { const char *text;BedrockHeightVersionModel version;int status; } VersionParseFixture;
#include "bedrock_version_parse_fixtures.h"
typedef struct SurfaceTemperatureFixture {
    uint32_t base,a,b,c,alt;int modifier,y,sea;uint32_t temperature;int cold;
} SurfaceTemperatureFixture;
#include "bedrock_surface_temperature_fixtures.h"
#include "bedrock_temperature_noise_fixtures.h"
#include "bedrock_temperature_simplex_fixtures.h"
#include "bedrock_frozen_noise_fixtures.h"
#include "bedrock_frozen_column_fixtures.h"
#include "bedrock_seeded_frozen_column_fixtures.h"
#include "bedrock_nether_surface_fixtures.h"
#include "bedrock_seeded_nether_surface_fixtures.h"
#include "bedrock_nether_noise_fixtures.h"
#include "bedrock_nether_sample_fixtures.h"
#include "bedrock_capped_surface_fixtures.h"
#include "bedrock_seeded_capped_surface_fixtures.h"
#include "bedrock_mixed_nether_fixtures.h"
#include "bedrock_mesa_bands_fixtures.h"
#include "bedrock_legacy_mesa_bands_fixtures.h"
#include "bedrock_legacy_mesa_noise_fixtures.h"
#include "bedrock_legacy_mesa_column_fixtures.h"
#include "bedrock_mesa_noise_fixtures.h"
#include "bedrock_mesa_column_fixtures.h"
#include "bedrock_seeded_mesa_column_fixtures.h"
#include "bedrock_mixed_overworld_fixtures.h"
#include "bedrock_mixed_overworld_both_fixtures.h"
#include "bedrock_mixed_overworld_steep_fixtures.h"
#include "bedrock_steep_surface_fixtures.h"
#include "bedrock_adjustment_noise_fixtures.h"
#include "bedrock_adjustment_resolver_fixtures.h"
#include "bedrock_biome_lattice_fixtures.h"
#include "bedrock_biome_corner_fixtures.h"
#include "bedrock_surface_provider_fixtures.h"
#include "bedrock_surface_lower_fixtures.h"
#include "tables/bedrock_surface_biome_names_1_18_30.h"
#include "bedrock_capped_noise_fixtures.h"
#include "bedrock_biome_temperature_fixtures.h"


typedef struct SurfaceGridFixture { uint64_t seed; int x,z; uint32_t grid[256]; } SurfaceGridFixture;
#include "bedrock_surface_noise_fixtures.h"
typedef struct SurfaceColumnFixture { int index; uint32_t column[64]; size_t used; } SurfaceColumnFixture;
typedef struct SeededSurfaceColumnFixture {
    int floor,thickness;size_t used;uint32_t column[64],next[4];
} SeededSurfaceColumnFixture;
#include "bedrock_surface_column_fixtures.h"
typedef struct SurfaceChunkColumnFixture { uint64_t hash; int floor,thickness; size_t used; } SurfaceChunkColumnFixture;
#include "bedrock_surface_chunk_fixtures.h"
#include "bedrock_interpolation_fixtures.h"
typedef struct BlockDensityFixture {
    uint64_t seed; int x,z; int16_t bottom,top; uint64_t hash; uint32_t samples[96];
} BlockDensityFixture;
#include "bedrock_block_density_fixtures.h"
typedef struct BaseStoneFixture { uint64_t factory[2],hash; } BaseStoneFixture;
typedef struct BaseStoneSeedFixture { uint64_t seed,factory[2]; } BaseStoneSeedFixture;
#include "bedrock_base_stone_fixtures.h"
typedef struct OreNoiseFixture { uint64_t seed; uint32_t coordinates[3],output[4]; } OreNoiseFixture;
#include "bedrock_ore_noise_fixtures.h"
typedef struct OreSelectorFixture { uint64_t factory[2],hash; int counts[7]; } OreSelectorFixture;
#include "bedrock_ore_selector_fixtures.h"
typedef struct OreGridFixture { uint64_t seed; int x,z; int16_t bias; uint64_t factory[2],hash; } OreGridFixture;
#include "bedrock_ore_grid_fixtures.h"
typedef struct SolidDensityFixture {
    uint64_t seed; int x,z; int16_t bias,top; uint64_t hash;
    uint32_t density[192]; int choices[192];
} SolidDensityFixture;
#include "bedrock_solid_density_fixtures.h"
typedef struct AquiferFixture {
    int y; BedrockAquiferSite sites[3]; uint32_t barrier;
    int level; uint32_t correction; int lava,update;
} AquiferFixture;
#include "bedrock_aquifer_fixtures.h"
typedef struct AquiferSitesFixture { uint64_t factory[2]; int x,y,z; BedrockAquiferPoint output[3]; } AquiferSitesFixture;
#include "bedrock_aquifer_sites_fixtures.h"
typedef struct AquiferStatusFixture { int y; int16_t sea,heights[13]; uint32_t noises[3]; int level,lava; } AquiferStatusFixture;
#include "bedrock_aquifer_status_fixtures.h"
typedef struct AquiferNoiseFixture { uint64_t seed,factory[2]; int x,y,z; uint32_t output[4]; } AquiferNoiseFixture;
#include "bedrock_aquifer_noise_fixtures.h"
typedef struct SeededAquiferFixture {
    uint64_t seed; int x,y,z; int16_t heights[3][13]; int level;
    uint32_t correction; int lava,update;
} SeededAquiferFixture;
#include "bedrock_seeded_aquifer_fixtures.h"
typedef struct PreliminaryHeightFixture { int16_t bottom,top; uint32_t offset,factor; int16_t height; } PreliminaryHeightFixture;
#include "bedrock_preliminary_height_fixtures.h"
typedef struct SeededHeightFixture { uint64_t seed; int x,z,mode; int16_t bottom,top,height; } SeededHeightFixture;
#include "bedrock_seeded_height_fixtures.h"
typedef struct TerrainAquiferFixture { uint64_t seed; int x,y,z,mode,level; uint32_t correction; int lava,update; } TerrainAquiferFixture;
#include "bedrock_terrain_aquifer_fixtures.h"
typedef struct DensityFluidFixture {
    uint32_t cut,adapt,pressure; int y,lava,update,allow; uint32_t density; int selection,needs;
} DensityFluidFixture;
#include "bedrock_density_fluid_fixtures.h"
typedef struct StructureDensityFixture { int x,y,z; uint32_t kernel,bury; } StructureDensityFixture;
#include "bedrock_structure_density_fixtures.h"
typedef struct StructureAdaptationFixture { int x,y,z; uint32_t input,radial,delta; } StructureAdaptationFixture;
#include "bedrock_structure_adaptation_fixtures.h"

typedef struct TerrainPerlinInitFixture {
    uint64_t state[4]; uint32_t offsets[3]; uint8_t permutation[256];
} TerrainPerlinInitFixture;
#include "bedrock_terrain_perlin_init_fixtures.h"
typedef struct TerrainGridFixture {
    uint64_t state[2]; int flags[3]; uint32_t offsets[3],reference,origin[3];
    int size[3]; uint32_t step[3],frequency,initial[30],output[30];
} TerrainGridFixture;
#include "bedrock_terrain_grid_fixtures.h"
typedef struct TerrainStateFixture { uint64_t seed,hash; } TerrainStateFixture;
typedef struct TerrainOctaveFixture {
    uint64_t seed; int group,skip; uint32_t origin[3]; int size[3];
    uint32_t step[3],output[1025];
} TerrainOctaveFixture;
#include "bedrock_terrain_octave_fixtures.h"
typedef struct DensityCombineFixture {
    uint32_t grids[3]; int y; uint32_t fields[3],output;
} DensityCombineFixture;
typedef struct DensityInputsFixture {
    uint64_t seed; int x,z; int16_t bias;
    uint32_t first[1025],second[1025],selector[1025];
} DensityInputsFixture;
#include "bedrock_density_inputs_fixtures.h"
typedef struct JaggedFixture { uint64_t seed; int x,z; uint32_t coefficient,output; } JaggedFixture;
#include "bedrock_jagged_fixtures.h"
typedef struct TerrainColumnFixture { uint64_t seed; int x,z; uint32_t output[10]; } TerrainColumnFixture;
#include "bedrock_terrain_column_fixtures.h"
typedef struct DensityGridFixture {
    uint64_t seed; int x,z; int16_t bias; int mixed;
    uint32_t columns[64][10],density[1025];
} DensityGridFixture;
#include "bedrock_density_grid_fixtures.h"
typedef struct CaveShapeFixture { uint32_t density,scale,terms[7],output; } CaveShapeFixture;
#include "bedrock_cave_shape_fixtures.h"
typedef struct CaveRoughnessFixture { uint64_t seed; uint32_t coordinates[3],output; } CaveRoughnessFixture;
#include "bedrock_cave_roughness_fixtures.h"
typedef struct SpaghettiCombineFixture { uint32_t fields[4],output; } SpaghettiCombineFixture;
#include "bedrock_spaghetti3d_fixtures.h"
typedef struct Spaghetti2DCombineFixture { uint32_t fields[6],output; } Spaghetti2DCombineFixture;
typedef struct Spaghetti2DFixture { uint64_t seed; uint32_t coordinates[3],base,output; } Spaghetti2DFixture;
#include "bedrock_spaghetti2d_fixtures.h"
typedef struct CaveBodyFixture { uint64_t seed; int field; uint32_t coordinates[3],output; } CaveBodyFixture;
#include "bedrock_cave_body_fixtures.h"
typedef struct PillarCombineFixture { uint32_t fields[3],output; } PillarCombineFixture;
#include "bedrock_pillar_fixtures.h"
typedef struct SeededCaveFixture { uint64_t seed; uint32_t coordinates[3]; int16_t bias; uint32_t density,output; } SeededCaveFixture;
typedef struct CaveGridFixture { uint64_t seed; int x,z; int16_t bias; uint32_t output[1025]; } CaveGridFixture;
#include "bedrock_seeded_caves_fixtures.h"
typedef struct DensitySlideFixture { int16_t bottom,top; int index; uint32_t input,output; } DensitySlideFixture;
typedef struct DensityFinishFixture { int16_t bottom,top; uint32_t output[1025]; } DensityFinishFixture;
#include "bedrock_density_slides_fixtures.h"
typedef struct RawDensityFixture { uint64_t seed; int x,z; int16_t bottom,top; int mixed; uint32_t output[1025]; } RawDensityFixture;
#include "bedrock_raw_density_fixtures.h"
typedef struct NoodleFixture { uint64_t seed; uint32_t coordinates[3],density,output[4]; } NoodleFixture;
#include "bedrock_noodle_fixtures.h"
typedef struct NoodleDensityFixture { uint32_t raw; int y; int16_t bias; uint32_t fields[4],output; } NoodleDensityFixture;
#include "bedrock_noodle_density_fixtures.h"

typedef struct BlendFixture { uint32_t parameters[3],weight,height,output[3]; } BlendFixture;
typedef struct DensityBlendFixture { uint32_t density,distance,cached,output; } DensityBlendFixture;
#include "bedrock_blending_fixtures.h"
typedef struct PatchFixture {
    uint32_t corners[8]; int x,z; uint32_t perturbation,output[2];
} PatchFixture;
#include "bedrock_terrain_patch_fixtures.h"
typedef struct BlendingStateFixture { uint64_t seed,hash; } BlendingStateFixture;
typedef struct BlendingNoiseFixture { uint64_t seed; uint32_t x,z,value; } BlendingNoiseFixture;
#include "bedrock_blending_noise_fixtures.h"
typedef struct PatchBuildFixture {
    uint32_t heights[121]; uint8_t present[121]; int found; uint32_t corners[8];
} PatchBuildFixture;
#include "bedrock_patch_build_fixtures.h"
typedef struct PatchConvertFixture {
    uint32_t parameters[3],sample[2]; int16_t bias; uint32_t output[3];
} PatchConvertFixture;
#include "bedrock_patch_convert_fixtures.h"
typedef struct PatchApplyFixture {
    uint64_t seed; int x,z,ox,oz,hasPatch; uint32_t parameters[3],output[3];
} PatchApplyFixture;
#include "bedrock_patch_apply_fixtures.h"

static float number(uint32_t bits) { float value; memcpy(&value,&bits,4); return value; }
static uint32_t bits(float value) { uint32_t result; memcpy(&result,&value,4); return result; }

static int testSurfaceChunk(void)
{
    static BedrockSurfaceBlockFacts facts[256][16];
    static BedrockSurfaceColumnContext contexts[256];
    static uint32_t blocks[256*64],out[256*64],saved[256*64];
    BedrockSurfaceColumnRandomResult results[256],savedResults[256];
    float noise[256];
    const uint32_t types[]={0x53fd8b8,0x53fd928,0x53fd998,0x53fd9a8,0x53fd9c0};
    const uint32_t globals[]={0,3,7,5,6,4,8},pattern[]={1,1,1,0,3,2,4,14,15,13};
    const int depths[]={0,3,10,32767,-32768};
    BedrockSurfaceAdjustment adjustments[]={
        {12,38,{9,UINT32_MAX,UINT32_MAX,12,UINT32_MAX}},
        {20,44,{UINT32_MAX,4,8,UINT32_MAX,3}},
        {32,41,{4,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX}}};
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int n=z*16+x;
        uint32_t *column=blocks+(x*16+z)*64;
        for(int i=0;i<16;i++) facts[n][i].type=i<5?types[i]:(uint32_t)i;
        facts[n][3].materialKind=5;facts[n][12].materialKind=19;facts[n][15].materialKind=20;
        facts[n][13].aboveGapFlag=1;facts[n][4].variant=n%3;
        if(n%13==0) facts[n][11].type=0x53fdc58;
        for(int y=0;y<64;y++) column[y]=n>=64?pattern[(y*13+n*7)%10]:1;
        if(n<64) { for(int y=42;y<64;y++) column[y]=0;column[39]=0;column[30]=3; }
        BedrockSurfaceColumnContext *c=contexts+n;
        c->facts=facts[n];c->stateCount=16;
        const uint32_t materials[]={n%3==0?4:8,n%4==0?4:9,10,11,n%2==0?3:12};
        memcpy(c->materials.states,materials,sizeof(materials));c->materials.depth=depths[n%5];
        if(n%3==1) { c->adjustments=adjustments;c->adjustmentCount=3; }
        c->steepOverride=n%11==0?14:UINT32_MAX;memcpy(c->globals,globals,sizeof(globals));
        c->startY=n%7==0?48:63;c->lowerScanBound=n%4-1;c->seaLevel=n%5==0?-12:40;
        c->cold=n%4<2;c->useSeaLevel=n%3!=0;c->aboveGapUpdates=n%4!=0;
        noise[n]=((n%41)-20)*.75f;
    }
    for(int fixture=0;fixture<2;fixture++)
    {
        BedrockRandom stream,initial;
        if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,fixture?13:-8,fixture?-7:11)) return 1;
        bedrockSkip(&stream,fixture?911:137);initial=stream;
        if(applyBedrockDefaultSurfaceChunkModel(MCBE_1_18_30,contexts,blocks,64,noise,2,&stream,out,results)) return 1;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int n=z*16+x;
            const SurfaceChunkColumnFixture *f=&surfaceChunkFixtures[fixture][n];
            uint64_t h=UINT64_C(14695981039346656037);
            for(int y=0;y<64;y++) h=(h^out[(x*16+z)*64+y])*UINT64_C(1099511628211);
            if(h!=f->hash || results[n].floorDepth!=f->floor || results[n].thickness!=f->thickness
                || results[n].sandDraws!=f->used)
            { fprintf(stderr,"surface chunk %d column %d differs\n",fixture,n);return 1; }
        }
        BedrockRandom finalStream=stream;
        for(int i=0;i<4;i++) if(bedrockNextUInt(&stream)!=surfaceChunkNext[fixture][i]) return 1;
        memcpy(saved,out,sizeof(out));memcpy(savedResults,results,sizeof(results));
        /* A failure in the very last column must roll back all earlier work. */
        stream=initial;contexts[255].startY=64;
        if(applyBedrockDefaultSurfaceChunkModel(MCBE_1_18_30,contexts,blocks,64,noise,2,&stream,out,results)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&stream,&initial,sizeof(stream)) || memcmp(saved,out,sizeof(out))
            || memcmp(savedResults,results,sizeof(results))) return 1;
        contexts[255].startY=63;
        stream=initial;memcpy(out,blocks,sizeof(blocks));
        if(applyBedrockDefaultSurfaceChunkModel(MCBE_1_18_30,contexts,out,64,noise,2,&stream,out,results)
            || memcmp(saved,out,sizeof(out)) || memcmp(&stream,&finalStream,sizeof(stream))) return 1;
        if(applyBedrockDefaultSurfaceChunkModel(MCBE_1_18_30,contexts,blocks,0,noise,2,&stream,out,results)!=BEDROCK_INVALID_ARGUMENT
            || applyBedrockDefaultSurfaceChunkModel(-1,contexts,blocks,64,noise,2,&stream,out,results)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&stream,&finalStream,sizeof(stream))) return 1;
    }
    {
        static BedrockSurfaceColumnContext manual[256];
        static BedrockSurfaceAdjustment selected[256][32];
        const char *biomes[256];int builders[256];
        BedrockSurfaceNamedState registry[]={{{"minecraft:gravel","{}"},8}};
        BedrockSurfaceAdjustmentNoise adjustmentNoise;
        if(initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,1,&adjustmentNoise)) return 1;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++) {
            int n=z*16+x;size_t count=0;
            contexts[n].adjustments=NULL;contexts[n].adjustmentCount=0;
            manual[n]=contexts[n];builders[n]=BEDROCK_BUILDER_DEFAULT;biomes[n]="stone_beach";
            if(resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,biomes[n],&adjustmentNoise,x,0,z,
                manual[n].seaLevel,64,registry,1,selected[n],32,&count)
                || foldBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,&manual[n].materials,selected[n],count,
                    64,manual[n].stateCount,&manual[n].materials)) return 1;
            manual[n].adjustments=selected[n];manual[n].adjustmentCount=count;
        }
        BedrockSurfaceAdjustmentChunkInput input={&adjustmentNoise,biomes,registry,1,0};
        BedrockRandom stream,expectedStream;
        if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,0,0)) return 1;
        expectedStream=stream;
        if(applyBedrockSurfaceChunkWithSteepModel(MCBE_1_18_30,manual,builders,NULL,NULL,NULL,NULL,NULL,
                0,0,blocks,64,noise,2,3,&expectedStream,saved,savedResults)
            || applyBedrockSurfaceChunkWithAdjustmentsModel(MCBE_1_18_30,contexts,builders,NULL,NULL,NULL,NULL,NULL,
                &input,0,0,blocks,64,noise,2,3,&stream,out,results)
            || memcmp(saved,out,sizeof(out)) || memcmp(savedResults,results,sizeof(results))
            || memcmp(&stream,&expectedStream,sizeof(stream))) return 1;
        {
            int ids[256];for(int i=0;i<256;i++) ids[i]=stone_shore;
            if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,0,0)
                || applyBedrockSurfaceChunkWithBiomeAdjustmentsModel(MCBE_1_18_30,ids,contexts,builders,
                    NULL,NULL,NULL,NULL,NULL,&input,0,0,blocks,64,noise,2,3,&stream,out,results)
                || memcmp(saved,out,sizeof(out)) || memcmp(savedResults,results,sizeof(results))
                || memcmp(&stream,&expectedStream,sizeof(stream))) return 1;
        }
        biomes[255]="stony_peaks"; /* This rule needs a missing calcite token. */
        input.samplingY=0;stream=expectedStream;
        /* Force a deterministic late failure independent of the sampled range. */
        contexts[255].adjustmentCount=1;
        if(applyBedrockSurfaceChunkWithAdjustmentsModel(MCBE_1_18_30,contexts,builders,NULL,NULL,NULL,NULL,NULL,
                &input,0,0,blocks,64,noise,2,3,&stream,out,results)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,out,sizeof(out)) || memcmp(savedResults,results,sizeof(results))
            || memcmp(&stream,&expectedStream,sizeof(stream))) return 1;
        {
            BedrockNetherSurfaceBuilder netherBuilders[256]={0};
            BedrockCappedSurfaceColumnResult netherResults[256];
            contexts[255].adjustmentCount=0;biomes[255]="stone_beach";
            for(int i=0;i<256;i++) netherBuilders[i].kind=BEDROCK_BUILDER_DEFAULT;
            if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,0,0)) return 1;
            expectedStream=stream;
            for(int x=0;x<16;x++) for(int z=0;z<16;z++) {
                int i=z*16+x;size_t offset=(size_t)(x*16+z)*64,used=0;
                uint8_t draws[64];BedrockSurfaceColumnContext c=manual[i];
                memcpy(saved+offset,blocks+offset,64*sizeof(*blocks));
                int floor=2+(bedrockNextUInt(&expectedStream)&3),roof=1+bedrockNextInt(&expectedStream,5);
                for(int y=0;y<floor;y++) saved[offset+y]=2;
                for(int y=64-roof;y<64;y++) saved[offset+y]=2;
                c.thickness=(int)(noise[i]*.3333333432674408f+bedrockNextFloat(&expectedStream)*.25f+3);
                BedrockRandom trial=expectedStream;
                for(int y=0;y<64;y++) draws[y]=(uint8_t)bedrockNextInt(&trial,4);
                c.bounded4Draws=draws;c.drawCount=64;
                if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,saved+offset,64,saved+offset,&used)) return 1;
                bedrockSkip(&expectedStream,used);
            }
            if(applyBedrockMixedNetherSurfaceChunkWithAdjustmentsModel(MCBE_1_18_30,netherBuilders,0,0,
                contexts,&input,blocks,64,noise,2,&stream,out,netherResults)
                || memcmp(saved,out,sizeof(out)) || memcmp(&stream,&expectedStream,sizeof(stream))) return 1;
        }
    }
    return 0;
}

static int testSteepSurface(void)
{
    {
        int ids[256];BedrockBiomeTemperatureParameters actual[256],saved[256];
        for(int i=0;i<256;i++) ids[i]=i%3==0?frozen_ocean:i%3==1?deep_frozen_ocean:plains;
        if(getBedrockBiomeTemperatureChunkParametersModel(MCBE_1_18_30,ids,actual)) { fputs("temperature chunk metadata status\n",stderr);return 1; }
        for(int i=0;i<256;i++) {
            const char *name;BedrockBiomeTemperatureParameters expected;
            if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,ids[i],&name)
                || getBedrockBiomeTemperatureParametersModel(MCBE_1_18_30,name,&expected)
                || actual[i].baseTemperature!=expected.baseTemperature
                || actual[i].useFrozenModifier!=(i%3!=2)) { fprintf(stderr,"temperature chunk %d modifier %d\n",i,actual[i].useFrozenModifier);return 1; }
        }
        memcpy(saved,actual,sizeof(saved));ids[255]=-1;
        if(getBedrockBiomeTemperatureChunkParametersModel(MCBE_1_18_30,ids,actual)!=BEDROCK_UNSUPPORTED
            || memcmp(saved,actual,sizeof(saved))) return 1;
    }
    {
        int ids[256];BedrockSurfaceSlopeDirections dirs[256],savedDirs[256];uint32_t materials[256],savedMaterials[256];
        const int biomes[]={plains,frozen_peaks,jagged_peaks,snowy_slopes,stony_peaks};
        BedrockSurfaceNamedState states[]={{{"stone","{}"},7},{{"packed_ice","{}"},8}};
        for(int i=0;i<256;i++) ids[i]=biomes[i%5];
        if(prepareBedrockSteepChunkAssetsModel(MCBE_1_18_30,ids,states,2,dirs,materials)) return 1;
        for(int i=0;i<256;i++) {
            uint32_t expected=i%5==0?UINT32_MAX:i%5==1?8:7;
            if(materials[i]!=expected || dirs[i].north!=(i%5!=0) || dirs[i].east!=(i%5!=0)
                || dirs[i].south || dirs[i].west) return 1;
        }
        memcpy(savedDirs,dirs,sizeof(dirs));memcpy(savedMaterials,materials,sizeof(materials));ids[255]=-1;
        if(prepareBedrockSteepChunkAssetsModel(MCBE_1_18_30,ids,states,2,dirs,materials)!=BEDROCK_UNSUPPORTED
            || memcmp(savedDirs,dirs,sizeof(dirs)) || memcmp(savedMaterials,materials,sizeof(materials))) return 1;
    }
    {
        BedrockGenerator g;BedrockTerrainColumnBlend blends[16]={{0}};int bounds[256],saved[256];
        for(int i=0;i<16;i++) { blends[i].mode=BEDROCK_COLUMN_CONTEXT_CACHED;blends[i].distance=14;blends[i].height=63.75f; }
        if(setupBedrockGenerator(&g,MCBE_1_18_30,0)) return 1;
        for(size_t f=0;f<sizeof(surfaceLowerFixtures)/sizeof(*surfaceLowerFixtures);f++) {
            if(applyBedrockSeed(&g,DIM_OVERWORLD,surfaceLowerFixtures[f].seed)
                || sampleBedrockSurfaceLowerBoundsModel(&g,NULL,surfaceLowerFixtures[f].originX,
                    surfaceLowerFixtures[f].originZ,-64,320,surfaceLowerFixtures[f].blended?blends:NULL,bounds)) return 1;
            for(int z=0;z<16;z++) for(int x=0;x<16;x++)
                if(bounds[z*16+x]!=surfaceLowerFixtures[f].expected[(x/4)*4+z/4]) {
                    fprintf(stderr,"surface lower-bound fixture %zu differs\n",f);return 1;
                }
        }
        memcpy(saved,bounds,sizeof(saved));blends[15].mode=-1;
        if(sampleBedrockSurfaceLowerBoundsModel(&g,NULL,-512,-512,-64,320,blends,bounds)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,bounds,sizeof(saved))) return 1;
    }
    {
        BedrockGenerator g;int16_t heights[256];int output[256];
        for(int i=0;i<256;i++) heights[i]=(int16_t)(i%20-2);
        if(setupBedrockGenerator(&g,MCBE_1_18_30,0)) return 1;
        for(size_t i=0;i<sizeof(surfaceProviderFixtures)/sizeof(*surfaceProviderFixtures);i++) {
            if(applyBedrockSeed(&g,DIM_OVERWORLD,surfaceProviderFixtures[i].seed)
                || sampleBedrockSurfaceProviderBiomesModel(&g,surfaceProviderFixtures[i].provider,
                    surfaceProviderFixtures[i].x,surfaceProviderFixtures[i].y,surfaceProviderFixtures[i].z,
                    16,heights,output) || memcmp(output,surfaceProviderFixtures[i].biomes,sizeof(output))) {
                fprintf(stderr,"surface provider fixture %zu differs\n",i);return 1;
            }
        }
        {
            static uint32_t blocks[256*16],explicitBlocks[256*16],automaticBlocks[256*16];
            static BedrockSurfaceColumnContext contexts[256];
            BedrockSurfaceBlockFacts facts[4]={{0}};BedrockSurfaceParameters p;
            BedrockSurfaceNamedState registry[7];BedrockBiomeTemperatureParameters params[256];
            BedrockBiomeTemperatureNoise temperature;BedrockFrozenSurfaceNoise frozenNoise;
            BedrockSurfaceNoise surface;BedrockSurfaceAdjustmentNoise adjustmentNoise;
            BedrockSurfaceColumnRandomResult explicitResults[256],automaticResults[256];
            BedrockRandom rng,reference;int ids[256];
            if(applyBedrockSeed(&g,DIM_OVERWORLD,1)
                || getBedrockSurfaceParametersModel(MCBE_1_18_30,"frozen_ocean",&p)
                || initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&temperature)
                || initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,1,&frozenNoise)
                || initBedrockSurfaceNoiseModel(MCBE_1_18_30,&surface,1)
                || initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,1,&adjustmentNoise)) return 1;
            for(int i=0;i<5;i++) { registry[i].material=p.materials[i];registry[i].state=0; }
            registry[5]=(BedrockSurfaceNamedState){{"minecraft:packed_ice","{}"},2};
            registry[6]=(BedrockSurfaceNamedState){{"minecraft:snow","{}"},3};
            facts[0].type=0x53fd8b8;facts[1].type=0x53fd928;
            for(int i=0;i<256;i++) {
                ids[i]=frozen_ocean;contexts[i].facts=facts;contexts[i].stateCount=4;
                contexts[i].steepOverride=UINT32_MAX;contexts[i].useSeaLevel=1;
                for(int y=0;y<16;y++) blocks[i*16+y]=y<8?1:0;
            }
            if(getBedrockBiomeTemperatureChunkParametersModel(MCBE_1_18_30,ids,params)
                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-625,-625)) return 1;
            reference=rng;BedrockFrozenSurfaceChunkInput frozen={&frozenNoise,params,2,3};
            BedrockTerrainSurfacePipeline pipe={0};
            pipe.generator=&g;pipe.surfaceNoise=&surface;pipe.adjustmentNoise=&adjustmentNoise;
            pipe.temperatureNoise=&temperature;pipe.states=registry;pipe.stateCount=7;pipe.contexts=contexts;
            pipe.frozen=&frozen;pipe.providerSeed=1;pipe.airState=0;pipe.floorState=1;pipe.upperState=0;
            pipe.chunkX=-625;pipe.chunkZ=-625;pipe.bottom=64;pipe.top=320;pipe.worldSeaLevel=63;pipe.mesa118=1;
            int frozenStatus=applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&reference,explicitBlocks,explicitResults);
            if(frozenStatus) { fprintf(stderr,"explicit frozen pipeline status %d\n",frozenStatus);return 1; }
            frozen.temperatures=NULL;pipe.deriveVanillaFrozenTemperature=1;
            frozenStatus=applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,automaticBlocks,automaticResults);
            if(frozenStatus
                || memcmp(explicitBlocks,automaticBlocks,sizeof(explicitBlocks))
                || memcmp(explicitResults,automaticResults,sizeof(explicitResults))
                || memcmp(&rng,&reference,sizeof(rng))) { fprintf(stderr,"automatic frozen pipeline status %d\n",frozenStatus);return 1; }
            {
                static BedrockOverworldSurfaceSetup setup;
                if(initBedrockOverworldSurfaceSetupModel(MCBE_1_18_30,1,1,&setup)
                    || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-625,-625)) return 1;
                frozen.noise=NULL;pipe.surfaceSetup=&setup;pipe.temperatureNoise=NULL;pipe.adjustmentNoise=NULL;
                frozenStatus=applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,automaticBlocks,automaticResults);
                if(frozenStatus || memcmp(explicitBlocks,automaticBlocks,sizeof(explicitBlocks))
                    || memcmp(explicitResults,automaticResults,sizeof(explicitResults))
                    || memcmp(&rng,&reference,sizeof(rng))) return 1;
                if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-625,-625)) return 1;
                pipe.frozen=NULL;pipe.deriveVanillaFrozenTemperature=0;pipe.deriveVanillaSpecialized=1;
                frozenStatus=applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,automaticBlocks,automaticResults);
                if(frozenStatus || memcmp(explicitBlocks,automaticBlocks,sizeof(explicitBlocks))
                    || memcmp(explicitResults,automaticResults,sizeof(explicitResults))
                    || memcmp(&rng,&reference,sizeof(rng))) return 1;
                registry[5].material.name="missing";BedrockRandom before=rng;
                if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,automaticBlocks,automaticResults)
                    !=BEDROCK_UNSUPPORTED || memcmp(&before,&rng,sizeof(rng))
                    || memcmp(explicitBlocks,automaticBlocks,sizeof(explicitBlocks))) return 1;
            }
        }
        {
            static int volume[16*256];
            if(applyBedrockSeed(&g,DIM_OVERWORLD,surfaceProviderFixtures[0].seed)
                || genBedrockSurfaceProviderVolumeModel(&g,surfaceProviderFixtures[0].provider,
                    surfaceProviderFixtures[0].x,surfaceProviderFixtures[0].y,surfaceProviderFixtures[0].z,
                    16,volume,16*256) || memcmp(volume,surfaceProviderVolumeExpected0,sizeof(volume))
                || selectBedrockSurfaceBiomeVolumeModel(MCBE_1_18_30,volume,16,heights,output)
                || memcmp(output,surfaceProviderFixtures[0].biomes,sizeof(output))) return 1;
            volume[0]=123456;
            if(genBedrockSurfaceProviderVolumeModel(&g,42,0,0,0,16,volume,4095)!=BEDROCK_INVALID_ARGUMENT
                || volume[0]!=123456) return 1;
            if(applyBedrockSeed(&g,DIM_OVERWORLD,surfaceProviderFixtures[2].seed)
                || genBedrockSurfaceProviderVolumeModel(&g,surfaceProviderFixtures[2].provider,
                    surfaceProviderFixtures[2].x,surfaceProviderFixtures[2].y,surfaceProviderFixtures[2].z,
                    16,volume,16*256) || memcmp(volume,surfaceProviderVolumeExpected1,sizeof(volume))) return 1;
        }
    }
    {
        BedrockGenerator generator;int16_t sampleY[256];int biomes[256],saved[256];
        if(setupBedrockGenerator(&generator,MCBE_1_18_30,0)
            || applyBedrockSeed(&generator,DIM_OVERWORLD,42)) return 1;
        for(int i=0;i<256;i++) sampleY[i]=(int16_t)(i%20-2);
        if(sampleBedrockSurfaceProviderBiomesModel(&generator,42,-16,-64,32,16,sampleY,biomes)) return 1;
        if(sampleBedrockSeededSurfaceProviderBiomesModel(&generator,-16,-64,32,16,sampleY,saved)
            || memcmp(saved,biomes,sizeof(saved))) return 1;
        for(int z=0;z<16;z++) for(int x=0;x<16;x++) {
            int i=z*16+x,y=sampleY[i],expected;int32_t cell[3];
            if(y<0 || y>=16) y=15;
            if(selectBedrockSeededBiomeLatticeModel(MCBE_1_18_30,42,-16+x,-64+y,32+z,cell)) return 1;
            uint32_t cached=UINT32_MAX;
            for(int k=-9;k<=cell[1];k++)
                if(getBedrockNativeBiomeCachedModel(&generator,cell[0]*8,k*8,cell[2]*8,&cached,&expected)) return 1;
            if(biomes[i]!=expected) return 1;
        }
        {
            static BedrockSurfaceNamedState registry[256*5];
            static BedrockSurfaceColumnContext contexts[256],out[256];
            int builders[256],selected[256];size_t n=0;
            for(int i=0;i<256;i++) {
                const char *name;BedrockSurfaceParameters p;
                if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,biomes[i],&name)
                    || getBedrockSurfaceParametersModel(MCBE_1_18_30,name,&p)) return 1;
                for(int j=0;j<5;j++) { registry[n].material=p.materials[j];registry[n++].state=0; }
                contexts[i].stateCount=1;
            }
            if(prepareBedrockSurfaceProviderAssetsModel(&generator,42,-16,-64,32,16,sampleY,1,
                registry,n,contexts,builders,out,selected) || memcmp(selected,biomes,sizeof(selected))) return 1;
            {
                static uint32_t blocks[256*16];uint16_t map[256];int expected[256];int16_t top[256];
                for(int i=0;i<256;i++) top[i]=64;
                if(sampleBedrockSurfaceProviderBiomesModel(&generator,42,-16,-64,32,16,top,expected)
                    || prepareBedrockTerrainSurfaceProviderModel(&generator,42,-16,-64,32,16,blocks,0,1,
                        registry,n,contexts,map,selected,builders,out)
                    || memcmp(selected,expected,sizeof(expected))) return 1;
                for(int i=0;i<256;i++) if(map[i]!=0 || out[i].startY!=15) return 1;
                blocks[256*16-1]=UINT32_MAX;map[255]=123;
                if(prepareBedrockTerrainSurfaceProviderModel(&generator,42,-16,-64,32,16,blocks,0,1,
                    registry,n,contexts,map,selected,builders,out)!=BEDROCK_INVALID_ARGUMENT
                    || map[255]!=123 || memcmp(selected,expected,sizeof(expected))) return 1;
                memset(blocks,0,sizeof(blocks));
                for(int z=0;z<16;z++) for(int x=0;x<16;x++) {
                    int i=z*16+x;top[i]=(int16_t)(1+i%15);
                    blocks[(x*16+z)*16+i%15]=1;
                }
                if(sampleBedrockSurfaceProviderBiomesModel(&generator,42,-16,0,32,16,top,expected)) return 1;
                n=0;
                for(int i=0;i<256;i++) {
                    const char *name;BedrockSurfaceParameters p;
                    if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,expected[i],&name)
                        || getBedrockSurfaceParametersModel(MCBE_1_18_30,name,&p)) return 1;
                    for(int j=0;j<5;j++) { registry[n].material=p.materials[j];registry[n++].state=0; }
                }
                if(prepareBedrockTerrainSurfaceProviderModel(&generator,42,-16,0,32,16,blocks,0,1,
                    registry,n,contexts,map,selected,builders,out) || memcmp(selected,expected,sizeof(expected))) return 1;
                for(int i=0;i<256;i++) if(map[i]!=(uint16_t)top[i] || out[i].startY!=top[i]) return 1;
                int lower[256];
                if(sampleBedrockSurfaceLowerBoundsModel(&generator,NULL,-16,32,0,320,NULL,lower)
                    || prepareBedrockTerrainSurfaceWithLowerBoundsModel(&generator,42,NULL,-16,0,32,320,16,
                        blocks,0,1,NULL,registry,n,contexts,map,selected,builders,out)) return 1;
                for(int i=0;i<256;i++) if(out[i].lowerScanBound!=lower[i] || map[i]!=(uint16_t)top[i]) return 1;
                {
                    BedrockBiomeTemperatureNoise temperature;static BedrockSurfaceColumnContext reference[256];
                    if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&temperature)) return 1;
                    memcpy(reference,out,sizeof(reference));
                    for(int z=0;z<16;z++) for(int x=0;x<16;x++) {
                        int i=z*16+x;const char *name;
                        if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,selected[i],&name)
                            || configureBedrockSurfaceColumnTemperatureModel(MCBE_1_18_30,&temperature,name,
                                -16+x,32+z,0,0,63,reference+i)) return 1;
                    }
                    if(prepareBedrockTerrainSurfaceWithTemperatureModel(&generator,42,NULL,&temperature,
                        -16,0,32,320,63,16,blocks,0,1,NULL,registry,n,contexts,map,selected,builders,out)
                        || memcmp(reference,out,sizeof(reference))) return 1;
                    int ids[256];for(int i=0;i<256;i++) ids[i]=selected[i];ids[255]=-1;
                    if(configureBedrockSurfaceChunkTemperatureModel(MCBE_1_18_30,&temperature,ids,
                        -16,32,0,0,63,out,out)!=BEDROCK_UNSUPPORTED || memcmp(reference,out,sizeof(reference))) return 1;
                    {
                        static BedrockSurfaceBlockFacts facts[2];static uint32_t expectedBlocks[256*16],actualBlocks[256*16];
                        BedrockSurfaceNoise surface;BedrockSurfaceAdjustmentNoise adjustmentNoise;
                        BedrockSurfaceColumnRandomResult expectedResults[256],actualResults[256];
                        BedrockRandom rng,expectedRng;float grid[256];
                        facts[0].type=0x53fd8b8;facts[1].type=0x53fd928;
                        for(int i=0;i<256;i++) { contexts[i].facts=facts;contexts[i].stateCount=2; }
                        if(initBedrockSurfaceNoiseModel(MCBE_1_18_30,&surface,42)
                            || initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,42,&adjustmentNoise)
                            || prepareBedrockTerrainSurfaceWithTemperatureModel(&generator,42,NULL,&temperature,
                                -16,0,32,320,63,16,blocks,0,1,NULL,registry,n,contexts,map,selected,builders,out)
                            || sampleBedrockSurfaceGridModel(MCBE_1_18_30,&surface,-1,2,grid)
                            || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
                        expectedRng=rng;
                        BedrockSurfaceAdjustmentChunkInput ai={&adjustmentNoise,NULL,registry,n,0};
                        if(applyBedrockSurfaceChunkWithBiomeAdjustmentsModel(MCBE_1_18_30,selected,out,builders,
                            &temperature,NULL,NULL,NULL,NULL,&ai,-16,32,blocks,16,grid,1,0,
                            &expectedRng,expectedBlocks,expectedResults)) return 1;
                        BedrockTerrainSurfacePipeline pipe={0};
                        pipe.generator=&generator;pipe.surfaceNoise=&surface;pipe.adjustmentNoise=&adjustmentNoise;
                        pipe.temperatureNoise=&temperature;pipe.states=registry;pipe.stateCount=n;pipe.contexts=contexts;
                        pipe.providerSeed=42;pipe.airState=0;pipe.floorState=1;pipe.upperState=0;
                        pipe.chunkX=-1;pipe.chunkZ=2;pipe.mesa118=1;pipe.bottom=0;pipe.top=320;pipe.worldSeaLevel=63;
                        if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                            || memcmp(expectedBlocks,actualBlocks,sizeof(actualBlocks))
                            || memcmp(expectedResults,actualResults,sizeof(actualResults))
                            || memcmp(&expectedRng,&rng,sizeof(rng))) return 1;
                        {
                            BedrockSurfaceSlopeDirections dirs[256];uint32_t materials[256];
                            BedrockSteepSurfaceChunkInput steep={dirs,materials,map,256,0};
                            if(prepareBedrockSteepChunkAssetsModel(MCBE_1_18_30,selected,registry,n,dirs,materials)
                                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
                            expectedRng=rng;
                            if(applyBedrockSurfaceChunkWithBiomeAdjustmentsModel(MCBE_1_18_30,selected,out,builders,
                                &temperature,NULL,NULL,NULL,&steep,&ai,-16,32,blocks,16,grid,1,0,
                                &expectedRng,expectedBlocks,expectedResults)) return 1;
                            pipe.deriveVanillaSteep=1;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                                || memcmp(expectedBlocks,actualBlocks,sizeof(actualBlocks))
                                || memcmp(expectedResults,actualResults,sizeof(actualResults))
                                || memcmp(&expectedRng,&rng,sizeof(rng))) return 1;
                        }
                        {
                            BedrockFrozenSurfaceNoise frozenNoise;BedrockBiomeTemperatureParameters temp[256];
                            BedrockFrozenSurfaceChunkInput frozen={&frozenNoise,NULL,1,1};
                            if(initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,42,&frozenNoise)
                                || getBedrockBiomeTemperatureChunkParametersModel(MCBE_1_18_30,selected,temp)
                                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
                            expectedRng=rng;frozen.temperatures=temp;pipe.frozen=&frozen;
                            pipe.deriveVanillaSteep=0;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&expectedRng,expectedBlocks,expectedResults)) return 1;
                            frozen.temperatures=NULL;pipe.deriveVanillaFrozenTemperature=1;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                                || memcmp(expectedBlocks,actualBlocks,sizeof(actualBlocks))
                                || memcmp(expectedResults,actualResults,sizeof(actualResults))
                                || memcmp(&expectedRng,&rng,sizeof(rng))) return 1;
                            frozen.temperatures=temp;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                                !=BEDROCK_INVALID_ARGUMENT || memcmp(expectedBlocks,actualBlocks,sizeof(actualBlocks))) return 1;
                            pipe.frozen=NULL;pipe.deriveVanillaFrozenTemperature=0;
                        }
                        {
                            BedrockMesaNoise118 mn={0};BedrockMesaSurfaceStates118 ms={0};uint8_t bands[192]={0};
                            BedrockMesaSurfaceChunkColumn118 shared={&mn,&ms,bands,0,0,0},explicitMesa[256];
                            if(prepareBedrockMesaChunkColumns118Model(MCBE_1_18_30,selected,&mn,&ms,bands,0,explicitMesa)
                                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
                            expectedRng=rng;pipe.mesa=explicitMesa;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&expectedRng,expectedBlocks,expectedResults)) return 1;
                            pipe.mesa=NULL;pipe.vanillaMesa=&shared;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                                || memcmp(expectedBlocks,actualBlocks,sizeof(actualBlocks))
                                || memcmp(expectedResults,actualResults,sizeof(actualResults))
                                || memcmp(&expectedRng,&rng,sizeof(rng))) return 1;
                            pipe.mesa=explicitMesa;
                            if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                                !=BEDROCK_INVALID_ARGUMENT) return 1;
                            pipe.mesa=NULL;pipe.vanillaMesa=NULL;
                        }
                        pipe.adjustmentNoise=NULL;
                        if(applyBedrockTerrainSurfacePipelineModel(&pipe,blocks,16,&rng,actualBlocks,actualResults)
                            !=BEDROCK_INVALID_ARGUMENT || memcmp(expectedBlocks,actualBlocks,sizeof(actualBlocks))
                            || memcmp(&expectedRng,&rng,sizeof(rng))) return 1;
                    }
                }
            }
        }
        memcpy(saved,biomes,sizeof(saved));
        if(sampleBedrockSurfaceProviderBiomesModel(&generator,42,-15,-64,32,16,sampleY,biomes)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(saved,biomes,sizeof(saved))) return 1;
        if(applyBedrockSeed(&generator,DIM_OVERWORLD,UINT64_C(0x10000002a))
            || sampleBedrockSurfaceProviderBiomesModel(&generator,42,-16,-64,32,16,sampleY,biomes)
            || sampleBedrockSeededSurfaceProviderBiomesModel(&generator,-16,-64,32,16,sampleY,saved)
            || memcmp(saved,biomes,sizeof(saved))) return 1;
    }
    {
        for(size_t i=0;i<sizeof(biomeCornerFixtures)/sizeof(*biomeCornerFixtures);i++) {
            int xyz[]={biomeCornerFixtures[i].x,biomeCornerFixtures[i].y,biomeCornerFixtures[i].z};
            int cell[3];float offsets[8][3];int selected=-1;
            for(int j=0;j<3;j++) cell[j]=(xyz[j]-(xyz[j]<0?7:0))/8;
            for(int j=0;j<8;j++) if(sampleBedrockBiomeLatticeOffsetModel(MCBE_1_18_30,biomeCornerFixtures[i].seed,
                cell[0]+((j>>2)&1),cell[1]+((j>>1)&1),cell[2]+(j&1),offsets[j])) return 1;
            if(selectBedrockBiomeLatticeCornerModel(MCBE_1_18_30,xyz[0],xyz[1],xyz[2],offsets,&selected)
                || selected!=biomeCornerFixtures[i].corner) {
                fprintf(stderr,"biome corner fixture %zu differs\n",i);return 1;
            }
            int32_t chosen[3];
            if(selectBedrockSeededBiomeLatticeModel(MCBE_1_18_30,biomeCornerFixtures[i].seed,
                xyz[0],xyz[1],xyz[2],chosen) || chosen[0]!=cell[0]+((selected>>2)&1)
                || chosen[1]!=cell[1]+((selected>>1)&1) || chosen[2]!=cell[2]+(selected&1)) return 1;
        }
        float offsets[8][3]={{0}};int selected=-1;
        if(selectBedrockBiomeLatticeCornerModel(MCBE_1_18_30,4,4,4,offsets,&selected) || selected!=0) return 1;
        offsets[7][0]=NAN;selected=123;
        if(selectBedrockBiomeLatticeCornerModel(MCBE_1_18_30,0,0,0,offsets,&selected)!=BEDROCK_INVALID_ARGUMENT
            || selected!=123) return 1;
    }
    {
        for(size_t i=0;i<sizeof(biomeLatticeFixtures)/sizeof(*biomeLatticeFixtures);i++) {
            float output[3];uint32_t raw[3];
            if(sampleBedrockBiomeLatticeOffsetModel(MCBE_1_18_30,biomeLatticeFixtures[i].seed,
                biomeLatticeFixtures[i].x,biomeLatticeFixtures[i].y,biomeLatticeFixtures[i].z,output)) return 1;
            memcpy(raw,output,sizeof(raw));
            if(memcmp(raw,biomeLatticeFixtures[i].bits,sizeof(raw))) {
                fprintf(stderr,"biome lattice fixture %zu differs\n",i);return 1;
            }
        }
        float out[3]={1,2,3};
        if(sampleBedrockBiomeLatticeOffsetModel(-1,0,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || out[0]!=1 || out[1]!=2 || out[2]!=3
            || sampleBedrockBiomeLatticeOffsetModel(MCBE_1_18_30,0,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT) return 1;
    }
    {
        static int volume[32*256],selected[256],saved[256];
        uint16_t map[256];int16_t y[256];
        for(int k=0;k<32;k++) for(int i=0;i<256;i++) volume[k*256+i]=k*1000+i;
        for(int i=0;i<256;i++) map[i]=(uint16_t)(i%4==0?99:i%4==1?100:i%4==2?131:132);
        if(getBedrockSurfaceBiomeSampleYModel(MCBE_1_18_30,map,100,1,y)
            || y[0]!=-1 || y[1]!=0 || y[2]!=31 || y[3]!=32
            || selectBedrockSurfaceBiomeVolumeModel(MCBE_1_18_30,volume,32,y,selected)) return 1;
        for(int i=0;i<256;i++) {
            int row=i%4==1?0:31;
            if(selected[i]!=row*1000+i) return 1;
        }
        memcpy(saved,selected,sizeof(saved));
        if(selectBedrockSurfaceBiomeVolumeModel(MCBE_1_18_30,volume,31,y,selected)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,selected,sizeof(saved))) return 1;
        map[0]=0xffff;
        if(getBedrockSurfaceBiomeSampleYModel(MCBE_1_18_30,map,-2,1,y) || y[0]!=1
            || getBedrockSurfaceBiomeSampleYModel(MCBE_1_18_30,map,0,0,y) || y[0]!=-1) return 1;
    }
    {
        for(size_t i=0;i<sizeof(bedrockSurfaceBiomeNames)/sizeof(*bedrockSurfaceBiomeNames);i++) {
            const char *name=NULL;
            if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,bedrockSurfaceBiomeNames[i].id,&name)
                || strcmp(name,bedrockSurfaceBiomeNames[i].name)) return 1;
            for(size_t j=0;j<i;j++) if(bedrockSurfaceBiomeNames[i].id==bedrockSurfaceBiomeNames[j].id) return 1;
        }
        const char *name="unchanged";
        if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,mountains,&name)
            || strcmp(name,"extreme_hills")) return 1;
        name="unchanged";
        if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,-1,&name)!=BEDROCK_UNSUPPORTED
            || strcmp(name,"unchanged")) return 1;
        {
            static BedrockSurfaceColumnContext input[256],output[256],saved[256];
            int ids[256],builders[256],savedBuilders[256];BedrockSurfaceParameters p;
            BedrockSurfaceNamedState registry[5];
            if(getBedrockSurfaceParametersModel(MCBE_1_18_30,"plains",&p)) return 1;
            for(int j=0;j<5;j++) { registry[j].material=p.materials[j];registry[j].state=0; }
            for(int i=0;i<256;i++) { ids[i]=plains;input[i].stateCount=1;input[i].seaLevel=i; }
            if(prepareBedrockSurfaceChunkBiomeAssetsModel(MCBE_1_18_30,ids,1,registry,5,input,builders,output)) return 1;
            for(int i=0;i<256;i++) if(builders[i]!=BEDROCK_BUILDER_DEFAULT || output[i].seaLevel!=i
                || output[i].materials.depth!=p.seaFloorDepth) return 1;
            {
                static int volume[16*256];int16_t sample[256];int selected[256];
                for(int i=0;i<16*256;i++) volume[i]=plains;
                for(int i=0;i<256;i++) sample[i]=(int16_t)(i%18-1);
                if(prepareBedrockSurfaceVolumeAssetsModel(MCBE_1_18_30,volume,16,sample,1,
                    registry,5,input,builders,output,selected)) return 1;
                for(int i=0;i<256;i++) if(selected[i]!=plains || builders[i]!=BEDROCK_BUILDER_DEFAULT) return 1;
                volume[255]=-1;sample[255]=0;
                memcpy(saved,output,sizeof(saved));memcpy(savedBuilders,builders,sizeof(savedBuilders));
                if(prepareBedrockSurfaceVolumeAssetsModel(MCBE_1_18_30,volume,16,sample,1,
                    registry,5,input,builders,output,selected)!=BEDROCK_UNSUPPORTED
                    || memcmp(saved,output,sizeof(saved)) || memcmp(savedBuilders,builders,sizeof(savedBuilders))
                    || selected[255]!=plains) return 1;
            }
            memcpy(saved,output,sizeof(saved));memcpy(savedBuilders,builders,sizeof(savedBuilders));
            ids[255]=-1;
            if(prepareBedrockSurfaceChunkBiomeAssetsModel(MCBE_1_18_30,ids,1,registry,5,input,builders,output)
                !=BEDROCK_UNSUPPORTED || memcmp(saved,output,sizeof(saved))
                || memcmp(savedBuilders,builders,sizeof(savedBuilders))) return 1;
        }
    }
    {
        BedrockSurfaceParameters p;BedrockSurfaceNamedState states[5];
        BedrockSurfaceMaterials bound;int builder=-1;
        {
            const char *names[]={"swampland","swampland_mutated","mesa","mesa_bryce",
                "mesa_plateau","mesa_plateau_mutated","mesa_plateau_stone","mesa_plateau_stone_mutated"};
            for(size_t n=0;n<sizeof(names)/sizeof(*names);n++) {
                if(getBedrockSurfaceParametersModel(MCBE_1_18_30,names[n],&p)) return 1;
                if(p.seaFloorDepth!=7 || strcmp(p.materials[0].name,n<2?"minecraft:grass":"minecraft:sand")
                    || strcmp(p.materials[0].statesJson,n<2?"{}":"{\"sand_type\":\"red\"}")
                    || strcmp(p.materials[1].name,n<2?"minecraft:dirt":"minecraft:hardened_clay")) return 1;
                for(int i=0;i<5;i++) {
                    states[i].material=p.materials[i];states[i].state=(uint32_t)i;
                    for(int j=0;j<i;j++) if(!strcmp(states[i].material.name,states[j].material.name)
                        && !strcmp(states[i].material.statesJson,states[j].material.statesJson))
                        states[i].state=states[j].state;
                }
                if(prepareBedrockSurfaceAssetModel(MCBE_1_18_30,names[n],1,states,5,&builder,&bound)
                    || builder!=(n<2?BEDROCK_BUILDER_SWAMP:BEDROCK_BUILDER_MESA_118)
                    || bound.depth!=p.seaFloorDepth) return 1;
                for(int i=0;i<5;i++) if(bound.states[i]!=states[i].state) return 1;
            }
        }
        if(getBedrockSurfaceParametersModel(MCBE_1_18_30,"hell",&p)) return 1;
        for(int i=0;i<5;i++) {
            states[i].material=p.materials[i];states[i].state=0;
            for(int j=0;j<i;j++) if(strcmp(states[i].material.name,states[j].material.name)==0
                && strcmp(states[i].material.statesJson,states[j].material.statesJson)==0)
                states[i].state=states[j].state;
        }
        if(prepareBedrockSurfaceAssetModel(MCBE_1_18_30,"minecraft:hell",1,states,5,&builder,&bound)
            || builder!=BEDROCK_BUILDER_DEFAULT || bound.depth!=p.seaFloorDepth) return 1;
        for(int i=0;i<5;i++) if(!strncmp(states[i].material.name,"minecraft:",10)) states[i].material.name+=10;
        if(prepareBedrockSurfaceAssetModel(MCBE_1_18_30,"hell",1,states,5,&builder,&bound)
            || builder!=BEDROCK_BUILDER_DEFAULT || bound.depth!=p.seaFloorDepth) return 1;
        BedrockSurfaceMaterials before=bound;
        if(prepareBedrockSurfaceAssetModel(MCBE_1_18_30,"not_a_biome",1,states,5,&builder,&bound)
                !=BEDROCK_UNSUPPORTED || builder!=BEDROCK_BUILDER_DEFAULT || memcmp(&bound,&before,sizeof(bound))) return 1;
        if(prepareBedrockSurfaceAssetModel(MCBE_1_18_30,"hell",1,NULL,0,&builder,&bound)
                !=BEDROCK_UNSUPPORTED || builder!=BEDROCK_BUILDER_DEFAULT || memcmp(&bound,&before,sizeof(bound))) return 1;
        {
            static BedrockSurfaceColumnContext contexts[256],result[256],saved[256];
            const char *biomes[256];int builders[256],savedBuilders[256];
            for(int i=0;i<256;i++) { biomes[i]="hell";contexts[i].stateCount=1;contexts[i].seaLevel=i-100; }
            if(prepareBedrockSurfaceChunkAssetsModel(MCBE_1_18_30,biomes,1,states,5,contexts,builders,result)) return 1;
            for(int i=0;i<256;i++) if(builders[i]!=BEDROCK_BUILDER_DEFAULT
                || result[i].seaLevel!=contexts[i].seaLevel || result[i].materials.depth!=p.seaFloorDepth
                || memcmp(result[i].materials.states,bound.states,sizeof(bound.states))) return 1;
            memcpy(saved,result,sizeof(saved));memcpy(savedBuilders,builders,sizeof(savedBuilders));
            biomes[255]="not_a_biome";
            if(prepareBedrockSurfaceChunkAssetsModel(MCBE_1_18_30,biomes,1,states,5,contexts,builders,result)
                !=BEDROCK_UNSUPPORTED || memcmp(result,saved,sizeof(saved))
                || memcmp(builders,savedBuilders,sizeof(savedBuilders))) return 1;
            biomes[255]="hell";
            if(prepareBedrockSurfaceChunkAssetsModel(MCBE_1_18_30,biomes,1,states,5,contexts,builders,contexts)
                || memcmp(contexts,saved,sizeof(saved))) return 1;
        }
    }
    {
        BedrockSurfaceAdjustmentNoise noise;uint32_t previous=0;int initialized=0;
        for(size_t i=0;i<sizeof(adjustmentResolverFixtures)/sizeof(*adjustmentResolverFixtures);i++) {
            const char *biome=adjustmentResolverFixtures[i].biome;
            if(!initialized || previous!=adjustmentResolverFixtures[i].seed) {
                previous=adjustmentResolverFixtures[i].seed;initialized=1;
                if(initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,previous,&noise)) return 1;
            }
            BedrockSurfaceAdjustment out[4];size_t count=99;
            if(resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,biome,&noise,
                adjustmentResolverFixtures[i].x,adjustmentResolverFixtures[i].y,adjustmentResolverFixtures[i].z,
                adjustmentResolverFixtures[i].sea,adjustmentResolverFixtures[i].height,
                adjustmentResolverStates,sizeof(adjustmentResolverStates)/sizeof(*adjustmentResolverStates),
                out,4,&count) || count!=(size_t)adjustmentResolverFixtures[i].count
                || memcmp(out,adjustmentResolverFixtures[i].expected,count*sizeof(*out))) {
                fprintf(stderr,"adjustment resolver fixture %zu (%s) differs\n",i,biome);return 1;
            }
        }
    }
    {
        const BedrockSurfaceAdjustmentRule *rules=NULL;size_t count=99;
        if(getBedrockSurfaceAdjustmentRulesModel(MCBE_1_18_30,"minecraft:crimson_forest",&rules,&count)
            || count!=2 || rules[1].frequency!=1.0f || rules[0].heightKind) return 1;
        if(getBedrockSurfaceAdjustmentRulesModel(MCBE_1_18_30,"hell",&rules,&count)
            || count!=2 || rules[0].heightKind!=1 || rules[1].heightKind!=1) return 1;
        BedrockSurfaceAdjustmentNoise noise;
        BedrockSurfaceNamedState registry[]={{{"gravel","{}"},5}};
        BedrockSurfaceAdjustment out[2];size_t used=99;
        if(initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,1,&noise)
            || resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,"stone_beach",&noise,0,0,0,63,128,
                registry,1,out,2,&used) || used!=1 || out[0].minY!=0 || out[0].maxY!=127
            || out[0].states[0]!=5 || out[0].states[1]!=5 || out[0].states[2]!=UINT32_MAX) return 1;
        BedrockSurfaceAdjustment saved=out[0];used=99;
        if(resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,"stone_beach",&noise,0,0,0,63,128,
                NULL,0,out,2,&used)!=BEDROCK_UNSUPPORTED || used!=99 || memcmp(out,&saved,sizeof(saved))) return 1;
        if(resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,"stone_beach",&noise,0,0,0,63,128,
                registry,1,NULL,0,&used)!=BEDROCK_INSUFFICIENT_CAPACITY || used!=99) return 1;
        BedrockSurfaceNamedState hellStates[]={{{"minecraft:gravel","{}"},5},
            {{"minecraft:soul_sand","{}"},6}};
        /* The independent sample fixture for seed 1 at (1,2,3) is
         * -0.407417..., and at (3,2,1) is 0.594974.... Hell scales by 1/32. */
        if(resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,"hell",&noise,32,64,96,32,128,
                hellStates,2,out,2,&used) || used!=1 || out[0].minY!=29 || out[0].maxY!=34
            || out[0].states[0]!=5 || out[0].states[1]!=UINT32_MAX || out[0].states[2]!=5) return 1;
        if(resolveBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,"hell",&noise,96,64,32,-10,128,
                hellStates,2,out,2,&used) || used!=1 || out[0].minY!=0 || out[0].maxY!=-8
            || out[0].states[0]!=6 || out[0].states[1]!=6 || out[0].states[2]!=6) return 1;
    }
    {
        BedrockSurfaceMaterials base={0},out;
        for(int j=0;j<5;j++) base.states[j]=(uint32_t)j;
        BedrockSurfaceAdjustment a[]={
            {0,63,{5,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX}},
            {63,63,{6,7,UINT32_MAX,UINT32_MAX,UINT32_MAX}},
            {64,2,{8,8,8,8,8}},
            {0,62,{9,9,9,9,9}}
        };
        if(foldBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,&base,a,4,64,10,&out)
            || out.states[0]!=6 || out.states[1]!=7 || out.states[2]!=2
            || out.states[3]!=3 || out.states[4]!=4) return 1;
        BedrockSurfaceMaterials expected=out;
        if(foldBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,&base,a,4,64,10,&base)
            || memcmp(&base,&expected,sizeof(base))) return 1;
        a[3].states[4]=10;
        if(foldBedrockSurfaceAdjustmentsModel(MCBE_1_18_30,&base,a,4,64,10,&out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&out,&expected,sizeof(out))) return 1;
    }
    {
        BedrockSurfaceAdjustmentNoise state;
        uint32_t seed=0; int initialized=0;
        for(size_t n=0;n<sizeof(adjustmentNoiseSamples)/sizeof(*adjustmentNoiseSamples);n++)
        {
            const uint32_t *q=&adjustmentNoiseSamples[n].x;
            float xyz[3],out=123;
            memcpy(xyz,q,sizeof(xyz));
            if(!initialized || seed!=adjustmentNoiseSamples[n].seed) {
                seed=adjustmentNoiseSamples[n].seed;initialized=1;
                if(initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,seed,&state)) return 1;
            }
            if(sampleBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,&state,xyz[0],xyz[1],xyz[2],&out)
                || bits(out)!=adjustmentNoiseSamples[n].value) {
                fprintf(stderr,"adjustment sample %zu: %08x expected %08x\n",n,bits(out),adjustmentNoiseSamples[n].value);return 1;
            }
        }
        float out=123;
        if(sampleBedrockSurfaceAdjustmentNoiseModel(-1,&state,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,NULL,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,&state,NAN,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,&state,0,INFINITY,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,&state,0,0,30000002,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,&state,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for(size_t n=0;n<sizeof(adjustmentNoiseStates)/sizeof(*adjustmentNoiseStates);n++)
    {
        BedrockSurfaceAdjustmentNoise state;
        if(initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,adjustmentNoiseStates[n].seed,&state)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++) hash=(hash^bits(state.offsets[i][j]))*UINT64_C(1099511628211);
            for(int j=0;j<512;j++) hash=(hash^state.permutation[i][j])*UINT64_C(1099511628211);
        }
        hash=(hash^bits(state.amplitude))*UINT64_C(1099511628211);
        if(hash!=adjustmentNoiseStates[n].hash) return 1;
        BedrockSurfaceAdjustmentNoise before=state;
        if(initBedrockSurfaceAdjustmentNoiseModel(-1,0,&state)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&state,&before,sizeof(state))) return 1;
        if(initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel(MCBE_1_18_30,
                UINT64_C(0x9abcdef000000000)|adjustmentNoiseStates[n].seed,&state)
            || memcmp(&state,&before,sizeof(state))) return 1;
        if(initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel(-1,0,&state)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&state,&before,sizeof(state))) return 1;
    }
    {
        const char *biomes[]={"minecraft:frozen_peaks","jagged_peaks","snowy_slopes","stony_peaks"};
        BedrockSurfaceNamedState registry[]={{{"minecraft:stone","{}"},1},
            {{"minecraft:packed_ice","{}"},4},{{"minecraft:stone","{}"},2}};
        for(int i=0;i<4;i++)
        {
            BedrockSteepSurfaceParameters p;
            if(getBedrockSteepSurfaceParametersModel(MCBE_1_18_30,biomes[i],&p)
                || p.directions.north!=1 || p.directions.south || p.directions.west
                || p.directions.east!=1 || strcmp(p.material.name,i?"minecraft:stone":"minecraft:packed_ice")
                || strcmp(p.material.statesJson,"{}")) return 1;
            uint32_t material=123;
            if(bindBedrockSteepSurfaceMaterialModel(MCBE_1_18_30,&p,registry,2,&material)
                || material!=(uint32_t)(i?1:4)) return 1;
            material=123;
            if(bindBedrockSteepSurfaceMaterialModel(MCBE_1_18_30,&p,NULL,0,&material)!=BEDROCK_UNSUPPORTED
                || material!=123) return 1;
            if(i && (bindBedrockSteepSurfaceMaterialModel(MCBE_1_18_30,&p,registry,3,&material)!=BEDROCK_INVALID_ARGUMENT
                || material!=123)) return 1;
            p.directions.south=2;
            if(bindBedrockSteepSurfaceMaterialModel(MCBE_1_18_30,&p,registry,2,&material)!=BEDROCK_INVALID_ARGUMENT
                || material!=123) return 1;
            BedrockSteepSurfaceParameters saved=p;
            if(getBedrockSteepSurfaceParametersModel(MCBE_1_18_30,"plains",&p)!=BEDROCK_UNSUPPORTED
                || memcmp(&p,&saved,sizeof(p))) return 1;
        }
    }
    BedrockSurfaceBlockFacts facts[]={
        {0x53fd8b8,0,0,0},{0x53fd928,3,0,0},{0x53fd8b8,3,0,0},
        {0x53fd9a8,5,0,1},{0x53fdf40,20,0,0}};
    BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=5;
    uint32_t blocks[256*64];uint16_t map[256];
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int top=(x*17+z*11+x*z*3)%63;
        for(int y=0;y<64;y++) blocks[(x*16+z)*64+y]=y<=top?1:(y%2?2:0);
        if((z*16+x)%3==0) blocks[(x*16+z)*64+top]=3;
    }
    for(size_t n=0;n<sizeof(steepSurfaceFixtures)/sizeof(*steepSurfaceFixtures);n++)
    {
        int origin=steepSurfaceFixtures[n].origin;
        for(int i=0;i<256;i++) map[i]=(uint16_t)(i%4==0?origin+(i*13)%90-20:
            i%4==1?0:i%4==2?65535:32768);
        for(int flags=0;flags<16;flags++)
        {
            BedrockSurfaceSlopeDirections d={flags&1,(flags>>1)&1,(flags>>2)&1,(flags>>3)&1};
            uint64_t hash=UINT64_C(14695981039346656037);
            for(int z=0;z<16;z++) for(int x=0;x<16;x++)
            {
                uint32_t state;
                if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&d,blocks,64,
                    steepSurfaceFixtures[n].map?map:NULL,steepSurfaceFixtures[n].map?256:0,
                    (int16_t)origin,x-16,z-16,4,&state)) return 1;
                hash=(hash^state)*UINT64_C(1099511628211);
            }
            if(hash!=steepSurfaceFixtures[n].hash[flags]) return 1;
        }
    }
    BedrockSurfaceSlopeDirections north={1,0,0,0};uint32_t state=123;
    if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&north,blocks,64,map,1,0,8,8,4,&state)
        !=BEDROCK_INVALID_ARGUMENT || state!=123) return 1;
    north.north=2;
    if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&north,blocks,64,NULL,0,0,8,8,4,&state)
        !=BEDROCK_INVALID_ARGUMENT || state!=123) return 1;
    north.north=1;
    /* The decision must use current blocks, not cached generated heights. */
    for(int y=0;y<64;y++)
    {
        blocks[(8*16+7)*64+y]=y<=10?1:2;
        blocks[(8*16+9)*64+y]=y<=14?3:0;
    }
    if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&north,blocks,64,NULL,0,0,8,8,4,&state)
        || state!=4) return 1;
    blocks[(8*16+9)*64+14]=0;
    if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&north,blocks,64,NULL,0,0,8,8,4,&state)
        || state!=UINT32_MAX) return 1;
    blocks[(8*16+7)*64+63]=5;state=123;
    if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&north,blocks,64,NULL,0,0,8,8,4,&state)
        !=BEDROCK_INVALID_ARGUMENT || state!=123) return 1;
    if(selectBedrockSteepSurfaceOverrideModel(MCBE_1_18_30,&c,&north,blocks,64,NULL,0,0,8,8,UINT32_MAX,&state)
        || state!=UINT32_MAX) return 1;
    return 0;
}

static int testMixedOverworldPainting(void)
{
    const char *names[]={"air","water","stone","bedrock","grass","dirt","ice","sandstone",
        "red_sandstone","sand","gravel","snow","packed_ice","waterlily","hardened_clay",
        "stained_hardened_clay","dirt","sand"};
    const char *colors[]={"orange","magenta","light_blue","yellow","lime","pink","gray","silver",
        "cyan","purple","blue","brown","green","red","black"};
    BedrockSurfaceNamedState registry[33];char colorJson[15][64];char fullNames[18][64];
    for(int i=0;i<18;i++)
    {
        snprintf(fullNames[i],sizeof(fullNames[i]),"minecraft:%s",names[i]);
        registry[32-i]=(BedrockSurfaceNamedState){{fullNames[i],i==16?"{\"dirt_type\":\"coarse\"}":
            i==17?"{\"sand_type\":\"red\"}":"{}"},i};
    }
    for(int i=0;i<15;i++)
    {
        snprintf(colorJson[i],sizeof(colorJson[i]),"{\"color\":\"%s\"}",colors[i]);
        registry[14-i]=(BedrockSurfaceNamedState){{"minecraft:stained_hardened_clay",colorJson[i]},18+i};
    }
    BedrockSurfaceBlockFacts facts[33];BedrockSurfaceRegistryBindings globals;
    BedrockMesaSurfaceStates118 painting;BedrockMesaNoise118 mesaNoise;
    BedrockBiomeTemperatureNoise fixed;BedrockFrozenSurfaceNoise frozenNoise;
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,33,facts,&globals)
        || bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,registry,33,&painting)
        || initBedrockMesaNoise118Model(MCBE_1_18_30,42,&mesaNoise)
        || initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&fixed)
        || initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,42,&frozenNoise)) return 1;
    BedrockRandom bandStream;bedrockSetSeed(&bandStream,42);uint8_t bands[192];
    if(generateBedrockMesaBands118Model(MCBE_1_18_30,&bandStream,bands)) return 1;
    {
        uint32_t column[16],output[16];BedrockSurfaceColumnContext c={0};
        for(int i=0;i<16;i++) column[i]=2;
        c.facts=facts;c.stateCount=33;c.seaLevel=63;
        for(int bound=16;bound<=100;bound+=84) {
            c.lowerScanBound=bound;BedrockRandom rng,expected;bedrockSetSeed(&rng,42);expected=rng;
            float draw=bedrockNextFloat(&expected);int thickness=-1;
            if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&painting,bands,column,16,
                0,0,0,0,&rng,output,&thickness) || memcmp(column,output,sizeof(column))
                || memcmp(&rng,&expected,sizeof(rng)) || thickness!=(int)(3+draw*.25f)) return 1;
        }
    }
    BedrockLegacyMesaSurface legacySurface;
    if(initBedrockLegacyMesaSurfaceModel(MCBE_1_18_30,42,&legacySurface)) return 1;
    const char *biomes[]={"mesa","mesa_bryce","mesa_plateau","mesa_plateau_mutated",
        "mesa_plateau_stone","mesa_plateau_stone_mutated"};
    BedrockMesaSurfaceMaterials mesaMaterials[6];BedrockSurfaceMaterials ordinary[2];
    for(int i=0;i<6;i++)
    {
        BedrockMesaSurfaceParameters p;
        if(getBedrockMesaSurfaceParametersModel(MCBE_1_18_30,biomes[i],&p)
            || bindBedrockMesaSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,33,mesaMaterials+i)
            || mesaMaterials[i].clay!=painting.clay || mesaMaterials[i].hardClay!=painting.hardClay) return 1;
    }
    for(int i=0;i<2;i++)
    {
        BedrockSurfaceParameters p;
        if(getBedrockSurfaceParametersModel(MCBE_1_18_30,i?"beach":"plains",&p)
            || bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,33,ordinary+i)) return 1;
    }
    uint32_t blocks[256*128],out[256*128],alias[256*128];float noise[256];
    int builders[256];BedrockSurfaceColumnContext contexts[256];
    BedrockMesaSurfaceChunkColumn118 mesa[256];BedrockBiomeTemperatureParameters temperatures[256];
    BedrockLegacyMesaSurfaceChunkColumn legacy[256];
    BedrockSurfaceColumnRandomResult results[256],saved[256];
    BedrockSurfaceSlopeDirections slopeDirections[256];uint32_t slopeMaterials[256];uint16_t heightMap[256];
    BedrockSteepSurfaceParameters mountain[4];uint32_t mountainMaterials[4];
    const char *mountainBiomes[]={"frozen_peaks","jagged_peaks","snowy_slopes","stony_peaks"};
    for(int i=0;i<4;i++)
        if(getBedrockSteepSurfaceParametersModel(MCBE_1_18_30,mountainBiomes[i],mountain+i)
            || bindBedrockSteepSurfaceMaterialModel(MCBE_1_18_30,mountain+i,registry,33,mountainMaterials+i)) return 1;
    BedrockSteepSurfaceChunkInput steep={slopeDirections,slopeMaterials,heightMap,256,0};
    const int kinds[]={BEDROCK_BUILDER_NONE,BEDROCK_BUILDER_DEFAULT,BEDROCK_BUILDER_SWAMP,
        BEDROCK_BUILDER_FROZEN_OCEAN,BEDROCK_BUILDER_MESA_118,BEDROCK_BUILDER_MESA_PRE_118};
    for(int both=0;both<3;both++)
    {
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int n=z*16+x,kind=(x+2*z)%(both?6:5),offset=(x*16+z)*128,top=60+(n*7)%64;
        int biome=both?(n/5)%6:n%6;
        if(both==2) { if(n==49) top=90;if(n==81) top=93;if(n==64 || n==66) top=80; }
        for(int y=0;y<128;y++) blocks[offset+y]=y<=top?2:0;
        blocks[offset]=3;blocks[offset+25]=0;blocks[offset+45]=14;
        if(kind==2 && !(both==2 && n==64)) { blocks[offset+63]=0;for(int y=64;y<128;y++) blocks[offset+y]=14; }
        if(kind==3) for(int y=55;y<64;y++) blocks[offset+y]=1;
        builders[n]=kinds[kind];noise[n]=both==2?(float[]){-12,0,6,10}[(n/4)%4]:(float[]){-9,0,6,10}[n%4];
        contexts[n]=(BedrockSurfaceColumnContext){0};contexts[n].facts=facts;contexts[n].stateCount=33;
        contexts[n].materials=kind>=4?mesaMaterials[biome].surface:ordinary[n%2];
        memcpy(contexts[n].globals,globals.globals,sizeof(globals.globals));
        contexts[n].steepOverride=UINT32_MAX;contexts[n].startY=127;
        contexts[n].lowerScanBound=0;contexts[n].seaLevel=64;contexts[n].useSeaLevel=1;
        mesa[n]=(BedrockMesaSurfaceChunkColumn118){&mesaNoise,&painting,bands,-64,
            mesaMaterials[biome].brycePillars,mesaMaterials[biome].hasForest};
        legacy[n]=(BedrockLegacyMesaSurfaceChunkColumn){&legacySurface,&painting,
            mesaMaterials[biome].brycePillars,mesaMaterials[biome].hasForest};
        temperatures[n]=(BedrockBiomeTemperatureParameters){0,0};
        slopeDirections[n]=mountain[n%4].directions;slopeMaterials[n]=mountainMaterials[n%4];heightMap[n]=128;
    }
    BedrockFrozenSurfaceChunkInput frozen={&frozenNoise,temperatures,12,11};
    BedrockRandom rng;bedrockSetSeed(&rng,123);bedrockSkip(&rng,137);BedrockRandom initial=rng;
    if(applyBedrockSurfaceChunkWithSteepModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,both?legacy:NULL,both==2?&steep:NULL,
        -32,16,blocks,128,noise,globals.floorState,13,&rng,out,results)) return 1;
    for(int x=0;x<16;x++) for(int z=0;z<16;z++)
    {
        int n=z*16+x;uint64_t hash=UINT64_C(14695981039346656037);
        for(int y=0;y<128;y++) hash=(hash^out[(x*16+z)*128+y])*UINT64_C(1099511628211);
        if(hash!=(both==2?mixedOverworldSteep[n].hash:both?mixedOverworldBoth[n].hash:mixedOverworld[n].hash)
            || results[n].floorDepth!=(both==2?mixedOverworldSteep[n].floor:both?mixedOverworldBoth[n].floor:mixedOverworld[n].floor)
            || results[n].thickness!=(both==2?mixedOverworldSteep[n].depth:both?mixedOverworldBoth[n].depth:mixedOverworld[n].depth)
            || results[n].sandDraws!=(size_t)(both==2?mixedOverworldSteep[n].draws:both?mixedOverworldBoth[n].draws:mixedOverworld[n].draws))
        { fprintf(stderr,"Mixed Overworld mode%d column %d (%d,%d) differs\n",both,n,x,z);return 1; }
    }
    BedrockRandom final=rng;memcpy(saved,results,sizeof(saved));
    for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=(both==2?mixedOverworldSteepNext[i]:both?mixedOverworldBothNext[i]:mixedOverworldNext[i])) return 1;
    rng=initial;memcpy(alias,blocks,sizeof(alias));
    if(applyBedrockSurfaceChunkWithSteepModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,legacy,both==2?&steep:NULL,
        -32,16,alias,128,noise,globals.floorState,13,&rng,alias,results)
        || memcmp(alias,out,sizeof(out)) || memcmp(results,saved,sizeof(saved))
        || memcmp(&rng,&final,sizeof(rng))) return 1;
    if(both)
    {
        if(applyBedrockSurfaceChunkWithMesa118Model(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,
            -32,16,blocks,128,noise,globals.floorState,13,&rng,out,results)!=BEDROCK_UNSUPPORTED
            || memcmp(out,alias,sizeof(out)) || memcmp(results,saved,sizeof(saved))
            || memcmp(&rng,&final,sizeof(rng))) return 1;
        if(applyBedrockSurfaceChunkWithMesaModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,NULL,
            -32,16,blocks,128,noise,globals.floorState,13,&rng,out,results)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,alias,sizeof(out)) || memcmp(results,saved,sizeof(saved))
            || memcmp(&rng,&final,sizeof(rng))) return 1;
    }
    else
    {
        rng=initial;
        if(applyBedrockSurfaceChunkWithMesa118Model(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,
            -32,16,blocks,128,noise,globals.floorState,13,&rng,out,results)
            || memcmp(out,alias,sizeof(out)) || memcmp(results,saved,sizeof(saved))
            || memcmp(&rng,&final,sizeof(rng))) return 1;
    }
    /* Force a late error after all earlier columns painted; no state publishes. */
    noise[255]=NAN;builders[255]=both?BEDROCK_BUILDER_MESA_PRE_118:BEDROCK_BUILDER_MESA_118;BedrockRandom before=rng;
    if(applyBedrockSurfaceChunkWithSteepModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,legacy,both==2?&steep:NULL,
        -32,16,blocks,128,noise,globals.floorState,13,&rng,out,results)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(alias,out,sizeof(out)) || memcmp(results,saved,sizeof(saved))
        || memcmp(&rng,&before,sizeof(rng))) return 1;
    if(both==2)
    {
        noise[255]=0;builders[255]=BEDROCK_BUILDER_DEFAULT;slopeDirections[255].north=2;
        if(applyBedrockSurfaceChunkWithSteepModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,mesa,legacy,&steep,
            -32,16,blocks,128,noise,globals.floorState,13,&rng,out,results)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(alias,out,sizeof(out)) || memcmp(results,saved,sizeof(saved))
            || memcmp(&rng,&before,sizeof(rng))) return 1;
    }
    }
    {
        static uint32_t base[256*128],manual[256*128],automatic[256*128];
        static BedrockSurfaceColumnContext ctx[256];
        BedrockGenerator generator;BedrockSurfaceNoise surface;BedrockSurfaceAdjustmentNoise adjustment;
        BedrockMesaNoise118 seededMesa;BedrockRandom stream,reference,bandRng;
        BedrockSurfaceColumnRandomResult manualResults[256],automaticResults[256];
        BedrockMesaSurfaceChunkColumn118 explicitMesa[256];uint8_t seededBands[192];
        int16_t heights[256];int ids[256];
        if(setupBedrockGenerator(&generator,MCBE_1_18_30,0) || applyBedrockSeed(&generator,DIM_OVERWORLD,1)
            || initBedrockSurfaceNoiseModel(MCBE_1_18_30,&surface,1)
            || initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,1,&adjustment)
            || initBedrockMesaNoise118Model(MCBE_1_18_30,1,&seededMesa)) return 1;
        bedrockSetSeed(&bandRng,1);
        if(generateBedrockMesaBands118Model(MCBE_1_18_30,&bandRng,seededBands)) return 1;
        for(int i=0;i<256;i++) {
            heights[i]=72;ctx[i]=(BedrockSurfaceColumnContext){0};ctx[i].facts=facts;ctx[i].stateCount=33;
            ctx[i].steepOverride=UINT32_MAX;ctx[i].useSeaLevel=1;
            for(int y=0;y<128;y++) base[i*128+y]=y<72?2:0;
            explicitMesa[i]=(BedrockMesaSurfaceChunkColumn118){&seededMesa,&painting,seededBands,0,1,0};
        }
        if(sampleBedrockSurfaceProviderBiomesModel(&generator,1,-19488,0,-4128,128,heights,ids)) return 1;
        for(int i=0;i<256;i++) if(ids[i]!=eroded_badlands) return 1;
        if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,-1218,-258)) return 1;
        reference=stream;BedrockTerrainSurfacePipeline pipe={0};
        pipe.generator=&generator;pipe.surfaceNoise=&surface;pipe.adjustmentNoise=&adjustment;
        pipe.temperatureNoise=&fixed;pipe.states=registry;pipe.stateCount=33;pipe.contexts=ctx;
        pipe.mesa=explicitMesa;pipe.providerSeed=1;pipe.airState=0;pipe.floorState=globals.floorState;
        pipe.upperState=13;pipe.chunkX=-1218;pipe.chunkZ=-258;pipe.bottom=0;pipe.top=320;
        pipe.worldSeaLevel=63;pipe.mesa118=1;
        int status=applyBedrockTerrainSurfacePipelineModel(&pipe,base,128,&reference,manual,manualResults);
        if(status) { fprintf(stderr,"manual mesa pipeline status %d\n",status);return 1; }
        if(!memcmp(base,manual,sizeof(base))) { fputs("mesa pipeline painted no blocks\n",stderr);return 1; }
        pipe.mesa=NULL;pipe.vanillaMesa=explicitMesa;
        status=applyBedrockTerrainSurfacePipelineModel(&pipe,base,128,&stream,automatic,automaticResults);
        if(status || memcmp(manual,automatic,sizeof(manual))
            || memcmp(manualResults,automaticResults,sizeof(manualResults)) || memcmp(&stream,&reference,sizeof(stream))) {
            fprintf(stderr,"derived mesa pipeline status %d\n",status);return 1;
        }
        {
            static BedrockOverworldSurfaceSetup setup;
            BedrockMesaSurfaceChunkColumn118 shared={NULL,&painting,NULL,0,0,0};
            if(initBedrockOverworldSurfaceSetupModel(MCBE_1_18_30,1,1,&setup)
                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,-1218,-258)) return 1;
            pipe.vanillaMesa=&shared;pipe.surfaceSetup=&setup;pipe.temperatureNoise=NULL;pipe.adjustmentNoise=NULL;
            status=applyBedrockTerrainSurfacePipelineModel(&pipe,base,128,&stream,automatic,automaticResults);
            if(status || memcmp(manual,automatic,sizeof(manual))
                || memcmp(manualResults,automaticResults,sizeof(manualResults)) || memcmp(&stream,&reference,sizeof(stream))) return 1;
            if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,-1218,-258)) return 1;
            pipe.vanillaMesa=NULL;pipe.deriveVanillaSpecialized=1;
            status=applyBedrockTerrainSurfacePipelineModel(&pipe,base,128,&stream,automatic,automaticResults);
            if(status || memcmp(manual,automatic,sizeof(manual))
                || memcmp(manualResults,automaticResults,sizeof(manualResults)) || memcmp(&stream,&reference,sizeof(stream))) return 1;
            pipe.deriveVanillaSpecialized=0;
            pipe.vanillaMesa=explicitMesa;pipe.surfaceSetup=NULL;pipe.temperatureNoise=&fixed;pipe.adjustmentNoise=&adjustment;
        }
        {
            uint32_t shortBlocks[256*16],shortOut[256*16];int lower[256],empty=0;
            if(sampleBedrockSurfaceLowerBoundsModel(&generator,NULL,-19488,-4128,64,320,NULL,lower)) return 1;
            for(int i=0;i<256;i++) {
                if(lower[i]<0) return 1;
                if(lower[i]>=16) empty++;
                for(int y=0;y<16;y++) shortBlocks[i*16+y]=y<8?2:0;
            }
            if(!empty || initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,-1218,-258)) return 1;
            pipe.bottom=64;
            status=applyBedrockTerrainSurfacePipelineModel(&pipe,shortBlocks,16,&stream,shortOut,automaticResults);
            if(status) { fprintf(stderr,"short mesa pipeline status %d\n",status);return 1; }
        }
    }
    {
        static uint32_t base[256*128],manual[256*128],automatic[256*128];
        static BedrockSurfaceColumnContext ctx[256];static BedrockOverworldSurfaceSetup setup;
        BedrockGenerator g;BedrockSurfaceNoise surface;BedrockRandom rng,reference;
        BedrockSurfaceColumnRandomResult a[256],b[256];int16_t heights[256];int ids[256];
        if(setupBedrockGenerator(&g,MCBE_1_18_30,0) || applyBedrockSeed(&g,DIM_OVERWORLD,1)
            || initBedrockSurfaceNoiseModel(MCBE_1_18_30,&surface,1)
            || initBedrockOverworldSurfaceSetupModel(MCBE_1_18_30,1,1,&setup)) return 1;
        for(int i=0;i<256;i++) { heights[i]=128;ctx[i]=(BedrockSurfaceColumnContext){0};
            ctx[i].facts=facts;ctx[i].stateCount=33;ctx[i].steepOverride=UINT32_MAX;ctx[i].useSeaLevel=1;
            memcpy(ctx[i].globals,globals.globals,sizeof(globals.globals));
            for(int y=0;y<128;y++) base[i*128+y]=y==62?0:2; }
        if(sampleBedrockSurfaceProviderBiomesModel(&g,1,-18976,0,1504,128,heights,ids)) return 1;
        for(int i=0;i<256;i++) if(ids[i]!=swamp) return 1;
        if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1186,94)) return 1;
        reference=rng;BedrockTerrainSurfacePipeline pipe={0};
        pipe.generator=&g;pipe.surfaceNoise=&surface;pipe.surfaceSetup=&setup;pipe.states=registry;
        pipe.stateCount=33;pipe.contexts=ctx;pipe.providerSeed=1;pipe.airState=0;pipe.floorState=globals.floorState;
        pipe.upperState=13;pipe.chunkX=-1186;pipe.chunkZ=94;pipe.bottom=0;pipe.top=320;pipe.worldSeaLevel=63;pipe.mesa118=1;
        if(applyBedrockTerrainSurfacePipelineModel(&pipe,base,128,&reference,manual,a)) return 1;
        { int found=0;for(int i=0;i<256*128;i++) found+=manual[i]==13;if(!found) return 1; }
        pipe.upperState=0;pipe.deriveVanillaSpecialized=1;
        if(applyBedrockTerrainSurfacePipelineModel(&pipe,base,128,&rng,automatic,b)
            || memcmp(manual,automatic,sizeof(manual)) || memcmp(a,b,sizeof(a)) || memcmp(&rng,&reference,sizeof(rng))) return 1;
    }
    return 0;
}

static int testTerrainSurfaceFacts(void)
{
    {
        const char *colors[]={"white","orange","magenta","light_blue","yellow","lime","pink","gray",
            "silver","cyan","purple","blue","brown","green","red","black"};
        BedrockSurfaceBlockFacts facts;
        BedrockSurfaceMaterialName clay={"minecraft:hardened_clay","{}"};
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&clay,&facts)
            || facts.type!=0x53fdf38 || facts.materialKind!=3 || facts.aboveGapFlag) return 1;
        clay.name="minecraft:stained_hardened_clay";
        for(int i=0;i<16;i++)
        {
            char json[64];snprintf(json,sizeof(json),"{\"color\":\"%s\"}",colors[i]);
            clay.statesJson=json;
            if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&clay,&facts)
                || facts.type!=0x53fdef0 || facts.materialKind!=3 || facts.variant!=i
                || facts.aboveGapFlag) return 1;
        }
        const char *bad[]={"{\"color\":\"light_gray\"}","{\"color\":\"white\",\"extra\":0}",
            "{\"color\":\"white\"} ","{\"color\":\"\"}","{\"color\":\"White\"}"};
        BedrockSurfaceBlockFacts saved=facts;
        for(size_t i=0;i<sizeof(bad)/sizeof(*bad);i++)
        {
            clay.statesJson=bad[i];
            if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&clay,&facts)!=BEDROCK_UNSUPPORTED
                || memcmp(&facts,&saved,sizeof(facts))) return 1;
        }
        clay.name="minecraft:dirt";
        const char *dirt[]={"{\"dirt_type\":\"normal\"}","{\"dirt_type\":\"coarse\"}"};
        for(int i=0;i<2;i++)
        {
            clay.statesJson=dirt[i];
            if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&clay,&facts)
                || facts.type!=0x53fd978 || facts.materialKind!=1 || facts.variant!=i
                || facts.aboveGapFlag) return 1;
        }
        saved=facts;clay.statesJson="{\"dirt_type\":\"podzol\"}";
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&clay,&facts)!=BEDROCK_UNSUPPORTED
            || memcmp(&facts,&saved,sizeof(facts))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts;
        BedrockSurfaceMaterialName soul={"minecraft:soul_sand","{}"};
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&soul,&facts)
            || facts.type!=0x53fdc60 || facts.materialKind!=15 || facts.variant || facts.aboveGapFlag) return 1;
        BedrockSurfaceBlockFacts saved=facts;soul.statesJson="{\"unverified\":1}";
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&soul,&facts)!=BEDROCK_UNSUPPORTED
            || memcmp(&facts,&saved,sizeof(facts))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts;
        BedrockSurfaceMaterialName ice={"minecraft:packed_ice","{}"};
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&ice,&facts)
            || facts.type!=0x53fdf40 || facts.materialKind!=20 || facts.aboveGapFlag || facts.variant) return 1;
        BedrockSurfaceBlockFacts saved=facts;ice.statesJson="{\"unverified\":1}";
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&ice,&facts)!=BEDROCK_UNSUPPORTED
            || memcmp(&facts,&saved,sizeof(facts))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts;
        BedrockSurfaceMaterialName lily={"minecraft:waterlily","{}"};
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&lily,&facts)
            || facts.type!=0x53fdd10 || facts.materialKind!=9 || facts.aboveGapFlag || facts.variant) return 1;
        BedrockSurfaceBlockFacts saved=facts;lily.statesJson="{\"unverified\":1}";
        if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&lily,&facts)!=BEDROCK_UNSUPPORTED
            || memcmp(&facts,&saved,sizeof(facts))) return 1;
    }
    BedrockSurfaceBlockFacts facts[27]={0};
    const char *names[]={"minecraft:stone","minecraft:deepslate","minecraft:air",
        "minecraft:water","minecraft:lava","minecraft:flowing_water","minecraft:flowing_lava",
        "minecraft:copper_ore","minecraft:raw_copper_block","minecraft:stone",
        "minecraft:deepslate_iron_ore","minecraft:raw_iron_block","minecraft:tuff",
        "minecraft:bedrock","minecraft:grass","minecraft:dirt","minecraft:ice",
        "minecraft:sandstone","minecraft:red_sandstone","minecraft:sand","minecraft:gravel",
        "minecraft:snow","minecraft:mycelium","minecraft:crimson_nylium","minecraft:warped_nylium",
        "minecraft:netherrack","minecraft:sand"};
    BedrockSurfaceNamedState registry[27];
    for(int i=0;i<27;i++)
    {
        registry[26-i].state=i;registry[26-i].material.name=names[i];
        registry[26-i].material.statesJson=i==9?"{\"stone_type\":\"granite\"}":
            i==26?"{\"sand_type\":\"red\"}":"{}";
    }
    BedrockSurfaceRegistryBindings bindings;
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,27,facts,&bindings)
        || bindings.floorState!=13) return 1;
    {
        BedrockSurfaceNamedState mesa[45];memcpy(mesa,registry,sizeof(registry));
        mesa[27]=(BedrockSurfaceNamedState){{"minecraft:hardened_clay","{}"},27};
        mesa[28]=(BedrockSurfaceNamedState){{"minecraft:stained_hardened_clay","{}"},28};
        const char *colors[]={"orange","magenta","light_blue","yellow","lime","pink","gray",
            "silver","cyan","purple","blue","brown","green","red","black"};
        char json[15][64];
        for(int i=0;i<15;i++)
        {
            snprintf(json[i],sizeof(json[i]),"{\"color\":\"%s\"}",colors[i]);
            mesa[29+i]=(BedrockSurfaceNamedState){{"stained_hardened_clay",json[i]},29+i};
        }
        mesa[44]=(BedrockSurfaceNamedState){{"dirt","{\"dirt_type\":\"coarse\"}"},44};
        BedrockMesaSurfaceStates118 resolved;
        if(bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,mesa,45,&resolved)
            || resolved.air!=2 || resolved.stone || resolved.bedrock!=13
            || resolved.clay!=28 || resolved.hardClay!=27 || resolved.grass!=14
            || resolved.dirtVariant1!=44 || resolved.colors[0]!=28) return 1;
        for(int i=1;i<16;i++) if(resolved.colors[i]!=(uint32_t)(28+i)) return 1;
        BedrockMesaSurfaceStates118 saved=resolved;
        /* Missing coarse dirt, missing a color, and duplicate default aliases
         * must leave the complete previously bound result unchanged. */
        if(bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,mesa,44,&resolved)!=BEDROCK_UNSUPPORTED
            || memcmp(&saved,&resolved,sizeof(saved))) return 1;
        mesa[43].material=(BedrockSurfaceMaterialName){"end_stone","{}"};
        if(bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,mesa,45,&resolved)!=BEDROCK_UNSUPPORTED
            || memcmp(&saved,&resolved,sizeof(saved))) return 1;
        mesa[43].material=(BedrockSurfaceMaterialName){"stained_hardened_clay",json[14]};
        mesa[29].material.statesJson="{\"color\":\"white\"}";
        if(bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,mesa,45,&resolved)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&saved,&resolved,sizeof(saved))) return 1;
        mesa[29].material.statesJson=json[0];
        mesa[44].material.statesJson="{\"dirt_type\":\"normal\"}";
        if(bindBedrockMesaSurfaceStates118Model(MCBE_1_18_30,mesa,45,&resolved)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&saved,&resolved,sizeof(saved))) return 1;
    }
    {
        BedrockSurfaceNamedState extended[33];memcpy(extended,registry,sizeof(registry));
        extended[27]=(BedrockSurfaceNamedState){0};extended[27].state=27;
        extended[27].material.name="minecraft:packed_ice";extended[27].material.statesJson="{}";
        extended[28]=(BedrockSurfaceNamedState){0};extended[28].state=28;
        extended[28].material.name="minecraft:end_stone";extended[28].material.statesJson="{}";
        extended[29]=(BedrockSurfaceNamedState){0};extended[29].state=29;
        extended[29].material.name="minecraft:soul_sand";extended[29].material.statesJson="{}";
        const char *cappedNames[]={"minecraft:basalt","minecraft:blackstone","minecraft:soul_soil"};
        for(int i=0;i<3;i++) extended[30+i]=(BedrockSurfaceNamedState){{cappedNames[i],"{}"},30+i};
        BedrockSurfaceBlockFacts frozenFacts[33];BedrockSurfaceRegistryBindings frozenBindings;
        if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,extended,33,frozenFacts,&frozenBindings)
            || frozenFacts[27].type!=0x53fdf40 || frozenFacts[27].materialKind!=20
            || frozenFacts[27].aboveGapFlag || frozenFacts[21].materialKind!=22
            || frozenFacts[28].type!=0x53fdd40 || frozenFacts[28].materialKind!=3
            || frozenFacts[28].aboveGapFlag || frozenFacts[28].variant
            || frozenFacts[29].type!=0x53fdc60 || frozenFacts[29].materialKind!=15
            || frozenFacts[29].aboveGapFlag || frozenFacts[29].variant
            || frozenBindings.floorState!=bindings.floorState
            || memcmp(frozenBindings.globals,bindings.globals,sizeof(bindings.globals))) return 1;
        const uint32_t handles[]={0x53fe878,0x53fe9c8,0x53fe888};
        for(int i=0;i<3;i++)
        {
            if(frozenFacts[30+i].type!=handles[i] || frozenFacts[30+i].materialKind!=(i==2?15:3)
                || frozenFacts[30+i].variant || frozenFacts[30+i].aboveGapFlag) return 1;
            BedrockSurfaceMaterialName unsupported={cappedNames[i],"{\"unverified\":true}"};
            BedrockSurfaceBlockFacts before=frozenFacts[30+i];
            if(getBedrockSurfaceStateFactsModel(MCBE_1_18_30,&unsupported,frozenFacts+30+i)!=BEDROCK_UNSUPPORTED
                || memcmp(&before,frozenFacts+30+i,sizeof(before))) return 1;
        }
    }
    BedrockSurfaceBlockFacts savedFacts[27];memcpy(savedFacts,facts,sizeof(facts));
    BedrockSurfaceRegistryBindings savedBindings=bindings;
    const char *savedJson=registry[26].material.statesJson;
    registry[26].material.statesJson="{\"unverified\":true}";
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,27,facts,&bindings)!=BEDROCK_UNSUPPORTED
        || memcmp(facts,savedFacts,sizeof(facts)) || memcmp(&bindings,&savedBindings,sizeof(bindings))) return 1;
    registry[26].material.statesJson=savedJson;
    registry[26].state=27;
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,27,facts,&bindings)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(facts,savedFacts,sizeof(facts)) || memcmp(&bindings,&savedBindings,sizeof(bindings))) return 1;
    registry[26].state=26;
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,27,facts,&bindings)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(facts,savedFacts,sizeof(facts)) || memcmp(&bindings,&savedBindings,sizeof(bindings))) return 1;
    registry[26].state=0;
    registry[0].material.statesJson="{\"sand_type\":\"normal\"}";
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,27,facts,&bindings)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(facts,savedFacts,sizeof(facts)) || memcmp(&bindings,&savedBindings,sizeof(bindings))) return 1;
    registry[0].material.statesJson="{\"sand_type\":\"red\"}";
    BedrockSurfaceNamedState missingFloor[7];
    const char *globalNames[]={"air","water","ice","sandstone","red_sandstone","sand","gravel"};
    for(int i=0;i<7;i++) { missingFloor[i].state=i;missingFloor[i].material.name=globalNames[i];missingFloor[i].material.statesJson="{}"; }
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,missingFloor,7,facts,&bindings)!=BEDROCK_UNSUPPORTED
        || memcmp(facts,savedFacts,sizeof(facts)) || memcmp(&bindings,&savedBindings,sizeof(bindings))) return 1;
    BedrockSurfaceColumnContext c={0};
    c.facts=facts;c.stateCount=27;c.steepOverride=UINT32_MAX;
    BedrockSurfaceParameters parameters;
    if(getBedrockSurfaceParametersModel(MCBE_1_18_30,"plains",&parameters)
        || bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&parameters,registry,27,&c.materials)) return 1;
    memcpy(c.globals,bindings.globals,sizeof(c.globals));
    c.materials.depth=7;c.startY=15;c.lowerScanBound=-1;c.thickness=2;
    {
        uint32_t column[16]={0},out[16];size_t used=999;
        c.startY=-2;c.lowerScanBound=0;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,16,out,&used)
            || used || memcmp(column,out,sizeof(out))) return 1;
        c.startY=4;c.lowerScanBound=5;used=999;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,16,out,&used)
            || used || memcmp(column,out,sizeof(out))) return 1;
        c.startY=-2;c.lowerScanBound=-3;used=999;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,16,out,&used)!=BEDROCK_INVALID_ARGUMENT
            || used!=999 || memcmp(column,out,sizeof(out))) return 1;
        c.startY=-2;c.lowerScanBound=0;
        BedrockRandom stream,expected;
        if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,0,0)) return 1;
        expected=stream;unsigned floor=2+(bedrockNextUInt(&expected)&3);bedrockNextFloat(&expected);
        BedrockSurfaceColumnRandomResult result;
        if(applyBedrockSeededSurfaceColumnModel(MCBE_1_18_30,&c,column,16,0,bindings.floorState,&stream,out,&result)
            || result.floorDepth!=(int)floor || result.sandDraws || memcmp(&stream,&expected,sizeof(stream))) return 1;
        for(unsigned y=0;y<16;y++) if(out[y]!=(y<floor?bindings.floorState:column[y])) return 1;
        c.startY=15;c.lowerScanBound=-1;
    }
    const int fluids[]={BEDROCK_TERRAIN_WATER,BEDROCK_TERRAIN_FLOWING_WATER,
        BEDROCK_TERRAIN_LAVA,BEDROCK_TERRAIN_FLOWING_LAVA,16,21};
    for(int i=0;i<6;i++)
    {
        uint32_t column[16],out[16];size_t used=999;
        for(int y=0;y<16;y++) column[y]=y<6?BEDROCK_TERRAIN_DEEPSLATE:BEDROCK_TERRAIN_AIR;
        column[6]=column[7]=BEDROCK_TERRAIN_STONE;column[8]=fluids[i];
        c.useSeaLevel=0;c.aboveGapUpdates=0;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,16,out,&used)
            || used || out[7]!=(uint32_t)(i<2 || i==4?15:14) || out[6]!=15
            || out[8]!=(uint32_t)fluids[i] || out[5]!=BEDROCK_TERRAIN_DEEPSLATE) return 1;
        /* Both water and lava expose a gap flag, even though only water
         * sets the reference height. They convert sand immediately above. */
        c.useSeaLevel=1;c.aboveGapUpdates=1;c.materials.states[0]=19;
        column[8]=BEDROCK_TERRAIN_STONE;column[7]=fluids[i];column[6]=BEDROCK_TERRAIN_DEEPSLATE;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,16,out,&used)
            || used || out[8]!=(uint32_t)(i<4?17:19) || out[7]!=(uint32_t)fluids[i]) return 1;
        c.materials.states[0]=14;
    }
    const int solids[]={BEDROCK_TERRAIN_DEEPSLATE,BEDROCK_TERRAIN_COPPER_ORE,
        BEDROCK_TERRAIN_RAW_COPPER_BLOCK,BEDROCK_TERRAIN_DEEPSLATE_IRON_ORE,
        BEDROCK_TERRAIN_RAW_IRON_BLOCK,BEDROCK_TERRAIN_TUFF,BEDROCK_TERRAIN_GRANITE,
        13,14,15,16,17,18,19,20,21,22,23,24,25,26};
    for(size_t i=0;i<sizeof(solids)/sizeof(*solids);i++)
    {
        uint32_t column[16],out[16];size_t used=999;
        for(int y=0;y<16;y++) column[y]=BEDROCK_TERRAIN_AIR;
        column[4]=solids[i];
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,16,out,&used)
            || used || out[4]!=(uint32_t)(solids[i]==BEDROCK_TERRAIN_GRANITE?14:solids[i])) return 1;
    }
    BedrockSurfaceBlockFacts redSand,normalSand;
    if(getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"minecraft:sand",1,&redSand)
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"sand",0,&normalSand)
        || redSand.type!=normalSand.type || redSand.variant!=1 || normalSand.variant!=0) return 1;
    BedrockSurfaceBlockFacts saved=facts[0];
    if(getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"unknown",0,facts)!=BEDROCK_UNSUPPORTED
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"granite",0,facts)!=BEDROCK_UNSUPPORTED
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"ice",1,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"sand",2,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"minecraft:",0,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockSurfaceTypeFactsModel(-1,"stone",0,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,NULL,0,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockSurfaceTypeFactsModel(MCBE_1_18_30,"stone",0,NULL)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(&saved,facts,sizeof(saved))) return 1;
    if(getBedrockTerrainSurfaceFactsModel(-1,0,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockTerrainSurfaceFactsModel(MCBE_1_18_30,-1,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockTerrainSurfaceFactsModel(MCBE_1_18_30,BEDROCK_TERRAIN_TUFF+1,facts)!=BEDROCK_INVALID_ARGUMENT
        || getBedrockTerrainSurfaceFactsModel(MCBE_1_18_30,0,NULL)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(&saved,facts,sizeof(saved))) return 1;
    return 0;
}

static int testTerrainVolume(void)
{
    static BedrockTerrainState state;
    static BedrockSolidDensityGrid grid;
    static uint32_t out[256*320],saved[256*320];
    const char *names[]={"minecraft:stone","minecraft:deepslate","minecraft:air","minecraft:water","minecraft:lava","minecraft:flowing_water",
        "minecraft:flowing_lava","minecraft:copper_ore","minecraft:raw_copper_block","minecraft:stone","minecraft:deepslate_iron_ore",
        "minecraft:raw_iron_block","minecraft:tuff"};
    BedrockSurfaceNamedState registry[27];
    for(int i=0;i<13;i++)
    {
        registry[12-i].state=(i*5+7)%13;registry[12-i].material.name=names[i];
        registry[12-i].material.statesJson=i==9?"{\"stone_type\":\"granite\"}":"{}";
    }
    uint32_t tokens[13],savedTokens[13];
    if(bindBedrockTerrainStatesModel(MCBE_1_18_30,registry,13,tokens)) return 1;
    for(int i=0;i<13;i++) if(tokens[i]!=(uint32_t)((i*5+7)%13)) return 1;
    memcpy(savedTokens,tokens,sizeof(tokens));
    registry[13]=registry[0];
    if(bindBedrockTerrainStatesModel(MCBE_1_18_30,registry,14,tokens)
        || memcmp(tokens,savedTokens,sizeof(tokens))) return 1;
    registry[13].state=13;
    if(bindBedrockTerrainStatesModel(MCBE_1_18_30,registry,14,tokens)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(tokens,savedTokens,sizeof(tokens))) return 1;
    const char *properties=registry[3].material.statesJson;
    registry[3].material.statesJson="{\"stone_type\":\"unverified\"}";
    if(bindBedrockTerrainStatesModel(MCBE_1_18_30,registry,13,tokens)!=BEDROCK_UNSUPPORTED
        || memcmp(tokens,savedTokens,sizeof(tokens))) return 1;
    registry[3].material.statesJson=properties;
    uint32_t token=registry[0].state;registry[0].state=registry[1].state;
    if(bindBedrockTerrainStatesModel(MCBE_1_18_30,registry,13,tokens)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(tokens,savedTokens,sizeof(tokens))) return 1;
    registry[0].state=token;
    BedrockTerrainMetadata metadata={0};metadata.top=320;metadata.seaLevel=63;metadata.allowFluidUpdate=1;
    memset(&grid,0,sizeof(grid));grid.density.heightBias=-64;
    for(int i=0;i<1025;i++) { grid.density.raw[i]=1000;grid.density.noodle[0][i]=-1; }
    for(size_t n=0;n<sizeof(terrainVolumeFixtures)/sizeof(*terrainVolumeFixtures);n++)
    {
        const TerrainVolumeFixture *f=terrainVolumeFixtures+n;
        if(initBedrockTerrainStateModel(MCBE_1_18_30,&state,f->seed)) return 1;
        grid.chunkX=f->x;grid.chunkZ=f->z;
        if(sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,13,f->firstY,f->height,out)) return 1;
        uint64_t h=UINT64_C(14695981039346656037);
        for(int i=0;i<256*f->height;i++) h=(h^out[i])*UINT64_C(1099511628211);
        if(h!=f->hash) { fprintf(stderr,"terrain volume %zu differs\n",n);return 1; }
    }
    {
        static uint32_t prior[256*320];memcpy(prior,out,sizeof(prior));
        BedrockSurfaceBlockFacts facts[27]={0};BedrockSurfaceColumnContext contexts[256]={{0}};
        BedrockSurfaceRegistryBindings bindings;
        BedrockBiomeTemperatureNoise fixed;BedrockSurfaceAdjustmentNoise adjustment;
        BedrockSurfaceColumnRandomResult expectedResults[256],actualResults[256];
        BedrockRandom expectedRng,rng;int16_t heights[256];int ids[256];size_t count=27;
        BedrockSurfaceNoise surface;BedrockTerrainSurfacePipeline pipe={0};
        if(initBedrockTerrainStateModel(MCBE_1_18_30,&state,1)
            || initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&fixed)
            || initBedrockSurfaceAdjustmentNoiseModel(MCBE_1_18_30,1,&adjustment)
            || initBedrockSurfaceNoiseModel(MCBE_1_18_30,&surface,1)) return 1;
        grid.chunkX=-1;grid.chunkZ=2;
        const char *surfaceNames[]={"minecraft:bedrock","minecraft:grass","minecraft:dirt","minecraft:ice",
            "minecraft:sandstone","minecraft:red_sandstone","minecraft:sand","minecraft:gravel",
            "minecraft:snow","minecraft:mycelium","minecraft:crimson_nylium","minecraft:warped_nylium",
            "minecraft:netherrack","minecraft:sand"};
        for(int i=0;i<14;i++) registry[13+i]=(BedrockSurfaceNamedState){
            {surfaceNames[i],i==13?"{\"sand_type\":\"red\"}":"{}"},(uint32_t)(13+i)};
        for(int i=0;i<256;i++) contexts[i].steepOverride=UINT32_MAX;
        if(configureBedrockSurfaceChunkRegistryModel(MCBE_1_18_30,registry,count,contexts,facts,&bindings,contexts)) return 1;
        {
            BedrockSurfaceColumnContext before[256];BedrockSurfaceBlockFacts beforeFacts[27];
            BedrockSurfaceRegistryBindings beforeBindings=bindings;uint32_t old=registry[26].state;
            memcpy(before,contexts,sizeof(before));memcpy(beforeFacts,facts,sizeof(beforeFacts));registry[26].state=99;
            if(configureBedrockSurfaceChunkRegistryModel(MCBE_1_18_30,registry,count,contexts,facts,&bindings,contexts)
                !=BEDROCK_INVALID_ARGUMENT || memcmp(before,contexts,sizeof(before))
                || memcmp(beforeFacts,facts,sizeof(beforeFacts)) || memcmp(&beforeBindings,&bindings,sizeof(bindings))) return 1;
            registry[26].state=old;
        }
        for(int i=0;i<256;i++) heights[i]=16;
        if(sampleBedrockSurfaceProviderBiomesModel(&state.density.generator,1,-16,-64,32,16,heights,ids)) return 1;
        for(int i=0;i<256;i++) {
            const char *name;BedrockSurfaceParameters p;
            if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,ids[i],&name)
                || getBedrockSurfaceParametersModel(MCBE_1_18_30,name,&p)) return 1;
            for(int j=0;j<5;j++) {
                size_t k;for(k=0;k<count;k++) if(!strcmp(registry[k].material.name,p.materials[j].name)
                    && !strcmp(registry[k].material.statesJson,p.materials[j].statesJson)) break;
                if(k==count) {
                    if(count>=27 || getBedrockSurfaceStateFactsModel(MCBE_1_18_30,p.materials+j,facts+count)) return 1;
                    registry[count]=(BedrockSurfaceNamedState){p.materials[j],(uint32_t)count};count++;
                }
            }
        }
        pipe.generator=&state.density.generator;pipe.surfaceNoise=&surface;pipe.adjustmentNoise=&adjustment;
        pipe.temperatureNoise=&fixed;pipe.states=registry;pipe.stateCount=count;pipe.contexts=contexts;
        pipe.providerSeed=1;pipe.airState=tokens[BEDROCK_TERRAIN_AIR];pipe.floorState=bindings.floorState;
        pipe.upperState=pipe.airState;pipe.chunkX=-1;pipe.chunkZ=2;pipe.mesa118=1;
        pipe.bottom=-64;pipe.top=320;pipe.worldSeaLevel=63;
        if(sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,count,0,16,out)
            || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
        expectedRng=rng;
        if(applyBedrockTerrainSurfacePipelineModel(&pipe,out,16,&expectedRng,saved,expectedResults)
            || applyBedrockTerrainGridSurfaceModel(&state,&grid,&metadata,&pipe,16,&rng,out,actualResults)
            || memcmp(out,saved,256*16*sizeof(*out)) || memcmp(&rng,&expectedRng,sizeof(rng))
            || memcmp(actualResults,expectedResults,sizeof(actualResults))) return 1;
        pipe.chunkX=0;
        if(applyBedrockTerrainGridSurfaceModel(&state,&grid,&metadata,&pipe,16,&rng,out,actualResults)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(out,saved,256*16*sizeof(*out))
            || memcmp(&rng,&expectedRng,sizeof(rng))) return 1;
        {
            static uint32_t initial[256*384],dimension[256*384],expectedDimension[256*384];
            BedrockOverworldHeightsModel h={-64,320,63};size_t countExpected=0,countActual=0;
            for(size_t i=0;i<256*384;i++) initial[i]=(uint32_t)(i%13);
            if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&h,saved,16,pipe.airState,
                initial,expectedDimension,&countExpected)) return 1;
            pipe.chunkX=-1;
            if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)
                || applyBedrockTerrainGridDimensionModel(&state,&grid,&metadata,&pipe,&h,16,initial,
                    &rng,dimension,&countActual,actualResults)
                || countActual!=countExpected || memcmp(dimension,expectedDimension,sizeof(dimension))
                || memcmp(&rng,&expectedRng,sizeof(rng)) || memcmp(actualResults,expectedResults,sizeof(actualResults))) return 1;
            initial[256*384-1]=UINT32_MAX;countActual=999;
            if(applyBedrockTerrainGridDimensionModel(&state,&grid,&metadata,&pipe,&h,16,initial,
                &rng,dimension,&countActual,actualResults)!=BEDROCK_INVALID_ARGUMENT
                || countActual!=999 || memcmp(dimension,expectedDimension,sizeof(dimension))
                || memcmp(&rng,&expectedRng,sizeof(rng)) || memcmp(actualResults,expectedResults,sizeof(actualResults))) return 1;
            if(initializeBedrockChunkVolumeModel(MCBE_1_18_30,&h,0,pipe.airState,UINT32_MAX,initial)
                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
            expectedRng=rng;
            if(applyBedrockTerrainGridDimensionModel(&state,&grid,&metadata,&pipe,&h,16,initial,
                &expectedRng,expectedDimension,&countExpected,expectedResults)
                || applyBedrockTerrainGridDimensionModel(&state,&grid,&metadata,&pipe,&h,16,NULL,
                    &rng,dimension,&countActual,actualResults)
                || countActual!=countExpected || memcmp(dimension,expectedDimension,sizeof(dimension))
                || memcmp(&rng,&expectedRng,sizeof(rng)) || memcmp(actualResults,expectedResults,sizeof(actualResults))) return 1;
            if(generateBedrockTerrainGridModel(&state,-1,2,-64,320,NULL,NULL,&grid)
                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
            expectedRng=rng;
            int gridStatus=sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,count,0,16,out);
            if(!gridStatus) gridStatus=applyBedrockTerrainSurfacePipelineModel(&pipe,out,16,&expectedRng,saved,expectedResults);
            if(!gridStatus) gridStatus=transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&h,saved,16,
                pipe.airState,initial,expectedDimension,&countExpected);
            if(!gridStatus) gridStatus=generateBedrockTerrainDimensionModel(&state,NULL,NULL,&metadata,&pipe,&h,16,NULL,
                &rng,dimension,&countActual,actualResults);
            if(gridStatus || countActual!=countExpected || memcmp(dimension,expectedDimension,sizeof(dimension))
                || memcmp(&rng,&expectedRng,sizeof(rng)) || memcmp(actualResults,expectedResults,sizeof(actualResults))) {
                fprintf(stderr,"generated terrain dimension status %d\n",gridStatus);return 1;
            }
            {
                uint16_t map[256];int16_t sampleY[256];
                gridStatus=sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,count,0,320,out);
                if(!gridStatus) gridStatus=buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,out,320,-64,pipe.airState,map);
                if(!gridStatus) gridStatus=getBedrockSurfaceBiomeSampleYModel(MCBE_1_18_30,map,-64,1,sampleY);
                if(!gridStatus) gridStatus=sampleBedrockSurfaceProviderBiomesModel(&state.density.generator,1,-16,-64,32,320,sampleY,ids);
                if(gridStatus) { fprintf(stderr,"full terrain preparation status %d\n",gridStatus);return 1; }
                for(int i=0;i<256;i++) {
                    const char *name;BedrockSurfaceParameters p;
                    if(getBedrockSurfaceBiomeNameModel(MCBE_1_18_30,ids[i],&name)
                        || getBedrockSurfaceParametersModel(MCBE_1_18_30,name,&p)) return 1;
                    for(int j=0;j<5;j++) {
                        size_t k;for(k=0;k<count;k++) if(!strcmp(registry[k].material.name,p.materials[j].name)
                            && !strcmp(registry[k].material.statesJson,p.materials[j].statesJson)) break;
                        if(k==count) {
                            if(count>=27 || getBedrockSurfaceStateFactsModel(MCBE_1_18_30,p.materials+j,facts+count)) return 1;
                            registry[count]=(BedrockSurfaceNamedState){p.materials[j],(uint32_t)count};count++;
                        }
                    }
                }
                for(int i=0;i<256;i++) contexts[i].stateCount=count;
                pipe.stateCount=count;
                if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&rng,-1,2)) return 1;
                expectedRng=rng;
                gridStatus=applyBedrockTerrainSurfacePipelineModel(&pipe,out,320,&expectedRng,saved,expectedResults);
                if(!gridStatus) gridStatus=transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&h,saved,320,
                    pipe.airState,initial,expectedDimension,&countExpected);
                static BedrockOverworldSurfaceSetup setup;
                if(!gridStatus) gridStatus=initBedrockOverworldSurfaceSetupModel(MCBE_1_18_30,1,1,&setup);
                pipe.surfaceSetup=&setup;pipe.temperatureNoise=NULL;pipe.adjustmentNoise=NULL;
                if(!gridStatus) gridStatus=applyBedrockTerrainGridDimensionModel(&state,&grid,&metadata,&pipe,&h,320,NULL,
                    &rng,dimension,&countActual,actualResults);
                if(gridStatus || countActual!=countExpected || memcmp(dimension,expectedDimension,sizeof(dimension))
                    || memcmp(&rng,&expectedRng,sizeof(rng)) || memcmp(actualResults,expectedResults,sizeof(actualResults))) {
                    fprintf(stderr,"full terrain dimension status %d\n",gridStatus);return 1;
                }
            }
        }
        memcpy(out,prior,sizeof(prior));
    }
    memcpy(saved,out,sizeof(out));
    /* A late upper-corner error must roll back earlier sampled columns. */
    grid.density.raw[1024]=NAN;
    if(sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,13,0,320,out)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(saved,out,sizeof(out))) return 1;
    grid.density.raw[1024]=1000;
    if(sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,13,319,2,out)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,13,-1,1,out)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockTerrainBlockVolumeModel(&state,&grid,&metadata,registry,13,0,0,out)!=BEDROCK_INVALID_ARGUMENT
        || sampleBedrockTerrainBlockVolumeModel(NULL,&grid,&metadata,registry,13,0,1,out)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(saved,out,sizeof(out))) return 1;
    const char *surfaceNames[]={"minecraft:bedrock","minecraft:grass","minecraft:dirt","minecraft:ice",
        "minecraft:sandstone","minecraft:red_sandstone","minecraft:sand","minecraft:gravel",
        "minecraft:snow","minecraft:mycelium","minecraft:crimson_nylium","minecraft:warped_nylium",
        "minecraft:netherrack","minecraft:sand"};
    for(int i=0;i<14;i++)
    {
        registry[13+i].material.name=surfaceNames[i];registry[13+i].state=13+i;
        registry[13+i].material.statesJson=i==13?"{\"sand_type\":\"red\"}":"{}";
    }
    BedrockSurfaceBlockFacts facts[27];BedrockSurfaceRegistryBindings bindings;
    BedrockSurfaceParameters parameters;BedrockSurfaceMaterials materials;
    uint32_t surfaceComponents;BedrockSurfaceBuilderSelection selectedBuilder;
    if(getBedrockSurfaceAssetComponentsModel(MCBE_1_18_30,"plains",&surfaceComponents)
        || resolveBedrockSurfaceBuilderModel(MCBE_1_18_30,surfaceComponents,1,&selectedBuilder)
        || selectedBuilder.builder!=BEDROCK_BUILDER_DEFAULT) return 1;
    if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,27,facts,&bindings)
        || getBedrockSurfaceParametersModel(MCBE_1_18_30,"plains",&parameters)
        || bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&parameters,registry,27,&materials)) return 1;
    static BedrockSurfaceColumnContext contexts[256];
    uint16_t surfaceMap[256];
    BedrockBiomeTemperatureNoise temperatureNoise;
    if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&temperatureNoise)) return 1;
    if(buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,out,320,-64,bindings.globals[0],surfaceMap)) return 1;
    float noise[256]={0};BedrockSurfaceColumnRandomResult results[256];
    for(int i=0;i<256;i++)
    {
        contexts[i].facts=facts;contexts[i].stateCount=27;contexts[i].materials=materials;
        contexts[i].steepOverride=UINT32_MAX;
        if(getBedrockSurfaceLowerBoundModel(MCBE_1_18_30,0,0,-64,&contexts[i].lowerScanBound)) return 1;
        if(surfaceMap[i]!=256 || getBedrockSurfaceScanStartModel(MCBE_1_18_30,320,surfaceMap,256,-64,
            48+i%16,-112+i/16,&contexts[i].startY)) return 1;
        if(configureBedrockSurfaceColumnTemperatureModel(MCBE_1_18_30,&temperatureNoise,"plains",
            48+i%16,-112+i/16,-64,-64,63,&contexts[i])) return 1;
        if(contexts[i].seaLevel!=127 || contexts[i].cold) return 1;
        contexts[i].useSeaLevel=1;
        memcpy(contexts[i].globals,bindings.globals,sizeof(bindings.globals));
    }
    BedrockRandom stream;
    if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,3,-7)) return 1;
    bedrockSkip(&stream,77);
    if(applyBedrockDefaultSurfaceChunkModel(MCBE_1_18_30,contexts,out,320,noise,
        bindings.floorState,&stream,out,results)) return 1;
    uint64_t digest=UINT64_C(14695981039346656037);
    for(int i=0;i<256*320;i++) digest=(digest^out[i])*UINT64_C(1099511628211);
    if(digest!=terrainVolumeSurfaceHash) { fputs("terrain-to-surface volume differs\n",stderr);return 1; }
    for(int i=0;i<4;i++) if(bedrockNextUInt(&stream)!=terrainVolumeSurfaceNext[i]) return 1;
    size_t subchunks=0;
    if(countBedrockGeneratedSubchunksModel(MCBE_1_18_30,out,320,bindings.globals[0],&subchunks)
        || subchunks!=20) return 1;
    static BedrockSubchunkPaletteModel palette;
    static BedrockPackedSubchunkModel packed;
    uint64_t storageHash=UINT64_C(14695981039346656037);
    for(size_t slice=0;slice<subchunks;slice++)
    {
        if(buildBedrockSubchunkPaletteModel(MCBE_1_18_30,out,320,(int)slice*16,&palette)
            || packBedrockSubchunkIndicesModel(MCBE_1_18_30,&palette,NULL,0,&packed)) return 1;
        storageHash=(storageHash^palette.paletteCount)*UINT64_C(1099511628211);
        storageHash=(storageHash^packed.bitsPerBlock)*UINT64_C(1099511628211);
        for(uint32_t i=0;i<palette.paletteCount;i++) storageHash=(storageHash^palette.palette[i])*UINT64_C(1099511628211);
        for(uint32_t i=0;i<packed.wordCount;i++) storageHash=(storageHash^packed.words[i])*UINT64_C(1099511628211);
        unsigned lanes=packed.bitsPerBlock?32/packed.bitsPerBlock:0;
        unsigned mask=packed.bitsPerBlock?(1U<<(packed.bitsPerBlock==16?12:packed.bitsPerBlock))-1:0;
        for(unsigned i=0;i<4096;i++)
        {
            unsigned index=lanes?(packed.words[i/lanes]>>((i%lanes)*packed.bitsPerBlock))&mask:0;
            if(index>=palette.paletteCount || palette.palette[index]!=out[(i/16)*320+slice*16+i%16]) return 1;
        }
    }
    if(storageHash!=terrainVolumeStorageHash) { fputs("terrain subchunk storage differs\n",stderr);return 1; }

    BedrockOverworldHeightsModel bounds;
    static uint32_t finalVolume[256*384];
    BedrockOverworldHeightSettingsModel heightSettings={0};
    heightSettings.generatorMode=1;heightSettings.storedTemplate=-1;
    heightSettings.baseGameVersion="1.18.30";
    if(resolveBedrockOverworldHeightsModel(MCBE_1_18_30,&heightSettings,&bounds)) return 1;
    for(size_t i=0;i<256*384;i++) finalVolume[i]=bindings.globals[0];
    if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&bounds,out,320,bindings.globals[0],
        finalVolume,finalVolume,&subchunks) || subchunks!=20) return 1;
    digest=UINT64_C(14695981039346656037);
    for(size_t i=0;i<256*384;i++) digest=(digest^finalVolume[i])*UINT64_C(1099511628211);
    if(digest!=terrainVolumeFinalHash) { fputs("final dimension volume differs\n",stderr);return 1; }

    return 0;
}

static int testVolumeTransfer(void)
{
    {
        uint32_t fill=99;
        for(int mode=0;mode<=4;mode++) {
            int status=getBedrockChunkInitialFillModel(MCBE_1_18_30,mode,7,19,&fill);
            if(mode==2) { if(status!=BEDROCK_UNSUPPORTED || fill!=7) return 1; }
            else if(status || fill!=(mode==3?19u:7u)) return 1;
        }
        if(getBedrockChunkInitialFillModel(MCBE_1_18_30,3,7,UINT32_MAX,&fill)!=BEDROCK_INVALID_ARGUMENT
            || fill!=7 || getBedrockChunkInitialFillModel(MCBE_1_18_30,5,7,19,&fill)!=BEDROCK_UNSUPPORTED
            || fill!=7) return 1;
    }
    static uint32_t generated[256*320],initial[256*384],out[256*384],saved[256*384];
    BedrockOverworldHeightsModel bounds={-64,320,63};
    for(int mode=0;mode<=4;mode++) {
        if(mode==2) continue;
        if(initializeBedrockChunkVolumeModel(MCBE_1_18_30,&bounds,mode,42,19,initial)) return 1;
        for(size_t i=0;i<256*384;i++) if(initial[i]!=(mode==3?19u:42u)) return 1;
    }
    memcpy(saved,initial,sizeof(saved));
    if(initializeBedrockChunkVolumeModel(MCBE_1_18_30,&bounds,2,42,19,initial)!=BEDROCK_UNSUPPORTED
        || memcmp(initial,saved,sizeof(saved))) return 1;
    const int highest[]={-1,15,16,31,319};
    const size_t counts[]={1,1,2,2,20};
    for(size_t n=0;n<sizeof(highest)/sizeof(*highest);n++)
    {
        for(size_t i=0;i<256*320;i++) generated[i]=42;
        for(size_t i=0;i<256*384;i++) initial[i]=100+(uint32_t)(i%97);
        if(highest[n]>=0) generated[255*320+highest[n]]=7;
        size_t count=999;
        if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&bounds,generated,320,42,initial,out,&count)
            || count!=counts[n]) return 1;
        for(size_t column=0;column<256;column++) for(size_t y=0;y<384;y++)
            if(out[column*384+y]!=(y<counts[n]*16?generated[column*320+y]:initial[column*384+y])) return 1;
        memcpy(saved,out,sizeof(out));
        if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&bounds,generated,320,42,initial,initial,&count)
            || count!=counts[n] || memcmp(initial,saved,sizeof(initial))) return 1;
        generated[256*320-1]=UINT32_MAX;
        count=999;
        if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&bounds,generated,320,42,initial,out,&count)!=BEDROCK_INVALID_ARGUMENT
            || count!=999 || memcmp(out,saved,sizeof(out))) return 1;
        generated[256*320-1]=42;
        initial[256*384-1]=UINT32_MAX;
        if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,&bounds,generated,320,42,initial,out,&count)!=BEDROCK_INVALID_ARGUMENT
            || count!=999 || memcmp(out,saved,sizeof(out))) return 1;
        initial[256*384-1]=1;
        const BedrockOverworldHeightsModel invalid[]={{-63,320,63},{-64,319,63},{0,0,63},{16,0,63},{0,256,63}};
        for(size_t i=0;i<sizeof(invalid)/sizeof(*invalid);i++)
            if(transferBedrockGeneratedVolumeModel(MCBE_1_18_30,invalid+i,generated,320,42,initial,out,&count)!=BEDROCK_INVALID_ARGUMENT
                || count!=999 || memcmp(out,saved,sizeof(out))) return 1;
    }
    return 0;
}

static int testSubchunkPalette(void)
{
    static uint32_t countBlocks[256*320];
    const int heights[]={-1,0,15,16,31,32,255,256,319};
    const size_t expected[]={1,1,1,2,2,3,16,17,20};
    for(size_t n=0;n<sizeof(heights)/sizeof(*heights);n++)
    {
        for(size_t i=0;i<sizeof(countBlocks)/sizeof(*countBlocks);i++) countBlocks[i]=42;
        if(heights[n]>=0) countBlocks[255*320+heights[n]]=7;
        countBlocks[0]=8; /* A non-air block atY0 never increases the count. */
        size_t count=999;
        if(countBedrockGeneratedSubchunksModel(MCBE_1_18_30,countBlocks,320,42,&count)
            || count!=expected[n]) return 1;
        if(n==0)
        {
            countBlocks[0]=42;
            if(countBedrockGeneratedSubchunksModel(MCBE_1_18_30,countBlocks,320,42,&count)
                || count!=1) return 1;
        }
        size_t savedCount=count;
        countBlocks[256*320-1]=UINT32_MAX;
        if(countBedrockGeneratedSubchunksModel(MCBE_1_18_30,countBlocks,320,42,&count)!=BEDROCK_INVALID_ARGUMENT
            || count!=savedCount) return 1;
        if(countBedrockGeneratedSubchunksModel(MCBE_1_18_30,countBlocks,319,42,&count)!=BEDROCK_INVALID_ARGUMENT
            || countBedrockGeneratedSubchunksModel(-1,countBlocks,320,42,&count)!=BEDROCK_INVALID_ARGUMENT
            || count!=savedCount) return 1;
    }

    static uint32_t blocks[256*320];
    static BedrockSubchunkPaletteModel out,saved;
    for(size_t n=0;n<sizeof(subchunkPaletteFixtures)/sizeof(*subchunkPaletteFixtures);n++)
    {
        const SubchunkPaletteFixture *f=subchunkPaletteFixtures+n;
        for(size_t i=0;i<sizeof(blocks)/sizeof(*blocks);i++) blocks[i]=UINT32_MAX;
        int firstY=(int)(n%20)*16;
        for(int i=0;i<4096;i++)
            blocks[(i/16)*320+firstY+i%16]=0x10000000U+((i*4051+(int)n*131)%4096%f->count)*17;
        if(buildBedrockSubchunkPaletteModel(MCBE_1_18_30,blocks,320,firstY,&out)
            || out.paletteCount!=(uint32_t)f->count || out.bitsPerBlock!=f->bits) return 1;
        uint64_t h=UINT64_C(14695981039346656037);
        for(uint32_t i=0;i<out.paletteCount;i++) h=(h^out.palette[i])*UINT64_C(1099511628211);
        for(int i=0;i<4096;i++)
        {
            h=(h^out.indices[i])*UINT64_C(1099511628211);
            if(out.indices[i]>=out.paletteCount || out.palette[out.indices[i]]!=blocks[(i/16)*320+firstY+i%16]) return 1;
        }
        h=(h^out.bitsPerBlock)*UINT64_C(1099511628211);
        if(h!=f->hash) { fprintf(stderr,"subchunk palette %zu differs\n",n);return 1; }
        static BedrockPackedSubchunkModel packed,savedPacked;
        uint32_t initial[2048];
        for(unsigned i=0;i<2048;i++) initial[i]=UINT32_C(0x9e3779b9)^(i*UINT32_C(0x85ebca6b));
        for(int pattern=0;pattern<2;pattern++)
        {
            if(packBedrockSubchunkIndicesModel(MCBE_1_18_30,&out,pattern?initial:NULL,pattern?f->words:0,&packed)
                || packed.wordCount!=f->words || packed.bitsPerBlock!=f->bits) return 1;
            uint64_t digest=UINT64_C(14695981039346656037);
            for(unsigned i=0;i<packed.wordCount;i++) digest=(digest^packed.words[i])*UINT64_C(1099511628211);
            if(digest!=(pattern?f->preservedHash:f->packedHash)) return 1;
            if(f->bits)
            {
                unsigned lanes=32/f->bits,mask=(1U<<(f->bits==16?12:f->bits))-1;
                for(unsigned i=0;i<4096;i++)
                    if(((packed.words[i/lanes]>>((i%lanes)*f->bits))&mask)!=out.indices[i]) return 1;
            }
        }
        savedPacked=packed;uint16_t lastIndex=out.indices[4095];out.indices[4095]=(uint16_t)out.paletteCount;
        if(packBedrockSubchunkIndicesModel(MCBE_1_18_30,&out,NULL,0,&packed)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&packed,&savedPacked,sizeof(packed))) return 1;
        out.indices[4095]=lastIndex;
        if(packBedrockSubchunkIndicesModel(MCBE_1_18_30,&out,initial,f->words+1,&packed)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&packed,&savedPacked,sizeof(packed))) return 1;
        saved=out;blocks[255*320+firstY+15]=UINT32_MAX;
        if(buildBedrockSubchunkPaletteModel(MCBE_1_18_30,blocks,320,firstY,&out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&out,&saved,sizeof(out))) return 1;
    }
    if(buildBedrockSubchunkPaletteModel(MCBE_1_18_30,blocks,320,305,&out)!=BEDROCK_INVALID_ARGUMENT
        || buildBedrockSubchunkPaletteModel(MCBE_1_18_30,blocks,15,0,&out)!=BEDROCK_INVALID_ARGUMENT
        || buildBedrockSubchunkPaletteModel(-1,blocks,320,0,&out)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(&out,&saved,sizeof(out))) return 1;
    return 0;
}

int main(void)
{
    {
        static BedrockOverworldSurfaceSetup setup,reference;
        const uint32_t seeds[]={0,1,UINT32_C(0x80000000)};
        for(size_t i=0;i<sizeof(seeds)/sizeof(*seeds);i++) {
            uint64_t generatorSeed=UINT64_C(0x1234567800000000)|seeds[i];BedrockRandom rng;
            if(initBedrockOverworldSurfaceSetupModel(MCBE_1_18_30,seeds[i],generatorSeed,&setup)
                || initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&reference.temperature)
                || initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,seeds[i],&reference.frozen)
                || initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel(MCBE_1_18_30,generatorSeed,&reference.adjustment)
                || initBedrockMesaNoise118Model(MCBE_1_18_30,seeds[i],&reference.mesa)) return 1;
            bedrockSetSeed(&rng,seeds[i]);
            if(generateBedrockMesaBands118Model(MCBE_1_18_30,&rng,reference.mesaBands)
                || memcmp(&setup.temperature,&reference.temperature,sizeof(setup.temperature))
                || memcmp(&setup.frozen,&reference.frozen,sizeof(setup.frozen))
                || memcmp(&setup.adjustment,&reference.adjustment,sizeof(setup.adjustment))
                || memcmp(&setup.mesa,&reference.mesa,sizeof(setup.mesa))
                || memcmp(setup.mesaBands,reference.mesaBands,sizeof(setup.mesaBands))) return 1;
        }
        reference=setup;
        if(initBedrockOverworldSurfaceSetupModel(-1,0,0,&setup)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&setup,&reference,sizeof(setup))) return 1;
    }
    {
        int ids[256];BedrockMesaNoise118 noise={0};BedrockMesaSurfaceStates118 states={0};
        uint8_t bands[192]={0};BedrockMesaSurfaceChunkColumn118 cols[256],saved[256];
        const int choices[]={badlands,eroded_badlands,wooded_badlands_plateau,plains};
        for(int i=0;i<256;i++) ids[i]=choices[i%4];
        if(prepareBedrockMesaChunkColumns118Model(MCBE_1_18_30,ids,&noise,&states,bands,-64,cols)) return 1;
        for(int i=0;i<256;i++) {
            if(i%4==3) { if(cols[i].noise || cols[i].states || cols[i].bands) return 1; }
            else if(cols[i].noise!=&noise || cols[i].states!=&states || cols[i].bands!=bands
                || cols[i].bufferMinY!=-64 || cols[i].brycePillars!=(i%4==1)
                || cols[i].hasForest!=(i%4==2)) return 1;
        }
        memcpy(saved,cols,sizeof(saved));ids[255]=-1;
        if(prepareBedrockMesaChunkColumns118Model(MCBE_1_18_30,ids,&noise,&states,bands,-64,cols)
            !=BEDROCK_UNSUPPORTED || memcmp(saved,cols,sizeof(saved))) return 1;
    }
    {
        const char *biomes[]={"mesa","mesa_bryce","mesa_plateau","mesa_plateau_mutated",
            "mesa_plateau_stone","mesa_plateau_stone_mutated"};
        BedrockSurfaceNamedState registry[]={
            {{"sand","{\"sand_type\":\"red\"}"},8},
            {{"hardened_clay","{}"},5},{{"gravel","{}"},7},
            {{"stone","{}"},1},{{"water","{}"},2},
            {{"stained_hardened_clay","{}"},4}};
        for(int i=0;i<6;i++)
        {
            BedrockMesaSurfaceParameters p;BedrockMesaSurfaceMaterials b;
            if(getBedrockMesaSurfaceParametersModel(MCBE_1_18_30,biomes[i],&p)
                || p.brycePillars!=(i==1) || p.hasForest!=(i==4)
                || bindBedrockMesaSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,6,&b)
                || b.surface.depth!=7 || b.surface.states[0]!=8 || b.surface.states[1]!=5
                || b.surface.states[2]!=7 || b.surface.states[3]!=1 || b.surface.states[4]!=2
                || b.clay!=4 || b.hardClay!=5 || b.brycePillars!=p.brycePillars || b.hasForest!=p.hasForest) return 1;
            BedrockMesaSurfaceMaterials before=b;
            if(bindBedrockMesaSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,5,&b)!=BEDROCK_UNSUPPORTED
                || memcmp(&b,&before,sizeof(b))) return 1;
            p.hasForest=2;
            if(bindBedrockMesaSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,6,&b)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&b,&before,sizeof(b))) return 1;
        }
    }
    {
        BedrockSurfaceBlockFacts facts[27];
        for(int i=0;i<27;i++) facts[i]=(BedrockSurfaceBlockFacts){100+i,i?3:0,0,0};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=27;
        c.materials.states[0]=8;c.materials.states[1]=9;c.materials.states[3]=10;
        BedrockMesaSurfaceStates118 states={0,1,2,4,5,6,7,{0}};
        for(int i=0;i<16;i++) states.colors[i]=11+i;
        uint8_t bands[192];for(int i=0;i<192;i++) bands[i]=i%17;
        uint32_t column[64];
        for(int y=0;y<64;y++) column[y]=y==0?2:y>=60||y==10||y==25||y==45?0:y==30?3:1;
        for(size_t n=0;n<sizeof(mesaColumn118Fixtures)/sizeof(*mesaColumn118Fixtures);n++)
        {
            BedrockRandom rng;bedrockSetSeed(&rng,mesaColumn118Fixtures[n].seed);
            c.seaLevel=mesaColumn118Fixtures[n].sea;float noise;memcpy(&noise,&mesaColumn118Fixtures[n].noise,4);
            uint32_t out[64];int thickness;
            if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,column,64,noise,0,
                mesaColumn118Fixtures[n].pillar,mesaColumn118Fixtures[n].forest,&rng,out,&thickness)
                || thickness!=mesaColumn118Fixtures[n].depth || memcmp(out,mesaColumn118Fixtures[n].blocks,sizeof(out)))
            { fprintf(stderr,"Mesa column %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=mesaColumn118Fixtures[n].next[i]) return 1;
            bedrockSetSeed(&rng,mesaColumn118Fixtures[n].seed);memcpy(out,column,sizeof(out));
            if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,out,64,noise,0,
                mesaColumn118Fixtures[n].pillar,mesaColumn118Fixtures[n].forest,&rng,out,&thickness)
                || memcmp(out,mesaColumn118Fixtures[n].blocks,sizeof(out))) return 1;
        }
        for(size_t n=0;n<sizeof(seededMesaColumn118Fixtures)/sizeof(*seededMesaColumn118Fixtures);n++)
        {
            BedrockRandom rng;bedrockSetSeed(&rng,seededMesaColumn118Fixtures[n].seed);
            c.seaLevel=seededMesaColumn118Fixtures[n].sea;float noise;memcpy(&noise,&seededMesaColumn118Fixtures[n].noise,4);
            uint32_t out[64];BedrockSurfaceColumnRandomResult result;
            if(applyBedrockSeededMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,column,64,noise,0,
                seededMesaColumn118Fixtures[n].pillar,seededMesaColumn118Fixtures[n].forest,2,&rng,out,&result)
                || result.floorDepth!=seededMesaColumn118Fixtures[n].floor || result.sandDraws
                || result.thickness!=seededMesaColumn118Fixtures[n].depth
                || memcmp(out,seededMesaColumn118Fixtures[n].blocks,sizeof(out))) return 1;
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=seededMesaColumn118Fixtures[n].next[i]) return 1;
            BedrockRandom before=rng;BedrockSurfaceColumnRandomResult saved=result;
            if(applyBedrockSeededMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,column,64,NAN,0,
                0,0,2,&rng,out,&result)!=BEDROCK_INVALID_ARGUMENT || memcmp(&rng,&before,sizeof(rng))
                || memcmp(&result,&saved,sizeof(result)) || memcmp(out,seededMesaColumn118Fixtures[n].blocks,sizeof(out))) return 1;
        }
        BedrockMesaNoise118 mesaNoise;
        if(initBedrockMesaNoise118Model(MCBE_1_18_30,42,&mesaNoise)) return 1;
        {
            BedrockSurfaceColumnContext contexts[256];int builders[256];float surface[256]={0};
            BedrockMesaSurfaceChunkColumn118 mesa[256];
            uint32_t input[256*8],actual[256*8],wanted[256*8];
            BedrockSurfaceColumnRandomResult results[256],expected[256];BedrockRandom rng,oracle;
            for(int i=0;i<256*8;i++) input[i]=wanted[i]=3;
            bedrockSetSeed(&rng,42);oracle=rng;
            for(int x=0;x<16;x++) for(int z=0;z<16;z++)
            {
                int i=z*16+x,offset=(x*16+z)*8,isMesa=(x+2*z)%3!=0 || i==255;
                contexts[i]=c;contexts[i].seaLevel=4;
                builders[i]=isMesa?BEDROCK_BUILDER_MESA_118:BEDROCK_BUILDER_NONE;
                mesa[i]=(BedrockMesaSurfaceChunkColumn118){&mesaNoise,&states,bands,0,0,0};
                int floor=2+(bedrockNextUInt(&oracle)&3);
                for(int y=0;y<floor;y++) wanted[offset+y]=2;
                if(isMesa) bedrockNextFloat(&oracle);
                expected[i]=(BedrockSurfaceColumnRandomResult){floor,isMesa?3:0,0};
            }
            if(applyBedrockSurfaceChunkWithMesa118Model(MCBE_1_18_30,contexts,builders,NULL,NULL,mesa,
                -32,16,input,8,surface,2,0,&rng,actual,results) || memcmp(actual,wanted,sizeof(actual))
                || memcmp(&rng,&oracle,sizeof(rng)) || memcmp(results,expected,sizeof(results))) return 1;
            BedrockRandom before=rng;mesa[255].bufferMinY=99999;
            if(applyBedrockSurfaceChunkWithMesa118Model(MCBE_1_18_30,contexts,builders,NULL,NULL,mesa,
                -32,16,input,8,surface,2,0,&rng,actual,results)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(actual,wanted,sizeof(actual)) || memcmp(&rng,&before,sizeof(rng))
                || memcmp(results,expected,sizeof(results))) return 1;
            mesa[255].bufferMinY=0;bedrockSetSeed(&rng,42);
            if(applyBedrockSurfaceChunkWithMesa118Model(MCBE_1_18_30,contexts,builders,NULL,NULL,mesa,
                -32,16,input,8,surface,2,0,&rng,input,results) || memcmp(input,wanted,sizeof(input))
                || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        }
        c.seaLevel=8;
        for(size_t n=0;n<sizeof(mesaColumnInputs118Fixtures)/sizeof(*mesaColumnInputs118Fixtures);n++)
        {
            float bandNoise;memcpy(&bandNoise,&mesaColumnInputs118Fixtures[n].band,4);
            for(int forest=0;forest<2;forest++)
            {
                uint32_t actual[64],wanted[64];int depth,wantedDepth;BedrockRandom rng,oracle;
                bedrockSetSeed(&rng,123);oracle=rng;
                if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,column,64,6,bandNoise,
                    mesaColumnInputs118Fixtures[n].ceiling,forest,&oracle,wanted,&wantedDepth)
                    || applyBedrockSampledMesaSurfaceColumn118Model(MCBE_1_18_30,&mesaNoise,
                    mesaColumnInputs118Fixtures[n].x,mesaColumnInputs118Fixtures[n].z,
                    mesaColumnInputs118Fixtures[n].minY,mesaColumnInputs118Fixtures[n].bryce,
                    &c,&states,bands,column,64,6,forest,&rng,actual,&depth)
                    || depth!=wantedDepth || memcmp(actual,wanted,sizeof(actual)) || memcmp(&rng,&oracle,sizeof(rng))) return 1;
                BedrockRandom before=rng;int savedDepth=depth;
                if(applyBedrockSampledMesaSurfaceColumn118Model(MCBE_1_18_30,&mesaNoise,30000001,0,0,1,
                    &c,&states,bands,column,64,6,forest,&rng,actual,&depth)!=BEDROCK_INVALID_ARGUMENT
                    || depth!=savedDepth || memcmp(actual,wanted,sizeof(actual)) || memcmp(&rng,&before,sizeof(rng))) return 1;
            }
        }
        uint32_t out[64];memcpy(out,column,sizeof(out));int thickness=99;
        BedrockRandom rng,before;bedrockSetSeed(&rng,42);before=rng;
        if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,column,64,NAN,0,55,1,
            &rng,out,&thickness)!=BEDROCK_INVALID_ARGUMENT || thickness!=99
            || memcmp(out,column,sizeof(out)) || memcmp(&rng,&before,sizeof(rng))) return 1;
        facts[0].aboveGapFlag=1;
        bedrockNextFloat(&before);
        if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,column,64,0,0,55,1,
            &rng,out,&thickness) || thickness!=3 || memcmp(out,column,sizeof(out))
            || memcmp(&rng,&before,sizeof(rng))) return 1;
        facts[0].aboveGapFlag=0;c.seaLevel=0;
        /* A successful color0 mutation must survive a later missing color1
         * lookup. The top exposure uses hard clay because cos(2*pi)>0. */
        for(int i=0;i<16;i++) states.colors[i]=UINT32_MAX;
        states.colors[0]=11;memset(bands,1,sizeof(bands));bands[62]=0;
        for(int lower=0;lower<=60;lower+=60)
        {
            uint32_t input[64],wanted[64];
            for(int y=0;y<64;y++) input[y]=wanted[y]=1;
            wanted[63]=5;for(int y=62;y>=(lower?60:49);y--) wanted[y]=11;
            c.lowerScanBound=lower;bedrockSetSeed(&rng,42);
            if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,input,64,6,0,-1,0,
                &rng,out,&thickness) || thickness!=5 || memcmp(out,wanted,sizeof(out))) return 1;
        }
        /* Material-kind-zero nondefault air is eligible for pillar fill;
         * it contributes no count, so 15 original stone layers follow it. */
        uint32_t input[64],wanted[64];
        for(int y=0;y<64;y++) input[y]=wanted[y]=1;
        input[63]=3;facts[3].materialKind=0;wanted[63]=5;
        for(int y=62;y>=48;y--) wanted[y]=11;
        c.lowerScanBound=0;bedrockSetSeed(&rng,42);
        if(applyBedrockMesaSurfaceColumn118Model(MCBE_1_18_30,&c,&states,bands,input,64,6,0,63,0,
            &rng,out,&thickness) || memcmp(out,wanted,sizeof(out))) return 1;
    }
    for(size_t n=0;n<sizeof(mesaPillar118Fixtures)/sizeof(*mesaPillar118Fixtures);n++)
    {
        float surface,pillar,roof,value;uint32_t bits;
        memcpy(&surface,&mesaPillar118Fixtures[n].surface,4);memcpy(&pillar,&mesaPillar118Fixtures[n].pillar,4);
        memcpy(&roof,&mesaPillar118Fixtures[n].roof,4);
        if(combineBedrockMesaPillar118Model(MCBE_1_18_30,surface,pillar,roof,&value)) return 1;
        memcpy(&bits,&value,4);if(bits!=mesaPillar118Fixtures[n].value) return 1;
        value=123;
        if(combineBedrockMesaPillar118Model(MCBE_1_18_30,NAN,pillar,roof,&value)!=BEDROCK_INVALID_ARGUMENT || value!=123) return 1;
    }
    for(size_t n=0;n<sizeof(mesaNoise118Fixtures)/sizeof(*mesaNoise118Fixtures);n++)
    {
        BedrockMesaNoise118 noise;float x,y,z,value;uint32_t bits;
        memcpy(&x,&mesaNoise118Fixtures[n].x,4);memcpy(&y,&mesaNoise118Fixtures[n].y,4);
        memcpy(&z,&mesaNoise118Fixtures[n].z,4);
        if(initBedrockMesaNoise118Model(MCBE_1_18_30,mesaNoise118Fixtures[n].seed,&noise)
            || sampleBedrockMesaNoise118Model(MCBE_1_18_30,&noise,mesaNoise118Fixtures[n].field,x,y,z,&value)) return 1;
        memcpy(&bits,&value,4);
        if(bits!=mesaNoise118Fixtures[n].value) { fprintf(stderr,"Mesa noise %zu\n",n);return 1; }
        value=123;
        if(sampleBedrockMesaNoise118Model(MCBE_1_18_30,&noise,4,x,y,z,&value)!=BEDROCK_INVALID_ARGUMENT || value!=123) return 1;
    }
    {
        uint8_t bands[192];for(int i=0;i<192;i++) bands[i]=i%17;
        for(size_t i=0;i<sizeof(mesaBandLookupFixtures)/sizeof(*mesaBandLookupFixtures);i++)
        {
            uint8_t color=99;
            if(selectBedrockMesaBand118Model(MCBE_1_18_30,bands,mesaBandLookupFixtures[i].y,
                mesaBandLookupFixtures[i].noise,&color) || color!=mesaBandLookupFixtures[i].color) return 1;
        }
        uint8_t color=99;
        if(selectBedrockMesaBand118Model(MCBE_1_18_30,bands,0,NAN,&color)!=BEDROCK_INVALID_ARGUMENT || color!=99) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[27]={0};
        facts[0]=(BedrockSurfaceBlockFacts){0x53fd8b8,0,0,0};
        facts[1]=(BedrockSurfaceBlockFacts){0x53fd928,3,0,0};
        facts[2]=(BedrockSurfaceBlockFacts){0x53fd998,3,0,0};
        facts[3]=(BedrockSurfaceBlockFacts){0x53fd9a8,5,0,1};
        for(int i=4;i<27;i++) facts[i]=(BedrockSurfaceBlockFacts){(uint32_t)(100+i),3,0,0};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=27;
        c.materials=(BedrockSurfaceMaterials){{8,9,10,10,3},7};
        BedrockMesaSurfaceStates118 states={0,1,2,4,5,6,7,{0}};
        for(int i=0;i<16;i++) states.colors[i]=11+i;
        uint8_t bands[64];for(int i=0;i<64;i++) bands[i]=i%17;
        uint32_t column[64],out[64];
        for(int y=0;y<64;y++) column[y]=y==0?2:y==5 || y==30 || y==63?3:
            y>=60 || y==10 || y==25 || y==45?0:1;
        for(int bound=63;bound<=147;bound+=84) {
            BedrockRandom rng,expected;bedrockSetSeed(&rng,42);expected=rng;
            float draw=bedrockNextFloat(&expected);int depth=-1;c.lowerScanBound=bound;
            if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,column,64,
                0,0,0,0,&rng,out,&depth) || memcmp(column,out,sizeof(out))
                || memcmp(&rng,&expected,sizeof(rng)) || depth!=(int)(3+draw*.25f)) return 1;
        }
        for(size_t n=0;n<sizeof(legacyMesaColumns)/sizeof(*legacyMesaColumns);n++)
        {
            BedrockRandom rng;bedrockSetSeed(&rng,legacyMesaColumns[n].seed);
            c.seaLevel=legacyMesaColumns[n].sea;c.lowerScanBound=legacyMesaColumns[n].lower;
            float noise;memcpy(&noise,&legacyMesaColumns[n].noise,4);int depth;
            if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,column,64,noise,.25f,
                (float)legacyMesaColumns[n].pillar,legacyMesaColumns[n].forest,&rng,out,&depth)
                || depth!=legacyMesaColumns[n].depth || memcmp(out,legacyMesaColumns[n].blocks,sizeof(out)))
            { fprintf(stderr,"Legacy Mesa column %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=legacyMesaColumns[n].next[i]) return 1;
            bedrockSetSeed(&rng,legacyMesaColumns[n].seed);memcpy(out,column,sizeof(out));
            if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,out,64,noise,.25f,
                (float)legacyMesaColumns[n].pillar,legacyMesaColumns[n].forest,&rng,out,&depth)
                || memcmp(out,legacyMesaColumns[n].blocks,sizeof(out))) return 1;
        }
        /* Missing color-property lookups retain the current clay state. */
        for(int i=0;i<16;i++) states.colors[i]=UINT32_MAX;
        size_t last=sizeof(legacyMesaColumns)/sizeof(*legacyMesaColumns)-1;
        BedrockRandom fallback;bedrockSetSeed(&fallback,legacyMesaColumns[last].seed);
        int fallbackDepth;
        if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,column,64,6,.25f,
            128,1,&fallback,out,&fallbackDepth)) return 1;
        for(int y=0;y<64;y++)
        {
            uint32_t expected=legacyMesaColumns[last].blocks[y];
            if(expected>=11 && expected<=26) expected=4;
            if(out[y]!=expected) return 1;
        }
        for(int i=0;i<16;i++) states.colors[i]=11+i;
        for(size_t n=0;n<sizeof(legacyMesaInputs)/sizeof(*legacyMesaInputs);n++)
        {
            BedrockLegacyMesaSurface surface;
            if(initBedrockLegacyMesaSurfaceModel(MCBE_1_18_30,legacyMesaInputs[n].seed,&surface)) return 1;
            float noise,band,pillar;
            memcpy(&noise,&legacyMesaInputs[n].noise,4);memcpy(&band,&legacyMesaInputs[n].band,4);
            memcpy(&pillar,&legacyMesaInputs[n].height,4);
            for(int forest=0;forest<2;forest++)
            {
                c.lowerScanBound=0;c.seaLevel=8;
                BedrockRandom rng;bedrockSetSeed(&rng,42);BedrockRandom expectedRng=rng;
                uint32_t expected[64];int expectedDepth,depth;
                if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,surface.bands,column,64,
                    noise,band,pillar,forest,&expectedRng,expected,&expectedDepth)
                    || applyBedrockSampledLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&surface,
                    legacyMesaInputs[n].x,legacyMesaInputs[n].z,legacyMesaInputs[n].bryce,
                    &c,&states,column,64,noise,forest,&rng,out,&depth)
                    || depth!=expectedDepth || memcmp(out,expected,sizeof(expected))
                    || memcmp(&rng,&expectedRng,sizeof(rng))) return 1;
                BedrockRandom before=rng;depth=123;
                if(applyBedrockSampledLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&surface,30000001,0,1,
                    &c,&states,column,64,noise,forest,&rng,out,&depth)!=BEDROCK_INVALID_ARGUMENT
                    || depth!=123 || memcmp(out,expected,sizeof(expected)) || memcmp(&rng,&before,sizeof(rng))) return 1;
            }
        }
        /* Restore last explicit fixture context for the rollback probes. */
        c.seaLevel=40;c.lowerScanBound=10;
        BedrockRandom rng;bedrockSetSeed(&rng,42);BedrockRandom before=rng;
        uint32_t saved[64];memcpy(saved,out,sizeof(saved));int depth=123;
        if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,column,64,NAN,0,0,0,
            &rng,out,&depth)!=BEDROCK_INVALID_ARGUMENT || depth!=123
            || memcmp(&rng,&before,sizeof(rng)) || memcmp(saved,out,sizeof(out))) return 1;
        /* Lookup failure after several painted layers must also roll back. */
        if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,column,64,0,-100,0,0,
            &rng,out,&depth)!=BEDROCK_INVALID_ARGUMENT || depth!=123
            || memcmp(&rng,&before,sizeof(rng)) || memcmp(saved,out,sizeof(out))) return 1;
        {
            /* Below-sea filler equal to clay first resolves orange; a later
             * unavailable band color must preserve that updated clay token. */
            uint32_t shortColumn[]={2,1,1,1},shortOut[4];
            c.materials.states[1]=4;c.seaLevel=40;c.lowerScanBound=0;
            for(int i=0;i<16;i++) states.colors[i]=UINT32_MAX;
            states.colors[1]=12;bedrockSetSeed(&rng,42);
            if(applyBedrockLegacyMesaSurfaceColumnModel(MCBE_1_18_30,&c,&states,bands,shortColumn,4,
                0,0,0,0,&rng,shortOut,&depth) || shortOut[0]!=2 || shortOut[1]!=12
                || shortOut[2]!=12 || shortOut[3]!=12 || depth!=3) return 1;
        }
    }
    for(size_t n=0;n<sizeof(legacyMesaPillars)/sizeof(*legacyMesaPillars);n++)
    {
        float surface,pillar,roof,value;
        memcpy(&surface,&legacyMesaPillars[n].surface,4);memcpy(&pillar,&legacyMesaPillars[n].pillar,4);
        memcpy(&roof,&legacyMesaPillars[n].roof,4);
        if(combineBedrockLegacyMesaPillarModel(MCBE_1_18_30,surface,pillar,roof,&value)
            || bits(value)!=legacyMesaPillars[n].height) return 1;
        value=123;
        if(combineBedrockLegacyMesaPillarModel(MCBE_1_18_30,NAN,pillar,roof,&value)!=BEDROCK_INVALID_ARGUMENT
            || value!=123) return 1;
    }
    for(size_t n=0;n<sizeof(legacyMesaStates)/sizeof(*legacyMesaStates);n++)
    {
        BedrockLegacyMesaSurface state;
        if(initBedrockLegacyMesaSurfaceModel(MCBE_1_18_30,legacyMesaStates[n].seed,&state)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int i=0;i<6;i++)
        {
            for(int j=0;j<3;j++) hash=(hash^bits(state.offsets[i][j]))*UINT64_C(1099511628211);
            for(int j=0;j<512;j++) hash=(hash^state.permutation[i][j])*UINT64_C(1099511628211);
        }
        for(int i=0;i<64;i++) hash=(hash^state.bands[i])*UINT64_C(1099511628211);
        if(hash!=legacyMesaStates[n].hash) { fprintf(stderr,"Legacy Mesa state %zu\n",n);return 1; }
        BedrockLegacyMesaSurface before=state;
        if(initBedrockLegacyMesaSurfaceModel(-1,0,&state)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&state,&before,sizeof(state))) return 1;
        for(size_t k=0;k<sizeof(legacyMesaSamples)/sizeof(*legacyMesaSamples);k++)
        {
            if(legacyMesaSamples[k].seed!=legacyMesaStates[n].seed) continue;
            float x,z,value;memcpy(&x,&legacyMesaSamples[k].x,4);memcpy(&z,&legacyMesaSamples[k].z,4);
            if(sampleBedrockLegacyMesaNoiseModel(MCBE_1_18_30,&state,legacyMesaSamples[k].group,x,z,&value)
                || bits(value)!=legacyMesaSamples[k].value) return 1;
        }
        float value=123;
        if(sampleBedrockLegacyMesaNoiseModel(MCBE_1_18_30,&state,3,0,0,&value)!=BEDROCK_INVALID_ARGUMENT
            || value!=123 || sampleBedrockLegacyMesaNoiseModel(MCBE_1_18_30,&state,0,NAN,0,&value)!=BEDROCK_INVALID_ARGUMENT
            || value!=123) return 1;
    }
    {
        uint8_t bands[64];for(int i=0;i<64;i++) bands[i]=i%17;
        for(size_t n=0;n<sizeof(legacyMesaLookups)/sizeof(*legacyMesaLookups);n++)
        {
            uint8_t color=99;
            int status=selectBedrockLegacyMesaBandModel(MCBE_1_18_30,bands,legacyMesaLookups[n].y,
                legacyMesaLookups[n].noise,&color);
            if(legacyMesaLookups[n].color<0)
            { if(status!=BEDROCK_INVALID_ARGUMENT || color!=99) return 1; }
            else if(status || color!=legacyMesaLookups[n].color) return 1;
        }
        uint8_t color=99;
        if(selectBedrockLegacyMesaBandModel(MCBE_1_18_30,bands,0,NAN,&color)!=BEDROCK_INVALID_ARGUMENT
            || color!=99) return 1;
        bands[63]=17;
        if(selectBedrockLegacyMesaBandModel(MCBE_1_18_30,bands,0,0,&color)!=BEDROCK_INVALID_ARGUMENT
            || color!=99) return 1;
    }
    for(size_t n=0;n<sizeof(legacyMesaBands)/sizeof(*legacyMesaBands);n++)
    {
        BedrockRandom rng;bedrockSetSeed(&rng,legacyMesaBands[n].seed);
        bedrockSkip(&rng,legacyMesaBands[n].skip);uint8_t bands[64];
        if(generateBedrockLegacyMesaBandsModel(MCBE_1_18_30,&rng,bands)
            || memcmp(bands,legacyMesaBands[n].bands,sizeof(bands))) return 1;
        for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=legacyMesaBands[n].next[i]) return 1;
        BedrockRandom before=rng;
        if(generateBedrockLegacyMesaBandsModel(-1,&rng,bands)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&rng,&before,sizeof(rng)) || memcmp(bands,legacyMesaBands[n].bands,sizeof(bands))) return 1;
    }
    for(size_t n=0;n<sizeof(mesaBands118Fixtures)/sizeof(*mesaBands118Fixtures);n++)
    {
        BedrockRandom rng;bedrockSetSeed(&rng,mesaBands118Fixtures[n].seed);uint8_t bands[192];
        if(generateBedrockMesaBands118Model(MCBE_1_18_30,&rng,bands)
            || memcmp(bands,mesaBands118Fixtures[n].bands,sizeof(bands))) return 1;
        for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=mesaBands118Fixtures[n].next[i]) return 1;
        BedrockRandom before=rng;
        if(generateBedrockMesaBands118Model(-1,&rng,bands)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&rng,&before,sizeof(rng))
            || memcmp(bands,mesaBands118Fixtures[n].bands,sizeof(bands))) return 1;
    }
    {
        BedrockSurfaceNamedState registry[]={
            {{"minecraft:basalt","{}"},8},{{"minecraft:blackstone","{}"},9},
            {{"minecraft:soul_sand","{}"},6},{{"minecraft:soul_soil","{}"},7},
            {{"minecraft:gravel","{}"},5},{{"minecraft:lava","{}"},2},
            {{"minecraft:netherrack","{}"},4},{{"minecraft:air","{}"},0},
            {{"minecraft:water","{}"},1},{{"minecraft:stone","{}"},3},
            {{"minecraft:bedrock","{}"},10},{{"minecraft:ice","{}"},11},
            {{"minecraft:sandstone","{}"},12},{{"minecraft:red_sandstone","{}"},13},
            {{"minecraft:sand","{}"},14}};
        const size_t registryCount=sizeof(registry)/sizeof(*registry);
        BedrockSurfaceBlockFacts facts[15];BedrockSurfaceRegistryBindings globals;
        if(bindBedrockSurfaceRegistryModel(MCBE_1_18_30,registry,registryCount,facts,&globals)
            || globals.floorState!=10 || globals.globals[0]!=0 || globals.globals[1]!=1) return 1;
        BedrockBoundCappedSurface owners[2];BedrockCappedSurfaceCandidate floor[2][2],ceiling[2][2];
        BedrockCappedSurfaceMaterialSet materials[2];BedrockCappedSurfaceStates capped[2];
        const BedrockCappedSurfaceStates defaults={0,1,2,3,0,0,0,0,0};
        for(int k=0;k<2;k++)
        {
            BedrockCappedSurfaceParameters p;BedrockCappedSurfaceBindings b;
            if(getBedrockCappedSurfaceParametersModel(MCBE_1_18_30,k?"soulsand_valley":"basalt_deltas",&p)
                || bindBedrockCappedSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,registryCount,&b)
                || initBedrockBoundCappedSurfaceModel(MCBE_1_18_30,&b,42,owners+k)
                || viewBedrockBoundCappedSurfaceModel(MCBE_1_18_30,owners+k,&defaults,
                    floor[k],ceiling[k],materials+k,capped+k)) return 1;
        }
        if(materials[0].patch || !materials[1].patch) return 1;
        BedrockNetherSurfaceNoise noise;BedrockNetherSurfaceStates states={4,0,5,6,2};
        if(initBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,42,&noise)) return 1;
        const uint32_t column[]={4,3,0,4,4,1,4,4,4,2,4,3,4,0,4,4,4,1,4,4};
        uint32_t blocks[256*20],out[256*20];float surface[256];
        BedrockSurfaceColumnContext contexts[256];BedrockNetherSurfaceBuilder builders[256];
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int i=z*16+x,kind=(x+2*z)%3;
            memcpy(blocks+(x*16+z)*20,column,sizeof(column));
            contexts[i]=(BedrockSurfaceColumnContext){0};contexts[i].facts=facts;
            contexts[i].stateCount=registryCount;contexts[i].seaLevel=4+(i%2)*4;
            surface[i]=(float[]){-9,0,6}[i%3];
            builders[i]=(BedrockNetherSurfaceBuilder){kind?BEDROCK_BUILDER_CAPPED:BEDROCK_BUILDER_NETHER,
                &noise,&states,kind?materials+kind-1:NULL,kind?capped+kind-1:NULL};
        }
        BedrockRandom rng;bedrockSetSeed(&rng,123);BedrockCappedSurfaceColumnResult results[256];
        if(applyBedrockMixedNetherSurfaceChunkModel(MCBE_1_18_30,builders,-32,16,contexts,
            blocks,20,surface,10,&rng,out,results)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int i=0;i<256*20;i++) hash=(hash^out[i])*UINT64_C(1099511628211);
        for(int i=0;i<256;i++)
        {
            int values[]={results[i].floorDepth,results[i].ceilingDepth,results[i].floorThickness,results[i].ceilingThickness};
            for(int k=0;k<4;k++) hash=(hash^(uint32_t)values[k])*UINT64_C(1099511628211);
        }
        if(hash!=mixedNetherHash) { fprintf(stderr,"Mixed Nether painting hash\n");return 1; }
        for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=mixedNetherNext[i]) return 1;
        bedrockSetSeed(&rng,123);
        if(applyBedrockMixedNetherSurfaceChunkModel(MCBE_1_18_30,builders,-32,16,contexts,
            blocks,20,surface,10,&rng,blocks,results) || memcmp(blocks,out,sizeof(out))) return 1;
    }
    {
        BedrockSurfaceNamedState registry[]={
            {{"minecraft:basalt","{}"},12},{{"minecraft:blackstone","{}"},7},
            {{"minecraft:lava","{}"},4},{{"minecraft:netherrack","{}"},8},
            {{"minecraft:soul_sand","{}"},9},{{"minecraft:soul_soil","{}"},10},
            {{"minecraft:gravel","{}"},6}};
        BedrockCappedSurfaceParameters p;
        BedrockCappedSurfaceBindings b,saved;
        if(getBedrockCappedSurfaceParametersModel(MCBE_1_18_30,"minecraft:basalt_deltas",&p)
            || bindBedrockCappedSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,7,&b)
            || b.floorCount!=2 || b.ceilingCount!=1 || b.floor[0]!=12 || b.floor[1]!=7
            || b.ceiling[0]!=12 || b.ceiling[1]!=UINT32_MAX || b.waterReplacement!=4
            || b.stoneReplacement!=8 || b.patchMaterial!=UINT32_MAX) return 1;
        if(getBedrockCappedSurfaceParametersModel(MCBE_1_18_30,"soulsand_valley",&p)
            || bindBedrockCappedSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,7,&b)
            || b.floorCount!=2 || b.ceilingCount!=2 || b.floor[0]!=9 || b.floor[1]!=10
            || b.ceiling[0]!=9 || b.ceiling[1]!=10 || b.waterReplacement!=4
            || b.stoneReplacement!=8 || b.patchMaterial!=6) return 1;
        saved=b;
        for(size_t n=0;n<sizeof(cappedBoundNoiseStates)/sizeof(*cappedBoundNoiseStates);n++)
        {
            BedrockCappedSurfaceBindings selected=b;selected.ceilingCount=cappedBoundNoiseStates[n].ceilings;
            BedrockBoundCappedSurface owner;
            if(initBedrockBoundCappedSurfaceModel(MCBE_1_18_30,&selected,cappedBoundNoiseStates[n].seed,&owner)) return 1;
            uint64_t hash=UINT64_C(14695981039346656037);
            const BedrockCappedSurfaceNoise *noises[]={owner.floor,owner.floor+1,owner.ceiling,owner.ceiling+1,&owner.patch};
            for(int j=0;j<5;j++)
            {
                if(j==3 && selected.ceilingCount==1) continue;
                for(int a=0;a<3;a++)
                { uint32_t value;memcpy(&value,noises[j]->offset+a,4);hash=(hash^value)*UINT64_C(1099511628211); }
                for(int a=0;a<512;a++) hash=(hash^noises[j]->permutation[a])*UINT64_C(1099511628211);
            }
            if(hash!=cappedBoundNoiseStates[n].hash) return 1;
            BedrockBoundCappedSurface copy=owner;
            BedrockCappedSurfaceCandidate floors[2],ceilings[2];BedrockCappedSurfaceMaterialSet materials;
            BedrockCappedSurfaceStates defaults={0,1,2,3,0,0,0,0,0},states;
            if(viewBedrockBoundCappedSurfaceModel(MCBE_1_18_30,&copy,&defaults,floors,ceilings,&materials,&states)
                || floors[0].noise!=copy.floor || ceilings[0].noise!=copy.ceiling
                || materials.patch!=&copy.patch || materials.floorCount!=2
                || materials.ceilingCount!=selected.ceilingCount || floors[0].state!=9
                || floors[1].state!=10 || states.patchMaterial!=6 || states.stoneReplacement!=8
                || states.waterReplacement!=4 || states.air!=0 || states.stone!=3) return 1;
            copy.bindings.floorCount=3;BedrockBoundCappedSurface previous=owner;
            if(initBedrockBoundCappedSurfaceModel(MCBE_1_18_30,&copy.bindings,0,&owner)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&owner,&previous,sizeof(owner))) return 1;
        }
        if(bindBedrockCappedSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,6,&b)!=BEDROCK_UNSUPPORTED
            || memcmp(&b,&saved,sizeof(b))) return 1;
        registry[6]=registry[4];registry[6].state=11;
        if(bindBedrockCappedSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,7,&b)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&b,&saved,sizeof(b))) return 1;
        p.floorCount=3;
        if(bindBedrockCappedSurfaceMaterialsModel(MCBE_1_18_30,&p,registry,7,&b)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&b,&saved,sizeof(b))) return 1;
        BedrockCappedSurfaceParameters before=p;
        if(getBedrockCappedSurfaceParametersModel(MCBE_1_18_30,"hell",&p)!=BEDROCK_UNSUPPORTED
            || memcmp(&p,&before,sizeof(p))) return 1;
    }
    {
        BedrockSurfaceColumnContext c={0};c.stateCount=12;
        BedrockCappedSurfaceStates states={0,1,2,3,6,7,8,9,10};
        const uint32_t column[]={3,4,0,4,4,1,4,4,4,2,5,3,4,0,4,4,4,1,4,4};
        for(size_t n=0;n<sizeof(seededCappedSurfaceFixtures)/sizeof(*seededCappedSurfaceFixtures);n++)
        {
            c.seaLevel=seededCappedSurfaceFixtures[n].sea;float noise;memcpy(&noise,&seededCappedSurfaceFixtures[n].noise,4);
            BedrockRandom rng;bedrockSetSeed(&rng,seededCappedSurfaceFixtures[n].seed);
            uint32_t out[20];BedrockCappedSurfaceColumnResult result;
            if(applyBedrockSeededCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,noise,
                seededCappedSurfaceFixtures[n].patch,11,&rng,out,&result)
                || result.floorThickness!=seededCappedSurfaceFixtures[n].floor
                || result.ceilingThickness!=seededCappedSurfaceFixtures[n].ceiling
                || result.floorDepth!=seededCappedSurfaceFixtures[n].bedrockFloor
                || result.ceilingDepth!=seededCappedSurfaceFixtures[n].bedrockCeiling
                || memcmp(out,seededCappedSurfaceFixtures[n].blocks,sizeof(out)))
            { fprintf(stderr,"Seeded capped %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=seededCappedSurfaceFixtures[n].next[i]) return 1;
            uint32_t inPlace[20];memcpy(inPlace,column,sizeof(inPlace));
            bedrockSetSeed(&rng,seededCappedSurfaceFixtures[n].seed);
            if(applyBedrockSeededCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,inPlace,20,noise,
                seededCappedSurfaceFixtures[n].patch,11,&rng,inPlace,&result) || memcmp(out,inPlace,sizeof(out))) return 1;
            BedrockRandom before=rng;BedrockCappedSurfaceColumnResult saved=result;
            if(applyBedrockSeededCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,NAN,0,11,&rng,out,&result)
                !=BEDROCK_INVALID_ARGUMENT || memcmp(out,inPlace,sizeof(out))
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(&result,&saved,sizeof(result))) return 1;
        }
    }
    {
        BedrockCappedSurfaceNoise noise;
        for(size_t n=0;n<sizeof(cappedNoiseStates)/sizeof(*cappedNoiseStates);n++)
        {
            if(initBedrockCappedSurfaceNoiseModel(MCBE_1_18_30,cappedNoiseStates[n].seed,&noise)) return 1;
            uint64_t hash=UINT64_C(14695981039346656037);
            for(int a=0;a<3;a++)
            {
                uint32_t value;memcpy(&value,noise.offset+a,4);hash=(hash^value)*UINT64_C(1099511628211);
            }
            for(int i=0;i<512;i++) hash=(hash^noise.permutation[i])*UINT64_C(1099511628211);
            if(hash!=cappedNoiseStates[n].hash) return 1;
        }
        for(size_t n=0;n<sizeof(cappedNoiseSamples)/sizeof(*cappedNoiseSamples);n++)
        {
            float x,y,z,value;uint32_t bits;
            memcpy(&x,&cappedNoiseSamples[n].x,4);memcpy(&y,&cappedNoiseSamples[n].y,4);
            memcpy(&z,&cappedNoiseSamples[n].z,4);
            if(initBedrockCappedSurfaceNoiseModel(MCBE_1_18_30,cappedNoiseSamples[n].seed,&noise)
                || sampleBedrockCappedSurfaceNoiseModel(MCBE_1_18_30,&noise,x,y,z,&value)) return 1;
            memcpy(&bits,&value,4);if(bits!=cappedNoiseSamples[n].value) return 1;
        }
        BedrockCappedSurfaceNoise noises[3];BedrockCappedSurfaceCandidate candidates[3];
        for(int i=0;i<3;i++)
        {
            if(initBedrockCappedSurfaceNoiseModel(MCBE_1_18_30,42+i,noises+i)) return 1;
            candidates[i]=(BedrockCappedSurfaceCandidate){100+i,noises+i};
        }
        for(size_t n=0;n<sizeof(cappedMaterialSelections)/sizeof(*cappedMaterialSelections);n++)
        {
            uint32_t chosen;
            if(selectBedrockCappedSurfaceMaterialModel(MCBE_1_18_30,candidates,3,
                cappedMaterialSelections[n].x*.0625f,(float)cappedMaterialSelections[n].y,
                cappedMaterialSelections[n].z*.0625f,&chosen)
                || chosen!=(uint32_t)(100+cappedMaterialSelections[n].index)) return 1;
        }
        {
            BedrockCappedSurfaceCandidate floor[3],ceiling={9,NULL};
            for(int i=0;i<3;i++) floor[i]=(BedrockCappedSurfaceCandidate){6+i,noises+i};
            BedrockCappedSurfaceMaterialSet materials={floor,&ceiling,3,1,noises};
            const uint32_t column[]={3,4,0,4,4,1,4,4,4,2,5,3,4,0,4,4,4,1,4,4};
            BedrockSurfaceColumnContext c={0};c.stateCount=13;
            for(size_t n=0;n<sizeof(cappedMaterialSelections)/sizeof(*cappedMaterialSelections);n++)
            {
                c.seaLevel=cappedMaterialSelections[n].y;
                BedrockCappedSurfaceStates states={0,1,2,3,6+cappedMaterialSelections[n].index,9,10,11,12};
                BedrockRandom rng,oracle;bedrockSetSeed(&rng,123);oracle=rng;
                uint32_t expected[20],out[20];BedrockCappedSurfaceResult actual,chosen;
                if(applyBedrockCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,6,
                    cappedMaterialSelections[n].patch,&oracle,expected,&chosen)
                    || applyBedrockSampledCappedSurfaceColumnModel(MCBE_1_18_30,&materials,
                    cappedMaterialSelections[n].x,cappedMaterialSelections[n].z,&c,&states,column,20,6,&rng,out,&actual)
                    || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))
                    || actual.floorThickness!=chosen.floorThickness || actual.ceilingThickness!=chosen.ceilingThickness) return 1;
                BedrockRandom before=rng;BedrockCappedSurfaceResult beforeResult=actual;
                if(applyBedrockSampledCappedSurfaceColumnModel(MCBE_1_18_30,&materials,30000001,0,
                    &c,&states,column,20,6,&rng,out,&actual)!=BEDROCK_INVALID_ARGUMENT
                    || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&before,sizeof(rng))
                    || memcmp(&actual,&beforeResult,sizeof(actual))) return 1;
                BedrockCappedSurfaceColumnResult seededActual,seededChosen;
                bedrockSetSeed(&rng,123);oracle=rng;
                if(applyBedrockSeededCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,6,
                    cappedMaterialSelections[n].patch,4,&oracle,expected,&seededChosen)
                    || applyBedrockSeededSampledCappedSurfaceColumnModel(MCBE_1_18_30,&materials,
                    cappedMaterialSelections[n].x,cappedMaterialSelections[n].z,&c,&states,column,20,6,
                    4,&rng,out,&seededActual) || memcmp(out,expected,sizeof(out))
                    || memcmp(&rng,&oracle,sizeof(rng)) || seededActual.floorDepth!=seededChosen.floorDepth
                    || seededActual.ceilingDepth!=seededChosen.ceilingDepth
                    || seededActual.floorThickness!=seededChosen.floorThickness
                    || seededActual.ceilingThickness!=seededChosen.ceilingThickness) return 1;
            }
        }
        uint32_t chosen=99;
        if(selectBedrockCappedSurfaceMaterialModel(MCBE_1_18_30,NULL,0,NAN,NAN,NAN,&chosen)
            || chosen!=UINT32_MAX) return 1;
        candidates[0].noise=NULL;
        if(selectBedrockCappedSurfaceMaterialModel(MCBE_1_18_30,candidates,1,NAN,NAN,NAN,&chosen)
            || chosen!=100) return 1;
        if(selectBedrockCappedSurfaceMaterialModel(MCBE_1_18_30,candidates,3,0,0,0,&chosen)
            !=BEDROCK_INVALID_ARGUMENT || chosen!=100) return 1;
        candidates[0].noise=noises;candidates[1].noise=noises;candidates[2].noise=noises;
        if(selectBedrockCappedSurfaceMaterialModel(MCBE_1_18_30,candidates,3,0,0,0,&chosen)
            || chosen!=100) return 1;
    }
    {
        BedrockSurfaceColumnContext c={0};c.stateCount=11;
        BedrockCappedSurfaceStates states={0,1,2,3,6,7,8,9,10};
        const uint32_t column[]={3,4,0,4,4,1,4,4,4,2,5,3,4,0,4,4,4,1,4,4};
        for(size_t n=0;n<sizeof(cappedSurfaceFixtures)/sizeof(*cappedSurfaceFixtures);n++)
        {
            c.seaLevel=cappedSurfaceFixtures[n].sea;float noise;memcpy(&noise,&cappedSurfaceFixtures[n].noise,4);
            BedrockRandom rng;bedrockSetSeed(&rng,cappedSurfaceFixtures[n].seed);
            uint32_t out[20];BedrockCappedSurfaceResult result;
            if(applyBedrockCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,noise,
                cappedSurfaceFixtures[n].patch,&rng,out,&result)
                || result.floorThickness!=cappedSurfaceFixtures[n].floor
                || result.ceilingThickness!=cappedSurfaceFixtures[n].ceiling
                || memcmp(out,cappedSurfaceFixtures[n].blocks,sizeof(out)))
            { fprintf(stderr,"Capped surface %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=cappedSurfaceFixtures[n].next[i]) return 1;
            uint32_t inPlace[20];memcpy(inPlace,column,sizeof(inPlace));
            bedrockSetSeed(&rng,cappedSurfaceFixtures[n].seed);
            if(applyBedrockCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,inPlace,20,noise,
                cappedSurfaceFixtures[n].patch,&rng,inPlace,&result) || memcmp(out,inPlace,sizeof(out))) return 1;
            BedrockRandom before=rng;BedrockCappedSurfaceResult beforeResult=result;
            if(applyBedrockCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,NAN,0,&rng,out,&result)
                !=BEDROCK_INVALID_ARGUMENT || memcmp(out,inPlace,sizeof(out))
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(&result,&beforeResult,sizeof(result))) return 1;
            states.floorMaterial=UINT32_MAX;
            if(applyBedrockCappedSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,6,0,&rng,out,&result)
                !=BEDROCK_UNSUPPORTED || memcmp(out,inPlace,sizeof(out))
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(&result,&beforeResult,sizeof(result))) return 1;
            states.floorMaterial=6;
        }
    }
    {
        BedrockSurfaceBlockFacts facts[]={{123,3,0,0},{0x53fd998,3,0,0}};
        BedrockSurfaceColumnContext contexts[256];
        for(int i=0;i<256;i++)
        {
            contexts[i]=(BedrockSurfaceColumnContext){0};contexts[i].facts=facts;
            contexts[i].stateCount=2;contexts[i].seaLevel=8;
        }
        /* Synthetic non-netherrack states isolate native driver writes/draws. */
        BedrockNetherSurfaceStates states={0,0,0,0,0};
        BedrockNetherSurfaceNoise noise;
        if(initBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,42,&noise)) return 1;
        uint32_t blocks[256*20]={0},expected[256*20]={0},out[256*20];float surface[256]={0};
        BedrockNetherSurfaceColumnResult actual[256],wanted[256];
        BedrockRandom rng,oracle;bedrockSetSeed(&rng,42);oracle=rng;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int i=z*16+x,offset=(x*16+z)*20;
            int floor=2+(bedrockNextUInt(&oracle)&3),ceiling=bedrockNextInt(&oracle,5)+1;
            for(int y=0;y<floor;y++) expected[offset+y]=1;
            for(int y=20-ceiling;y<20;y++) expected[offset+y]=1;
            for(int k=0;k<3;k++) bedrockNextFloat(&oracle);
            wanted[i]=(BedrockNetherSurfaceColumnResult){floor,ceiling,3};
        }
        if(applyBedrockNetherSurfaceChunkModel(MCBE_1_18_30,&noise,-32,16,contexts,&states,
            blocks,20,surface,1,&rng,out,actual) || memcmp(out,expected,sizeof(out))
            || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        for(int i=0;i<256;i++) if(actual[i].floorDepth!=wanted[i].floorDepth
            || actual[i].ceilingDepth!=wanted[i].ceilingDepth || actual[i].thickness!=3) return 1;
        /* Mixed builders consume either three ordinary or two capped floats.
         * All states are capped-solid, isolating the driver and visit order. */
        BedrockNetherSurfaceBuilder builders[256];
        BedrockCappedSurfaceStates capped={2,2,2,2,0,0,UINT32_MAX,UINT32_MAX,UINT32_MAX};
        BedrockCappedSurfaceCandidate candidate={0,NULL};
        BedrockCappedSurfaceMaterialSet materials={&candidate,&candidate,1,1,NULL};
        BedrockCappedSurfaceColumnResult mixed[256],savedMixed[256];
        memset(expected,0,sizeof(expected));bedrockSetSeed(&rng,42);oracle=rng;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int i=z*16+x,offset=(x*16+z)*20,isCapped=(x+2*z)%3==0;
            contexts[i].stateCount=isCapped?3:2;
            builders[i]=(BedrockNetherSurfaceBuilder){isCapped?BEDROCK_BUILDER_CAPPED:BEDROCK_BUILDER_NETHER,
                isCapped?NULL:&noise,isCapped?NULL:&states,isCapped?&materials:NULL,isCapped?&capped:NULL};
            int floor=2+(bedrockNextUInt(&oracle)&3),ceiling=bedrockNextInt(&oracle,5)+1;
            for(int y=0;y<floor;y++) expected[offset+y]=1;
            for(int y=20-ceiling;y<20;y++) expected[offset+y]=1;
            for(int k=0;k<(isCapped?2:3);k++) bedrockNextFloat(&oracle);
            savedMixed[i]=(BedrockCappedSurfaceColumnResult){floor,ceiling,3,isCapped?3:0};
        }
        if(applyBedrockMixedNetherSurfaceChunkModel(MCBE_1_18_30,builders,-32,16,contexts,
            blocks,20,surface,1,&rng,out,mixed) || memcmp(out,expected,sizeof(out))
            || memcmp(&rng,&oracle,sizeof(rng)) || memcmp(mixed,savedMixed,sizeof(mixed))) return 1;
        BedrockRandom mixedBefore=rng;
        contexts[255].seaLevel=99999;
        if(applyBedrockMixedNetherSurfaceChunkModel(MCBE_1_18_30,builders,-32,16,contexts,
            blocks,20,surface,1,&rng,out,mixed)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&mixedBefore,sizeof(rng))
            || memcmp(mixed,savedMixed,sizeof(mixed))) return 1;
        contexts[255].seaLevel=8;bedrockSetSeed(&rng,42);
        uint32_t alias[256*20]={0};
        if(applyBedrockMixedNetherSurfaceChunkModel(MCBE_1_18_30,builders,-32,16,contexts,
            alias,20,surface,1,&rng,alias,mixed) || memcmp(alias,expected,sizeof(alias))
            || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        /* Restore the ordinary-only expected buffers/stream for checks below. */
        for(int i=0;i<256;i++) contexts[i].stateCount=2;
        bedrockSetSeed(&rng,42);
        if(applyBedrockNetherSurfaceChunkModel(MCBE_1_18_30,&noise,-32,16,contexts,&states,
            blocks,20,surface,1,&rng,expected,actual)) return 1;
        oracle=rng;memcpy(out,expected,sizeof(out));
        BedrockRandom before=rng;BedrockNetherSurfaceColumnResult saved[256];memcpy(saved,actual,sizeof(saved));
        contexts[255].seaLevel=99999;
        if(applyBedrockNetherSurfaceChunkModel(MCBE_1_18_30,&noise,-32,16,contexts,&states,
            blocks,20,surface,1,&rng,out,actual)!=BEDROCK_INVALID_ARGUMENT || memcmp(out,expected,sizeof(out))
            || memcmp(&rng,&before,sizeof(rng)) || memcmp(saved,actual,sizeof(saved))) return 1;
        contexts[255].seaLevel=8;bedrockSetSeed(&rng,42);
        if(applyBedrockNetherSurfaceChunkModel(MCBE_1_18_30,&noise,-32,16,contexts,&states,
            blocks,20,surface,1,&rng,blocks,actual) || memcmp(blocks,expected,sizeof(blocks))
            || memcmp(&rng,&oracle,sizeof(rng))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fdc58,3,0,0},{0x53fd8b8,0,0,0},
            {0x53fd9c8,15,0,0},{0x53fdc60,15,0,0},{0x53fd9b8,6,0,1},
            {123,0,0,0},{0x53fd998,3,0,0}};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=7;
        const BedrockNetherSurfaceStates states={0,1,2,3,4};
        const uint32_t column[]={0,0,5,0,1,0,0,5,0,1,0,0,0,1,0,5,0,0,0,1};
        for(size_t n=0;n<sizeof(seededNetherSurfaceFixtures)/sizeof(*seededNetherSurfaceFixtures);n++)
        {
            float surface,first,second;memcpy(&surface,&seededNetherSurfaceFixtures[n].surface,4);
            memcpy(&first,&seededNetherSurfaceFixtures[n].first,4);memcpy(&second,&seededNetherSurfaceFixtures[n].second,4);
            c.seaLevel=seededNetherSurfaceFixtures[n].sea;
            BedrockRandom rng;bedrockSetSeed(&rng,seededNetherSurfaceFixtures[n].seed);
            uint32_t out[20];BedrockNetherSurfaceColumnResult result;
            if(applyBedrockSeededNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,surface,first,second,
                6,&rng,out,&result) || result.thickness!=seededNetherSurfaceFixtures[n].depth
                || result.floorDepth!=seededNetherSurfaceFixtures[n].floor
                || result.ceilingDepth!=seededNetherSurfaceFixtures[n].ceiling
                || memcmp(out,seededNetherSurfaceFixtures[n].blocks,sizeof(out)))
            { fprintf(stderr,"Seeded Nether %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=seededNetherSurfaceFixtures[n].next[i]) return 1;
            bedrockSetSeed(&rng,seededNetherSurfaceFixtures[n].seed);
            uint32_t inPlace[20];memcpy(inPlace,column,sizeof(inPlace));
            if(applyBedrockSeededNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,inPlace,20,surface,first,second,
                6,&rng,inPlace,&result) || memcmp(out,inPlace,sizeof(out))) return 1;
            BedrockRandom before=rng;BedrockNetherSurfaceColumnResult beforeResult=result;
            if(applyBedrockSeededNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,surface,NAN,second,
                6,&rng,out,&result)!=BEDROCK_INVALID_ARGUMENT || memcmp(out,inPlace,sizeof(out))
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(&result,&beforeResult,sizeof(result))) return 1;
        }
        for(size_t n=0;n<sizeof(netherColumnSamples)/sizeof(*netherColumnSamples);n++)
        {
            BedrockNetherSurfaceNoise noise;
            if(initBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,netherColumnSamples[n].seed,&noise)) return 1;
            float first,second;memcpy(&first,&netherColumnSamples[n].first,4);memcpy(&second,&netherColumnSamples[n].second,4);
            uint32_t expected[20],out[20];BedrockRandom rng,oracle;bedrockSetSeed(&rng,123);oracle=rng;c.seaLevel=8;
            BedrockNetherSurfaceColumnResult actual,chosen;
            if(applyBedrockSeededNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,6,first,second,6,
                &oracle,expected,&chosen)
                || applyBedrockSeededSampledNetherSurfaceColumnModel(MCBE_1_18_30,&noise,
                netherColumnSamples[n].x,netherColumnSamples[n].z,&c,&states,column,20,6,6,&rng,out,&actual)
                || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))
                || actual.floorDepth!=chosen.floorDepth || actual.ceilingDepth!=chosen.ceilingDepth
                || actual.thickness!=chosen.thickness) return 1;
        }
        {
            uint32_t small[5]={0},out[5];BedrockRandom rng,oracle;bedrockSetSeed(&rng,1);oracle=rng;
            int floor=2+(bedrockNextUInt(&oracle)&3),ceiling=bedrockNextInt(&oracle,5)+1;
            for(int i=0;i<3;i++) bedrockNextFloat(&oracle);
            BedrockNetherSurfaceColumnResult result;
            if(applyBedrockSeededNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,small,5,0,0,0,6,&rng,out,&result)
                || result.floorDepth!=floor || result.ceilingDepth!=ceiling || result.thickness!=3
                || memcmp(&rng,&oracle,sizeof(rng))) return 1;
            for(int y=0;y<5;y++) if(out[y]!=(uint32_t)(y<floor || y>=5-ceiling?6:0)) return 1;
        }
    }
    {
        BedrockNetherSurfaceNoise noise;
        for(size_t n=0;n<sizeof(netherNoiseStates)/sizeof(*netherNoiseStates);n++)
        {
            if(initBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,netherNoiseStates[n].seed,&noise)) return 1;
            uint64_t hash=UINT64_C(14695981039346656037);
            for(int r=0;r<4;r++)
            {
                for(int a=0;a<3;a++)
                {
                    uint32_t value;memcpy(&value,&noise.offsets[r][a],4);
                    hash=(hash^value)*UINT64_C(1099511628211);
                }
                for(int i=0;i<512;i++) hash=(hash^noise.permutation[r][i])*UINT64_C(1099511628211);
            }
            if(hash!=netherNoiseStates[n].hash) { fprintf(stderr,"Nether noise state %zu\n",n);return 1; }
        }
        BedrockNetherSurfaceNoise saved=noise;
        for(size_t n=0;n<sizeof(netherNoiseSamples)/sizeof(*netherNoiseSamples);n++)
        {
            float x,y,z,value;uint32_t bits;
            memcpy(&x,&netherNoiseSamples[n].x,4);memcpy(&y,&netherNoiseSamples[n].y,4);
            memcpy(&z,&netherNoiseSamples[n].z,4);
            if(initBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,netherNoiseSamples[n].seed,&noise)
                || sampleBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,&noise,x,y,z,&value)) return 1;
            memcpy(&bits,&value,4);
            if(bits!=netherNoiseSamples[n].value) { fprintf(stderr,"Nether noise sample %zu\n",n);return 1; }
        }
        saved=noise;
        float untouched=123;
        if(sampleBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,&noise,NAN,0,0,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || untouched!=123
            || sampleBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,&noise,0,30000002,0,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || untouched!=123) return 1;
        if(initBedrockNetherSurfaceNoiseModel(-1,42,&noise)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fdc58,3,0,0},{0x53fd8b8,0,0,0},
            {0x53fd9c8,15,0,0},{0x53fdc60,15,0,0},{0x53fd9b8,6,0,1},{123,0,0,0}};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=6;
        const BedrockNetherSurfaceStates states={0,1,2,3,4};
        const uint32_t column[]={0,0,5,0,1,0,0,5,0,1,0,0,0,1,0,5,0,0,0,1};
        for(size_t n=0;n<sizeof(netherColumnSamples)/sizeof(*netherColumnSamples);n++)
        {
            BedrockNetherSurfaceNoise noise;
            if(initBedrockNetherSurfaceNoiseModel(MCBE_1_18_30,netherColumnSamples[n].seed,&noise)) return 1;
            float first,second;memcpy(&first,&netherColumnSamples[n].first,4);
            memcpy(&second,&netherColumnSamples[n].second,4);
            BedrockRandom rng,oracle;bedrockSetSeed(&rng,456);oracle=rng;c.seaLevel=8;
            uint32_t expected[20],out[20];int actualDepth,expectedDepth;
            if(applyBedrockNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,6,first,second,
                &oracle,expected,&expectedDepth)
                || applyBedrockSampledNetherSurfaceColumnModel(MCBE_1_18_30,&noise,
                netherColumnSamples[n].x,netherColumnSamples[n].z,&c,&states,column,20,6,&rng,out,&actualDepth)
                || memcmp(expected,out,sizeof(out)) || actualDepth!=expectedDepth
                || memcmp(&rng,&oracle,sizeof(rng))) { fprintf(stderr,"Sampled Nether %zu\n",n);return 1; }
            BedrockRandom before=rng;int beforeDepth=actualDepth;
            if(applyBedrockSampledNetherSurfaceColumnModel(MCBE_1_18_30,&noise,
                30000001,0,&c,&states,column,20,6,&rng,out,&actualDepth)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(expected,out,sizeof(out)) || actualDepth!=beforeDepth
                || memcmp(&rng,&before,sizeof(rng))) return 1;
        }
        for(size_t n=0;n<sizeof(netherSurfaceFixtures)/sizeof(*netherSurfaceFixtures);n++)
        {
            float surface,first,second;memcpy(&surface,&netherSurfaceFixtures[n].surface,4);
            memcpy(&first,&netherSurfaceFixtures[n].first,4);memcpy(&second,&netherSurfaceFixtures[n].second,4);
            c.seaLevel=netherSurfaceFixtures[n].sea;
            BedrockRandom rng;bedrockSetSeed(&rng,netherSurfaceFixtures[n].seed);
            uint32_t out[20];int depth;
            if(applyBedrockNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,surface,first,second,
                &rng,out,&depth) || depth!=netherSurfaceFixtures[n].depth
                || memcmp(out,netherSurfaceFixtures[n].blocks,sizeof(out)))
            { fprintf(stderr,"Nether surface %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=netherSurfaceFixtures[n].next[i]) return 1;
            uint32_t inPlace[20];memcpy(inPlace,column,sizeof(inPlace));
            bedrockSetSeed(&rng,netherSurfaceFixtures[n].seed);
            if(applyBedrockNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,inPlace,20,surface,first,second,
                &rng,inPlace,&depth) || memcmp(out,inPlace,sizeof(out))) return 1;
            BedrockRandom before=rng;int beforeDepth=depth;
            uint32_t invalid[20];memcpy(invalid,column,sizeof(invalid));invalid[0]=6;
            if(applyBedrockNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,invalid,20,surface,first,second,
                &rng,out,&depth)!=BEDROCK_INVALID_ARGUMENT || depth!=beforeDepth
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(out,inPlace,sizeof(out))) return 1;
            if(applyBedrockNetherSurfaceColumnModel(MCBE_1_18_30,&c,&states,column,20,surface,NAN,second,
                &rng,out,&depth)!=BEDROCK_INVALID_ARGUMENT || depth!=beforeDepth
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(out,inPlace,sizeof(out))) return 1;
        }
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fd8b8,0,0,0},{0x53fd928,3,0,0},
            {0x53fd9a8,5,0,1},{0x53fdd40,3,0,0},{0x53fd998,3,0,0}};
        BedrockSurfaceColumnContext contexts[256];
        const uint32_t column[]={1,1,1,1,0,1,2,1,1,0,1,2,1};
        const uint32_t surface[]={1,1,3,3,0,1,2,3,3,0,3,2,3};
        uint32_t blocks[256*13],expected[256*13],out[256*13];
        BedrockSurfaceColumnRandomResult actual[256];
        BedrockRandom rng,oracle;bedrockSetSeed(&rng,42);oracle=rng;
        for(int i=0;i<256;i++)
        {
            contexts[i]=(BedrockSurfaceColumnContext){0};contexts[i].facts=facts;contexts[i].stateCount=5;
        }
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int offset=(x*16+z)*13;
            memcpy(blocks+offset,column,sizeof(column));memcpy(expected+offset,surface,sizeof(surface));
        }
        if(applyBedrockEndSurfaceChunkModel(MCBE_1_18_30,contexts,blocks,13,3,&rng,out,actual)
            || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        for(int i=0;i<256;i++) if(actual[i].floorDepth || actual[i].thickness || actual[i].sandDraws) return 1;
        BedrockRandom before=rng;BedrockSurfaceColumnRandomResult savedResults[256];
        memcpy(savedResults,actual,sizeof(actual));contexts[255].facts=NULL;
        if(applyBedrockEndSurfaceChunkModel(MCBE_1_18_30,contexts,blocks,13,3,&rng,out,actual)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&before,sizeof(rng))
            || memcmp(actual,savedResults,sizeof(actual))) return 1;
        contexts[255].facts=facts;bedrockSetSeed(&rng,42);
        if(applyBedrockEndSurfaceChunkModel(MCBE_1_18_30,contexts,blocks,13,3,&rng,blocks,actual)
            || memcmp(blocks,expected,sizeof(blocks)) || memcmp(&rng,&oracle,sizeof(rng))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fd8b8,0,0,0},{0x53fd928,3,0,0},
            {0x53fd9a8,5,0,1},{123,3,0,0},{0x53fd998,3,0,0},{0x53fd928,0,0,0}};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=6;
        const uint32_t column[]={1,1,1,1,0,1,2,1,1,0,1,2,1};
        const uint32_t expected[]={1,1,3,3,0,1,2,3,3,0,3,2,3};
        uint32_t out[13];
        if(applyBedrockEndSurfaceColumnModel(MCBE_1_18_30,&c,column,13,3,out)
            || memcmp(out,expected,sizeof(out))) return 1;
        memcpy(out,column,sizeof(out));
        if(applyBedrockEndSurfaceColumnModel(MCBE_1_18_30,&c,out,13,3,out)
            || memcmp(out,expected,sizeof(out))) return 1;
        /* The materialKind0 reset takes precedence even for a stone type. */
        const uint32_t unusual[]={1,1,1,5,1,1,1};
        const uint32_t unusualExpected[]={1,3,3,5,1,3,3};uint32_t unusualOut[7];
        if(applyBedrockEndSurfaceColumnModel(MCBE_1_18_30,&c,unusual,7,3,unusualOut)
            || memcmp(unusualOut,unusualExpected,sizeof(unusualOut))) return 1;
        for(uint32_t seed=0;seed<20;seed++)
        {
            BedrockRandom rng,oracle;bedrockSetSeed(&rng,seed);oracle=rng;
            int floor=2+(bedrockNextUInt(&oracle)&3);
            uint32_t wanted[13];memcpy(wanted,expected,sizeof(wanted));
            for(int y=0;y<floor;y++) wanted[y]=4;
            BedrockSurfaceColumnRandomResult result;
            if(applyBedrockFloorThenEndSurfaceColumnModel(MCBE_1_18_30,&c,column,13,4,3,&rng,out,&result)
                || memcmp(out,wanted,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))
                || result.floorDepth!=floor || result.thickness || result.sandDraws) return 1;
            BedrockRandom before=rng;BedrockSurfaceColumnRandomResult beforeResult=result;
            if(applyBedrockFloorThenEndSurfaceColumnModel(MCBE_1_18_30,&c,column,13,4,6,&rng,out,&result)
                !=BEDROCK_INVALID_ARGUMENT || memcmp(out,wanted,sizeof(out))
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(&result,&beforeResult,sizeof(result))) return 1;
        }
        uint32_t invalid[13];memcpy(invalid,column,sizeof(invalid));invalid[0]=6;
        uint32_t saved[13];memcpy(saved,out,sizeof(saved));
        if(applyBedrockEndSurfaceColumnModel(MCBE_1_18_30,&c,invalid,13,3,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,saved,sizeof(out))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fd8b8,0,0,0},{0x53fd928,3,0,0},
            {0x53fd998,3,0,0},{0x53fdf40,3,0,0},{0x53fdc08,3,0,0}};
        BedrockSurfaceColumnContext contexts[256];
        BedrockBiomeTemperatureParameters temperatures[256];
        BedrockSurfaceColumnRandomResult actual[256],expectedResults[256];
        int builders[256];float noise[256]={0};uint32_t blocks[256*8],out[256*8],expected[256*8];
        BedrockBiomeTemperatureNoise fixed;BedrockFrozenSurfaceNoise frozenNoise;
        if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&fixed)
            || initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,42,&frozenNoise)) return 1;
        BedrockFrozenSurfaceChunkInput frozen={&frozenNoise,temperatures,3,4};
        for(int i=0;i<256;i++)
        {
            contexts[i]=(BedrockSurfaceColumnContext){0};contexts[i].facts=facts;
            contexts[i].stateCount=5;contexts[i].seaLevel=7;
            temperatures[i]=(BedrockBiomeTemperatureParameters){0,0};
            builders[i]=i%4==0?BEDROCK_BUILDER_DEFAULT:i%4==1?BEDROCK_BUILDER_SWAMP:
                i%4==2?BEDROCK_BUILDER_FROZEN_OCEAN:BEDROCK_BUILDER_NONE;
            if(builders[i]==BEDROCK_BUILDER_NONE) contexts[i].facts=NULL;
        }
        for(int i=0;i<256*8;i++) blocks[i]=expected[i]=1;
        BedrockRandom rng,oracle;bedrockSetSeed(&rng,123);oracle=rng;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int i=z*16+x,offset=(x*16+z)*8;
            int floor=2+(bedrockNextUInt(&oracle)&3);
            for(int y=0;y<floor;y++) expected[offset+y]=2;
            if(builders[i]==BEDROCK_BUILDER_FROZEN_OCEAN)
            {
                bedrockNextInt(&oracle,4);bedrockNextInt(&oracle,10);
                /* All remaining solid layers still consume bounded5. Floor
                 * type terminates the scan before its own bounded5 draw. */
                for(int y=7;y>=floor;y--) if(y<=bedrockNextInt(&oracle,5)) expected[offset+y]=2;
            }
            if(builders[i]!=BEDROCK_BUILDER_NONE) bedrockNextFloat(&oracle);
            expectedResults[i]=(BedrockSurfaceColumnRandomResult){floor,builders[i]==BEDROCK_BUILDER_NONE?0:3,0};
        }
        if(applyBedrockSurfaceChunkWithFrozenModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,-32,16,
            blocks,8,noise,2,4,&rng,out,actual) || memcmp(expected,out,sizeof(out))
            || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        for(int i=0;i<256;i++) if(actual[i].floorDepth!=expectedResults[i].floorDepth
            || actual[i].thickness!=expectedResults[i].thickness || actual[i].sandDraws) return 1;
        uint32_t saved[256*8];memcpy(saved,out,sizeof(out));BedrockRandom before=rng;
        BedrockSurfaceColumnRandomResult savedResults[256];memcpy(savedResults,actual,sizeof(actual));
        builders[255]=BEDROCK_BUILDER_DEFAULT;contexts[255].facts=facts;contexts[255].globals[6]=99;
        if(applyBedrockSurfaceChunkWithFrozenModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,-32,16,
            blocks,8,noise,2,4,&rng,out,actual)!=BEDROCK_INVALID_ARGUMENT || memcmp(saved,out,sizeof(out))
            || memcmp(&before,&rng,sizeof(rng)) || memcmp(savedResults,actual,sizeof(actual))) return 1;
        contexts[255].globals[6]=0;builders[255]=BEDROCK_BUILDER_FROZEN_OCEAN;
        temperatures[255].baseTemperature=NAN;
        if(applyBedrockSurfaceChunkWithFrozenModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,-32,16,
            blocks,8,noise,2,4,&rng,out,actual)!=BEDROCK_INVALID_ARGUMENT || memcmp(saved,out,sizeof(out))
            || memcmp(&before,&rng,sizeof(rng)) || memcmp(savedResults,actual,sizeof(actual))) return 1;
        temperatures[255].baseTemperature=0;
        if(applyBedrockSurfaceChunkWithFrozenModel(MCBE_1_18_30,contexts,builders,&fixed,NULL,-32,16,
            blocks,8,noise,2,4,&rng,out,actual)!=BEDROCK_INVALID_ARGUMENT || memcmp(saved,out,sizeof(out))
            || memcmp(&before,&rng,sizeof(rng)) || memcmp(savedResults,actual,sizeof(actual))) return 1;
        builders[255]=BEDROCK_BUILDER_MESA_118;
        if(applyBedrockSurfaceChunkWithFrozenModel(MCBE_1_18_30,contexts,builders,&fixed,&frozen,-32,16,
            blocks,8,noise,2,4,&rng,out,actual)!=BEDROCK_UNSUPPORTED || memcmp(saved,out,sizeof(out))
            || memcmp(&before,&rng,sizeof(rng)) || memcmp(savedResults,actual,sizeof(actual))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fd8b8,0,0,0},{0x53fd9a8,5,0,1},
            {0x53fd928,3,0,0},{0x53fdf40,3,0,0},{0x53fdc08,3,0,0},{0x53fd998,3,0,0}};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=6;
        {
            BedrockBiomeTemperatureNoise fixed;
            if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&fixed)) return 1;
            const BedrockBiomeTemperatureParameters parameters={0,0};
            c.seaLevel=20;c.cold=1;
            for(size_t n=0;n<sizeof(frozenScaledSamples)/sizeof(*frozenScaledSamples);n++)
            {
                BedrockFrozenSurfaceNoise noise;
                if(initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,frozenScaledSamples[n].seed,&noise)) return 1;
                float first,second;
                memcpy(&first,&frozenScaledSamples[n].first,4);
                memcpy(&second,&frozenScaledSamples[n].second,4);
                uint32_t column[64],expected[64],out[64];for(int y=0;y<64;y++) column[y]=y%5;
                BedrockRandom rng,oracle;bedrockSetSeed(&rng,456);oracle=rng;
                BedrockSurfaceColumnRandomResult actualResult,expectedResult;
                if(applyBedrockSeededFrozenSurfaceColumnModel(MCBE_1_18_30,&c,column,64,10,first,second,0,
                    5,3,4,&oracle,expected,&expectedResult)
                    || applyBedrockSampledFrozenSurfaceColumnModel(MCBE_1_18_30,&noise,&fixed,&parameters,
                    frozenScaledSamples[n].x,frozenScaledSamples[n].z,&c,column,64,10,5,3,4,&rng,out,&actualResult)
                    || memcmp(expected,out,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))
                    || actualResult.floorDepth!=expectedResult.floorDepth
                    || actualResult.thickness!=expectedResult.thickness || actualResult.sandDraws!=expectedResult.sandDraws
                    || c.cold!=1) { fprintf(stderr,"Sampled frozen %zu\n",n);return 1; }
                BedrockRandom before=rng;BedrockSurfaceColumnRandomResult beforeResult=actualResult;
                if(applyBedrockSampledFrozenSurfaceColumnModel(MCBE_1_18_30,&noise,&fixed,&parameters,
                    30000001,0,&c,column,64,10,5,3,4,&rng,out,&actualResult)!=BEDROCK_INVALID_ARGUMENT
                    || memcmp(expected,out,sizeof(out)) || memcmp(&rng,&before,sizeof(rng))
                    || memcmp(&beforeResult,&actualResult,sizeof(actualResult))) return 1;
            }
            c.cold=0;
        }
        /* Empty default scan isolates outer-floor/prepass/default draw order.
         * NumPy fixtures include replacement/snow decisions and next MT words. */
        for(size_t n=0;n<sizeof(seededFrozenColumnFixtures)/sizeof(*seededFrozenColumnFixtures);n++)
        {
            uint32_t column[64],out[64];for(int y=0;y<64;y++) column[y]=y%5;
            c.seaLevel=seededFrozenColumnFixtures[n].sea;
            float first,second,temp;
            memcpy(&first,&seededFrozenColumnFixtures[n].first,4);
            memcpy(&second,&seededFrozenColumnFixtures[n].second,4);
            memcpy(&temp,&seededFrozenColumnFixtures[n].temp,4);
            BedrockRandom rng;bedrockSetSeed(&rng,seededFrozenColumnFixtures[n].seed);
            BedrockSurfaceColumnRandomResult result;
            if(applyBedrockSeededFrozenSurfaceColumnModel(MCBE_1_18_30,&c,column,64,10,first,second,temp,
                5,3,4,&rng,out,&result) || memcmp(out,seededFrozenColumnFixtures[n].blocks,sizeof(out))
                || result.floorDepth!=seededFrozenColumnFixtures[n].floor
                || result.thickness!=seededFrozenColumnFixtures[n].thickness || result.sandDraws)
            { fprintf(stderr,"Seeded frozen %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=seededFrozenColumnFixtures[n].next[i]) return 1;
            uint32_t saved[64];memcpy(saved,out,sizeof(out));BedrockRandom before=rng;
            BedrockSurfaceColumnRandomResult savedResult=result;
            if(applyBedrockSeededFrozenSurfaceColumnModel(MCBE_1_18_30,&c,column,64,10,NAN,second,temp,
                5,3,4,&rng,out,&result)!=BEDROCK_INVALID_ARGUMENT || memcmp(out,saved,sizeof(out))
                || memcmp(&rng,&before,sizeof(rng)) || memcmp(&result,&savedResult,sizeof(result))) return 1;
        }
        for(int stop=0;stop<2;stop++)
        {
            uint32_t column[8],expected[8],out[8];
            for(int y=0;y<8;y++) column[y]=expected[y]=2;
            if(stop) column[7]=expected[7]=5;
            BedrockRandom rng,oracle;bedrockSetSeed(&rng,123);oracle=rng;
            bedrockNextInt(&oracle,4);bedrockNextInt(&oracle,10);
            if(!stop) for(int y=7;y>=0;y--)
                if(y<=bedrockNextInt(&oracle,5)) expected[y]=5;
            if(applyBedrockFrozenSurfacePrepassModel(MCBE_1_18_30,&c,column,8,0,0,0,0,5,3,4,&rng,out)
                || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        }
        for(size_t n=0;n<sizeof(frozenColumnFixtures)/sizeof(*frozenColumnFixtures);n++)
        {
            uint32_t column[64],out[64];
            for(int y=0;y<64;y++) column[y]=y%5;
            column[5]=5;c.seaLevel=frozenColumnFixtures[n].sea;
            float first,second,temp;
            memcpy(&first,&frozenColumnFixtures[n].first,4);
            memcpy(&second,&frozenColumnFixtures[n].second,4);
            memcpy(&temp,&frozenColumnFixtures[n].temp,4);
            BedrockRandom rng;bedrockSetSeed(&rng,frozenColumnFixtures[n].seed);
            if(applyBedrockFrozenSurfacePrepassModel(MCBE_1_18_30,&c,column,64,10,first,second,temp,
                5,3,4,&rng,out) || memcmp(out,frozenColumnFixtures[n].blocks,sizeof(out)))
            { fprintf(stderr,"Frozen prepass %zu\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&rng)!=frozenColumnFixtures[n].next[i])
            { fprintf(stderr,"Frozen prepass stream %zu\n",n);return 1; }
            bedrockSetSeed(&rng,frozenColumnFixtures[n].seed);
            if(applyBedrockFrozenSurfacePrepassModel(MCBE_1_18_30,&c,column,64,10,first,second,temp,
                5,3,4,&rng,column) || memcmp(column,out,sizeof(out))) return 1;
            uint32_t saved[64];memcpy(saved,out,sizeof(saved));BedrockRandom before=rng;
            column[0]=6;
            if(applyBedrockFrozenSurfacePrepassModel(MCBE_1_18_30,&c,column,64,10,first,second,temp,
                5,3,4,&rng,out)!=BEDROCK_INVALID_ARGUMENT || memcmp(&before,&rng,sizeof(rng))
                || memcmp(saved,out,sizeof(out))) return 1;
            column[0]=0;
            if(applyBedrockFrozenSurfacePrepassModel(MCBE_1_18_30,&c,column,64,10,NAN,second,temp,
                5,3,4,&rng,out)!=BEDROCK_INVALID_ARGUMENT || memcmp(&before,&rng,sizeof(rng))
                || memcmp(saved,out,sizeof(out))) return 1;
        }
    }
    {
        BedrockFrozenSurfaceNoise noise;
        for(size_t n=0;n<sizeof(frozenNoiseStates)/sizeof(*frozenNoiseStates);n++)
        {
            if(initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,frozenNoiseStates[n].seed,&noise)) return 1;
            uint64_t hash=UINT64_C(14695981039346656037);
            for(int r=0;r<5;r++)
            {
                for(int a=0;a<3;a++)
                {
                    uint32_t value;memcpy(&value,&noise.offsets[r][a],4);
                    hash=(hash^value)*UINT64_C(1099511628211);
                }
                for(int i=0;i<512;i++) hash=(hash^noise.permutation[r][i])*UINT64_C(1099511628211);
            }
            if(hash!=frozenNoiseStates[n].hash) { fprintf(stderr,"Frozen state %zu\n",n);return 1; }
        }
        for(size_t n=0;n<sizeof(frozenNoiseSamples)/sizeof(*frozenNoiseSamples);n++)
        {
            float x,z,value;uint32_t bits;
            memcpy(&x,&frozenNoiseSamples[n].x,4);memcpy(&z,&frozenNoiseSamples[n].z,4);
            if(initBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,frozenNoiseSamples[n].seed,&noise)
                || sampleBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,&noise,
                    frozenNoiseSamples[n].group,x,z,&value)) return 1;
            memcpy(&bits,&value,4);
            if(bits!=frozenNoiseSamples[n].value) { fprintf(stderr,"Frozen sample %zu\n",n);return 1; }
        }
        float untouched=123;
        BedrockFrozenSurfaceNoise saved=noise;
        if(sampleBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,&noise,2,0,0,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || untouched!=123
            || sampleBedrockFrozenSurfaceNoiseModel(MCBE_1_18_30,&noise,0,NAN,0,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || untouched!=123
            || initBedrockFrozenSurfaceNoiseModel(-1,42,&noise)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&saved,&noise,sizeof(noise))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[5]={{0x53fd8b8,0,0,0},{0x53fd928,3,0,0},
            {0x53fd9a8,5,0,1},{0x53fdd10,9,0,0},{456,3,0,0}};
        static BedrockSurfaceColumnContext contexts[256];int builders[256];float noise[256]={0};
        uint32_t blocks[2048],out[2048],expected[2048];
        BedrockSurfaceColumnRandomResult results[256],savedResults[256];
        BedrockBiomeTemperatureNoise fixed;
        if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&fixed)) return 1;
        BedrockRandom rng,oracle;bedrockSetSeed(&rng,124);oracle=rng;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
        {
            int i=z*16+x,offset=(x*16+z)*8;
            contexts[i].facts=facts;contexts[i].stateCount=5;contexts[i].steepOverride=UINT32_MAX;
            contexts[i].seaLevel=7;contexts[i].startY=contexts[i].lowerScanBound=0;
            contexts[i].globals[0]=0;contexts[i].globals[1]=2;contexts[i].globals[2]=3;
            for(int j=3;j<7;j++) contexts[i].globals[j]=1;
            for(int j=0;j<4;j++) contexts[i].materials.states[j]=1;
            contexts[i].materials.states[4]=2;builders[i]=i%3?BEDROCK_BUILDER_SWAMP:BEDROCK_BUILDER_DEFAULT;
            for(int y=0;y<8;y++) blocks[offset+y]=expected[offset+y]=y==6?0:1;
            int floor=2+(bedrockNextUInt(&oracle)&3);bedrockNextFloat(&oracle);
            for(int y=0;y<floor;y++) expected[offset+y]=4;
            if(builders[i]==BEDROCK_BUILDER_SWAMP)
            {
                float swamp;
                if(sampleBedrockSwampSurfaceNoiseModel(MCBE_1_18_30,&fixed,-32+x,16+z,&swamp)) return 1;
                if(swamp>0) { expected[offset+6]=2;if(swamp<.12f) expected[offset+7]=3; }
            }
        }
        if(applyBedrockSurfaceChunkModel(MCBE_1_18_30,contexts,builders,&fixed,-32,16,blocks,8,noise,4,3,
            &rng,out,results) || memcmp(out,expected,sizeof(out)) || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        memcpy(savedResults,results,sizeof(results));BedrockRandom saved=rng;
        contexts[255].globals[1]=99;
        if(applyBedrockSurfaceChunkModel(MCBE_1_18_30,contexts,builders,&fixed,-32,16,blocks,8,noise,4,3,
            &rng,out,results)!=BEDROCK_INVALID_ARGUMENT || memcmp(out,expected,sizeof(out))
            || memcmp(&rng,&saved,sizeof(rng)) || memcmp(results,savedResults,sizeof(results))) return 1;
        contexts[255].globals[1]=2;builders[255]=BEDROCK_BUILDER_MESA_118;
        if(applyBedrockSurfaceChunkModel(MCBE_1_18_30,contexts,builders,&fixed,-32,16,blocks,8,noise,4,3,
            &rng,out,results)!=BEDROCK_UNSUPPORTED || memcmp(out,expected,sizeof(out))
            || memcmp(&rng,&saved,sizeof(rng)) || memcmp(results,savedResults,sizeof(results))) return 1;
    }
    {
        BedrockSurfaceBlockFacts facts[5]={{0x53fd8b8,0,0,0},{0x53fd928,3,0,0},
            {0x53fd9a8,5,0,1},{123,7,0,0},{456,3,0,0}};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=5;c.steepOverride=UINT32_MAX;
        c.globals[0]=0;c.globals[1]=2;c.globals[2]=3;c.globals[3]=c.globals[4]=c.globals[5]=c.globals[6]=1;
        c.materials.states[0]=c.materials.states[1]=c.materials.states[2]=c.materials.states[3]=1;
        c.materials.states[4]=2;c.startY=0;c.lowerScanBound=0;
        BedrockBiomeTemperatureNoise fixedNoise;
        if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&fixedNoise)) return 1;
        const int points[][2]={{0,0},{1,-1},{-19,7},{30000000,-30000000},{16777217,-16777217},{-5,-8}};
        const uint32_t expectedBits[]={0,0xbed58e6e,0xbec6b38a,0x3ed77363,0x3ed77363,0x3f2c8e4f};
        for(size_t i=0;i<6;i++)
        {
            float value;
            if(sampleBedrockSwampSurfaceNoiseModel(MCBE_1_18_30,&fixedNoise,points[i][0],points[i][1],&value)
                || bits(value)!=expectedBits[i]) return 1;
            uint32_t column[]={1,1,1,1,1,1,0,1},expected[]={1,1,1,1,1,1,0,1},out[8];
            BedrockRandom rng,oracle;bedrockSetSeed(&rng,123);oracle=rng;
            int floor=2+(bedrockNextUInt(&oracle)&3);bedrockNextFloat(&oracle);
            for(int j=0;j<floor;j++) expected[j]=4;
            if(value>0) expected[6]=2; /* All positive fixtures exceed .12. */
            c.seaLevel=7;BedrockSurfaceColumnRandomResult result;
            if(applyBedrockSampledSwampSurfaceColumnModel(MCBE_1_18_30,&fixedNoise,points[i][0],points[i][1],
                &c,column,8,0,4,3,&rng,out,&result) || memcmp(out,expected,sizeof(out))
                || memcmp(&rng,&oracle,sizeof(rng))) return 1;
        }
        float untouched=99;
        if(sampleBedrockSwampSurfaceNoiseModel(MCBE_1_18_30,&fixedNoise,30000001,0,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || untouched!=99) return 1;
        for(int low=0;low<2;low++)
        {
            uint32_t column[8],out[8],expected[8];for(int i=0;i<8;i++) column[i]=expected[i]=1;
            int hit=low?1:6;column[hit]=expected[hit]=0;c.seaLevel=hit+1;
            BedrockRandom stream,oracle;bedrockSetSeed(&stream,123);oracle=stream;
            int floor=2+(bedrockNextUInt(&oracle)&3);bedrockNextFloat(&oracle);
            for(int i=0;i<floor;i++) expected[i]=4;
            if(!low) { expected[6]=2;expected[7]=3; }
            BedrockSurfaceColumnRandomResult result;
            if(applyBedrockSeededSwampSurfaceColumnModel(MCBE_1_18_30,&c,column,8,0,.1f,4,3,&stream,out,&result)
                || memcmp(out,expected,sizeof(out)) || memcmp(&stream,&oracle,sizeof(stream))
                || result.floorDepth!=floor || result.thickness!=3 || result.sandDraws) return 1;
            uint32_t saved[8];memcpy(saved,out,sizeof(out));BedrockRandom before=stream;
            BedrockSurfaceColumnRandomResult savedResult=result;
            if(applyBedrockSeededSwampSurfaceColumnModel(MCBE_1_18_30,&c,column,8,0,NAN,4,3,&stream,out,&result)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(out,saved,sizeof(out)) || memcmp(&before,&stream,sizeof(stream))
                || memcmp(&result,&savedResult,sizeof(result))) return 1;
        }
    }
    {
        BedrockSurfaceBlockFacts facts[]={{0x53fd8b8,0,0,0},{0x53fd928,3,0,0},
            {0x53fd9a8,5,0,1},{123,7,0,0},{0x53fd9a8,0,0,1}};
        BedrockSurfaceColumnContext context={0};context.facts=facts;context.stateCount=5;
        context.globals[1]=2;context.seaLevel=4;
        uint32_t input[]={1,1,1,0,1,1},out[6],expected[]={1,1,1,2,3,1};
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,.1f,3,out)
            || memcmp(out,expected,sizeof(out))) return 1;
        expected[4]=1;
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,.12f,3,out)
            || memcmp(out,expected,sizeof(out))) return 1;
        const float inactive[]={0,-0.0f,-1};
        for(size_t n=0;n<3;n++)
            if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,inactive[n],3,out)
                || memcmp(out,input,sizeof(out))) return 1;
        /* A top air entry stops the native scan before lower sea-1 air. */
        input[5]=0;
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,.1f,3,out)
            || memcmp(out,input,sizeof(out))) return 1;
        input[5]=1;input[3]=4; /* Native water type check even with kind0. */
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,.1f,3,out)
            || memcmp(out,input,sizeof(out))) return 1;
        input[3]=0;context.seaLevel=6;input[5]=0;
        memset(out,0x55,sizeof(out));uint32_t saved[6];memcpy(saved,out,sizeof(out));
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,.1f,3,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,saved,sizeof(out))) return 1;
        context.seaLevel=4;input[5]=99;
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,0,3,out)!=BEDROCK_INVALID_ARGUMENT
            || applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,input,6,NAN,3,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,saved,sizeof(out))) return 1;
        input[5]=1;memcpy(out,input,sizeof(out));expected[4]=3;
        if(applyBedrockSwampSurfacePrepassModel(MCBE_1_18_30,&context,out,6,.1f,3,out)
            || memcmp(out,expected,sizeof(out))) return 1;
    }
    {
        const char *names[]={"plains","minecraft:swampland","swampland_mutated",
            "frozen_ocean","deep_frozen_ocean","mesa_bryce","basalt_deltas",
            "the_end","legacy_frozen_ocean","hell","crimson_forest"};
        const uint32_t masks[]={1,3,3,5,5,65,16,32,0,1,1};
        for(size_t i=0;i<sizeof(names)/sizeof(*names);i++)
        {
            uint32_t actual;
            if(getBedrockSurfaceAssetComponentsModel(MCBE_1_18_30,names[i],&actual) || actual!=masks[i]) return 1;
        }
        uint32_t saved=123;
        if(getBedrockSurfaceAssetComponentsModel(MCBE_1_18_30,"unknown_biome",&saved)!=BEDROCK_UNSUPPORTED
            || getBedrockSurfaceAssetComponentsModel(MCBE_1_18_30,"minecraft:",&saved)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockSurfaceAssetComponentsModel(-1,"plains",&saved)!=BEDROCK_INVALID_ARGUMENT
            || saved!=123) return 1;
    }
    {
        const uint32_t masks[]={0,1,2,3,5,8,16,32,65,127};
        const int kinds[]={0,1,0,2,3,4,5,6,8,2};
        for(size_t k=0;k<sizeof(masks)/sizeof(*masks);k++)
        {
            BedrockSurfaceBuilderSelection result;
            if(resolveBedrockSurfaceBuilderModel(MCBE_1_18_30,masks[k],1,&result)
                || result.builder!=(uint64_t)kinds[k]) return 1;
            if(masks[k]==127 && (result.priority!=2 || result.selectedIndex!=1 || result.conflictingTies!=2)) return 1;
        }
        BedrockSurfaceBuilderSelection result,saved;
        if(resolveBedrockSurfaceBuilderModel(MCBE_1_18_30,65,0,&result)
            || result.builder!=BEDROCK_BUILDER_MESA_PRE_118) return 1;
        saved=result;
        if(resolveBedrockSurfaceBuilderModel(MCBE_1_18_30,128,0,&result)!=BEDROCK_INVALID_ARGUMENT
            || resolveBedrockSurfaceBuilderModel(MCBE_1_18_30,65,2,&result)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&result,&saved,sizeof(result))) return 1;
        BedrockHeightVersionModel version={1,18,30,1,0,0,0};int modern;
        if(getBedrockMesaBuilderVersionModel(MCBE_1_18_30,&version,&modern) || modern!=1) return 1;
        version.patch=0;version.hasPrerelease=1;
        if(getBedrockMesaBuilderVersionModel(MCBE_1_18_30,&version,&modern) || modern) return 1;
        memset(&version,0,sizeof(version));
        if(getBedrockMesaBuilderVersionModel(MCBE_1_18_30,&version,&modern) || modern) return 1;
        version.nativeFlag69=1;
        if(getBedrockMesaBuilderVersionModel(MCBE_1_18_30,&version,&modern) || modern!=1) return 1;
        version.nativeFlag70=1;
        if(getBedrockMesaBuilderVersionModel(MCBE_1_18_30,&version,&modern) || modern) return 1;
    }
    {
        BedrockSurfaceBuilderCandidate candidates[]={{11,0},{12,1},{13,2},{14,2},{13,2},{15,UINT32_MAX}};
        BedrockSurfaceBuilderSelection result;
        if(selectBedrockSurfaceBuilderModel(MCBE_1_18_30,candidates,5,&result)
            || result.builder!=13 || result.priority!=2 || result.selectedIndex!=2 || result.conflictingTies!=1) return 1;
        if(selectBedrockSurfaceBuilderModel(MCBE_1_18_30,candidates,6,&result)
            || result.builder!=15 || result.priority!=UINT32_MAX || result.selectedIndex!=5 || result.conflictingTies) return 1;
        candidates[2].builder=0;
        if(selectBedrockSurfaceBuilderModel(MCBE_1_18_30,candidates,5,&result)
            || result.builder || result.selectedIndex!=2 || result.conflictingTies) return 1;
        if(selectBedrockSurfaceBuilderModel(MCBE_1_18_30,NULL,0,&result)
            || result.builder || result.priority || result.selectedIndex!=SIZE_MAX || result.conflictingTies) return 1;
        BedrockSurfaceBuilderSelection saved=result;
        if(selectBedrockSurfaceBuilderModel(-1,candidates,6,&result)!=BEDROCK_INVALID_ARGUMENT
            || selectBedrockSurfaceBuilderModel(MCBE_1_18_30,NULL,1,&result)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&result,&saved,sizeof(result))) return 1;
    }
    {
        const char *names[]={"plains","minecraft:plains","frozen_ocean","deep_frozen_ocean",
            "frozen_peaks","frozen_river","legacy_frozen_ocean"};
        const float values[]={.8f,.8f,0,0,-.7f,0,0};
        for(size_t i=0;i<sizeof(names)/sizeof(*names);i++)
        {
            float value=99;
            if(getBedrockBiomeBaseTemperatureModel(MCBE_1_18_30,names[i],&value)
                || bits(value)!=bits(values[i])) return 1;
        }
        float value=99;
        if(getBedrockBiomeBaseTemperatureModel(MCBE_1_18_30,"unknown_biome",&value)!=BEDROCK_UNSUPPORTED
            || getBedrockBiomeBaseTemperatureModel(-1,"plains",&value)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockBiomeBaseTemperatureModel(MCBE_1_18_30,"minecraft:",&value)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockBiomeBaseTemperatureModel(MCBE_1_18_30,NULL,&value)!=BEDROCK_INVALID_ARGUMENT
            || value!=99) return 1;
    }
    {
        BedrockBiomeTemperatureNoise noise,saved;
        if(initBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&noise)) return 1;
        {
            const int origins[]={-64,0,1000};
            const int16_t minima[]={-64,0,-32768,32767};
            for(size_t o=0;o<3;o++) for(size_t m=0;m<4;m++)
            {
                BedrockSurfaceColumnContext context={0};context.startY=319;context.cold=9;
                BedrockSurfaceColumnContext expected=context;
                int sea=(63-(int)minima[m]+32768)%65536;
                if(sea<0) sea+=65536;
                sea-=32768;
                BedrockSurfaceTemperatureResult sampled;
                if(sampleBedrockVanillaBiomeTemperatureModel(MCBE_1_18_30,&noise,"plains",
                    -19,origins[o]-minima[m],7,(int16_t)sea,&sampled)) return 1;
                expected.cold=sampled.cold;expected.seaLevel=sea;
                if(configureBedrockSurfaceColumnTemperatureModel(MCBE_1_18_30,&noise,"plains",
                    -19,7,origins[o],minima[m],63,&context) || memcmp(&expected,&context,sizeof(context))) return 1;
                expected=context;
                if(configureBedrockSurfaceColumnTemperatureModel(MCBE_1_18_30,&noise,"unknown_biome",
                    -19,7,origins[o],minima[m],63,&context)!=BEDROCK_UNSUPPORTED
                    || memcmp(&expected,&context,sizeof(context))) return 1;
            }
        }
        {
            const char *names[]={"plains","minecraft:frozen_ocean","deep_frozen_ocean",
                "frozen_peaks","frozen_river","legacy_frozen_ocean"};
            const float bases[]={.8f,0,0,-.7f,0,0};
            const int modifiers[]={0,1,1,0,0,0};
            const int coords[][3]={{0,63,0},{0,65,0},{-100,80,71},
                {30000000,320,-30000000},{16777217,64,-16777217}};
            for(size_t n=0;n<sizeof(names)/sizeof(*names);n++)
            {
                BedrockBiomeTemperatureParameters params;
                if(getBedrockBiomeTemperatureParametersModel(MCBE_1_18_30,names[n],&params)
                    || bits(params.baseTemperature)!=bits(bases[n]) || params.useFrozenModifier!=modifiers[n]) return 1;
                for(size_t c=0;c<sizeof(coords)/sizeof(*coords);c++)
                {
                    BedrockBiomeTemperatureInput input={bases[n],modifiers[n],coords[c][0],coords[c][1],coords[c][2],63};
                    BedrockSurfaceTemperatureResult expected,actual;
                    if(sampleBedrockBiomeTemperatureModel(MCBE_1_18_30,&noise,&input,&expected)
                        || sampleBedrockVanillaBiomeTemperatureModel(MCBE_1_18_30,&noise,names[n],
                            input.positionX,input.positionY,input.positionZ,63,&actual)
                        || bits(expected.temperature)!=bits(actual.temperature) || expected.cold!=actual.cold) return 1;
                }
            }
            BedrockSurfaceTemperatureResult out={99,7},original=out;
            if(sampleBedrockVanillaBiomeTemperatureModel(MCBE_1_18_30,&noise,"unknown_biome",0,0,0,63,&out)!=BEDROCK_UNSUPPORTED
                || sampleBedrockVanillaBiomeTemperatureModel(MCBE_1_18_30,&noise,"plains",30000001,0,0,63,&out)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&original,&out,sizeof(out))) return 1;
        }
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int i=0;i<5;i++)
        {
            for(int axis=0;axis<3;axis++) hash=(hash^bits(noise.offsets[i][axis]))*UINT64_C(1099511628211);
            for(int j=0;j<512;j++) hash=(hash^noise.permutation[i][j])*UINT64_C(1099511628211);
        }
        if(hash!=temperatureNoiseStateHash) { fputs("temperature noise state differs\n",stderr);return 1; }
        saved=noise;
        for(size_t k=0;k<sizeof(biomeTemperatureFixtures)/sizeof(*biomeTemperatureFixtures);k++)
        {
            BedrockBiomeTemperatureInput input={0};
            memcpy(&input.baseTemperature,&biomeTemperatureFixtures[k].base,4);
            input.useFrozenModifier=biomeTemperatureFixtures[k].modifier;
            input.positionX=biomeTemperatureFixtures[k].x;input.positionY=biomeTemperatureFixtures[k].y;
            input.positionZ=biomeTemperatureFixtures[k].z;input.seaLevel=(int16_t)biomeTemperatureFixtures[k].sea;
            BedrockSurfaceTemperatureResult result;
            if(sampleBedrockBiomeTemperatureModel(MCBE_1_18_30,&noise,&input,&result)
                || bits(result.temperature)!=biomeTemperatureFixtures[k].value
                || result.cold!=biomeTemperatureFixtures[k].cold)
            { fprintf(stderr,"biome temperature fixture %zu differs\n",k);return 1; }
            BedrockSurfaceTemperatureResult original=result;
            input.positionX=30000001;
            if(sampleBedrockBiomeTemperatureModel(MCBE_1_18_30,&noise,&input,&result)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&original,&result,sizeof(result))) return 1;
        }
        if(memcmp(&saved,&noise,sizeof(noise))) return 1;
        for(size_t k=0;k<sizeof(temperatureSimplexFixtures)/sizeof(*temperatureSimplexFixtures);k++)
        {
            float x,z,value;
            memcpy(&x,&temperatureSimplexFixtures[k].x,4);
            memcpy(&z,&temperatureSimplexFixtures[k].z,4);
            if(sampleBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&noise,
                temperatureSimplexFixtures[k].group,x,z,&value)
                || bits(value)!=temperatureSimplexFixtures[k].value)
            { fprintf(stderr,"temperature simplex fixture %zu differs\n",k);return 1; }
        }
        float untouched=123;
        if(sampleBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&noise,0,NAN,0,&untouched)
            !=BEDROCK_INVALID_ARGUMENT || untouched!=123
            || sampleBedrockBiomeTemperatureNoiseModel(MCBE_1_18_30,&noise,3,0,0,&untouched)
            !=BEDROCK_INVALID_ARGUMENT || untouched!=123) return 1;
        if(initBedrockBiomeTemperatureNoiseModel(-1,&noise)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
    }
    for(size_t i=0;i<sizeof(surfaceTemperatureFixtures)/sizeof(*surfaceTemperatureFixtures);i++)
    {
        const SurfaceTemperatureFixture *f=surfaceTemperatureFixtures+i;
        BedrockSurfaceTemperatureInput input={0};
        memcpy(&input.baseTemperature,&f->base,4);memcpy(input.frozenNoise,&f->a,12);
        memcpy(&input.altitudeNoise,&f->alt,4);input.useFrozenModifier=f->modifier;
        input.positionY=f->y;input.seaLevel=(int16_t)f->sea;
        BedrockSurfaceTemperatureResult result;
        if(getBedrockSurfaceTemperatureModel(MCBE_1_18_30,&input,&result)) return 1;
        uint32_t actual;memcpy(&actual,&result.temperature,4);
        if(actual!=f->temperature || result.cold!=f->cold)
        { fprintf(stderr,"surface temperature fixture %zu differs\n",i);return 1; }
        BedrockSurfaceTemperatureResult saved=result;
        input.altitudeNoise=NAN;
        if(getBedrockSurfaceTemperatureModel(MCBE_1_18_30,&input,&result)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&result,&saved,sizeof(result))) return 1;
    }
    {
        const int16_t origins[]={-32768,-64,0,63,32767};
        for(size_t o=0;o<sizeof(origins)/sizeof(*origins);o++) for(int h=-32768;h<=32767;h+=4095)
        {
            int wrapped=h-8;while(wrapped< -32768) wrapped+=65536;
            int bound=999;
            if(getBedrockSurfaceLowerBoundModel(MCBE_1_18_30,1,(int16_t)h,origins[o],&bound)
                || bound!=wrapped-origins[o]) return 1;
            if(getBedrockSurfaceLowerBoundModel(MCBE_1_18_30,0,(int16_t)h,origins[o],&bound) || bound) return 1;
        }
        int bound=777;
        if(getBedrockSurfaceLowerBoundModel(MCBE_1_18_30,2,0,0,&bound)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockSurfaceLowerBoundModel(-1,0,0,0,&bound)!=BEDROCK_INVALID_ARGUMENT || bound!=777) return 1;
    }
    {
        static uint32_t blocks[256*320];uint16_t map[256],saved[256];
        for(size_t i=0;i<256*320;i++) blocks[i]=42;
        for(int x=0;x<16;x++) for(int z=0;z<16;z++)
            blocks[(x*16+z)*320+(x+z*16)]=7;
        if(buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,blocks,320,-64,42,map)) return 1;
        for(int i=0;i<256;i++) if(map[i]!=(uint16_t)(i<64?0:i-63)) return 1;
        memcpy(saved,map,sizeof(map));blocks[256*320-1]=UINT32_MAX;
        if(buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,blocks,320,-64,42,map)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(map,saved,sizeof(map))) return 1;
        for(size_t i=0;i<256*320;i++) blocks[i]=42;
        if(buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,blocks,320,-64,42,map)) return 1;
        for(int i=0;i<256;i++) if(map[i]) return 1;
        for(size_t i=0;i<256*16;i++) blocks[i]=7;
        if(buildBedrockSurfaceHeightMapModel(MCBE_1_18_30,blocks,16,32760,42,map)) return 1;
        for(int i=0;i<256;i++) if(map[i]!=32767) return 1;
    }
    {
        uint16_t map[256];
        for(unsigned i=0;i<256;i++) map[i]=(uint16_t)(i*257);
        const int16_t origins[]={-32768,-64,0,63,32767};
        for(size_t o=0;o<sizeof(origins)/sizeof(*origins);o++) for(int z=0;z<16;z++) for(int x=0;x<16;x++)
        {
            /* Independent signed-modulo arithmetic; negative/border coordinates
             * must address the same local entry as x/z.
             */
            int cap=(int)map[z*16+x]-origins[o];
            while(cap>32767) cap-=65536;
            while(cap< -32768) cap+=65536;
            int expected=cap<319?cap:319,start=999;
            if(getBedrockSurfaceScanStartModel(MCBE_1_18_30,320,map,256,origins[o],x-30000000,z+29999984,&start)
                || start!=expected) return 1;
        }
        int start=999;
        if(getBedrockSurfaceScanStartModel(MCBE_1_18_30,320,NULL,0,-64,0,0,&start) || start!=319) return 1;
        if(getBedrockSurfaceScanStartModel(MCBE_1_18_30,320,map,1,0,15,15,&start)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockSurfaceScanStartModel(MCBE_1_18_30,0,map,256,0,0,0,&start)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockSurfaceScanStartModel(MCBE_1_18_30,320,NULL,1,0,0,0,&start)!=BEDROCK_INVALID_ARGUMENT
            || start!=319) return 1;
    }
    {
        struct HeightCase {
            BedrockHeightVersionModel initial;int initialTemplate,prid,storedTemplate;
            const char *stored;int modern;
        } cases[]={
            {{0},0,0,-1,NULL,1},{{1,17,40,1,0,0,0},0,0,-1,NULL,0},
            {{0,0,0,1,1,0,0},0,0,-1,"1.17.40",1},
            {{1,17,40,1,0,1,0},0,0,-1,"1.18.30",1},
            {{1,18,30,1,0,0,0},0,1,-1,NULL,0},
            {{1,17,40,1,0,0,0},1,0,-1,NULL,1},
            {{1,18,30,1,0,0,0},1,1,0,NULL,1},
            {{1,18,30,1,0,0,0},0,1,1,NULL,0},
            {{1,17,40,1,0,0,0},0,0,-1,"1.18.0-pre",1},
            {{1,17,40,1,0,0,0},0,0,-1,"malformed",1},
            {{1,18,30,1,0,0,0},0,0,-1,"1.17.40",0},
            {{1,18,30,1,0,1,0},0,0,-1,NULL,0}};
        for(size_t i=0;i<sizeof(cases)/sizeof(*cases);i++) for(int mode=0;mode<4;mode++)
        {
            struct HeightCase *c=cases+i;
            BedrockOverworldHeightSettingsModel settings={c->initial,mode,c->initialTemplate,c->prid,c->storedTemplate,c->stored,NULL};
            BedrockOverworldHeightsModel result;
            int minimum=(mode==1 || mode==2) && c->modern?-64:0;
            int maximum=mode==0?128:minimum<0?320:256;
            if(resolveBedrockOverworldHeightsModel(MCBE_1_18_30,&settings,&result)
                || result.minimumY!=minimum || result.maximumY!=maximum || result.seaLevel!=(mode==2?5:63))
            { fprintf(stderr,"height settings case %zu mode%d differs\n",i,mode);return 1; }
            const int16_t configured[]={-32,192};settings.configuredBounds=configured;
            if(resolveBedrockOverworldHeightsModel(MCBE_1_18_30,&settings,&result)
                || result.minimumY!=-32 || result.maximumY!=192 || result.seaLevel!=(mode==2?5:63)) return 1;
            BedrockOverworldHeightsModel saved=result;
            settings.storedTemplate=2;
            if(resolveBedrockOverworldHeightsModel(MCBE_1_18_30,&settings,&result)!=BEDROCK_INVALID_ARGUMENT
                || resolveBedrockOverworldHeightsModel(MCBE_1_18_30,NULL,&result)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&result,&saved,sizeof(saved))) return 1;
        }
    }
    for(size_t i=0;i<sizeof(versionParseFixtures)/sizeof(*versionParseFixtures);i++)
    {
        const VersionParseFixture *f=versionParseFixtures+i;
        BedrockHeightVersionModel parsed;int status=-1;
        if(parseBedrockBaseGameVersionModel(MCBE_1_18_30,f->text,&parsed,&status)
            || status!=f->status || parsed.major!=f->version.major || parsed.minor!=f->version.minor
            || parsed.patch!=f->version.patch || parsed.nativeFlag68!=f->version.nativeFlag68
            || parsed.nativeFlag69!=f->version.nativeFlag69 || parsed.nativeFlag70 || parsed.hasPrerelease)
        { fprintf(stderr,"version parse fixture %zu differs\n",i);return 1; }
        BedrockHeightVersionModel saved=parsed;int savedStatus=status;
        if(parseBedrockBaseGameVersionModel(-1,f->text,&parsed,&status)!=BEDROCK_INVALID_ARGUMENT
            || parseBedrockBaseGameVersionModel(MCBE_1_18_30,NULL,&parsed,&status)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&parsed,&saved,sizeof(saved)) || status!=savedStatus) return 1;
    }
    {
        const BedrockHeightVersionModel versions[]={
            {1,17,40,1,0,0,0},{1,18,0,1,0,0,0},{1,18,0,1,0,0,1},
            {1,18,1,1,0,0,1},{1,18,30,1,0,0,0},{0,65535,65535,1,0,0,0},
            {2,0,0,1,0,0,1},{0,0,0,0,0,0,0},{0,0,0,1,1,0,0},
            {1,18,30,1,0,1,0},{0,0,0,0,1,1,0},{1,18,0,255,0,0,255}};
        const int expected[]={0,1,0,1,1,0,1,1,1,0,0,0};
        for(size_t i=0;i<sizeof(versions)/sizeof(*versions);i++)
        {
            int modern=777;
            if(getBedrockModernHeightPredicateModel(MCBE_1_18_30,versions+i,&modern)
                || modern!=expected[i]) return 1;
        }
        int untouched=777;
        if(getBedrockModernHeightPredicateModel(-1,versions,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockModernHeightPredicateModel(MCBE_1_18_30,NULL,&untouched)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockModernHeightPredicateModel(MCBE_1_18_30,versions,NULL)!=BEDROCK_INVALID_ARGUMENT
            || untouched!=777) return 1;
    }
    if(testVolumeTransfer()) { fputs("dimension volume transfer differs\n",stderr);return 1; }
    {
        const int16_t expected[4][2][3]={
            {{0,128,63},{0,128,63}},{{0,256,63},{-64,320,63}},
            {{0,256,5},{-64,320,5}},{{0,256,63},{0,256,63}}};
        for(int mode=0;mode<4;mode++) for(int modern=0;modern<2;modern++)
        {
            BedrockOverworldHeightsModel heights;
            if(selectBedrockOverworldHeightsModel(MCBE_1_18_30,mode,modern,NULL,&heights)
                || heights.minimumY!=expected[mode][modern][0]
                || heights.maximumY!=expected[mode][modern][1]
                || heights.seaLevel!=expected[mode][modern][2]) return 1;
            const int16_t configured[]={-32,192};
            if(selectBedrockOverworldHeightsModel(MCBE_1_18_30,mode,modern,configured,&heights)
                || heights.minimumY!=-32 || heights.maximumY!=192
                || heights.seaLevel!=expected[mode][modern][2]) return 1;
            BedrockOverworldHeightsModel saved=heights;
            const int16_t reversed[]={192,-32};
            if(selectBedrockOverworldHeightsModel(-1,mode,modern,NULL,&heights)!=BEDROCK_INVALID_ARGUMENT
                || selectBedrockOverworldHeightsModel(MCBE_1_18_30,-1,modern,NULL,&heights)!=BEDROCK_INVALID_ARGUMENT
                || selectBedrockOverworldHeightsModel(MCBE_1_18_30,mode,2,NULL,&heights)!=BEDROCK_INVALID_ARGUMENT
                || selectBedrockOverworldHeightsModel(MCBE_1_18_30,mode,modern,reversed,&heights)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&heights,&saved,sizeof(saved))) return 1;
        }
    }

    if(testSubchunkPalette()) return 1;
    if(testTerrainVolume()) { fputs("terrain volume binding differs\n",stderr);return 1; }
    if(testSteepSurface()) { fputs("steep surface selection differs\n",stderr);return 1; }
    if(testMixedOverworldPainting()) { fputs("mixed Overworld painting differs\n",stderr);return 1; }
    if(testTerrainSurfaceFacts()) { fputs("terrain surface facts differ\n",stderr);return 1; }
    if(testSurfaceChunk()) return 1;
    {
        BedrockSurfaceParameters p;
        if(getBedrockSurfaceParametersModel(MCBE_1_18_30,"minecraft:plains",&p)
            || p.seaFloorDepth!=7 || strcmp(p.biome,"plains")) return 1;
        const char *expected[]={"minecraft:grass","minecraft:dirt","minecraft:gravel",
            "minecraft:stone","minecraft:water"};
        for(int i=0;i<5;i++) if(strcmp(p.materials[i].name,expected[i])
            || strcmp(p.materials[i].statesJson,"{}")) return 1;
        BedrockSurfaceNamedState states[]={
            {{"minecraft:stone","{}"},17},{{"minecraft:grass","{}"},0},
            {{"minecraft:water","{}"},23},{{"minecraft:dirt","{}"},5},
            {{"minecraft:gravel","{}"},9},{{"minecraft:sand","{}"},11},
            {{"minecraft:grass","{\"snowy\":true}"},99},{{"minecraft:grass","{}"},0}};
        BedrockSurfaceMaterials materials;
        const uint32_t mapped[]={0,5,9,17,23};
        if(bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&p,states,8,&materials)
            || materials.depth!=7 || memcmp(materials.states,mapped,sizeof(mapped))) return 1;
        BedrockSurfaceMaterials savedMaterials=materials;
        states[7].state=1;
        if(bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&p,states,8,&materials)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&materials,&savedMaterials,sizeof(materials))) return 1;
        states[7].state=0;
        if(bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&p,states,4,&materials)!=BEDROCK_UNSUPPORTED
            || memcmp(&materials,&savedMaterials,sizeof(materials))) return 1;
        if(getBedrockSurfaceParametersModel(MCBE_1_18_30,"beach",&p)
            || strcmp(p.materials[0].name,"minecraft:sand")
            || strcmp(p.materials[1].name,"minecraft:sand")) return 1;
        if(bindBedrockSurfaceMaterialsModel(MCBE_1_18_30,&p,states,8,&materials)
            || materials.states[0]!=11 || materials.states[1]!=11 || materials.states[2]!=9
            || materials.states[3]!=17 || materials.states[4]!=23) return 1;
        BedrockSurfaceParameters saved=p;
        if(getBedrockSurfaceParametersModel(MCBE_1_18_30,"not_a_biome",&p)!=BEDROCK_UNSUPPORTED
            || memcmp(&saved,&p,sizeof(p))
            || getBedrockSurfaceParametersModel(-1,"plains",&p)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockSurfaceParametersModel(MCBE_1_18_30,"minecraft:",&p)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockSurfaceParametersModel(MCBE_1_18_30,NULL,&p)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&saved,&p,sizeof(p))) return 1;
    }
    for(size_t n=0;n<sizeof(surfaceColumnFixtures)/sizeof(*surfaceColumnFixtures);n++)
    {
        const SurfaceColumnFixture *f=surfaceColumnFixtures+n;
        BedrockSurfaceBlockFacts facts[16]={0};
        const uint32_t types[]={0x53fd8b8,0x53fd928,0x53fd998,0x53fd9a8,0x53fd9c0};
        for(int i=0;i<16;i++) facts[i].type=i<5 ? types[i] : (uint32_t)i;
        facts[3].materialKind=5; facts[12].materialKind=19; facts[15].materialKind=20;
        facts[13].aboveGapFlag=1; facts[4].variant=n%3;
        if(n%13==0) facts[11].type=0x53fdc58;
        uint32_t column[64],out[64]; uint8_t draws[64];
        const uint32_t pattern[]={1,1,1,0,3,2,4,14,15,13};
        for(int y=0;y<64;y++) column[y]=n>=64 ? pattern[(y*13+n*7)%10] : 1;
        if(n<64) { for(int y=42;y<64;y++) column[y]=0;column[39]=0;column[30]=3; }
        for(int i=0;i<64;i++) draws[i]=(i*3+n)%4;
        const int depths[]={0,3,10,32767,-32768},thickness[]={-1,0,1,2,3,6,20,32767};
        const uint32_t globals[]={0,3,7,5,6,4,8};
        BedrockSurfaceAdjustment adjustments[]={
            {12,38,{9,UINT32_MAX,UINT32_MAX,12,UINT32_MAX}},
            {20,44,{UINT32_MAX,4,8,UINT32_MAX,3}},
            {32,41,{4,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX}}};
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=16;
        const uint32_t materials[]={n%3==0?4:8,n%4==0?4:9,10,11,n%2==0?3:12};
        memcpy(c.materials.states,materials,sizeof(materials));c.materials.depth=depths[n%5];
        if(n%3==1) { c.adjustments=adjustments;c.adjustmentCount=3; }
        c.steepOverride=n%11==0?14:UINT32_MAX;memcpy(c.globals,globals,sizeof(globals));
        c.startY=n%7==0?48:63;c.lowerScanBound=n%4-1;c.seaLevel=n%5==0?-12:40;
        c.thickness=thickness[n%8];c.cold=n%4<2;c.useSeaLevel=n%3!=0;c.aboveGapUpdates=n%4!=0;
        c.bounded4Draws=draws;c.drawCount=64;size_t used=999;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,64,out,&used)
            || used!=f->used || memcmp(out,f->column,sizeof(out)))
        { fprintf(stderr,"surface column %zu differs\n",n);return 1; }
        uint32_t saved[64];memcpy(saved,out,sizeof(out));size_t savedUsed=used;
        c.startY=64;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,64,out,&used)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,out,sizeof(out)) || used!=savedUsed) return 1;
        c.startY=n%7==0?48:63;
        {
            const SeededSurfaceColumnFixture *sf=seededSurfaceColumnFixtures+n;
            BedrockRandom stream;
            if(initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,(int)(n%17)-8,(int)(n*7%23)-11)) return 1;
            bedrockSkip(&stream,n*3);
            BedrockSurfaceColumnRandomResult randomResult;
            float noise=((int)(n%41)-20)*.75f;
            if(applyBedrockSeededSurfaceColumnModel(MCBE_1_18_30,&c,column,64,noise,2,&stream,out,&randomResult)
                || memcmp(out,sf->column,sizeof(out)) || randomResult.floorDepth!=sf->floor
                || randomResult.thickness!=sf->thickness || randomResult.sandDraws!=sf->used)
            { fprintf(stderr,"seeded surface column %zu differs\n",n);return 1; }
            for(int i=0;i<4;i++) if(bedrockNextUInt(&stream)!=sf->next[i]) return 1;
            BedrockRandom savedStream=stream;
            BedrockSurfaceColumnRandomResult savedRandom=randomResult;
            uint32_t savedBlocks[64];memcpy(savedBlocks,out,sizeof(out));
            if(applyBedrockSeededSurfaceColumnModel(MCBE_1_18_30,&c,column,64,NAN,2,&stream,out,&randomResult)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&stream,&savedStream,sizeof(stream)) || memcmp(out,savedBlocks,sizeof(out))
                || memcmp(&randomResult,&savedRandom,sizeof(randomResult))) return 1;
            int savedStart=c.startY;c.startY=64;
            if(applyBedrockSeededSurfaceColumnModel(MCBE_1_18_30,&c,column,64,noise,2,&stream,out,&randomResult)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&stream,&savedStream,sizeof(stream)) || memcmp(out,savedBlocks,sizeof(out))
                || memcmp(&randomResult,&savedRandom,sizeof(randomResult))) return 1;
            c.startY=savedStart;
            if(initBedrockSurfaceRandomModel(-1,&stream,0,0)!=BEDROCK_INVALID_ARGUMENT
                || initBedrockSurfaceRandomModel(MCBE_1_18_30,&stream,1875001,0)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(&stream,&savedStream,sizeof(stream))) return 1;
        }
        memcpy(out,saved,sizeof(out));
        if(f->used)
        {
            c.drawCount=0;
            if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,64,out,&used)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(saved,out,sizeof(out)) || used!=savedUsed) return 1;
            c.drawCount=64;
        }
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,64,column,&used)
            || memcmp(column,f->column,sizeof(column))) return 1;
    }
    {
        /* Sand continuation at Y999 adds a draw to INT32_MAX: native wraps. */
        BedrockSurfaceBlockFacts facts[16]={0};
        facts[0].type=0x53fd8b8;facts[1].type=0x53fd928;facts[4].type=0x53fd9c0;
        BedrockSurfaceColumnContext c={0};c.facts=facts;c.stateCount=16;
        const uint32_t materials[]={4,4,10,11,3},globals[]={0,3,7,5,6,4,8};
        memcpy(c.materials.states,materials,sizeof(materials));memcpy(c.globals,globals,sizeof(globals));
        c.steepOverride=UINT32_MAX;c.startY=1023;c.lowerScanBound=-1;c.thickness=24;
        const uint8_t draws[]={1};c.bounded4Draws=draws;c.drawCount=1;
        uint32_t column[1024],out[1024];for(int i=0;i<1024;i++) column[i]=1;
        size_t used=999;
        if(applyBedrockSurfaceColumnModel(MCBE_1_18_30,&c,column,1024,out,&used) || used!=1) return 1;
        for(int i=0;i<1024;i++) if(out[i]!=(uint32_t)(i<999 ? 11 : 4)) return 1;
    }
    for(size_t n=0;n<sizeof(surfaceGridFixtures)/sizeof(*surfaceGridFixtures);n++)
    {
        const SurfaceGridFixture *f=surfaceGridFixtures+n;
        BedrockSurfaceNoise noise; float grid[256];
        if(initBedrockSurfaceNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockSurfaceGridModel(MCBE_1_18_30,&noise,f->x,f->z,grid)) return 1;
        for(int i=0;i<256;i++) if(bits(grid[i])!=f->grid[i])
        { fprintf(stderr,"surface grid %zu index%d differs: %08x/%08x\n",n,i,bits(grid[i]),f->grid[i]); return 1; }
        float saved[256]; memcpy(saved,grid,sizeof(grid));
        if(sampleBedrockSurfaceGridModel(MCBE_1_18_30,&noise,1875001,0,grid)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,grid,sizeof(grid))) return 1;
        noise.offsets[3][1]=NAN;
        if(sampleBedrockSurfaceGridModel(MCBE_1_18_30,&noise,0,0,grid)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,grid,sizeof(grid))) return 1;
        noise.offsets[0][0]=123;
        if(initBedrockSurfaceNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
            || noise.offsets[0][0]!=123
            || initBedrockSurfaceNoiseModel(MCBE_1_18_30,NULL,0)!=BEDROCK_INVALID_ARGUMENT) return 1;
    }
    {
        static BedrockTerrainState state;
        static BedrockSolidDensityGrid grid;
        BedrockTerrainMetadata metadata={0};
        metadata.top=320; metadata.seaLevel=63; metadata.allowFluidUpdate=1;
        for(size_t n=0;n<sizeof(terrainBlockFixtures)/sizeof(*terrainBlockFixtures);n++)
        {
            const TerrainBlockFixture *f=terrainBlockFixtures+n;
            if(initBedrockTerrainStateModel(MCBE_1_18_30,&state,f->seed)
                || generateBedrockTerrainGridModel(&state,f->x,f->z,-64,320,NULL,NULL,&grid)) return 1;
            for(int i=0;i<64;i++)
            {
                const TerrainBlockSample *expected=f->samples+i;
                BedrockTerrainBlockResult out;
                if(sampleBedrockTerrainBlockModel(&state,&grid,&metadata,i*7%16,i*37%320,i*11%16,&out)
                    || bits(out.selection.fluid.density)!=expected->density
                    || out.selection.fluid.selection!=expected->selection
                    || out.selection.fluid.needsUpdate!=expected->update
                    || out.selection.baseAlternate!=expected->alternate
                    || out.selection.oreChoice!=expected->ore || out.block!=expected->block)
                { fprintf(stderr,"seeded terrain block %zu sample%d differs\n",n,i); return 1; }
                BedrockTerrainBlockResult saved=out;
                if(sampleBedrockTerrainBlockModel(&state,&grid,&metadata,16,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
                    || memcmp(&saved,&out,sizeof(out))
                    || sampleBedrockTerrainBlockModel(NULL,&grid,&metadata,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
                    || memcmp(&saved,&out,sizeof(out))) return 1;
            }
            uint64_t saved[2]; memcpy(saved,state.baseFactory,sizeof(saved));
            if(initBedrockTerrainStateModel(-1,&state,f->seed)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(saved,state.baseFactory,sizeof(saved))
                || initBedrockTerrainStateModel(MCBE_1_18_30,NULL,f->seed)!=BEDROCK_INVALID_ARGUMENT) return 1;
        }
    }
    {
        const int expected[2][7]={
            {BEDROCK_TERRAIN_STONE,BEDROCK_TERRAIN_COPPER_ORE,BEDROCK_TERRAIN_RAW_COPPER_BLOCK,
             BEDROCK_TERRAIN_GRANITE,BEDROCK_TERRAIN_DEEPSLATE_IRON_ORE,BEDROCK_TERRAIN_RAW_IRON_BLOCK,BEDROCK_TERRAIN_TUFF},
            {BEDROCK_TERRAIN_DEEPSLATE,BEDROCK_TERRAIN_COPPER_ORE,BEDROCK_TERRAIN_RAW_COPPER_BLOCK,
             BEDROCK_TERRAIN_GRANITE,BEDROCK_TERRAIN_DEEPSLATE_IRON_ORE,BEDROCK_TERRAIN_RAW_IRON_BLOCK,BEDROCK_TERRAIN_TUFF}};
        BedrockTerrainSelectionResult s={0}; int block=123;
        for(int base=0;base<2;base++) for(int ore=0;ore<7;ore++)
        {
            s.baseAlternate=base; s.oreChoice=ore;
            if(resolveBedrockTerrainBlockModel(MCBE_1_18_30,&s,&block)
                || block!=expected[base][ore]) return 1;
        }
        const int fluids[]={BEDROCK_TERRAIN_AIR,BEDROCK_TERRAIN_WATER,BEDROCK_TERRAIN_LAVA,
            BEDROCK_TERRAIN_FLOWING_WATER,BEDROCK_TERRAIN_FLOWING_LAVA};
        s.baseAlternate=-1; s.oreChoice=-1;
        for(int i=0;i<5;i++)
        {
            s.fluid.selection=BEDROCK_SELECT_AIR+i;
            if(resolveBedrockTerrainBlockModel(MCBE_1_18_30,&s,&block) || block!=fluids[i]) return 1;
        }
        block=123; s.fluid.selection=BEDROCK_SELECT_SOLID;
        if(resolveBedrockTerrainBlockModel(MCBE_1_18_30,&s,&block)!=BEDROCK_INVALID_ARGUMENT
            || resolveBedrockTerrainBlockModel(-1,&s,&block)!=BEDROCK_INVALID_ARGUMENT
            || resolveBedrockTerrainBlockModel(MCBE_1_18_30,NULL,&block)!=BEDROCK_INVALID_ARGUMENT
            || resolveBedrockTerrainBlockModel(MCBE_1_18_30,&s,NULL)!=BEDROCK_INVALID_ARGUMENT
            || block!=123) return 1;
        s.fluid.selection=BEDROCK_SELECT_UPDATING_LAVA+1;
        if(resolveBedrockTerrainBlockModel(MCBE_1_18_30,&s,&block)!=BEDROCK_INVALID_ARGUMENT || block!=123) return 1;
    }
    {
        static BedrockSolidDensityGrid grid;
        static BedrockGenerator g;
        static float kernel[13824];
        if(initBedrockStructureKernelModel(MCBE_1_18_30,kernel,13824)) return 1;
        grid.density.heightBias=-64;
        for(int i=0;i<1025;i++)
        {
            grid.density.raw[i]=(i%17-8)*37.125f;
            for(int j=0;j<4;j++) grid.density.noodle[j][i]=1;
            grid.ore[0][i]=.6f; grid.ore[1][i]=.01f; grid.ore[2][i]=-.02f;
        }
        const BedrockDensityPiece pieces[]={
            {{{-3,-8,5},{4,12,15}},2,0},{{{1,-4,-5},{9,16,3}},1,1},
            {{{-8,-10,-3},{-1,9,7}},3,1},{{{-2,-6,0},{5,10,8}},0,2}};
        const uint64_t baseFactory[2]={0,0};
        for(size_t n=0;n<sizeof(terrainSelectionFixtures)/sizeof(*terrainSelectionFixtures);n++)
        {
            const TerrainSelectionFixture *f=terrainSelectionFixtures+n;
            setupBedrockGenerator(&g,MCBE_1_18_30,0); applyBedrockSeed(&g,DIM_OVERWORLD,f->seed);
            BedrockOreNoise ore; BedrockAquiferNoise aquifer;
            if(initBedrockOreNoiseModel(MCBE_1_18_30,&ore,f->seed)
                || initBedrockAquiferNoiseModel(MCBE_1_18_30,&aquifer,f->seed)) return 1;
            BedrockTerrainSelectionContext c={0};
            c.generator=&g; c.ore=&ore; c.aquifer=&aquifer; c.pieces=pieces;
            c.pieceCount=f->mode?4:0; c.structureKernel=kernel; c.baseFactory=baseFactory;
            c.top=320; c.seaLevel=63; c.allowFluidUpdate=1;
            BedrockTerrainSelectionResult out;
            if(sampleBedrockTerrainSelectionModel(MCBE_1_18_30,&grid,&c,f->x,f->y,f->z,&out)
                || bits(out.fluid.density)!=f->density || out.fluid.selection!=f->selection
                || out.fluid.needsUpdate!=f->update || out.baseAlternate!=f->alternate || out.oreChoice!=f->ore)
            { fprintf(stderr,"terrain selection %zu differs\n",n); return 1; }
            BedrockTerrainSelectionResult saved=out;
            if(sampleBedrockTerrainSelectionModel(MCBE_1_18_30,&grid,&c,16,0,0,&out)
                !=BEDROCK_INVALID_ARGUMENT || memcmp(&out,&saved,sizeof(out))) return 1;
        }
    }
    {
        static float kernel[13824];
        if(initBedrockStructureKernelModel(MCBE_1_18_30,kernel,13824)) return 1;
        BedrockDensityPiece pieces[]={
            {{{-3,-8,5},{4,12,15}},2,0},{{{1,-4,-5},{9,16,3}},1,1},
            {{{-8,-10,-3},{-1,9,7}},3,1},{{{-2,-6,0},{5,10,8}},0,2},
            {{{0,0,0},{-1,-1,-1}},0,3}}; /* Unknown mode ignored natively. */
        for(size_t n=0;n<sizeof(pieceAdaptationFixtures)/sizeof(*pieceAdaptationFixtures);n++)
        {
            const PieceAdaptationFixture *f=pieceAdaptationFixtures+n;
            float out;
            if(sampleBedrockPieceAdaptationModel(MCBE_1_18_30,pieces,5,kernel,number(f->density),
                f->x,f->y,f->z,&out) || bits(out)!=f->delta)
            { fprintf(stderr,"piece adaptation %zu differs\n",n); return 1; }
        }
        float out=123; pieces[1].groundDelta=INT32_MAX;
        if(sampleBedrockPieceAdaptationModel(MCBE_1_18_30,pieces,5,kernel,0,0,0,0,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
    }
    for(size_t n=0;n<sizeof(structureGeometryFixtures)/sizeof(*structureGeometryFixtures);n++)
    {
        const StructureGeometryFixture *f=structureGeometryFixtures+n;
        BedrockRadialDensityRecord out;
        if(initBedrockStructureGeometryModel(MCBE_1_18_30,&f->piece,f->delta,NULL,&out)
            || memcmp(&out.box,&f->box,sizeof(f->box)) || out.anchorY!=f->anchor
            || out.pivotX!=f->x || out.pivotZ!=f->z || bits(out.radius)!=f->radius
            || out.lowerRadius!=0 || out.upperRadius!=0 || out.kernel) return 1;
        BedrockRadialDensityRecord saved=out;
        if(initBedrockStructureGeometryModel(MCBE_1_18_30,&f->piece,INT32_MAX,NULL,&out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(&out,&saved,sizeof(out))) return 1;
    }
    {
        static float table[13825]; table[13824]=123;
        if(initBedrockStructureKernelModel(MCBE_1_18_30,table,13825) || table[13824]!=123) return 1;
        for(int i=0;i<13824;i++) if(bits(table[i])!=structureKernelFixture[i])
        { fprintf(stderr,"structure kernel %d: %08x != %08x\n",i,bits(table[i]),structureKernelFixture[i]); return 1; }
        float before=table[0];
        if(initBedrockStructureKernelModel(MCBE_1_18_30,table,13823)!=BEDROCK_INVALID_ARGUMENT
            || table[0]!=before || initBedrockStructureKernelModel(-1,table,13824)!=BEDROCK_INVALID_ARGUMENT
            || initBedrockStructureKernelModel(MCBE_1_18_30,NULL,13824)!=BEDROCK_INVALID_ARGUMENT) return 1;
    }
    {
        static float table[24*24*24];
        for(int i=0;i<24*24*24;i++) table[i]=(i%251-125)*.03125f;
        const BedrockDensityBox box={{-3,-8,5},{4,12,15}};
        BedrockRadialDensityRecord radial[2]={
            {box,7,0,10,9,-2,4,table},{box,7,4,-3,15,2,-3,table}};
        BedrockKernelDensityRecord kernels[2]={{box,7,table},{box,3,table}};
        BedrockDensityBox bury[2]={box,box};
        for(size_t n=0;n<sizeof(structureAdaptationFixtures)/sizeof(*structureAdaptationFixtures);n++)
        {
            const StructureAdaptationFixture *f=structureAdaptationFixtures+n;
            float a,b;
            if(sampleBedrockStructureRadialModel(MCBE_1_18_30,radial,f->x,f->y,f->z,&a)
                || sampleBedrockStructureAdaptationModel(MCBE_1_18_30,number(f->input),f->x,f->y,f->z,
                    radial,2,kernels,2,bury,2,&b) || bits(a)!=f->radial || bits(b)!=f->delta)
            { fprintf(stderr,"structure adaptation %zu differs\n",n); return 1; }
        }
        float out=123;
        if(sampleBedrockStructureAdaptationModel(MCBE_1_18_30,1,0,0,0,NULL,0,NULL,0,NULL,1,&out)
            || out!=0) return 1; /* Bury group bypassed. */
        out=123;
        if(sampleBedrockStructureAdaptationModel(MCBE_1_18_30,0,0,0,0,NULL,0,NULL,0,NULL,1,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        radial[1].radius=NAN;
        if(sampleBedrockStructureAdaptationModel(MCBE_1_18_30,0,0,0,0,radial,2,NULL,0,NULL,0,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
    }
    {
        static float kernel[24*24*24];
        for(int i=0;i<24*24*24;i++) kernel[i]=(i%251-125)*.03125f;
        const BedrockDensityBox box={{-3,-8,5},{4,12,15}};
        for(size_t n=0;n<sizeof(structureDensityFixtures)/sizeof(*structureDensityFixtures);n++)
        {
            const StructureDensityFixture *f=structureDensityFixtures+n;
            float a,b;
            if(sampleBedrockStructureKernelModel(MCBE_1_18_30,&box,7,kernel,f->x,f->y,f->z,&a)
                || sampleBedrockStructureBuryModel(MCBE_1_18_30,&box,f->x,f->y,f->z,&b)
                || bits(a)!=f->kernel || bits(b)!=f->bury)
            { fprintf(stderr,"structure density %zu differs\n",n); return 1; }
        }
        float out=123;
        if(sampleBedrockStructureKernelModel(MCBE_1_18_30,&box,7,NULL,0,7,6,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        if(sampleBedrockStructureKernelModel(MCBE_1_18_30,&box,7,NULL,100,7,6,&out)
            || out!=0) return 1;
    }
    for(size_t n=0;n<sizeof(densityFluidFixtures)/sizeof(*densityFluidFixtures);n++)
    {
        const DensityFluidFixture *f=densityFluidFixtures+n;
        BedrockAquiferResult aquifer={0};
        aquifer.densityCorrection=number(f->pressure); aquifer.lava=f->lava; aquifer.needsUpdate=f->update;
        BedrockFluidSelectionResult out;
        if(selectBedrockDensityFluidModel(MCBE_1_18_30,number(f->cut),number(f->adapt),f->y,&aquifer,f->allow,&out)
            || bits(out.density)!=f->density || out.selection!=f->selection || out.needsUpdate!=f->needs)
        { fprintf(stderr,"density fluid %zu differs\n",n); return 1; }
    }
    {
        BedrockFluidSelectionResult out={123,456,0},before=out;
        if(selectBedrockDensityFluidModel(MCBE_1_18_30,-1,0,0,NULL,1,&out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(&out,&before,sizeof(out))) return 1;
        if(selectBedrockDensityFluidModel(MCBE_1_18_30,1,0,0,NULL,1,&out)
            || out.selection!=BEDROCK_SELECT_SOLID || out.density!=1 || out.needsUpdate) return 1;
    }
    for(size_t n=0;n<sizeof(terrainAquiferFixtures)/sizeof(*terrainAquiferFixtures);n++)
    {
        const TerrainAquiferFixture *f=terrainAquiferFixtures+n;
        static BedrockGenerator g;
        setupBedrockGenerator(&g,MCBE_1_18_30,0); applyBedrockSeed(&g,DIM_OVERWORLD,f->seed);
        BedrockAquiferNoise noise;
        if(initBedrockAquiferNoiseModel(MCBE_1_18_30,&noise,f->seed)) return 1;
        BedrockTerrainColumnBlend blends[3][13]={0};
        for(int i=0;i<3;i++) for(int j=0;j<13;j++)
        { blends[i][j].mode=f->mode; blends[i][j].distance=14; blends[i][j].height=63.75f; }
        BedrockAquiferResult out;
        if(sampleBedrockTerrainAquiferModel(&g,&noise,NULL,f->x,f->y,f->z,-64,320,63,blends,&out)
            || out.fluidLevel!=f->level || bits(out.densityCorrection)!=f->correction
            || out.lava!=f->lava || out.needsUpdate!=f->update)
        { fprintf(stderr,"terrain aquifer %zu differs\n",n); return 1; }
        BedrockAquiferResult saved=out; blends[0][0].mode=-1;
        if(sampleBedrockTerrainAquiferModel(&g,&noise,NULL,f->x,f->y,f->z,-64,320,63,blends,&out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(&saved,&out,sizeof(out))) return 1;
    }
    for(size_t n=0;n<sizeof(seededHeightFixtures)/sizeof(*seededHeightFixtures);n++)
    {
        const SeededHeightFixture *f=seededHeightFixtures+n;
        static BedrockGenerator g;
        setupBedrockGenerator(&g,MCBE_1_18_30,0); applyBedrockSeed(&g,DIM_OVERWORLD,f->seed);
        BedrockTerrainColumnBlend blend={0};
        blend.mode=f->mode; blend.distance=14; blend.height=63.75f;
        int16_t out;
        if(sampleBedrockPreliminaryHeightModel(&g,NULL,f->x,f->z,f->bottom,f->top,&blend,&out)
            || out!=f->height) { fprintf(stderr,"seeded height %zu differs\n",n); return 1; }
        int16_t saved=out; blend.mode=-1;
        if(sampleBedrockPreliminaryHeightModel(&g,NULL,f->x,f->z,f->bottom,f->top,&blend,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=saved) return 1;
    }
    for(size_t n=0;n<sizeof(preliminaryHeightFixtures)/sizeof(*preliminaryHeightFixtures);n++)
    {
        const PreliminaryHeightFixture *f=preliminaryHeightFixtures+n;
        int16_t out;
        if(getBedrockPreliminaryHeightModel(MCBE_1_18_30,number(f->offset),number(f->factor),
            f->bottom,f->top,&out) || out!=f->height)
        { fprintf(stderr,"preliminary height %zu differs\n",n); return 1; }
    }
    {
        int16_t out=123;
        if(getBedrockPreliminaryHeightModel(MCBE_1_18_30,NAN,128,-64,320,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
    }
    for(size_t n=0;n<sizeof(seededAquiferFixtures)/sizeof(*seededAquiferFixtures);n++)
    {
        const SeededAquiferFixture *f=seededAquiferFixtures+n;
        BedrockAquiferNoise noise; BedrockAquiferResult out;
        if(initBedrockAquiferNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockAquiferModel(MCBE_1_18_30,&noise,f->x,f->y,f->z,63,f->heights,&out)
            || out.fluidLevel!=f->level || bits(out.densityCorrection)!=f->correction
            || out.lava!=f->lava || out.needsUpdate!=f->update)
        { fprintf(stderr,"seeded aquifer %zu differs\n",n); return 1; }
    }
    {
        BedrockAquiferResult out={123,456,0,0},before=out;
        if(sampleBedrockAquiferModel(MCBE_1_18_30,NULL,0,0,0,63,NULL,&out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(&out,&before,sizeof(out))) return 1;
        if(sampleBedrockAquiferModel(MCBE_1_18_30,NULL,0,-55,0,63,NULL,&out)
            || out.fluidLevel!=-54 || !out.lava || !out.needsUpdate || out.densityCorrection!=0) return 1;
    }
    for(size_t n=0;n<sizeof(aquiferNoiseFixtures)/sizeof(*aquiferNoiseFixtures);n++)
    {
        const AquiferNoiseFixture *f=aquiferNoiseFixtures+n;
        BedrockAquiferNoise state;
        float out[4];
        if(initBedrockAquiferNoiseModel(MCBE_1_18_30,&state,f->seed)
            || memcmp(state.factory,f->factory,sizeof(f->factory))
            || sampleBedrockAquiferNoiseModel(MCBE_1_18_30,&state,f->x,f->y,f->z,out)) return 1;
        for(int i=0;i<4;i++) if(bits(out[i])!=f->output[i])
        { fprintf(stderr,"aquifer noise %zu field%d differs\n",n,i); return 1; }
        float saved[4]; memcpy(saved,out,sizeof(out));
        if(sampleBedrockAquiferNoiseModel(MCBE_1_18_30,&state,30000001,0,0,out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(saved,out,sizeof(out))) return 1;
    }
    for(size_t n=0;n<sizeof(aquiferStatusFixtures)/sizeof(*aquiferStatusFixtures);n++)
    {
        const AquiferStatusFixture *f=aquiferStatusFixtures+n;
        float noises[3]; for(int i=0;i<3;i++) noises[i]=number(f->noises[i]);
        BedrockAquiferResult out;
        if(getBedrockAquiferStatusModel(MCBE_1_18_30,f->y,f->sea,f->heights,noises,&out)
            || out.fluidLevel!=f->level || out.lava!=f->lava || out.densityCorrection!=0 || out.needsUpdate)
        { fprintf(stderr,"aquifer status %zu differs\n",n); return 1; }
    }
    {
        int16_t heights[13]; for(int i=0;i<13;i++) heights[i]=100;
        BedrockAquiferResult out={123,456,0,0},before=out;
        if(getBedrockAquiferStatusModel(MCBE_1_18_30,0,63,heights,NULL,&out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(&out,&before,sizeof(out))) return 1;
        for(int i=0;i<13;i++) heights[i]=0;
        if(getBedrockAquiferStatusModel(MCBE_1_18_30,0,63,heights,NULL,&out)
            || out.fluidLevel!=63 || out.lava) return 1;
    }
    for(size_t n=0;n<sizeof(aquiferSitesFixtures)/sizeof(*aquiferSitesFixtures);n++)
    {
        const AquiferSitesFixture *f=aquiferSitesFixtures+n;
        BedrockAquiferPoint out[3];
        if(findBedrockAquiferSitesModel(MCBE_1_18_30,f->factory,f->x,f->y,f->z,out)
            || memcmp(out,f->output,sizeof(out)))
        { fprintf(stderr,"aquifer sites %zu differs\n",n); return 1; }
        BedrockAquiferPoint saved[3]; memcpy(saved,out,sizeof(out));
        if(findBedrockAquiferSitesModel(MCBE_1_18_30,f->factory,30000001,0,0,out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(saved,out,sizeof(out))) return 1;
    }
    for(size_t n=0;n<sizeof(aquiferFixtures)/sizeof(*aquiferFixtures);n++)
    {
        const AquiferFixture *f=aquiferFixtures+n;
        BedrockAquiferResult out;
        if(combineBedrockAquiferModel(MCBE_1_18_30,f->y,f->sites,number(f->barrier),&out)
            || out.fluidLevel!=f->level || bits(out.densityCorrection)!=f->correction
            || out.lava!=f->lava || out.needsUpdate!=f->update)
        { fprintf(stderr,"aquifer %zu differs\n",n); return 1; }
    }
    {
        BedrockAquiferResult out={123,456,0,0},before=out;
        BedrockAquiferSite sites[3]={{1,0,0},{2,1,0},{3,2,0}};
        if(combineBedrockAquiferModel(MCBE_1_18_30,0,sites,NAN,&out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&out,&before,sizeof(out))) return 1;
        if(combineBedrockAquiferModel(MCBE_1_18_30,-55,NULL,NAN,&out)
            || out.fluidLevel!=-54 || out.densityCorrection!=0 || !out.lava || !out.needsUpdate) return 1;
    }
    for(size_t n=0;n<sizeof(solidDensityFixtures)/sizeof(*solidDensityFixtures);n++)
    {
        const SolidDensityFixture *f=solidDensityFixtures+n;
        static BedrockDensityNoise noise;
        static BedrockSolidDensityGrid grid;
        BedrockNoodleNoise noodle; BedrockOreNoise ore;
        if(initBedrockDensityNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || initBedrockNoodleNoiseModel(MCBE_1_18_30,&noodle,f->seed)
            || initBedrockOreNoiseModel(MCBE_1_18_30,&ore,f->seed)
            || sampleBedrockSolidDensityGridModel(MCBE_1_18_30,&noise,&noodle,&ore,
                f->x,f->z,f->bias,f->top,NULL,NULL,&grid)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int g=0;g<8;g++) for(int i=0;i<1025;i++)
        {
            float v=g==0?grid.density.raw[i]:g<5?grid.density.noodle[g-1][i]:grid.ore[g-5][i];
            hash=(hash^bits(v))*UINT64_C(1099511628211);
        }
        if(hash!=f->hash) { fprintf(stderr,"solid grid %zu differs\n",n); return 1; }
        for(int i=0;i<192;i++)
        {
            float value; int choice;
            if(sampleBedrockSolidDensityModel(MCBE_1_18_30,&grid,&ore,
                i*7%16,i*37%320,i*11%16,&value,&choice)
                || bits(value)!=f->density[i] || choice!=f->choices[i])
            { fprintf(stderr,"solid sample %zu/%d differs\n",n,i); return 1; }
        }
        float value=123; int choice=456;
        if(sampleBedrockSolidDensityModel(MCBE_1_18_30,&grid,&ore,16,0,0,&value,&choice)
            !=BEDROCK_INVALID_ARGUMENT || value!=123 || choice!=456) return 1;
        for(int i=0;i<1025;i++) grid.density.raw[i]=-200;
        if(sampleBedrockSolidDensityModel(MCBE_1_18_30,&grid,NULL,0,0,0,&value,&choice)
            || value>=0 || choice!=0) return 1;
    }
    for(size_t n=0;n<sizeof(oreGridFixtures)/sizeof(*oreGridFixtures);n++)
    {
        const OreGridFixture *f=oreGridFixtures+n;
        BedrockOreNoise state;
        float density[1025],out[3][1025],saved[3][1025];
        for(int i=0;i<1025;i++) density[i]=i%3==0?-151:i%3==1?-150:0;
        if(initBedrockOreNoiseModel(MCBE_1_18_30,&state,f->seed)
            || memcmp(state.factory,f->factory,sizeof(f->factory))
            || sampleBedrockOreGridModel(MCBE_1_18_30,&state,f->x,f->z,f->bias,density,out)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int g=0;g<3;g++) for(int i=0;i<1025;i++) hash=(hash^bits(out[g][i]))*UINT64_C(1099511628211);
        if(hash!=f->hash) { fprintf(stderr,"ore grid %zu differs\n",n); return 1; }
        memcpy(saved,out,sizeof(out)); density[1024]=NAN;
        if(sampleBedrockOreGridModel(MCBE_1_18_30,&state,f->x,f->z,f->bias,density,out)
            !=BEDROCK_INVALID_ARGUMENT || memcmp(saved,out,sizeof(out))) return 1;
        for(int i=0;i<1025;i++) density[i]=-151;
        if(sampleBedrockOreGridModel(MCBE_1_18_30,NULL,f->x,f->z,f->bias,density,out)) return 1;
        for(int g=0;g<3;g++) for(int i=0;i<1025;i++) if(out[g][i]!=1) return 1;
    }
    for(size_t n=0;n<sizeof(oreSelectorFixtures)/sizeof(*oreSelectorFixtures);n++)
    {
        const OreSelectorFixture *f=oreSelectorFixtures+n;
        const int bounds[2][2]={{0,50},{-60,-8}};
        const float toggles[]={0,.4f,.5f,.59999996f,.6f,.61f,.8f,1};
        const float gaps[]={-.30000004f,-.3f,-.29999998f};
        uint64_t hash=UINT64_C(14695981039346656037); int counts[7]={0};
        for(int i=0;i<1000;i++) for(int t=0;t<8;t++) for(int g=0;g<3;g++)
        {
            float fields[3]={i%2?toggles[t]:-toggles[t],i%5==0?.08f:.01f,-.02f};
            int result=-1;
            if(selectBedrockOreVeinModel(MCBE_1_18_30,f->factory,bounds,
                i*312987-30000000,i%129-64,-i*95117,fields,gaps[g],&result)) return 1;
            counts[result]++; hash=(hash^(unsigned)result)*UINT64_C(1099511628211);
        }
        if(hash!=f->hash || memcmp(counts,f->counts,sizeof(counts)))
        { fprintf(stderr,"ore selector %zu differs\n",n); return 1; }
        float fields[3]={NAN,0,0}; int out=123;
        if(selectBedrockOreVeinModel(MCBE_1_18_30,f->factory,bounds,0,0,0,fields,0,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        fields[0]=.2f; fields[1]=fields[2]=NAN;
        if(selectBedrockOreVeinModel(MCBE_1_18_30,f->factory,bounds,0,0,0,fields,NAN,&out)
            !=BEDROCK_OK || out!=0) return 1;
    }
    for(size_t n=0;n<sizeof(oreNoiseFixtures)/sizeof(*oreNoiseFixtures);n++)
    {
        const OreNoiseFixture *f=oreNoiseFixtures+n;
        BedrockOreNoise state;
        float p[3],out[4];
        for(int d=0;d<3;d++) p[d]=number(f->coordinates[d]);
        if(initBedrockOreNoiseModel(MCBE_1_18_30,&state,f->seed)
            || sampleBedrockOreNoiseModel(MCBE_1_18_30,&state,p,out)) return 1;
        for(int d=0;d<4;d++) if(bits(out[d])!=f->output[d])
        { fprintf(stderr,"ore noise %zu field%d differs\n",n,d); return 1; }
        float saved[4]; memcpy(saved,out,sizeof(out)); p[2]=NAN;
        if(sampleBedrockOreNoiseModel(MCBE_1_18_30,&state,p,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,out,sizeof(out))) return 1;
    }
    for (size_t n=0; n<sizeof(baseStoneSeedFixtures)/sizeof(*baseStoneSeedFixtures); n++)
    {
        const BaseStoneSeedFixture *f=baseStoneSeedFixtures+n;
        uint64_t factory[2];
        if(initBedrockBaseStoneFactoryModel(MCBE_1_18_30,factory,f->seed)
            || memcmp(factory,f->factory,sizeof(factory))) return 1;
        if(initBedrockBaseStoneFactoryModel(-1,factory,f->seed)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(factory,f->factory,sizeof(factory))
            || initBedrockBaseStoneFactoryModel(MCBE_1_18_30,NULL,f->seed)!=BEDROCK_INVALID_ARGUMENT) return 1;
    }
    for (size_t n=0; n<sizeof(baseStoneFixtures)/sizeof(*baseStoneFixtures); n++)
    {
        const BaseStoneFixture *f=baseStoneFixtures+n;
        const int xs[]={0,1,-1,30000000,-30000000,INT32_MAX,INT32_MIN};
        const int zs[]={0,17,-31,30000000,-30000000};
        uint64_t hash=UINT64_C(14695981039346656037);
        for (size_t x=0; x<7; x++) for (size_t z=0; z<5; z++) for (int y=-1; y<10; y++)
        {
            int result=-1;
            if (selectBedrockBaseStoneModel(MCBE_1_18_30,f->factory,xs[x],y,zs[z],&result)) return 1;
            hash=(hash^(unsigned)result)*UINT64_C(1099511628211);
        }
        if (hash!=f->hash) { fprintf(stderr,"base stone %zu differs\n",n); return 1; }
        int out=123;
        if (selectBedrockBaseStoneModel(-1,f->factory,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || selectBedrockBaseStoneModel(MCBE_1_18_30,NULL,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || selectBedrockBaseStoneModel(MCBE_1_18_30,f->factory,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for (size_t n=0; n<sizeof(blockDensityFixtures)/sizeof(*blockDensityFixtures); n++)
    {
        const BlockDensityFixture *f=blockDensityFixtures+n;
        static BedrockDensityNoise state;
        BedrockNoodleNoise noodle;
        BedrockBlockDensityGrid grid;
        if (initBedrockDensityNoiseModel(MCBE_1_18_30,&state,f->seed)
            || initBedrockNoodleNoiseModel(MCBE_1_18_30,&noodle,f->seed)
            || sampleBedrockBlockDensityGridModel(MCBE_1_18_30,&state,&noodle,
                f->x,f->z,f->bottom,f->top,NULL,NULL,&grid)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for (int g=0; g<5; g++) for (int i=0; i<1025; i++)
            hash=(hash^bits(g?grid.noodle[g-1][i]:grid.raw[i]))*UINT64_C(1099511628211);
        if (hash!=f->hash) { fprintf(stderr,"block density grid %zu differs\n",n); return 1; }
        for (int i=0; i<96; i++)
        {
            float out;
            if (sampleBedrockBlockDensityModel(MCBE_1_18_30,&grid,
                (i*7)%16,(i*37)%320,(i*11)%16,&out) || bits(out)!=f->samples[i])
            { fprintf(stderr,"block density %zu sample %d differs\n",n,i); return 1; }
        }
        float out=123;
        grid.noodle[3][247]=NAN;
        if (sampleBedrockBlockDensityModel(MCBE_1_18_30,&grid,0,0,0,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
    }
    {
        float grid[1025], out = 123;
        uint64_t hash = UINT64_C(14695981039346656037);
        for (uint32_t i=0; i<1025; i++)
            grid[i] = number(((i*UINT32_C(2654435761)) & UINT32_C(0x807fffff))
                | UINT32_C(0x42000000));
        for (int x=0; x<16; x++) for (int z=0; z<16; z++)
            for (int y=0; y<320; y++)
            {
                if (interpolateBedrockDensityGridModel(MCBE_1_18_30,
                    grid,x,y,z,&out)!=BEDROCK_OK) return 1;
                hash = (hash ^ bits(out))*UINT64_C(1099511628211);
            }
        if (hash != BEDROCK_INTERPOLATION_HASH) {
            fprintf(stderr,"interpolation digest mismatch\n"); return 1;
        }
        out = 123;
        if (interpolateBedrockDensityGridModel(MCBE_1_18_30,grid,16,0,0,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        grid[247] = NAN; /* Last corner at origin; consumed even at fraction 0. */
        if (interpolateBedrockDensityGridModel(MCBE_1_18_30,grid,0,0,0,&out)
            !=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        grid[247] = 1;
        grid[1024] = NAN; /* Unconsumed corner does not invalidate origin. */
        if (interpolateBedrockDensityGridModel(MCBE_1_18_30,grid,0,0,0,&out)
            !=BEDROCK_OK) return 1;
    }
    for(size_t i=0;i<sizeof(noodleDensityFixtures)/sizeof(*noodleDensityFixtures);i++)
    {
        const NoodleDensityFixture *f=noodleDensityFixtures+i; float fields[4],out;
        for(int d=0;d<4;d++) fields[d]=number(f->fields[d]);
        if(applyBedrockNoodleDensityModel(MCBE_1_18_30,number(f->raw),f->y,f->bias,fields,&out)
            || bits(out)!=f->output) { fprintf(stderr,"noodle density %zu differs\n",i); return 1; }
    }
    {
        float out=123,fields[4]={0,0,0,NAN};
        if(applyBedrockNoodleDensityModel(MCBE_1_18_30,1,0,-64,fields,&out)!=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        if(applyBedrockNoodleDensityModel(MCBE_1_18_30,-1,0,-64,NULL,&out)) return 1;
        fields[0]=-1;
        if(applyBedrockNoodleDensityModel(MCBE_1_18_30,1,0,-64,fields,&out)) return 1;
    }
    for(size_t i=0;i<sizeof(noodleFixtures)/sizeof(*noodleFixtures);i++)
    {
        const NoodleFixture *f=noodleFixtures+i;
        BedrockNoodleNoise noise; float coords[3],out[4];
        for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
        if(initBedrockNoodleNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockNoodleNoiseModel(MCBE_1_18_30,&noise,coords,number(f->density),out)) return 1;
        for(int d=0;d<4;d++) if(bits(out[d])!=f->output[d])
        { fprintf(stderr,"noodle sample %zu/%d differs\n",i,d); return 1; }
    }
    {
        BedrockNoodleNoise noise,saved; memset(&noise,0x5a,sizeof(noise)); saved=noise;
        float coords[3]={0,0,0},out[4]={1,2,3,4},prior[4]; memcpy(prior,out,sizeof(out));
        if(initBedrockNoodleNoiseModel(-1,&noise,1)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
        if(initBedrockNoodleNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.fields[3][1].amplitude=NAN;
        if(sampleBedrockNoodleNoiseModel(MCBE_1_18_30,&noise,coords,0,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,prior,sizeof(out))) return 1;
        if(sampleBedrockNoodleNoiseModel(MCBE_1_18_30,NULL,NULL,-151,out)) return 1;
        for(int d=0;d<4;d++) if(out[d]!=1) return 1;
    }
    {
        static BedrockDensityNoise noise;
        for(size_t i=0;i<sizeof(rawDensityFixtures)/sizeof(*rawDensityFixtures);i++)
        {
            const RawDensityFixture *f=rawDensityFixtures+i;
            BedrockTerrainColumnBlend blends[64]; BedrockCachedDensityEntry entries[1025]; float out[1025];
            if(initBedrockDensityNoiseModel(MCBE_1_18_30,&noise,f->seed)) return 1;
            memset(blends,0,sizeof(blends));
            for(int j=0;j<64;j++)
            {
                static const float corners[8]={.25f,-.2f,1,.45f,3,.1f,5,1.5f};
                int x=f->x*4-2+j/8,z=f->z*4-2+j%8;
                blends[j].mode=j%4; blends[j].distance=(float)((j%5)*7);
                blends[j].height=63.75f+j; blends[j].heightBias=f->bottom;
                blends[j].originQuartX=(x/4-(x%4<0))*4;
                blends[j].originQuartZ=(z/4-(z%4<0))*4;
                memcpy(blends[j].corners,corners,sizeof(corners));
            }
            for(int j=0;j<1025;j++)
            {
                entries[j].present=j%3!=0; entries[j].distance=(float)((j%7)-1);
                entries[j].density=(j%11-5)*.125f; out[j]=NAN;
            }
            if(sampleBedrockRawDensityGridModel(MCBE_1_18_30,&noise,f->x,f->z,f->bottom,f->top,
                f->mixed?blends:NULL,f->mixed?entries:NULL,out,1025))
            { fprintf(stderr,"rawdensity %zu failed\n",i); return 1; }
            for(int j=0;j<1025;j++) if(bits(out[j])!=f->output[j])
            { fprintf(stderr,"rawdensity %zu/%d: %08x != %08x\n",i,j,bits(out[j]),f->output[j]); return 1; }
            float saved[1025]; memcpy(saved,out,sizeof(out)); entries[1024].present=2;
            if(sampleBedrockRawDensityGridModel(MCBE_1_18_30,&noise,f->x,f->z,f->bottom,f->top,NULL,entries,out,1025)!=BEDROCK_INVALID_ARGUMENT
                || sampleBedrockRawDensityGridModel(MCBE_1_18_30,&noise,f->x,f->z,f->bottom,f->top,NULL,NULL,out,1024)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(saved,out,sizeof(out))) return 1;
        }
    }
    for(size_t i=0;i<sizeof(densitySlideFixtures)/sizeof(*densitySlideFixtures);i++)
    {
        const DensitySlideFixture *f=densitySlideFixtures+i; float out;
        if(applyBedrockDensitySlidesModel(MCBE_1_18_30,number(f->input),f->bottom,f->top,f->index,&out)
            || bits(out)!=f->output) { fprintf(stderr,"density slide %zu differs\n",i); return 1; }
    }
    for(size_t i=0;i<sizeof(densityFinishFixtures)/sizeof(*densityFinishFixtures);i++)
    {
        const DensityFinishFixture *f=densityFinishFixtures+i;
        float input[1025],out[1025]; BedrockCachedDensityEntry entries[1025];
        for(int j=0;j<1025;j++)
        {
            input[j]=(j%17-8)*37.125f; entries[j].present=j%3!=0;
            entries[j].distance=(float)((j%7)-1); entries[j].density=(j%11-5)*.125f;
            if(!entries[j].present) entries[j].distance=entries[j].density=NAN;
        }
        if(finishBedrockDensityGridModel(MCBE_1_18_30,input,f->bottom,f->top,entries,out,1025)) return 1;
        for(int j=0;j<1025;j++) if(bits(out[j])!=f->output[j])
        { fprintf(stderr,"density finish %zu/%d differs\n",i,j); return 1; }
        if(finishBedrockDensityGridModel(MCBE_1_18_30,input,f->bottom,f->top,entries,input,1025)
            || memcmp(input,out,sizeof(out))) return 1;
        float saved[1025]; memcpy(saved,out,sizeof(out)); entries[1024].present=2;
        if(finishBedrockDensityGridModel(MCBE_1_18_30,input,f->bottom,f->top,entries,out,1025)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(saved,out,sizeof(out))) return 1;
    }
    {
        BedrockCaveNoise noise; uint64_t last=0; int initialized=0;
        for(size_t i=0;i<sizeof(seededCaveFixtures)/sizeof(*seededCaveFixtures);i++)
        {
            const SeededCaveFixture *f=seededCaveFixtures+i;
            if(!initialized || last!=f->seed)
            { if(initBedrockCaveNoiseModel(MCBE_1_18_30,&noise,f->seed)) return 1; initialized=1; last=f->seed; }
            float coords[3],out;
            for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
            if(sampleBedrockCaveDensityModel(MCBE_1_18_30,&noise,coords,f->bias,number(f->density),&out)
                || bits(out)!=f->output) { fprintf(stderr,"seeded cave %zu differs\n",i); return 1; }
        }
        for(size_t i=0;i<sizeof(caveGridFixtures)/sizeof(*caveGridFixtures);i++)
        {
            const CaveGridFixture *f=caveGridFixtures+i;
            const float pattern[6]={-151,-150,199.999f,200,200.5f,300};
            float density[1025],out[1025];
            if(initBedrockCaveNoiseModel(MCBE_1_18_30,&noise,f->seed)) return 1;
            for(int j=0;j<1025;j++) density[j]=pattern[j%6];
            if(shapeBedrockCaveGridModel(MCBE_1_18_30,&noise,f->x,f->z,f->bias,density,out,1025)) return 1;
            for(int j=0;j<1025;j++) if(bits(out[j])!=f->output[j])
            { fprintf(stderr,"cave grid %zu/%d differs\n",i,j); return 1; }
            if(shapeBedrockCaveGridModel(MCBE_1_18_30,&noise,f->x,f->z,f->bias,density,density,1025)
                || memcmp(out,density,sizeof(out))) return 1;
            float saved[1025]; memcpy(saved,out,sizeof(out)); density[1024]=NAN;
            if(shapeBedrockCaveGridModel(MCBE_1_18_30,&noise,f->x,f->z,f->bias,density,out,1025)!=BEDROCK_INVALID_ARGUMENT
                || memcmp(out,saved,sizeof(out))) return 1;
        }
        float coords[3]={0,0,0},out=123;
        if(initBedrockCaveNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.pillars.pillar[3].amplitude=NAN;
        if(sampleBedrockCaveDensityModel(MCBE_1_18_30,&noise,coords,-64,200,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
        if(sampleBedrockCaveDensityModel(MCBE_1_18_30,&noise,coords,-64,199,&out)
            || sampleBedrockCaveDensityModel(MCBE_1_18_30,NULL,NULL,-64,-151,&out) || out!=-151) return 1;
    }
    for(size_t i=0;i<sizeof(pillarCombineFixtures)/sizeof(*pillarCombineFixtures);i++)
    {
        const PillarCombineFixture *f=pillarCombineFixtures+i; float out;
        if(combineBedrockPillarModel(MCBE_1_18_30,number(f->fields[0]),number(f->fields[1]),
            number(f->fields[2]),&out) || bits(out)!=f->output)
        { fprintf(stderr,"pillar arithmetic %zu differs\n",i); return 1; }
    }
    for(size_t i=0;i<sizeof(pillarFixtures)/sizeof(*pillarFixtures);i++)
    {
        const CaveRoughnessFixture *f=pillarFixtures+i;
        BedrockPillarNoise noise; float coords[3],out;
        for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
        if(initBedrockPillarNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockPillarModel(MCBE_1_18_30,&noise,coords,&out) || bits(out)!=f->output)
        { fprintf(stderr,"pillar sample %zu differs\n",i); return 1; }
    }
    {
        BedrockPillarNoise noise,saved; memset(&noise,0x5a,sizeof(noise)); saved=noise;
        float coords[3]={0,0,0},out=123;
        if(initBedrockPillarNoiseModel(-1,&noise,1)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
        if(initBedrockPillarNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.pillar[3].amplitude=NAN;
        if(sampleBedrockPillarModel(MCBE_1_18_30,&noise,coords,&out)!=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
    }
    for(size_t i=0;i<sizeof(caveBodyFixtures)/sizeof(*caveBodyFixtures);i++)
    {
        const CaveBodyFixture *f=caveBodyFixtures+i;
        BedrockCaveBodyNoise noise; float coords[3],out;
        for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
        if(initBedrockCaveBodyNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockCaveBodyNoiseModel(MCBE_1_18_30,&noise,f->field,coords,&out)
            || bits(out)!=f->output)
        { fprintf(stderr,"cave body %zu/%d differs\n",i,f->field); return 1; }
    }
    {
        BedrockCaveBodyNoise noise,saved; memset(&noise,0x5a,sizeof(noise)); saved=noise;
        float out=123,coords[3]={0,0,0};
        if(initBedrockCaveBodyNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
        if(initBedrockCaveBodyNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.cheese[13].amplitude=NAN;
        if(sampleBedrockCaveBodyNoiseModel(MCBE_1_18_30,&noise,BEDROCK_CAVE_CHEESE,coords,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockCaveBodyNoiseModel(MCBE_1_18_30,&noise,-1,coords,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for(size_t i=0;i<sizeof(spaghetti2DCombineFixtures)/sizeof(*spaghetti2DCombineFixtures);i++)
    {
        const Spaghetti2DCombineFixture *f=spaghetti2DCombineFixtures+i; float out;
        if(combineBedrockSpaghetti2DModel(MCBE_1_18_30,number(f->fields[0]),number(f->fields[1]),
            number(f->fields[2]),number(f->fields[3]),number(f->fields[4]),number(f->fields[5]),&out)
            || bits(out)!=f->output) { fprintf(stderr,"spaghetti2D arithmetic %zu differs\n",i); return 1; }
    }
    for(size_t i=0;i<sizeof(spaghetti2DFixtures)/sizeof(*spaghetti2DFixtures);i++)
    {
        const Spaghetti2DFixture *f=spaghetti2DFixtures+i;
        BedrockSpaghetti2DNoise noise; float coords[3],out;
        for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
        if(initBedrockSpaghetti2DNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockSpaghetti2DModel(MCBE_1_18_30,&noise,coords,number(f->base),&out)
            || bits(out)!=f->output) { fprintf(stderr,"spaghetti2D sample %zu differs\n",i); return 1; }
    }
    {
        BedrockSpaghetti2DNoise noise,saved; memset(&noise,0x5a,sizeof(noise)); saved=noise;
        float out=123,coords[3]={0,64,0};
        if(initBedrockSpaghetti2DNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
        if(initBedrockSpaghetti2DNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.fields[1][1].amplitude=NAN;
        if(sampleBedrockSpaghetti2DModel(MCBE_1_18_30,&noise,coords,-8,&out)!=BEDROCK_INVALID_ARGUMENT || out!=123) return 1;
        if(sampleBedrockSpaghetti2DModel(MCBE_1_18_30,&noise,coords,8,&out)) return 1;
    }
    for(size_t i=0;i<sizeof(spaghettiCombineFixtures)/sizeof(*spaghettiCombineFixtures);i++)
    {
        const SpaghettiCombineFixture *f=spaghettiCombineFixtures+i; float out;
        if(combineBedrockSpaghetti3DModel(MCBE_1_18_30,number(f->fields[0]),number(f->fields[1]),
            number(f->fields[2]),number(f->fields[3]),&out) || bits(out)!=f->output)
        { fprintf(stderr,"spaghetti3D arithmetic %zu differs\n",i); return 1; }
    }
    for(size_t i=0;i<sizeof(spaghetti3DFixtures)/sizeof(*spaghetti3DFixtures);i++)
    {
        const CaveRoughnessFixture *f=spaghetti3DFixtures+i;
        BedrockSpaghetti3DNoise noise; float coords[3],out;
        for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
        if(initBedrockSpaghetti3DNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockSpaghetti3DModel(MCBE_1_18_30,&noise,coords,&out) || bits(out)!=f->output)
        { fprintf(stderr,"spaghetti3D sample %zu differs\n",i); return 1; }
    }
    {
        BedrockSpaghetti3DNoise noise,saved; memset(&noise,0x5a,sizeof(noise)); saved=noise;
        float out=123,coords[3]={0,0,0};
        if(initBedrockSpaghetti3DNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
        if(initBedrockSpaghetti3DNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.fields[0][1].amplitude=NAN;
        if(sampleBedrockSpaghetti3DModel(MCBE_1_18_30,&noise,coords,&out)!=BEDROCK_INVALID_ARGUMENT
            || combineBedrockSpaghetti3DModel(MCBE_1_18_30,NAN,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for(size_t i=0;i<sizeof(caveRoughnessFixtures)/sizeof(*caveRoughnessFixtures);i++)
    {
        const CaveRoughnessFixture *f=caveRoughnessFixtures+i;
        BedrockCaveRoughnessNoise noise; float coords[3],out;
        for(int d=0;d<3;d++) coords[d]=number(f->coordinates[d]);
        if(initBedrockCaveRoughnessNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockCaveRoughnessModel(MCBE_1_18_30,&noise,coords,&out)
            || bits(out)!=f->output) { fprintf(stderr,"cave roughness %zu differs\n",i); return 1; }
    }
    {
        BedrockCaveRoughnessNoise noise,saved; memset(&noise,0x5a,sizeof(noise)); saved=noise;
        if(initBedrockCaveRoughnessNoiseModel(-1,&noise,1)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&saved,sizeof(noise))) return 1;
        if(initBedrockCaveRoughnessNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        float coords[3]={0,0,0},out=123;
        noise.fields[0][1].amplitude=NAN;
        if(sampleBedrockCaveRoughnessModel(MCBE_1_18_30,&noise,coords,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for(size_t i=0;i<sizeof(caveShapeFixtures)/sizeof(*caveShapeFixtures);i++)
    {
        const CaveShapeFixture *f=caveShapeFixtures+i;
        BedrockCaveTerms t={number(f->terms[0]),number(f->terms[1]),number(f->terms[2]),
            number(f->terms[3]),number(f->terms[4]),number(f->terms[5]),number(f->terms[6])};
        float out;
        if(shapeBedrockCaveDensityModel(MCBE_1_18_30,number(f->density),number(f->scale),&t,&out)
            || bits(out)!=f->output) { fprintf(stderr,"cave shape %zu differs\n",i); return 1; }
    }
    {
        float out=123; BedrockCaveTerms terms={0,0,0,NAN,NAN,NAN,NAN};
        if(shapeBedrockCaveDensityModel(-1,0,128,&terms,&out)!=BEDROCK_INVALID_ARGUMENT
            || shapeBedrockCaveDensityModel(MCBE_1_18_30,NAN,128,&terms,&out)!=BEDROCK_INVALID_ARGUMENT
            || shapeBedrockCaveDensityModel(MCBE_1_18_30,200,128,&terms,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
        if(shapeBedrockCaveDensityModel(MCBE_1_18_30,-151,NAN,NULL,&out) || out!=-151
            || shapeBedrockCaveDensityModel(MCBE_1_18_30,199,128,&terms,&out) || out!=0) return 1;
    }
    for(size_t i=0;i<sizeof(densityGridFixtures)/sizeof(*densityGridFixtures);i++)
    {
        const DensityGridFixture *f=densityGridFixtures+i;
        BedrockGenerator g; BedrockJaggedNoise jagged; SplineStack storage;
        BedrockBlendingNoise blending; BedrockTerrainNoise terrain;
        BedrockTerrainColumnGrid columns; BedrockTerrainDensityInputs inputs;
        BedrockTerrainColumnBlend blends[64]; float out[1025];
        Spline *sp=createBedrockJaggednessSplineModel(&storage);
        if(setupBedrockGenerator(&g,MCBE_1_18_30,0) || applyBedrockSeed(&g,DIM_OVERWORLD,f->seed)
            || initBedrockJaggedNoiseModel(MCBE_1_18_30,&jagged,f->seed)
            || initBedrockBlendingNoiseModel(MCBE_1_18_30,&blending,f->seed)
            || initBedrockTerrainNoiseModel(MCBE_1_18_30,&terrain,f->seed)) return 1;
        memset(blends,0,sizeof(blends));
        for(int j=0;j<64;j++)
        {
            static const float corners[8]={.25f,-.2f,1,.45f,3,.1f,5,1.5f};
            int x=f->x*4-2+j/8,z=f->z*4-2+j%8;
            blends[j].mode=j%4; blends[j].distance=(float)((j%5)*7);
            blends[j].height=63.75f+j; blends[j].heightBias=f->bias;
            blends[j].originQuartX=(x/4-(x%4<0))*4;
            blends[j].originQuartZ=(z/4-(z%4<0))*4;
            memcpy(blends[j].corners,corners,sizeof(corners));
        }
        if(sampleBedrockTerrainColumnGridModel(&g,&jagged,sp,f->x,f->z,
            f->mixed?blends:NULL,&blending,&columns))
        { fprintf(stderr,"column grid %zu failed\n",i); return 1; }
        if(columns.originQuartX!=f->x*4-2 || columns.originQuartZ!=f->z*4-2) return 1;
        for(int j=0;j<64;j++)
        {
            BedrockTerrainColumn *c=columns.columns+j;
            float values[10]={c->warpedX,c->warpedZ,c->continentalness,c->weirdness,c->erosion,
                c->offset,c->factor,c->jagged,c->temperature,c->humidity};
            for(int d=0;d<10;d++) if(bits(values[d])!=f->columns[j][d])
            { fprintf(stderr,"column grid %zu/%d/%d differs\n",i,j,d); return 1; }
        }
        if(sampleBedrockTerrainDensityInputsModel(MCBE_1_18_30,&terrain,f->x,f->z,f->bias,&inputs)
            || combineBedrockTerrainDensityGridModel(MCBE_1_18_30,&inputs,&columns,
                f->x,f->z,f->bias,out,1025)) return 1;
        for(int j=0;j<1025;j++) if(bits(out[j])!=f->density[j])
        { fprintf(stderr,"pre-cave grid %zu/%d differs\n",i,j); return 1; }
        // Late column/density errors must preserve complete outputs.
        BedrockTerrainColumnGrid saved=columns;
        blends[63].mode=-1;
        if(sampleBedrockTerrainColumnGridModel(&g,&jagged,sp,f->x,f->z,blends,&blending,&columns)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&columns,&saved,sizeof(columns))) return 1;
        float prior[1025]; memcpy(prior,out,sizeof(out)); inputs.selector[1024]=NAN;
        if(combineBedrockTerrainDensityGridModel(MCBE_1_18_30,&inputs,&columns,f->x,f->z,f->bias,out,1025)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,prior,sizeof(out))) return 1;
    }
    {
        BedrockGenerator g; BedrockJaggedNoise jagged; SplineStack storage;
        Spline *sp=createBedrockJaggednessSplineModel(&storage);
        if(setupBedrockGenerator(&g,MCBE_1_18_30,0)) return 1;
        uint64_t last=0; int initialized=0;
        for(size_t i=0;i<sizeof(terrainColumnFixtures)/sizeof(*terrainColumnFixtures);i++)
        {
            const TerrainColumnFixture *f=terrainColumnFixtures+i;
            if(!initialized || f->seed!=last)
            {
                if(applyBedrockSeed(&g,DIM_OVERWORLD,f->seed)
                    || initBedrockJaggedNoiseModel(MCBE_1_18_30,&jagged,f->seed)) return 1;
                last=f->seed; initialized=1;
            }
            BedrockTerrainColumn out;
            if(sampleBedrockTerrainColumnModel(&g,&jagged,sp,f->x,f->z,&out))
            { fprintf(stderr,"terrain column %zu failed\n",i); return 1; }
            float values[10]={out.warpedX,out.warpedZ,out.continentalness,out.weirdness,
                out.erosion,out.offset,out.factor,out.jagged,out.temperature,out.humidity};
            for(int d=0;d<10;d++) if(bits(values[d])!=f->output[d])
            { fprintf(stderr,"terrain column %zu/%d: %08x != %08x\n",i,d,bits(values[d]),f->output[d]); return 1; }
        }
        BedrockTerrainColumn out,saved;
        memset(&out,0x5a,sizeof(out)); saved=out;
        if(sampleBedrockTerrainColumnModel(&g,&jagged,sp,7500001,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&out,&saved,sizeof(out))) return 1;
        g.dimension=DIM_END;
        if(sampleBedrockTerrainColumnModel(&g,&jagged,sp,0,0,&out)!=BEDROCK_UNSUPPORTED
            || memcmp(&out,&saved,sizeof(out))) return 1;
    }
    for(size_t i=0;i<sizeof(jaggedFixtures)/sizeof(*jaggedFixtures);i++)
    {
        const JaggedFixture *f=jaggedFixtures+i;
        BedrockJaggedNoise noise; float out;
        if(initBedrockJaggedNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockJaggedContributionModel(MCBE_1_18_30,&noise,f->x,f->z,
                number(f->coefficient),&out) || bits(out)!=f->output)
        { fprintf(stderr,"jagged contribution %zu differs\n",i); return 1; }
    }
    {
        BedrockJaggedNoise noise,before;
        memset(&noise,0x5a,sizeof(noise)); before=noise;
        float out=123;
        if(initBedrockJaggedNoiseModel(-1,&noise,1)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&before,sizeof(noise))) return 1;
        if(initBedrockJaggedNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.octaves[31].amplitude=NAN;
        if(sampleBedrockJaggedContributionModel(MCBE_1_18_30,&noise,0,0,1,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockJaggedContributionModel(MCBE_1_18_30,&noise,0,0,NAN,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
        if(sampleBedrockJaggedContributionModel(MCBE_1_18_30,&noise,0,0,-1,&out)
            || bits(out)!=0) return 1; // disabled branch must not read noise
    }
    for(size_t i=0;i<sizeof(densityCombineFixtures)/sizeof(*densityCombineFixtures);i++)
    {
        const DensityCombineFixture *f=densityCombineFixtures+i;
        float fields[3],out;
        for(int d=0;d<3;d++) fields[d]=number(f->fields[d]);
        if(combineBedrockTerrainDensityModel(MCBE_1_18_30,number(f->grids[0]),
            number(f->grids[1]),number(f->grids[2]),f->y,fields,&out) || bits(out)!=f->output)
        { fprintf(stderr,"density combination %zu differs\n",i); return 1; }
    }
    for(size_t i=0;i<sizeof(densityInputsFixtures)/sizeof(*densityInputsFixtures);i++)
    {
        const DensityInputsFixture *f=densityInputsFixtures+i;
        BedrockTerrainNoise noise; BedrockTerrainDensityInputs out;
        if(initBedrockTerrainNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockTerrainDensityInputsModel(MCBE_1_18_30,&noise,f->x,f->z,f->bias,&out))
        { fprintf(stderr,"density inputs %zu failed\n",i); return 1; }
        for(int group=0;group<3;group++)
        {
            const float *actual=group==0?out.first:group==1?out.second:out.selector;
            const uint32_t *expected=group==0?f->first:group==1?f->second:f->selector;
            for(int k=0;k<1025;k++) if(bits(actual[k])!=expected[k])
            { fprintf(stderr,"density inputs %zu/%d/%d differ\n",i,group,k); return 1; }
        }
    }
    {
        float fields[3]={0,1,0},out=123;
        if(combineBedrockTerrainDensityModel(-1,0,0,0,0,fields,&out)!=BEDROCK_INVALID_ARGUMENT
            || combineBedrockTerrainDensityModel(MCBE_1_18_30,0,NAN,0,0,fields,&out)!=BEDROCK_INVALID_ARGUMENT
            || combineBedrockTerrainDensityModel(MCBE_1_18_30,0,0,0,INT32_MAX,fields,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
        BedrockTerrainNoise noise; BedrockTerrainDensityInputs actual,saved;
        memset(&actual,0x5a,sizeof(actual)); saved=actual;
        if(initBedrockTerrainNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        noise.second[15].permutation[256]^=1;
        if(sampleBedrockTerrainDensityInputsModel(MCBE_1_18_30,&noise,0,0,-64,&actual)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainDensityInputsModel(MCBE_1_18_30,&noise,1875001,0,-64,&actual)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&actual,&saved,sizeof(actual))) return 1;
    }
    {
        BedrockTerrainNoise noise,before;
        memset(&noise,0x5a,sizeof(noise)); before=noise;
        if(initBedrockTerrainNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&before,sizeof(noise))) return 1;
        if(initBedrockTerrainNoiseModel(MCBE_1_18_30,&noise,1)) return 1;
        float origin[3]={0,0,0},step[3]={1,.25f,1},out[4]={1,2,3,4};
        const float saved[4]={1,2,3,4}; int size[3]={1,2,2};
        if(sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,NULL,1,0,origin,size,step,out,4)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.first,16,-1,origin,size,step,out,4)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.first,16,17,origin,size,step,out,4)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.first,16,0,origin,size,step,out,3)!=BEDROCK_INVALID_ARGUMENT)
            return 1;
        noise.first[1].permutation[256]^=1; // error after octave zero succeeds
        if(sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.first,16,0,origin,size,step,out,4)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,saved,sizeof(out))) return 1;
        // A skipped invalid record must not be sampled or validated.
        noise.first[0].permutation[256]^=1;
        if(sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.first,16,2,origin,size,step,out,4)) return 1;
        if(sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,NULL,0,0,origin,size,step,out,4)) return 1;
        for(int k=0;k<4;k++) if(bits(out[k])!=0) return 1;
        float alias[4]={.25f,-.75f,1.5f,2},expected[4];
        if(sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.second,16,0,alias,size,step,expected,4)
            || sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,noise.second,16,0,alias,size,step,alias,4)
            || memcmp(alias,expected,sizeof(alias))) return 1;
    }
    for(size_t i=0;i<sizeof(terrainStateFixtures)/sizeof(*terrainStateFixtures);i++)
    {
        BedrockTerrainNoise noise;
        if(initBedrockTerrainNoiseModel(MCBE_1_18_30,&noise,terrainStateFixtures[i].seed)) return 1;
        uint64_t hash=UINT64_C(0xcbf29ce484222325);
        for(int group=0;group<3;group++)
        {
            const BedrockTerrainPerlin *records=group==0?noise.first:group==1?noise.second:noise.selector;
            for(int j=0;j<(group==2?8:16);j++)
            {
                const BedrockTerrainPerlin *p=records+j;
                for(int d=0;d<3;d++)
                {
                    uint32_t word=bits(p->offset[d]);
                    for(int b=0;b<4;b++) hash=(hash^((word>>(b*8))&255))*UINT64_C(0x100000001b3);
                }
                for(int k=0;k<512;k++) hash=(hash^p->permutation[k])*UINT64_C(0x100000001b3);
                unsigned tail[7]={p->quantizeY,p->initialY,p->use2D,0,0,0,0};
                if(bits(p->referenceY)!=0) return 1;
                for(int k=0;k<7;k++) hash=(hash^tail[k])*UINT64_C(0x100000001b3);
            }
        }
        if(hash!=terrainStateFixtures[i].hash)
        { fprintf(stderr,"terrain state %zu differs\n",i); return 1; }
    }
    for(size_t i=0;i<sizeof(terrainOctaveFixtures)/sizeof(*terrainOctaveFixtures);i++)
    {
        const TerrainOctaveFixture *f=terrainOctaveFixtures+i;
        BedrockTerrainNoise noise;
        if(initBedrockTerrainNoiseModel(MCBE_1_18_30,&noise,f->seed)) return 1;
        const BedrockTerrainPerlin *records=f->group==0?noise.first:f->group==1?noise.second:noise.selector;
        float origin[3],step[3],out[1025];
        for(int d=0;d<3;d++) { origin[d]=number(f->origin[d]); step[d]=number(f->step[d]); }
        for(int k=0;k<1025;k++) out[k]=NAN; // wrapper replaces existing data
        if(sampleBedrockTerrainOctaveGridModel(MCBE_1_18_30,records,f->group==2?8:16,
            f->skip,origin,f->size,step,out,1025))
        { fprintf(stderr,"terrain octave %zu failed\n",i); return 1; }
        size_t n=(size_t)f->size[0]*f->size[1]*f->size[2];
        for(size_t k=0;k<n;k++) if(bits(out[k])!=f->output[k])
        { fprintf(stderr,"terrain octave %zu/%zu differs: %08x != %08x\n",i,k,bits(out[k]),f->output[k]); return 1; }
    }
    {
        Xoroshiro rng={1,2}; BedrockTerrainPerlin p;
        if(initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,1,1,0,1)) return 1;
        float origin[3]={0,0,0},step[3]={1,.25f,1},out[4]={1,2,3,4};
        int size[3]={1,2,2};
        const float before[4]={1,2,3,4};
        if(addBedrockTerrainPerlinGridModel(-1,&p,origin,size,step,1,out,4)!=BEDROCK_INVALID_ARGUMENT
            || addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,size,step,0,out,4)!=BEDROCK_INVALID_ARGUMENT
            || addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,size,step,1,out,3)!=BEDROCK_INVALID_ARGUMENT)
            return 1;
        step[1]=0;
        if(addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,size,step,1,out,4)!=BEDROCK_INVALID_ARGUMENT) return 1;
        step[1]=.25f;
        p.permutation[256]^=1;
        if(addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,size,step,1,out,4)!=BEDROCK_INVALID_ARGUMENT) return 1;
        p.permutation[256]^=1;
        // A failure after earlier cells were calculated must remain atomic.
        origin[2]=3.0e38f; step[2]=2;
        if(addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,size,step,1,out,4)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,before,sizeof(out))) return 1;
        origin[2]=0; step[2]=1;
        out[3]=NAN;
        uint32_t saved[4]; memcpy(saved,out,sizeof(saved));
        if(addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,size,step,1,out,4)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,saved,sizeof(out))) return 1;
        // Read-only input arrays may share the output allocation.
        float alias[4]={.25f,-.75f,1.5f,2},expected[4];
        memcpy(expected,alias,sizeof(alias));
        if(addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,alias,size,step,1,expected,4)
            || addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,alias,size,step,1,alias,4)
            || memcmp(alias,expected,sizeof(alias))) return 1;
    }
    for(size_t i=0;i<sizeof(terrainGridFixtures)/sizeof(*terrainGridFixtures);i++)
    {
        const TerrainGridFixture *f=terrainGridFixtures+i;
        Xoroshiro rng={f->state[0],f->state[1]};
        BedrockTerrainPerlin p;
        float origin[3],step[3],out[30];
        if(initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,
            f->flags[0],f->flags[1],number(f->reference),f->flags[2])) return 1;
        for(int d=0;d<3;d++)
        { p.offset[d]=number(f->offsets[d]); origin[d]=number(f->origin[d]); step[d]=number(f->step[d]); }
        size_t n=(size_t)f->size[0]*f->size[1]*f->size[2];
        for(size_t j=0;j<n;j++) out[j]=number(f->initial[j]);
        if(addBedrockTerrainPerlinGridModel(MCBE_1_18_30,&p,origin,f->size,step,
            number(f->frequency),out,30))
        { fprintf(stderr,"terrain grid %zu failed\n",i); return 1; }
        for(size_t j=0;j<n;j++) if(bits(out[j])!=f->output[j])
        { fprintf(stderr,"terrain grid %zu/%zu: %08x != %08x\n",i,j,bits(out[j]),f->output[j]); return 1; }
    }
    for(size_t i=0;i<sizeof(terrainPerlinInitFixtures)/sizeof(*terrainPerlinInitFixtures);i++)
    {
        const TerrainPerlinInitFixture *f=terrainPerlinInitFixtures+i;
        for(int config=0;config<8;config++)
        {
            Xoroshiro rng={f->state[0],f->state[1]};
            BedrockTerrainPerlin p;
            float reference=(config&1)?-3.25f:0;
            if(initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,
                config&1,(config>>1)&1,reference,(config>>2)&1)
                || rng.lo!=f->state[2] || rng.hi!=f->state[3]
                || p.quantizeY!=(config&1) || p.initialY!=((config>>1)&1)
                || p.use2D!=((config>>2)&1) || bits(p.referenceY)!=bits(reference)
                || memcmp(p.permutation,f->permutation,256)
                || memcmp(p.permutation+256,f->permutation,256))
            { fprintf(stderr,"terrain Perlin init %zu/%d differs\n",i,config); return 1; }
            for(int d=0;d<3;d++) if(bits(p.offset[d])!=f->offsets[d])
            { fprintf(stderr,"terrain Perlin offset %zu/%d differs\n",i,d); return 1; }
        }
    }
    {
        BedrockTerrainPerlin p,before;
        memset(&p,0x5a,sizeof(p)); before=p;
        Xoroshiro rng={1,2};
        if(initBedrockTerrainPerlinModel(-1,&p,&rng,1,1,0,1)!=BEDROCK_INVALID_ARGUMENT
            || initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,2,1,0,1)!=BEDROCK_INVALID_ARGUMENT
            || initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,1,-1,0,1)!=BEDROCK_INVALID_ARGUMENT
            || initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,1,1,NAN,1)!=BEDROCK_INVALID_ARGUMENT
            || initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,1,1,0,2)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&p,&before,sizeof(p)) || rng.lo!=1 || rng.hi!=2)
            return 1;
        rng.lo=rng.hi=0;
        if(initBedrockTerrainPerlinModel(MCBE_1_18_30,&p,&rng,1,1,0,1)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&p,&before,sizeof(p)) || rng.lo || rng.hi) return 1;
    }
    for(size_t i=0;i<sizeof(densityBlendFixtures)/sizeof(*densityBlendFixtures);i++)
    {
        const DensityBlendFixture *f=densityBlendFixtures+i;
        float out;
        if(blendBedrockCachedDensityModel(MCBE_1_18_30,number(f->density),
            number(f->distance),number(f->cached),&out) || bits(out)!=f->output)
        { fprintf(stderr,"density blend %zu differs\n",i); return 1; }
    }
    {
        float out=123;
        if(blendBedrockCachedDensityModel(-1,0,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || blendBedrockCachedDensityModel(MCBE_1_18_30,NAN,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || blendBedrockCachedDensityModel(MCBE_1_18_30,0,INFINITY,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || blendBedrockCachedDensityModel(MCBE_1_18_30,0,0,NAN,&out)!=BEDROCK_INVALID_ARGUMENT
            || blendBedrockCachedDensityModel(MCBE_1_18_30,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for(size_t i=0;i<sizeof(patchApplyFixtures)/sizeof(*patchApplyFixtures);i++)
    {
        const PatchApplyFixture *f=patchApplyFixtures+i;
        BedrockBlendingNoise noise;
        float corners[8]={.25f,-.2f,1,.45f,3,.1f,5,1.5f},p[3],out[3];
        if(initBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,f->seed)) return 1;
        for(int d=0;d<3;d++) p[d]=number(f->parameters[d]);
        if(applyBedrockLegacyTerrainPatchModel(MCBE_1_18_30,f->hasPatch?&noise:NULL,
            p,f->hasPatch?corners:NULL,f->x,f->z,f->ox,f->oz,-64,out)) return 1;
        for(int d=0;d<3;d++) if(bits(out[d])!=f->output[d])
        {
            fprintf(stderr,"patch apply %zu axis %d: %08x != %08x\n",i,d,
                bits(out[d]),f->output[d]); return 1;
        }
        if(applyBedrockLegacyTerrainPatchModel(MCBE_1_18_30,&noise,p,
            f->hasPatch?corners:NULL,f->x,f->z,f->ox,f->oz,-64,p)) return 1;
        for(int d=0;d<3;d++) if(bits(p[d])!=f->output[d]) return 1;
    }
    {
        float p[3]={0,600,0},c[8]={0},out[3]={123,456,789},before[3];
        BedrockBlendingNoise noise;
        initBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,1);
        memcpy(before,out,sizeof(out));
        if(applyBedrockLegacyTerrainPatchModel(-1,NULL,p,NULL,0,0,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || applyBedrockLegacyTerrainPatchModel(MCBE_1_18_30,NULL,p,c,0,0,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || applyBedrockLegacyTerrainPatchModel(MCBE_1_18_30,&noise,p,c,0,0,1,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || applyBedrockLegacyTerrainPatchModel(MCBE_1_18_30,NULL,p,NULL,7500033,0,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,before,sizeof(out))) return 1;
    }
    for(size_t i=0;i<sizeof(patchConvertFixtures)/sizeof(*patchConvertFixtures);i++)
    {
        const PatchConvertFixture *f=patchConvertFixtures+i;
        float p[3],sample[2],out[3];
        for(int d=0;d<3;d++) p[d]=number(f->parameters[d]);
        for(int d=0;d<2;d++) sample[d]=number(f->sample[d]);
        if(convertBedrockTerrainPatchModel(MCBE_1_18_30,p,sample,f->bias,out)) return 1;
        for(int d=0;d<3;d++) if(bits(out[d])!=f->output[d])
        {
            fprintf(stderr,"patch conversion %zu axis %d: %08x != %08x\n",i,d,
                bits(out[d]),f->output[d]); return 1;
        }
        if(convertBedrockTerrainPatchModel(MCBE_1_18_30,p,sample,f->bias,p)) return 1;
        for(int d=0;d<3;d++) if(bits(p[d])!=f->output[d]) return 1;
    }
    {
        float p[3]={0,600,0},s[2]={0,.5f},out[3]={123,456,789},before[3];
        memcpy(before,out,sizeof(out));
        if(convertBedrockTerrainPatchModel(-1,p,s,0,out)!=BEDROCK_INVALID_ARGUMENT
            || convertBedrockTerrainPatchModel(MCBE_1_18_30,NULL,s,0,out)!=BEDROCK_INVALID_ARGUMENT
            || convertBedrockTerrainPatchModel(MCBE_1_18_30,p,NULL,0,out)!=BEDROCK_INVALID_ARGUMENT
            || convertBedrockTerrainPatchModel(MCBE_1_18_30,p,s,0,NULL)!=BEDROCK_INVALID_ARGUMENT)
            return 1;
        s[1]=1.1f;
        if(convertBedrockTerrainPatchModel(MCBE_1_18_30,p,s,0,out)!=BEDROCK_INVALID_ARGUMENT) return 1;
        s[1]=.5f;s[0]=2147483648.0f;
        if(convertBedrockTerrainPatchModel(MCBE_1_18_30,p,s,0,out)!=BEDROCK_INVALID_ARGUMENT) return 1;
        s[0]=0;p[0]=NAN;
        if(convertBedrockTerrainPatchModel(MCBE_1_18_30,p,s,0,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,before,sizeof(out))) return 1;
    }
    for(size_t i=0;i<sizeof(patchBuildFixtures)/sizeof(*patchBuildFixtures);i++)
    {
        const PatchBuildFixture *f=patchBuildFixtures+i;
        float heights[121],corners[8]; int found=-1;
        for(int j=0;j<121;j++) heights[j]=number(f->heights[j]);
        if(buildBedrockTerrainPatchModel(MCBE_1_18_30,heights,f->present,corners,&found)
            || found!=f->found) return 1;
        for(int c=0;c<8;c++) if(bits(corners[c])!=f->corners[c])
        {
            fprintf(stderr,"patch build %zu corner %d: %08x != %08x\n",i,c,
                bits(corners[c]),f->corners[c]); return 1;
        }
    }
    {
        float heights[121]={0},out[8]={123},before[8];
        uint8_t present[121]={0}; int found=7;
        memcpy(before,out,sizeof(out)); present[60]=1; heights[60]=NAN;
        if(buildBedrockTerrainPatchModel(MCBE_1_18_30,heights,present,out,&found)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,before,sizeof(out)) || found!=7
            || buildBedrockTerrainPatchModel(-1,heights,present,out,&found)!=BEDROCK_INVALID_ARGUMENT
            || buildBedrockTerrainPatchModel(MCBE_1_18_30,NULL,present,out,&found)!=BEDROCK_INVALID_ARGUMENT
            || buildBedrockTerrainPatchModel(MCBE_1_18_30,heights,NULL,out,&found)!=BEDROCK_INVALID_ARGUMENT
            || buildBedrockTerrainPatchModel(MCBE_1_18_30,heights,present,NULL,&found)!=BEDROCK_INVALID_ARGUMENT
            || buildBedrockTerrainPatchModel(MCBE_1_18_30,heights,present,out,NULL)!=BEDROCK_INVALID_ARGUMENT)
            return 1;
    }
    {
        uint8_t ids[256]={0},present[3]={1,1,1};
        float properties[3]={16777216,1,-16777216},height=123;
        // Native sequential binary32 addition loses the middle unit;
        // reordering or accumulating in double would produce 1/256 instead.
        ids[0]=0; ids[1]=1; ids[2]=2;
        for(int i=3;i<256;i++) ids[i]=255;
        if(getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,present,3,&height)
            || bits(height)!=bits(0)) return 1;
        ids[1]=2; ids[2]=1;
        if(getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,present,3,&height)
            || bits(height)!=bits(.00390625f)) return 1;
        present[0]=present[2]=0;
        properties[0]=NAN; properties[2]=INFINITY;
        if(getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,present,3,&height)
            || bits(height)!=bits(.00390625f)) return 1;
        if(getBedrockStoredHeightModel(MCBE_1_18_30,ids,NULL,NULL,0,&height)
            || bits(height)!=bits(0)) return 1;
        height=123;
        if(getBedrockStoredHeightModel(-1,ids,properties,present,3,&height)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockStoredHeightModel(MCBE_1_18_30,NULL,properties,present,3,&height)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockStoredHeightModel(MCBE_1_18_30,ids,NULL,present,3,&height)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,NULL,3,&height)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,present,257,&height)!=BEDROCK_INVALID_ARGUMENT
            || getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,present,3,NULL)!=BEDROCK_INVALID_ARGUMENT
            || height!=123) return 1;
        present[0]=1;
        if(getBedrockStoredHeightModel(MCBE_1_18_30,ids,properties,present,3,&height)!=BEDROCK_INVALID_ARGUMENT
            || height!=123) return 1;
    }
    {
        BedrockBlendingNoise noise,before;
        memset(&noise,0x5a,sizeof(noise)); before=noise;
        float out=123;
        if(initBedrockBlendingNoiseModel(-1,&noise,0)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(&noise,&before,sizeof(noise))
            || initBedrockBlendingNoiseModel(MCBE_1_18_30,NULL,0)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockBlendingNoiseModel(-1,&noise,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockBlendingNoiseModel(MCBE_1_18_30,NULL,0,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,NAN,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,0,INFINITY,&out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,30000002,0,&out)!=BEDROCK_INVALID_ARGUMENT
            || out!=123) return 1;
    }
    for(size_t i=0;i<sizeof(blendingStateFixtures)/sizeof(*blendingStateFixtures);i++)
    {
        BedrockBlendingNoise noise;
        if(initBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,blendingStateFixtures[i].seed)) return 1;
        uint64_t hash=UINT64_C(14695981039346656037);
        for(int o=0;o<8;o++) for(int j=0;j<256;j++)
            hash=(hash^noise.permutation[o][j])*UINT64_C(1099511628211);
        if(hash!=blendingStateFixtures[i].hash) return 1;
    }
    for(size_t i=0;i<sizeof(blendingNoiseFixtures)/sizeof(*blendingNoiseFixtures);i++)
    {
        const BlendingNoiseFixture *f=blendingNoiseFixtures+i;
        BedrockBlendingNoise noise;
        float out;
        if(initBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,f->seed)
            || sampleBedrockBlendingNoiseModel(MCBE_1_18_30,&noise,
                number(f->x),number(f->z),&out)) return 1;
        if(bits(out)!=f->value)
        {
            fprintf(stderr,"simplex case %zu: %08x != %08x\n",i,bits(out),f->value);
            return 1;
        }
    }
    for(size_t i=0;i<sizeof(patchFixtures)/sizeof(*patchFixtures);i++)
    {
        const PatchFixture *f=patchFixtures+i;
        float corners[8],out[2];
        for(int d=0;d<8;d++) corners[d]=number(f->corners[d]);
        if(sampleBedrockTerrainPatchModel(MCBE_1_18_30,corners,f->x,f->z,
            number(f->perturbation),out)!=BEDROCK_OK) return 1;
        for(int d=0;d<2;d++) if(bits(out[d])!=f->output[d])
        {
            fprintf(stderr,"patch case %zu axis %d: %08x != %08x\n",
                i,d,bits(out[d]),f->output[d]);
            return 1;
        }
        if(sampleBedrockTerrainPatchModel(MCBE_1_18_30,corners,f->x,f->z,
            number(f->perturbation),corners)!=BEDROCK_OK) return 1;
        for(int d=0;d<2;d++) if(bits(corners[d])!=f->output[d]) return 1;
    }
    {
        float c[8]={0},out[2]={123,456},before[2]={123,456};
        if(sampleBedrockTerrainPatchModel(-1,c,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainPatchModel(MCBE_1_18_30,NULL,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainPatchModel(MCBE_1_18_30,c,0,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainPatchModel(MCBE_1_18_30,c,-1,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainPatchModel(MCBE_1_18_30,c,0,4,0,out)!=BEDROCK_INVALID_ARGUMENT
            || sampleBedrockTerrainPatchModel(MCBE_1_18_30,c,0,0,NAN,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,before,sizeof(out))) return 1;
        c[7]=INFINITY;
        if(sampleBedrockTerrainPatchModel(MCBE_1_18_30,c,0,0,0,out)!=BEDROCK_INVALID_ARGUMENT
            || memcmp(out,before,sizeof(out))) return 1;
    }
    for(size_t i=0;i<sizeof(blendFixtures)/sizeof(*blendFixtures);i++)
    {
        const BlendFixture *f=blendFixtures+i;
        float p[3],out[3];
        for(int d=0;d<3;d++) p[d]=number(f->parameters[d]);
        if(blendBedrockTerrainParametersModel(MCBE_1_18_30,p,
            number(f->weight),number(f->height),out)!=BEDROCK_OK) return 1;
        for(int d=0;d<3;d++) if(bits(out[d])!=f->output[d])
        {
            fprintf(stderr,"blend case %zu axis %d differs: %08x != %08x\n",
                i,d,bits(out[d]),f->output[d]);
            return 1;
        }
        if(blendBedrockTerrainParametersModel(MCBE_1_18_30,p,
            number(f->weight),number(f->height),p)!=BEDROCK_OK) return 1;
        for(int d=0;d<3;d++) if(bits(p[d])!=f->output[d]) return 1;
    }
    float p[3]={0,1280,0},out[3]={123,456,789};
    const float before[3]={123,456,789};
    if(blendBedrockTerrainParametersModel(-1,p,0,0,out)!=BEDROCK_INVALID_ARGUMENT
        || blendBedrockTerrainParametersModel(MCBE_1_18_30,NULL,0,0,out)!=BEDROCK_INVALID_ARGUMENT
        || blendBedrockTerrainParametersModel(MCBE_1_18_30,p,0,0,NULL)!=BEDROCK_INVALID_ARGUMENT
        || blendBedrockTerrainParametersModel(MCBE_1_18_30,p,NAN,0,out)!=BEDROCK_INVALID_ARGUMENT
        || blendBedrockTerrainParametersModel(MCBE_1_18_30,p,0,INFINITY,out)!=BEDROCK_INVALID_ARGUMENT
        || blendBedrockTerrainParametersModel(MCBE_1_18_30,p,0,2147483648.0f,out)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(before,out,sizeof(out))) return 1;
    p[1]=NAN;
    if(blendBedrockTerrainParametersModel(MCBE_1_18_30,p,0,0,out)!=BEDROCK_INVALID_ARGUMENT
        || memcmp(before,out,sizeof(out))) return 1;
    puts("6 simplex states, 72 simplex, 264 blend and 448 patch vectors passed");
    return 0;
}
