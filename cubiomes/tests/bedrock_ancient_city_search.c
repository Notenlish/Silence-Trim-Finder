#include "bedrock_ancient_city.h"
#include "bedrock_ancient_city_1_20_observations.h"
#include "bedrock_ancient_city_1_21_observations.h"
#include "bedrock_ancient_city_1_21_90_observations.h"
#include "bedrock_ancient_city_1_21_130_observations.h"
#include "bedrock_ancient_city_1_26_10_observations.h"
#include "bedrock_ancient_city_1_26_30_observations.h"
#include "bedrock_ancient_city_1_26_50_observations.h"
#include <stdio.h>
#include <string.h>

#define CHECK(c) do { if (!(c)) { \
    fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c); return 1; \
} } while (0)

static int containsChest(const BedrockAncientCityChestResult *results,
    size_t count, int regionX, int regionZ, int x, int y, int z, int lootType)
{
    for (size_t i = 0; i < count; i++)
    {
        const BedrockAncientCityChestResult *r = results + i;
        if (r->regionX == regionX && r->regionZ == regionZ &&
            r->chest.pos.x == x && r->chest.pos.y == y && r->chest.pos.z == z &&
            r->chest.lootType == lootType)
            return 1;
    }
    return 0;
}

static int testSearchArea(void)
{
    /* Fifth observed seed-1 city, region (9,-12), two saved unopened chests.
     * Neighboring region (10,-12) is estimated non-Deep-Dark. */
    enum {
        MIN_X = 3456, MAX_X = 4080,
        MIN_Z = -4608, MAX_Z = -4368,
    };
    BedrockAncientCityChestResult results[128];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_ANY, 2,
        results, 128, &count) == BEDROCK_OK);
    CHECK(count == 53);
    CHECK(containsChest(results, count, 9, -12, 3498, -44, -4445,
        BEDROCK_ANCIENT_CITY_CHEST));
    CHECK(containsChest(results, count, 9, -12, 3499, -47, -4394,
        BEDROCK_ANCIENT_CITY_CHEST));
    CHECK(!containsChest(results, count, 10, -12, 3498, -44, -4445,
        BEDROCK_ANCIENT_CITY_CHEST));
    int sawRegion9 = 0, sawRegion10 = 0;
    for (size_t i = 0; i < count; i++)
    {
        if (results[i].regionX == 9)
        {
            sawRegion9++;
            CHECK(results[i].regionZ == -12 &&
                results[i].start.candidate.x == 3600 &&
                results[i].start.candidate.z == -4416 &&
                results[i].start.rotation == 0 && results[i].start.center == 2 &&
                results[i].deepDark == 1 && results[i].climateCertified);
        }
        else
        {
            sawRegion10++;
            CHECK(results[i].regionX == 10 && results[i].regionZ == -12 &&
                results[i].start.candidate.x == 4016 &&
                results[i].start.candidate.z == -4544 &&
                results[i].deepDark == 0 && results[i].climateCertified);
        }
    }
    CHECK(sawRegion9 == 29 && sawRegion10 == 24);

    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_ESTIMATE,
        2, results, 128, &count) == BEDROCK_OK);
    CHECK(count == 29);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        2, results, 128, &count) == BEDROCK_OK);
    CHECK(count == 29);
    for (size_t i = 0; i < count; i++)
        CHECK(results[i].regionX == 9 && results[i].regionZ == -12 &&
            results[i].deepDark == 1 && results[i].climateCertified);

    /* Count-only and insufficient-capacity behavior must not write output. */
    size_t required = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_ANY, 2,
        NULL, 0, &required) == BEDROCK_OK);
    CHECK(required == 53);
    BedrockAncientCityChestResult sentinel;
    memset(&sentinel, 0x5a, sizeof(sentinel));
    BedrockAncientCityChestResult saved = sentinel;
    size_t capacityCount = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_ANY, 2,
        &sentinel, 1, &capacityCount) == BEDROCK_INSUFFICIENT_CAPACITY);
    CHECK(capacityCount == 53);
    CHECK(memcmp(&sentinel, &saved, sizeof(sentinel)) == 0);

    /* Budget, argument and release errors preserve count/output. */
    size_t unchanged = 123;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        NULL, 0, &unchanged) == BEDROCK_SEARCH_LIMIT);
    CHECK(unchanged == 123);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, 3, 2, NULL, 0, &unchanged)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(unchanged == 123);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_18_30, 1,
        MIN_X, MIN_Z, MAX_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_ANY, 2,
        NULL, 0, &unchanged) == BEDROCK_INVALID_ARGUMENT);
    CHECK(unchanged == 123);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        MAX_X, MIN_Z, MIN_X, MAX_Z, BEDROCK_ANCIENT_CITY_BIOME_ANY, 2,
        NULL, 0, &unchanged) == BEDROCK_INVALID_ARGUMENT);
    CHECK(unchanged == 123);
    /* A single-region rectangle includes only its candidate city. */
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_19_0, 1,
        3600, -4416, 3600, -4416, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        NULL, 0, &required) == BEDROCK_OK);
    CHECK(required == 29);
    return 0;
}

static int testVersion120(void)
{
    /* 1.20.0.1 registers the three camps in the main structures pool. Seed-1
     * region (-5,-5) has candidate origin (-1760,-1840), rotation 3, center 1
     * and 26 modeled chests, including all 15 saved records and the opened
     * silence-trim chest. */
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_20_0, 1,
        -1920, -1920, -1537, -1537, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 26);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == -5 && results[i].regionZ == -5);
        CHECK(results[i].start.candidate.x == -1760 &&
            results[i].start.candidate.z == -1840 &&
            results[i].start.rotation == 3 && results[i].start.center == 1);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    for (size_t i = 0; i < sizeof(city1_20ObservedChests)/sizeof(*city1_20ObservedChests); i++)
    {
        const int x=city1_20ObservedChests[i].x,
            y=city1_20ObservedChests[i].y, z=city1_20ObservedChests[i].z,
            type=city1_20ObservedChests[i].lootType;
        int found=0;
        for (size_t j = 0; j < count; j++)
            if (results[j].chest.pos.x == x && results[j].chest.pos.y == y &&
                results[j].chest.pos.z == z && results[j].chest.lootType == type)
                found++;
        CHECK(found == 1);
    }
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_20_0, 1,
        -1920, -1920, -1537, -1537, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_ESTIMATE,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 26);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_20_0, 1,
        -1920, -1920, -1537, -1537, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 26);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_20_0, 1, -5, -5,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 98);
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0, 1, -5, -5,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 93);
    return 0;
}

static int testVersion121(void)
{
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_21_0, 1,
        -1920, -1920, -1537, -1537, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 26);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == -5 && results[i].regionZ == -5);
        CHECK(results[i].start.candidate.x == -1760 &&
            results[i].start.candidate.z == -1840 &&
            results[i].start.rotation == 3 && results[i].start.center == 1);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    for (size_t i = 0; i < sizeof(city1_21ObservedChests)/sizeof(*city1_21ObservedChests); i++)
    {
        int found = 0;
        for (size_t j = 0; j < count; j++)
            if (results[j].chest.pos.x == city1_21ObservedChests[i].x &&
                results[j].chest.pos.y == city1_21ObservedChests[i].y &&
                results[j].chest.pos.z == city1_21ObservedChests[i].z &&
                results[j].chest.lootType == city1_21ObservedChests[i].lootType)
                found++;
        CHECK(found == 1);
    }
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_21_0, 1,
        -1920, -1920, -1537, -1537, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 26);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_21_0, 1, -5, -5,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 98);
    return 0;
}

static int testVersion12190(void)
{
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_21_90, 6754,
        10368, 2688, 10751, 3071, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 17);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == 27 && results[i].regionZ == 7);
        CHECK(results[i].start.candidate.x == 10528 &&
            results[i].start.candidate.z == 2912 &&
            results[i].start.rotation == 1 && results[i].start.center == 3);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    for (size_t i = 0; i < sizeof(city1_21_90ObservedChests)/sizeof(*city1_21_90ObservedChests); i++)
    {
        int found = 0;
        for (size_t j = 0; j < count; j++)
            if (results[j].chest.pos.x == city1_21_90ObservedChests[i].x &&
                results[j].chest.pos.y == city1_21_90ObservedChests[i].y &&
                results[j].chest.pos.z == city1_21_90ObservedChests[i].z &&
                results[j].chest.lootType == city1_21_90ObservedChests[i].lootType)
                found++;
        CHECK(found == 1);
    }
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_21_90, 6754,
        10368, 2688, 10751, 3071, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 17);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_21_90, 6754, 27, 7,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 75);
    return 0;
}

static int testVersion121130(void)
{
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_21_130, 89,
        -6144, -2688, -5761, -2305, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 22);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == -16 && results[i].regionZ == -7);
        CHECK(results[i].start.candidate.x == -6000 &&
            results[i].start.candidate.z == -2496 &&
            results[i].start.rotation == 3 && results[i].start.center == 1);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    for (size_t i = 0; i < sizeof(city1_21_130ObservedChests)/sizeof(*city1_21_130ObservedChests); i++)
    {
        int found = 0;
        for (size_t j = 0; j < count; j++)
            if (results[j].chest.pos.x == city1_21_130ObservedChests[i].x &&
                results[j].chest.pos.y == city1_21_130ObservedChests[i].y &&
                results[j].chest.pos.z == city1_21_130ObservedChests[i].z &&
                results[j].chest.lootType == city1_21_130ObservedChests[i].lootType)
                found++;
        CHECK(found == 1);
    }
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_21_130, 89,
        -6144, -2688, -5761, -2305, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 22);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_21_130, 89, -16, -7,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 106);
    return 0;
}

static int testVersion12610(void)
{
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_26_10, 45,
        -4992, -7296, -4609, -6913, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 23);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == -13 && results[i].regionZ == -19);
        CHECK(results[i].start.candidate.x == -4880 &&
            results[i].start.candidate.z == -7216 &&
            results[i].start.rotation == 2 && results[i].start.center == 2);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    for (size_t i = 0; i < sizeof(city1_26_10ObservedChests)/sizeof(*city1_26_10ObservedChests); i++)
    {
        int found = 0;
        for (size_t j = 0; j < count; j++)
            if (results[j].chest.pos.x == city1_26_10ObservedChests[i].x &&
                results[j].chest.pos.y == city1_26_10ObservedChests[i].y &&
                results[j].chest.pos.z == city1_26_10ObservedChests[i].z &&
                results[j].chest.lootType == city1_26_10ObservedChests[i].lootType)
                found++;
        CHECK(found == 1);
    }
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_26_10, 45,
        -4992, -7296, -4609, -6913, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 23);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_26_10, 45, -13, -19,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 84);
    return 0;
}

static int testVersion12630(void)
{
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_26_30, 98,
        4336, 3504, 4336, 3504, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 30);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == 11 && results[i].regionZ == 9);
        CHECK(results[i].start.candidate.x == 4336 &&
            results[i].start.candidate.z == 3504 &&
            results[i].start.rotation == 1 && results[i].start.center == 2);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    int targetFound = 0;
    for (size_t i = 0; i < count; i++)
        if (results[i].chest.pos.x == 4417 && results[i].chest.pos.y == -49 &&
            results[i].chest.pos.z == 3488 &&
            results[i].chest.lootType == BEDROCK_ANCIENT_CITY_CHEST)
            targetFound++;
    CHECK(targetFound == 1);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_26_30, 98,
        4336, 3504, 4336, 3504, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 30);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_26_30, 98, 11, 9,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 95);
    return 0;
}

static int testVersion12650(void)
{
    BedrockAncientCityChestResult results[64];
    size_t count = 0;
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_26_50, 14,
        -4992, 1536, -4609, 1919, BEDROCK_ANCIENT_CITY_BIOME_ANY, 1,
        results, 64, &count) == BEDROCK_OK);
    CHECK(count == 30);
    for (size_t i = 0; i < count; i++)
    {
        CHECK(results[i].regionX == -13 && results[i].regionZ == 4);
        CHECK(results[i].start.candidate.x == -4880 &&
            results[i].start.candidate.z == 1696 &&
            results[i].start.rotation == 2 && results[i].start.center == 3);
        CHECK(results[i].deepDark == 1 && results[i].climateCertified);
    }
    int targetFound = 0;
    for (size_t i = 0; i < count; i++)
        if (results[i].chest.pos.x == -4852 && results[i].chest.pos.y == -47 &&
            results[i].chest.pos.z == 1660 &&
            results[i].chest.lootType == BEDROCK_ANCIENT_CITY_CHEST &&
            results[i].chest.earlierCityChests == 1)
            targetFound++;
    CHECK(targetFound == 1);
    CHECK(findBedrockAncientCityChestsModel(MCBE_1_26_50, 14,
        -4992, 1536, -4609, 1919, BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED,
        1, NULL, 0, &count) == BEDROCK_OK);
    CHECK(count == 30);

    BedrockAncientCityPiece pieces[512];
    size_t pieceCount = 0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_26_50, 14, -13, 4,
        pieces, 512, &pieceCount) == BEDROCK_OK);
    CHECK(pieceCount == 93);
    return 0;
}

int main(void)
{
    CHECK(testSearchArea() == 0);
    CHECK(testVersion120() == 0);
    CHECK(testVersion121() == 0);
    CHECK(testVersion12190() == 0);
    CHECK(testVersion121130() == 0);
    CHECK(testVersion12610() == 0);
    CHECK(testVersion12630() == 0);
    CHECK(testVersion12650() == 0);
    puts("Bedrock ancient-city area search checks passed.");
    return 0;
}
