#include "bedrock_mineshaft.h"

#include <limits.h>

int getBedrockMineshaftStartModel(int release, uint64_t worldSeed,
    int chunkX, int chunkZ, BedrockRandom *rng, BedrockMineshaftStart *start)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) || !rng || !start ||
        chunkX < -1000000 || chunkX > 1000000 ||
        chunkZ < -1000000 || chunkZ > 1000000)
        return BEDROCK_INVALID_ARGUMENT;

    BedrockRandom state;
    BedrockMineshaftStart out;
    bedrockSetSeed(&state, (uint32_t)worldSeed);
    uint32_t a = (uint32_t)bedrockNextInt31(&state);
    uint32_t b = (uint32_t)bedrockNextInt31(&state);
    out.seed = ((uint32_t)chunkX * a) ^ ((uint32_t)chunkZ * b) ^ (uint32_t)worldSeed;
    bedrockSetSeed(&state, out.seed);
    (void)bedrockNextInt31(&state);
    float chance = bedrockNextFloat(&state);
    int distanceRoll = bedrockNextInt(&state, 80);
    int x = chunkX < 0 ? -chunkX : chunkX;
    int z = chunkZ < 0 ? -chunkZ : chunkZ;
    out.eligible = chance < 0.004f && distanceRoll < (x > z ? x : z);
    *rng = state;
    *start = out;
    return BEDROCK_OK;
}

int getBedrockMineshaftHeightRejectionModel(int release, int probeY,
    int buildMinY, int buildMaxY, int hasChunk, int16_t columnHeight,
    int *rejected)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) ||
        !rejected || buildMinY < INT16_MIN ||
        buildMaxY > INT16_MAX || buildMinY >= buildMaxY ||
        (hasChunk != 0 && hasChunk != 1))
        return BEDROCK_INVALID_ARGUMENT;
    int out;
    if (probeY >= buildMaxY)
        out = 1;
    else if (probeY < buildMinY)
        out = 0;
    else if (!hasChunk)
        out = 1;
    else
    {
        /* Native sub bx / signed cmp word, without implementation-defined
         * narrowing to a signed integer for large custom build intervals. */
        int relative = probeY - buildMinY;
        if (relative > INT16_MAX) relative -= 65536;
        out = relative >= columnHeight;
    }
    *rejected = out;
    return BEDROCK_OK;
}

int rollBedrockMineshaftHeightModel(int release, int minY, int maxY,
    int buildMinY, int seaLevel, BedrockRandom *rng,
    BedrockMineshaftHeight *height)
{
    if (release != MCBE_1_18_30 || !rng || !height || rng->index > 624 ||
        minY > maxY || buildMinY < INT16_MIN || buildMinY > INT16_MAX - 5 ||
        seaLevel < INT16_MIN || seaLevel > INT16_MAX || seaLevel <= buildMinY)
        return BEDROCK_INVALID_ARGUMENT;

    int64_t top = (int64_t)maxY - minY + 1 + buildMinY + 5;
    int64_t limit = (int64_t)seaLevel - 10;
    int64_t available = limit > top ? limit - top : 0;
    /* Validate the entire possible result range before touching RNG/output. */
    int64_t highest = available ? limit - 1 : top;
    int64_t offset = top - maxY, maxOffset = highest - maxY;
    if (top < INT_MIN || highest > INT_MAX || offset < INT_MIN ||
        maxOffset > INT_MAX || (int64_t)minY + offset < INT_MIN ||
        (int64_t)minY + maxOffset > INT_MAX)
        return BEDROCK_INVALID_ARGUMENT;

    BedrockRandom state = *rng;
    BedrockMineshaftHeight out;
    out.draws = available != 0;
    if (available)
        top += bedrockNextUInt(&state) % (uint32_t)available;
    out.offsetY = (int)(top - maxY);
    out.minY = (int)((int64_t)minY + out.offsetY);
    out.maxY = (int)top;
    *rng = state;
    *height = out;
    return BEDROCK_OK;
}

int rollBedrockMineshaftSupportRngModel(int release, int roofPresent,
    BedrockRandom *rng, BedrockMineshaftSupport *support)
{
    if (release != MCBE_1_18_30 || !rng || !support || rng->index > 624 ||
        (roofPresent != 0 && roofPresent != 1))
        return BEDROCK_INVALID_ARGUMENT;

    BedrockRandom state = *rng;
    BedrockMineshaftSupport out = {0, 0, 0, 0, 0};
    if (roofPresent)
    {
        out.present = 1;
        out.fullBeam = bedrockNextInt(&state, 4) != 0;
        out.draws = 1;
        if (out.fullBeam)
        {
            out.torchBefore = bedrockNextFloat(&state) < 0.05f;
            out.torchAfter = bedrockNextFloat(&state) < 0.05f;
            out.draws += 2;
        }
    }
    *rng = state;
    *support = out;
    return BEDROCK_OK;
}

int rollBedrockAncientCityPriorSpiderInteriorModel(int release, int sections,
    BedrockRandom *rng, uint64_t masks[2], uint32_t *draws)
{
    if (release != MCBE_1_19_0 || sections < 1 || sections > 4 ||
        !rng || rng->index > 624 || !masks || !draws)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state = *rng;
    uint64_t result[2] = {0, 0};
    uint32_t count = (uint32_t)(30 * sections);
    for (uint32_t i = 0; i < count; i++)
        if (bedrockNextFloat(&state) <= 0.6f)
            result[i / 64] |= UINT64_C(1) << (i % 64);
    *rng = state;
    masks[0] = result[0]; masks[1] = result[1]; *draws = count;
    return BEDROCK_OK;
}

int rollBedrockAncientCityPriorSpiderSpawnerAttemptModel(int release,
    int alreadyPlaced, BedrockRandom *rng, int *attempted, int *offset)
{
    if (release != MCBE_1_19_0 || (alreadyPlaced != 0 && alreadyPlaced != 1) ||
        !rng || rng->index > 624 || !attempted || !offset)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state = *rng;
    int position = alreadyPlaced ? 0 : bedrockNextInt(&state, 3);
    *rng = state; *attempted = !alreadyPlaced; *offset = position;
    return BEDROCK_OK;
}

int rollBedrockMineshaftRailCorridorRngModel(int release,
    const BedrockMineshaftRailEnvironment *environment, BedrockRandom *rng,
    BedrockMineshaftRailRng *result)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) || !environment || !rng || !result ||
        rng->index > 624 || environment->sections < 1 || environment->sections > 4)
        return BEDROCK_INVALID_ARGUMENT;
    /* Copy inputs before committing output, allowing overlapping caller data. */
    BedrockMineshaftRailEnvironment env = *environment;
    uint32_t roofs = (UINT32_C(1) << env.sections) - 1;
    uint32_t webs = UINT32_MAX >> (32 - env.sections * 8);
    int length = env.sections * 5;
    uint32_t rails = (UINT32_C(1) << length) - 1;
    if ((env.roofMask & ~roofs) || (env.webEligibleMask & ~webs) ||
        (env.railEligibleMask & ~rails) || (env.railHighChanceMask & ~env.railEligibleMask))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state = *rng;
    BedrockMineshaftRailRng out = {0};
    for (int i = 0; i < 3 * length; i++)
    {
        if (bedrockNextFloat(&state) <= 0.8f)
            out.ceilingRollMask |= UINT64_C(1) << i;
        out.draws++;
    }
    for (int s = 0; s < env.sections; s++)
    {
        /* The support sequence has separately been audited for 1.19. */
        rollBedrockMineshaftSupportRngModel(MCBE_1_18_30, (env.roofMask >> s) & 1,
            &state, &out.supports[s]);
        out.draws += out.supports[s].draws;
        for (int w = 0; w < 8; w++)
        {
            uint32_t bit = UINT32_C(1) << (8 * s + w);
            if (!(env.webEligibleMask & bit)) continue;
            if (bedrockNextFloat(&state) < (w < 4 ? 0.1f : 0.05f))
                out.webRollMask |= bit;
            out.draws++;
        }
    }
    for (int z = 0; z < length; z++)
    {
        uint32_t bit = UINT32_C(1) << z;
        if (!(env.railEligibleMask & bit)) continue;
        if (bedrockNextFloat(&state) < ((env.railHighChanceMask & bit) ? 0.9f : 0.7f))
            out.railRollMask |= bit;
        out.draws++;
    }
    *rng = state;
    *result = out;
    return BEDROCK_OK;
}

int rollBedrockAncientCityPriorCorridorRngModel(int release,
    const BedrockMineshaftRailEnvironment *environment, int hasRails, int hasSpider,
    int spawnerCreatedSection, BedrockRandom *rng,
    BedrockAncientCityPriorCorridorRng *result)
{
    if (release != MCBE_1_19_0 || !environment || !rng || !result ||
        rng->index > 624 || (hasRails != 0 && hasRails != 1) ||
        (hasSpider != 0 && hasSpider != 1) || (hasRails && hasSpider))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockMineshaftRailEnvironment env = *environment;
    if (env.sections < 1 || env.sections > 4 ||
        (hasSpider ? spawnerCreatedSection < -2 || spawnerCreatedSection >= env.sections
                   : spawnerCreatedSection != -1))
        return BEDROCK_INVALID_ARGUMENT;
    uint32_t roofs = (UINT32_C(1) << env.sections) - 1;
    uint32_t webs = UINT32_MAX >> (32 - env.sections * 8);
    int length = env.sections * 5;
    uint32_t rails = (UINT32_C(1) << length) - 1;
    if ((env.roofMask & ~roofs) || (env.webEligibleMask & ~webs) ||
        (env.railEligibleMask & ~rails) || (env.railHighChanceMask & ~env.railEligibleMask) ||
        (!hasRails && (env.railEligibleMask || env.railHighChanceMask)))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom state = *rng;
    BedrockAncientCityPriorCorridorRng out = {0};
    for (int i = 0; i < 3 * length; i++)
    {
        if (bedrockNextFloat(&state) <= 0.8f)
            out.base.ceilingRollMask |= UINT64_C(1) << i;
        out.base.draws++;
    }
    if (hasSpider)
    {
        uint32_t spiderDraws;
        rollBedrockAncientCityPriorSpiderInteriorModel(release, env.sections,
            &state, out.spiderInteriorMask, &spiderDraws);
        out.base.draws += spiderDraws;
    }
    for (int s = 0; s < env.sections; s++)
    {
        rollBedrockMineshaftSupportRngModel(MCBE_1_18_30,
            (env.roofMask >> s) & 1, &state, &out.base.supports[s]);
        out.base.draws += out.base.supports[s].draws;
        for (int w = 0; w < 8; w++)
        {
            uint32_t bit = UINT32_C(1) << (8*s+w);
            if (!(env.webEligibleMask & bit)) continue;
            if (bedrockNextFloat(&state) < (w < 4 ? 0.1f : 0.05f))
                out.base.webRollMask |= bit;
            out.base.draws++;
        }
        if (hasSpider && spawnerCreatedSection != -2 &&
            (spawnerCreatedSection < 0 || s <= spawnerCreatedSection))
        {
            out.spawnerAttemptMask |= UINT32_C(1) << s;
            out.spawnerOffsets[s] = bedrockNextInt(&state,3);
            out.base.draws++;
        }
    }
    for (int z = 0; z < length; z++)
    {
        uint32_t bit = UINT32_C(1) << z;
        if (!(env.railEligibleMask & bit)) continue;
        if (bedrockNextFloat(&state) < ((env.railHighChanceMask & bit) ? 0.9f : 0.7f))
            out.base.railRollMask |= bit;
        out.base.draws++;
    }
    *rng = state;
    *result = out;
    return BEDROCK_OK;
}
