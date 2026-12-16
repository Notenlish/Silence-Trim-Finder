#ifndef BEDROCK_RNG_H_
#define BEDROCK_RNG_H_

#include <stdint.h>

/* Explicit-state MT19937 for Bedrock's legacy random streams. Always seed
 * before drawing. Copying this structure saves a stream; no global state is
 * used. Worldgen subsystems must choose their own RNG, not all use this one.
 */
typedef struct BedrockRandom
{
    uint32_t state[624];
    uint32_t index;
} BedrockRandom;

#ifdef __cplusplus
extern "C" {
#endif

void bedrockSetSeed(BedrockRandom *rng, uint32_t seed);
uint32_t bedrockNextUInt(BedrockRandom *rng);
int32_t bedrockNextInt31(BedrockRandom *rng);
/* bound must be positive. Uses unsigned modulo, including power-of-two bounds. */
int32_t bedrockNextInt(BedrockRandom *rng, int32_t bound);
/* One raw output per call. Float rounding can produce 1.0f. */
float bedrockNextFloat(BedrockRandom *rng);
double bedrockNextDouble(BedrockRandom *rng);
/* Linear in the number of MT state blocks skipped, not a logarithmic jump. */
void bedrockSkip(BedrockRandom *rng, uint64_t count);

/* Region mixing truncates to 32 bits; the world seed itself remains 64-bit. */
uint32_t bedrockRegionSeed(uint64_t worldSeed, int32_t regionX, int32_t regionZ,
    int32_t salt);

#ifdef __cplusplus
}
#endif

#endif
