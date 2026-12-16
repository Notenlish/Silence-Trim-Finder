#ifndef BEDROCK_ANCIENT_CITY_H_
#define BEDROCK_ANCIENT_CITY_H_

#include "bedrock.h"
#include "bedrock_noise.h"
#include "bedrock_loot.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Optional Deep Dark filter for the area search below. The climate estimate
 * is experimental; CERTIFIED_DEEPDARK only accepts candidates where
 * certifyBedrockAncientCityDeepDarkModel proved Deep Dark. */
enum BedrockAncientCityBiomeFilter
{
    BEDROCK_ANCIENT_CITY_BIOME_ANY = 0,
    BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_ESTIMATE,
    BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
};

typedef struct BedrockAncientCityChestResult
{
    int regionX, regionZ;
    BedrockAncientCityStart start;
    int deepDark; /* 0/1 estimate, or -1 when the estimate is inconclusive */
    int climateCertified; /* nonzero only when the certificate decided */
    BedrockAncientCityChestPrediction chest;
} BedrockAncientCityChestResult;

/* Find modeled ancient-city chests in an inclusive block-coordinate rectangle.
 * A regional candidate is considered when its candidate chunk origin lies in
 * the rectangle; all modeled chests of that city are returned, including
 * chests outside the rectangle. Regions are visited in Z-then-X order and
 * chests retain getBedrockAncientCityChestsModel() order.
 *
 * maxRegions bounds the number of candidate regions touched by the rectangle.
 * biomeFilter applies the experimental candidate climate estimate:
 * ANY includes every candidate, DEEPDARK_ESTIMATE requires the estimate (or
 * certificate) to be Deep Dark, and DEEPDARK_CERTIFIED requires a proven
 * certificate. Inconclusive candidates are included only by ANY and then have
 * deepDark=-1. No cache, blending, terrain, viability, block placement or
 * world-to-chest loot seed is modeled. Output is not a game existence claim.
 *
 * Accepts MCBE_1_19_0, MCBE_1_20_0, MCBE_1_21_0, MCBE_1_21_90, MCBE_1_21_130,
 * MCBE_1_26_10, MCBE_1_26_30 or MCBE_1_26_50. Coordinates must stay
 * within +/-30,000,000 blocks. The climate estimate reuses the
 * 1.19/1.18-derived model for 1.20/1.21/1.21.90/1.21.130/1.26.10/1.26.30/1.26.50
 * and remains experimental.
 * Passing output=NULL with capacity=0 counts results. Insufficient capacity
 * sets *count and leaves output untouched. Other errors preserve output and
 * *count. The implementation uses two deterministic passes and no heap.
 */
int findBedrockAncientCityChestsModel(int release, uint64_t worldSeed,
    int minBlockX, int minBlockZ, int maxBlockX, int maxBlockZ,
    int biomeFilter, uint32_t maxRegions,
    BedrockAncientCityChestResult *output, size_t capacity, size_t *count);

#ifdef __cplusplus
}
#endif

#endif
