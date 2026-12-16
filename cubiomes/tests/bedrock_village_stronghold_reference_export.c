/* Compile against external reference 294c72ab0392dd818a91d293dbd5774d4874d64b.
 * First THREE reference results only. Return-counter semantics are ambiguous;
 * the unbounded reference helper can be called beyond the intended sequence.
 * These are reference models, NOT Bedrock client observations. */
#include "finders.h"
#include <stdio.h>

static void emit(uint64_t seed)
{
    Generator g;
    setupGenerator(&g, MC_1_18, 0);
    applySeed(&g, DIM_OVERWORLD, seed);
    setSeed(seed);
    nextFloat();
    int distance = 40 + nextInt(16);
    StrongholdIter iterator = {0};
    printf("{UINT64_C(0x%016" PRIx64 "),{", seed);
    for (int i = 0; i < 3; i++)
    {
        nextVillageStronghold(&iterator, &g);
        int attempts = ((int)iterator.dist - distance - 4 * iterator.index) / 4;
        printf("{%d,%d,%d}%s", iterator.pos.x-4, iterator.pos.z-4,
            attempts, i == 2 ? "" : ",");
    }
    puts("}},");
}

int main(void)
{
    const uint64_t extra[] = {262,UINT64_MAX,UINT64_C(0x8000000000000000),
        UINT64_C(0x7fffffffffffffff),UINT64_C(0x100000001),UINT64_C(0x1000000000001),
        UINT64_C(0x123456789abcdef0),UINT64_C(0xfedcba9876543210)};
    puts("/* Pinned reference model. NOT game observations. */");
    puts("static const struct { uint64_t seed; struct { int x,z; uint32_t attempts; } results[3]; } villageStrongholdFixtures[] = {");
    for (uint64_t seed = 0; seed < 128; seed++) emit(seed);
    for (size_t i = 0; i < sizeof(extra)/sizeof(*extra); i++) emit(extra[i]);
    puts("};");
    return 0;
}
