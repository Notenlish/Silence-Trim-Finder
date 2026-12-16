/* Seed-1-style test world seed 6754, Bedrock 1.21.90.3 saved ancient-city
 * chest observations. All listed saved/unopened seeds match the population
 * stream formula at offset zero for their chunks. SST/WAL records can be
 * stale or incomplete. */
static const struct { int x, y, z, lootType; } city1_21_90ObservedChests[] = {
    {10445,-49,2886, BEDROCK_ANCIENT_CITY_CHEST},
    {10460,-47,2937, BEDROCK_ANCIENT_CITY_CHEST}, /* opened silence trim chest */
    {10462,-49,2886, BEDROCK_ANCIENT_CITY_CHEST},
    {10466,-50,2861, BEDROCK_ANCIENT_CITY_CHEST},
    {10481,-50,2887, BEDROCK_ANCIENT_CITY_CHEST},
    {10555,-49,2846, BEDROCK_ANCIENT_CITY_CHEST},
    {10574,-44,2858, BEDROCK_ANCIENT_CITY_CHEST},
    {10593,-50,2891, BEDROCK_ANCIENT_CITY_ICE_BOX},
};

static const struct { int x, y, z; uint32_t seed; } city1_21_90ChestSeeds[] = {
    {10445,-49,2886, UINT32_C(1756708649)},
    {10460,-47,2937, UINT32_C(1922664298)},
    {10462,-49,2886, UINT32_C(1546000917)},
    {10466,-50,2861, UINT32_C(1502746207)},
    {10481,-50,2887, UINT32_C(877990305)},
    {10555,-49,2846, UINT32_C(1966157202)},
    {10574,-44,2858, UINT32_C(936928261)},
    {10593,-50,2891, UINT32_C(949822968)},
};

/* Opened silence chest at (10460,-47,2937), chunk (653,183). Its log record
 * also retained LootTableSeed 1922664298, equal to the first population draw.
 * All nine occupied slots are modeled. */
#define CITY_1_21_90_TARGET_SEED UINT32_C(1922664298)
typedef struct BedrockAncientCityObservedSlot
{
    int slot, count, data, enchantId, enchantLevel;
    const char *item;
} BedrockAncientCityObservedSlot;

static const BedrockAncientCityObservedSlot city1_21_90TargetChest[] = {
    {0,1,0,0,0,"minecraft:experience_bottle"},
    {2,1,0,0,0,"minecraft:music_disc_cat"},
    {7,1,0,0,0,"minecraft:experience_bottle"},
    {9,1,0,0,0,"minecraft:music_disc_13"},
    {13,1,0,0,0,"minecraft:sculk_sensor"},
    {16,1,0,0,0,"minecraft:experience_bottle"},
    {17,1,0,0,0,"minecraft:music_disc_cat"},
    {18,2,0,0,0,"minecraft:sculk_sensor"},
    {20,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
};

/* Opened seed-6754 1.21.90.3 chest at (-11397,-50,971), chunk (-713,60),
 * offset-0 seed 1551703097. It validates the 1.21.90 leather entry and the
 * draw-free set_potion(strong_regeneration) entry that saves as damage 30. */
#define CITY_1_21_90_POTION_SEED UINT32_C(1551703097)
static const BedrockAncientCityObservedSlot city1_21_90PotionLeatherChest[] = {
    {0,6,0,0,0,"minecraft:book"},
    {1,1,0,0,0,"minecraft:book"},
    {4,1,0,0,0,"minecraft:leather"},
    {12,1,0,0,0,"minecraft:book"},
    {15,1,0,0,0,"minecraft:ward_armor_trim_smithing_template"},
    {17,2,0,0,0,"minecraft:leather"},
    {18,1,30,0,0,"minecraft:potion"},
    {19,1,30,0,0,"minecraft:potion"},
    {20,1,30,0,0,"minecraft:potion"},
    {22,1,0,0,0,"minecraft:leather"},
};
