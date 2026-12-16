#include "bedrock_ancient_city.h"

#include <limits.h>
#include <string.h>

#define AC_MAX_CHESTS (512 * 3)

static int acFloorDiv(int a, int b)
{
    int q = a / b, r = a % b;
    return q - (r != 0 && ((r < 0) != (b < 0)));
}

/* Return 0 to continue, 1 on an error status stored in *status. */
static int ancientCitySearchPass(int release, uint64_t worldSeed, int minBlockX,
    int minBlockZ, int maxBlockX, int maxBlockZ, int rx0, int rx1, int rz0,
    int rz1, int biomeFilter, BedrockAncientCityClimateModel *model,
    BedrockAncientCityChestResult *output, size_t *total, int *status)
{
    for (int rz = rz0; rz <= rz1; rz++)
    {
        for (int rx = rx0; rx <= rx1; rx++)
        {
            BedrockAncientCityStart start;
            *status = getBedrockAncientCityStartModel(release, worldSeed,
                rx, rz, &start);
            if (*status != BEDROCK_OK) return 1;
            if (start.candidate.x < minBlockX || start.candidate.x > maxBlockX ||
                start.candidate.z < minBlockZ || start.candidate.z > maxBlockZ)
                continue;

            BedrockAncientCityCandidateEstimate estimate;
            memset(&estimate, 0, sizeof(estimate));
            int deepDark = -1, certified = 0;
            *status = estimateBedrockAncientCityCandidateBiomeModel(model,
                rx, rz, &estimate);
            if (*status == BEDROCK_UNSUPPORTED)
                *status = BEDROCK_OK;
            else if (*status != BEDROCK_OK)
                return 1;
            else
            {
                deepDark = estimate.deepDark;
                certified = estimate.climateCertified;
            }
            if (biomeFilter == BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_ESTIMATE &&
                deepDark != 1)
                continue;
            if (biomeFilter == BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED &&
                (deepDark != 1 || !certified))
                continue;

            BedrockAncientCityChestPrediction chests[AC_MAX_CHESTS];
            size_t chestCount = 0;
            *status = getBedrockAncientCityChestsModel(release, worldSeed,
                rx, rz, chests, AC_MAX_CHESTS, &chestCount);
            if (*status != BEDROCK_OK) return 1;
            if (chestCount > AC_MAX_CHESTS)
            {
                *status = BEDROCK_UNSUPPORTED;
                return 1;
            }
            for (size_t i = 0; i < chestCount; i++)
            {
                if (output)
                {
                    BedrockAncientCityChestResult *out = output + *total;
                    out->regionX = rx;
                    out->regionZ = rz;
                    out->start = start;
                    out->deepDark = deepDark;
                    out->climateCertified = certified;
                    out->chest = chests[i];
                }
                (*total)++;
            }
        }
    }
    return 0;
}

int findBedrockAncientCityChestsModel(int release, uint64_t worldSeed,
    int minBlockX, int minBlockZ, int maxBlockX, int maxBlockZ,
    int biomeFilter, uint32_t maxRegions,
    BedrockAncientCityChestResult *output, size_t capacity, size_t *count)
{
    if ((release != MCBE_1_19_0 && release != MCBE_1_20_0 &&
         release != MCBE_1_21_0 && release != MCBE_1_21_90 &&
        release != MCBE_1_21_130 && release != MCBE_1_26_10 &&
        release != MCBE_1_26_30 && release != MCBE_1_26_50) || !count ||
        (!output && capacity) ||
        minBlockX > maxBlockX || minBlockZ > maxBlockZ ||
        minBlockX < -30000000 || maxBlockX > 30000000 ||
        minBlockZ < -30000000 || maxBlockZ > 30000000 ||
        biomeFilter < BEDROCK_ANCIENT_CITY_BIOME_ANY ||
        biomeFilter > BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED)
        return BEDROCK_INVALID_ARGUMENT;

    BedrockStructureConfig config;
    int status = getBedrockStructureConfig(release, Ancient_City, &config);
    if (status != BEDROCK_OK) return status;
    int regionBlocks = config.spacing * 16;
    int rx0 = acFloorDiv(minBlockX, regionBlocks);
    int rx1 = acFloorDiv(maxBlockX, regionBlocks);
    int rz0 = acFloorDiv(minBlockZ, regionBlocks);
    int rz1 = acFloorDiv(maxBlockZ, regionBlocks);
    uint64_t nx = (uint64_t)((int64_t)rx1 - rx0 + 1);
    uint64_t nz = (uint64_t)((int64_t)rz1 - rz0 + 1);
    if (nx && nz > UINT64_MAX / nx) return BEDROCK_INVALID_ARGUMENT;
    if (nx * nz > maxRegions) return BEDROCK_SEARCH_LIMIT;

    BedrockAncientCityClimateModel model;
    status = initBedrockAncientCityClimateModel(release, &model, worldSeed);
    if (status != BEDROCK_OK) return status;

    size_t required = 0;
    if (ancientCitySearchPass(release, worldSeed, minBlockX, minBlockZ, maxBlockX,
        maxBlockZ, rx0, rx1, rz0, rz1, biomeFilter, &model, NULL, &required,
        &status))
        return status;
    if (!output)
    {
        *count = required;
        return BEDROCK_OK;
    }
    if (capacity < required)
    {
        *count = required;
        return BEDROCK_INSUFFICIENT_CAPACITY;
    }
    size_t written = 0;
    if (ancientCitySearchPass(release, worldSeed, minBlockX, minBlockZ, maxBlockX,
        maxBlockZ, rx0, rx1, rz0, rz1, biomeFilter, &model, output, &written,
        &status))
        return status;
    *count = written;
    return BEDROCK_OK;
}
