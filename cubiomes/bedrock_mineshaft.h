#ifndef BEDROCK_MINESHAFT_H_
#define BEDROCK_MINESHAFT_H_

#include "bedrock.h"
#include "bedrock_rng.h"

typedef struct BedrockMineshaftHeight
{
    int minY, maxY, offsetY;
    uint32_t draws;
} BedrockMineshaftHeight;

typedef struct BedrockMineshaftStart
{
    uint32_t seed; // derived construction seed, before the three eligibility words
    int eligible; // start RNG check only; does not select normal versus mesa
} BedrockMineshaftStart;

typedef struct BedrockMineshaftSupport
{
    int present, fullBeam;
    int torchBefore, torchAfter; // successful rolls, not guaranteed block writes
    uint32_t draws;
} BedrockMineshaftSupport;

typedef struct BedrockMineshaftRailEnvironment
{
    int sections; // native corridors have 1..4 sections, each five blocks long
    uint32_t roofMask; // one placement-time roof result per section
    uint32_t webEligibleMask; // eight height-check results per section, in call order
    uint32_t railEligibleMask; // one eligible floor/block result per local Z
    uint32_t railHighChanceMask; // eligible rail uses 0.9 instead of 0.7
} BedrockMineshaftRailEnvironment;

typedef struct BedrockMineshaftRailRng
{
    uint64_t ceilingRollMask; // bit x*(5*sections)+z, float <= 0.8
    BedrockMineshaftSupport supports[4];
    uint32_t webRollMask; // successful rolls, before neighbor/write checks
    uint32_t railRollMask; // successful rolls, before writes
    uint32_t draws;
} BedrockMineshaftRailRng;

typedef struct BedrockAncientCityPriorCorridorRng
{
    BedrockMineshaftRailRng base; /* ceiling, supports, webs, rails; total draws */
    uint64_t spiderInteriorMask[2]; /* Y/X/Z order, roll <= 0.6 */
    uint32_t spawnerAttemptMask;
    int spawnerOffsets[4]; /* valid where spawnerAttemptMask is set */
} BedrockAncientCityPriorCorridorRng;

enum BedrockMineshaftPieceType
{
    BEDROCK_MINE_ROOM, BEDROCK_MINE_CORRIDOR,
    BEDROCK_MINE_CROSSING, BEDROCK_MINE_STAIRS,
};

typedef struct BedrockMineshaftPiece
{
    int type, rotation, depth;
    Pos3 min, max; // inclusive, after aggregate height adjustment
    int sections, hasRails, hasSpider; // corridor only; zero for other pieces
} BedrockMineshaftPiece;

typedef struct BedrockMineshaftLayout
{
    int count;
    Pos3 min, max;
    int offsetY;
    uint64_t draws;
} BedrockMineshaftLayout;

#ifdef __cplusplus
extern "C" {
#endif

/* Native start check 0x337f110. Truncates worldSeed to low32, draws two
 * nextInt31 coefficients from MT(worldSeed), then reseeds with
 * (chunkX*a) XOR (chunkZ*b) XOR low32(worldSeed), using uint32 arithmetic.
 * Always consumes three words after reseeding: discard, float, raw modulo 80.
 * Eligible iff float < 0.004f and modulo < max(abs(chunkX),abs(chunkZ)).
 * Returns the RNG positioned for construction, including on ineligible starts;
 * rng is an output and need not be initialized. No biome/type/environment
 * selection. Chunk coordinates are restricted to +/-1,000,000. A subsequent
 * layout call must also satisfy its separate world-block anchor limits.
 * For 1.19 this provides the eligibility stage needed to identify possible
 * mineshafts preceding ancient cities; the 1.19 native instruction sequence
 * was audited, but the caller's seed mapping and actual placement have not
 * been independently verified in 1.19.
 * Errors preserve both outputs.
 */
int getBedrockMineshaftStartModel(int release, uint64_t worldSeed,
    int chunkX, int chunkZ, BedrockRandom *rng, BedrockMineshaftStart *start);

/* Normal (not mesa) mineshaft height stage, native RVA 0x337f57f..0x337f608.
 * Supply the aggregate piece bounds BEFORE translation and construction RNG
 * AFTER piece creation. This is not the chunk population RNG. buildMinY and
 * seaLevel are explicit generator settings (-64 and 63 in default 1.18 worlds).
 * Places the top at height + buildMinY + 5, plus raw % available when below
 * seaLevel - 10. The upper endpoint is excluded. No draw if there is no room.
 * Returns one offset to apply to every piece; does not construct any pieces.
 * Settings must fit signed 16-bit native fields, buildMinY <= 32762; seaLevel
 * must exceed buildMinY. Bounds/results must fit int, including offsetY.
 * Errors preserve RNG and output. Seed RNG before use.
 */
int rollBedrockMineshaftHeightModel(int release, int minY, int maxY,
    int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockMineshaftHeight *height);

/* One corridor support, native RVA 0x3381400..0x33816c7. roofPresent is the
 * caller's placement-time roof test (exactly 0 or 1), not a biome/bounds test.
 * Missing roof: no draw. Otherwise raw % 4 == 0 selects two separate top
 * planks (one draw); other values select a full beam and two torch floats
 * (three draws total). Each torch roll succeeds strictly below 0.05f, before
 * block write bounds are checked. No environment or block placement is modeled.
 * Use the already-positioned shared population RNG, not construction RNG.
 * Errors preserve RNG and output. Seed RNG before use.
 */
int rollBedrockMineshaftSupportRngModel(int release, int roofPresent,
    BedrockRandom *rng, BedrockMineshaftSupport *support);

/* Native height rejection helper 0x2e231c0, evaluated at explicit WORLD probeY.
 * Caller must include the helper's localY+1 and piece Y translation. Above or
 * at buildMaxY rejects; below buildMinY passes even without a chunk. Otherwise
 * a missing loaded chunk rejects, or signed16(probeY-buildMinY) >= columnHeight.
 * Supports 1.19.0 for ancient-city overlap analysis. columnHeight is the
 * signed 16-bit in-memory chunk height-map value (+0xab0 in 1.18, +0xa68 in 1.19),
 * relative to buildMinY, not a surfaceY estimate. Does not load/predict chunks.
 * build limits must fit int16, min < max, hasChunk exactly 0/1. No RNG use;
 * invalid input leaves output unchanged.
 */
int getBedrockMineshaftHeightRejectionModel(int release, int probeY,
    int buildMinY, int buildMaxY, int hasChunk, int16_t columnHeight,
    int *rejected);

/* Conditional external RNG sequence for a RAIL corridor (native +0x58 set, +0x59
 * clear), conditional on successful initial liquid check and supplied
 * placement-time environment. No spider interiors, spawners or minecart loot.
 * Order: 15*sections ceiling floats, then support and eight web attempts per
 * section, then eligible rail floats in increasing local Z. Web chances are
 * 0.1 for attempts 0..3 and 0.05 for 4..7; ineligible attempts draw nothing.
 * Rail height rejection selects probability 0.9; it does NOT skip the draw.
 * Environment masks describe checks AT THEIR EXECUTION TIME, after earlier
 * writes, including outside-chunk reads; this API does not derive them from
 * the world seed, place blocks, or predict the initial RNG state.
 * Bits outside the active ranges, or high-chance bits without eligible rails,
 * are invalid. The 1.19 path accounts for mineshafts preceding ancient cities;
 * its native call sites were statically audited, but this stage has not been
 * independently observed in a 1.19 world. Errors preserve RNG and output.
 */
int rollBedrockMineshaftRailCorridorRngModel(int release,
    const BedrockMineshaftRailEnvironment *environment, BedrockRandom *rng,
    BedrockMineshaftRailRng *result);

/* Spider-corridor interior phase after ceiling rolls and before support/web
 * sections. Consumes 6 * (5 * sections) floats, in native Y/X/Z order. Bits
 * mark rolls <= 0.6, before terrain or block-write checks; no blocks are
 * predicted. sections is 1..4. masks has two words, least-significant bit
 * first, and unused bits are zero. Errors preserve all outputs and RNG.
 */
int rollBedrockAncientCityPriorSpiderInteriorModel(int release, int sections,
    BedrockRandom *rng, uint64_t masks[2], uint32_t *draws);

/* Spider-spawner position attempt after one section's web rolls. If the piece
 * already has a spawner, consumes nothing and returns attempted=0; otherwise
 * consumes one bounded-3 draw and returns offset 0..2. The caller must decide
 * whether a spawner was actually placed before invoking the next section.
 * Does not perform bounds, terrain, block or entity checks. Errors preserve
 * the RNG and both output values.
 */
int rollBedrockAncientCityPriorSpiderSpawnerAttemptModel(int release,
    int alreadyPlaced, BedrockRandom *rng, int *attempted, int *offset);

/* Complete conditional external RNG sequence for one 1.19 corridor that
 * passed its liquid check. hasRails and hasSpider are mutually exclusive.
 * env supplies placement-time checks; non-rail corridors require zero rail
 * masks. For a spider corridor, spawnerCreatedSection is -2 if already placed,
 * -1 if no attempt succeeds, or the first section where placement succeeds.
 * For other corridors it must be -1. Does not determine or validate the
 * placement environment, existence of pieces, or whether the spawner outcome
 * is consistent with the chosen position. Outputs and RNG are atomic on error.
 */
int rollBedrockAncientCityPriorCorridorRngModel(int release,
    const BedrockMineshaftRailEnvironment *env, int hasRails, int hasSpider,
    int spawnerCreatedSection, BedrockRandom *rng,
    BedrockAncientCityPriorCorridorRng *result);

/* Experimental NORMAL mineshaft construction from explicit RNG positioned at
 * initial room creation, AFTER start eligibility. 1.19.0 uses the 1.18
 * reference-guided piece rules for ancient-city overlap analysis; complete
 * 1.19 layout parity remains unverified. anchor is the initial room's
 * world-block X/Z (normally start chunk*16+2); initial room Y is native 50.
 * Returns depth-first insertion order, inclusive bounds and corridor flags.
 * Then applies native aggregate height adjustment with explicit build settings.
 * No world-to-construction seed, start/biome selection, mesa layout, population
 * environment, block placement or chest prediction is performed. Child rules
 * are reference-guided with native selector/constructor/traversal audits; full
 * native parity across seeds has not been established. Room rotation is 0 by
 * convention; crossing rotation is its incoming direction, not a block pivot.
 * Caller capacity 1..4096 is also the piece budget. If exhausted, returns
 * INSUFFICIENT_CAPACITY atomically (never a silently truncated layout).
 * Anchor X/Z limited to +/-16,000,000; build settings as for height API above.
 * Uses temporary heap storage. All errors preserve pieces, layout and RNG.
 */
int buildBedrockMineshaftLayoutModel(int release, Pos anchor,
    int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockMineshaftPiece *pieces, size_t capacity, BedrockMineshaftLayout *layout);

#ifdef __cplusplus
}
#endif
#endif
