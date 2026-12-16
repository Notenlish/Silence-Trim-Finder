#include "bedrock.h"

#include <stdio.h>
#include <string.h>

#include "bedrock_nether_fixtures.h"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint64_t mix(uint64_t hash, uint32_t word)
{
    return (hash ^ word) * UINT64_C(1099511628211);
}

static uint64_t mixDouble(uint64_t hash, double value)
{
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return mix(mix(hash, (uint32_t)bits), (uint32_t)(bits >> 32));
}

static int isNetherBiome(int biome)
{
    return biome == nether_wastes || (biome >= soul_sand_valley && biome <= basalt_deltas);
}

static int testInitialization(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    for (size_t f = 0; f < sizeof(netherInitFixtures) / sizeof(*netherInitFixtures); f++)
    {
        CHECK(applyBedrockSeed(&g, DIM_NETHER, netherInitFixtures[f].seed) == BEDROCK_OK);
        CHECK(g.seed == netherInitFixtures[f].seed && g.dimension == DIM_NETHER);
        const NetherNoise *n = &g.netherNoise;
        CHECK(n->temperature.octA.octaves == n->oct);
        CHECK(n->temperature.octB.octaves == n->oct + 2);
        CHECK(n->humidity.octA.octaves == n->oct + 4);
        CHECK(n->humidity.octB.octaves == n->oct + 6);
        CHECK(n->temperature.octA.octcnt == 2 && n->temperature.octB.octcnt == 2);
        CHECK(n->humidity.octA.octcnt == 2 && n->humidity.octB.octcnt == 2);
        uint64_t hash = UINT64_C(14695981039346656037);
        hash = mixDouble(hash, n->temperature.amplitude);
        hash = mixDouble(hash, n->humidity.amplitude);
        for (int i = 0; i < 8; i++)
        {
            const PerlinNoise *p = n->oct + i;
            hash = mixDouble(hash, p->a);
            hash = mixDouble(hash, p->b);
            hash = mixDouble(hash, p->c);
            hash = mixDouble(hash, p->amplitude);
            hash = mixDouble(hash, p->lacunarity);
            hash = mixDouble(hash, p->d2);
            hash = mixDouble(hash, p->t2);
            hash = mix(hash, p->h2);
            for (int j = 0; j < 257; j++)
                hash = mix(hash, p->d[j]);
        }
        CHECK(hash == netherInitFixtures[f].hash);
    }
    return 0;
}

static int testReferenceBiomes(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    int referenceBatchDifferences = 0;
    for (size_t f = 0; f < sizeof(netherBiomeFixtures) / sizeof(*netherBiomeFixtures); f++)
    {
        CHECK(applyBedrockSeed(&g, DIM_NETHER, netherBiomeFixtures[f].seed) == BEDROCK_OK);
        Range r = netherBiomeFixtures[f].range;
        size_t count = (size_t)r.sx * r.sz * r.sy;
        int *guard = malloc((count + 2) * sizeof(*guard));
        CHECK(guard);
        guard[0] = guard[count + 1] = -12345;
        int *cells = guard + 1;
        CHECK(genBedrockBiomes(&g, cells, count, r) == BEDROCK_OK);
        CHECK(guard[0] == -12345 && guard[count + 1] == -12345);
        uint64_t hash = UINT64_C(14695981039346656037);
        for (size_t i = 0; i < count; i++)
        {
            CHECK(isNetherBiome(cells[i]));
            hash = mix(hash, cells[i]);
        }
        if (hash != netherBiomeFixtures[f].hash)
        {
            fprintf(stderr, "Nether fixture %zu seed=%" PRIu64
                " scale=%d got=%016" PRIx64 " expected=%016" PRIx64 "\n",
                f, g.seed, r.scale, hash, netherBiomeFixtures[f].hash);
            free(guard);
            return 1;
        }
        for (size_t j = 0; j < 11; j++)
        {
            size_t i = (count - 1) * j / 10;
            int x = r.x + (int)(i % r.sx);
            int z = r.z + (int)(i / r.sx % r.sz);
            int y = r.y + (int)(i / ((size_t)r.sx * r.sz));
            int id;
            CHECK(getBedrockBiomeAt(&g, r.scale, x, y, z, &id) == BEDROCK_OK);
            CHECK(id == cells[i]);
        }
        referenceBatchDifferences += netherBiomeFixtures[f].batchDifferences;
        free(guard);
    }
    // Preserve evidence for using individual reference samples as the oracle,
    // rather than accidentally switching goldens to its inconsistent batch fill.
    CHECK(referenceBatchDifferences == 2921);
    return 0;
}

static int testReferenceViability(void)
{
    BedrockGenerator g;
    CHECK(setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK);
    int basaltRejections = 0, losingSelections = 0, fortressPasses = 0;
    for (size_t f = 0; f < sizeof(netherViabilityFixtures) / sizeof(*netherViabilityFixtures); f++)
    {
        int type = netherViabilityFixtures[f].type;
        CHECK(applyBedrockSeed(&g, DIM_NETHER, netherViabilityFixtures[f].seed) == BEDROCK_OK);
        unsigned char before[sizeof(g)];
        memcpy(before, &g, sizeof(g));
        uint64_t hash = UINT64_C(14695981039346656037);
        int possible = 0;
        for (int z = -4; z <= 4; z++)
            for (int x = -4; x <= 4; x++)
            {
                Pos p;
                int selected = getBedrockStructureCandidate(g.release, type, g.seed, x, z, &p);
                CHECK(selected == BEDROCK_OK || selected == BEDROCK_NO_CANDIDATE);
                if (selected == BEDROCK_NO_CANDIDATE)
                {
                    int other = type == Fortress ? Bastion : Fortress;
                    CHECK(getBedrockStructureCandidate(g.release, other, g.seed, x, z, &p) == BEDROCK_OK);
                }
                BedrockStructureViability r, centered;
                CHECK(checkBedrockStructureViability(&g, type, p.x, p.z, &r) == BEDROCK_OK);
                CHECK(checkBedrockStructureViability(&g, type, p.x + 8, p.z + 8, &centered) == BEDROCK_OK);
                CHECK(r.state == centered.state && r.biome == centered.biome);
                CHECK(r.failed == centered.failed && r.checked == centered.checked);
                CHECK(r.pending == BEDROCK_CHECK_TERRAIN && r.approximate == 0);
                CHECK(!(r.failed & ~r.checked));
                if (selected == BEDROCK_NO_CANDIDATE)
                {
                    CHECK(r.failed == BEDROCK_CHECK_CANDIDATE && r.biome == none);
                    losingSelections++;
                }
                if (r.failed & BEDROCK_CHECK_BIOME)
                {
                    CHECK(type == Bastion && r.biome == basalt_deltas);
                    basaltRejections++;
                    BedrockStructureViability fortress;
                    CHECK(checkBedrockStructureViability(&g, Fortress, p.x, p.z, &fortress) == BEDROCK_OK);
                    CHECK(fortress.failed == BEDROCK_CHECK_CANDIDATE);
                }
                int ok = r.state == BEDROCK_VIABILITY_POSSIBLE;
                if (type == Fortress && ok)
                    fortressPasses++;
                hash = mix(mix(hash, ok), (uint32_t)r.biome);
                possible += ok;
            }
        CHECK(hash == netherViabilityFixtures[f].hash);
        CHECK(possible == netherViabilityFixtures[f].possible);
        CHECK(memcmp(before, &g, sizeof(g)) == 0);
    }
    CHECK(basaltRejections > 0 && losingSelections > 0 && fortressPasses > 0);
    return 0;
}

static int testDimensionsAndSeedBits(void)
{
    BedrockGenerator a, b;
    CHECK(setupBedrockGenerator(&a, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(setupBedrockGenerator(&b, MCBE_1_18_30, 0) == BEDROCK_OK);
    CHECK(applyBedrockSeed(&a, DIM_NETHER, 1) == BEDROCK_OK);
    CHECK(applyBedrockSeed(&b, DIM_NETHER, UINT64_C(4294967297)) == BEDROCK_OK);
    int blockDifferences = 0;
    for (int z = -1024; z <= 1024; z += 16)
        for (int x = -1024; x <= 1024; x += 16)
        {
            int qa, qb, qy, ba, bb;
            CHECK(getBedrockBiomeAt(&a, 4, x, 0, z, &qa) == BEDROCK_OK);
            CHECK(getBedrockBiomeAt(&b, 4, x, 0, z, &qb) == BEDROCK_OK);
            CHECK(getBedrockBiomeAt(&a, 4, x, 31, z, &qy) == BEDROCK_OK);
            CHECK(qa == qb && qa == qy);
            CHECK(getBedrockBiomeAt(&a, 1, x, 63, z, &ba) == BEDROCK_OK);
            CHECK(getBedrockBiomeAt(&b, 1, x, 63, z, &bb) == BEDROCK_OK);
            blockDifferences += ba != bb;
        }
    CHECK(blockDifferences > 0);
    unsigned char before[sizeof(a)];
    memcpy(before, &a, sizeof(a));
    CHECK(applyBedrockSeed(&a, DIM_UNDEF, 0) == BEDROCK_INVALID_ARGUMENT);
    BedrockStructureViability result;
    memset(&result, 0xa5, sizeof(result));
    unsigned char saved[sizeof(result)];
    memcpy(saved, &result, sizeof(result));
    CHECK(checkBedrockStructureViability(&a, Village, 0, 0, &result) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(saved, &result, sizeof(result)) == 0);
    float height = 12345;
    BedrockTerrainEstimate terrain;
    CHECK(estimateBedrockSurfaceHeight(&a, 0, 0, &height) == BEDROCK_UNSUPPORTED);
    CHECK(height == 12345);
    CHECK(estimateBedrockStructureTerrain(&a, Desert_Pyramid, 0, 0, &terrain) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(before, &a, sizeof(a)) == 0);
    int nether;
    CHECK(getBedrockBiomeAt(&a, 1, 0, 63, 0, &nether) == BEDROCK_OK);
    CHECK(applyBedrockSeed(&a, DIM_OVERWORLD, 262) == BEDROCK_OK);
    int overworld;
    CHECK(getBedrockBiomeAt(&a, 1, 0, 63, 0, &overworld) == BEDROCK_OK);
    CHECK(overworld == mushroom_fields);
    CHECK(applyBedrockSeed(&a, DIM_NETHER, 1) == BEDROCK_OK);
    CHECK(getBedrockBiomeAt(&a, 1, 0, 63, 0, &overworld) == BEDROCK_OK);
    CHECK(overworld == nether);
    Range r = {4, 0, 0, 1, 1, 0, -1};
    CHECK(genBedrockBiomes(&a, &overworld, 1, r) == BEDROCK_OK);
    int expected;
    CHECK(getBedrockBiomeAt(&a, 4, 0, 0, 0, &expected) == BEDROCK_OK);
    CHECK(overworld == expected);
    return 0;
}

int main(void)
{
    CHECK(testInitialization() == 0);
    CHECK(testReferenceBiomes() == 0);
    CHECK(testReferenceViability() == 0);
    CHECK(testDimensionsAndSeedBits() == 0);
    puts("Bedrock Nether biomes and selected-candidate viability match reference point queries.");
    return 0;
}
