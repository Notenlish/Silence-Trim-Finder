/* Seed-1 1.20.0.1 raw saved ancient-city chest observations from the world
 * database. SST/WAL records can be stale or incomplete. The target chest
 * (-1741,-44,-1928) was opened before capture; its original LootTableSeed is
 * omitted, while the other rows retain saved unopened seeds. */
static const struct { int x, y, z, lootType; } city1_20ObservedChests[] = {
    {-1773,-49,-1943, BEDROCK_ANCIENT_CITY_CHEST},
    {-1746,-48,-1946, BEDROCK_ANCIENT_CITY_CHEST},
    {-1746,-48,-1911, BEDROCK_ANCIENT_CITY_CHEST},
    {-1745,-50,-1922, BEDROCK_ANCIENT_CITY_CHEST},
    {-1741,-44,-1928, BEDROCK_ANCIENT_CITY_CHEST}, /* opened silence trim chest */
    {-1720,-48,-1850, BEDROCK_ANCIENT_CITY_CHEST},
    {-1717,-49,-1823, BEDROCK_ANCIENT_CITY_CHEST},
    {-1713,-50,-1749, BEDROCK_ANCIENT_CITY_CHEST},
    {-1698,-50,-1746, BEDROCK_ANCIENT_CITY_CHEST},
    {-1696,-50,-1775, BEDROCK_ANCIENT_CITY_CHEST},
    {-1692,-44,-1742, BEDROCK_ANCIENT_CITY_CHEST},
    {-1659,-49,-1847, BEDROCK_ANCIENT_CITY_CHEST},
    {-1652,-47,-1820, BEDROCK_ANCIENT_CITY_CHEST},
    {-1652,-47,-1812, BEDROCK_ANCIENT_CITY_CHEST},
    {-1645,-50,-1852, BEDROCK_ANCIENT_CITY_ICE_BOX},
};

static const struct { int x, y, z; uint32_t seed, offset; } city1_20ChestSeeds[] = {
    {-1773,-49,-1943, UINT32_C(954786124), 0},
    {-1746,-48,-1946, UINT32_C(1342473262), 0},
    {-1745,-50,-1922, UINT32_C(919697499), 0},
    {-1713,-50,-1749, UINT32_C(1095621949), 0},
    {-1698,-50,-1746, UINT32_C(1942821930), 3},
    {-1696,-50,-1775, UINT32_C(993910166), 3},
    {-1692,-44,-1742, UINT32_C(1978222517), 3},
    {-1659,-49,-1847, UINT32_C(1255900678), 0},
    {-1645,-50,-1852, UINT32_C(249720806), 0},
};

/* Opened target chest inventory, keyed by the inferred first city draw for
 * chunk (-109,-121), seed 334633487. Swift Sneak levels are modeled; the
 * diamond leggings' actual enchantments depend on the non-deterministic
 * thread-local enchantment RNG and remain unresolved. */
#define CITY_1_20_TARGET_SEED UINT32_C(334633487)
static const struct { int slot, count, data, enchantId, enchantLevel; const char *item; } city1_20TargetChest[] = {
    {0,1,0,0,0,"minecraft:candle"},
    {1,1,0,0,0,"minecraft:name_tag"},
    {2,1,0,0,0,"minecraft:book"},
    {3,1,0,37,1,"minecraft:enchanted_book"},
    {4,1,0,0,0,"minecraft:saddle"},
    {5,1,0,0,0,"minecraft:book"},
    {6,1,0,0,0,"minecraft:bone"},
    {7,1,0,0,0,"minecraft:echo_shard"},
    {8,1,0,0,0,"minecraft:bone"},
    {10,1,0,0,0,"minecraft:book"},
    {12,1,0,0,0,"minecraft:book"},
    {13,1,0,0,0,"minecraft:sculk_catalyst"},
    {14,1,0,37,3,"minecraft:enchanted_book"},
    {17,1,0,0,0,"minecraft:book"},
    {18,1,0,0,0,"minecraft:book"},
    {19,3,0,0,0,"minecraft:book"},
    {20,1,0,0,0,"minecraft:bone"},
    {21,1,0,0,0,"minecraft:diamond_leggings"},
    {22,1,0,0,0,"minecraft:bone"},
    {23,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
    {24,1,0,0,0,"minecraft:bone"},
    {25,1,0,0,0,"minecraft:book"},
    {26,1,0,0,0,"minecraft:sculk_catalyst"},
};
