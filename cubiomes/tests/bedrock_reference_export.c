/* Fixture exporter for the EXTERNAL, pinned cubiomes-bedrock checkout.
 * Compile with that checkout's headers and sources, never this project's.
 * Instructions and reference commit: docs/bedrock-reference.md.
 */
#include "finders.h"

#include <stdio.h>

static uint64_t mix(uint64_t hash, uint32_t value)
{
    return (hash ^ value) * UINT64_C(1099511628211);
}

int main(void)
{
    const struct { const char *name; int type; } structures[] = {
        {"Desert_Pyramid", Desert_Pyramid}, {"Jungle_Temple", Jungle_Temple},
        {"Swamp_Hut", Swamp_Hut}, {"Igloo", Igloo}, {"Village", Village},
        {"Ocean_Ruin", Ocean_Ruin}, {"Shipwreck", Shipwreck},
        {"Monument", Monument}, {"Mansion", Mansion}, {"Outpost", Outpost},
        {"Ruined_Portal", Ruined_Portal}, {"Treasure", Treasure},
        {"Ruined_Portal_N", Ruined_Portal_N}, {"Fortress", Fortress},
        {"Bastion", Bastion},
    };
    const uint64_t seeds[] = {0, 1, UINT64_MAX, UINT64_C(0x8000000000000000),
        UINT64_C(0x100000001), UINT64_C(0x1000000000001)};
    puts("/* Generated from cubiomes-bedrock 294c72ab0392dd818a91d293dbd5774d4874d64b.");
    puts(" * Reference-code fixtures; NOT observations from the game. */");
    puts("static const struct { int type; uint64_t seed, hash; } candidateFixtures[] = {");
    for (size_t t = 0; t < sizeof(structures) / sizeof(*structures); t++)
    {
        for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
        {
            uint64_t hash = UINT64_C(14695981039346656037);
            for (int z = -4; z <= 4; z++)
            {
                for (int x = -4; x <= 4; x++)
                {
                    Pos p;
                    int ok = getStructurePos(structures[t].type, MC_1_18,
                        seeds[s], x, z, &p);
                    hash = mix(hash, ok);
                    if (ok)
                    {
                        // Normalize centers/anchors to chunk origins.
                        hash = mix(hash, (uint32_t)p.x & ~UINT32_C(15));
                        hash = mix(hash, (uint32_t)p.z & ~UINT32_C(15));
                    }
                }
            }
            printf("    {%s, UINT64_C(0x%016" PRIx64 "), UINT64_C(0x%016" PRIx64 ")},\n",
                structures[t].name, seeds[s], hash);
        }
    }
    puts("};");
    uint64_t hash = UINT64_C(14695981039346656037);
    for (int z = -64; z <= 64; z++)
        for (int x = -64; x <= 64; x++)
            hash = mix(hash, isSlimeChunk(x, z));
    printf("static const uint64_t slimeFixtureHash = UINT64_C(0x%016" PRIx64 ");\n", hash);
    const int32_t coords[][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, -1},
        {INT32_MIN, INT32_MAX}, {INT32_MAX, INT32_MIN},
        {INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX}, {1234567, -7654321}};
    puts("static const struct { int32_t x, z; int slime; } slimeFixtures[] = {");
    for (size_t i = 0; i < sizeof(coords) / sizeof(*coords); i++)
        printf("    {INT64_C(%" PRId32 "), INT64_C(%" PRId32 "), %d},\n",
            coords[i][0], coords[i][1], isSlimeChunk(coords[i][0], coords[i][1]));
    puts("};");
    return 0;
}
