#ifndef BEDROCK_SHIPWRECK_H_
#define BEDROCK_SHIPWRECK_H_

#include "bedrock_loot.h"

/* IDs identify the installed Bedrock templates, NOT the native RNG selection
 * order. Each shape is followed by its degraded version. */
enum BedrockShipwreckTemplateId
{
    BEDROCK_WRECK_WITH_MAST, BEDROCK_WRECK_WITH_MAST_DEGRADED,
    BEDROCK_WRECK_UPSIDEDOWN_FULL, BEDROCK_WRECK_UPSIDEDOWN_FULL_DEGRADED,
    BEDROCK_WRECK_UPSIDEDOWN_FRONT, BEDROCK_WRECK_UPSIDEDOWN_FRONT_DEGRADED,
    BEDROCK_WRECK_UPSIDEDOWN_BACK, BEDROCK_WRECK_UPSIDEDOWN_BACK_DEGRADED,
    BEDROCK_WRECK_SIDEWAYS_FULL, BEDROCK_WRECK_SIDEWAYS_FULL_DEGRADED,
    BEDROCK_WRECK_SIDEWAYS_FRONT, BEDROCK_WRECK_SIDEWAYS_FRONT_DEGRADED,
    BEDROCK_WRECK_SIDEWAYS_BACK, BEDROCK_WRECK_SIDEWAYS_BACK_DEGRADED,
    BEDROCK_WRECK_RIGHTSIDEUP_FULL, BEDROCK_WRECK_RIGHTSIDEUP_FULL_DEGRADED,
    BEDROCK_WRECK_RIGHTSIDEUP_FRONT, BEDROCK_WRECK_RIGHTSIDEUP_FRONT_DEGRADED,
    BEDROCK_WRECK_RIGHTSIDEUP_BACK, BEDROCK_WRECK_RIGHTSIDEUP_BACK_DEGRADED,
    BEDROCK_WRECK_TEMPLATE_COUNT,
};

typedef struct BedrockShipwreckChest
{
    Pos3 pos;
    int lootType; // BedrockShipwreckLootType
} BedrockShipwreckChest;

typedef struct BedrockShipwreckTemplate
{
    const char *name; // actual game resource name, e.g. shipwreck/swwithmast
    int sx, sy, sz;
    int chestCount;
    BedrockShipwreckChest chests[3]; // local actual chest blocks, not DATA markers
} BedrockShipwreckTemplate;

typedef struct BedrockShipwreckLayout
{
    const BedrockShipwreckTemplate *templateInfo;
    int rotation; // 0..3, clockwise quarter turns around caller's origin
    Pos3 origin; // transformed position of template-local (0,0,0)
    Pos3 min, max; // inclusive transformed template bounds (including air)
    int chestCount;
    BedrockShipwreckChest chests[3]; // transformed chest positions and loot types
} BedrockShipwreckLayout;

typedef struct BedrockShipwreckSelection
{
    int templateId, rotation;
    uint32_t draws;
} BedrockShipwreckSelection;

typedef struct BedrockShipwreckChestSeed
{
    int present; // zero: removed by placement roll or no chest at marker
    uint32_t lootSeed; // meaningful only when present; zero is native entropy sentinel
    uint32_t draws;
} BedrockShipwreckChestSeed;

typedef struct BedrockShipwreckTemplateRng
{
    int woodPalette; // native nine-way replacement-settings index, 0..8
    int provisionalSeedCount;
    uint32_t provisionalSeeds[3]; // template-placement traversal order, NOT marker seeds
    uint32_t draws;
} BedrockShipwreckTemplateRng;

typedef struct BedrockShipwreckMarkerOrder
{
    int count;
    int indices[3]; // indices into caller's marker insertion list, in native traversal order
} BedrockShipwreckMarkerOrder;

#ifdef __cplusplus
extern "C" {
#endif

/* Read-only metadata extracted from installed 1.18.30.4 game templates.
 * Returns static-lifetime data. Invalid release/null output INVALID_ARGUMENT;
 * unknown IDs UNSUPPORTED. Output remains unchanged on error.
 */
int getBedrockShipwreckTemplate(int release, int templateId,
    const BedrockShipwreckTemplate **templateInfo);

/* Explicit template geometry, NOT world-seed variant/origin prediction.
 * Caller supplies template, origin and rotation. Rotation maps local (x,z) to
 * (x,z),(-z,x),(-x,-z),(z,-x), preserving Y. No hidden pivot adjustment.
 * Reports template bounds and all chest positions; no raw game blocks are
 * bundled or placed. No terrain fitting, beached/sunken choice, candidate
 * viability, chest seeds, inventory slots or loot generation is performed.
 * Any transformed coordinate outside Pos3's int domain is INVALID_ARGUMENT.
 * Output is unchanged on error. No heap or RNG use.
 */
int placeBedrockShipwreckTemplate(int release, int templateId, int rotation,
    Pos3 origin, BedrockShipwreckLayout *layout);

/* Native template-choice stage from an EXPLICIT placement RNG, not world seed.
 * Caller supplies the already-determined beach flag (exactly 0 or 1).
 * Draws rotation mod 4, then template mod 20. Beaches additionally draw mod 14,
 * replacing the mod-20 choice. Native resource order differs from catalog IDs.
 * This stops before terrain fitting, palette selection and block placement;
 * do not immediately feed its advanced RNG to chest markers. Those intervening
 * stages consume RNG too. No origin or height is predicted here.
 * Seed RNG with bedrockSetSeed. Errors preserve both RNG and output.
 */
int selectBedrockShipwreckTemplateModel(int release, int beached,
    BedrockRandom *rng, BedrockShipwreckSelection *selection);

/* External RNG consumption between selection and marker handling, conditional
 * on successful template placement. Caller supplies the number (0..3) of placed
 * chest block entities whose template NBT lacks LootTableSeed. This is NOT the
 * number surviving the later supply/treasure marker gates. Draws one mod-9 wood
 * replacement palette, then one nextInt31 per seedless placed chest. Provisional
 * seeds may be overwritten by markers and are returned in placement traversal
 * order; no association with catalog chest order is implied. Other template
 * effects, local integrity RNG, bounds/filtering and marker order are external.
 * An absent/already-seeded chest consumes no provisional-seed draw. This API
 * cannot determine that condition, origin, height or the world placement seed.
 * Seed RNG with bedrockSetSeed. Errors preserve RNG/output; unused seed entries
 * are zero. A zero provisional seed retains the native entropy-sentinel meaning.
 */
int rollBedrockShipwreckTemplateRngModel(int release, int seedlessPlacedChests,
    BedrockRandom *rng, BedrockShipwreckTemplateRng *result);

/* Native Windows 1.18.30 marker-container order for 0..3 distinct markers.
 * Caller supplies transformed DATA-marker coordinates in native insertion
 * order, after marker extraction/filtering. These are marker Y, NOT chest Y.
 * Does not establish insertion order from template catalog/asset order and does
 * not determine terrain fitting, marker presence or RNG. Models the native
 * eight-bucket, position-hashed container without allocating or using host STL.
 * Null markers are allowed only for count zero. Duplicate positions, invalid
 * count/release or null result return INVALID_ARGUMENT and preserve output.
 * Unused indices are zero. Caller input can overlap result storage.
 */
int getBedrockShipwreckMarkerOrderModel(int release, const Pos3 *markers,
    int count, BedrockShipwreckMarkerOrder *result);

/* ONE marker from an EXPLICIT RNG positioned at native marker handling.
 * Map: if a chest exists, take nextInt31 as its saved seed (no chance roll).
 * Supply/treasure: first draw nextInt(10); <5 removes the chest. Otherwise take
 * nextInt31 only if a chest block entity exists. Marker filtering, processing
 * order, earlier RNG consumption and world-to-placement seeding are external.
 * hasChest must be 0 or 1. Seed zero remains the native entropy sentinel.
 * Returns OK for removed/absent chests too, with present=0 and lootSeed=0.
 * All errors preserve RNG/output. Does not create or modify game blocks.
 */
int rollBedrockShipwreckChestSeedModel(int release, int lootType, int hasChest,
    BedrockRandom *rng, BedrockShipwreckChestSeed *chest);

#ifdef __cplusplus
}
#endif

#endif
