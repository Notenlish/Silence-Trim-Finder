#include "generator.h"

#include <stdio.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static int testRejectedVersions(void)
{
    static const struct {
        WorldgenVersion version;
        int expected;
    } cases[] = {
        {{MC_EDITION_BEDROCK, MCBE_1_18_30}, GENERATOR_UNSUPPORTED},
        {{MC_EDITION_BEDROCK, MC_1_18_2}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_JAVA, MCBE_1_18_30}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_JAVA, MC_UNDEF}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_JAVA, -1}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_JAVA, MC_NEWEST + 1}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_BEDROCK, MCBE_UNDEF}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_BEDROCK, 11831}, GENERATOR_INVALID_ARGUMENT},
        {{MC_EDITION_UNDEF, MC_1_18_2}, GENERATOR_INVALID_ARGUMENT},
        {{-1, MC_1_18_2}, GENERATOR_INVALID_ARGUMENT},
        {{12345, MC_1_18_2}, GENERATOR_INVALID_ARGUMENT},
    };
    Generator g;
    unsigned char before[sizeof(g)];
    memset(&g, 0, sizeof(g));
    setupGenerator(&g, MC_1_18_2, 0);
    applySeed(&g, DIM_OVERWORLD, 262);
    CHECK(getBiomeAt(&g, 1, 0, 63, 0) == mushroom_fields);
    memcpy(before, &g, sizeof(g));

    for (size_t i = 0; i < sizeof(cases) / sizeof(*cases); i++)
    {
        CHECK(setupGeneratorForVersion(&g, cases[i].version, 0)
            == cases[i].expected);
        CHECK(memcmp(before, &g, sizeof(g)) == 0);
    }
    // A rejected selection must leave the previous world usable.
    CHECK(getBiomeAt(&g, 1, 0, 63, 0) == mushroom_fields);
    CHECK(setupGeneratorForVersion(NULL,
        (WorldgenVersion){MC_EDITION_JAVA, MC_1_18_2}, 0)
        == GENERATOR_INVALID_ARGUMENT);
    CHECK(setupGeneratorForVersion(NULL,
        (WorldgenVersion){MC_EDITION_BEDROCK, MCBE_1_18_30}, 0)
        == GENERATOR_INVALID_ARGUMENT);
    return 0;
}

static int compareJavaWorld(int mc, uint32_t flags, int dim, uint64_t seed)
{
    Generator legacy, checked;
    setupGenerator(&legacy, mc, flags);
    CHECK(setupGeneratorForVersion(&checked,
        (WorldgenVersion){MC_EDITION_JAVA, mc}, flags) == GENERATOR_OK);
    applySeed(&legacy, dim, seed);
    applySeed(&checked, dim, seed);
    CHECK(checked.mc == mc && checked.flags == flags);
    CHECK(checked.dim == dim && checked.seed == seed);

    // Cross zero and quart boundaries, comparing volume and point APIs.
    for (int scale = 1; scale <= 4; scale += 3)
    {
        Range r = {scale, -3, -2, 7, 5, 15, 2};
        int *a = allocCache(&legacy, r);
        int *b = allocCache(&checked, r);
        CHECK(a && b);
        CHECK(genBiomes(&legacy, a, r) == 0);
        CHECK(genBiomes(&checked, b, r) == 0);
        CHECK(memcmp(a, b, 7 * 5 * 2 * sizeof(*a)) == 0);
        free(a);
        free(b);
        CHECK(getBiomeAt(&legacy, scale, -17, 16, 31)
            == getBiomeAt(&checked, scale, -17, 16, 31));
    }
    return 0;
}

int main(void)
{
    static const uint64_t seeds[] = {
        0, 262, UINT64_MAX, UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),
    };
    CHECK(testRejectedVersions() == 0);
    for (int mc = MC_B1_7; mc <= MC_NEWEST; mc++)
    {
        for (size_t i = 0; i < sizeof(seeds) / sizeof(*seeds); i++)
        {
            CHECK(compareJavaWorld(mc, 0, DIM_OVERWORLD, seeds[i]) == 0);
            if (mc >= MC_1_18)
            {
                CHECK(compareJavaWorld(mc, LARGE_BIOMES,
                    DIM_OVERWORLD, seeds[i]) == 0);
                CHECK(compareJavaWorld(mc, 0, DIM_NETHER, seeds[i]) == 0);
                CHECK(compareJavaWorld(mc, 0, DIM_END, seeds[i]) == 0);
            }
        }
    }
    puts("Edition/version API checks passed.");
    return 0;
}
