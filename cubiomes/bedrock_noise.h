#ifndef BEDROCK_NOISE_H_
#define BEDROCK_NOISE_H_

#include "bedrock.h"
#include "bedrock_rng.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Native-derived float32 Perlin math (0x3052d80/0x3052e80), and the octave /
 * double-Perlin composition used by 0x3053db0 and its callers. Input noise
 * objects supply EXISTING permutation/offset/coefficient state. This does not
 * establish native seed initialization, octave configuration or biome parity.
 * Offsets and coefficients are rounded to native float precision. Interpolation
 * order is X,Y,Z. No Java y-amplitude adjustment or precision wrapping.
 * Finite inputs and offsets must sum into the native signed-32-bit floor
 * domain. Octave counts 0..64; nonempty arrays must be valid. Native disabled
 * octaves are represented by zero amplitude. Errors preserve *value.
 */
int sampleBedrockPerlinFloatModel(int release, const PerlinNoise *noise,
    float x, float y, float z, float *value);
int sampleBedrockDoublePerlinFloatModel(int release, const DoublePerlinNoise *noise,
    float x, float y, float z, float *value);

/* Native 0x3052c90 Perlin construction from an already selected xoroshiro
 * stream. Three nextDouble()*256 offsets rounded to float, then 256 bounded
 * shuffle draws (including bound 1). Existing rng.h xoroshiro draw math matches
 * native 0x3219460/0x3219610. Rejects the forbidden all-zero stream state.
 * Errors preserve noise/RNG. This alone does not derive a stream from a seed.
 */
int initBedrockPerlinFloatModel(int release, PerlinNoise *noise, Xoroshiro *rng);

/* Legacy terrain-grid record (0x304ed20/0x304edf0), represented independently
 * of native memory layout. Three nextFloat()*256 offsets, then 256 shrinking-
 * bound draws, including bound 1. The second permutation half is duplicated.
 * Flags correspond to native +0x80c/+0x80d/+0x814; referenceY to +0x810.
 * This initializes state only; modern point sampling does not reproduce the
 * grid kernel's vertical cache/quantization or its separate 2D branch.
 * Boolean flags and finite referenceY required; errors preserve state/RNG.
 */
typedef struct BedrockTerrainPerlin {
    float offset[3];
    uint8_t permutation[512];
    uint8_t quantizeY, initialY, use2D;
    float referenceY;
} BedrockTerrainPerlin;
int initBedrockTerrainPerlinModel(int release, BedrockTerrainPerlin *noise,
    Xoroshiro *rng, int quantizeY, int initialY, float referenceY, int use2D);

/* Native legacy terrain grid kernel 0x304f100. Adds sample/frequency to each
 * existing output, in X,Z,Y order (Y contiguous). Positive sizes and sufficient
 * capacity required. Inputs/derived coordinates must be finite. Native SSE
 * signed-int32 conversion overflow uses its INT32_MIN sentinel and leaves
 * the floor float unchanged (zero fraction, masked cell zero). Quantized
 * general path requires positive stepY and finite fracY/stepY.
 * Permutation must be a duplicated bijection.
 * Output may alias input state/arrays; errors preserve output. Allocation can
 * fail with BEDROCK_INVALID_ARGUMENT. No octave accumulation/seed selection.
 */
int addBedrockTerrainPerlinGridModel(int release,
    const BedrockTerrainPerlin *noise, const float origin[3],
    const int size[3], const float step[3], float frequency,
    float *output, size_t capacity);

/* Native 0x30500d0: clears the volume, skips leading records, samples the
 * remaining records with frequency 2^-index and steps scaled by frequency.
 * Explicit count 0..64, skip 0..count; records required for nonempty sampling.
 * Same coordinate/error rules as the kernel, including atomic output and
 * aliasing support. A fully skipped/empty array produces positive zeroes.
 */
int sampleBedrockTerrainOctaveGridModel(int release,
    const BedrockTerrainPerlin *records, int count, int skip,
    const float origin[3], const int size[3], const float step[3],
    float *output, size_t capacity);

/* Named minecraft:terrain stream and native 16/16/8 construction (0x304fb50).
 * Portable pointer-free state: first[16], second[16], selector[8] share one
 * sequential RNG. All records use flags 1/1/1 and referenceY zero.
 * No cave, surface, blending-state or full density assembly is implied.
 */
typedef struct BedrockTerrainNoise {
    BedrockTerrainPerlin first[16], second[16], selector[8];
} BedrockTerrainNoise;
int initBedrockTerrainNoiseModel(int release, BedrockTerrainNoise *noise,
    uint64_t worldSeed);

/* Native named minecraft:jagged DoublePerlin: two banks, octave -16..-1,
 * all amplitudes one. Pointer-free owned state, separate from climate state.
 * Contribution (33ad920) takes an explicit spline coefficient: <=0 returns
 * zero without sampling; otherwise sample at original quart coordinates*6000,
 * halve the coefficient for nonpositive noise, then multiply. Does not derive
 * the jaggedness spline coefficient or apply terrain blending. Sampling still
 * inherits the modern point-Perlin int32 floor guard: some large quart inputs
 * fail after multiplying by6000 and octave frequency. Errors preserve output.
 */
typedef struct BedrockJaggedNoise { PerlinNoise octaves[32]; } BedrockJaggedNoise;
int initBedrockJaggedNoiseModel(int release, BedrockJaggedNoise *noise,
    uint64_t worldSeed);
int sampleBedrockJaggedContributionModel(int release,
    const BedrockJaggedNoise *noise, int quartX, int quartZ,
    float coefficient, float *output);

/* Native 33ad300 unblended 40-byte column, represented as ten float fields.
 * Requires seeded Overworld generator plus jagged noise/graph initialized for
 * that seed. Original quart coords select jagged noise; warped coords select
 * climate. No cache/provider lookup or33547b0 blending is applied here.
 * Inherits modern point-Perlin coordinate guards; errors preserve output.
 */
typedef struct BedrockTerrainColumn {
    float warpedX,warpedZ,continentalness,weirdness,erosion;
    float offset,factor,jagged,temperature,humidity;
} BedrockTerrainColumn;
int sampleBedrockTerrainColumnModel(const BedrockGenerator *g,
    const BedrockJaggedNoise *jaggedNoise, const Spline *jaggedSpline,
    int quartX, int quartZ, BedrockTerrainColumn *output);

enum BedrockTerrainColumnBlendMode {
    BEDROCK_COLUMN_CONTEXT_ABSENT, // +c40 context path, no stored entry
    BEDROCK_COLUMN_CONTEXT_CACHED,
    BEDROCK_COLUMN_LEGACY_ABSENT, // +c38/provider path, no patch
    BEDROCK_COLUMN_LEGACY_PATCH,
};
typedef struct BedrockTerrainColumnBlend {
    int mode;
    float distance,height; // cached context entry
    float corners[8]; // legacy patch, distance/height pairs
    int originQuartX,originQuartZ;
    int16_t heightBias;
} BedrockTerrainColumnBlend;
typedef struct BedrockTerrainColumnGrid {
    int originQuartX,originQuartZ;
    BedrockTerrainColumn columns[64]; // X outer, Z inner
} BedrockTerrainColumnGrid;
/* Native3354d20 grid, quart origin chunk*4-2 and 8x8 records. Optional blends
 * contains64 explicit dispatcher inputs in grid order. NULL means context-
 * absent copy behavior, not a claim that actual world blending is absent.
 * Legacy patch mode additionally requires initialized blendingNoise.
 * No provider/storage inference. Errors preserve output, including late errors.
 */
typedef struct BedrockBlendingNoise { uint8_t permutation[8][256]; } BedrockBlendingNoise;
/* Four sequential simplex octaves from minecraft:surface. The native surface
 * grid uses X/Y offsets, not X/Z. Grid index z*16+x, block origins chunk*16,
 * scale .125 halved per octave, amplitude .55/frequency; no normalization.
 * This is surface-rule input noise, not completed surface block placement.
 */
typedef struct BedrockSurfaceNoise {
    float offsets[4][3];
    uint8_t permutation[4][256];
} BedrockSurfaceNoise;
int initBedrockSurfaceNoiseModel(int release, BedrockSurfaceNoise *noise, uint64_t worldSeed);
int sampleBedrockSurfaceGridModel(int release, const BedrockSurfaceNoise *noise,
    int chunkX, int chunkZ, float output[256]);
/* Explicit native309c880 column replacement. State IDs index the caller's
 * registry facts; type is the native registry-handle RVA (not a palette ID).
 * materialKind/aboveGapFlag/variant are native object+d8 kind/+8 flag and
 * 300a7e0 state variant. Registry/provider discovery is outside this model.
 */
typedef struct BedrockSurfaceBlockFacts {
    uint32_t type;
    int materialKind,variant;
    uint8_t aboveGapFlag;
} BedrockSurfaceBlockFacts;
/* Vanilla block-type facts for the terrain states, all installed biome surface
 * material names, and bedrock/sandstone/red_sandstone/waterlily/packed_ice/end_stone/soul_sand. Optional minecraft:
 * prefix. sandVariant is explicit: 0=normal, 1=red; all other types require0.
 * This resolves type/material facts, not state properties or runtime palettes.
 * Unknown names return UNSUPPORTED; argument errors preserve output.
 */
int getBedrockSurfaceTypeFactsModel(int release, const char *name, int sandVariant,
    BedrockSurfaceBlockFacts *output);
typedef struct BedrockSurfaceMaterials { uint32_t states[5]; int depth; } BedrockSurfaceMaterials;
/* Factual vanilla1.18.30 biome asset parameters. Material order is top, mid,
 * sea floor, foundation, sea. Immutable names/canonical JSON states have
 * static lifetime. Presence of these parameters does not select a builder:
 * biome flags may select a specialized surface implementation instead.
 */
typedef struct BedrockSurfaceMaterialName { const char *name,*statesJson; } BedrockSurfaceMaterialName;
typedef struct BedrockSurfaceParameters {
    const char *biome;
    int seaFloorDepth;
    BedrockSurfaceMaterialName materials[5];
} BedrockSurfaceParameters;
typedef struct BedrockMesaSurfaceParameters {
    BedrockSurfaceParameters surface;
    BedrockSurfaceMaterialName clay,hardClay;
    int brycePillars,hasForest;
} BedrockMesaSurfaceParameters;
typedef struct BedrockMesaSurfaceMaterials {
    BedrockSurfaceMaterials surface;
    uint32_t clay,hardClay;
    int brycePillars,hasForest;
} BedrockMesaSurfaceMaterials;
/* Installed component facts, independent of runtime overrides/version choice.
 * Identifier accepts optional minecraft: prefix. Atomic errors.
 */
int getBedrockMesaSurfaceParametersModel(int release,const char *biome,BedrockMesaSurfaceParameters *output);
/* Accepts asset identifier with optional minecraft: prefix. Unsupported when
 * no explicit surface_parameters record is available; atomic output errors.
 */
int getBedrockSurfaceParametersModel(int release, const char *biome, BedrockSurfaceParameters *output);
typedef struct BedrockSurfaceNamedState {
    BedrockSurfaceMaterialName material;
    uint32_t state;
} BedrockSurfaceNamedState;
/* Canonical exact name/state JSON matching, like ordinary surface binding.
 * Colors/grass/dirt variants and block facts are resolved separately.
 */
int bindBedrockMesaSurfaceMaterialsModel(int release,const BedrockMesaSurfaceParameters *parameters,
    const BedrockSurfaceNamedState *states,size_t count,BedrockMesaSurfaceMaterials *output);
/* Strict canonical state references: {} for vanilla defaults, sand_type
 * normal/red on sand, stone_type granite on stone, dirt_type normal/coarse
 * on dirt, or the 16 native color names on stained_hardened_clay (including
 * silver, not light_gray). Other properties are
 * UNSUPPORTED. Optional minecraft: prefix; atomic output errors.
 */
int getBedrockSurfaceStateFactsModel(int release, const BedrockSurfaceMaterialName *material,
    BedrockSurfaceBlockFacts *output);
typedef struct BedrockSurfaceRegistryBindings {
    uint32_t globals[7]; /* air, water, ice, sandstone, red_sandstone, sand, gravel */
    uint32_t floorState;
} BedrockSurfaceRegistryBindings;
/* Bind a dense caller-owned symbolic registry. Tokens must be a permutation
 * of 0..count-1; facts[count] is indexed by token, regardless of entry order.
 * Requires default {} references for all seven globals and bedrock. Rejects
 * duplicate state identities (including normal sand vs default sand), duplicate
 * tokens, holes and unsupported properties/types. This binds symbolic tokens,
 * not runtime palettes. Atomic facts/bindings errors; outputs must be disjoint.
 */
int bindBedrockSurfaceRegistryModel(int release, const BedrockSurfaceNamedState *states,
    size_t count, BedrockSurfaceBlockFacts *facts, BedrockSurfaceRegistryBindings *bindings);
/* Bind explicit vanilla asset parameters to caller-owned state tokens, matching
 * material name (optional minecraft: prefix) and canonical properties JSON. Missing states return
 * UNSUPPORTED; conflicting matches/invalid tokens return INVALID_ARGUMENT.
 * No default-state substitution. Atomic output; registry discovery remains
 * separate. Result order matches the five material slots of the column model.
 */
int bindBedrockSurfaceMaterialsModel(int release, const BedrockSurfaceParameters *parameters,
    const BedrockSurfaceNamedState *states, size_t count, BedrockSurfaceMaterials *output);
/* Resolve installed biome component selection and bind its ordinary surface
 * materials. Applicable to default/swamp/frozen and Mesa asset definitions;
 * capped, End, absent/custom parameters and runtime pack overrides require
 * separate handling. Atomic outputs. */
int prepareBedrockSurfaceAssetModel(int release,const char *biome,int mesa118,
    const BedrockSurfaceNamedState *states,size_t count,int *builder,
    BedrockSurfaceMaterials *materials);
typedef struct BedrockSurfaceAdjustment {
    int minY,maxY;
    uint32_t states[5]; /* UINT32_MAX = native null/no override */
} BedrockSurfaceAdjustment;
typedef struct BedrockSurfaceAdjustmentRule {
    const char *biome;
    float frequency,noiseMin,noiseMax;
    int heightKind; /* 0 = unrestricted, 1 = sea level - 3 through + 2 */
    BedrockSurfaceMaterialName materials[5]; /* null name = absent */
} BedrockSurfaceAdjustmentRule;
/* Installed vanilla rules, in asset order. The returned immutable array is
 * library-owned; zero rules for an unknown or unadjusted biome is success. */
int getBedrockSurfaceAdjustmentRulesModel(int release,const char *biome,
    const BedrockSurfaceAdjustmentRule **rules,size_t *count);
/* Native builder's initial ordered fold at the top of the buffer. Intervals
 * with minY > maxY never match; UINT32_MAX means no override. Output may
 * alias base. The resulting materials are passed to the column model. */
int foldBedrockSurfaceAdjustmentsModel(int release,const BedrockSurfaceMaterials *base,
    const BedrockSurfaceAdjustment *adjustments,size_t count,int bufferHeight,
    size_t stateCount,BedrockSurfaceMaterials *output);

typedef struct BedrockSurfaceBuilderCandidate {
    uint64_t builder; /* Opaque identity; zero models a null native pointer. */
    uint32_t priority;
} BedrockSurfaceBuilderCandidate;
typedef struct BedrockSurfaceBuilderSelection {
    uint64_t builder;
    uint32_t priority;
    size_t selectedIndex; /* SIZE_MAX when no positive score. */
    size_t conflictingTies; /* Other identities tied with a nonnull winner. */
} BedrockSurfaceBuilderSelection;
/* Native2fb5bc0 with already resolved, stable callback priorities. First highest
 * positive unsigned32 score wins; zero priorities do not select anything.
 * Does not call component callbacks or emit logs. Atomic; output may alias input.
 */
int selectBedrockSurfaceBuilderModel(int release,const BedrockSurfaceBuilderCandidate *candidates,
    size_t count,BedrockSurfaceBuilderSelection *output);
enum BedrockSurfaceComponentMask {
    BEDROCK_SURFACE_DATA=1, BEDROCK_SURFACE_SWAMP=2, BEDROCK_SURFACE_FROZEN_OCEAN=4,
    BEDROCK_SURFACE_NETHER=8, BEDROCK_SURFACE_CAPPED=16, BEDROCK_SURFACE_END=32,
    BEDROCK_SURFACE_MESA=64
};
enum BedrockSurfaceBuilderKind {
    BEDROCK_BUILDER_NONE, BEDROCK_BUILDER_DEFAULT, BEDROCK_BUILDER_SWAMP,
    BEDROCK_BUILDER_FROZEN_OCEAN, BEDROCK_BUILDER_NETHER, BEDROCK_BUILDER_CAPPED,
    BEDROCK_BUILDER_END, BEDROCK_BUILDER_MESA_PRE_118, BEDROCK_BUILDER_MESA_118
};
/* Native ordered seven-candidate registration with resolved component presence.
 * Result.builder is a BedrockSurfaceBuilderKind, not a native pointer. Does not
 * implement specialized columns or infer presence from biome names/assets.
 */
int resolveBedrockSurfaceBuilderModel(int release,uint32_t components,int mesa118,
    BedrockSurfaceBuilderSelection *output);
/* Installed vanilla asset contributions to the seven component bits. Does not
 * infer later registry additions/removals, inherited or custom pack overrides.
 * Bare/minecraft: name; unknown UNSUPPORTED. Atomic output.
 */
int getBedrockSurfaceAssetComponentsModel(int release,const char *biome,uint32_t *output);
typedef struct BedrockSurfaceColumnContext {
    const BedrockSurfaceBlockFacts *facts;
    size_t stateCount;
    BedrockSurfaceMaterials materials;
    const BedrockSurfaceAdjustment *adjustments;
    size_t adjustmentCount;
    uint32_t steepOverride; /* UINT32_MAX = absent */
    /* Bound states for globals53cfdc8,53d1070,53d13a8,53d0cc0,53d0548,
     * 53d0fe0,53d0ff0, in that order: air, water, ice, sandstone,
     * red_sandstone, sand, gravel. Tokens remain caller-supplied.
     */
    uint32_t globals[7];
    int startY,lowerScanBound,seaLevel,thickness;
    int cold,useSeaLevel,aboveGapUpdates;
    const uint8_t *bounded4Draws;
    size_t drawCount;
} BedrockSurfaceColumnContext;
/* Bind a dense vanilla registry and install its facts and seven global tokens
 * in 256 contexts, preserving other context fields. facts must have stateCount
 * entries and remain live while output contexts are used. Input/output contexts
 * may alias; facts, bindings and contexts must otherwise be disjoint. Atomic. */
int configureBedrockSurfaceChunkRegistryModel(int release,const BedrockSurfaceNamedState *states,
    size_t stateCount,const BedrockSurfaceColumnContext input[256],BedrockSurfaceBlockFacts *facts,
    BedrockSurfaceRegistryBindings *bindings,BedrockSurfaceColumnContext output[256]);
/* Bind the installed biome's selected builder and ordinary surface materials
 * for each Z*16+X entry, preserving the remaining caller-provided context.
 * All entries must have ordinary surface parameters; unsupported/missing
 * assets or bindings fail atomically. Runtime pack overrides and the extra
 * metadata for specialized builders remain caller responsibilities.
 * Output contexts may alias input contexts; builders must be disjoint. */
int prepareBedrockSurfaceChunkAssetsModel(int release,const char *const biomes[256],int mesa118,
    const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],int builders[256],
    BedrockSurfaceColumnContext output[256]);
/* Map this project's climate-model BiomeID values to audited vanilla Bedrock
 * climate-factory asset names. Custom registries and unlisted IDs are not
 * inferred. Atomic output. The returned string is library-owned. */
int getBedrockSurfaceBiomeNameModel(int release,int biome,const char **name);
/* As above, with biome IDs in Z*16+X order. IDs lacking an audited vanilla
 * identity, or assets lacking ordinary surface parameters, are unsupported. */
int prepareBedrockSurfaceChunkBiomeAssetsModel(int release,const int biomes[256],int mesa118,
    const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],int builders[256],
    BedrockSurfaceColumnContext output[256]);
/* Select modern 3D provider biomes for surface columns. biomeVolume is a
 * decoded block-resolution volume in Y,Z,X order, with bufferHeight a multiple
 * of 16. sampleY contains the native signed 16-bit local Y for each Z*16+X
 * column, after heightmap/origin processing. A negative or too-large Y selects
 * the top cell of the last subchunk, as the native unsigned section check does.
 * No provider lookup or legacy 2D fallback is implied. Atomic output. */
int selectBedrockSurfaceBiomeVolumeModel(int release,const int *biomeVolume,size_t bufferHeight,
    const int16_t sampleY[256],int output[256]);
/* Convert the selected Z*16+X height map to local biome lookup Y values.
 * externalMap=1 subtracts the low 16 bits of bufferOriginY with 16-bit wrap;
 * externalMap=0 treats map values as already local. Atomic output. */
int getBedrockSurfaceBiomeSampleYModel(int release,const uint16_t heightMap[256],
    int bufferOriginY,int externalMap,int16_t output[256]);
/* Native provider's 8-block biome lattice offset at signed lattice coordinates.
 * providerSeed is the explicit low-32-bit value used by the provider; this
 * does not infer its world provenance or classify biomes. Atomic output. */
int sampleBedrockBiomeLatticeOffsetModel(int release,uint32_t providerSeed,
    int32_t cellX,int32_t cellY,int32_t cellZ,float output[3]);
/* Choose the closest of eight lattice corners for a block position. Offsets
 * are XYZ float triplets ordered by corner bits X=4,Y=2,Z=1; block coordinates
 * use their low three bits. Ties select the first corner. Atomic output. */
int selectBedrockBiomeLatticeCornerModel(int release,int32_t x,int32_t y,int32_t z,
    const float offsets[8][3],int *corner);
/* Seeded lattice offset generation followed by corner selection. cell receives
 * the selected signed lattice coordinate; errors preserve it. */
int selectBedrockSeededBiomeLatticeModel(int release,uint32_t providerSeed,
    int32_t x,int32_t y,int32_t z,int32_t cell[3]);
/* Select from a decoded modern biome volume and prepare ordinary surface
 * assets in one atomic operation. sampleY follows the contract above. */
int prepareBedrockSurfaceVolumeAssetsModel(int release,const int *biomeVolume,size_t bufferHeight,
    const int16_t sampleY[256],int mesa118,const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],int builders[256],BedrockSurfaceColumnContext output[256],
    int selectedBiomes[256]);
typedef struct BedrockSurfaceSlopeDirections {
    int north,south,west,east;
} BedrockSurfaceSlopeDirections;
typedef struct BedrockSteepSurfaceParameters {
    const char *biome;
    BedrockSurfaceMaterialName material;
    BedrockSurfaceSlopeDirections directions;
} BedrockSteepSurfaceParameters;
/* Installed vanilla mountain steep overrides (four biomes), optional minecraft:
 * biome prefix. Unknown/absent definitions UNSUPPORTED; atomic output errors.
 * Does not include other mountain terrain settings or runtime pack overrides.
 */
int getBedrockSteepSurfaceParametersModel(int release,const char *biome,BedrockSteepSurfaceParameters *output);
/* Exact canonical material name/state JSON binding, like vanilla surface binding.
 * Validates flags and symbolic entries. Missing material UNSUPPORTED, ambiguous
 * distinct tokens INVALID_ARGUMENT; atomic output errors.
 */
int bindBedrockSteepSurfaceMaterialModel(int release,const BedrockSteepSurfaceParameters *parameters,
    const BedrockSurfaceNamedState *states,size_t count,uint32_t *output);
/* Resolve the installed steep override for 256 climate-model biome IDs.
 * No override is represented by zero directions and UINT32_MAX material.
 * Outputs are disjoint and atomic; custom registry overrides are not inferred. */
int prepareBedrockSteepChunkAssetsModel(int release,const int biomeIds[256],
    const BedrockSurfaceNamedState *states,size_t count,
    BedrockSurfaceSlopeDirections directions[256],uint32_t materials[256]);
/* Native309bbe0/309bb10 steep override. Neighbor local X/Z clamp to0..15;
 * each height scans current blocks downward from the map-capped start until
 * non-air TYPE, ignoring Y<=0. Water qualifies. north: southHeight-northHeight>3;
 * south: inverse; west: eastHeight-westHeight>3; east: inverse.
 * blocks=(X*16+Z)*height+Y, optional map=Z*16+X with signed16 origin subtraction.
 * Queries current blocks (including earlier column writes), not cached heights.
 * materialState=UINT32_MAX means absent; output is that sentinel unless steep.
 * Atomic output errors; no RNG/terrain writes. XZ within +/-30000000.
 */
int selectBedrockSteepSurfaceOverrideModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockSurfaceSlopeDirections *directions,const uint32_t *blocks,size_t height,
    const uint16_t *heightMap,size_t heightCount,int16_t origin,int x,int z,
    uint32_t materialState,uint32_t *output);
/* Native309c880 height-map cap. Map index is (blockZ&15)*16+(blockX&15),
 * values are native16-bit heights; subtract origin with16-bit wrapping then
 * sign-extend and clamp to bufferHeight-1. Empty map leaves that upper bound.
 * Negative starts are valid. Does not construct/query the provider height map.
 * Nonempty map must contain the requested entry; errors preserve output.
 */
int getBedrockSurfaceScanStartModel(int release, size_t bufferHeight,
    const uint16_t *heightMap, size_t heightCount, int16_t origin,
    int blockX, int blockZ, int *output);
/* Modern3355d90 surface map from pre-surface generated state tokens. Starts
 * each entry at0 and takes signed16 max(worldY+1) for non-air blocks. Values
 * below0 never raise the initial baseline. Blocks use(X*16+Z)*height+Y; map
 * usesZ*16+X. firstWorldY is the actual generated window origin, not sea level.
 * height1..32768, UINT32_MAX reserved. Atomic; output may alias input storage.
 * Does not include later surface/feature changes or generate density itself.
 */
int buildBedrockSurfaceHeightMapModel(int release, const uint32_t *blocks,
    size_t height, int16_t firstWorldY, uint32_t airState, uint16_t output[256]);
/* Driver3244f90 exclusive scan floor in buffer coordinates. With a provider
 * result: signed16(providerHeight-8)-minimumY; without one:0. Does not query
 * the provider. providerPresent is boolean; output is atomic on errors.
 */
int getBedrockSurfaceLowerBoundModel(int release, int providerPresent,
    int16_t providerHeight, int16_t minimumY, int *output);
typedef struct BedrockSurfaceTemperatureInput {
    float baseTemperature;
    /* Native30504a0 samples: biome+e0 atXZ*.05, biome+120 atXZ*.2,
     * biome+120 atXZ*.09; then biome+b8 atXZ*.125 for altitude.
     */
    float frozenNoise[3],altitudeNoise;
    int useFrozenModifier,positionY;
    int16_t seaLevel; /* Same coordinate basis as positionY, from column context. */
} BedrockSurfaceTemperatureInput;
typedef struct BedrockSurfaceTemperatureResult { float temperature;int cold; } BedrockSurfaceTemperatureResult;
/* Fixed native biome noise records: altitude(1234,1), modifierA(3456,3),
 * modifierB(2345,1). All use MT, three float draws with reversed X/Z offsets,
 * then256 shrinking-bound shuffle draws. Does not sample the simplex kernel.
 */
typedef struct BedrockBiomeTemperatureNoise {
    float offsets[5][3];
    uint8_t permutation[5][512];
} BedrockBiomeTemperatureNoise;
int initBedrockBiomeTemperatureNoiseModel(int release, BedrockBiomeTemperatureNoise *output);
/* Frozen-ocean setup32255c0: four then one octave from ONE MT stream.
 * Seed is the explicit native setup input, whose world-seed provenance is
 * still being traced. This state is independent of fixed biome temperature.
 */
typedef struct BedrockFrozenSurfaceNoise {
    float offsets[5][3];
    uint8_t permutation[5][512];
} BedrockFrozenSurfaceNoise;
int initBedrockFrozenSurfaceNoiseModel(int release,uint32_t seed,BedrockFrozenSurfaceNoise *output);
/* Modern33587f0 adjustment-noise setup: MT seed32, skip20202 raw words,
 * then3 sequential reverse-offset simplex records, amplitude1/7. Value-owned.
 * This state setup alone does not sample the native3D kernel or resolve rules.
 */
typedef struct BedrockSurfaceAdjustmentNoise {
    float offsets[3][3];
    uint8_t permutation[3][512];
    float amplitude;
} BedrockSurfaceAdjustmentNoise;
int initBedrockSurfaceAdjustmentNoiseModel(int release,uint32_t seed,BedrockSurfaceAdjustmentNoise *output);
/* Modern generator's 64-bit configured seed is truncated to its low 32 bits
 * for adjustment noise. The caller supplies the resolved generator seed;
 * this does not infer it from a world or custom generator settings. */
int initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel(int release,uint64_t generatorSeed,
    BedrockSurfaceAdjustmentNoise *output);
/* Samples three native 3D simplex octaves at already-scaled coordinates.
 * Coordinates must be finite and within +/-30000000. Errors preserve output. */
int sampleBedrockSurfaceAdjustmentNoiseModel(int release,const BedrockSurfaceAdjustmentNoise *noise,
    float x,float y,float z,float *output);
/* Resolve installed rules at an explicit native sampling position and sea
 * level. Heights are buffer coordinates. Matches are emitted in asset order;
 * absent materials use UINT32_MAX. Missing registry identities return
 * UNSUPPORTED. Errors preserve both output and outputCount. */
int resolveBedrockSurfaceAdjustmentsModel(int release,const char *biome,
    const BedrockSurfaceAdjustmentNoise *noise,int x,int y,int z,int seaLevel,int bufferHeight,
    const BedrockSurfaceNamedState *states,size_t stateCount,
    BedrockSurfaceAdjustment *output,size_t capacity,size_t *outputCount);
/* Raw 30504a0 octave samples, group0=four octaves, group1=one octave.
 * Caller supplies scaled finite coordinates within +/-30000000. Atomic output.
 */
int sampleBedrockFrozenSurfaceNoiseModel(int release,const BedrockFrozenSurfaceNoise *noise,
    int group,float x,float z,float *output);
/* Legacy Mesa346a4b0: simplex4+1 from MT A, simplex1 then64bands from fresh
 * MT B at the same explicit uint32 setup seed. Value-owned, no internal pointers.
 * Seed provenance from world setup remains separate.
 */
typedef struct BedrockLegacyMesaSurface {
    float offsets[6][3];
    uint8_t permutation[6][512];
    uint8_t bands[64];
} BedrockLegacyMesaSurface;
int initBedrockLegacyMesaSurfaceModel(int release,uint32_t seed,BedrockLegacyMesaSurface *output);
/* Raw simplex groups:0=pillar4,1=roof1,2=band-offset1; coordinates already
 * scaled by caller, finite within +/-30000000. Atomic output errors.
 */
int sampleBedrockLegacyMesaNoiseModel(int release,const BedrockLegacyMesaSurface *surface,
    int group,float x,float z,float *output);
/* Scalar346ac20 lookup after sampling group2 at XZ/512. nearbyintf(noise*2)
 * uses current FP rounding mode (native default ties-to-even), then wrapping
 * int32(Y+64+offset) signed remainder64. Rejects negative resulting indices
 * rather than reading outside the table. All entries must be colors0..16.
 * Finite noise within +/-32768. Atomic errors; consumes no RNG.
 */
int selectBedrockLegacyMesaBandModel(int release,const uint8_t bands[64],int y,
    float sampledNoise,uint8_t *output);
/* Installed vanilla definition assets' explicit climate temperatures, 84 biomes.
 * Accepts bare or minecraft: names; unknown names UNSUPPORTED. Atomic output.
 * Does not apply custom packs, persisted overrides, or frozen modifier metadata.
 */
int getBedrockBiomeBaseTemperatureModel(int release,const char *biome,float *output);
typedef struct BedrockBiomeTemperatureParameters {
    float baseTemperature;
    int useFrozenModifier;
} BedrockBiomeTemperatureParameters;
/* Vanilla definition values plus native321ea50 modifier setup for the two
 * named frozen oceans. Does not emulate custom/persisted registry overrides.
 * Unknown biome UNSUPPORTED; invalid arguments/errors preserve output.
 */
int getBedrockBiomeTemperatureParametersModel(int release,const char *biome,
    BedrockBiomeTemperatureParameters *output);
/* Resolve vanilla temperature metadata for 256 climate-model biome IDs in
 * Z*16+X order. Custom or unlisted biome identities are unsupported; errors
 * preserve the complete output array. */
int getBedrockBiomeTemperatureChunkParametersModel(int release,const int biomeIds[256],
    BedrockBiomeTemperatureParameters output[256]);
/* Native float32 simplex octave sampler (30504a0). group: 0 altitude,
 * 1 modifierA, 2 modifierB. Coordinates finite within +/-30000000.
 * State must be initialized above. Offsets are intentionally unused by native
 * 2D sampling. Atomic output, which may alias state storage.
 */
int sampleBedrockBiomeTemperatureNoiseModel(int release, const BedrockBiomeTemperatureNoise *noise,
    int group, float x, float z, float *output);
typedef struct BedrockBiomeTemperatureInput {
    float baseTemperature;
    int useFrozenModifier,positionX,positionY,positionZ;
    int16_t seaLevel;
} BedrockBiomeTemperatureInput;
/* Samples fixed biome noises at native scales and applies temperature/cold
 * arithmetic. X/Z within +/-30000000; Y and seaLevel share a coordinate basis.
 * Base temperature/modifier metadata still supplied by caller. Atomic output
 * may alias input or noise storage. State initialized with the initializer above.
 */
int sampleBedrockBiomeTemperatureModel(int release, const BedrockBiomeTemperatureNoise *noise,
    const BedrockBiomeTemperatureInput *input, BedrockSurfaceTemperatureResult *output);
/* Named vanilla metadata -> fixed noise sampling -> native cold comparison.
 * Same coordinate basis/bounds and initialized state requirement as above.
 * Atomic output; names accepted bare or with minecraft: prefix.
 */
int sampleBedrockVanillaBiomeTemperatureModel(int release,const BedrockBiomeTemperatureNoise *noise,
    const char *biome,int x,int y,int z,int16_t seaLevel,BedrockSurfaceTemperatureResult *output);
/* Native default-builder context setup: temperature Y is chunkOriginY-minimumY
 * (int32 wrapping), not the height-map scan cap; relative sea is signed16
 * (worldSeaLevel-minimumY). Sets only context.cold and context.seaLevel after
 * successful named vanilla sampling. Errors leave context unchanged.
 * This does not select a builder or resolve any other column metadata.
 */
int configureBedrockSurfaceColumnTemperatureModel(int release,const BedrockBiomeTemperatureNoise *noise,
    const char *biome,int x,int z,int chunkOriginY,int16_t minimumY,int16_t worldSeaLevel,
    BedrockSurfaceColumnContext *context);
/* Configure cold flags and relative sea level for 256 climate-model biome IDs
 * in Z*16+X order. Chunk origin must be aligned and within the world border.
 * Other context fields are preserved; output may alias input. Atomic errors. */
int configureBedrockSurfaceChunkTemperatureModel(int release,const BedrockBiomeTemperatureNoise *noise,
    const int biomeIds[256],int originX,int originZ,int chunkOriginY,int16_t minimumY,int16_t worldSeaLevel,
    const BedrockSurfaceColumnContext input[256],BedrockSurfaceColumnContext output[256]);
/* Arithmetic from2fa1b90 and default-builder cold comparison309c1c3.
 * Noise/base inputs finite, noise magnitudes<=32768. Frozen modifier presence
 * and noise samples explicit; no automatic biome lookup/noise initialization.
 * Atomic result, may alias input storage.
 */
int getBedrockSurfaceTemperatureModel(int release, const BedrockSurfaceTemperatureInput *input,
    BedrockSurfaceTemperatureResult *output);
/* Column indexed by native buffer Y, not implicit world Y. startY includes
 * the already resolved provider cap; scan excludes lowerScanBound. Bounded4
 * draws are consumed only on sand continuation. height1..32768; sea/thickness/
 * material depth signedshort domain. Empty scans (startY<=lowerScanBound) are
 * allowed; nonempty scans must stay inside the column. Output can alias input; errors preserve
 * output and drawsUsed. Draw exhaustion is INVALID_ARGUMENT. Outputs disjoint.
 */
int applyBedrockSurfaceColumnModel(int release, const BedrockSurfaceColumnContext *context,
    const uint32_t *column, size_t height, uint32_t *output, size_t *drawsUsed);
/* Native32258c0 swamp pre-pass only, before default replacement. noise is the
 * fixed seed2345 single simplex octave sampled at X/Z*.25. Scans for the first
 * materialKind0 from buffer top, exactly as native. upperState binds global
 * 53d0520; context.globals[1] binds water. No RNG consumed. Sea must fit int16.
 * Rejects a required Y+1 write outside this isolated column. Atomic errors;
 * output may alias column, must be disjoint from context/registry metadata.
 */
int applyBedrockSwampSurfacePrepassModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float noise,uint32_t upperState,uint32_t *output);
/* Native3225220 frozen pass, before default replacement. first/secondNoise
 * are raw four/one-octave samples at XZ*.1 and XZ*bits3f79ffff respectively.
 * temperature must be evaluated at Y=seaLevel. Explicit tokens bind native
 * packed_ice53cfe08, snow53d10c0 and bedrock53d10b8. Does not place the outer
 * driver's initial floor or consume its draw. Shared RNG must be positioned
 * at builder entry. Output/RNG atomic; output may alias column. Other outputs
 * and registry/context metadata must be disjoint. All noise inputs finite,
 * abs<=32768; height1..32768, seaLevel int16. Registry facts initialized.
 */
int applyBedrockFrozenSurfacePrepassModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,float firstNoise,float secondNoise,
    float temperature,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output);
/* Native End builder32259d0: full downward scan, two stone entries per
 * materialKind0 reset; intervening other materials preserve the layer counter.
 * No RNG/default tail. endState binds global53cfeb8. Only facts/stateCount
 * needed from context. height1..32768. Errors atomic; output may alias column.
 */
int applyBedrockEndSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,uint32_t endState,uint32_t *output);
/* Explicit default-state tokens for native Nether builder3224cc0. */
typedef struct BedrockNetherSurfaceStates {
    uint32_t netherrack,air,gravel,soulSand,lava;
} BedrockNetherSurfaceStates;
/* Legacy Nether setup3224a60: one MT stream, discard16+16+8 Perlin records,
 * then construct four records. Explicit native setup seed. Offsets use X/Y/Z
 * float draws*256; shuffle includes bound1. Sampler integration is separate.
 */
typedef struct BedrockNetherSurfaceNoise {
    float offsets[4][3];
    uint8_t permutation[4][512];
} BedrockNetherSurfaceNoise;
int initBedrockNetherSurfaceNoiseModel(int release,uint32_t seed,BedrockNetherSurfaceNoise *output);
/* Native legacy304ff60/304eeb0 sampler for the initialized four records.
 * Raw caller coordinates finite within +/-30000000. Frequency starts1 and
 * halves; each point divided by frequency, summed without normalization.
 * Atomic output, which may alias state storage. No RNG consumed.
 */
int sampleBedrockNetherSurfaceNoiseModel(int release,const BedrockNetherSurfaceNoise *noise,
    float x,float y,float z,float *output);
/* Native Nether column only, without outer driver floor/ceiling placement.
 * first/secondNoise are legacy Perlin samples304ff60 at (X,Z,0)/(X,109,Z).
 * Shared stream consumes three floats: soul-sand flag, gravel flag, thickness.
 * Full-height scan, type-based air reset/netherrack replacement; no default
 * tail. Explicit context seaLevel/facts/stateCount only. Noise finite abs<=32768,
 * sea int16, height1..32768. Atomic blocks/RNG/thickness; output may alias
 * input, other outputs and metadata disjoint. Legacy noise setup not inferred.
 */
int applyBedrockNetherSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockNetherSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,float firstNoise,float secondNoise,BedrockRandom *rng,
    uint32_t *output,int *thickness);
/* Native3224cc0 sampled entry: integer world XZ->float32, legacy point samples
 * at (X,Z,0) and (X,109,Z), then explicit Nether pass. World bounds +/-30000000.
 * Same atomic output/RNG/thickness and alias contract as explicit-noise API.
 * Does not place driver floor/ceiling or derive the entry MT state.
 */
int applyBedrockSampledNetherSurfaceColumnModel(int release,const BedrockNetherSurfaceNoise *noise,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockNetherSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,BedrockRandom *rng,
    uint32_t *output,int *thickness);
typedef struct BedrockNetherSurfaceColumnResult {
    int floorDepth,ceilingDepth,thickness;
} BedrockNetherSurfaceColumnResult;
/* Native3240800 positioned column composition: floor raw draw/placement2..5,
 * ceiling bounded5 draw/placement1..5, then explicit Nether builder3floats.
 * Floor and ceiling both use bedrockState; overlaps allowed. Rejects draws
 * requiring writes beyond this isolated column. Atomic blocks/RNG/result;
 * output may alias column, other outputs and context/state metadata disjoint.
 * Caller supplies already-positioned MT, not merely the chunk seed.
 */
int applyBedrockSeededNetherSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockNetherSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,float firstNoise,float secondNoise,uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockNetherSurfaceColumnResult *result);
/* Samples integer world XZ legacy noises, then runs the preceding pipeline.
 * Same world bounds and atomicity as sampled/seeded Nether column APIs.
 */
int applyBedrockSeededSampledNetherSurfaceColumnModel(int release,const BedrockNetherSurfaceNoise *noise,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockNetherSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockNetherSurfaceColumnResult *result);
/* All256 columns explicitly use the ordinary Nether builder, not capped biome
 * builders. Caller resolves builder kinds/contexts/surfaceNoise and positions
 * the shared MT after earlier terrain callbacks. Native Xouter/Zinner; blocks
 * (X*16+Z)*height+Y, contexts/noise/results Z*16+X. Whole-chunk atomic output/
 * RNG/results; output may alias blocks, other outputs/metadata disjoint.
 * Complete footprint within world +/-30000000. No terrain/provider generation.
 */
int applyBedrockNetherSurfaceChunkModel(int release,const BedrockNetherSurfaceNoise *noise,
    int originX,int originZ,const BedrockSurfaceColumnContext contexts[256],
    const BedrockNetherSurfaceStates *states,const uint32_t *blocks,size_t height,
    const float surfaceNoise[256],uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockNetherSurfaceColumnResult results[256]);
/* Capped builder309b680 uses exact default-state identity, not materialKind.
 * floor/ceiling choices are supplied after native material-noise selection.
 * UINT32_MAX means absent for the last five fields. Missing floor/ceiling
 * material returns UNSUPPORTED only if a replacement actually requires it.
 */
typedef struct BedrockCappedSurfaceStates {
    uint32_t air,water,lava,stone;
    uint32_t floorMaterial,ceilingMaterial,stoneReplacement,waterReplacement,patchMaterial;
} BedrockCappedSurfaceStates;
/* Installed vanilla component facts; two candidates per list is a vanilla
 * asset bound, not a limit on the general capped column APIs. Absent optional
 * material has NULL name/statesJson. Runtime registry overrides are separate.
 */
typedef struct BedrockCappedSurfaceParameters {
    const char *biome;
    size_t floorCount,ceilingCount;
    BedrockSurfaceMaterialName floor[2],ceiling[2];
    BedrockSurfaceMaterialName sea,foundation,beach;
} BedrockCappedSurfaceParameters;
typedef struct BedrockCappedSurfaceBindings {
    size_t floorCount,ceilingCount;
    uint32_t floor[2],ceiling[2];
    uint32_t waterReplacement,stoneReplacement,patchMaterial;
} BedrockCappedSurfaceBindings;
int getBedrockCappedSurfaceParametersModel(int release,const char *biome,
    BedrockCappedSurfaceParameters *output);
/* Modern Mesa helper32246f0. 192 native color IDs,16 means uncolored.
 * Consumes explicitly positioned MT, independent of modern named noise setup.
 * Atomic output/RNG. Output and RNG must be disjoint. No legacy64-band claim.
 */
int generateBedrockMesaBands118Model(int release,BedrockRandom *rng,uint8_t output[192]);
/* Legacy346a9c0 64-entry table; same color numbers/uncolored16 as modern.
 * Consumes a positioned MT stream, including offset draws after the final
 * white stripe passes table end. Legacy setup positions it after constructing
 * its band-offset octave; this function does not seed/position it. Atomic.
 */
int generateBedrockLegacyMesaBandsModel(int release,BedrockRandom *rng,uint8_t output[64]);
/* Native3224980 lookup with already normalized band-offset noise. roundf(noise*4)
 * then native wrapping int32 Y addition and unsigned64 modulo192. Finite noise
 * within +/-32768; colors0..16. Does not sample named noise or consume RNG.
 */
int selectBedrockMesaBand118Model(int release,const uint8_t bands[192],int y,
    float normalizedNoise,uint8_t *output);
/* Modern Mesa named fields in native aggregate order: clay_bands_offset,
 * badlands_surface, badlands_pillar, badlands_pillar_roof. Setup sign-extends
 * incoming int32 seed to64. Value-owned, no pointers. Raw normalized sampling
 * has no column-specific coordinate transforms. Atomic errors.
 */
typedef struct BedrockMesaNoise118 { PerlinNoise fields[4][8]; } BedrockMesaNoise118;
int initBedrockMesaNoise118Model(int release,uint32_t seed,BedrockMesaNoise118 *output);
typedef struct BedrockOverworldSurfaceSetup {
    BedrockBiomeTemperatureNoise temperature;
    BedrockFrozenSurfaceNoise frozen;
    BedrockSurfaceAdjustmentNoise adjustment;
    BedrockMesaNoise118 mesa;
    uint8_t mesaBands[192];
} BedrockOverworldSurfaceSetup;
/* Initialize the value-owned vanilla surface noise inputs. builderSeed is the
 * resolved biome-builder setup seed, generatorSeed the independently resolved
 * generator property; neither is inferred from world settings. Modern Mesa
 * noise and bands use separate streams at builderSeed. Atomic output. */
int initBedrockOverworldSurfaceSetupModel(int release,uint32_t builderSeed,uint64_t generatorSeed,
    BedrockOverworldSurfaceSetup *output);
int sampleBedrockMesaNoise118Model(int release,const BedrockMesaNoise118 *noise,int field,
    float x,float y,float z,float *output);
/* Native3223860 pillar-height arithmetic from normalized field1/2/3 samples.
 * Returns0 when min(abs(surface*8.25),pillar*15)<=0. Caller controls biome
 * attributes and coordinate scaling; no RNG or terrain writes. Atomic errors.
 */
int combineBedrockMesaPillar118Model(int release,float surface,float pillar,float roof,float *output);
/* Legacy pillar: min(raw4octave,abs(surfaceNoise)); positive values yield
 * min(ceil(abs(roof)*50)+14,value^2*2.5)+64, otherwise0. Finite inputs with
 * abs<=32768, atomic output. Caller supplies scaled simplex samples.
 */
int combineBedrockLegacyMesaPillarModel(int release,float surfaceNoise,float pillar,float roof,float *output);
typedef struct BedrockMesaSurfaceStates118 {
    uint32_t air,stone,bedrock,clay,hardClay,grass,dirtVariant1;
    /* Resolved property-preserving color variants. UINT32_MAX retains current
     * clay state, matching absent property/failed native state lookup. */
    uint32_t colors[16];
} BedrockMesaSurfaceStates118;
/* Resolve vanilla Mesa painting states from a dense named registry validated
 * by bindBedrockSurfaceRegistryModel. Requires air/stone/bedrock/grass,
 * hardened_clay, default stained_hardened_clay, coarse dirt and all 16 clay
 * colors. Default clay supplies white. Missing states are UNSUPPORTED;
 * malformed/ambiguous registries are INVALID_ARGUMENT. Atomic output errors.
 * This does not resolve custom block definitions or runtime palettes.
 */
int bindBedrockMesaSurfaceStates118Model(int release,const BedrockSurfaceNamedState *states,
    size_t count,BedrockMesaSurfaceStates118 *output);
/* Explicit modern3223bf0 painting. Uses context facts/materials, seaLevel and
 * lowerScanBound, full height. Bounds at or above height give an empty scan,
 * still consuming the thickness draw. pillarCeiling is buffer-relative Y.
 * bandNoise is normalized field0 at this XZ. Forest flag is Mesa has_forest.
 * One positioned shared MTfloat; atomic blocks/RNG/thickness. Output may alias
 * column, other buffers disjoint. No driver floor placement/provider work.
 */
struct BedrockSurfaceColumnContext;
/* Explicit legacy3469af0 painting with shared property-state bindings.
 * Uses64bands, ordinary-order thickness arithmetic, EXCLUSIVE lowerScanBound
 * (at least -1), forest threshold sea+23+2*depth and high threshold sea+3+depth.
 * Bounds at or above height-1 give an empty scan but consume the thickness draw.
 * Air/water material kinds fill with stone when Y<lowerScanBound-35+trunc(pillarHeight),
 * even below earlier terrain. pillarHeight is finite0..32768, already combined.
 * One positioned MTfloat, atomic outputs/RNG/thickness; output may alias column.
 * Band lookup negative-index errors roll back. No driver floor or noise setup.
 */
int applyBedrockLegacyMesaSurfaceColumnModel(int release,const struct BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[64],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,float pillarHeight,int hasForest,
    BedrockRandom *rng,uint32_t *output,int *thickness);
/* Sample legacy pillar group0 at worldXZ*.25 only for Bryce; if positive,
 * sample roof group1 atXZ/512. Band group2 atXZ/512, owned64bands.
 * WorldXZ within +/-30000000; same painting/atomic/alias contract above.
 * Pillar height feeds the legacy scan-floor threshold without a minY shift.
 */
int applyBedrockSampledLegacyMesaSurfaceColumnModel(int release,const BedrockLegacyMesaSurface *surface,
    int x,int z,int brycePillars,const struct BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint32_t *column,size_t height,
    float surfaceNoise,int hasForest,BedrockRandom *rng,uint32_t *output,int *thickness);
int applyBedrockMesaSurfaceColumn118Model(int release,const struct BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,int pillarCeiling,int hasForest,
    BedrockRandom *rng,uint32_t *output,int *thickness);
/* Sample field0 at(X,0,Z); optional pillar uses field1 atXZ, field2 atXZ*.2,
 * field3 atXZ*.75. Native floor(pillarHeight)-bufferMinY gives relative ceiling
 * even when brycePillars is false (height0). World XZ +/-30000000, minY int16.
 * Same publication/alias contract as explicit column. No driver bedrock stage.
 */
int applyBedrockSampledMesaSurfaceColumn118Model(int release,const BedrockMesaNoise118 *noise,
    int x,int z,int bufferMinY,int brycePillars,const struct BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,int hasForest,BedrockRandom *rng,uint32_t *output,int *thickness);
/* Exact canonical name/statesJson matching like bindBedrockSurfaceMaterials.
 * Missing required registry entries -> UNSUPPORTED; conflicting tokens or
 * malformed metadata -> INVALID_ARGUMENT. Absent optionals -> UINT32_MAX.
 * Tokens remain caller-owned opaque IDs. Atomic output on every error.
 */
int bindBedrockCappedSurfaceMaterialsModel(int release,const BedrockCappedSurfaceParameters *parameters,
    const BedrockSurfaceNamedState *states,size_t count,BedrockCappedSurfaceBindings *output);
typedef struct BedrockCappedSurfaceResult { int floorThickness,ceilingThickness; } BedrockCappedSurfaceResult;
/* One legacy octave304fca0(seed,1), normalized weight1. Material candidate
 * seeds increment independently across floor then ceiling lists; patch uses
 * original builder seed. Caller resolves those lists, order and state tokens.
 */
typedef struct BedrockCappedSurfaceNoise {
    float offset[3];
    uint8_t permutation[512];
} BedrockCappedSurfaceNoise;
int initBedrockCappedSurfaceNoiseModel(int release,uint32_t seed,BedrockCappedSurfaceNoise *output);
int sampleBedrockCappedSurfaceNoiseModel(int release,const BedrockCappedSurfaceNoise *noise,
    float x,float y,float z,float *output);
typedef struct BedrockCappedSurfaceCandidate {
    uint32_t state;
    const BedrockCappedSurfaceNoise *noise;
} BedrockCappedSurfaceCandidate;
/* Native2faadf0: empty returnsUINT32_MAX, singleton returnsitsstate without
 * inspecting noise/coordinates; otherwise firststrictmaximum overbaseline-1.
 * Coordinates already scaled by caller; finite world bounds when sampled.
 * Output atomic. Candidate states are opaque tokens, not registry discovery.
 */
int selectBedrockCappedSurfaceMaterialModel(int release,const BedrockCappedSurfaceCandidate *candidates,
    size_t count,float x,float y,float z,uint32_t *output);
typedef struct BedrockCappedSurfaceMaterialSet {
    const BedrockCappedSurfaceCandidate *floor,*ceiling;
    size_t floorCount,ceilingCount;
    const BedrockCappedSurfaceNoise *patch;
} BedrockCappedSurfaceMaterialSet;
/* Copyable owned vanilla binding/noise state: no pointers into itself.
 * Fresh MT per candidate, seed++ floor then ceiling; patch uses original seed.
 * This models fresh setup, not native global component lazy-cache ownership.
 */
typedef struct BedrockBoundCappedSurface {
    BedrockCappedSurfaceBindings bindings;
    BedrockCappedSurfaceNoise floor[2],ceiling[2],patch;
} BedrockBoundCappedSurface;
int initBedrockBoundCappedSurfaceModel(int release,const BedrockCappedSurfaceBindings *bindings,
    uint32_t seed,BedrockBoundCappedSurface *output);
/* Creates borrowed candidate views into owner. Recreate after owner is moved;
 * owner and candidate arrays must outlive materialSet use. Outputs disjoint.
 * Fills scalar replacements in a copy of caller's exact default-state tokens.
 * All outputs unchanged on error.
 */
int viewBedrockBoundCappedSurfaceModel(int release,const BedrockBoundCappedSurface *owner,
    const BedrockCappedSurfaceStates *defaults,BedrockCappedSurfaceCandidate floor[2],
    BedrockCappedSurfaceCandidate ceiling[2],BedrockCappedSurfaceMaterialSet *materials,
    BedrockCappedSurfaceStates *states);
/* Capped column transition/material pass, before dimension driver composition.
 * Two shared MT float draws determine floor/ceiling thickness from surfaceNoise.
 * patchActive explicitly supplies the normalized patch-noise >0 decision.
 * Uses context stateCount/seaLevel only, full column scan bottom-up. No outer
 * bedrock placement or noise/material selection. Atomic blocks/RNG/result;
 * output may alias input; other outputs and metadata disjoint.
 */
int applyBedrockCappedSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockCappedSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,int patchActive,BedrockRandom *rng,uint32_t *output,BedrockCappedSurfaceResult *result);
/* Resolves explicit initialized material candidates at(X*.0625,sea,Z*.0625)
 * and optional patch at(X*.03125,109,Z*.03125), then runs capped column.
 * Replaces supplied states' floor/ceiling choices in a local copy. World integer
 * XZ within +/-30000000. No provider/asset resolution or outer driver writes.
 * Same atomicity/alias contract as explicit capped column.
 */
int applyBedrockSampledCappedSurfaceColumnModel(int release,const BedrockCappedSurfaceMaterialSet *materials,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockCappedSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceResult *result);
typedef struct BedrockCappedSurfaceColumnResult {
    int floorDepth,ceilingDepth,floorThickness,ceilingThickness;
} BedrockCappedSurfaceColumnResult;
/* Positioned Nether driver floor2..5 -> ceiling1..5 -> capped2float pass.
 * Same bedrock stage as ordinary Nether, including overlap/bounds contract.
 * Capped painting may replace bedrock because native predicate treats it as
 * solid. Atomic blocks/RNG/result; output may alias input, others disjoint.
 */
int applyBedrockSeededCappedSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const BedrockCappedSurfaceStates *states,const uint32_t *column,size_t height,
    float surfaceNoise,int patchActive,uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceColumnResult *result);
int applyBedrockSeededSampledCappedSurfaceColumnModel(int release,const BedrockCappedSurfaceMaterialSet *materials,
    int x,int z,const BedrockSurfaceColumnContext *context,const BedrockCappedSurfaceStates *states,
    const uint32_t *column,size_t height,float surfaceNoise,uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceColumnResult *result);
/* Initial chunk-stage stream from32454d4..32454ec, without world seed.
 * This is before density/other stage callbacks; those may consume the stream.
 * Do not assume it is already positioned at the first surface column.
 */
int initBedrockSurfaceRandomModel(int release, BedrockRandom *rng, int chunkX, int chunkZ);
/* Explicit per-column Nether dimension dispatch (default, Nether or capped).
 * Only the pointers for the
 * selected builder are required. Caller resolves biome components/candidates
 * and positions shared MT after terrain. No provider or terrain generation.
 */
typedef struct BedrockNetherSurfaceBuilder {
    int kind;
    const BedrockNetherSurfaceNoise *noise;
    const BedrockNetherSurfaceStates *nether;
    const BedrockCappedSurfaceMaterialSet *materials;
    const BedrockCappedSurfaceStates *capped;
} BedrockNetherSurfaceBuilder;
/* X outer/Z inner; descriptors, contexts, noise/results Z*16+X; blocks
 * (X*16+Z)*height+Y. Ordinary columns report thickness as floorThickness and
 * ceilingThickness=0. Full footprint must fit +/-30000000. Atomic blocks,
 * RNG and results; output may alias input, all other buffers disjoint.
 */
int applyBedrockMixedNetherSurfaceChunkModel(int release,
    const BedrockNetherSurfaceBuilder builders[256],int originX,int originZ,
    const BedrockSurfaceColumnContext contexts[256],const uint32_t *blocks,size_t height,
    const float surfaceNoise[256],uint32_t bedrockState,BedrockRandom *rng,
    uint32_t *output,BedrockCappedSurfaceColumnResult results[256]);
typedef struct BedrockSurfaceColumnRandomResult {
    int floorDepth,thickness;
    size_t sandDraws;
} BedrockSurfaceColumnRandomResult;
/* Positioned Overworld floor(rawMT&3)+2 then sampled legacy Mesa onefloat.
 * Result sandDraws=0; same atomic/alias contract as seeded modern Mesa.
 */
int applyBedrockSeededSampledLegacyMesaSurfaceColumnModel(int release,const BedrockLegacyMesaSurface *surface,
    int x,int z,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint32_t *column,size_t height,
    float surfaceNoise,int hasForest,uint32_t floorState,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* Positioned Overworld floor(rawMT&3)+2 then modern Mesa's onefloat pass.
 * Result sandDraws=0. Same atomic/alias contract as seeded default columns.
 * Caller resolves floor token, buffer coordinates, builder/registry and stream.
 */
int applyBedrockSeededMesaSurfaceColumn118Model(int release,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,float bandNoise,int pillarCeiling,int hasForest,uint32_t floorState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result);
int applyBedrockSeededSampledMesaSurfaceColumn118Model(int release,const BedrockMesaNoise118 *noise,
    int x,int z,int bufferMinY,int brycePillars,const BedrockSurfaceColumnContext *context,
    const BedrockMesaSurfaceStates118 *states,const uint8_t bands[192],const uint32_t *column,
    size_t height,float surfaceNoise,int hasForest,uint32_t floorState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* Explicit composition utility: outer floor raw draw/placement -> End builder.
 * This is NOT the End dimension driver, which places no bedrock floor here.
 * Result thickness/sandDraws=0. Atomic blocks/RNG/result, output may alias input;
 * other outputs/context metadata disjoint. Already positioned shared RNG.
 */
int applyBedrockFloorThenEndSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,uint32_t floorState,uint32_t endState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* One default-builder column from an explicitly positioned shared MT stream:
 * raw draw -> floor2..5, float draw -> thickness, conditional bounded4 sand
 * draws. Writes floorState at bufferY0..floorDepth-1 before replacement.
 * Overrides context thickness/draw array; preserves other explicit metadata.
 * Native driver order is localX outer/localZ inner. Other builder variants
 * may consume different draws. Atomic output/RNG/result errors; disjoint outputs.
 */
int applyBedrockSeededSurfaceColumnModel(int release, const BedrockSurfaceColumnContext *context,
    const uint32_t *column, size_t height, float surfaceNoise, uint32_t floorState,
    BedrockRandom *rng, uint32_t *output, BedrockSurfaceColumnRandomResult *result);
/* Positioned shared MT: floor raw draw/placement -> swamp pre-pass -> default
 * float/sand draws and replacement. Explicit swampNoise and upper global token
 * follow pre-pass contract. Atomic blocks/RNG/result; output may alias column.
 */
int applyBedrockSeededSwampSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,float swampNoise,uint32_t floorState,
    uint32_t upperState,BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* Positioned stream: outer floor raw draw/placement -> frozen prepass ->
 * default float/sand draws. Explicit sampled noises and temperature-at-sea
 * follow frozen prepass contract. Default cold metadata stays in context.
 * Atomic blocks/RNG/result; output may alias column, other outputs disjoint.
 */
int applyBedrockSeededFrozenSurfaceColumnModel(int release,const BedrockSurfaceColumnContext *context,
    const uint32_t *column,size_t height,float surfaceNoise,float firstNoise,float secondNoise,
    float temperature,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* Samples frozen shape noise and temperature at (x,seaLevel,z), then runs
 * seeded frozen composition. Both noise states must be initialized. Explicit
 * biome temperature parameters can be resolved using the vanilla metadata API.
 * Keeps context.cold unchanged: default replacement has its own temperature
 * position contract. World block coordinates within +/-30000000. Atomic
 * blocks/RNG/result; same alias contract as the explicit-noise seeded API.
 */
int applyBedrockSampledFrozenSurfaceColumnModel(int release,const BedrockFrozenSurfaceNoise *noise,
    const BedrockBiomeTemperatureNoise *fixedNoise,const BedrockBiomeTemperatureParameters *temperature,
    int x,int z,const BedrockSurfaceColumnContext *context,const uint32_t *column,size_t height,
    float surfaceNoise,uint32_t floorState,uint32_t packedIceState,uint32_t snowState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* Fixed swamp noise uses record4 of initialized biome temperature state, X/Z
 * integer->float then*.25, native32258c0. World-border coordinate bounds.
 */
int sampleBedrockSwampSurfaceNoiseModel(int release,const BedrockBiomeTemperatureNoise *noise,
    int x,int z,float *output);
/* Samples fixed swamp noise, then applies the positioned seeded column stages.
 * upperState is minecraft:waterlily default state (native global53d0520).
 * Same atomicity/alias contract as the explicit-noise seeded swamp wrapper.
 */
int applyBedrockSampledSwampSurfaceColumnModel(int release,const BedrockBiomeTemperatureNoise *noise,
    int x,int z,const BedrockSurfaceColumnContext *context,const uint32_t *column,size_t height,
    float surfaceNoise,uint32_t floorState,uint32_t upperState,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult *result);
/* Default-builder stage for all 256 chunk columns, using a positioned shared
 * stream. contexts/noise/results use Z*16+X; blocks use (X*16+Z)*height+Y,
 * matching the native buffer. Visits X outer/Z inner. Every context must
 * describe a default-builder column; this does not resolve biome builders,
 * provider caps, adjustments, cold flags or earlier RNG consumption.
 * Atomic blocks/RNG/results on error; output may alias blocks. Other outputs
 * must be disjoint from input metadata and from one another.
 */
int applyBedrockDefaultSurfaceChunkModel(int release,
    const BedrockSurfaceColumnContext contexts[256], const uint32_t *blocks,
    size_t height, const float noise[256], uint32_t floorState,
    BedrockRandom *rng, uint32_t *output, BedrockSurfaceColumnRandomResult results[256]);
/* All256 columns use End builder; explicit end state token. No floor/ceiling
 * placement or RNG draws; result fields are all zero. Native
 * X-outer/Z-inner shared MT order, blocks(X*16+Z)*height+Y, contexts/results
 * Z*16+X. Atomic blocks/RNG/results, output may alias blocks; other outputs
 * and context metadata disjoint. No biome/provider or terrain generation.
 */
int applyBedrockEndSurfaceChunkModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const uint32_t *blocks,size_t height,uint32_t endState,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult results[256]);
/* Mixed NONE/default/swamp dispatch. NONE writes only floor and consumes one
 * raw draw; result thickness/sandDraws are zero. Only stateCount/input tokens
 * and floorState are used from its context; no material metadata is needed.
 * Explicit builders[Z*16+X]; other valid kinds
 * return UNSUPPORTED, invalid kinds INVALID_ARGUMENT. fixedNoise initialized
 * above, required only for swamp. originX/Z are world block coordinates of
 * local0,0; the complete16x16 must be within +/-30000000. upperState waterlily.
 * Same native layout/order and whole-chunk atomicity as default chunk API.
 * Does not resolve provider, builder kinds, or initial shared MT position.
 */
int applyBedrockSurfaceChunkModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256]);
/* Additional explicit inputs for mixed NONE/DEFAULT/SWAMP/FROZEN_OCEAN dispatch.
 * temperatures[Z*16+X] is read only for frozen columns; noise must be initialized
 * with the native setup seed. Does not infer that seed or biome metadata.
 */
typedef struct BedrockFrozenSurfaceChunkInput {
    const BedrockFrozenSurfaceNoise *noise;
    const BedrockBiomeTemperatureParameters *temperatures;
    uint32_t packedIceState,snowState;
} BedrockFrozenSurfaceChunkInput;
typedef struct BedrockMesaSurfaceChunkColumn118 {
    const BedrockMesaNoise118 *noise;
    const BedrockMesaSurfaceStates118 *states;
    const uint8_t *bands; /* 192 initialized color IDs */
    int bufferMinY,brycePillars,hasForest;
} BedrockMesaSurfaceChunkColumn118;
/* Resolve Mesa flags for the selected vanilla biome IDs. Shared noise, states
 * and bands are caller-initialized; non-Mesa entries are zeroed. Atomic. */
int prepareBedrockMesaChunkColumns118Model(int release,const int biomes[256],
    const BedrockMesaNoise118 *noise,const BedrockMesaSurfaceStates118 *states,
    const uint8_t bands[192],int bufferMinY,BedrockMesaSurfaceChunkColumn118 output[256]);
typedef struct BedrockLegacyMesaSurfaceChunkColumn {
    const BedrockLegacyMesaSurface *surface;
    const BedrockMesaSurfaceStates118 *states;
    int brycePillars,hasForest;
} BedrockLegacyMesaSurfaceChunkColumn;
typedef struct BedrockSteepSurfaceChunkInput {
    const BedrockSurfaceSlopeDirections *directions; /* 256, Z*16+X */
    const uint32_t *materials; /* 256 resolved tokens, UINT32_MAX absent */
    const uint16_t *heightMap;
    size_t heightCount;
    int16_t origin;
} BedrockSteepSurfaceChunkInput;
/* Adds automatic steep selection to default/swamp/frozen columns, replacing
 * their context.steepOverride from current blocks after floor/prepass writes.
 * Other builders ignore steep metadata. NULL steep retains explicit contexts.
 * Neighbor queries include prior painted columns; same atomic/alias/order and
 * builder support as WithMesa below. Other context metadata remains explicit.
 */
int applyBedrockSurfaceChunkWithSteepModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    const BedrockLegacyMesaSurfaceChunkColumn legacy[256],const BedrockSteepSurfaceChunkInput *steep,
    int originX,int originZ,const uint32_t *blocks,size_t height,const float noise[256],
    uint32_t floorState,uint32_t upperState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256]);
typedef struct BedrockSurfaceAdjustmentChunkInput {
    const BedrockSurfaceAdjustmentNoise *noise;
    const char *const *biomes; /* 256 identifiers in Z*16+X order */
    const BedrockSurfaceNamedState *states;
    size_t stateCount;
    int samplingY; /* native buffer origin Y minus dimension minimum Y */
} BedrockSurfaceAdjustmentChunkInput;
/* Resolve/fold adjustments for default-builder Nether columns, then run the
 * mixed Nether driver. Other builders retain their explicit contexts. */
int applyBedrockMixedNetherSurfaceChunkWithAdjustmentsModel(int release,
    const BedrockNetherSurfaceBuilder builders[256],int originX,int originZ,
    const BedrockSurfaceColumnContext contexts[256],const BedrockSurfaceAdjustmentChunkInput *adjustment,
    const uint32_t *blocks,size_t height,const float surfaceNoise[256],uint32_t bedrockState,
    BedrockRandom *rng,uint32_t *output,BedrockCappedSurfaceColumnResult results[256]);
/* Resolves and folds vanilla adjustments for default, swamp and frozen
 * builders before dispatch. Those contexts must not supply adjustments.
 * Other builders retain their supplied contexts. Setup seed, biome identities,
 * registry and buffer origin remain explicit; chunk output is atomic. */
int applyBedrockSurfaceChunkWithAdjustmentsModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    const BedrockLegacyMesaSurfaceChunkColumn legacy[256],const BedrockSteepSurfaceChunkInput *steep,
    const BedrockSurfaceAdjustmentChunkInput *adjustment,int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256]);
/* Biome-ID form of the adjustment-aware mixed chunk driver; uses the same
 * audited default climate identities as prepareBedrockSurfaceChunkBiomeAssetsModel.
 * adjustment->biomes is ignored; all other adjustment inputs are required. */
int applyBedrockSurfaceChunkWithBiomeAdjustmentsModel(int release,const int biomeIds[256],
    const BedrockSurfaceColumnContext contexts[256],const int builders[256],
    const BedrockBiomeTemperatureNoise *fixedNoise,const BedrockFrozenSurfaceChunkInput *frozen,
    const BedrockMesaSurfaceChunkColumn118 mesa[256],const BedrockLegacyMesaSurfaceChunkColumn legacy[256],
    const BedrockSteepSurfaceChunkInput *steep,const BedrockSurfaceAdjustmentChunkInput *adjustment,
    int originX,int originZ,const uint32_t *blocks,size_t height,const float noise[256],
    uint32_t floorState,uint32_t upperState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256]);
/* Mixed NONE/default/swamp/frozen/legacyMesa/modernMesa. Version-specific
 * metadata arrays read only for their selected builders; NULL allowed otherwise.
 * Explicit setup/biome/registry/positioned-MT inputs. Native Xouter/Zinner,
 * blocks(X*16+Z)*height+Y, metadata/results Z*16+X. Whole-chunk atomicity,
 * output may alias blocks; other buffers disjoint. Old APIs retain support sets.
 */
int applyBedrockSurfaceChunkWithMesaModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    const BedrockLegacyMesaSurfaceChunkColumn legacy[256],int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256]);
/* Mixed NONE/default/swamp/frozen/modernMesa. mesa[Z*16+X] read only for
 * modernMesa columns; NULL allowed if none. Explicit noise/registry/biome
 * metadata and positioned MT. LegacyMesa/other dimensions UNSUPPORTED.
 * Native Xouter/Zinner, blocks(X*16+Z)*height+Y; allmetadata/results Z*16+X.
 * Atomic whole chunk; output may alias blocks, other buffers disjoint.
 */
int applyBedrockSurfaceChunkWithMesa118Model(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,const BedrockMesaSurfaceChunkColumn118 mesa[256],
    int originX,int originZ,const uint32_t *blocks,size_t height,const float noise[256],
    uint32_t floorState,uint32_t upperState,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256]);
/* Extends the preceding API to frozen columns. frozen/fixedNoise required if
 * any frozen column exists; frozen can be NULL otherwise. Other builder kinds
 * remain UNSUPPORTED. Same native layouts, order and whole-chunk atomicity.
 */
int applyBedrockSurfaceChunkWithFrozenModel(int release,const BedrockSurfaceColumnContext contexts[256],
    const int builders[256],const BedrockBiomeTemperatureNoise *fixedNoise,
    const BedrockFrozenSurfaceChunkInput *frozen,int originX,int originZ,
    const uint32_t *blocks,size_t height,const float noise[256],uint32_t floorState,uint32_t upperState,
    BedrockRandom *rng,uint32_t *output,BedrockSurfaceColumnRandomResult results[256]);
int sampleBedrockTerrainColumnGridModel(const BedrockGenerator *g,
    const BedrockJaggedNoise *jaggedNoise, const Spline *jaggedSpline,
    int chunkX, int chunkZ, const BedrockTerrainColumnBlend *blends,
    const struct BedrockBlendingNoise *blendingNoise, BedrockTerrainColumnGrid *output);

/* Density caller 0x3355770's three raw 5x5x41 grids, X,Z,Y order.
 * Origin is chunkX*4, floor(heightBias/8), chunkZ*4. heightBias is the raw
 * dimension signed-short +0xc8 field. World-border chunk domain +/-1875000.
 * No column parameters, caves, slides, cached density or final output yet.
 * Invalid inputs/failed sampling preserve the complete output object.
 */
typedef struct BedrockTerrainDensityInputs {
    float first[1025], second[1025], selector[1025];
} BedrockTerrainDensityInputs;
int sampleBedrockTerrainDensityInputsModel(int release,
    const BedrockTerrainNoise *noise, int chunkX, int chunkZ, int16_t heightBias,
    BedrockTerrainDensityInputs *output);

/* 0x3355aad..0x3355bb9, immediately before the cave shaper. Three raw grid
 * values, absolute vertical cell coordinate and explicit native column fields
 * +0x14/+0x18/+0x1c. These fields are not asserted to be raw spline values.
 * Grid pair scaled by 1/512 and blended with clamp(selector*.05+.5).
 * Gradient is ((1-cellY*8/128)+field14+field1c)*field18; positives multiply
 * by 4 before addition. Finite inputs/output required; errors preserve output.
 */
int combineBedrockTerrainDensityModel(int release, float first, float second,
    float selector, int cellY, const float columnFields[3], float *output);
/* Assemble all1025 cells immediately before cave shaping from explicit raw
 * grids and a containing column grid. Selects chunk*4..chunk*4+4 columns.
 * heightBias is raw signed dimension short; Y cells begin floor(heightBias/8).
 * Output capacity>=1025; errors preserve output. No cave/slide/final processing.
 */
int combineBedrockTerrainDensityGridModel(int release,
    const BedrockTerrainDensityInputs *inputs, const BedrockTerrainColumnGrid *columns,
    int chunkX, int chunkZ, int16_t heightBias, float *output, size_t capacity);

/* Native33aecf0 branch composition from explicit helper/noise outputs.
 * Terms are not world-seeded here: roughness=33af280, spaghetti3D=33af3c0,
 * entrances=33aef80, cheese=33afa10, spaghetti2D=33af6b0, pillars=33af0a0,
 * layerNoise is the normalized DoublePerlin at cave bundle+310.
 * density<-150 bypasses terms/scale entirely; density<200 needs first3terms;
 * dense branch needs all fields. Native instance scale is128. Finite consumed
 * inputs/result required, errors preserve output. No helper sampling yet.
 */
typedef struct BedrockCaveTerms {
    float roughness,spaghetti3D,entrances,cheese,spaghetti2D,pillars,layerNoise;
} BedrockCaveTerms;
int shapeBedrockCaveDensityModel(int release, float density, float scale,
    const BedrockCaveTerms *terms, float *output);

/* Seeded33af280 roughness: named spaghetti_roughness(-5,[1]) and
 * spaghetti_roughness_modulator(-8,[1]), each two banks. Pointer-free state.
 * Coordinates are the native cave helper's float triplet (caller units).
 * Returns (.4-abs(roughness))*((modulator+1)*.05), native float order.
 * Inherits modern Perlin finite/int32 conversion guards; atomic errors.
 */
typedef struct BedrockCaveRoughnessNoise { PerlinNoise fields[2][2]; } BedrockCaveRoughnessNoise;
int initBedrockCaveRoughnessNoiseModel(int release,
    BedrockCaveRoughnessNoise *noise, uint64_t worldSeed);
int sampleBedrockCaveRoughnessModel(int release,
    const BedrockCaveRoughnessNoise *noise, const float coordinates[3], float *output);

/* Native33af3c0, named 3d_1/3d_2/3d_rarity/3d_thickness fields (-7/-7/-11/-8),
 * each [1] with two banks. Caller supplies native cave float coordinates.
 * Rarity samples (X+X,Y,Z+Z); shape fields sample coords*(1/rarity).
 * Pointer-free state. Modern point-Perlin guards/atomic errors as above.
 */
typedef struct BedrockSpaghetti3DNoise { PerlinNoise fields[4][2]; } BedrockSpaghetti3DNoise;
int initBedrockSpaghetti3DNoiseModel(int release, BedrockSpaghetti3DNoise *noise,
    uint64_t worldSeed);
int sampleBedrockSpaghetti3DModel(int release, const BedrockSpaghetti3DNoise *noise,
    const float coordinates[3], float *output);
/* Explicit normalized field-output arithmetic, independent of noise sampling.
 * Rarity threshold ties select upper bucket; output clamped[-1,1].
 */
int combineBedrockSpaghetti3DModel(int release, float rarityNoise,
    float thicknessNoise, float shape1, float shape2, float *output);

/* Native33af6b0 seeded2D helper. Four named [1] fields: shape(-7), elevation
 * (-8), modulator(-11), thickness(-11). baseElevation is work-object+8, an
 * explicit native dimension-derived float; value8 bypasses elevation sampling.
 * Caller coordinates are native helper units. Errors preserve output.
 */
typedef struct BedrockSpaghetti2DNoise { PerlinNoise fields[4][2]; } BedrockSpaghetti2DNoise;
int initBedrockSpaghetti2DNoiseModel(int release, BedrockSpaghetti2DNoise *noise,
    uint64_t worldSeed);
int sampleBedrockSpaghetti2DModel(int release, const BedrockSpaghetti2DNoise *noise,
    const float coordinates[3], float baseElevation, float *output);
int combineBedrockSpaghetti2DModel(int release, float modulator, float thickness,
    float shape, float elevation, float y, float baseElevation, float *output);

enum BedrockCaveBodyField { BEDROCK_CAVE_ENTRANCE, BEDROCK_CAVE_LAYER, BEDROCK_CAVE_CHEESE };
/* Native cave_entrance(-7,[.4,.5,1]), cave_layer(-8,[1]), cave_cheese(-8,
 * [.5,1,2,1,2,1,0,2,0]). Owned active Perlins, no interior pointers.
 * Sampling field selects native coordinate transform/arithmetic: entrance
 * (.75X,.5Y,.75Z)+vertical fade+.37; layer(X,8Y,Z) raw normalized noise;
 * cheese(X,Y*float(2/3),Z)+.27 clamped[-1,1]. Input units are shaper triplet.
 * Modern point-Perlin guards apply; invalid inputs/errors preserve outputs.
 */
typedef struct BedrockCaveBodyNoise {
    PerlinNoise entrance[6],layer[2],cheese[14];
} BedrockCaveBodyNoise;
int initBedrockCaveBodyNoiseModel(int release, BedrockCaveBodyNoise *noise,
    uint64_t worldSeed);
int sampleBedrockCaveBodyNoiseModel(int release, const BedrockCaveBodyNoise *noise,
    int field, const float coordinates[3], float *output);

/* Native33af0a0: pillar(-7,[1,1]), pillar_rareness(-8,[1]), thickness(-8,[1]).
 * Main noise uses (25X,.3Y,25Z); other fields use original helper triplet.
 * Values <=float.03 return finite -FLT_MAX sentinel. Atomic errors.
 */
typedef struct BedrockPillarNoise { PerlinNoise pillar[4],rarity[2],thickness[2]; } BedrockPillarNoise;
int initBedrockPillarNoiseModel(int release, BedrockPillarNoise *noise, uint64_t worldSeed);
int sampleBedrockPillarModel(int release, const BedrockPillarNoise *noise,
    const float coordinates[3], float *output);
int combineBedrockPillarModel(int release, float pillar, float rarity,
    float thickness, float *output);

/* Complete seeded33aecf0 cave state and sampling, default native scale128.
 * Pointer-free owned state. Only fields consumed by the density branch are
 * sampled. Base elevation=float(heightBias)*.125, without floor division.
 * density<-150 bypasses noise/coordinates entirely (may be NULL).
 * No slides, cached density, auxiliary/final noise, aquifers or blocks.
 */
typedef struct BedrockCaveNoise {
    BedrockCaveRoughnessNoise roughness;
    BedrockSpaghetti3DNoise spaghetti3D;
    BedrockSpaghetti2DNoise spaghetti2D;
    BedrockCaveBodyNoise body;
    BedrockPillarNoise pillars;
} BedrockCaveNoise;
int initBedrockCaveNoiseModel(int release, BedrockCaveNoise *noise, uint64_t worldSeed);
int sampleBedrockCaveDensityModel(int release, const BedrockCaveNoise *noise,
    const float coordinates[3], int16_t heightBias, float density, float *output);
/* Native3355770 cave coordinates from chunk origin and 5x5x41 X/Z/Y grid.
 * Output capacity>=1025; both arrays hold1025 floats and may alias. Atomic
 * on any failure. Does not run later density stages or infer blending state.
 */
int shapeBedrockCaveGridModel(int release, const BedrockCaveNoise *noise,
    int chunkX, int chunkZ, int16_t heightBias, const float *density,
    float *output, size_t capacity);

/* Native33556d0 top slide followed by3355bd2 bottom slide. Raw signed
 * dimension shorts+c8/+ca, vertical index0..255. Top factor is
 * (floor(top/8)-floor(bottom/8)-index-8)*.5, target-10; bottom factor=index/3,
 * target15. Native float arithmetic, finite input/result, atomic errors.
 */
int applyBedrockDensitySlidesModel(int release, float density,
    int16_t bottom, int16_t top, int verticalIndex, float *output);
typedef struct BedrockCachedDensityEntry {
    float distance,density;
    uint8_t present;
} BedrockCachedDensityEntry;
/* Final rawdensity transformations in3355770: slides then optional33549b0
 * cached-density arithmetic. Array order X/Z/Y,1025 cells. NULL entries means
 * no cached entries, not a claim about actual world/provider state. Unused
 * absent-entry floats ignored. Atomic output; arrays may alias input/output.
 * Auxiliary arrays/aquifers/blocks are separate and not generated here.
 */
int finishBedrockDensityGridModel(int release, const float *density,
    int16_t bottom, int16_t top, const BedrockCachedDensityEntry *entries,
    float *output, size_t capacity);

/* Seeded Overworld rawdensity pipeline state. Contains generator/spline
 * interior pointers: initialize at final address, do not copy/move. No owned
 * heap allocations. All named noise components derive from the same64bit seed.
 */
typedef struct BedrockDensityNoise {
    BedrockGenerator generator;
    BedrockJaggedNoise jagged;
    SplineStack jaggedStorage;
    Spline *jaggedSpline;
    BedrockTerrainNoise terrain;
    BedrockCaveNoise caves;
    BedrockBlendingNoise blending;
} BedrockDensityNoise;
int initBedrockDensityNoiseModel(int release, BedrockDensityNoise *noise, uint64_t worldSeed);
/* Complete native3355770 rawdensity stages: seeded columns/explicit blending,
 * terrain grids, pre-cave combination, seeded caves, slides/explicit cache.
 * Outputs1025 floats in X/Z/Y order. Does not generate auxiliary arrays,
 * interpolated blocks, aquifers, surface or population. NULL blend/cache arrays
 * select absent context/entries; actual provider state is not inferred.
 * Modern point-noise guards may reject far jagged coordinates. Errors preserve
 * output; explicit metadata may alias it. Requires initialized state above.
 */
int sampleBedrockRawDensityGridModel(int release, const BedrockDensityNoise *noise,
    int chunkX, int chunkZ, int16_t bottom, int16_t top,
    const BedrockTerrainColumnBlend *blends, const BedrockCachedDensityEntry *entries,
    float *output, size_t capacity);

/* Native346c070 noodle auxiliary fields, four named single-octave[1]
 * DoublePerlins: toggle/thickness(-8), ridgeA/ridgeB(-7). Pointer-free state.
 * Native33b0100 output order toggle,thickness,ridgeA,ridgeB, each clamped[-1,1].
 * Ridges use coordinates*float(8/3). Density<-150 retains fresh work-grid
 * defaults (all1), bypassing state/coordinates; otherwise all fields sampled.
 * Does not yet interpolate or apply noodle effects to block density.
 */
typedef struct BedrockNoodleNoise { PerlinNoise fields[4][2]; } BedrockNoodleNoise;
int initBedrockNoodleNoiseModel(int release, BedrockNoodleNoise *noise, uint64_t worldSeed);
int sampleBedrockNoodleNoiseModel(int release, const BedrockNoodleNoise *noise,
    const float coordinates[3], float density, float output[4]);
/* Seeded raw-density and noodle fields at the native 5x5x41 lattice.
 * Caller initializes both noise states with the same world seed. Explicit
 * blending/cache metadata has the raw-density API's semantics. Atomic output;
 * no structure adaptation, other auxiliary fields, aquifers or block types.
 */
typedef struct BedrockBlockDensityGrid {
    float raw[1025];
    float noodle[4][1025];
    int16_t heightBias;
} BedrockBlockDensityGrid;
int sampleBedrockBlockDensityGridModel(int release, const BedrockDensityNoise *noise,
    const BedrockNoodleNoise *noodle, int chunkX, int chunkZ,
    int16_t bottom, int16_t top, const BedrockTerrainColumnBlend *blends,
    const BedrockCachedDensityEntry *entries, BedrockBlockDensityGrid *output);
/* Local x/z0..15,y0..319 relative to floor(heightBias/8)*8. Interpolates
 * raw and four noodle fields then applies native squeeze/noodle cut. This is
 * density before structure adaptation and fluid/solid selection. Atomic error.
 */
int sampleBedrockBlockDensityModel(int release, const BedrockBlockDensityGrid *grid,
    int localX, int localY, int localZ, float *output);
/* Native33578d0 depth_based_layer named stream, forked from the world-seed
 * root: returns its first two outputs as positional-factory words. Does not
 * resolve registry blocks. Atomic argument errors.
 */
int initBedrockBaseStoneFactoryModel(int release, uint64_t factory[2], uint64_t worldSeed);
/* Native33afae0 base-stone choice before ore-vein replacement. Explicit
 * positional-factory words from object+8/+10, not a world seed. Returns1 for
 * object+18 alternate block, 0 for caller's default. Does not resolve registry
 * blocks or construct the factory. Position hash retains native int32 X
 * multiplication, signed int64 shift, wrap and xoroshiro zero fallback.
 * Atomic error; does not mutate factory. Y<0 selects alternate; Y>8 default.
 */
int selectBedrockBaseStoneModel(int release, const uint64_t factory[2],
    int blockX, int blockY, int blockZ, int *alternate);
/* Native346d220 named fields, pointer-free owned state: veininess(-8),
 * veinA/B(-7), gap(-5), all amplitude[1]. Sampler order matches this array;
 * scales coordinates1.5/4/4/1 and clamps each field[-1,1]. No density gate,
 * lattice interpolation, positional factory or ore block selection implied.
 * Initialized state required, finite consumed coordinates; atomic errors.
 */
typedef struct BedrockOreNoise {
    PerlinNoise fields[4][2];
    uint64_t factory[2];
} BedrockOreNoise;
int initBedrockOreNoiseModel(int release, BedrockOreNoise *noise, uint64_t worldSeed);
int sampleBedrockOreNoiseModel(int release, const BedrockOreNoise *noise,
    const float coordinates[3], float output[4]);
/* Native three auxiliary lattices (veininess,A,B), same X/Z/Y layout as raw
 * density. Below-150 cells retain all1 constructor defaults. Chunk coordinates
 * within +/-1875000; Y origin=floor(heightBias/8)*8. Only active cells require
 * initialized noise. Output can alias density; errors preserve all output.
 * Gap is sampled at block coordinates later, not stored in this lattice.
 */
int sampleBedrockOreGridModel(int release, const BedrockOreNoise *noise,
    int chunkX, int chunkZ, int16_t heightBias, const float density[1025],
    float output[3][1025]);
/* Native346cd90 ore replacement using explicit interpolated veininess/A/B,
 * directly sampled gap, positional factory words, and two native record Y
 * bounds (positive first, nonpositive second). Returns0=default,1/2/3=
 * positive record pointer slots+0/+8/+10,4/5/6=nonpositive slots. Registry
 * identities/factory construction are separate. Only consumed fields must
 * be finite. No RNG mutation; errors preserve choice. Block coords convert
 * to native float before hashing; rounded coordinates outside int32 rejected.
 */
int selectBedrockOreVeinModel(int release, const uint64_t factory[2],
    const int bounds[2][2], int blockX, int blockY, int blockZ,
    const float fields[3], float gap, int *choice);
/* Seeded pre-structure density and ore selection. All three initialized noise
 * states must use the same seed. Grid owns no pointers; metadata is explicit
 * as in raw-density builder. No block IDs, fluids, surfaces or population.
 */
typedef struct BedrockSolidDensityGrid {
    BedrockBlockDensityGrid density;
    float ore[3][1025];
    int chunkX,chunkZ;
} BedrockSolidDensityGrid;
int sampleBedrockSolidDensityGridModel(int release, const BedrockDensityNoise *noise,
    const BedrockNoodleNoise *noodle, const BedrockOreNoise *ore,
    int chunkX, int chunkZ, int16_t bottom, int16_t top,
    const BedrockTerrainColumnBlend *blends, const BedrockCachedDensityEntry *entries,
    BedrockSolidDensityGrid *output);
/* Local coordinates as block-density sampler. Produces pre-structure density
 * and ore slot0..6 (selector convention above). Nonpositive density skips ore,
 * reporting slot0. Default native record bounds0..50/-60..-8. Gap sampled at
 * block coordinates on positive path; no actual block registry selection.
 * Outputs must be disjoint; atomic errors, may alias grid storage.
 */
int sampleBedrockSolidDensityModel(int release, const BedrockSolidDensityGrid *grid,
    const BedrockOreNoise *ore, int localX, int localY, int localZ,
    float *density, int *oreChoice);
/* Explicit nearest-three aquifer-site composition from33adeb0. Sites sorted
 * by native nearest order; squared distances0..INT32_MAX, fluid levels signed
 * short range, lava flags0/1. barrier is the already sampled native noise at
 * (X,Y*.5,Z), used only if a pair's shape is in[-2,2]. No site discovery,
 * fluid-status generation, barrier seeding or world caches. Below Y=-54,
 * sites may be NULL: returns lava at level-54, zero correction, update at-55.
 * Atomic errors. Result correction is added only to nonpositive density.
 */
typedef struct BedrockAquiferSite {
    int32_t distanceSquared,fluidLevel;
    uint8_t lava;
} BedrockAquiferSite;
typedef struct BedrockAquiferResult {
    int fluidLevel;
    float densityCorrection;
    uint8_t lava,needsUpdate;
} BedrockAquiferResult;
int combineBedrockAquiferModel(int release, int blockY,
    const BedrockAquiferSite sites[3], float barrier, BedrockAquiferResult *output);
/* Native33adeb0 nearest-three site geometry from explicit positional factory
 * words. Does not construct factory or determine fluid status. World X/Z
 * within +/-30000000, Y in signed-short range. Searches12 cells, preserves
 * native later-site-first distance ties, integer coordinates and RNG order.
 * Atomic output; no cache required for deterministic fresh-site coordinates.
 */
typedef struct BedrockAquiferPoint {
    int x,y,z;
    int32_t distanceSquared;
} BedrockAquiferPoint;
int findBedrockAquiferSitesModel(int release, const uint64_t factory[2],
    int blockX, int blockY, int blockZ, BedrockAquiferPoint output[3]);
/* Native33ae820 fluid-status decision from13 signed-short terrain heights
 * and explicit noise values [floodedness,spread,lava]. Height offsets in
 * 16-block units: (-2,-1),(-1,-1),(0,-1),(1,-1),(-3,0),(-2,0),(-1,0),
 * (0,0),(1,0),(-2,1),(-1,1),(0,1),(1,1). Provider absence is not modeled.
 * Only consumed noise values must be finite; may pass NULL on height bypass.
 * No seeded noise/height lookup. Returns fluid level and lava flag, atomic
 * errors; result correction/update fields are zero (not pressure evaluation).
 */
int getBedrockAquiferStatusModel(int release, int blockY, int16_t seaLevel,
    const int16_t heights[13], const float noises[3], BedrockAquiferResult *output);
/* Native33504b0 seeded noise bundle, no interior pointers. Public field order
 * barrier,floodedness,spread,lava; native storage swaps the last two fields.
 * Single octave[1] at -3,-7,-5,-1. Factory is named minecraft:aquifer fork.
 */
typedef struct BedrockAquiferNoise {
    PerlinNoise fields[4][2];
    uint64_t factory[2];
} BedrockAquiferNoise;
int initBedrockAquiferNoiseModel(int release, BedrockAquiferNoise *noise, uint64_t worldSeed);
/* Field-specific native coordinates from integer block position: barrier
 * (X,Y*.5,Z), floodedness(X,Y*.67,Z), spread(floorX/16,floorY/40*5/7,
 * floorZ/16), lava(floorX/64,floorY/40,floorZ/64). Raw normalized outputs,
 * no clamping. X/Z within30million,Ysignedshort. Atomic errors.
 */
int sampleBedrockAquiferNoiseModel(int release, const BedrockAquiferNoise *noise,
    int blockX, int blockY, int blockZ, float output[4]);
/* Composed seeded aquifer model with explicit terrain heights for each of the
 * three nearest sites, in findBedrockAquiferSitesModel order. Each row uses
 * the13 offsets documented for getBedrockAquiferStatusModel. No height-provider
 * inference. Below-54 bypass permits NULL noise/heights. Output atomic.
 * Site Y must remain within the status model's signed-short domain. No cache,
 * structure adaptation, fluid block registry or final block choice implied.
 */
int sampleBedrockAquiferModel(int release, const BedrockAquiferNoise *noise,
    int blockX, int blockY, int blockZ, int16_t seaLevel,
    const int16_t heights[3][13], BedrockAquiferResult *output);
/* Preliminary terrain height from3355270. Explicit already blended native
 * column offset/factor (jaggedness and noise are not used). Scans cell39..0,
 * density gradient minus90, slides, first value>50; no hit returns32767.
 * Height wraps signed short as native. Atomic errors; no provider cache or
 * seeded column/blending lookup. This is the aquifer height, not surface Y.
 */
int getBedrockPreliminaryHeightModel(int release, float offset, float factor,
    int16_t bottom, int16_t top, int16_t *height);
/* Seeded quart preliminary-height provider3355270: climate/offset/factor
 * column then explicit33547b0 blending and preliminary scan. No jagged-noise
 * sampling; does not inherit far-jagged limits. NULL blend=context absent,
 * not inferred world state. Requires seeded Overworld generator; atomic error.
 * Quart domain +/-7500032 includes aquifer height queries beyond world border.
 */
int sampleBedrockPreliminaryHeightModel(const BedrockGenerator *g,
    const BedrockBlendingNoise *blendingNoise, int quartX, int quartZ,
    int16_t bottom, int16_t top, const BedrockTerrainColumnBlend *blend, int16_t *height);
/* Modern default lower-bound provider. Samples the 4x4 quart grid in X,Z
 * order and expands height-minus-eight into Z*16+X exclusive scan bounds.
 * Chunk origin must be 16-aligned. blends, if supplied, contains 16 explicit
 * X*4+Z blend contexts; NULL means absent contexts. Atomic outputs. */
int sampleBedrockSurfaceLowerBoundsModel(const BedrockGenerator *g,
    const BedrockBlendingNoise *blendingNoise,int originX,int originZ,int16_t bottom,int16_t top,
    const BedrockTerrainColumnBlend blends[16],int lowerBounds[256]);
/* Combine terrain/provider asset preparation with sampled default lower bounds.
 * bottom is both dimension minimum and the aligned buffer origin. Explicit
 * provider seed, registry, blending and specialized metadata retain the
 * limitations of the component APIs. All outputs are atomic and disjoint. */
int prepareBedrockTerrainSurfaceWithLowerBoundsModel(const BedrockGenerator *g,uint32_t providerSeed,
    const BedrockBlendingNoise *blendingNoise,int originX,int16_t bottom,int originZ,int16_t top,
    size_t height,const uint32_t *blocks,uint32_t airState,int mesa118,
    const BedrockTerrainColumnBlend blends[16],const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],uint16_t heightMap[256],int selectedBiomes[256],
    int builders[256],BedrockSurfaceColumnContext output[256]);
/* Adds vanilla cold/relative-sea metadata to the preceding preparation.
 * temperatureNoise uses initBedrockBiomeTemperatureNoiseModel; all other
 * provider, blending and output contracts are unchanged. */
int prepareBedrockTerrainSurfaceWithTemperatureModel(const BedrockGenerator *g,uint32_t providerSeed,
    const BedrockBlendingNoise *blendingNoise,const BedrockBiomeTemperatureNoise *temperatureNoise,
    int originX,int16_t bottom,int originZ,int16_t top,int16_t worldSeaLevel,size_t height,
    const uint32_t *blocks,uint32_t airState,int mesa118,const BedrockTerrainColumnBlend blends[16],
    const BedrockSurfaceNamedState *states,size_t stateCount,const BedrockSurfaceColumnContext input[256],
    uint16_t heightMap[256],int selectedBiomes[256],int builders[256],BedrockSurfaceColumnContext output[256]);
typedef struct BedrockTerrainSurfacePipeline {
    const BedrockGenerator *generator;
    const BedrockSurfaceNoise *surfaceNoise;
    const BedrockSurfaceAdjustmentNoise *adjustmentNoise;
    const BedrockBiomeTemperatureNoise *temperatureNoise;
    const BedrockOverworldSurfaceSetup *surfaceSetup; /* optional shared setup */
    const BedrockBlendingNoise *blendingNoise;
    const BedrockTerrainColumnBlend *blends; /* optional 16, X*4+Z */
    const BedrockSurfaceNamedState *states;
    size_t stateCount;
    const BedrockSurfaceColumnContext *contexts; /* 256, Z*16+X */
    const BedrockFrozenSurfaceChunkInput *frozen;
    const BedrockMesaSurfaceChunkColumn118 *mesa;
    const BedrockMesaSurfaceChunkColumn118 *vanillaMesa; /* shared noise/states/bands */
    const BedrockLegacyMesaSurfaceChunkColumn *legacy;
    const BedrockSteepSurfaceChunkInput *steep;
    uint32_t providerSeed,airState,floorState,upperState;
    int chunkX,chunkZ,mesa118,deriveVanillaSteep,deriveVanillaFrozenTemperature,deriveVanillaSpecialized;
    int16_t bottom,top,worldSeaLevel;
} BedrockTerrainSurfacePipeline;
/* Prepare and paint an explicit pre-surface Overworld terrain buffer using
 * the vanilla provider, generated height map, lower bounds, temperatures,
 * surface noise and adjustment models. rng must already be positioned at the
 * first surface stage; specialized metadata and registry facts are explicit.
 * surfaceSetup may provide temperature and adjustment noise; when supplied,
 * adjustmentNoise and temperatureNoise must both be NULL.
 * A frozen input with noise=NULL uses surfaceSetup's frozen noise; a vanillaMesa
 * input with noise and/or bands=NULL uses the corresponding setup fields.
 * deriveVanillaSpecialized=1 derives frozen, modern Mesa and swamp states from
 * the registry as needed. It requires surfaceSetup and mesa118=1, and excludes
 * explicit frozen/Mesa/legacy inputs and deriveVanillaFrozenTemperature.
 * deriveVanillaSteep=1 derives steep metadata from vanilla biome assets and
 * requires steep=NULL; otherwise the supplied steep input is used as before.
 * deriveVanillaFrozenTemperature=1 derives frozen-column temperature metadata
 * and requires frozen with temperatures=NULL and initialized shape noise.
 * vanillaMesa optionally supplies shared Mesa noise/states/bands; per-column
 * flags come from vanilla biome assets and its buffer origin comes from bottom.
 * It cannot be combined with mesa and requires mesa118=1.
 * No features/population or independent game parity is implied. Output may
 * alias blocks; results and RNG must be disjoint. All errors are atomic. */
int applyBedrockTerrainSurfacePipelineModel(const BedrockTerrainSurfacePipeline *pipeline,
    const uint32_t *blocks,size_t height,BedrockRandom *rng,uint32_t *output,
    BedrockSurfaceColumnRandomResult results[256]);
/* Seeded sites->native preliminary heights->status->pressure. Initialized
 * generator/aquifer state must share seed. Optional blends[3][13] correspond
 * to nearest-site and height-offset order above; NULL=context absent. Only
 * queried entries consumed; no inference of actual cache/blending metadata.
 * Below-54 bypass permits NULL states. Atomic output. No structures/blocks.
 */
int sampleBedrockTerrainAquiferModel(const BedrockGenerator *g,
    const BedrockAquiferNoise *noise, const BedrockBlendingNoise *blendingNoise,
    int blockX, int blockY, int blockZ, int16_t bottom, int16_t top, int16_t seaLevel,
    const BedrockTerrainColumnBlend blends[3][13], BedrockAquiferResult *output);
/* Native3353fc0 final density/fluid boundary. cutDensity is after squeeze/
 * noodle; structureDelta is the already computed adaptation (0 when absent).
 * Positive after adaptation ignores aquifer; otherwise requires its result
 * and adds pressure. Registry slot identities remain explicit below. Does not
 * perform positive-density base-stone/ore selection or build structures.
 */
enum BedrockFluidSelection {
    BEDROCK_SELECT_SOLID=0,
    BEDROCK_SELECT_AIR,                 /* global53cfdc8 */
    BEDROCK_SELECT_NORMAL_FLUID,        /* minecraft:water, global53d1070 */
    BEDROCK_SELECT_LAVA_FLUID,          /* minecraft:lava, global53d10f8 */
    BEDROCK_SELECT_UPDATING_FLUID,      /* minecraft:flowing_water, global53d1128 */
    BEDROCK_SELECT_UPDATING_LAVA         /* minecraft:flowing_lava, global53d1120 */
};
typedef struct BedrockFluidSelectionResult {
    float density;
    int selection;
    uint8_t needsUpdate;
} BedrockFluidSelectionResult;
int selectBedrockDensityFluidModel(int release, float cutDensity, float structureDelta,
    int blockY, const BedrockAquiferResult *aquifer, int allowFluidUpdate,
    BedrockFluidSelectionResult *output);
/* Explicit structure-adaptation box helpers, native3095380 and2c56030.
 * min/max XYZ inclusive, X/Z within30million, Y signedshort, min<=max.
 * Kernel is caller's24^3 native table, index((dz+12)*24+dx+12)*24+dy+12;
 * dx/dz are nonnegative distance outside box, dy=Y-anchorY. Only consumed
 * table value must be finite; NULL allowed outside kernel. Scales byfloat.8.
 * Bury helper clamps Y tobox, truncates float(verticalDistance*.5), sums
 * integer squares with native32bit wrap, sqrt/falloff then clamp. Native
 * negative wrapped sum produces NaN which MAXSS replaces with0. No record
 * discovery/kernel construction; atomic output.
 */
typedef struct BedrockDensityBox { int min[3],max[3]; } BedrockDensityBox;
int sampleBedrockStructureKernelModel(int release, const BedrockDensityBox *box,
    int anchorY, const float *kernel, int blockX, int blockY, int blockZ, float *output);
int sampleBedrockStructureBuryModel(int release, const BedrockDensityBox *box,
    int blockX, int blockY, int blockZ, float *output);
typedef struct BedrockRadialDensityRecord {
    BedrockDensityBox box;
    int anchorY,pivotX,pivotZ;
    float radius,lowerRadius,upperRadius;
    const float *kernel;
} BedrockRadialDensityRecord;
typedef struct BedrockKernelDensityRecord {
    BedrockDensityBox box;
    int anchorY;
    const float *kernel;
} BedrockKernelDensityRecord;
/* Native2c55cb0: clamp vertical reference to[anchorY,box.maxY], radial
 * distance from pivotXZ/referenceY, radius plus lower/upper addition selected
 * by Y>anchorY, weight1.5-distance/radius if inside positive radius else0.
 * Kernel indexing as above, without the .8 multiplier. Explicit record only.
 */
int sampleBedrockStructureRadialModel(int release, const BedrockRadialDensityRecord *record,
    int blockX, int blockY, int blockZ, float *output);
/* Native2c56d80 ordered sum: radial then kernel records. Bury records are
 * evaluated only if sum+inputDensity<=0. Returns delta to add to input, not
 * resulting density. Empty groups may be NULL; bypassed bury group ignored.
 * Atomic errors, valid accessible record/table storage required. No discovery
 * of structures or construction of the native24^3 kernel.
 */
int sampleBedrockStructureAdaptationModel(int release, float inputDensity,
    int blockX, int blockY, int blockZ,
    const BedrockRadialDensityRecord *radial, size_t radialCount,
    const BedrockKernelDensityRecord *kernels, size_t kernelCount,
    const BedrockDensityBox *bury, size_t buryCount, float *output);
/* Native2c55dd0 structure kernel.24^3 entries Z/X/Y outer-to-inner, offsets
 * -12..11; float half-Y, powf(float e,negative squared-distance/16), native
 * inverse-sqrt bit approximation/Newton step and -.5 scaling. No pointers or
 * structures owned. Host powf may differ by small rounding error from native
 * Windows CRT; operation boundaries outside powf retained. Atomic errors.
 */
int initBedrockStructureKernelModel(int release, float *kernel, size_t capacity);
/* Native3095420 adaptation geometry from an inclusive piece box: expand X/Z
 * by2, anchor=minY+groundDelta, pivot=expandedMin+floor(inclusiveWidth/2),
 * radius=max(width,depth)*.5. Initializes radial lower/upper additions to0,
 * associates caller's kernel. Record collectors may supply additions later.
 * Expanded box/pivot/anchor must fit model domains; atomic errors. Does not
 * discover pieces, decide adaptation mode or infer ground delta.
 */
int initBedrockStructureGeometryModel(int release, const BedrockDensityBox *piece,
    int groundDelta, const float *kernel, BedrockRadialDensityRecord *output);
/* Native piece adaptation modes from2e0ef30:0=kernel,1=radial(lower1/upper5),
 * 2=bury(original box),other values=no record. Input order must be the native
 * collector order within each group; no cache traversal, deduplication or
 * layout generation implied. Geometry for modes0/1 uses3095420. Bury evaluated
 * only when earlier groups+inputDensity<=0. Returns delta; errors atomic.
 */
typedef struct BedrockDensityPiece {
    BedrockDensityBox box;
    int groundDelta,mode;
} BedrockDensityPiece;
int sampleBedrockPieceAdaptationModel(int release, const BedrockDensityPiece *pieces,
    size_t count, const float *kernel, float inputDensity,
    int blockX, int blockY, int blockZ, float *output);
/* Inputs to3353fc0 sequence beyond the owned density/ore grids. States share
 * seed. Structure layout/order, blending metadata and base-stone positional
 * factory remain explicit; no provider-state inference. Generator/aquifer used
 * only on nonpositive adapted density; ore/baseFactory only on final solid.
 */
typedef struct BedrockTerrainSelectionContext {
    const BedrockGenerator *generator;
    const BedrockOreNoise *ore;
    const BedrockAquiferNoise *aquifer;
    const BedrockBlendingNoise *blending;
    const BedrockDensityPiece *pieces;
    size_t pieceCount;
    const float *structureKernel;
    const uint64_t *baseFactory;
    const BedrockTerrainColumnBlend (*heightBlends)[13];
    int16_t top,seaLevel; /* Native dimension+ca upper bound and+cc sea level. */
    int allowFluidUpdate;
} BedrockTerrainSelectionContext;
typedef struct BedrockTerrainSelectionResult {
    BedrockFluidSelectionResult fluid;
    int baseAlternate,oreChoice;
} BedrockTerrainSelectionResult;
/* Symbolic block states for the default vanilla terrain pipeline. These are
 * library identifiers, not legacy IDs or runtime palette IDs. GRANITE means
 * minecraft:stone[stone_type=granite]; other entries are named default states.
 * Surfaces, features and subsequent population can replace these blocks.
 */
enum BedrockTerrainBlock {
    BEDROCK_TERRAIN_STONE, BEDROCK_TERRAIN_DEEPSLATE,
    BEDROCK_TERRAIN_AIR, BEDROCK_TERRAIN_WATER, BEDROCK_TERRAIN_LAVA,
    BEDROCK_TERRAIN_FLOWING_WATER, BEDROCK_TERRAIN_FLOWING_LAVA,
    BEDROCK_TERRAIN_COPPER_ORE, BEDROCK_TERRAIN_RAW_COPPER_BLOCK,
    BEDROCK_TERRAIN_GRANITE, BEDROCK_TERRAIN_DEEPSLATE_IRON_ORE,
    BEDROCK_TERRAIN_RAW_IRON_BLOCK, BEDROCK_TERRAIN_TUFF
};
/* Resolve a successful selection result to the default vanilla block state.
 * Only consumes base/ore choices for solids. Atomic argument errors.
 */
int resolveBedrockTerrainBlockModel(int release, const BedrockTerrainSelectionResult *selection,
    int *block);
/* Exact named-state binding for all13 terrain outputs, indexed by
 * BEDROCK_TERRAIN_*. Requires {} references except stone_type=granite for
 * granite. Optional minecraft: prefix; duplicate identical mappings allowed,
 * conflicting/collapsed tokens invalid; missing states UNSUPPORTED. Atomic.
 */
int bindBedrockTerrainStatesModel(int release, const BedrockSurfaceNamedState *states,
    size_t count, uint32_t tokens[13]);
/* Native registry/material facts for a BEDROCK_TERRAIN_* symbolic state.
 * Lets terrain enum values index the initial surface registry without guessed
 * palette IDs. Granite's native block type is stone. Variant is initialized0
 * and unused for these states by the surface model. Additional surface states
 * and runtime palette binding remain separate. Atomic output errors.
 */
int getBedrockTerrainSurfaceFactsModel(int release, int block, BedrockSurfaceBlockFacts *output);
/* Complete composed density/adaptation/aquifer/abstract selection order.
 * Positive final density selects base then ore; fluids/air report both0.
 * Returns explicit slots, not registry block IDs. Atomic errors, no mutation.
 */
int sampleBedrockTerrainSelectionModel(int release, const BedrockSolidDensityGrid *grid,
    const BedrockTerrainSelectionContext *context, int localX, int localY, int localZ,
    BedrockTerrainSelectionResult *output);
/* Owned world-seeded terrain noise. Initialize at its final address; contains
 * interior pointers and must not be copied/moved. Experimental vanilla density
 * pipeline only: structure/provider/blending metadata remains explicit.
 */
typedef struct BedrockTerrainState {
    BedrockDensityNoise density;
    BedrockSurfaceNoise surface;
    BedrockNoodleNoise noodle;
    BedrockOreNoise ore;
    BedrockAquiferNoise aquifer;
    uint64_t baseFactory[2];
} BedrockTerrainState;
int initBedrockTerrainStateModel(int release, BedrockTerrainState *state, uint64_t worldSeed);
int generateBedrockTerrainGridModel(const BedrockTerrainState *state,
    int chunkX, int chunkZ, int16_t bottom, int16_t top,
    const BedrockTerrainColumnBlend *blends, const BedrockCachedDensityEntry *entries,
    BedrockSolidDensityGrid *output);
typedef struct BedrockTerrainMetadata {
    const BedrockDensityPiece *pieces;
    size_t pieceCount;
    const float *structureKernel;
    const BedrockTerrainColumnBlend (*heightBlends)[13];
    int16_t top,seaLevel;
    int allowFluidUpdate;
} BedrockTerrainMetadata;
typedef struct BedrockOverworldHeightsModel {
    int16_t minimumY,maximumY,seaLevel;
} BedrockOverworldHeightsModel;

/* Already selected native version metadata, not a serialized world setting.
 * Bytes at native offsets68/69/70 are retained explicitly: flag70's broader
 * meaning is unresolved. Nonzero bytes are true. Only prerelease presence is
 * needed when comparing against the fixed release threshold1.18.0; build
 * metadata is ignored by native equality/order. Context/preset selection
 * remains a caller responsibility; baseGameVersion parsing is provided below.
 */
typedef struct BedrockHeightVersionModel {
    uint16_t major,minor,patch;
    uint8_t nativeFlag68,nativeFlag69,nativeFlag70,hasPrerelease;
} BedrockHeightVersionModel;
/* Direct321e0f0 version gate against1.18.0; actual input version without context
 * fallback. nativeFlag68 is not consulted by this native gate.
 */
int getBedrockMesaBuilderVersionModel(int release,const BedrockHeightVersionModel *version,int *output);
/* Fresh baseGameVersion wrapper1c5b2f0: accepts optional minor/patch and '*',
 * validates suffixes then discards prerelease/build metadata. Components use
 * Microsoftatoi saturation toINT_MAX followed by16-bit truncation. Native
 * parseStatus:0=complete/wildcard,1=missing minor/patch,2=malformed (empty
 * output metadata). Malformed strings are a modeled result, not API errors.
 * Errors are atomic; output and parseStatus must not overlap. Does not parse
 * NBT, choose missing-setting defaults, or select between context candidates.
 */
int parseBedrockBaseGameVersionModel(int release, const char *text,
    BedrockHeightVersionModel *output, int *parseStatus);
/* Native2b80ad0 predicate with the pinned threshold initialized to1.18.0.
 * Empty/uninitialized metadata falls back to wildcard; flag70 rejects;
 * wildcard accepts. Errors leave output unchanged.
 */
int getBedrockModernHeightPredicateModel(int release,
    const BedrockHeightVersionModel *version, int *output);
/* Native31c8e00/31c90b0 bounds and sea-level selection. generatorMode is the
 * explicit native settings value (getter defaults1). modernHeights is the
 * already-resolved native version/feature predicate, not inferred from seed.
 * Mode0:0..128; modes1/2: modern -64..320 else0..256; other modes:0..256.
 * Mode2 sea5, others63. Optional configuredBounds[2] overrides the height
 * pair before mode selection, matching the configured entry path. Atomic.
 */
int selectBedrockOverworldHeightsModel(int release, int generatorMode, int modernHeights,
    const int16_t configuredBounds[2], BedrockOverworldHeightsModel *output);
/* Decoded inputs to the inspected compound-settings loader/height chooser.
 * generatorMode must be the effective mode after caller preset overrides.
 * storedTemplate:-1=absent,0=false,1=true; baseGameVersion:NULL=absent.
 * initialTemplate and hasPrid are booleans. initialVersion is constructor A;
 * B is the verified mode cap (1.17.40 for0, wildcard otherwise). No NBT,
 * identifier parsing, callback effects or preset discovery is implied.
 */
typedef struct BedrockOverworldHeightSettingsModel {
    BedrockHeightVersionModel initialVersion;
    int generatorMode,initialTemplate,hasPrid,storedTemplate;
    const char *baseGameVersion;
    const int16_t *configuredBounds;
} BedrockOverworldHeightSettingsModel;
/* Resolves template/missing-version fallbacks, parses stored versions with
 * native wildcard reuse behavior, and chooses bounds/sea level. Atomic errors.
 * Fresh parser above intentionally has a different initialization contract.
 */
int resolveBedrockOverworldHeightsModel(int release,
    const BedrockOverworldHeightSettingsModel *settings, BedrockOverworldHeightsModel *output);
typedef struct BedrockTerrainBlockResult {
    BedrockTerrainSelectionResult selection;
    int block; /* enum BedrockTerrainBlock */
} BedrockTerrainBlockResult;
/* Grid must be generated from this state, with matching top/bottom metadata.
 * Atomic output errors. No surface/feature/population placement is included.
 */
int sampleBedrockTerrainBlockModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid, const BedrockTerrainMetadata *metadata,
    int localX, int localY, int localZ, BedrockTerrainBlockResult *output);
/* Sample16x16 columns over a window of the existing grid's localY0..319.
 * Output[(X*16+Z)*height+Y] contains caller registry tokens, bound from states.
 * firstY is relative to floor(grid heightBias/8)*8, not implicit worldY.
 * Grid/state/top/bottom matching remains a caller precondition. Atomic output
 * errors; no surface/features/population. Does not extend vertical coverage
 * beyond the existing5x5x41 model. Output may alias grid; other metadata must
 * remain valid throughout the call.
 */
int sampleBedrockTerrainBlockVolumeModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid, const BedrockTerrainMetadata *metadata,
    const BedrockSurfaceNamedState *states, size_t count, int firstY, size_t height,
    uint32_t *output);
/* Compose the existing terrain-volume and surface models for a grid whose
 * aligned height bias is the dimension bottom. Uses the pipeline registry and
 * an explicitly positioned surface RNG; grid/state provenance and blend and
 * structure metadata remain caller responsibilities. The grid covers at most
 * 320 vertical blocks. All errors preserve output, results and RNG. */
int applyBedrockTerrainGridSurfaceModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid,const BedrockTerrainMetadata *metadata,
    const BedrockTerrainSurfacePipeline *pipeline,size_t height,BedrockRandom *rng,
    uint32_t *output,BedrockSurfaceColumnRandomResult results[256]);
typedef struct BedrockSubchunkPaletteModel {
    uint32_t palette[4096];
    uint16_t indices[4096]; /* (X*16+Z)*16+Y */
    uint32_t paletteCount;
    uint8_t bitsPerBlock;
} BedrockSubchunkPaletteModel;
/* Native2b2c0f0 first-seen palette selection for one16-block vertical slice
 * of a16xheightx16 token buffer. NativeX/Z/Y traversal and bit widths
 * 0,1,2,3,4,5,6,8,16. Tokens are opaque symbolic states, not runtime IDs.
 * Validates only the consumed slice; UINT32_MAX is reserved. Atomic output,
 * which may alias input. No packed-word or wire serialization is implied.
 */
int buildBedrockSubchunkPaletteModel(int release, const uint32_t *blocks,
    size_t height, int firstY, BedrockSubchunkPaletteModel *output);
/* Number of bottom-up16-block slices transferred by the native chunk driver.
 * Highest non-air buffer index starts0, so an all-air buffer still returns1.
 * Height must be a multiple16 in16..32768. Tokens use exact equality with
 * airState; UINT32_MAX is reserved. Validates whole buffer; atomic errors.
 * This count does not assign absolute dimension/subchunk Y coordinates.
 */
int countBedrockGeneratedSubchunksModel(int release, const uint32_t *blocks,
    size_t height, uint32_t airState, size_t *output);
/* Chunk-constructor initial state for an in-range subchunk: modes 0, 1 and 4
 * use air; mode 3 uses the default client_request_placeholder_block state.
 * Other modes retain a native null handle and are UNSUPPORTED. Tokens are
 * caller-owned symbolic IDs; UINT32_MAX is invalid when selected. Atomic. */
int getBedrockChunkInitialFillModel(int release,int mode,uint32_t airState,
    uint32_t placeholderState,uint32_t *output);
/* Initialize an entire aligned dimension volume with the selected in-range
 * state; both aligned subchunk endpoints must fit signed 8-bit labels. The
 * default generator's chunk-creation path supplies mode 0; callers
 * selecting other paths must provide their actual mode. Atomic errors. */
int initializeBedrockChunkVolumeModel(int release,const BedrockOverworldHeightsModel *heights,
    int mode,uint32_t airState,uint32_t placeholderState,uint32_t *output);
/* Transfer bottom-up generated slices into an explicitly initialized dimension
 * volume. Bounds must be16-aligned with positive span<32768; generatedHeight
 * is16-aligned and at most that span. Both buffers use nativeX/Z/Y order.
 * Copies countBedrockGeneratedSubchunksModel()*16 blocks per column from the
 * generated buffer; retains the rest of initialVolume. This includes one
 * slice for all-air input. Initial contents/settings are caller inputs.
 * Atomic volume/count errors; output may alias either input, but must not
 * overlap transferredSubchunks. No palette IDs or absolute label inference.
 */
int transferBedrockGeneratedVolumeModel(int release, const BedrockOverworldHeightsModel *heights,
    const uint32_t *generated, size_t generatedHeight, uint32_t airState,
    const uint32_t *initialVolume, uint32_t *output, size_t *transferredSubchunks);
/* Compose grid generation, surface painting and initialized dimension-volume
 * transfer. Dimension bounds/sea must match the pipeline; generatedHeight is
 * an aligned window at the bottom, at most 320. NULL initialVolume selects the
 * default generator's fresh air-filled chunk; non-NULL supplies explicit
 * contents. RNG is explicitly positioned. Output may alias initialVolume; output, count, results and
 * RNG otherwise must be disjoint. Every error preserves all published outputs. */
int applyBedrockTerrainGridDimensionModel(const BedrockTerrainState *state,
    const BedrockSolidDensityGrid *grid,const BedrockTerrainMetadata *metadata,
    const BedrockTerrainSurfacePipeline *pipeline,const BedrockOverworldHeightsModel *heights,
    size_t generatedHeight,const uint32_t *initialVolume,BedrockRandom *rng,
    uint32_t *output,size_t *transferredSubchunks,BedrockSurfaceColumnRandomResult results[256]);
/* Generate the density grid and apply the dimension model in one operation.
 * gridBlends/gridEntries have the same explicit absent-context semantics as
 * generateBedrockTerrainGridModel; provider, structures and positioned surface
 * RNG remain caller inputs. Errors preserve published output, count and RNG. */
int generateBedrockTerrainDimensionModel(const BedrockTerrainState *state,
    const BedrockTerrainColumnBlend *gridBlends,const BedrockCachedDensityEntry *gridEntries,
    const BedrockTerrainMetadata *metadata,const BedrockTerrainSurfacePipeline *pipeline,
    const BedrockOverworldHeightsModel *heights,size_t generatedHeight,const uint32_t *initialVolume,
    BedrockRandom *rng,uint32_t *output,size_t *transferredSubchunks,
    BedrockSurfaceColumnRandomResult results[256]);
typedef struct BedrockPackedSubchunkModel {
    uint32_t words[2048];
    uint32_t wordCount;
    uint8_t bitsPerBlock;
} BedrockPackedSubchunkModel;
/* Pack logical indices into native32bit words, floor(32/bits) lanes/word.
 * Entries never cross words. Width16 uses12 index bits in each16bit lane.
 * Optional initialWords must contain exactly the consumed word count; native
 * read/modify/write preserves all other bits. NULL with initialCount0 chooses
 * canonical zero padding, not a claim about native allocator contents.
 * Validates count/width/indices; palette tokens are not consumed. Atomic output.
 */
int packBedrockSubchunkIndicesModel(int release, const BedrockSubchunkPaletteModel *palette,
    const uint32_t *initialWords, size_t initialCount, BedrockPackedSubchunkModel *output);
/* Native 5x5x41 grid interpolation, X outer/Z middle/Y inner. Local block
 * coordinates: x/z 0..15, y 0..319 relative to floor(heightBias/8)*8.
 * Z then X then Y, preserving native float rounding. Only eight consumed
 * corners must be finite; errors preserve output. Output may alias grid.
 * This samples a field, not a block type or the subsequent noodle cut.
 */
int interpolateBedrockDensityGridModel(int release, const float grid[1025],
    int localX, int localY, int localZ, float *output);

/* Native3353fc0 squeeze then33afeb0 noodle cut from already interpolated
 * raw density and toggle/thickness/ridgeA/ridgeB. Raw density*.005 clamps
 * [-1,1], then .5*x-(x*x)*(x/24) in native float order. Noodle applies only
 * above signed16wrap(heightBias+4), squeezed density>0, toggle>=0.
 * Only consumed fields must be finite; fields may be NULL on early bypass.
 * Does not include structure adaptation, aquifers or block selection.
 */
int applyBedrockNoodleDensityModel(int release, float rawDensity, int blockY,
    int16_t heightBias, const float fields[4], float *output);

/* Default modern 1.18.30 climate constructor (0x33abd10), including full-width
 * seed mixing, MD5 named streams, zero-state fallbacks and float coefficients.
 * Initializes 46 active Perlins. Owns interior pointers: initialize at final
 * address, do not copy/move. Invalid arguments leave output unchanged.
 * Does not establish biome classification, cached heights or blending parity.
 */
int initBedrockClimateNoiseModel(int release, BedrockClimateNoise *noise,
    uint64_t worldSeed);

/* Experimental 1.19.0-1.26.50 ancient-city climate input model. Its backing
 * object uses the existing 1.18 climate implementation: the pinned 1.18/1.19
 * native constructors, point samplers, offset-spline builders and several
 * major helpers match after relocation. The 1.20/1.21/1.21.90/1.21.130/1.26.10/1.26.30/1.26.50 paths reuse this model
 * and do not establish separate 1.20/1.21 climate/factory audits. Uninspected dependencies and game parity
 * remain unverified. Generated saved biome volumes use a separate jittered
 * lattice and cache path, so direct climate certification is not a reliable
 * world biome classifier. Initialize at the final address and do not copy/move,
 * because the backing generator owns interior pointers. This is climate only,
 * not a Deep Dark classifier or a complete ancient-city viability check. */
typedef struct BedrockAncientCityClimateModel {
    BedrockGenerator backing;
} BedrockAncientCityClimateModel;
int initBedrockAncientCityClimateModel(int release,
    BedrockAncientCityClimateModel *model, uint64_t worldSeed);
/* Sample T,H,C,erosion,depth,weirdness at block X/Z and city Y=-27.
 * X/Z must be within [-30000000,30000000]. Errors preserve output. */
int sampleBedrockAncientCityClimateModel(const BedrockAncientCityClimateModel *model,
    int blockX, int blockZ, int64_t parameters[6]);

/* Select the native provider's jittered eight-block lattice sample used for
 * a generated biome-volume block at city height Y=-27. providerSeed is the
 * low 32 bits of the Level seed. This yields a sample coordinate, not a biome
 * or a city viability result: the source can use cached/blended biome data.
 * X/Z must be within the world border; errors preserve output. */
int selectBedrockAncientCityStoredBiomeLatticeModel(int release, uint32_t providerSeed,
    int blockX, int blockZ, Pos3 *samplePosition);

/* Model the final noise gate of the native 1.19 cached-biome helper, after a
 * cached biome and column value have already been found. quartX/quartZ are the
 * helper's quart coordinates; noise and columnValue are caller-supplied cache
 * inputs. Returns the gate value and whether it accepts the cached entry.
 * Does not locate cache entries, initialize their noise, or sample a biome.
 * Errors preserve both outputs. */
int checkBedrockAncientCityBiomeCacheGateModel(int release,
    const DoublePerlinNoise *noise, int quartX, int quartZ, float columnValue,
    float *gateValue, int *acceptCache);

/* Update one cache column's nearest boundary-sample distance from one source
 * chunk. boundary has the native 16 perimeter heights; INT16_MAX means that
 * a sample is absent. targetQuartX/Z are the destination's quart position;
 * sourceChunkX/Z identify the chunk whose 5x5 quart boundary is considered.
 * Already-resolved destination columns never update. A sample is considered
 * only within 28 quarts; strictly closer distances replace currentDistance.
 * Supply FLT_MAX for a new column and pass each source chunk in native order.
 * This models the distance only, not biome copying, height blending, sample
 * discovery, or whether the entry remains present. nearestBoundary is -1 if
 * this call did not update. Errors preserve both outputs. */
int updateBedrockAncientCityCacheDistanceModel(int release, int targetQuartX,
    int targetQuartZ, int sourceChunkX, int sourceChunkZ,
    const int16_t boundary[16], int destinationResolved, float currentDistance,
    float *distance, int *nearestBoundary);

typedef struct BedrockAncientCityBoundaryBiomes {
    const uint8_t *values; /* native palette-index bytes, bottom to top */
    size_t count;          /* zero means this boundary has no biome data */
} BedrockAncientCityBoundaryBiomes;

typedef struct BedrockAncientCityCacheBoundaryUpdate {
    float distance;
    int nearestBoundary; /* -1 when this source did not win */
    uint8_t paletteIndex; /* 255 means no cached biome */
} BedrockAncientCityCacheBoundaryUpdate;

/* Apply one source chunk's nearest-boundary distance and Y=-27 biome-byte
 * copy to a city cache column. Biome arrays contain native palette indices,
 * not normalized biome IDs. sourceMinY is their block-coordinate bottom;
 * each byte spans four blocks. When a closer source wins, absent/out-of-range
 * biome data replaces the previous index with 255, just as a present byte
 * replaces it. Otherwise the supplied current index is retained.
 * The caller supplies the boundary metadata and destination's current state;
 * this does not find source chunks, decode their data, resolve palette indices,
 * or model later changes to the cache. Errors preserve result. */
int updateBedrockAncientCityCacheBoundaryModel(int release, int targetQuartX,
    int targetQuartZ, int sourceChunkX, int sourceChunkZ, int sourceMinY,
    const int16_t boundary[16], const BedrockAncientCityBoundaryBiomes biomes[16],
    int destinationResolved, float currentDistance, uint8_t currentPaletteIndex,
    BedrockAncientCityCacheBoundaryUpdate *result);

/* Conservative proof for a caller-supplied 1.19.0 default-factory climate
 * point, ordered as above. The caller must establish that the Deep Dark biome
 * is enabled and that the default factory is in use. When the Deep Dark leaf
 * is strictly closer than all surface/cave depth ranges, returns OK and sets
 * *isDeepDark=1. If a known cave, ocean, swamp or mushroom-island leaf is strictly closer,
 * sets *isDeepDark=0.
 * Otherwise returns UNSUPPORTED, preserving output. The climate model
 * above remains experimental and no world-generation parity is implied. */
int certifyBedrockAncientCityDeepDarkModel(int release, int deepDarkEnabled,
    const int64_t parameters[6], int *isDeepDark);

/* Experimental estimate for a caller-supplied climate point: compares the
 * 1.19 Deep Dark leaf against the transcribed 1.18.30 non-Deep-Dark entries.
 * It assumes the 1.19 default factory's competing ranges are the same; that
 * assumption is not established, so this is not a certificate and can be
 * wrong. Tie or input outside +/-30000 returns UNSUPPORTED preserving output.
 * The caller must separately establish that Deep Dark and the default factory
 * are enabled. It does not sample a world or model biome-cache blending. */
int estimateBedrockAncientCityDeepDarkClimateModel(int release,
    const int64_t parameters[6], int *isDeepDark);

/* Apply the stored-biome lattice, experimental climate model and the above
 * estimate at city height. This is a world-position estimate, not a city
 * viability check: it assumes the default factory, enabled Deep Dark and no
 * cached/blended biome overrides. The 1.19 competing ranges and general game
 * parity remain unverified. Errors preserve output. */
int estimateBedrockAncientCityStoredDeepDarkModel(const BedrockAncientCityClimateModel *model,
    uint32_t providerSeed, int blockX, int blockZ, int *isDeepDark);

typedef struct BedrockAncientCityCandidateEstimate {
    Pos candidate; /* regional candidate chunk origin */
    int deepDark; /* reference-guided biome estimate */
    int climateCertified; /* certificate applies only to sampled climate inputs */
} BedrockAncientCityCandidateEstimate;

/* Estimate the native candidate's direct Y=-27 climate lookup for the seed in
 * model. Uses a proven climate-distance subset when possible, and otherwise
 * the 1.18-derived estimate above. Assumes the default biome factory, enabled
 * Deep Dark, and no cached/blended biome override. This does not establish a
 * city exists: climate, cache behavior, terrain, and 1.19 factory parity remain
 * unverified. A certified climate result is not a world-generation proof.
 * Output is unchanged on errors or inconclusive ties. */
int estimateBedrockAncientCityCandidateBiomeModel(const BedrockAncientCityClimateModel *model,
    int regionX, int regionZ, BedrockAncientCityCandidateEstimate *result);

typedef struct BedrockAncientCityCacheEstimate {
    BedrockAncientCityCandidateEstimate candidate;
    int usedCache;
} BedrockAncientCityCacheEstimate;

/* Candidate biome estimate with an explicitly supplied native cache entry.
 * If hasCachedBiome is 1, cachedDeepDark is the already-resolved cached biome
 * predicate, and noise/columnValue are the cache gate inputs at the candidate
 * chunk origin's quart X/Z. An accepted gate returns that predicate with
 * usedCache=1. A missing or rejected entry falls back to the experimental
 * direct-climate candidate estimate above. The caller must establish that the
 * entry is present and corresponds to the candidate's exact Y=-27 lookup;
 * this API does not find, decode, initialize, or predict cache contents.
 * Flags must be 0/1. When noise is NULL the model's seeded shift noise is used;
 * callers may supply explicit noise when modeling another source. The
 * fallback retains all limitations of the estimate above. Errors preserve
 * result. This does not establish that a city was generated. */
int estimateBedrockAncientCityCandidateBiomeWithCacheModel(
    const BedrockAncientCityClimateModel *model, int regionX, int regionZ,
    int hasCachedBiome, int cachedDeepDark, const DoublePerlinNoise *noise,
    float columnValue, BedrockAncientCityCacheEstimate *result);

typedef struct BedrockAncientCityBoundarySource {
    int chunkX, chunkZ, minY;
    const int16_t *heights; /* 16 native perimeter heights */
    const BedrockAncientCityBoundaryBiomes *biomes; /* 16 rows */
    int destinationResolved; /* supplied placement-time cache flag */
} BedrockAncientCityBoundarySource;

typedef struct BedrockAncientCityCacheSourceChunk {
    int chunkX, chunkZ;
    int near; /* native flag: both offsets are in [-1,1] */
} BedrockAncientCityCacheSourceChunk;

/* Enumerate the 193 source chunk coordinates traversed by the 1.19 cache
 * builder for a destination chunk: offsets -7..7 in X-major order, retaining
 * offsets whose squared distance is at most 64. `near` identifies the native
 * 3x3 special-case flag, not whether boundary data exists. Passing NULL and
 * zero capacity reports the required count; insufficient capacity reports it
 * without writing chunks. This does not load or filter source metadata. */
int getBedrockAncientCityCacheSourceChunksModel(int release, int chunkX, int chunkZ,
    BedrockAncientCityCacheSourceChunk *chunks, size_t capacity, size_t *count);

typedef struct BedrockAncientCityBoundaryEstimate {
    BedrockAncientCityCacheEstimate estimate;
    float distance;
    uint8_t paletteIndex;
} BedrockAncientCityBoundaryEstimate;

/* Compose ordered source-boundary updates, palette resolution and the cache
 * gate for a regional city candidate. sources and their flags must describe
 * the native order and cache state at each update; initialDistance and
 * initialPaletteIndex are the existing destination state (normally FLT_MAX
 * and 255 for an empty column). palette contains normalized biome IDs in
 * native palette-index order; -1 denotes an unavailable/null entry.
 * A missing or out-of-range entry takes the experimental climate fallback.
 * noise=NULL uses the model's seeded shift noise. This does not discover or
 * decode sources, determine cache presence, establish factory/terrain parity,
 * or prove a city generated. All errors leave result unchanged. */
int estimateBedrockAncientCityCandidateFromBoundariesModel(
    const BedrockAncientCityClimateModel *model, int regionX, int regionZ,
    const BedrockAncientCityBoundarySource *sources, size_t sourceCount,
    float initialDistance, uint8_t initialPaletteIndex,
    const int *palette, size_t paletteCount, const DoublePerlinNoise *noise,
    BedrockAncientCityBoundaryEstimate *result);

/* Native point climate inputs (0x33ad410), ordered T,H,C,E,depth,weirdness.
 * X/Z are block coordinates within [-30000000,30000000], floored to quarts;
 * Y is narrowed with signed-short wrap, then used directly in block units.
 * Requires a seeded Overworld generator. Native float warp/noise/default
 * offset construction and float*10000 truncation; no biome classification,
 * column cache or blending. Errors preserve the six output values.
 */
int sampleBedrockClimatePointModel(const BedrockGenerator *g, int blockX,
    int blockY, int blockZ, int64_t parameters[6]);

/* Explicit native classifier tree view. Siblings occupy a contiguous slice;
 * ranges are seven inclusive signed intervals (the last is the offset axis).
 * Internal ranges must enclose descendants as in the native constructed tree.
 * Lookup reproduces 64-bit wraparound squared distances and signed comparisons,
 * first-child tie behavior, and an optional cached leaf (UINT32_MAX for none).
 * Native tree construction, entry order and biome tokens are caller inputs.
 * Visited nodes are bounds/metadata checked; depth 64 / one-million-visit limits
 * reject cycles/excessive traversal. Unvisited branches are not validated.
 * NO_CANDIDATE for an empty internal tree. Errors/no candidate preserve *leaf.
 */
typedef struct BedrockClimateTreeNode
{
    int64_t range[7][2];
    uint32_t firstChild, childCount;
    uint8_t isLeaf;
} BedrockClimateTreeNode;

/* One native 1.19.0.5 deep-dark climate leaf, with ranges in T,H,C,erosion,
 * depth,weirdness,offset order and climate values scaled by 10000. This is
 * only an input to a complete classifier; it cannot by itself decide whether
 * a climate point is deep dark. It does not construct the remaining biome
 * tree or compute climate from a 1.19 world seed. Output unchanged on error. */
int getBedrockAncientCityDeepDarkClimateLeaf(int release,
    BedrockClimateTreeNode *leaf);
int findBedrockClimateTreeLeafModel(int release,
    const BedrockClimateTreeNode *nodes, size_t nodeCount,
    const int64_t point[7], uint32_t cachedLeaf, uint32_t *leaf);

enum BedrockClimateTreeSortMode {
    BEDROCK_CLIMATE_SORT_MIDPOINT,
    BEDROCK_CLIMATE_SORT_ABSOLUTE_MIDPOINT,
    BEDROCK_CLIMATE_SORT_CENTER_SUM,
};
/* Native record ordering over an index permutation, without moving tree nodes.
 * Axis 0..6 starts a cyclic lexicographic comparison; CENTER_SUM ignores axis.
 * Uses native wrapping midpoint math and the audited MSVC-style sort's swaps
 * and heap ties, not the host qsort. No tree construction/registry mapping.
 * All referenced ranges/indices are validated before mutation. Empty lists
 * may use NULL indices; nodes and nonzero nodeCount are always required.
 * Indices/storage must not overlap nodes. Errors preserve the index list.
 */
int sortBedrockClimateTreeIndicesModel(int release,
    const BedrockClimateTreeNode *nodes, size_t nodeCount,
    uint32_t *indices, size_t count, int axis, int mode);

/* Native nine-way construction from explicit ordered leaves. Builds sibling-
 * contiguous nodes for the lookup model; leafSources maps output leaves to
 * input indices (UINT32_MAX on internal nodes). Input leaves must have valid
 * ranges, isLeaf=1 and no children. Internal temporary allocation is freed.
 * With both output arrays NULL and capacity 0, returns the required count.
 * Insufficient capacity sets *nodeCount and preserves arrays; other errors
 * preserve all outputs. Output arrays must not overlap each other.
 * Returns UNSUPPORTED if native float bucket sizing fails to reduce a list.
 * Does not provide the game's entries or biome registry mapping.
 */
int buildBedrockClimateTreeModel(int release,
    const BedrockClimateTreeNode *leaves, size_t leafCount,
    BedrockClimateTreeNode *nodes, uint32_t *leafSources,
    size_t capacity, size_t *nodeCount);

/* Default ordered 1.18.30 leaf ranges with project BiomeID mapping.
 * Static native transcription; independent emission parity remains open.
 * Count-only: both arrays NULL, capacity zero. Insufficient capacity reports
 * the count without changing arrays; other errors preserve all outputs.
 * Output arrays must not overlap. Does not change public biome generation.
 */
int getBedrockClimateLeavesModel(int release, BedrockClimateTreeNode *leaves,
    int *biomeIds, size_t capacity, size_t *leafCount);

/* Seeded native-climate/default-tree Overworld biome model, project BiomeID.
 * Requires setup/applySeed at the generator's final address. Inherits native
 * point coordinate limits/Y wrapping. No cache; atomic errors. Experimental:
 * default entries/emission and independent tree oracles are validated;
 * public Overworld queries use this classifier. Full game parity remains open.
 */
int getBedrockNativeBiomeModel(const BedrockGenerator *g, int blockX,
    int blockY, int blockZ, int *biome);
/* Native climate lookup with an explicit leaf cache. Initialize *cachedLeaf to
 * UINT32_MAX for a new native column; successful calls update both outputs.
 * The cache belongs to this model's static default tree. Atomic errors. */
int getBedrockNativeBiomeCachedModel(const BedrockGenerator *g,int blockX,int blockY,int blockZ,
    uint32_t *cachedLeaf,int *biome);
/* Experimental vanilla provider point: choose the native 8-block jittered
 * lattice cell, then classify its block coordinates with the existing native
 * climate model. providerSeed is explicit. No cache, blending/custom provider
 * or runtime registry override is modeled; classifier tie behavior may differ
 * from a native cached traversal. Output is atomic. */
int getBedrockSurfaceProviderBiomeModel(const BedrockGenerator *g,uint32_t providerSeed,
    int blockX,int blockY,int blockZ,int *biome);
/* Sample all 256 modern surface biome positions after native height-map
 * processing, with a separate ordered tree cache per lattice X/Z column.
 * Origin X/Z must be 16-aligned; Y origin must be 8-aligned. sampleY and
 * height follow selectBedrockSurfaceBiomeVolumeModel. Atomic. */
int sampleBedrockSurfaceProviderBiomesModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,const int16_t sampleY[256],int output[256]);
/* Generate the decoded modern provider biome volume in Y,Z,X order. Uses
 * the same alignment, cache and provider limitations as the surface sampler.
 * outputCount must hold 256*height entries; errors preserve output. */
int genBedrockSurfaceProviderVolumeModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,int *output,size_t outputCount);
/* Uses low32(g->seed) as the Level seed used by the vanilla provider. Caller
 * must initialize g with the resolved Level seed, including any overrides. */
int sampleBedrockSeededSurfaceProviderBiomesModel(const BedrockGenerator *g,
    int originX,int originY,int originZ,size_t height,const int16_t sampleY[256],int output[256]);
/* Sample the experimental default provider and bind its installed ordinary
 * surface assets. Same cache, provider and registry limitations apply. */
int prepareBedrockSurfaceProviderAssetsModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,const int16_t sampleY[256],int mesa118,
    const BedrockSurfaceNamedState *states,size_t stateCount,const BedrockSurfaceColumnContext input[256],
    int builders[256],BedrockSurfaceColumnContext output[256],int selectedBiomes[256]);
/* Derive the generated nonair height map, local biome sampling heights and
 * surface scan caps from explicit pre-surface blocks, then select and bind
 * vanilla provider assets. Inputs retain the provider/registry limitations
 * above; lower scan bounds and specialized metadata remain caller-supplied.
 * blocks use X,Z,Y order. originY must fit signed 16 bits. All output arrays
 * must be disjoint; context output may alias input. Errors preserve outputs. */
int prepareBedrockTerrainSurfaceProviderModel(const BedrockGenerator *g,uint32_t providerSeed,
    int originX,int originY,int originZ,size_t height,const uint32_t *blocks,uint32_t airState,
    int mesa118,const BedrockSurfaceNamedState *states,size_t stateCount,
    const BedrockSurfaceColumnContext input[256],uint16_t heightMap[256],int selectedBiomes[256],
    int builders[256],BedrockSurfaceColumnContext output[256]);

/* Native valid-cache-entry terrain blend (0x350a9e0). Inputs/outputs are
 * native offset, factor and jaggedness triplets. Weight is the cached distance
 * before native 1/28 scaling; height truncates then wraps to signed short.
 * Explicit inputs only: no cache discovery, world seeding or terrain scan.
 * Finite inputs required; height must truncate within int32. Atomic errors;
 * output may alias parameters. Native float operation boundaries are retained.
 */
int blendBedrockTerrainParametersModel(int release, const float parameters[3],
    float cachedWeight, float cachedHeight, float output[3]);

/* Native four-corner terrain-patch sample (0x308e020). Four interleaved
 * weight/height pairs in 00,01,10,11 order; local quart x/z are 0..3.
 * Returns interpolated height and smoothed/clamped weight, in that order.
 * Perturbation is explicit; no provider lookup or seeded noise implied.
 * Finite inputs required. Atomic errors; output may overlap corners.
 */
int sampleBedrockTerrainPatchModel(int release, const float corners[8],
    int localX, int localZ, float perturbation, float output[2]);

/* Eight-octave minecraft:blending simplex state. No internal pointers. */
int initBedrockBlendingNoiseModel(int release, BedrockBlendingNoise *noise,
    uint64_t worldSeed);
/* Raw native simplex sum; caller applies 1/255 normalization and 0.15
 * when using it as a terrain-patch perturbation. Coordinates must be finite
 * within +/-30,000,000. State must come from the initializer. Atomic errors.
 */
int sampleBedrockBlendingNoiseModel(int release, const BedrockBlendingNoise *noise,
    float x, float z, float *value);

/* Saved 0x2d record fallback arithmetic from 0x2a975a0. Caller supplies
 * the 256 decoded biome bytes and registry +0x58 float properties, with a
 * parallel presence mask (zero means null native registry pointer).
 * Missing/out-of-range entries contribute zero; denominator remains 256.
 * No storage reads, numeric-ID mapping or world-cache discovery implied.
 * Registry count is 0..256; arrays may be NULL only for count zero.
 * Present properties must be finite. Atomic errors; ordered float sum.
 */
int getBedrockStoredHeightModel(int release, const uint8_t biomeIds[256],
    const float *properties, const uint8_t *present, size_t registryCount,
    float *height);

/* Build the legacy terrain patch from explicit neighbor optional heights.
 * Grid index (dx+5)*11+(dz+5), dx/dz=-5..5; native radius squared <=36.
 * Corners are distance/weighted-height pairs in 00,01,10,11 order.
 * No provider or storage lookup. Relative integer geometry is equivalent
 * within native world chunk bounds. Absent result has zeroed corners.
 * Finite participating heights required; atomic errors, outputs disjoint.
 */
int buildBedrockTerrainPatchModel(int release, const float heights[121],
    const uint8_t present[121], float corners[8], int *hasPatch);

/* Native present-patch conversion following interpolation in 0x308e140.
 * Parameters use that helper's shifted offset units (caller adds 0.51875
 * before entering it). patchSample is [height,smoothed weight] from the
 * interpolator, weight 0..1. heightBias is the raw dimension +0xc8 short.
 * Retains native signed-short wraps and truncation. Finite input required;
 * out-of-int32 truncations are rejected atomically. Output may alias inputs.
 * No absent-patch handling or outer offset shift implied.
 */
int convertBedrockTerrainPatchModel(int release, const float parameters[3],
    const float patchSample[2], int16_t heightBias, float output[3]);

/* Legacy patch branch of 0x33547b0 composed with seeded perturbation.
 * Unshifted source parameters; quart X/Z within +/-7,500,032 (aquifer margin). A nonnull
 * corners array is a present patch whose origin leaves local X/Z in 0..3.
 * NULL corners means absent: retains native outer offset add/sub rounding.
 * Blending noise is required only for a present patch. Explicit provider
 * inputs; does not model the alternative +0xc40 blending-context branch.
 * Atomic errors; output may alias parameters or corners.
 */
int applyBedrockLegacyTerrainPatchModel(int release, const BedrockBlendingNoise *noise,
    const float parameters[3], const float *corners, int quartX, int quartZ,
    int originQuartX, int originQuartZ, int16_t heightBias, float output[3]);

/* Valid cached-density entry arithmetic from 0x33549b0. Caller handles
 * context/entry presence and vertical index. Weight is raw cached distance,
 * before native 1/3 scaling; cached density is before native *64 scaling.
 * Finite inputs required; atomic errors. No world/cache discovery implied.
 */
int blendBedrockCachedDensityModel(int release, float density, float distance,
    float cachedDensity, float *output);

/* Native float Hermite evaluation (0x3262aa0) on the shared Spline graph
 * representation: one-entry nodes are FixSpline leaves; other nodes contain
 * 2..12 strictly increasing finite knots, finite derivatives and axis 0..3.
 * Native segment lookup uses upper_bound (the right segment at equality).
 * Requires four finite coordinates and valid accessible graph storage. A
 * depth/node budget rejects cycles or excessive traversal; no graph ownership
 * or native graph-construction parity implied. Atomic errors, no mutation.
 */
int sampleBedrockSplineFloatModel(int release, const Spline *spline,
    const float coordinates[4], float *value);

/* Build the 1.18.30 default offset graph with native float construction math.
 * Clears storage, returns an interior pointer. Storage must stay at its final
 * address while the graph is used; do not copy it. NULL storage returns NULL.
 * Does not initialize climate noise or model blending/cached height values.
 */
Spline *createBedrockTerrainOffsetSplineModel(SplineStack *storage);
/* Native default jaggedness graph (3213280/32178a0/3217d70/32181d0).
 * Resets caller-owned storage; returned graph has interior pointers and must
 * stay at its initialized address. Axes C,E,ridges,weirdness as other graphs.
 */
Spline *createBedrockJaggednessSplineModel(SplineStack *storage);

#ifdef __cplusplus
}
#endif
#endif
