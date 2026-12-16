#ifndef BEDROCK_STRONGHOLD_H_
#define BEDROCK_STRONGHOLD_H_

#include "bedrock.h"
#include "bedrock_rng.h"

enum BedrockStrongholdPieceType
{
    BEDROCK_SH_START, BEDROCK_SH_CORRIDOR, BEDROCK_SH_PRISON_HALL,
    BEDROCK_SH_LEFT_TURN, BEDROCK_SH_RIGHT_TURN, BEDROCK_SH_ROOM_CROSSING,
    BEDROCK_SH_STAIRS, BEDROCK_SH_SPIRAL_STAIRCASE, BEDROCK_SH_FIVE_WAY_CROSSING,
    BEDROCK_SH_CHEST_CORRIDOR, BEDROCK_SH_LIBRARY, BEDROCK_SH_PORTAL_ROOM,
    BEDROCK_SH_SMALL_CORRIDOR,
};

enum BedrockStrongholdStone
{
    BEDROCK_SH_STONE_INTERIOR, BEDROCK_SH_STONE_NORMAL,
    BEDROCK_SH_STONE_CRACKED, BEDROCK_SH_STONE_MOSSY, BEDROCK_SH_STONE_INFESTED,
};

typedef struct BedrockStrongholdPiece
{
    int type, rotation, depth;
    Pos3 min, max; // inclusive, after aggregate height adjustment
    int variant; // corridor branch bits, crossing room type, five-way bits, tall library
    int entranceRoll; // raw modulo-5 doorway choice; -1 when no doorway draw
} BedrockStrongholdPiece;

typedef struct BedrockStrongholdLayout
{
    int count, portalIndex; // -1 if this construction attempt has no portal room
    Pos3 min, max;
    int offsetY;
    uint64_t draws; // outer MT advancement; child selection uses temporary copies
} BedrockStrongholdLayout;

typedef struct BedrockStrongholdPieceRng
{
    Pos3 shellSize;
    uint8_t stones[2310]; // initial dense shell [y][x][z]; only its volume is used
    uint8_t detailStones[109]; // extra prison/five-way/portal boxes, in native order
    uint64_t webRollMask[9]; // library bits ((y-1)*10+(x-2))*13+(z-1), 520 active
    uint32_t lootSeeds[2]; // chest-attempt order; valid only for chestCreatedMask bits
    uint32_t chestCreatedMask;
    uint32_t shellDraws, detailDraws, webDraws, draws;
    uint16_t eyeRollMask; // twelve portal float rolls, BEFORE directional frame mapping
    uint8_t torchRollMask; // four corridor float rolls, in native call order
} BedrockStrongholdPieceRng;

typedef struct BedrockStrongholdEligibility
{
    Pos chunks[3]; // accepted village/stronghold chunks, in discovery order
    Pos lastQuery; // last chunk whose village eligibility reset the shared RNG
    uint32_t attempts, villageQueries, candidateQueries;
    int count; // native initialization can finish with fewer than three
} BedrockStrongholdEligibility;

/* Called only for a village placement candidate inside the native search window.
 * Return BEDROCK_OK and write accepted=0/1, or return an error to abort.
 * Supplies native biome/height acceptance; must not mutate the shared RNG.
 * Callback side effects cannot be rolled back on errors.
 */
typedef int (*BedrockStrongholdVillageAcceptance)(void *context,
    Pos chunk, int *accepted);

#ifdef __cplusplus
extern "C" {
#endif

/* First-use linked-village eligibility initialization (native 0x33de6d0).
 * Also accepts 1.19.0 for ancient-city overlap analysis, assuming the native
 * 34/8 village configuration; the alternate 27/10 configuration is excluded.
 * Uses float angles and the native float-input sinf lookup construction,
 * scans 16x16 chunks in X/Z order, and stops at three accepts or 1000 attempts.
 * Village placement uses spacing 34, separation 8 and four triangular draws.
 * The callback supplies only candidate biome/height acceptance, not placement.
 * All scanned chunks reset the shared RNG; returned state is AFTER four draws
 * at the last query. Previous input RNG is ignored. No layout/start selection,
 * cache ownership, native biome/height prediction or libm bit parity claimed.
 * Errors preserve rng/result; callback state is outside that guarantee.
 */
int initializeBedrockStrongholdEligibilityModel(int release, uint64_t worldSeed,
    BedrockStrongholdVillageAcceptance acceptance, void *context,
    BedrockRandom *rng, BedrockStrongholdEligibility *result);

/* Check one chunk against an ALREADY INITIALIZED linked-village list and the
 * static stronghold path. 1.19.0 only; chunk axes must be within +/-1,875,000.
 * This models the 1.19 eligibility method, not cold initialization, source
 * seed ownership, structure construction or survival. The caller supplies the
 * exact list and source seed; result is 0 or 1 and remains unchanged on error.
 */
int checkBedrockAncientCityPriorStrongholdStartModel(int release,
    uint64_t sourceSeed, Pos chunk, const BedrockStrongholdEligibility *eligibility,
    int *selected);

/* World-seeded cold search using estimateBedrockVillageHeight and the native
 * village biome-volume footprint. No acceptance callback or intermediate RNG
 * required. Requires seeded Overworld g. APPROXIMATE climate/spline/height:
 * native cache/blending and broad world parity remain unverified. Distinct
 * from the reference findBedrockVillageStrongholds search. Atomic errors.
 */
int initializeBedrockStrongholdEligibilityEstimate(const BedrockGenerator *g,
    BedrockRandom *rng, BedrockStrongholdEligibility *result);

/* Experimental stronghold construction attempt from explicit RNG positioned
 * BEFORE the root direction draw (AFTER the start's initial discarded word).
 * 1.19.0 uses the 1.18 reference-guided piece rules for ancient-city overlap
 * analysis. Some core native 1.19 routines match, but piece rules and layout
 * parity as a whole have not been independently established in 1.19.
 * anchor is root world-block X/Z, normally startChunk*16+2; initial Y is 64.
 * Returns insertion order, inclusive bounds, variants and doorway rolls, then
 * applies native height adjustment (buildMinY+5, seaLevel-5). Child selection
 * operates on a copy of the current construction RNG. Pending pieces are
 * chosen by raw modulo queue size; removal preserves remaining queue order.
 * Uses reference-guided geometry/rules with native RNG/traversal audits.
 * Full native parity across seeds is not established. No world-to-start seed,
 * retry policy, candidate selection, population, blocks, eyes or loot modeled.
 * Capacity 1..4096 is a strict piece budget: exhaustion returns
 * INSUFFICIENT_CAPACITY atomically, never a truncated successful layout.
 * Anchor X/Z limited to +/-16,000,000; build settings fit int16, min<=32762,
 * seaLevel>buildMinY. All errors preserve pieces, layout and RNG. Uses heap.
 */
int buildBedrockStrongholdLayoutModel(int release, Pos anchor,
    int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockStrongholdPiece *pieces, size_t capacity, BedrockStrongholdLayout *layout);

/* Construction at an ALREADY SELECTED start chunk, with the native linked
 * stronghold eligibility list ALREADY INITIALIZED. Derives the native start
 * seed from low32(worldSeed), odd nextInt31 coefficients and additive chunk
 * products, discards the common start word, then runs the layout builder at
 * chunk*16+2. Does not check that this chunk is a selected stronghold start.
 * For 1.19 this assumes worldSeed is the source seed used by native start
 * generation and uses the experimental 1.18-reference-guided piece rules.
 * Cold eligibility initialization can reseed/advance the construction RNG and
 * is outside this contract. No retries, population or general world generation.
 * rng is an output (no prior initialization required), at construction exit.
 * Same build settings/capacity/anchor limits and atomic errors as the explicit
 * builder; chunk*16+2 must lie within +/-16,000,000 on both axes.
 */
int buildBedrockSelectedStrongholdLayoutModel(int release, uint64_t worldSeed,
    int chunkX, int chunkZ, int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockStrongholdPiece *pieces, size_t capacity, BedrockStrongholdLayout *layout);

/* Native chest ATTEMPT positions for a constructed piece, in placement order.
 * Supply room bounds after height adjustment. Returns 0..2 positions; corridor
 * (3,2,3), room crossing variant 2 (3,4,8), library (3,3,5), plus tall library
 * (12,8,1). Other valid types have no chest attempts. These native Y offsets
 * differ from the pinned reference's chest-position shortcut. No environment,
 * bounds clipping, existing block/entity, chest success, RNG or loot modeled.
 * positions must have room for two Pos3 values. Validates type, direction,
 * bounds, chest-bearing piece dimensions/variant and transformed int range.
 * Errors preserve both outputs; an empty result leaves positions untouched.
 */
int getBedrockStrongholdChestPositionsModel(int release,
    const BedrockStrongholdPiece *piece, Pos3 positions[2], int *count);

/* Native randomized stone-box selector, 0x33df8d0 in 1.18.30. Supports
 * 1.19.0 for modeling strongholds that may affect ancient-city population RNG;
 * callers must establish that an equivalent box phase is actually invoked.
 * size is local X/Y/Z extent
 * (1..64 each). Output is dense [y][x][z], Z fastest. Boundary cells consume
 * one float and select cracked <0.2f, mossy <0.5f, infested <0.55f, else normal;
 * interior cells are INTERIOR and consume no RNG. All boundary cells draw,
 * including those whose later block writes are outside population bounds.
 * This is one explicit stone-box phase, not an entire piece placement: no
 * liquid/environment checks, doorway overwrites, torches, webs, eyes or chests.
 * Use the already-positioned shared population RNG, NOT construction RNG.
 * Capacity must fit the full volume; all errors preserve output, RNG and draws.
 */
int rollBedrockStrongholdStoneShellModel(int release, Pos3 size, BedrockRandom *rng,
    uint8_t *stones, size_t capacity, uint32_t *draws);

/* Native shared population RNG sequence for one invoked stronghold piece.
 * Implements all thirteen BedrockStrongholdPieceType values. Validates full
 * piece bounds/metadata. Unknown type/release returns INVALID_ARGUMENT.
 * Assumes the initialized vanilla block registry and a piece selected for this
 * population pass; does not select intersections or place/check blocks.
 * chestCreatedMask supplies the placement-time helper outcomes (including
 * bounds/entity/block checks), in getBedrockStrongholdChestPositionsModel order.
 * Bits beyond the piece's chest-attempt count are invalid. Each successful
 * helper consumes nextInt31 at its native point; unsuccessful helpers draw none.
 * Initial randomized shell, then prison/five-way/portal detail boxes, corridor
 * torch floats (<0.1f), library web floats (<=0.07f), or portal eye floats (>0.9f),
 * followed by conditional chest seeds. Filler consumes nothing. Returned
 * stone/torch/web/eye rolls precede overwrites, bounds and final write checks.
 * Detail-box geometry/order is documented in docs/bedrock-strongholds.md.
 * Use positioned shared POPULATION RNG, not construction RNG. No loot, cold
 * eligibility or world-to-population state prediction. All errors preserve RNG
 * and result; unused array cells/fields are zeroed on success.
 */
int rollBedrockStrongholdPieceRngModel(int release,
    const BedrockStrongholdPiece *piece, uint32_t chestCreatedMask,
    BedrockRandom *rng, BedrockStrongholdPieceRng *result);

#ifdef __cplusplus
}
#endif
#endif
