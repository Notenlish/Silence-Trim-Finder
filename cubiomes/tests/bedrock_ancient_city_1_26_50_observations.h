/* Seed-14 Bedrock 1.26.50.4 saved ancient-city chest observations. All listed
 * positions lie in modeled region (-13,4). SST/WAL records can be stale or
 * incomplete. The target chest at (-4852,-47,1660) is opened and cleared; its
 * unopened LootTableSeed was not retained. Population offset 1 in chunk
 * (-304,103) gives seed 1830499872, whose 1.26.30+ table pipeline matches all
 * 18 observed slots. Its chunk's earlier modeled city chest at
 * (-4860,-47,1660) retains saved offset-0 seed 325051378. The unopened records
 * below match population-stream offsets 0 or 1 for their chunks. */
static const struct { int x, y, z, lootType; } city1_26_50ObservedChests[] = {
    {-4975,-48,1712, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4951,-49,1753, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4951,-47,1720, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4932,-50,1754, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4927,-44,1721, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4896,-37,1777, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4892,-50,1581, BEDROCK_ANCIENT_CITY_ICE_BOX},
    {-4863,-49,1635, BEDROCK_ANCIENT_CITY_CHEST},
    {-4861,-47,1804, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4860,-47,1660, BEDROCK_ANCIENT_CITY_CHEST},
    {-4860,-47,1626, BEDROCK_ANCIENT_CITY_CHEST},
    {-4853,-47,1804, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4852,-47,1660, BEDROCK_ANCIENT_CITY_CHEST}, /* opened target chest */
    {-4852,-47,1626, BEDROCK_ANCIENT_CITY_CHEST},
    {-4852,-44,1815, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4851,-44,1599, BEDROCK_ANCIENT_CITY_CHEST},
    {-4846,-47,1756, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4846,-47,1764, BEDROCK_ANCIENT_CITY_CHEST}, /* opened */
    {-4838,-49,1729, BEDROCK_ANCIENT_CITY_CHEST},
    {-4783,-50,1761, BEDROCK_ANCIENT_CITY_ICE_BOX}, /* opened */
    {-4779,-50,1630, BEDROCK_ANCIENT_CITY_CHEST},
    {-4771,-50,1634, BEDROCK_ANCIENT_CITY_CHEST},
};

static const struct { int x, y, z; uint32_t seed, offset; } city1_26_50ChestSeeds[] = {
    {-4892,-50,1581, UINT32_C(1014448391), 0},
    {-4863,-49,1635, UINT32_C(77346381), 0},
    {-4860,-47,1626, UINT32_C(112903690), 0},
    {-4852,-47,1626, UINT32_C(715714362), 1},
    {-4851,-44,1599, UINT32_C(730877300), 0},
    {-4860,-47,1660, UINT32_C(325051378), 0},
    {-4838,-49,1729, UINT32_C(1759878653), 0},
    {-4779,-50,1630, UINT32_C(138525779), 1},
    {-4771,-50,1634, UINT32_C(588043708), 0},
};

/* Opened target chest at (-4852,-47,1660), chunk (-304,103). Offset 1 in the
 * chunk population stream gives seed 1830499872. The 1.26.50 roll-before-bonus
 * order produces all 18 observed slots; its saved iron-leggings enchantment
 * (observed id 3, level 3) remains unresolved. */
#define CITY_1_26_50_TARGET_SEED UINT32_C(1830499872)
static const BedrockAncientCityObservedSlot city1_26_50TargetChest[] = {
    {0,1,0,0,0,"minecraft:experience_bottle"},
    {2,2,0,0,0,"minecraft:candle"},
    {3,1,0,0,0,"minecraft:disc_fragment_5"},
    {4,5,0,0,0,"minecraft:sculk"},
    {5,1,0,0,0,"minecraft:book"},
    {6,1,0,0,0,"minecraft:compass"},
    {7,1,0,0,0,"minecraft:candle"},
    {9,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
    {10,1,0,0,0,"minecraft:iron_leggings"},
    {12,1,0,0,0,"minecraft:book"},
    {14,2,0,0,0,"minecraft:sculk"},
    {17,1,0,0,0,"minecraft:sculk"},
    {18,4,0,0,0,"minecraft:book"},
    {20,1,0,0,0,"minecraft:disc_fragment_5"},
    {21,2,0,0,0,"minecraft:book"},
    {22,1,0,0,0,"minecraft:sculk"},
    {23,1,0,0,0,"minecraft:music_disc_13"},
    {25,1,0,0,0,"minecraft:book"},
};
