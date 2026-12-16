#ifndef BEDROCK_H_
#define BEDROCK_H_

#include "finders.h"

enum BedrockStatus
{
    BEDROCK_OK = 0,
    BEDROCK_NO_CANDIDATE,
    BEDROCK_UNSUPPORTED,
    BEDROCK_INVALID_ARGUMENT,
    BEDROCK_OUT_OF_MEMORY,
    BEDROCK_SEARCH_LIMIT,
    BEDROCK_INSUFFICIENT_CAPACITY,
};

/* Native-model climate state. Contains interior pointers; initialize at its
 * final address and do not copy/move. No heap allocation is owned.
 */
typedef struct BedrockClimateNoise
{
    DoublePerlinNoise climate[NP_MAX];
    PerlinNoise octaves[46];
} BedrockClimateNoise;

/* Separate from Generator so Java-only finders cannot accept a Bedrock world.
 * Contains internal pointers: initialize at its final address, do not copy or
 * move after setup. No heap allocation is owned by this structure.
 */
typedef struct BedrockGenerator
{
    int release;
    int dimension;
    uint64_t seed;
    uint64_t sha;
    BiomeNoise biomeNoise;
    BedrockClimateNoise terrainClimate;
    SplineStack terrainFactorStack;
    Spline *terrainFactorSpline;
    SplineStack terrainOffsetStack;
    Spline *terrainOffsetSpline;
    NetherNoise netherNoise;
    EndNoise endNoise; // reference terrain model, not extra Bedrock biomes
} BedrockGenerator;

enum BedrockSpread
{
    BEDROCK_SPREAD_UNIFORM = 0,
    BEDROCK_SPREAD_TRIANGULAR,
};

typedef struct BedrockStructureConfig
{
    int32_t salt;
    int spacing;    // region size, in chunks
    int separation; // excluded padding, in chunks
    int dimension;
    int spread;     // BedrockSpread
} BedrockStructureConfig;

typedef struct BedrockAncientCityStart
{
    Pos candidate; /* candidate chunk origin */
    int rotation; /* 0..3, quarter turns */
    int center; /* city_center_1 through city_center_3 */
} BedrockAncientCityStart;

typedef struct BedrockAncientCityPiece
{
    const char *name; /* resource path relative to ancient_city/ */
    Pos3 origin, min, max; /* transformed origin and inclusive bounds */
    int rotation, depth;
} BedrockAncientCityPiece;

typedef int (*BedrockAncientCityBiomeSampler)(void *context,
    int quartX, int quartY, int quartZ, int *biome);
typedef int (*BedrockAncientCityBiomeBlockSampler)(void *context,
    int blockX, int blockY, int blockZ, int *biome);

typedef struct BedrockAncientCityBiomeCheck
{
    Pos candidate; /* chunk origin in block coordinates */
    int quartX, quartY, quartZ;
    int biome; /* normalized BiomeID supplied by callback */
    int allowed; /* nonzero only for deep_dark */
} BedrockAncientCityBiomeCheck;

enum BedrockViabilityState
{
    BEDROCK_VIABILITY_REJECTED = 0,
    BEDROCK_VIABILITY_POSSIBLE,
};

enum BedrockViabilityOptions
{
    BEDROCK_VIABILITY_USE_ESTIMATES = 1u << 0,
    BEDROCK_VIABILITY_USE_END_HEIGHT = 1u << 1,
};

enum BedrockStructureCheck
{
    BEDROCK_CHECK_CANDIDATE   = 1u << 0,
    BEDROCK_CHECK_BIOME       = 1u << 1,
    BEDROCK_CHECK_BIOME_AREA  = 1u << 2,
    BEDROCK_CHECK_EXCLUSION  = 1u << 3,
    BEDROCK_CHECK_TERRAIN    = 1u << 4,
    BEDROCK_CHECK_BIOME_HEIGHT = 1u << 5,
    BEDROCK_CHECK_END_REGION = 1u << 6,
};

enum BedrockEndRegion
{
    BEDROCK_END_CENTRAL,
    BEDROCK_END_HIGHLANDS,
    BEDROCK_END_MIDLANDS,
    BEDROCK_END_BARRENS,
    BEDROCK_END_SMALL_ISLANDS,
};

typedef struct BedrockStructureViability
{
    int state; // rejected by implemented rules, or still possible
    Pos candidate; // predicted chunk origin in block coordinates
    int biome; // representative normalized biome, or none if not sampled
    uint32_t checked; // evaluated BedrockStructureCheck bits
    uint32_t failed; // subset of checked; zero iff state is POSSIBLE
    uint32_t approximate; // subset of checked that use reference approximations
    uint32_t pending; // missing exact checks; may overlap checked estimates
} BedrockStructureViability;

typedef struct BedrockTerrainEstimate
{
    int passes; // all four reference footprint depths are >= 0.48
    double minimumDepth; // climate depth, NOT a block height or density
} BedrockTerrainEstimate;

typedef struct BedrockEndCityTerrainEstimate
{
    int passes; // reference minimum surface block + 1 >= 60
    int minimumHeight; // highest solid block, NOT first air block
    int rotation; // 0..3: (++),(-+),(--),(+-)
    int cornerHeights[4]; // base, Z offset, X offset, both offsets
} BedrockEndCityTerrainEstimate;

typedef struct BedrockVillageStronghold
{
    Pos candidate; // chunk origin; reference anchor is +4 blocks
    BedrockStructureViability village; // supporting village's diagnostic checks
    uint32_t searchAttempts; // cumulative search windows through this result
} BedrockVillageStronghold;

enum BedrockStrongholdSource
{
    BEDROCK_STRONGHOLD_STATIC = 1u << 0,
    BEDROCK_STRONGHOLD_VILLAGE = 1u << 1,
};

typedef struct BedrockStrongholdCandidate
{
    Pos candidate; // chunk origin, not locate anchor or portal-room position
    uint32_t sources; // BedrockStrongholdSource bits, merged for the same chunk
    uint32_t villageIndices; // bit 0..2 for matching village-linked results
    BedrockStructureViability village; // valid only with VILLAGE source
} BedrockStrongholdCandidate;

#ifdef __cplusplus
extern "C" {
#endif

/* Default biomes in all three dimensions for MCBE_1_18_30, using normalized BiomeID values
 * from biomes.h (not raw Bedrock save IDs). Flags must be zero; Java world
 * types such as LARGE_BIOMES are unsupported. Setup does not seed the world.
 * Call applyBedrockSeed before querying. Failure leaves the object unchanged.
 */
int setupBedrockGenerator(BedrockGenerator *g, int release, uint32_t flags);
/* DIM_OVERWORLD, DIM_NETHER, and DIM_END are implemented.
 * Unknown dimensions are invalid arguments. Failure leaves *g unchanged.
 */
int applyBedrockSeed(BedrockGenerator *g, int dimension, uint64_t seed);

/* Reference terrain classification, NOT an actual biome or height query.
 * Requires DIM_END. Any block point in a chunk gives the same region.
 * Model coordinates are limited to +/-16,000,000 blocks on both axes to avoid
 * undefined float-to-uint conversions in the reference at greater distances.
 * Outside that domain returns UNSUPPORTED; output is unchanged on error.
 */
int getBedrockEndTerrainRegion(const BedrockGenerator *g, int blockX, int blockZ,
    int *region);

/* Reference End-city four-corner height estimate, not game-verified terrain.
 * Requires DIM_END. Any point in a chunk selects the same +7 block footprint,
 * with rotated +/-5 block offsets. No candidate or region check is performed.
 * Both input axes must be within +/-250,000 blocks; otherwise UNSUPPORTED.
 * Uses local stack workspace, does not mutate g; output is unchanged on error.
 */
int estimateBedrockEndCityTerrain(const BedrockGenerator *g, int blockX, int blockZ,
    BedrockEndCityTerrainEstimate *estimate);

/* Point sampling at scales {1,4,16,64,256}; other scales are invalid arguments.
 * Scale 1 uses blocks; scale 4 uses quart coordinates. At scales >4, horizontal
 * map coordinates convert to quart as x*(scale/4)+mid (and likewise for Z),
 * with mid=scale/8 in the Overworld and zero in the Nether. Y remains quart.
 * Coarse Overworld points retain the biome shift; no traversal cache is used.
 * Overworld scale-1 queries use native block positions directly (no Java
 * Voronoi zoom); non-block scales convert Y from quarts to blocks. Overworld
 * mapped X/Z samples must stay within +/-30,000,000 blocks.
 * Coordinates on each axis must lie within [INT_MIN/4+8, INT_MAX/4-8], in the
 * selected scale's units. Coarse X/Z additionally require both the corner and
 * center mapped quart coordinates to fit that interval, in all dimensions.
 * Output is unchanged on failure. Map cells are samples, not majority biomes.
 * End queries return the_end everywhere, independently of seed and height;
 * Java End sub-biome IDs are not actual Bedrock biomes.
 * Overworld uses native-derived float climate and the audited default tree.
 * Nether retains the reference backend; broad game parity remains unverified.
 */
int getBedrockBiomeAt(const BedrockGenerator *g, int scale,
    int x, int y, int z, int *biome);

/* Output has r.sx*r.sz*max(1,r.sy) entries in y,z,x order. Uses Range's
 * coordinate units, including quart Y at every scale except 1. All endpoints fit
 * coordinate limits above. outputCount is the available number of ints.
 * Volumes sample points directly with no workspace allocation; callers own
 * the output cells. Validation failure leaves output unchanged. Does not mutate g.
 */
int genBedrockBiomes(const BedrockGenerator *g, int *output,
    size_t outputCount, Range r);

/* Bedrock 1.18.30 slime chunk rule. Coordinates are chunks, not blocks.
 * This rule does not depend on the world seed.
 */
int isBedrockSlimeChunk(int32_t chunkX, int32_t chunkZ);

/* Native-derived 1.18.30 Overworld structure-population stream seed. Coordinates
 * are chunks. Seeds MT from low32(worldSeed), takes two nextInt31 values rounded
 * down to even plus one, then returns (chunkX*a + chunkZ*b) XOR low32(worldSeed)
 * with 32-bit wrapping. High seed bits are unused in THIS stage only.
 * This is the initial seed for the shared structure traversal, not an individual
 * structure/layout/chest seed: earlier intersecting structures can advance the
 * stream before shipwreck selection. No stage draws beyond reseeding are added.
 * MCBE_1_18_30 only; null output/unknown release INVALID_ARGUMENT, output unchanged.
 */
int getBedrockStructurePopulationSeedModel(int release, uint64_t worldSeed,
    int32_t chunkX, int32_t chunkZ, uint32_t *populationSeed);

/* These APIs accept MCBE_1_18_30; MCBE_1_19_0 supports only Ancient_City
 * candidate placement, as an unverified reference model. Structure identifiers are
 * StructureType values from finders.h. Returns a BedrockStatus.
 * Unknown releases and null output pointers are invalid arguments.
 * Unimplemented structures return BEDROCK_UNSUPPORTED.
 */
int getBedrockStructureConfig(int release, int structureType,
    BedrockStructureConfig *config);

/* Region-based candidates only: NO biome, height, terrain, or layout checks.
 * Returns the origin of the candidate chunk in block coordinates, matching
 * the Java API convention, not /locate's anchor or the reference fork's +8.
 * Fortress/bastion selection and End-city central-radius exclusion can return
 * BEDROCK_NO_CANDIDATE. End-city radius uses the candidate's +8 block anchor.
 * Coordinates that cannot be represented by Pos return INVALID_ARGUMENT.
 * Output remains unchanged unless BEDROCK_OK is returned.
 * Reference-code parity with limited client observations; full game
 * verification and viability checks are still pending.
 */
int getBedrockStructureCandidate(int release, int structureType, uint64_t seed,
    int regionX, int regionZ, Pos *pos);

/* Experimental 1.19.0-1.26.50 center choice from the regional RNG. This does
 * not check biome viability or generate the city layout. Based on the Bedrock
 * reference model; city-center selection is pinned natively. */
int getBedrockAncientCityStartModel(int release, uint64_t seed,
    int regionX, int regionZ, BedrockAncientCityStart *start);

/* Apply the 1.19.0-1.26.50 ancient-city biome predicate using a caller-supplied
 * biome sampler. For the default modern source, the zero-radius check samples
 * the candidate chunk origin at Y=-27, corresponding to quart Y=-7. A quart
 * sampler can lose the exact block Y used by an uncached native source. It returns a
 * BedrockStatus and writes a normalized BiomeID. Only deep_dark is accepted.
 * This library does not yet provide a 1.19/1.20 biome generator. The sample and
 * predicate are native-derived and not independently verified in game.
 * Callback errors are propagated, and output is unchanged on any error. */
int checkBedrockAncientCityBiomeModel(int release, uint64_t seed, int regionX,
    int regionZ, BedrockAncientCityBiomeSampler sampler, void *context,
    BedrockAncientCityBiomeCheck *result);

/* Block-coordinate variant of the above: the callback receives chunk-origin
 * X/Z and Y=-27, allowing it to reproduce the native source's exact lookup.
 * Assumes the default world's vertical range includes -27. This library does
 * not yet provide the required 1.19/1.20 biome source. Errors preserve result. */
int checkBedrockAncientCityBiomeBlockModel(int release, uint64_t seed, int regionX,
    int regionZ, BedrockAncientCityBiomeBlockSampler sampler, void *context,
    BedrockAncientCityBiomeCheck *result);

/* Experimental 1.19.0-1.26.50 jigsaw layout with native-audited pools:
 * 1.19 separates the camps from the 19-entry structures pool, while 1.20 and
 * 1.21 place the three camps in the 22-entry main structures pool. It matches
 * observed chest positions in four full seed-1 1.19 cities, two chests of a
 * fifth, all 15 saved 1.20 chests, all 16 saved 1.21.0 chests, the eight
 * saved 1.21.90 chests, the five saved 1.21.130 chests, the eleven saved
 * 1.26.10 chests, the eighteen saved/opened 1.26.30 records and the
 * twenty-two saved/opened 1.26.50 records including the silence-trim chest, but
 * broader game parity, biome checks and terrain filtering remain unverified.
 * Output uses reference model piece order and coordinates. NULL,0 counts;
 * insufficient caller capacity sets required count and leaves buffer intact.
 * Other errors leave count and buffer unchanged. No chest seed prediction. */
int getBedrockAncientCityPiecesModel(int release, uint64_t seed, int regionX,
    int regionZ, BedrockAncientCityPiece *pieces, size_t capacity, size_t *count);

/* Static regional stronghold path ONLY, not the early village-linked sequence.
 * MCBE_1_18_30 or MCBE_1_19_0. Regions span 200 chunks; each attempts one chunk in local
 * [50,149] on each axis, with the reference's 25% float selection gate.
 * Returns chunk origin in blocks, not the reference's +4 block anchor.
 * NO_CANDIDATE and errors leave *pos unchanged. Unrepresentable candidate
 * coordinates return INVALID_ARGUMENT before the selection gate is evaluated.
 * No biome, terrain, layout or game verification is implied. Generic Stronghold
 * config/candidate/viability APIs remain unsupported; use this API and the
 * separate findBedrockVillageStrongholds search for the two placement paths.
 */
int getBedrockStaticStrongholdCandidate(int release, uint64_t seed,
    int regionX, int regionZ, Pos *pos);

/* First THREE village-linked reference strongholds, in sequence order.
 * Requires a seeded Overworld generator. output must hold three entries.
 * maxAttempts bounds total 16x16-chunk search windows across all three results;
 * zero or insufficient budget returns SEARCH_LIMIT. Retry with a larger budget
 * to recompute the sequence. No partial output is written on any non-OK status.
 * Village area checks are approximate and village terrain remains pending;
 * results do not guarantee a village, stronghold, or portal room in the game.
 * No Java ring algorithm or static regional candidates are included here.
 * Does not mutate g. Exceeding the biome coordinate domain is UNSUPPORTED.
 */
int findBedrockVillageStrongholds(const BedrockGenerator *g, uint32_t maxAttempts,
    BedrockVillageStronghold output[3]);

/* Native modern-source village BIOME predicate at chunk center (+8,+8).
 * Caller supplies the native height-provider result (or its fallback 1) and
 * inclusive biome-source Y bounds. Checks radius 2 at four-block steps, X/Z/Y
 * order, with Y clipped to those bounds. Uses this backend's climate/biome
 * model; no native height, terrain, village placement or stronghold prediction.
 * Distinct from the reference-based checkBedrockStructureViability footprint.
 * Requires a seeded Overworld generator, chunk center +/-29,999,996 blocks,
 * signed-16-bit centerY/build bounds, min<=max. Native signed-short wrapping
 * of centerY +/-2 is retained, including the height-query sentinel 32767.
 * An empty clipped Y interval passes, matching the native no-iteration path.
 * Errors preserve *accepted. Does not mutate g or any RNG.
 */
int checkBedrockVillageBiomeVolumeModel(const BedrockGenerator *g,
    int chunkX, int chunkZ, int centerY, int buildMinY, int buildMaxY,
    int *accepted);

/* Native fallback village-height scan from ALREADY COMPUTED terrain offset
 * and factor (0x3355270, no cached-height hit, blending disabled).
 * offset/factor are the final pair returned by native terrain shaping, not
 * biome depth or a surface-height estimate. Scans cell indices 39..0 at 8-block
 * intervals, applies native float density/slides and the strict >50 threshold.
 * Returns signed-short height, or native sentinel 32767 if none passes. Native
 * 16-bit height wrapping is retained. min/max must be ordered signed shorts;
 * float inputs must be finite and arithmetic must remain finite.
 * Does not derive splines, climate inputs, world/block coordinates or cache
 * state. No actual terrain height or complete village acceptance guarantee.
 * Errors preserve *height. Does not use or change any RNG.
 */
int getBedrockVillageHeightFromTerrainModel(int release, int buildMinY,
    int buildMaxY, float offset, float factor, int *height);

/* World-seeded fallback-height ESTIMATE at the village chunk's origin.
 * Uses native-derived seed initialization and float32 climate sampling,
 * native default offset and shared terrain-factor graphs,
 * native offset bias/factor scale and forty-cell scan, default bounds [-64,320].
 * Requires seeded Overworld g. No per-pass cached heights or blending. Native
 * world parity remains unverified; this is not actual terrain height.
 * Returns native sentinel 32767 when the scan finds no cell. Atomic errors.
 */
int estimateBedrockVillageHeight(const BedrockGenerator *g, int chunkX,
    int chunkZ, int *height);

/* Combined reference candidates whose CHUNK ORIGINS lie in an inclusive block
 * rectangle. Requires a seeded Overworld generator and standard biome coordinate
 * bounds. maxRegions bounds the unique static regions intersecting the area;
 * maxVillageAttempts is the first-three sequence's total search-window budget.
 * Insufficient search budget returns SEARCH_LIMIT, preserving output and count.
 * Results are unique by chunk, with merged source/index bits. Order is static
 * region Z then X, followed by remaining village-linked candidates in sequence
 * order. No distance sorting, terrain, layout, or game existence check is made.
 * output=NULL with capacity=0 counts results and returns OK. Otherwise output
 * must hold capacity records. Insufficient capacity returns INSUFFICIENT_CAPACITY
 * and sets *count to the required size without touching output. Other errors
 * preserve *count and output. Successful calls set *count to the number written
 * (or counted). Uses no heap; count/fill may evaluate each static region twice.
 */
int findBedrockStrongholdsInArea(const BedrockGenerator *g,
    int minX, int minZ, int maxX, int maxZ, uint32_t maxRegions,
    uint32_t maxVillageAttempts, BedrockStrongholdCandidate *output,
    size_t capacity, size_t *count);

/* Nearest combined reference candidate inside an inclusive horizontal circle
 * centered at blockX/blockZ, measured to chunk origins. radius is in blocks,
 * must be nonnegative, and the entire bounding square must fit standard biome
 * coordinate limits. The static-region budget covers that square, including
 * corners outside the circle. Village search uses the same budget as above.
 * Ties prefer smaller X, then smaller Z. Returns NO_CANDIDATE if the completed
 * bounded search is empty; it does not search beyond radius. SEARCH_LIMIT does
 * not return a partial best match. All non-OK statuses preserve both outputs.
 * Both output pointers are required. No heap allocation or mutation of g.
 * This is not an emulation of /locate's anchors or game viability ordering.
 */
int findNearestBedrockStronghold(const BedrockGenerator *g, int blockX, int blockZ,
    int radius, uint32_t maxRegions, uint32_t maxVillageAttempts,
    BedrockStrongholdCandidate *result, uint64_t *distanceSquared);

/* Version-aware biome predicate for the 16 candidate types above. Biome IDs
 * are normalized BiomeID values. IDs in [0,255] absent from this release or
 * dimension are disallowed; IDs outside that range are invalid arguments.
 * This predicate does not select sample coordinates or check neighborhoods.
 * Returns a BedrockStatus; *allowed is unchanged on error.
 */
int isBedrockStructureBiomeAllowed(int release, int structureType, int biome,
    int *allowed);

/* Candidate + biome/area/exclusion filtering for a seeded world.
 * Accepts any block point in the candidate chunk (e.g. origin or /locate's +8).
 * Noncandidate chunks return OK with REJECTED, not an argument error.
 * A successful call returns a diagnostic result, not a generation guarantee:
 * POSSIBLE means no applied rule rejected the candidate; pending checks may
 * still reject it. Terrain is pending for all types. Mansion's height-dependent
 * biome/area checks are also pending. Wrong dimensions are unsupported.
 * End cities have no actual biome restriction beyond the_end; their terrain
 * remains pending in default mode.
 * Nether bastions sample the rotated starting piece's center. Fortress/bastion
 * placement keeps region selection exclusive: a biome rejection does not
 * change the selected type.
 * Area rules follow the reference's lowest-quart-plane approximation; exclusion
 * checks against monuments inherit it. Consult approximate even on rejection.
 * checked/failed explain early rejection; unrun later checks are not pending.
 * On error *result is unchanged. Does not mutate g or use Java-only finders.
 */
int checkBedrockStructureViability(const BedrockGenerator *g, int structureType,
    int blockX, int blockZ, BedrockStructureViability *result);

/* Opt-in extension of checkBedrockStructureViability. With options == 0 the
 * results are identical. USE_ESTIMATES adds mansion height/biome-area filtering
 * and desert/jungle pyramid terrain estimates. End cities additionally use
 * the reference terrain-region filter (highlands/midlands), reported through
 * END_REGION, not BIOME. These can reject candidates;
 * corresponding checked bits are also approximate. Exact terrain remains
 * pending, and mansion height remains pending even when estimated. Unknown
 * option bits are invalid arguments. Output is unchanged on API errors.
 * USE_END_HEIGHT independently adds the four-corner End-city height estimate,
 * marking TERRAIN checked and approximate, while keeping it pending. It is
 * unsupported for other types; its +/-250,000-block domain applies only if
 * the candidate reaches that check. It can be ORed with USE_ESTIMATES, which
 * evaluates the region first and skips height for a region rejection.
 */
int checkBedrockStructureViabilityWithOptions(const BedrockGenerator *g,
    int structureType, int blockX, int blockZ, uint32_t options,
    BedrockStructureViability *result);

/* Climate-derived reference surface estimate at floor(blockX/4), floor(blockZ/4).
 * Uses the quantized depth from normal shifted biome sampling at Y=0 divided
 * by 76; this does not sample terrain blocks or interpolate a heightmap.
 * The generator must be seeded in the Overworld. Standard biome coordinate
 * limits apply. *height is unchanged on error.
 */
int estimateBedrockSurfaceHeight(const BedrockGenerator *g, int blockX, int blockZ,
    float *height);

/* Reference heuristic for Desert_Pyramid and Jungle_Temple only. No placement
 * or biome check is performed. Any point in a chunk selects the same footprint:
 * its center (+8,+8) plus the reference's 21x21 or 12x15 corner offsets.
 * The fractional quart-coordinate depth samples omit the biome shift, matching
 * the reference. A pass/fail is an estimate, not actual terrain acceptance.
 * Other structures are unsupported. Output is unchanged on error.
 */
int estimateBedrockStructureTerrain(const BedrockGenerator *g, int structureType,
    int blockX, int blockZ, BedrockTerrainEstimate *estimate);

#ifdef __cplusplus
}
#endif

#endif
