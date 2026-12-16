#include "finders.h"
#include "generator.h"
#include "jigsaw/jigsaw.h"
#include "loot/items.h"
#include "loot/loot_table_context.h"
#include "loot/loot_tables.h"
#include "bedrock_ancient_city.h"
#include "bedrock_loot.h"
#include "bedrock_rng.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// gcc ancient_city.c -L. -lcubiomes -fwrapv -lm -o ancient.exe

// This must be the same value as the JS code
#define MAX_CHESTS 500

struct chest_position {
  int64_t x;
  int64_t y;
  int64_t z;
};

static int floor_div(int a, int b) {
  int q = a / b;
  int r = a % b;
  return q - ((r != 0) && ((r < 0) != (b < 0)));
}

static int is_ancient_city_loot_table(const char *lootTable) {
  return lootTable &&
         (strcmp(lootTable, "chests/ancient_city") == 0 ||
          strcmp(lootTable, "minecraft:chests/ancient_city") == 0 ||
          strcmp(lootTable, "ancient_city") == 0);
}

static int is_ancient_city_ice_box_loot_table(const char *lootTable) {
  return lootTable &&
         (strcmp(lootTable, "chests/ancient_city_ice_box") == 0 ||
          strcmp(lootTable, "minecraft:chests/ancient_city_ice_box") == 0 ||
          strcmp(lootTable, "ancient_city_ice_box") == 0);
}

static int generated_loot_has_silence_trim(LootTableContext *ctx) {
  for (int i = 0; i < ctx->generated_item_count; i++) {
    ItemStack *item = &ctx->generated_items[i];
    if (get_global_item_id(ctx, item->item) ==
        ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE) {
      return 1;
    }
  }
  return 0;
}

static int generated_loot_has_item(enum Item target, LootTableContext *ctx) {
  for (int i = 0; i < ctx->generated_item_count; i++) {
    ItemStack *item = &ctx->generated_items[i];
    // is this correct?
    if (get_global_item_id(ctx, item->item) == target) {
      return 1;
    }
  }
  return 0;
}

static int isBedrockAncientCityRelease(int release) {
  return release == MCBE_1_19_0 || release == MCBE_1_20_0 ||
         release == MCBE_1_21_0 || release == MCBE_1_21_90 ||
         release == MCBE_1_21_130 || release == MCBE_1_26_10 ||
         release == MCBE_1_26_30 || release == MCBE_1_26_50;
}

static int isBedrockRelease(int release) {
  return release == MCBE_1_18_30 || isBedrockAncientCityRelease(release);
}

static const char *bedrockTrimItemName(enum Item item) {
  switch (item) {
  case ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE:
    return "minecraft:silence_armor_trim_smithing_template";
  case ITEM_WARD_ARMOR_TRIM_SMITHING_TEMPLATE:
    return "minecraft:ward_armor_trim_smithing_template";
  default:
    return NULL;
  }
}

static int bedrockLootHasItem(int release, uint32_t lootSeed,
                              const char *itemName) {
  BedrockRandom rng;
  BedrockAncientCityPartialLootResult loot;
  memset(&loot, 0, sizeof(loot));
  bedrockSetSeed(&rng, lootSeed);
  if (generateBedrockAncientCityPartialLootModel(
          release, BEDROCK_ANCIENT_CITY_CHEST, &rng, &loot) != BEDROCK_OK)
    return 0;
  for (size_t i = 0; i < loot.raw.stackCount; i++) {
    const char *item = loot.raw.stacks[i].item;
    if (item && strcmp(item, itemName) == 0)
      return 1;
  }
  return 0;
}

/*
 * Experimental Bedrock ancient-city search.
 *
 * Candidate cities are filtered with the experimental Deep Dark climate
 * estimate because ancient cities generate in the Deep Dark. Chest loot seeds
 * are modeled from the chunk population stream using the modeled count of
 * earlier city chests in the same chunk. Other structures (e.g. mineshafts)
 * can consume additional draws before a chest, so this remains an estimate
 * rather than a guarantee.
 */
static int searchBedrockAncientCityForTrims(
    uint64_t seed, int release, int centerBlockX, int centerBlockZ, int rangeX,
    int rangeZ, enum Item item, struct chest_position *chest_positions) {
  if (!isBedrockAncientCityRelease(release))
    return 0;
  const char *targetItem = bedrockTrimItemName(item);
  if (!targetItem || rangeX < 0 || rangeZ < 0)
    return 0;

  int64_t minBlockX64 = (int64_t)centerBlockX - rangeX;
  int64_t maxBlockX64 = (int64_t)centerBlockX + rangeX;
  int64_t minBlockZ64 = (int64_t)centerBlockZ - rangeZ;
  int64_t maxBlockZ64 = (int64_t)centerBlockZ + rangeZ;
  if (minBlockX64 < -30000000 || maxBlockX64 > 30000000 ||
      minBlockZ64 < -30000000 || maxBlockZ64 > 30000000)
    return 0;
  const int minBlockX = (int)minBlockX64;
  const int maxBlockX = (int)maxBlockX64;
  const int minBlockZ = (int)minBlockZ64;
  const int maxBlockZ = (int)maxBlockZ64;

  BedrockStructureConfig config;
  if (getBedrockStructureConfig(release, Ancient_City, &config) != BEDROCK_OK)
    return 0;
  const int regionBlockSize = config.spacing * 16;
  const int minRegX = floor_div(minBlockX, regionBlockSize);
  const int maxRegX = floor_div(maxBlockX, regionBlockSize);
  const int minRegZ = floor_div(minBlockZ, regionBlockSize);
  const int maxRegZ = floor_div(maxBlockZ, regionBlockSize);

  BedrockAncientCityClimateModel climate;
  if (initBedrockAncientCityClimateModel(release, &climate, seed) !=
      BEDROCK_OK)
    return 0;

  int matches = 0;
  for (int regZ = minRegZ; regZ <= maxRegZ; regZ++) {
    for (int regX = minRegX; regX <= maxRegX; regX++) {
      BedrockAncientCityStart start;
      if (getBedrockAncientCityStartModel(release, seed, regX, regZ, &start) !=
          BEDROCK_OK)
        continue;
      if (start.candidate.x < minBlockX || start.candidate.x > maxBlockX ||
          start.candidate.z < minBlockZ || start.candidate.z > maxBlockZ)
        continue;

      BedrockAncientCityCandidateEstimate estimate;
      memset(&estimate, 0, sizeof(estimate));
      if (estimateBedrockAncientCityCandidateBiomeModel(
              &climate, regX, regZ, &estimate) != BEDROCK_OK)
        continue;
      if (estimate.deepDark != 1)
        continue;

      BedrockAncientCityChestPrediction chests[512 * 3];
      size_t chestCount = 0;
      if (getBedrockAncientCityChestsModel(release, seed, regX, regZ, chests,
                                           sizeof(chests) / sizeof(*chests),
                                           &chestCount) != BEDROCK_OK)
        continue;

      for (size_t i = 0; i < chestCount; i++) {
        if (chests[i].lootType != BEDROCK_ANCIENT_CITY_CHEST)
          continue;
        int chunkX = floor_div(chests[i].pos.x, 16);
        int chunkZ = floor_div(chests[i].pos.z, 16);
        uint32_t lootSeed = 0;
        if (getBedrockAncientCityChestSeedModel(
                release, seed, chunkX, chunkZ, chests[i].earlierCityChests,
                &lootSeed) != BEDROCK_OK)
          continue;
        /* Zero is the native entropy sentinel rather than a deterministic
         * saved loot seed, so the loot cannot be reproduced for this case. */
        if (lootSeed == 0)
          continue;
        if (!bedrockLootHasItem(release, lootSeed, targetItem))
          continue;
        if (matches < MAX_CHESTS) {
          if (chest_positions) {
            chest_positions[matches].x = chests[i].pos.x;
            chest_positions[matches].y = chests[i].pos.y;
            chest_positions[matches].z = chests[i].pos.z;
          }
          matches++;
        }
      }
    }
  }
  return matches;
}

/*
 * Searches ancient cities in the rectangle:
 *   [centerBlockX - rangeX, centerBlockX + rangeX]
 *   [centerBlockZ - rangeZ, centerBlockZ + rangeZ]
 *
 * centerBlockX/Z and rangeX/Z are block coordinates / block distances.
 * Prints every ancient city chest that generates a silence armor trim.
 * Returns the number of matching chests found.
 */
static int searchAncientCityForTrimsWithBiomes(uint64_t seed, int mc, int centerBlockX,
                              int centerBlockZ, int rangeX, int rangeZ,
                              enum Item item,
                              struct chest_position *chest_positions,
                              int largeBiomes) {
  const int structureType = Ancient_City;
  StructureConfig sconf;
  Generator g;
  LootTableContext *lootCtx = NULL;
  LootTableContext *iceBoxCtx = NULL;
  int matches = 0;

  if (!getStructureConfig(structureType, mc, &sconf)) {
    fprintf(stderr, "Ancient cities are not supported for mc version %d\n", mc);
    return 0;
  }
  if (!init_loot_table_name(&lootCtx, "ancient_city", mc) || !lootCtx) {
    fprintf(stderr, "Could not initialise ancient_city loot table\n");
    return 0;
  }
  if (!init_loot_table_name(&iceBoxCtx, "ancient_city_ice_box", mc) ||
      !iceBoxCtx) {
    fprintf(stderr, "Could not initialise ancient_city_ice_box loot table\n");
    return 0;
  }

  setupGenerator(&g, mc, largeBiomes ? LARGE_BIOMES : 0);
  applySeed(&g, DIM_OVERWORLD, seed);

  const uint64_t structureSeed = seed & ((1ULL << 48) - 1);
  const int regionBlockSize = sconf.regionSize * 16;
  const int minBlockX = centerBlockX - rangeX;
  const int maxBlockX = centerBlockX + rangeX;
  const int minBlockZ = centerBlockZ - rangeZ;
  const int maxBlockZ = centerBlockZ + rangeZ;
  const int minRegX = floor_div(minBlockX, regionBlockSize);
  const int maxRegX = floor_div(maxBlockX, regionBlockSize);
  const int minRegZ = floor_div(minBlockZ, regionBlockSize);
  const int maxRegZ = floor_div(maxBlockZ, regionBlockSize);

  for (int regX = minRegX; regX <= maxRegX; regX++) {
    for (int regZ = minRegZ; regZ <= maxRegZ; regZ++) {
      Pos p;
      if (!getStructurePos(structureType, mc, structureSeed, regX, regZ, &p))
        continue;

      if (p.x < minBlockX || p.x > maxBlockX || p.z < minBlockZ ||
          p.z > maxBlockZ)
        continue;

      if (!isViableStructurePos(structureType, &g, p.x, p.z, 0))
        continue;

      JigsawPiece pieces[1024];
      JigsawChest chests[256];
      int nPieces = 0;
      int nChests = getJigsawStructureLoot(structureType, mc, -1, seed,
                                           p.x >> 4, p.z >> 4, NULL, NULL,
                                           pieces, 1024, &nPieces, chests, 256);

      if (nChests < 0) {
        fprintf(stderr,
                "Failed to generate ancient city jigsaw loot at (%d, %d)\n",
                p.x, p.z);
        continue;
      }

      for (int i = 0; i < nChests; i++) {
        if (!chests[i].seedExact)
          continue;
        if (is_ancient_city_loot_table(chests[i].lootTable)) {
          set_loot_seed(lootCtx, chests[i].lootSeed);
          generate_loot(lootCtx);

          if (generated_loot_has_item(item, lootCtx) &&
              matches < (MAX_CHESTS)) {
            printf("MATCH seed=%" PRIu64
                   " city=(%d,%d) chest=(%d %d %d) lootSeed=%" PRIu64
                   " pieces=%d chestIndex=%d\n",
                   seed, p.x, p.z, chests[i].x, chests[i].y, chests[i].z,
                   chests[i].lootSeed, nPieces, i);
            chest_positions[matches].x = chests[i].x;
            chest_positions[matches].y = chests[i].y;
            chest_positions[matches].z = chests[i].z;

            matches++;
          }
        } else if (is_ancient_city_ice_box_loot_table(chests[i].lootTable)) {
          // Ice boxes never contain silence trims, but generate their loot
          // anyway so loot generation can be verified against vanilla.
          set_loot_seed(iceBoxCtx, chests[i].lootSeed);
          generate_loot(iceBoxCtx);
          // printf("ICEBOX seed=%" PRIu64
          //        " city=(%d,%d) chest=(%d %d %d) lootSeed=%" PRIu64
          //        " items=%d\n",
          //        seed, p.x, p.z, chests[i].x, chests[i].y, chests[i].z,
          //        chests[i].lootSeed, iceBoxCtx->generated_item_count);
        }
      }
    }
  }

  return matches;
}

// Preserve the default-world API for existing WASM and native callers.
int searchAncientCityForTrims(uint64_t seed, int mc, int centerBlockX,
                              int centerBlockZ, int rangeX, int rangeZ,
                              enum Item item,
                              struct chest_position *chest_positions) {
  if (isBedrockRelease(mc))
    return searchBedrockAncientCityForTrims(
        seed, mc, centerBlockX, centerBlockZ, rangeX, rangeZ, item,
        chest_positions);
  return searchAncientCityForTrimsWithBiomes(
      seed, mc, centerBlockX, centerBlockZ, rangeX, rangeZ, item,
      chest_positions, 0);
}

int find_silence_trims_bedrock(uint64_t seed, int release, int centerX,
                               int centerZ, int rangeX, int rangeZ,
                               struct chest_position *output) {
  return searchBedrockAncientCityForTrims(
      seed, release, centerX, centerZ, rangeX, rangeZ,
      ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE, output);
}

int find_ward_trims_bedrock(uint64_t seed, int release, int centerX,
                            int centerZ, int rangeX, int rangeZ,
                            struct chest_position *output) {
  return searchBedrockAncientCityForTrims(
      seed, release, centerX, centerZ, rangeX, rangeZ,
      ITEM_WARD_ARMOR_TRIM_SMITHING_TEMPLATE, output);
}

int find_silence_trims_with_biomes(uint64_t seed, int centerX, int centerZ,
                                  int rangeX, int rangeZ, int mc,
                                  struct chest_position *output,
                                  int largeBiomes) {
  if (isBedrockRelease(mc))
    return searchBedrockAncientCityForTrims(
        seed, mc, centerX, centerZ, rangeX, rangeZ,
        ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE, output);
  return searchAncientCityForTrimsWithBiomes(
      seed, mc, centerX, centerZ, rangeX, rangeZ,
      ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE, output, largeBiomes);
}

/*
 * Parses a version argument into an MCVersion enum value.
 * Accepts either a plain integer (the enum value) or a version string
 * such as "1.20", "1.21.4", "1.21.11", "26.1".
 * Returns -1 on failure.
 */
static int parse_mc_version(const char *arg) {
  char *end = NULL;
  long v = strtol(arg, &end, 10);
  if (end && *end == '\0') {
    // plain integer: the MCVersion enum value
    if (v >= MC_1_19 && v <= MC_NEWEST)
      return (int)v;
    return -1;
  }

  int major = 0, minor = 0, patch = 0;
  if (sscanf(arg, "%d.%d.%d", &major, &minor, &patch) == 3) {
    if (major == 1 && minor == 21) {
      switch (patch) {
      case 0:
      case 1:
        return MC_1_21_1; // 1.21 - 1.21.1
      case 2:
      case 3:
        return MC_1_21_3; // 1.21.2 - 1.21.3
      case 4:
        return MC_1_21_WD; // 1.21.4
      case 5:
        return MC_1_21_5;
      case 6:
      case 7:
      case 8:
        return MC_1_21_6; // 1.21.6 - 1.21.8
      case 9:
      case 10:
        return MC_1_21_9; // 1.21.9 - 1.21.10
      case 11:
        return MC_1_21_11;
      default:
        return -1;
      }
    }
    if (major == 1 && minor == 20 && patch >= 0)
      return MC_1_20;
    if (major == 26 && minor == 1 && patch == 0)
      return MC_26_1;
    if (major == 26 && minor == 2 && patch == 0)
      return MC_26_2;
    if (major == 26 && minor == 3 && patch == 0)
      return MC_26_3;
    return -1;
  }

  int a = 0, b = 0;
  if (sscanf(arg, "%d.%d", &a, &b) == 2) {
    if (a == 1 && b == 20)
      return MC_1_20;
    if (a == 1 && b == 21)
      return MC_1_21_1; // 1.21 -> 1.21.1
    if (a == 26 && b == 1)
      return MC_26_1;
    if (a == 26 && b == 2)
      return MC_26_2;
    if (a == 26 && b == 3)
      return MC_26_3;
  }
  return -1;
}

int find_silence_trims(uint64_t seed, int centerX, int centerZ, int rangeX,
                       int rangeZ, int mc, struct chest_position *output) {
  printf("Searching seed=%" PRIu64 " mc=%d center=(%d,%d) range=(%d,%d)\n",
         seed, mc, centerX, centerZ, rangeX, rangeZ);
  // struct chest_position chest_positions[MAX_CHESTS];

  int matches = searchAncientCityForTrims(
      seed, mc, centerX, centerZ, rangeX, rangeZ,
      ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE, output);

  printf("Found %d silence trim chest(s).\n", matches);
  return matches;
  // return 1;
}

int find_ward_trims(uint64_t seed, int centerX, int centerZ, int rangeX,
                    int rangeZ, int mc, struct chest_position *output) {
  printf("Searching seed=%" PRIu64 " mc=%d center=(%d,%d) range=(%d,%d)\n",
         seed, mc, centerX, centerZ, rangeX, rangeZ);
  // struct chest_position chest_positions[MAX_CHESTS];

  int matches =
      searchAncientCityForTrims(seed, mc, centerX, centerZ, rangeX, rangeZ,
                                ITEM_WARD_ARMOR_TRIM_SMITHING_TEMPLATE, output);

  printf("Found %d silence trim chest(s).\n", matches);
  return matches;
  // return 1;
}

int main(int argc, char **argv) {
  uint64_t seed = 3075358256516822746ULL;
  int centerX = 0;
  int centerZ = 0;
  int rangeX = 10000;
  int rangeZ = 10000;
  int mc = MC_26_3;

  // collect positional args, ignoring -mc <version> flag pairs
  int positional[8];
  int npos = 0;
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-mc") == 0 && i + 1 < argc) {
      mc = parse_mc_version(argv[++i]);
      if (mc < 0) {
        fprintf(stderr, "Invalid version '%s'\n", argv[i]);
        return 1;
      }
    } else {
      positional[npos++] = i;
    }
  }

  if (npos > 0)
    seed = strtoull(argv[positional[0]], NULL, 10);
  if (npos > 2) {
    centerX = atoi(argv[positional[1]]);
    centerZ = atoi(argv[positional[2]]);
  }
  if (npos > 4) {
    rangeX = atoi(argv[positional[3]]);
    rangeZ = atoi(argv[positional[4]]);
  }
  if (npos > 5) {
    mc = parse_mc_version(argv[positional[5]]);
    if (mc < 0) {
      fprintf(stderr, "Invalid version '%s'\n", argv[positional[5]]);
      return 1;
    }
  }

  struct chest_position chest_positions[MAX_CHESTS];

  printf("Searching seed=%" PRIu64 " mc=%d center=(%d,%d) range=(%d,%d)\n",
         seed, mc, centerX, centerZ, rangeX, rangeZ);
  int matches = searchAncientCityForTrims(
      seed, mc, centerX, centerZ, rangeX, rangeZ,
      ITEM_SILENCE_ARMOR_TRIM_SMITHING_TEMPLATE, chest_positions);
  printf("Found %d silence trim chest(s).\n", matches);

  return 0;
}
