/* Seed-98 Bedrock 1.26.30.5 saved ancient-city chest observations. All listed
 * positions lie in modeled region (11,9). SST/WAL records can be stale or
 * incomplete. The target chest record is opened and cleared; its unopened
 * LootTableSeed was not retained. Population offset 509 in chunk (276,218)
 * gives seed 634118995, whose corrected 1.26.30 table pipeline matches all 13
 * observed slots. The eight independent unopened records below match the
 * population stream at offset 0 for their chunks. */
static const struct { int x, y, z, lootType; } city1_26_30ObservedChests[] = {
    {4220,-37,3479, BEDROCK_ANCIENT_CITY_CHEST}, /* opened, offset-0 match */
    {4231,-44,3479, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {4237,-50,3483, BEDROCK_ANCIENT_CITY_CHEST},
    {4240,-48,3541, BEDROCK_ANCIENT_CITY_CHEST}, /* opened, offset-0 match */
    {4243,-49,3460, BEDROCK_ANCIENT_CITY_CHEST}, /* opened, offset-0 match */
    {4267,-49,3462, BEDROCK_ANCIENT_CITY_CHEST}, /* opened, offset-0 match */
    {4267,-49,3538, BEDROCK_ANCIENT_CITY_CHEST}, /* opened, offset-0 match */
    {4267,-47,3522, BEDROCK_ANCIENT_CITY_CHEST}, /* opened, offset-0 match */
    {4293,-50,3486, BEDROCK_ANCIENT_CITY_CHEST},
    {4304,-48,3411, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {4310,-37,3446, BEDROCK_ANCIENT_CITY_CHEST},
    {4322,-48,3535, BEDROCK_ANCIENT_CITY_CHEST},
    {4322,-48,3551, BEDROCK_ANCIENT_CITY_CHEST},
    {4350,-50,3534, BEDROCK_ANCIENT_CITY_CHEST},
    {4350,-50,3550, BEDROCK_ANCIENT_CITY_CHEST},
    {4397,-44,3406, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {4403,-50,3410, BEDROCK_ANCIENT_CITY_CHEST},
    {4417,-49,3488, BEDROCK_ANCIENT_CITY_CHEST}, /* opened target chest */
};

static const struct { int x, y, z; uint32_t seed; } city1_26_30ChestSeeds[] = {
    {4237,-50,3483, UINT32_C(1047924955)},
    {4293,-50,3486, UINT32_C(2029096044)},
    {4310,-37,3446, UINT32_C(881620373)},
    {4322,-48,3535, UINT32_C(1671319167)},
    {4322,-48,3551, UINT32_C(523166974)},
    {4350,-50,3534, UINT32_C(1725280384)},
    {4350,-50,3550, UINT32_C(1532327678)},
    {4403,-50,3410, UINT32_C(2038569443)},
};

/* Opened target chest at (4417,-49,3488), chunk (276,218). Offset 509 in the
 * chunk population stream gives seed 634118995. The 1.26.30 roll-before-bonus
 * order produces all 13 observed slots with pool-0 rolls 7. */
#define CITY_1_26_30_TARGET_SEED UINT32_C(634118995)
static const BedrockAncientCityObservedSlot city1_26_30TargetChest[] = {
    {1,1,0,0,0,"minecraft:sculk"},
    {3,1,0,0,0,"minecraft:experience_bottle"},
    {5,4,0,0,0,"minecraft:coal"},
    {7,1,0,0,0,"minecraft:experience_bottle"},
    {8,1,0,0,0,"minecraft:sculk"},
    {10,1,0,0,0,"minecraft:music_disc_13"},
    {11,1,0,0,0,"minecraft:glow_berries"},
    {12,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
    {16,1,0,0,0,"minecraft:sculk"},
    {17,1,0,0,0,"minecraft:disc_fragment_5"},
    {19,9,0,0,0,"minecraft:coal"},
    {20,1,0,0,0,"minecraft:sculk"},
    {21,1,0,37,1,"minecraft:enchanted_book"},
};
