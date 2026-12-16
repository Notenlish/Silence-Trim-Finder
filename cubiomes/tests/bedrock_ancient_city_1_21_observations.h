/* Seed-1 1.21.0.3 saved ancient-city chest observations. The target chest
 * (-1741,-44,-1928) and other opened records were read from the world DB;
 * unopened rows retain saved LootTableSeed values. SST/WAL records can be
 * stale or incomplete. */
static const struct { int x, y, z, lootType; } city1_21ObservedChests[] = {
    {-1885,-47,-1813, BEDROCK_ANCIENT_CITY_CHEST},
    {-1885,-47,-1821, BEDROCK_ANCIENT_CITY_CHEST},
    {-1854,-50,-1817, BEDROCK_ANCIENT_CITY_CHEST},
    {-1796,-47,-1739, BEDROCK_ANCIENT_CITY_CHEST},
    {-1746,-48,-1946, BEDROCK_ANCIENT_CITY_CHEST},
    {-1746,-48,-1911, BEDROCK_ANCIENT_CITY_CHEST},
    {-1741,-44,-1928, BEDROCK_ANCIENT_CITY_CHEST}, /* opened silence trim chest */
    {-1740,-49,-1881, BEDROCK_ANCIENT_CITY_CHEST},
    {-1720,-48,-1850, BEDROCK_ANCIENT_CITY_CHEST},
    {-1717,-49,-1823, BEDROCK_ANCIENT_CITY_CHEST},
    {-1713,-50,-1749, BEDROCK_ANCIENT_CITY_CHEST},
    {-1699,-49,-1823, BEDROCK_ANCIENT_CITY_CHEST},
    {-1696,-50,-1775, BEDROCK_ANCIENT_CITY_CHEST},
    {-1692,-44,-1742, BEDROCK_ANCIENT_CITY_CHEST},
    {-1652,-47,-1820, BEDROCK_ANCIENT_CITY_CHEST},
    {-1652,-47,-1812, BEDROCK_ANCIENT_CITY_CHEST},
};

static const struct { int x, y, z; uint32_t seed, offset; } city1_21ChestSeeds[] = {
    {-1746,-48,-1946, UINT32_C(1342473262), 0},
    {-1746,-48,-1911, UINT32_C(975775076), 0},
    {-1740,-49,-1881, UINT32_C(1978927734), 0},
    {-1720,-48,-1850, UINT32_C(1322767056), 0},
    {-1717,-49,-1823, UINT32_C(1753471478), 0},
    {-1699,-49,-1823, UINT32_C(1261013615), 0},
    {-1652,-47,-1812, UINT32_C(563278370), 1},
};

/* Opened 1.21.0.3 silence-trim chest. Its chunk (-109,-121) has one modeled
 * chest and the first population draw is 334633487. The 1.21 inventory
 * pipeline shuffles slots from the continuing loot RNG before splitting and
 * shuffles finalized stacks from that same RNG after splitting. */
#define CITY_1_21_TARGET_SEED UINT32_C(334633487)
static const struct { int slot, count, data, enchantId, enchantLevel; const char *item; } city1_21TargetChest[] = {
    {0,1,0,0,0,"minecraft:candle"},
    {1,9,0,0,0,"minecraft:book"},
    {2,1,0,0,0,"minecraft:bone"},
    {3,1,0,0,0,"minecraft:bone"},
    {5,1,0,0,0,"minecraft:diamond_leggings"},
    {6,1,0,0,0,"minecraft:echo_shard"},
    {8,3,0,0,0,"minecraft:bone"},
    {9,1,0,37,1,"minecraft:enchanted_book"},
    {10,1,0,0,0,"minecraft:saddle"},
    {14,1,0,0,0,"minecraft:book"},
    {15,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
    {16,1,0,0,0,"minecraft:name_tag"},
    {20,1,0,0,0,"minecraft:sculk_catalyst"},
    {23,1,0,0,0,"minecraft:sculk_catalyst"},
    {26,1,0,37,3,"minecraft:enchanted_book"},
};

/* Opened seed-1 1.21.0.3 chest at (-1885,-47,-1821), stream offset 0 seed
 * 1449953756. It exercises multi-stack splitting and the 1.21 single-stream
 * shuffles. */
static const struct { int slot, count, data, enchantId, enchantLevel; const char *item; } city1_21SecondChest[] = {
    {1,1,0,0,0,"minecraft:echo_shard"},
    {5,1,0,0,0,"minecraft:candle"},
    {6,1,0,0,0,"minecraft:sculk_sensor"},
    {7,1,0,0,0,"minecraft:book"},
    {8,1,0,0,0,"minecraft:echo_shard"},
    {9,1,0,0,0,"minecraft:candle"},
    {12,1,0,0,0,"minecraft:book"},
    {14,1,0,0,0,"minecraft:book"},
    {15,1,0,37,3,"minecraft:enchanted_book"},
    {16,1,0,0,0,"minecraft:book"},
    {17,1,0,0,0,"minecraft:sculk_sensor"},
    {20,1,0,0,0,"minecraft:book"},
    {23,2,0,0,0,"minecraft:book"},
    {24,2,0,0,0,"minecraft:book"},
    {25,1,0,0,0,"minecraft:book"},
};
