/* MT19937 algorithm by Makoto Matsumoto and Takuji Nishimura.
 * Explicit-state implementation of the 2002 single-word initialization and
 * Bedrock draw conversions. See docs/bedrock-reference.md for provenance.
 */
#include "bedrock_rng.h"

#include <assert.h>

void bedrockSetSeed(BedrockRandom *rng, uint32_t seed)
{
    rng->state[0] = seed;
    for (uint32_t i = 1; i < 624; i++)
    {
        uint32_t prev = rng->state[i - 1];
        rng->state[i] = UINT32_C(1812433253) * (prev ^ (prev >> 30)) + i;
    }
    rng->index = 624;
}

static void bedrockTwist(BedrockRandom *rng)
{
    for (uint32_t i = 0; i < 624; i++)
    {
        uint32_t next = i + 1 == 624 ? 0 : i + 1;
        uint32_t source = i + 397;
        if (source >= 624)
            source -= 624;
        uint32_t y = (rng->state[i] & UINT32_C(0x80000000))
            | (rng->state[next] & UINT32_C(0x7fffffff));
        rng->state[i] = rng->state[source] ^ (y >> 1)
            ^ ((y & 1) ? UINT32_C(0x9908b0df) : 0);
    }
    rng->index = 0;
}

uint32_t bedrockNextUInt(BedrockRandom *rng)
{
    if (rng->index == 624)
        bedrockTwist(rng);
    uint32_t y = rng->state[rng->index++];
    y ^= y >> 11;
    y ^= (y << 7) & UINT32_C(0x9d2c5680);
    y ^= (y << 15) & UINT32_C(0xefc60000);
    return y ^ (y >> 18);
}

int32_t bedrockNextInt31(BedrockRandom *rng)
{
    return (int32_t)(bedrockNextUInt(rng) >> 1);
}

int32_t bedrockNextInt(BedrockRandom *rng, int32_t bound)
{
    assert(bound > 0);
    return (int32_t)(bedrockNextUInt(rng) % (uint32_t)bound);
}

double bedrockNextDouble(BedrockRandom *rng)
{
    return bedrockNextUInt(rng) * (1.0 / 4294967296.0);
}

float bedrockNextFloat(BedrockRandom *rng)
{
    return (float)bedrockNextDouble(rng);
}

void bedrockSkip(BedrockRandom *rng, uint64_t count)
{
    while (count)
    {
        if (rng->index == 624)
            bedrockTwist(rng);
        uint32_t available = 624 - rng->index;
        uint32_t step = count < available ? (uint32_t)count : available;
        rng->index += step;
        count -= step;
    }
}

uint32_t bedrockRegionSeed(uint64_t worldSeed, int32_t regionX, int32_t regionZ,
    int32_t salt)
{
    return (uint32_t)worldSeed
        + (uint32_t)regionX * (uint32_t)UINT64_C(341873128712)
        + (uint32_t)regionZ * (uint32_t)UINT64_C(132897987541)
        + (uint32_t)salt;
}
