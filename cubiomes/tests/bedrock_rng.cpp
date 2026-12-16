#include "bedrock_rng.h"
#include "bedrock.h"

#include <climits>
#include <cmath>
#include <cstdio>
#include <random>

#define CHECK(condition) do { \
    if (!(condition)) { \
        std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static int testStandardStreams()
{
    const uint32_t seeds[] = {0, 1, 5489, 5490, UINT32_C(0x80000000), UINT32_MAX};
    for (uint32_t seed : seeds)
    {
        BedrockRandom rng;
        bedrockSetSeed(&rng, seed);
        std::mt19937 standard(seed);
        for (int i = 0; i < 10000; i++)
            CHECK(bedrockNextUInt(&rng) == standard());
    }
    // Published rbedrock example, independent of this implementation.
    const uint32_t published[] = {2248850472u, 2838390091u, 333212849u,
        1904364082u, 893966104u, 3694621526u, 971023934u, 3050836922u,
        1272704213u, 4283041477u};
    BedrockRandom rng;
    bedrockSetSeed(&rng, 5490);
    for (uint32_t expected : published)
        CHECK(bedrockNextUInt(&rng) == expected);
    return 0;
}

static int testConversions()
{
    const int32_t bounds[] = {1, 2, 3, 10, 16, 24, 26, 60, INT32_MAX};
    for (int32_t bound : bounds)
    {
        BedrockRandom rng;
        bedrockSetSeed(&rng, 0);
        std::mt19937 standard(0);
        for (int i = 0; i < 2000; i++)
            CHECK(bedrockNextInt(&rng, bound)
                == static_cast<int32_t>(standard() % static_cast<uint32_t>(bound)));
        // Every bounded call consumes exactly one word, including bound == 1.
        CHECK(bedrockNextUInt(&rng) == standard());
    }
    BedrockRandom rng;
    bedrockSetSeed(&rng, UINT32_MAX);
    std::mt19937 standard(UINT32_MAX);
    for (int i = 0; i < 2000; i++)
    {
        CHECK(bedrockNextInt31(&rng) == static_cast<int32_t>(standard() >> 1));
        CHECK(bedrockNextDouble(&rng) == std::ldexp(static_cast<double>(standard()), -32));
        CHECK(bedrockNextFloat(&rng)
            == static_cast<float>(std::ldexp(static_cast<double>(standard()), -32)));
    }
    return 0;
}

static int testSkipAndIndependentStates()
{
    const uint64_t skips[] = {0, 1, 226, 227, 623, 624, 625, 1248, 10000};
    for (uint64_t skip : skips)
    {
        BedrockRandom rng;
        bedrockSetSeed(&rng, 1234);
        std::mt19937 standard(1234);
        // Start with both a fresh stream and a partially consumed state.
        for (int offset = 0; offset < 2; offset++)
        {
            bedrockSkip(&rng, skip);
            standard.discard(skip);
            for (int i = 0; i < 1000; i++)
                CHECK(bedrockNextUInt(&rng) == standard());
        }
    }
    BedrockRandom a, b;
    bedrockSetSeed(&a, 1);
    bedrockSetSeed(&b, 2);
    std::mt19937 standardA(1), standardB(2);
    for (int i = 0; i < 2000; i++)
    {
        CHECK(bedrockNextUInt(&a) == standardA());
        CHECK(bedrockNextUInt(&b) == standardB());
    }
    BedrockRandom saved = a;
    for (int i = 0; i < 1000; i++)
        CHECK(bedrockNextUInt(&a) == bedrockNextUInt(&saved));
    bedrockSetSeed(&a, 1);
    CHECK(bedrockNextUInt(&a) == UINT32_C(1791095845));
    return 0;
}

static int testPopulationSeed()
{
    const uint64_t seeds[]={0,1,UINT64_C(4294967297),UINT32_MAX,
        UINT64_C(0x80000000),UINT64_C(0x8000000000000000),UINT64_MAX,
        UINT64_C(0x123456789abcdef0)};
    const int32_t coordinates[]={INT32_MIN,-158,-46,-12,-1,0,1,24,89,INT32_MAX};
    for(uint64_t seed:seeds) for(int32_t x:coordinates) for(int32_t z:coordinates)
    {
        std::mt19937 mt(static_cast<uint32_t>(seed));
        uint64_t a=((mt()>>1)/2)*2+1;
        uint64_t b=((mt()>>1)/2)*2+1;
        uint32_t expected=static_cast<uint32_t>(static_cast<uint32_t>(x)*a
            +static_cast<uint32_t>(z)*b)^static_cast<uint32_t>(seed);
        uint32_t actual=0,paired=0;
        CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,seed,x,z,&actual)==BEDROCK_OK);
        CHECK(actual==expected);
        CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,
            seed^UINT64_C(0xffffffff00000000),x,z,&paired)==BEDROCK_OK);
        CHECK(actual==paired);
    }
    uint32_t out=UINT32_MAX;
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_UNDEF,1,0,0,&out)==BEDROCK_INVALID_ARGUMENT);
    CHECK(out==UINT32_MAX);
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,1,0,0,nullptr)==BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,1,-12,-9,&out)==BEDROCK_OK);
    CHECK(out==UINT32_C(45253374));
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,
        UINT64_C(4294967297),-46,24,&out)==BEDROCK_OK);
    CHECK(out==UINT32_C(1609374607));
    CHECK(getBedrockStructurePopulationSeedModel(MCBE_1_18_30,1,-158,89,&out)==BEDROCK_OK);
    CHECK(out==UINT32_C(1846776050));
    return 0;
}

int main()
{
    CHECK(testStandardStreams() == 0);
    CHECK(testConversions() == 0);
    CHECK(testSkipAndIndependentStates() == 0);
    CHECK(testPopulationSeed() == 0);
    std::puts("Bedrock RNG checks passed.");
    return 0;
}
