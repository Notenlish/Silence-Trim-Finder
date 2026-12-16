/* Seed-89 Bedrock 1.21.130.4 world saved ancient-city observations. The
 * opened target record is at saved NBT (-5936,-44,-2394); all five listed
 * positions lie in modeled region (-16,-7). SST/WAL records can be stale or
 * incomplete. */
static const struct { int x, y, z, lootType; } city1_21_130ObservedChests[] = {
    {-5940,-48,-2476, BEDROCK_ANCIENT_CITY_CHEST},
    {-5936,-44,-2394, BEDROCK_ANCIENT_CITY_CHEST}, /* opened silence trim chest */
    {-5911,-50,-2477, BEDROCK_ANCIENT_CITY_CHEST},
    {-5903,-50,-2473, BEDROCK_ANCIENT_CITY_CHEST},
    {-5902,-50,-2464, BEDROCK_ANCIENT_CITY_CHEST},
};

static const struct { int x, y, z; uint32_t seed; } city1_21_130ChestSeeds[] = {
    {-5940,-48,-2476, UINT32_C(926753388)},
    {-5911,-50,-2477, UINT32_C(764332213)},
    {-5903,-50,-2473, UINT32_C(1039210529)},
    {-5902,-50,-2464, UINT32_C(331266518)},
};

/* Opened silence chest at (-5936,-44,-2394), chunk (-371,-150). The unopened
 * record seed was not retained in the scanned WAL/SST records, but the first
 * population draw is 1432476071 and generates all seven observed slots. */
#define CITY_1_21_130_TARGET_SEED UINT32_C(1432476071)
static const BedrockAncientCityObservedSlot city1_21_130TargetChest[] = {
    {3,1,0,0,0,"minecraft:compass"},
    {8,2,0,0,0,"minecraft:experience_bottle"},
    {9,1,0,0,0,"minecraft:lead"},
    {12,1,0,0,0,"minecraft:music_disc_cat"},
    {16,1,0,0,0,"minecraft:experience_bottle"},
    {24,1,0,0,0,"minecraft:diamond_horse_armor"},
    {25,1,0,0,0,"minecraft:silence_armor_trim_smithing_template"},
};
