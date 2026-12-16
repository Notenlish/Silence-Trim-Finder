/* Compile against the EXTERNAL pinned cubiomes-bedrock checkout, not here.
 * These are reference policy results, not game generation guarantees.
 */
#include "finders.h"

#include <stdio.h>

static uint64_t mix(uint64_t hash, uint32_t word)
{
    return (hash ^ word) * UINT64_C(1099511628211);
}

int main(void)
{
    const struct { const char *name; int type; } types[] = {
        {"Desert_Pyramid", Desert_Pyramid}, {"Jungle_Temple", Jungle_Temple},
        {"Swamp_Hut", Swamp_Hut}, {"Igloo", Igloo}, {"Village", Village},
        {"Ocean_Ruin", Ocean_Ruin}, {"Shipwreck", Shipwreck},
        {"Monument", Monument}, {"Mansion", Mansion}, {"Outpost", Outpost},
        {"Ruined_Portal", Ruined_Portal}, {"Treasure", Treasure},
        {"Ruined_Portal_N", Ruined_Portal_N}, {"Fortress", Fortress}, {"Bastion", Bastion},
    };
    const uint64_t seeds[] = {0, 1, 262, UINT64_MAX,
        UINT64_C(0x8000000000000000), UINT64_C(0x7fffffffffffffff),
        UINT64_C(0x100000001), UINT64_C(0x1000000000001)};
    puts("/* Policy fixtures from cubiomes-bedrock");
    puts(" * 294c72ab0392dd818a91d293dbd5774d4874d64b, MC_1_18. NOT game observations. */");
    puts("static const struct { int type; uint64_t hash; } biomePolicyFixtures[] = {");
    for (size_t t = 0; t < sizeof(types) / sizeof(*types); t++)
    {
        StructureConfig c;
        if (!getStructureConfig(types[t].type, MC_1_18, &c))
            return 1;
        uint64_t hash = UINT64_C(14695981039346656037);
        for (int id = 0; id < 256; id++)
        {
            int nether = id == nether_wastes || (id >= soul_sand_valley && id <= basalt_deltas);
            int valid = biomeExists(MC_1_18, id)
                && (c.dim == DIM_NETHER ? nether : isOverworld(MC_1_18, id));
            int allowed = valid && isViableFeatureBiome(MC_1_18, types[t].type, id);
            hash = mix(hash, allowed);
        }
        printf("    {%s, UINT64_C(0x%016" PRIx64 ")},\n", types[t].name, hash);
    }
    puts("};");
    puts("static const struct { int type; uint64_t seed, hash; int possible; } viabilityFixtures[] = {");
    for (size_t t = 0; t < sizeof(types) / sizeof(*types); t++)
    {
        // Mansion needs terrain-dependent sampling; Nether needs its own biome backend.
        if (types[t].type == Mansion || types[t].type == Ruined_Portal_N
            || types[t].type == Fortress || types[t].type == Bastion)
            continue;
        for (size_t s = 0; s < sizeof(seeds) / sizeof(*seeds); s++)
        {
            Generator g;
            setupGenerator(&g, MC_1_18, 0);
            applySeed(&g, DIM_OVERWORLD, seeds[s]);
            uint64_t hash = UINT64_C(14695981039346656037);
            int possible = 0;
            for (int z = -4; z <= 4; z++)
            {
                for (int x = -4; x <= 4; x++)
                {
                    Pos p;
                    if (!getStructurePos(types[t].type, MC_1_18, seeds[s], x, z, &p))
                        return 1;
                    int ok = isViableStructurePos(types[t].type, &g, p.x, p.z, 0) != 0;
                    hash = mix(hash, ok);
                    possible += ok;
                }
            }
            printf("    {%s, UINT64_C(0x%016" PRIx64 "), UINT64_C(0x%016" PRIx64 "), %d},\n",
                types[t].name, seeds[s], hash, possible);
        }
    }
    puts("};");
    return 0;
}
