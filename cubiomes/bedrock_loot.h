#ifndef BEDROCK_LOOT_H_
#define BEDROCK_LOOT_H_

#include "bedrock.h"
#include "bedrock_rng.h"

enum BedrockShipwreckLootType
{
    BEDROCK_SHIPWRECK_MAP = 0,
    BEDROCK_SHIPWRECK_SUPPLY,
    BEDROCK_SHIPWRECK_TREASURE,
};

enum BedrockAncientCityLootType
{
    BEDROCK_ANCIENT_CITY_CHEST = 0,
    BEDROCK_ANCIENT_CITY_ICE_BOX,
};

enum { BEDROCK_ANCIENT_CITY_SWIFT_SNEAK_ENCHANT_ID = 37 };

enum { BEDROCK_ANCIENT_CITY_FIXED_GOLDEN_APPLE = 2 };

typedef struct BedrockAncientCityChest
{
    Pos3 pos; /* template-local block coordinate */
    int lootType; /* BedrockAncientCityLootType or FIXED_GOLDEN_APPLE */
} BedrockAncientCityChest;

typedef struct BedrockAncientCityTemplate
{
    const char *name;
    int sx, sy, sz;
    int chestCount;
    BedrockAncientCityChest chests[3];
} BedrockAncientCityTemplate;

typedef struct BedrockAncientCityTemplatePlacement
{
    const BedrockAncientCityTemplate *templateInfo;
    Pos3 origin, min, max;
    int rotation, chestCount;
    BedrockAncientCityChest chests[3];
} BedrockAncientCityTemplatePlacement;

typedef struct BedrockAncientCityChestSeedRoll
{
    int assigned; /* seedless placed chest received a seed */
    uint32_t lootSeed; /* valid only when assigned; zero is the entropy sentinel */
    uint32_t draws; /* 0 or 1 */
} BedrockAncientCityChestSeedRoll;

typedef struct BedrockAncientCityPriorSupportRoll
{
    int present, fullBeam, torchBefore, torchAfter;
    uint32_t draws;
} BedrockAncientCityPriorSupportRoll;

typedef struct BedrockAncientCityStewEffectRoll
{
    int applied; /* native loot-context field was present */
    int effectData; /* 0 (night vision) or 3 (blindness), if applied */
    uint32_t draws; /* 0 or 1 */
} BedrockAncientCityStewEffectRoll;

typedef struct BedrockAncientCityChestPrediction
{
    Pos3 pos;
    int lootType; /* BedrockAncientCityLootType or FIXED_GOLDEN_APPLE */
    uint32_t earlierCityChests; /* earlier modeled seedless city chests in this chunk */
} BedrockAncientCityChestPrediction;

enum BedrockLootFunction
{
    BEDROCK_LOOT_SET_COUNT = 1u << 0,
    BEDROCK_LOOT_SET_DATA = 1u << 1,
    BEDROCK_LOOT_RANDOM_AUX = 1u << 2,
    BEDROCK_LOOT_ENCHANT_RANDOMLY = 1u << 3,
    BEDROCK_LOOT_EXPLORATION_MAP = 1u << 4,
    BEDROCK_LOOT_UNMODELED_FUNCTION = 1u << 5,
    BEDROCK_LOOT_SET_POTION = 1u << 6, // fixed potion id; consumes no RNG draw
};

typedef struct BedrockLootEntry
{
    const char *item; // Bedrock identifier; NULL marks an empty-table selection
    int weight;
    int minCount, maxCount;
    int minData, maxData;
    uint32_t functions;
    const char *mapDestination; // NULL unless exploration_map
} BedrockLootEntry;

typedef struct BedrockLootPool
{
    int minRolls, maxRolls;
    int totalWeight;
    size_t entryCount;
    const BedrockLootEntry *entries;
} BedrockLootPool;

typedef struct BedrockLootTable
{
    int release, type;
    const char *path;
    size_t poolCount;
    const BedrockLootPool *pools;
} BedrockLootTable;

typedef struct BedrockLootStack
{
    const char *item; // inventory ID; dye:4 -> lapis_lazuli:0, map -> filled_map
    int count, data;
    int poolIndex, entryIndex;
    const char *mapDestination; // requested structure type; NULL for ordinary items
    int enchantmentId, enchantmentLevel; // level zero means no modeled enchantment
    int enchantmentsUnresolved, enchantmentInputLevel; // partial inventory model
    int itemIdentityUnresolved; // random-enchanted input book may be converted
    int itemDamage; // modeled durable-item Damage tag; zero for undamaged items
    int stewEffectApplied; // contextual stew effect was selected
    int stewEffectId; // selected effect when stewEffectApplied is nonzero
    // Non-NULL means target search and map NBT remain unresolved. No coordinates,
    // map UUID, name, pixels, or marker NBT are predicted by these item models.
} BedrockLootStack;

enum { BEDROCK_SHIPWRECK_LOOT_MAX_STACKS = 11 };

typedef struct BedrockLootResult
{
    size_t stackCount;
    uint32_t draws;
    BedrockLootStack stacks[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS];
} BedrockLootResult;

typedef struct BedrockAncientCityPartialLootResult
{
    BedrockLootResult raw;
    /* A nonzero value marks a book whose Swift Sneak level was selected.
     * The raw item remains the table's input book: enchantment application,
     * item conversion and NBT are unresolved. Zero means no such marker. */
    int swiftSneakLevel[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS];
    /* Input level passed to native enchanting for leggings; actual
     * enchantments depend on separate thread-local RNG and remain unresolved. */
    int leggingsEnchantLevel[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS];
    /* Encodes random-book enchanting input as level+1 (1..30); zero means
     * no random-book selection. Conversion and enchantments are unresolved. */
    int randomBookLevelPlusOne[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS];
    /* Enchanting input level for damaged diamond hoes; enchantments unresolved. */
    int hoeEnchantLevel[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS];
    /* Nonzero marks an attempted ice-box stew effect; raw data is the selected
     * effect ID. Data IDs 0 and 3 have each been observed in a saved chest. */
    int stewEffectApplied[BEDROCK_SHIPWRECK_LOOT_MAX_STACKS];
} BedrockAncientCityPartialLootResult;

enum { BEDROCK_LOOT_CHEST_SLOTS = 27 };

typedef struct BedrockLootInventory
{
    size_t occupiedSlots;
    uint32_t generationDraws; // raw loot plus splitting, in the main MT stream
    uint32_t slotShuffleDraws, itemShuffleDraws; // 1.19/1.20 independent streams; 1.21 main stream
    size_t discardedStacks; // generated split stacks beyond container capacity
    int discardedItems; // their total item count
    BedrockLootStack slots[BEDROCK_LOOT_CHEST_SLOTS]; // empty: item=NULL,count=0
} BedrockLootInventory;

#ifdef __cplusplus
extern "C" {
#endif

/* Read-only 1.18.30 table metadata from the historical vanilla template pack.
 * No allocation; returned pointers have static lifetime. Includes map/supply
 * functions even where the generator below does not yet implement them.
 * Unknown releases/null output are INVALID_ARGUMENT; unknown types UNSUPPORTED.
 * Output pointer is unchanged on error. This API does not select a loot seed.
 */
int getBedrockShipwreckLootTable(int release, int type,
    const BedrockLootTable **table);

/* Installed 1.19.0.5, 1.20.0.1, 1.21.0.3, 1.21.90.3, 1.21.130.4, 1.26.10.4, 1.26.30.5 and 1.26.50.4 vanilla loot-table entries.
 * UNMODELED_FUNCTION marks effects whose parameters and RNG behavior are not
 * represented here. 1.19 has one city-chest pool; 1.20 and 1.21 add a one-roll
 * trim pool with weights 75 empty, 4 ward and 1 silence smithing template.
 * 1.21.90 changes entry 8 to 1-5 leather and entry 22 to draw-free set_potion;
 * 1.21.130 uses the same effective table; 1.26.10, 1.26.30 and 1.26.50
 * remove name_tag (27 entries, total weight 84). 1.26.30+ consumes the pool
 * rolls range draw before the zero bonus_rolls float draw; earlier releases
 * consume the float first. */
int getBedrockAncientCityLootTable(int release, int type,
    const BedrockLootTable **table);

/* Catalog contains only templates with chest block entities. Index order is
 * lexical resource order, not native selection order. The fixed golden-apple
 * chest has one apple in slot 13; other chests have seedless loot-table NBT.
 * Does not predict which templates generate, rotation, or world positions. */
size_t getBedrockAncientCityChestTemplateCount(int release);
int getBedrockAncientCityChestTemplate(int release, size_t index,
    const BedrockAncientCityTemplate **templateInfo);

/* Apply caller-selected rotation about local (0,0,0), then origin translation.
 * Rotation maps (x,z) to (x,z), (-z,x), (-x,-z), or (z,-x). Bounds are
 * inclusive. This is geometry only: game piece selection, placement pivot,
 * origin and rotation are not inferred. Errors leave output unchanged. */
int placeBedrockAncientCityChestTemplate(int release, size_t index, int rotation,
    Pos3 origin, BedrockAncientCityTemplatePlacement *placement);

/* Model chest coordinates and city-piece traversal order in one candidate city.
 * Does not check viability, block placement, overlapping structures or other
 * consumers of the chunk population RNG. earlierCityChests excludes fixed-item
 * chests and is NOT necessarily the actual RNG draw offset. NULL,0 counts;
 * insufficient capacity writes required count while preserving the buffer.
 * Other errors preserve count and buffer. Model checked in seed-1 1.19 and
 * 1.20 worlds; 1.20 includes the three camps in its main structures pool. */
int getBedrockAncientCityChestsModel(int release, uint64_t worldSeed,
    int regionX, int regionZ, BedrockAncientCityChestPrediction *chests,
    size_t capacity, size_t *count);

/* Experimental raw loot from an explicit independent RNG. Rolls involving
 * unmodeled functions return UNSUPPORTED, preserving RNG and output.
 * Potion set_data follows the fixed-range draw path, consistent with one
 * opened 1.19.0.5 potion chest; broader game verification is still needed.
 * Ice-box stew uses the non-null context of the normal chest-fill path.
 * Swift Sneak books include the modeled enchantment ID and level.
 * This does not derive chest seeds, enchantments, inventory slots or world loot. */
int generateBedrockAncientCityLootModel(int release, int type, BedrockRandom *rng,
    BedrockLootResult *result);

/* Experimental raw loot allowing the Swift Sneak and leggings entries. The returned
 * marker and level represent the attempted enchantment, not a confirmed
 * enchanted item or saved NBT. Leggings levels are inputs to enchanting,
 * not the levels of the generated enchantments. Other unmodeled functions return
 * UNSUPPORTED. Potion behavior has limited game verification, as above.
 * Ice-box stew uses the normal chest-fill context. No chest seed or inventory
 * slots are inferred.
 * Errors preserve both RNG and result. */
int generateBedrockAncientCityPartialLootModel(int release, int type,
    BedrockRandom *rng, BedrockAncientCityPartialLootResult *result);

/* Like the partial model, but uses an explicitly supplied native loot-context
 * +8 pointer-presence flag for ice-box stew effect selection. Applied
 * effects are marked; this raw result does not model inventory slots.
 * Does not infer context. Other unmodeled functions remain unsupported. */
int generateBedrockAncientCityPartialLootWithContextModel(int release, int type,
    int contextFieldPresent, BedrockRandom *rng,
    BedrockAncientCityPartialLootResult *result);

/* Experimental empty-chest inventory from an explicitly saved loot seed.
 * Zero seed and selected unmodeled functions return UNSUPPORTED. Does not
 * infer seeds from a world or model preexisting items. Output is unchanged on
 * error. Swift Sneak is represented by enchantmentId/enchantmentLevel on the
 * enchanted book. Verified against four ordinary and one ice-box opened
 * 1.19.0.5 chests; Swift Sneak has one observed level-1 example. Ice-box
 * stew uses the non-null world context of the normal chest-fill path; both
 * configured stew data values have one observed example. */
int generateBedrockAncientCityInventoryModel(int release, int type, uint32_t lootSeed,
    BedrockLootInventory *result);

/* As above, but also accepts iron/diamond leggings, diamond hoes, and
 * random-enchant books.
 * A random-enchant book retains the input book ID with itemIdentityUnresolved;
 * it may become an enchanted book depending on the separate RNG state.
 * Slots and hoe itemDamage are modeled; enchantmentsUnresolved is set and
 * enchantmentInputLevel records the chest-RNG input to native enchanting.
 * Actual enchantments depend on additional thread-local RNG state and are not
 * returned. Other unmodeled functions remain UNSUPPORTED; errors are atomic. */
int generateBedrockAncientCityPartialInventoryModel(int release, int type,
    uint32_t lootSeed, BedrockLootInventory *result);

/* Like the partial inventory model, but uses an explicitly supplied native
 * context +8 pointer-presence flag for ice-box stew. Stew is split into single-item stacks as observed in
 * two opened chests. If an effect is selected, data is the selected effect ID;
 * stewEffectApplied/stewEffectId report that selection. Context is not inferred.
 * Tested against one observed chest for each effect ID. Errors are atomic. */
int generateBedrockAncientCityPartialInventoryWithContextModel(int release, int type,
    uint32_t lootSeed, int contextFieldPresent, BedrockLootInventory *result);

/* Model one 1.19.0 city chest's seed from its chunk and an explicitly supplied
 * number of prior draws in that chunk's shared population stream. The offset
 * is NOT determined by this API: other chests and world generation may consume
 * draws first. This cannot find chests or predict their seeds end-to-end.
 * Uses the low 32 world-seed bits; upper-bit parity remains unverified.
 * A zero result is the native loot entropy sentinel, not reproducible loot.
 * Output is unchanged on error. Runtime is linear in priorDraws. */
int getBedrockAncientCityChestSeedModel(int release, uint64_t worldSeed,
    int32_t chunkX, int32_t chunkZ, uint32_t priorDraws, uint32_t *lootSeed);

/* Model the native template chest seed-assignment stage with a caller-owned,
 * already-positioned RNG. Supply whether a seedless chest block entity was
 * actually placed; 1 consumes one nextInt31, 0 consumes none. Does not choose
 * placement order, populate a chunk, or infer intervening stream draws.
 * Errors preserve both RNG and result. */
int rollBedrockAncientCityChestSeedModel(int release, int seedlessPlacedChest,
    BedrockRandom *rng, BedrockAncientCityChestSeedRoll *result);

/* Model the RNG calls of one overlapping mineshaft support that may precede
 * an ancient-city chest. The caller supplies the roof test result and the
 * already-positioned shared population RNG. This does not find mineshafts,
 * determine support order or reproduce the surrounding corridor. Errors leave
 * both RNG and result unchanged. Native 1.19 code has been statically audited;
 * this stage has not been independently observed in a 1.19 world. */
int rollBedrockAncientCityPriorSupportRngModel(int release, int roofPresent,
    BedrockRandom *rng, BedrockAncientCityPriorSupportRoll *result);

/* Model the level selection for the 1.19.0 ancient-city table's specific
 * Swift Sneak enchantment, given RNG positioned immediately before that
 * function. Draws one raw word modulo 3 and returns level 1..3. This does not
 * select the loot entry, apply an enchantment to an item, or generate NBT.
 * Errors preserve both RNG and level. The complete enchanted-book loot path
 * remains unsupported. */
int rollBedrockAncientCitySwiftSneakLevelModel(int release, BedrockRandom *rng,
    int *level);

/* Model the contextual overload of the 1.19.0 ice-box set_stew_effect on an
 * already selected, valid suspicious stew item. contextFieldPresent means the native loot context's +8
 * pointer is non-null; its full semantics are not yet established. If absent,
 * no effect is applied and no RNG is consumed. If present, one bounded-two
 * draw selects table data 0 or 3. This does not set count, place slots, derive
 * context, or model item NBT. Which overload a game chest invokes is not yet
 * established. Errors preserve RNG and output. */
int rollBedrockAncientCityStewEffectModel(int release, int contextFieldPresent,
    BedrockRandom *rng, BedrockAncientCityStewEffectRoll *result);

/* EXPERIMENTAL explicit-MT loot model, NOT world-seed chest prediction.
 * TREASURE and SUPPLY are implemented. A supply roll selecting enchanted armor
 * returns UNSUPPORTED atomically: its extra native thread-local RNG is unknown.
 * MAP models items/counts/data and marks its exploration map with a non-NULL
 * mapDestination. Its target and map NBT are NOT generated. Supply
 * random_aux_value draws stew data in [0,6].
 * Caller seeds an independent BedrockRandom. Model draws inclusive integer
 * roll counts, weighted entries, then inclusive set_count values in pool order.
 * Each pool first consumes its default zero-bonus float draw. Explicit range
 * functions consume a draw even when min==max; absent functions consume none.
 * Consumption was checked against the installed 1.18.30.4 binary and one opened
 * treasure and one opened map chest. Broader game verification is necessary.
 * Returns raw, unmerged stacks, NOT inventory slots. No slot shuffling,
 * world-to-chest seeding, terrain, map destinations or enchantments are inferred.
 * On success commits the advanced RNG and result; every error preserves both.
 * RNG must be initialized with bedrockSetSeed; invalid index is rejected.
 */
int generateBedrockShipwreckLootModel(int release, int type, BedrockRandom *rng,
    BedrockLootResult *result);

/* Empty 27-slot shipwreck chest from an EXPLICIT SAVED LOOT SEED.
 * This does not derive that seed from world seed/coordinates. Supports TREASURE
 * and SUPPLY, with the same armor rejection as the raw model. MAP also models
 * item slots with an unresolved mapDestination, NOT a complete usable map.
 * Zero saved seed uses native entropy and returns UNSUPPORTED.
 * Uses the corrected raw generator, native split/coin behavior,
 * and two independently reseeded MSVC-style MT shuffles. Surplus split stacks
 * are discarded as in the native fill path, with counts reported above.
 * Checked against the installed 1.18.30.4 binary and all 27 slots of one saved
 * treasure and one map chest; Model naming remains pending broader samples.
 * No existing inventory, player context, enchantments or map search is modeled.
 * No heap/global RNG use. All non-OK statuses preserve *result.
 */
int generateBedrockShipwreckInventoryModel(int release, int type, uint32_t lootSeed,
    BedrockLootInventory *result);

#ifdef __cplusplus
}
#endif

#endif
