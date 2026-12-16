/* Seed-45 Bedrock 1.26.10.4 saved ancient-city chest observations. All listed
 * positions lie in modeled region (-13,-19). SST/WAL records can be stale or
 * incomplete. The target chest saved LootTableSeed is 695717252. */
static const struct { int x, y, z, lootType; } city1_26_10ObservedChests[] = {
    {-4906,-49,-7227, BEDROCK_ANCIENT_CITY_CHEST},
    {-4891,-48,-7133, BEDROCK_ANCIENT_CITY_CHEST},
    {-4891,-48,-7102, BEDROCK_ANCIENT_CITY_CHEST},
    {-4888,-50,-7260, BEDROCK_ANCIENT_CITY_CHEST},
    {-4863,-50,-7137, BEDROCK_ANCIENT_CITY_CHEST},
    {-4861,-48,-7159, BEDROCK_ANCIENT_CITY_CHEST},
    {-4853,-47,-7165, BEDROCK_ANCIENT_CITY_CHEST},
    {-4822,-50,-7259, BEDROCK_ANCIENT_CITY_CHEST},
    {-4814,-49,-7152, BEDROCK_ANCIENT_CITY_CHEST},
    {-4790,-49,-7262, BEDROCK_ANCIENT_CITY_CHEST}, /* opened silence trim chest */
    {-4778,-44,-7150, BEDROCK_ANCIENT_CITY_CHEST},
};

/* Opened silence chest at (-4790,-49,-7262), chunk (-300,-454), saved seed
 * 695717252 (population stream offset 532 in this chunk). Its 13 occupied
 * slots match the 1.26.10 table and single-stream inventory pipeline. */
#define CITY_1_26_10_TARGET_SEED UINT32_C(695717252)
static const BedrockAncientCityObservedSlot city1_26_10TargetChest[] = {
    {3,4,0,0,0,"minecraft:bone"},
    {4,1,0,0,0,"minecraft:book"},
    {5,1,0,0,0,"minecraft:glow_berries"},
    {6,1,0,0,0,"minecraft:echo_shard"},
    {10,2,0,0,0,"minecraft:echo_shard"},
    {12,1,0,0,0,"minecraft:sculk_sensor"},
    {13,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
    {17,2,0,0,0,"minecraft:book"},
    {20,1,30,0,0,"minecraft:potion"},
    {22,8,0,0,0,"minecraft:bone"},
    {23,1,0,0,0,"minecraft:book"},
    {24,8,0,0,0,"minecraft:glow_berries"},
    {26,1,0,0,0,"minecraft:sculk_sensor"},
};
