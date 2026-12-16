/* Bedrock placement rules adapted from FragrantResult186/cubiomes-bedrock.
 * Copyright (c) 2020 Cubitect. MIT license; see LICENSE and
 * docs/bedrock-reference.md for the pinned source and validation scope.
 */
#include "bedrock.h"
#include "bedrock_rng.h"
#include "bedrock_noise.h"
#include "terrainnoise.h"

#include <limits.h>
#include <math.h>
#include <string.h>

int getBedrockStructurePopulationSeedModel(int release, uint64_t worldSeed,
    int32_t chunkX, int32_t chunkZ, uint32_t *populationSeed)
{
    if(release!=MCBE_1_18_30 || !populationSeed) return BEDROCK_INVALID_ARGUMENT;
    BedrockRandom rng;
    bedrockSetSeed(&rng,(uint32_t)worldSeed);
    uint32_t a=(uint32_t)bedrockNextInt31(&rng)|UINT32_C(1);
    uint32_t b=(uint32_t)bedrockNextInt31(&rng)|UINT32_C(1);
    *populationSeed=((uint32_t)chunkX*a+(uint32_t)chunkZ*b)^(uint32_t)worldSeed;
    return BEDROCK_OK;
}

int setupBedrockGenerator(BedrockGenerator *g, int release, uint32_t flags)
{
    if (!g || release != MCBE_1_18_30)
        return BEDROCK_INVALID_ARGUMENT;
    if (flags)
        return BEDROCK_UNSUPPORTED;

    g->release = release;
    g->dimension = DIM_UNDEF;
    g->seed = 0;
    g->sha = 0;
    // Internal shared algorithm revision, not a public Java release mapping.
    initBiomeNoise(&g->biomeNoise, MC_1_18_2);
    memset(&g->terrainFactorStack, 0, sizeof(g->terrainFactorStack));
    g->terrainFactorSpline = createTerrainFactorSpline(&g->terrainFactorStack);
    g->terrainOffsetSpline = createBedrockTerrainOffsetSplineModel(&g->terrainOffsetStack);
    return BEDROCK_OK;
}

static void bedrockPerlinInit(PerlinNoise *noise, BedrockRandom *rng)
{
    noise->a = bedrockNextFloat(rng) * 256.0;
    noise->b = bedrockNextFloat(rng) * 256.0;
    noise->c = bedrockNextFloat(rng) * 256.0;
    noise->amplitude = noise->lacunarity = 1.0;
    for (int i = 0; i < 256; i++)
        noise->d[i] = (uint8_t)i;
    for (int i = 0; i < 256; i++)
    {
        int j = bedrockNextInt(rng, 256 - i) + i;
        uint8_t value = noise->d[i];
        noise->d[i] = noise->d[j];
        noise->d[j] = value;
    }
    noise->d[256] = noise->d[0];
    double integer = floor(noise->b);
    double frac = noise->b - integer;
    noise->h2 = (uint8_t)(int)integer;
    noise->d2 = frac;
    noise->t2 = frac * frac * frac * (frac * (frac * 6.0 - 15.0) + 10.0);
}

static void bedrockNetherDoubleInit(DoublePerlinNoise *noise, PerlinNoise *oct,
    BedrockRandom *rng)
{
    // Fixed Bedrock Nether range: omin=-7, len=2. Unlike the Java legacy
    // initializer, Bedrock does not skip octaves up to zero here.
    noise->amplitude = (10.0 / 6.0) * 3 / 4;
    noise->octA.octaves = oct;
    noise->octB.octaves = oct + 2;
    noise->octA.octcnt = noise->octB.octcnt = 2;
    for (int stream = 0; stream < 2; stream++)
    {
        double amplitude = 1.0 / 3.0, lacunarity = 1.0 / 64.0;
        for (int i = 0; i < 2; i++)
        {
            PerlinNoise *p = oct + stream * 2 + i;
            bedrockPerlinInit(p, rng);
            p->amplitude = amplitude;
            p->lacunarity = lacunarity;
            amplitude *= 2.0;
            lacunarity *= 0.5;
        }
    }
}

static void bedrockNetherInit(NetherNoise *noise, uint64_t seed)
{
    BedrockRandom rng;
    bedrockSetSeed(&rng, (uint32_t)seed);
    bedrockNetherDoubleInit(&noise->temperature, noise->oct, &rng);
    bedrockSetSeed(&rng, (uint32_t)seed + UINT32_C(1));
    bedrockNetherDoubleInit(&noise->humidity, noise->oct + 4, &rng);
}

int applyBedrockSeed(BedrockGenerator *g, int dimension, uint64_t seed)
{
    if (!g || g->release != MCBE_1_18_30)
        return BEDROCK_INVALID_ARGUMENT;
    if (dimension != DIM_OVERWORLD && dimension != DIM_NETHER && dimension != DIM_END)
        return BEDROCK_INVALID_ARGUMENT;

    if (dimension == DIM_NETHER)
        bedrockNetherInit(&g->netherNoise, seed);
    else if (dimension == DIM_END)
    {
        BedrockRandom rng;
        bedrockSetSeed(&rng, (uint32_t)seed);
        bedrockSkip(&rng, 10360);
        bedrockPerlinInit(&g->endNoise.perlin, &rng);
        g->endNoise.mc = MC_1_18_2;
    }
    else if (dimension == DIM_OVERWORLD)
    {
        setBiomeSeed(&g->biomeNoise, seed, 0);
        initBedrockClimateNoiseModel(g->release,&g->terrainClimate,seed);
    }
    g->seed = seed;
    g->sha = getVoronoiSHA(seed);
    g->dimension = dimension;
    return BEDROCK_OK;
}

static int bedrockRangeSize(Range *r, size_t *count)
{
    if ((r->scale != 1 && r->scale != 4 && r->scale != 16
        && r->scale != 64 && r->scale != 256) || r->sx <= 0 || r->sz <= 0)
        return BEDROCK_INVALID_ARGUMENT;
    if (r->sy <= 0)
        r->sy = 1;

    // Leave room for Voronoi neighbors and the sampler's quart-Y * 4.
    const int min = INT_MIN / 4 + 8, max = INT_MAX / 4 - 8;
    const int starts[] = {r->x, r->y, r->z};
    const int sizes[] = {r->sx, r->sy, r->sz};
    size_t n = 1;
    for (int i = 0; i < 3; i++)
    {
        if (starts[i] < min || (int64_t)starts[i] + sizes[i] - 1 > max
            || n > (size_t)PTRDIFF_MAX / sizeof(int) / (size_t)sizes[i])
            return BEDROCK_INVALID_ARGUMENT;
        n *= (size_t)sizes[i];
    }
    if (r->scale > 4)
    {
        int factor = r->scale / 4;
        // Leave room for both the corner (Nether) and center (Overworld)
        // quart samples. Y remains in quart units at all non-block scales.
        const int axes[] = {r->x, r->z}, extents[] = {r->sx, r->sz};
        for (int i = 0; i < 2; i++)
            if ((int64_t)axes[i] * factor < min
                || ((int64_t)axes[i] + extents[i] - 1) * factor + factor / 2 > max)
                return BEDROCK_INVALID_ARGUMENT;
    }
    *count = n;
    return BEDROCK_OK;
}

static int bedrockGeneratorReady(const BedrockGenerator *g)
{
    return g && g->release == MCBE_1_18_30
        && (g->dimension == DIM_OVERWORLD || g->dimension == DIM_NETHER
            || g->dimension == DIM_END);
}

static int bedrockOverworldRangeValid(const Range *r)
{
    int64_t step=r->scale==1 ? 1 : r->scale;
    int64_t center=r->scale>4 ? (r->scale/8)*4 : 0;
    return (int64_t)r->x*step+center>=-30000000
        && ((int64_t)r->x+r->sx-1)*step+center<=30000000
        && (int64_t)r->z*step+center>=-30000000
        && ((int64_t)r->z+r->sz-1)*step+center<=30000000;
}

static int bedrockSampleBiome(const BedrockGenerator *g, int scale, int x, int y, int z)
{
    // Bedrock's End has one biome. Java End labels describe terrain regions,
    // and must not leak into the actual biome API.
    if (g->dimension == DIM_END)
        return the_end;
    if (g->dimension == DIM_OVERWORLD)
    {
        int center=scale>4 ? (scale/8)*4 : 0;
        int bx=scale==1 ? x : x*scale+center;
        int bz=scale==1 ? z : z*scale+center;
        int by=scale==1 ? y : y*4;
        int biome=none;
        getBedrockNativeBiomeModel(g,bx,by,bz,&biome);
        return biome;
    }
    if (scale > 4)
    {
        int factor = scale / 4;
        int mid = g->dimension == DIM_OVERWORLD ? factor / 2 : 0;
        x = x * factor + mid;
        z = z * factor + mid;
    }
    if (scale == 1)
        voronoiAccess3D(g->sha, x, y, z, &x, &y, &z);
    if (g->dimension == DIM_NETHER)
        return getNetherBiome(&g->netherNoise, x, y, z, NULL);
    return none;
}

int getBedrockEndTerrainRegion(const BedrockGenerator *g, int blockX, int blockZ,
    int *region)
{
    if (!bedrockGeneratorReady(g) || !region)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_END)
        return BEDROCK_UNSUPPORTED;
    if (blockX < -16000000 || blockX > 16000000
        || blockZ < -16000000 || blockZ > 16000000)
        return BEDROCK_UNSUPPORTED;
    int cx = floordiv(blockX, 16), cz = floordiv(blockZ, 16);
    if ((int64_t)cx * cx + (int64_t)cz * cz <= 4096)
    {
        *region = BEDROCK_END_CENTRAL;
        return BEDROCK_OK;
    }
    int hx = 2 * cx + 1, hz = 2 * cz + 1;
    uint32_t height = 14401;
    for (int j = -12; j <= 12; j++)
        for (int i = -12; i <= 12; i++)
        {
            // Reference intentionally truncates negative half coordinates.
            int rx = hx / 2 + i, rz = hz / 2 + j;
            if ((int64_t)rx * rx + (int64_t)rz * rz <= 4096
                || sampleSimplex2D(&g->endNoise.perlin, rx, rz) >= -0.9f)
                continue;
            // Materialize both float products before addition: contraction
            // into an FMA changes island weights at distant coordinates.
            volatile float weightX = fabsf((float)rx) * 3439.0f;
            volatile float weightZ = fabsf((float)rz) * 147.0f;
            uint32_t v = (uint32_t)(weightX + weightZ) % 13 + 9;
            int dx = hx - 2 * rx, dz = hz - 2 * rz;
            uint32_t h = (dx * dx + dz * dz) * v * v;
            if (h < height) height = h;
        }
    *region = height < 3600 ? BEDROCK_END_HIGHLANDS
        : height <= 10000 ? BEDROCK_END_MIDLANDS
        : height <= 14400 ? BEDROCK_END_BARRENS : BEDROCK_END_SMALL_ISLANDS;
    return BEDROCK_OK;
}

int getBedrockBiomeAt(const BedrockGenerator *g, int scale,
    int x, int y, int z, int *biome)
{
    if (!bedrockGeneratorReady(g) || !biome)
        return BEDROCK_INVALID_ARGUMENT;
    Range r = {scale, x, z, 1, 1, y, 1};
    size_t count;
    int status = bedrockRangeSize(&r, &count);
    if (status != BEDROCK_OK)
        return status;
    if(g->dimension==DIM_OVERWORLD && !bedrockOverworldRangeValid(&r))
        return BEDROCK_INVALID_ARGUMENT;
    *biome = bedrockSampleBiome(g, scale, x, y, z);
    return BEDROCK_OK;
}

static void bedrockEndSurfaceInit(SurfaceNoise *sn, uint64_t seed)
{
    BedrockRandom rng;
    bedrockSetSeed(&rng, (uint32_t)seed);
    const int counts[] = {16, 16, 8};
    OctaveNoise *groups[] = {&sn->octmin, &sn->octmax, &sn->octmain};
    int offset = 0;
    for (int group = 0; group < 3; group++)
    {
        int count = counts[group];
        groups[group]->octaves = sn->oct + offset;
        groups[group]->octcnt = count;
        double amplitude = 1.0 / ((1u << count) - 1.0), lacunarity = 1.0;
        for (int i = 0; i < count; i++)
        {
            PerlinNoise *p = sn->oct + offset + i;
            bedrockPerlinInit(p, &rng);
            p->amplitude = amplitude;
            p->lacunarity = lacunarity;
            amplitude *= 2.0;
            lacunarity *= 0.5;
        }
        offset += count;
    }
    sn->xzScale = 2.0;
    sn->yScale = 1.0;
    sn->xzFactor = 80;
    sn->yFactor = 160;
}

static float bedrockEndHeightNoise(const EndNoise *en, int x, int z)
{
    int64_t height = 64 * ((int64_t)x * x + (int64_t)z * z);
    for (int j = -12; j <= 12; j++)
        for (int i = -12; i <= 12; i++)
        {
            int rx = x / 2 + i, rz = z / 2 + j;
            if ((int64_t)rx * rx + (int64_t)rz * rz <= 4096
                || sampleSimplex2D(&en->perlin, rx, rz) >= -0.9f)
                continue;
            volatile float weightX = fabsf((float)rx) * 3439.0f;
            volatile float weightZ = fabsf((float)rz) * 147.0f;
            uint32_t v = (uint32_t)(weightX + weightZ) % 13 + 9;
            int dx = x % 2 - 2 * i, dz = z % 2 - 2 * j;
            int64_t h = (dx * dx + dz * dz) * v * v;
            if (h < height) height = h;
        }
    float result = 100 - sqrtf((float)height);
    return result < -100 ? -100 : result > 80 ? 80 : result;
}

static int bedrockEndSurfaceHeight(const BedrockGenerator *g,
    const SurfaceNoise *sn, int x, int z)
{
    // Four bordering 8-block noise columns, Y cells 2..18. Restricting the
    // public estimator's domain keeps these outside the reference ring bug.
    double column[2][2][17];
    int cx = floordiv(x, 8), cz = floordiv(z, 8);
    double dx = (x - cx * 8) / 8.0, dz = (z - cz * 8) / 8.0;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            double depth = bedrockEndHeightNoise(&g->endNoise, cx+i, cz+j) - 8.0f;
            for (int y = 2; y <= 18; y++)
            {
                double noise = sampleSurfaceNoiseBetween(sn, cx+i, y, cz+j, -128, 128);
                double upper = y < 15 ? 1.0 : (78 - y) / 64.0;
                double lower = y < 8 ? (y - 1) / 7.0 : 1.0;
                double value = lerp(upper, -3000, noise + depth);
                column[i][j][y-2] = lerp(lower, -30, value);
            }
        }
    for (int cell = 17; cell >= 2; cell--)
        for (int y = 3; y >= 0; y--)
        {
            int k = cell - 2;
            double noise = lerp3(y / 4.0, dx, dz,
                column[0][0][k], column[0][0][k+1],
                column[1][0][k], column[1][0][k+1],
                column[0][1][k], column[0][1][k+1],
                column[1][1][k], column[1][1][k+1]);
            if (noise > 0) return cell * 4 + y;
        }
    return 0;
}

int estimateBedrockEndCityTerrain(const BedrockGenerator *g, int blockX, int blockZ,
    BedrockEndCityTerrainEstimate *estimate)
{
    if (!bedrockGeneratorReady(g) || !estimate)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_END || blockX < -250000 || blockX > 250000
        || blockZ < -250000 || blockZ > 250000)
        return BEDROCK_UNSUPPORTED;
    int cx = floordiv(blockX, 16), cz = floordiv(blockZ, 16);
    BedrockRandom rng;
    bedrockSetSeed(&rng, (uint32_t)cx + (uint32_t)cz * UINT32_C(10387313));
    BedrockEndCityTerrainEstimate r = {0};
    r.rotation = bedrockNextInt(&rng, 4);
    int ox = r.rotation == 1 || r.rotation == 2 ? -5 : 5;
    int oz = r.rotation >= 2 ? -5 : 5;
    SurfaceNoise sn;
    bedrockEndSurfaceInit(&sn, g->seed);
    r.minimumHeight = INT_MAX;
    for (int i = 0; i < 4; i++)
    {
        int x = cx * 16 + 7 + (i & 2 ? ox : 0);
        int z = cz * 16 + 7 + (i & 1 ? oz : 0);
        r.cornerHeights[i] = bedrockEndSurfaceHeight(g, &sn, x, z);
        if (r.cornerHeights[i] < r.minimumHeight)
            r.minimumHeight = r.cornerHeights[i];
    }
    r.passes = r.minimumHeight + 1 >= 60;
    *estimate = r;
    return BEDROCK_OK;
}

int genBedrockBiomes(const BedrockGenerator *g, int *output,
    size_t outputCount, Range r)
{
    if (!bedrockGeneratorReady(g) || !output)
        return BEDROCK_INVALID_ARGUMENT;
    size_t count;
    int status = bedrockRangeSize(&r, &count);
    if (status != BEDROCK_OK)
        return status;
    if (outputCount < count)
        return BEDROCK_INVALID_ARGUMENT;
    if(g->dimension==DIM_OVERWORLD && !bedrockOverworldRangeValid(&r))
        return BEDROCK_INVALID_ARGUMENT;

    if (g->dimension == DIM_END)
    {
        for (size_t i = 0; i < count; i++)
            output[i] = the_end;
        return BEDROCK_OK;
    }

    // Preserve y/z/x ordering and direct native block-space Overworld queries.
    int *p = output;
    for (int y = 0; y < r.sy; y++)
        for (int z = 0; z < r.sz; z++)
            for (int x = 0; x < r.sx; x++)
                *p++ = bedrockSampleBiome(g, r.scale, r.x + x, r.y + y, r.z + z);
    return BEDROCK_OK;
}

int isBedrockSlimeChunk(int32_t chunkX, int32_t chunkZ)
{
    uint32_t seed = ((uint32_t)chunkX * UINT32_C(0x1f1f1f1f)) ^ (uint32_t)chunkZ;
    BedrockRandom rng;
    bedrockSetSeed(&rng, seed);
    return bedrockNextInt(&rng, 10) == 0;
}

int getBedrockStructureConfig(int release, int structureType,
    BedrockStructureConfig *config)
{
    if (!config || (release != MCBE_1_18_30 && release != MCBE_1_19_0 &&
        release != MCBE_1_20_0 && release != MCBE_1_21_0 &&
        release != MCBE_1_21_90 && release != MCBE_1_21_130 &&
        release != MCBE_1_26_10 && release != MCBE_1_26_30 &&
        release != MCBE_1_26_50))
        return BEDROCK_INVALID_ARGUMENT;

    /* Only the ancient city placement model is available for 1.19-1.21. */
    if (release == MCBE_1_19_0 || release == MCBE_1_20_0 ||
        release == MCBE_1_21_0 || release == MCBE_1_21_90 ||
        release == MCBE_1_21_130 || release == MCBE_1_26_10 ||
        release == MCBE_1_26_30 || release == MCBE_1_26_50)
    {
        if (structureType != Ancient_City) return BEDROCK_UNSUPPORTED;
        *config = (BedrockStructureConfig){20083232, 24, 8, DIM_OVERWORLD,
            BEDROCK_SPREAD_TRIANGULAR};
        return BEDROCK_OK;
    }

    BedrockStructureConfig c = {14357617, 32, 8, DIM_OVERWORLD,
        BEDROCK_SPREAD_UNIFORM};
    switch (structureType)
    {
    case Desert_Pyramid:
    case Jungle_Temple:
    case Swamp_Hut:
    case Igloo:
        break;
    case Village:
        c = (BedrockStructureConfig){10387312, 34, 8, DIM_OVERWORLD,
            BEDROCK_SPREAD_TRIANGULAR};
        break;
    case Ocean_Ruin:
        c = (BedrockStructureConfig){14357621, 20, 8, DIM_OVERWORLD,
            BEDROCK_SPREAD_UNIFORM};
        break;
    case Shipwreck:
        c = (BedrockStructureConfig){165745295, 24, 4, DIM_OVERWORLD,
            BEDROCK_SPREAD_UNIFORM};
        break;
    case Monument:
        c = (BedrockStructureConfig){10387313, 32, 5, DIM_OVERWORLD,
            BEDROCK_SPREAD_TRIANGULAR};
        break;
    case Mansion:
        c = (BedrockStructureConfig){10387319, 80, 20, DIM_OVERWORLD,
            BEDROCK_SPREAD_TRIANGULAR};
        break;
    case Outpost:
        c = (BedrockStructureConfig){165745296, 80, 24, DIM_OVERWORLD,
            BEDROCK_SPREAD_TRIANGULAR};
        break;
    case Ruined_Portal:
        c = (BedrockStructureConfig){40552231, 40, 15, DIM_OVERWORLD,
            BEDROCK_SPREAD_UNIFORM};
        break;
    case Treasure:
        c = (BedrockStructureConfig){16842397, 4, 2, DIM_OVERWORLD,
            BEDROCK_SPREAD_TRIANGULAR};
        break;
    case Ruined_Portal_N:
        c = (BedrockStructureConfig){40552231, 25, 10, DIM_NETHER,
            BEDROCK_SPREAD_UNIFORM};
        break;
    case Fortress:
    case Bastion:
        c = (BedrockStructureConfig){30084232, 30, 4, DIM_NETHER,
            BEDROCK_SPREAD_UNIFORM};
        break;
    case End_City:
        c = (BedrockStructureConfig){10387313, 20, 11, DIM_END,
            BEDROCK_SPREAD_TRIANGULAR};
        break;
    default:
        return BEDROCK_UNSUPPORTED;
    }
    *config = c;
    return BEDROCK_OK;
}

static int bedrockRawCandidate(BedrockStructureConfig config, uint64_t seed,
    int regionX, int regionZ, Pos *pos, BedrockRandom *state)
{
    BedrockRandom rng;
    bedrockSetSeed(&rng, bedrockRegionSeed(seed, regionX, regionZ, config.salt));
    int range = config.spacing - config.separation;
    int x = bedrockNextInt(&rng, range);
    if (config.spread == BEDROCK_SPREAD_TRIANGULAR)
        x = (x + bedrockNextInt(&rng, range)) / 2;
    int z = bedrockNextInt(&rng, range);
    if (config.spread == BEDROCK_SPREAD_TRIANGULAR)
        z = (z + bedrockNextInt(&rng, range)) / 2;

    int64_t bx = ((int64_t)regionX * config.spacing + x) * 16;
    int64_t bz = ((int64_t)regionZ * config.spacing + z) * 16;
    if (bx < INT_MIN || bx > INT_MAX || bz < INT_MIN || bz > INT_MAX)
        return BEDROCK_INVALID_ARGUMENT;

    *pos = (Pos){(int)bx, (int)bz};
    *state = rng;
    return BEDROCK_OK;
}

int getBedrockStructureCandidate(int release, int structureType, uint64_t seed,
    int regionX, int regionZ, Pos *pos)
{
    if (!pos) return BEDROCK_INVALID_ARGUMENT;
    BedrockStructureConfig config;
    int status = getBedrockStructureConfig(release, structureType, &config);
    if (status != BEDROCK_OK) return status;
    BedrockRandom rng;
    Pos candidate;
    status = bedrockRawCandidate(config, seed, regionX, regionZ, &candidate, &rng);
    if (status != BEDROCK_OK) return status;

    if (structureType == Fortress || structureType == Bastion)
    {
        int fortress = bedrockNextInt(&rng, 6) < 2;
        if ((structureType == Fortress) != fortress)
            return BEDROCK_NO_CANDIDATE;
    }
    if (structureType == End_City)
    {
        int64_t x = (int64_t)candidate.x + 8, z = (int64_t)candidate.z + 8;
        // Avoid overflowing the sum at the extremes of the Pos domain.
        if (x > -1008 && x < 1008 && z > -1008 && z < 1008
            && x * x + z * z < 1008 * 1008)
            return BEDROCK_NO_CANDIDATE;
    }
    *pos = candidate;
    return BEDROCK_OK;
}

int getBedrockAncientCityStartModel(int release, uint64_t seed,
    int regionX, int regionZ, BedrockAncientCityStart *start)
{
    if((release!=MCBE_1_19_0 && release!=MCBE_1_20_0 &&
         release!=MCBE_1_21_0 && release!=MCBE_1_21_90 &&
         release!=MCBE_1_21_130 && release!=MCBE_1_26_10 &&
         release!=MCBE_1_26_30 && release!=MCBE_1_26_50) || !start)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockStructureConfig config;
    int status=getBedrockStructureConfig(release,Ancient_City,&config);
    if(status!=BEDROCK_OK) return status;
    BedrockRandom rng;
    BedrockAncientCityStart result;
    status=bedrockRawCandidate(config,seed,regionX,regionZ,&result.candidate,&rng);
    if(status!=BEDROCK_OK) return status;
    result.rotation=bedrockNextInt(&rng,4);
    result.center=1+bedrockNextInt(&rng,3);
    *start=result;
    return BEDROCK_OK;
}

int checkBedrockAncientCityBiomeModel(int release, uint64_t seed, int regionX,
    int regionZ, BedrockAncientCityBiomeSampler sampler, void *context,
    BedrockAncientCityBiomeCheck *result)
{
    if((release!=MCBE_1_19_0 && release!=MCBE_1_20_0 &&
         release!=MCBE_1_21_0 && release!=MCBE_1_21_90 &&
         release!=MCBE_1_21_130 && release!=MCBE_1_26_10 &&
         release!=MCBE_1_26_30 && release!=MCBE_1_26_50) ||
         !sampler || !result)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockAncientCityBiomeCheck out;
    int status=getBedrockStructureCandidate(release,Ancient_City,seed,
        regionX,regionZ,&out.candidate);
    if(status!=BEDROCK_OK) return status;
    out.quartX=out.candidate.x/4;
    out.quartY=-7;
    out.quartZ=out.candidate.z/4;
    status=sampler(context,out.quartX,out.quartY,out.quartZ,&out.biome);
    if(status!=BEDROCK_OK) return status;
    if(out.biome<0 || out.biome>255) return BEDROCK_INVALID_ARGUMENT;
    out.allowed=out.biome==deep_dark;
    *result=out;
    return BEDROCK_OK;
}

int checkBedrockAncientCityBiomeBlockModel(int release, uint64_t seed, int regionX,
    int regionZ, BedrockAncientCityBiomeBlockSampler sampler, void *context,
    BedrockAncientCityBiomeCheck *result)
{
    if((release!=MCBE_1_19_0 && release!=MCBE_1_20_0 &&
         release!=MCBE_1_21_0 && release!=MCBE_1_21_90 &&
         release!=MCBE_1_21_130 && release!=MCBE_1_26_10 &&
         release!=MCBE_1_26_30 && release!=MCBE_1_26_50) ||
         !sampler || !result)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockAncientCityBiomeCheck out;
    int status=getBedrockStructureCandidate(release,Ancient_City,seed,
        regionX,regionZ,&out.candidate);
    if(status!=BEDROCK_OK) return status;
    out.quartX=out.candidate.x/4;
    out.quartY=-7;
    out.quartZ=out.candidate.z/4;
    status=sampler(context,out.candidate.x,-27,out.candidate.z,&out.biome);
    if(status!=BEDROCK_OK) return status;
    if(out.biome<0 || out.biome>255) return BEDROCK_INVALID_ARGUMENT;
    out.allowed=out.biome==deep_dark;
    *result=out;
    return BEDROCK_OK;
}

int getBedrockStaticStrongholdCandidate(int release, uint64_t seed,
    int regionX, int regionZ, Pos *pos)
{
    if ((release != MCBE_1_18_30 && release != MCBE_1_19_0) || !pos)
        return BEDROCK_INVALID_ARGUMENT;
    int64_t ax = (int64_t)regionX * 200 + 100;
    int64_t az = (int64_t)regionZ * 200 + 100;
    uint32_t mixed = (uint32_t)seed + UINT32_C(97858791)
        + (uint32_t)ax * (uint32_t)UINT64_C(784295783249)
        + (uint32_t)az * (uint32_t)UINT64_C(827828252345);
    BedrockRandom rng;
    bedrockSetSeed(&rng, mixed);
    int64_t bx = (ax - 50 + bedrockNextInt(&rng, 100)) * 16;
    int64_t bz = (az - 50 + bedrockNextInt(&rng, 100)) * 16;
    if (bx < INT_MIN || bx > INT_MAX || bz < INT_MIN || bz > INT_MAX)
        return BEDROCK_INVALID_ARGUMENT;
    if (bedrockNextFloat(&rng) >= 0.25f)
        return BEDROCK_NO_CANDIDATE;
    *pos = (Pos){(int)bx, (int)bz};
    return BEDROCK_OK;
}

int isBedrockStructureBiomeAllowed(int release, int structureType, int biome,
    int *allowed)
{
    if (!allowed || biome < 0 || biome > 255)
        return BEDROCK_INVALID_ARGUMENT;
    BedrockStructureConfig config;
    int status = getBedrockStructureConfig(release, structureType, &config);
    if (status != BEDROCK_OK)
        return status;
    int nether = biome >= soul_sand_valley && biome <= basalt_deltas;
    nether |= biome == nether_wastes;
    int valid = biomeExists(MC_1_18_2, biome)
        && (config.dimension == DIM_END ? biome == the_end
            : config.dimension == DIM_NETHER ? nether : isOverworld(MC_1_18_2, biome));
    int ok = 0;
    if (valid)
    {
        switch (structureType)
        {
        case Desert_Pyramid:
            ok = biome == desert;
            break;
        case Jungle_Temple:
            ok = biome == jungle;
            break;
        case Swamp_Hut:
            ok = biome == swamp;
            break;
        case Igloo:
            ok = biome == snowy_plains || biome == snowy_taiga || biome == snowy_slopes;
            break;
        case Village:
            ok = biome == plains || biome == desert || biome == savanna
                || biome == snowy_plains || biome == taiga || biome == snowy_taiga
                || biome == sunflower_plains || biome == meadow;
            break;
        case Ocean_Ruin:
            ok = isOceanic(biome);
            break;
        case Shipwreck:
            ok = (isOceanic(biome) && biome != deep_warm_ocean) || biome == beach
                || biome == snowy_beach || biome == mushroom_field_shore;
            break;
        case Monument:
            ok = isDeepOcean(biome);
            break;
        case Mansion:
            ok = biome == dark_forest;
            break;
        case Outpost:
            ok = biome == desert || biome == plains || biome == savanna
                || biome == snowy_plains || biome == taiga || biome == snowy_taiga
                || biome == meadow || biome == sunflower_plains || biome == frozen_peaks
                || biome == jagged_peaks || biome == stony_peaks || biome == snowy_slopes
                || biome == grove;
            break;
        case Treasure:
            ok = biome == beach || biome == snowy_beach || biome == stony_shore
                || biome == mushroom_field_shore;
            break;
        case Bastion:
            ok = biome != basalt_deltas;
            break;
        case Fortress:
        case End_City:
        case Ruined_Portal:
        case Ruined_Portal_N:
            ok = 1;
            break;
        }
    }
    *allowed = ok;
    return BEDROCK_OK;
}

enum BedrockAreaRule
{
    BEDROCK_AREA_VILLAGE,
    BEDROCK_AREA_TREASURE,
    BEDROCK_AREA_MONUMENT_INNER,
    BEDROCK_AREA_MONUMENT_OUTER,
    BEDROCK_AREA_SINGLE_BIOME,
};

static int bedrockAreaAllows(int rule, int biome, int sameBiome)
{
    switch (rule)
    {
    case BEDROCK_AREA_VILLAGE:
        return biome == plains || biome == savanna || biome == desert || biome == taiga
            || biome == snowy_plains || biome == snowy_taiga || biome == meadow
            || biome == sunflower_plains;
    case BEDROCK_AREA_TREASURE:
        return biome == beach || biome == snowy_beach || biome == stony_shore
            || biome == mushroom_field_shore;
    case BEDROCK_AREA_MONUMENT_INNER:
        return isDeepOcean(biome);
    case BEDROCK_AREA_MONUMENT_OUTER:
        return isOceanic(biome) || biome == river || biome == frozen_river;
    case BEDROCK_AREA_SINGLE_BIOME:
        return biome == sameBiome;
    }
    return 0;
}

/* Retain the reference's inclusive quart footprint and lowest-Y plane, sampling
 * native climate/classification at those lattice points. This remains an
 * approximate area rule, not the native full 3D footprint.
 */
static int bedrockAreaBiomes(const BedrockGenerator *g, int x, int y, int z,
    int radius, int rule, int sameBiome)
{
    int x0 = floordiv(x - radius, 4), x1 = floordiv(x + radius, 4);
    int z0 = floordiv(z - radius, 4), z1 = floordiv(z + radius, 4);
    int y4 = floordiv(y - radius, 4);
    const Pos corners[] = {{x0, z0}, {x1, z1}, {x0, z1}, {x1, z0}};
    for (int i = 0; i < 4; i++)
    {
        int biome;
        if(getBedrockNativeBiomeModel(g,corners[i].x*4,y4*4,corners[i].z*4,
            &biome)!=BEDROCK_OK) return 0;
        if (!bedrockAreaAllows(rule, biome, sameBiome))
            return 0;
    }
    for (int qx = x0; qx <= x1; qx++)
    {
        for (int qz = z0; qz <= z1; qz++)
        {
            int biome;
            if(getBedrockNativeBiomeModel(g,qx*4,y4*4,qz*4,&biome)!=BEDROCK_OK)
                return 0;
            if (!bedrockAreaAllows(rule, biome, sameBiome))
                return 0;
        }
    }
    return 1;
}

static int bedrockMonumentBiomes(const BedrockGenerator *g, int x, int z)
{
    return bedrockAreaBiomes(g, x, 63, z, 16, BEDROCK_AREA_MONUMENT_INNER, none)
        && bedrockAreaBiomes(g, x, 63, z, 29, BEDROCK_AREA_MONUMENT_OUTER, none);
}

static int bedrockMonumentNearby(const BedrockGenerator *g, int chunkX, int chunkZ)
{
    int x0 = chunkX - 5, x1 = chunkX + 4;
    int z0 = chunkZ - 5, z1 = chunkZ + 4;
    for (int rz = floordiv(z0, 32); rz <= floordiv(z1, 32); rz++)
    {
        for (int rx = floordiv(x0, 32); rx <= floordiv(x1, 32); rx++)
        {
            Pos p;
            if (getBedrockStructureCandidate(g->release, Monument, g->seed, rx, rz, &p)
                != BEDROCK_OK)
                continue;
            int cx = floordiv(p.x, 16), cz = floordiv(p.z, 16);
            if (cx >= x0 && cx <= x1 && cz >= z0 && cz <= z1
                && bedrockMonumentBiomes(g, p.x + 8, p.z + 8))
                return 1;
        }
    }
    return 0;
}

int estimateBedrockSurfaceHeight(const BedrockGenerator *g, int blockX, int blockZ,
    float *height)
{
    if (!height || !bedrockGeneratorReady(g))
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD)
        return BEDROCK_UNSUPPORTED;
    Range r = {1, blockX, blockZ, 1, 1, 0, 1};
    size_t count;
    int status = bedrockRangeSize(&r, &count);
    if (status != BEDROCK_OK)
        return status;
    int64_t np[NP_MAX];
    sampleBiomeNoise(&g->biomeNoise, np, floordiv(blockX, 4), 0,
        floordiv(blockZ, 4), NULL, SAMPLE_NO_BIOME);
    *height = (float)(np[NP_DEPTH] / 76.0);
    return BEDROCK_OK;
}

static double bedrockUnshiftedDepth(const BiomeNoise *bn, double x, double z)
{
    float c = sampleDoublePerlin(bn->climate + NP_CONTINENTALNESS, x, 0, z);
    float e = sampleDoublePerlin(bn->climate + NP_EROSION, x, 0, z);
    float w = sampleDoublePerlin(bn->climate + NP_WEIRDNESS, x, 0, z);
    float params[] = {c, e,
        -(fabsf(fabsf(w) - 0.6666667F) - 0.33333334F) * 3.0F, w};
    double off = getSpline(bn->sp, params) + 0.015F;
    // Same float rounding as sampleClimatePara(NP_DEPTH), without changing
    // nptype or making a self-referential copy of the generator.
    return (float)(1.0 - 83.0 / 160.0 + off);
}

int estimateBedrockStructureTerrain(const BedrockGenerator *g, int structureType,
    int blockX, int blockZ, BedrockTerrainEstimate *estimate)
{
    if (!estimate || !bedrockGeneratorReady(g))
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD)
        return BEDROCK_UNSUPPORTED;
    if (structureType != Desert_Pyramid && structureType != Jungle_Temple)
        return BEDROCK_UNSUPPORTED;
    Range r = {1, blockX, blockZ, 1, 1, 0, 1};
    size_t count;
    int status = bedrockRangeSize(&r, &count);
    if (status != BEDROCK_OK)
        return status;
    int x = floordiv(blockX, 16) * 16 + 8;
    int z = floordiv(blockZ, 16) * 16 + 8;
    int sx = structureType == Desert_Pyramid ? 21 : 12;
    int sz = structureType == Desert_Pyramid ? 21 : 15;
    const Pos offsets[] = {{0, 0}, {sx, sz}, {0, sz}, {sx, 0}};
    BedrockTerrainEstimate e;
    e.minimumDepth = bedrockUnshiftedDepth(&g->biomeNoise, x / 4.0, z / 4.0);
    for (int i = 1; i < 4; i++)
    {
        double depth = bedrockUnshiftedDepth(&g->biomeNoise,
            (x + offsets[i].x) / 4.0, (z + offsets[i].z) / 4.0);
        if (depth < e.minimumDepth)
            e.minimumDepth = depth;
    }
    e.passes = e.minimumDepth >= 0.48;
    *estimate = e;
    return BEDROCK_OK;
}

static int bedrockBastionBiome(const BedrockGenerator *g, Pos candidate)
{
    int cx = floordiv(candidate.x, 16), cz = floordiv(candidate.z, 16);
    BedrockRandom rng;
    bedrockSetSeed(&rng, bedrockRegionSeed(g->seed,
        floordiv(cx, 30), floordiv(cz, 30), 30084232));
    bedrockSkip(&rng, 3); // two placement draws and fortress/bastion selection
    int rotation = bedrockNextInt(&rng, 4);
    int start = 3 - bedrockNextInt(&rng, 4);
    const int sizes[4][2] = {{46, 46}, {30, 48}, {38, 38}, {16, 32}};
    int sx = sizes[start][0], sz = sizes[start][1];
    int ox = 0, oz = 0, width = sx, depth = sz;
    switch (rotation)
    {
    case 1: ox = 1 - sz; width = sz; depth = sx; break;
    case 2: ox = 1 - sx; oz = 1 - sz; break;
    case 3: oz = 1 - sx; width = sz; depth = sx; break;
    }
    // Preserve the reference's truncate-toward-zero division before the
    // floor-to-quart conversion, including negative half-block centers.
    int bx = (int)(((int64_t)cx * 32 + 2 * ox + width - 1) / 2);
    int bz = (int)(((int64_t)cz * 32 + 2 * oz + depth - 1) / 2);
    return getNetherBiome(&g->netherNoise, floordiv(bx, 4), 0, floordiv(bz, 4), NULL);
}

int checkBedrockStructureViabilityWithOptions(const BedrockGenerator *g,
    int structureType, int blockX, int blockZ, uint32_t options,
    BedrockStructureViability *result)
{
    if (!result || !bedrockGeneratorReady(g)
        || (options & ~(BEDROCK_VIABILITY_USE_ESTIMATES | BEDROCK_VIABILITY_USE_END_HEIGHT)))
        return BEDROCK_INVALID_ARGUMENT;
    BedrockStructureConfig config;
    int status = getBedrockStructureConfig(g->release, structureType, &config);
    if (status != BEDROCK_OK)
        return status;
    if (config.dimension != g->dimension)
        return BEDROCK_UNSUPPORTED;
    if ((options & BEDROCK_VIABILITY_USE_END_HEIGHT) && structureType != End_City)
        return BEDROCK_UNSUPPORTED;
    Range range = {1, blockX, blockZ, 1, 1, 63, 1};
    size_t count;
    status = bedrockRangeSize(&range, &count);
    if (status != BEDROCK_OK)
        return status;

    int cx = floordiv(blockX, 16), cz = floordiv(blockZ, 16);
    BedrockStructureViability r = {0};
    r.biome = none;
    r.pending = BEDROCK_CHECK_TERRAIN;
    status = getBedrockStructureCandidate(g->release, structureType, g->seed,
        floordiv(cx, config.spacing), floordiv(cz, config.spacing), &r.candidate);
    if (status == BEDROCK_NO_CANDIDATE)
    {
        // Retain the raw location for diagnostics when selection or the
        // End-city central-radius gate rejects it.
        BedrockRandom rng;
        status = bedrockRawCandidate(config, g->seed,
            floordiv(cx, config.spacing), floordiv(cz, config.spacing), &r.candidate, &rng);
        if (status != BEDROCK_OK)
            return status;
        r.checked = r.failed = BEDROCK_CHECK_CANDIDATE;
        *result = r;
        return BEDROCK_OK;
    }
    if (status != BEDROCK_OK)
        return status;
    r.checked = BEDROCK_CHECK_CANDIDATE;
    if (r.candidate.x != cx * 16 || r.candidate.z != cz * 16)
    {
        r.failed = BEDROCK_CHECK_CANDIDATE;
        *result = r;
        return BEDROCK_OK;
    }

    int x = r.candidate.x + 8, z = r.candidate.z + 8;
    int areaRule = -1, radius = 0, y = 319;
    if (g->dimension == DIM_END)
    {
        r.biome = the_end;
        r.checked |= BEDROCK_CHECK_BIOME;
        if (options & BEDROCK_VIABILITY_USE_ESTIMATES)
        {
            int region;
            status = getBedrockEndTerrainRegion(g, x, z, &region);
            if (status != BEDROCK_OK) return status;
            r.checked |= BEDROCK_CHECK_END_REGION;
            r.approximate |= BEDROCK_CHECK_END_REGION;
            if (region != BEDROCK_END_HIGHLANDS && region != BEDROCK_END_MIDLANDS)
                r.failed |= BEDROCK_CHECK_END_REGION;
        }
        if (!r.failed && (options & BEDROCK_VIABILITY_USE_END_HEIGHT))
        {
            BedrockEndCityTerrainEstimate estimate;
            status = estimateBedrockEndCityTerrain(g, r.candidate.x, r.candidate.z, &estimate);
            if (status != BEDROCK_OK) return status;
            r.checked |= BEDROCK_CHECK_TERRAIN;
            r.approximate |= BEDROCK_CHECK_TERRAIN;
            if (!estimate.passes) r.failed |= BEDROCK_CHECK_TERRAIN;
        }
        goto done;
    }
    if (g->dimension == DIM_NETHER)
    {
        if (structureType != Ruined_Portal_N)
        {
            r.biome = structureType == Bastion ? bedrockBastionBiome(g, r.candidate)
                : getNetherBiome(&g->netherNoise, floordiv(x, 4), 0, floordiv(z, 4), NULL);
            if (structureType == Bastion && r.biome == basalt_deltas)
                r.failed |= BEDROCK_CHECK_BIOME;
        }
        r.checked |= BEDROCK_CHECK_BIOME;
        goto done;
    }
    switch (structureType)
    {
    case Mansion:
        r.pending |= BEDROCK_CHECK_BIOME_HEIGHT;
        if (options & BEDROCK_VIABILITY_USE_ESTIMATES)
        {
            float height;
            status = estimateBedrockSurfaceHeight(g, x, z, &height);
            if (status != BEDROCK_OK)
                return status;
            int sampleY = (int)height + 23;
            status=getBedrockNativeBiomeModel(g,x,sampleY-32,z,&r.biome);
            if(status!=BEDROCK_OK) return status;
            r.checked |= BEDROCK_CHECK_BIOME_HEIGHT | BEDROCK_CHECK_BIOME_AREA;
            r.approximate |= BEDROCK_CHECK_BIOME_HEIGHT | BEDROCK_CHECK_BIOME_AREA;
            if (!bedrockAreaBiomes(g, x, sampleY, z, 32,
                BEDROCK_AREA_SINGLE_BIOME, dark_forest))
                r.failed |= BEDROCK_CHECK_BIOME_AREA;
        }
        else
            r.pending |= BEDROCK_CHECK_BIOME | BEDROCK_CHECK_BIOME_AREA;
        goto done;
    case Ruined_Portal:
        // No biome restriction in the reference. Placement already checked.
        r.checked |= BEDROCK_CHECK_BIOME;
        goto done;
    case Monument:
        status=getBedrockNativeBiomeModel(g,x,63,z,&r.biome);
        if(status!=BEDROCK_OK) return status;
        r.checked |= BEDROCK_CHECK_BIOME_AREA;
        r.approximate |= BEDROCK_CHECK_BIOME_AREA;
        if (!bedrockMonumentBiomes(g, x, z))
            r.failed |= BEDROCK_CHECK_BIOME_AREA;
        goto done;
    case Village:
        areaRule = BEDROCK_AREA_VILLAGE;
        radius = 2;
        break;
    case Treasure:
        areaRule = BEDROCK_AREA_TREASURE;
        radius = 3;
        break;
    case Shipwreck:
        y = 63;
        break;
    default:
        break;
    }

    status=getBedrockNativeBiomeModel(g,x,y,z,&r.biome);
    if(status!=BEDROCK_OK) return status;
    r.checked |= BEDROCK_CHECK_BIOME;
    int allowed;
    status = isBedrockStructureBiomeAllowed(g->release, structureType, r.biome, &allowed);
    if (status != BEDROCK_OK)
        return status;
    if (!allowed)
    {
        r.failed |= BEDROCK_CHECK_BIOME;
        goto done;
    }
    if (structureType == Shipwreck)
    {
        areaRule = BEDROCK_AREA_SINGLE_BIOME;
        radius = r.biome == beach || r.biome == snowy_beach
            || r.biome == mushroom_field_shore ? 10 : 20;
    }
    if (areaRule >= 0)
    {
        r.checked |= BEDROCK_CHECK_BIOME_AREA;
        r.approximate |= BEDROCK_CHECK_BIOME_AREA;
        if (!bedrockAreaBiomes(g, x, y, z, radius, areaRule, r.biome))
        {
            r.failed |= BEDROCK_CHECK_BIOME_AREA;
            goto done;
        }
    }
    if (structureType == Shipwreck || structureType == Ocean_Ruin)
    {
        r.checked |= BEDROCK_CHECK_EXCLUSION;
        r.approximate |= BEDROCK_CHECK_EXCLUSION;
        if (bedrockMonumentNearby(g, cx, cz))
            r.failed |= BEDROCK_CHECK_EXCLUSION;
    }
done:
    if (!r.failed && (options & BEDROCK_VIABILITY_USE_ESTIMATES)
        && (structureType == Desert_Pyramid || structureType == Jungle_Temple))
    {
        BedrockTerrainEstimate terrain;
        status = estimateBedrockStructureTerrain(g, structureType, x, z, &terrain);
        if (status != BEDROCK_OK)
            return status;
        r.checked |= BEDROCK_CHECK_TERRAIN;
        r.approximate |= BEDROCK_CHECK_TERRAIN;
        if (!terrain.passes)
            r.failed |= BEDROCK_CHECK_TERRAIN;
    }
    r.state = r.failed ? BEDROCK_VIABILITY_REJECTED : BEDROCK_VIABILITY_POSSIBLE;
    *result = r;
    return BEDROCK_OK;
}

int checkBedrockStructureViability(const BedrockGenerator *g, int structureType,
    int blockX, int blockZ, BedrockStructureViability *result)
{
    return checkBedrockStructureViabilityWithOptions(g, structureType,
        blockX, blockZ, 0, result);
}

int findBedrockVillageStrongholds(const BedrockGenerator *g, uint32_t maxAttempts,
    BedrockVillageStronghold output[3])
{
    if (!bedrockGeneratorReady(g) || !output)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD)
        return BEDROCK_UNSUPPORTED;
    const double pi = 3.14159265358979323846;
    BedrockRandom rng;
    bedrockSetSeed(&rng, (uint32_t)g->seed);
    // The reference rounds the initial angle to float, then stores it in
    // double. Subsequent updates multiply float constants by double PI.
    float initialAngle = 2.0 * pi * bedrockNextFloat(&rng);
    double angle = initialAngle;
    int distance = 40 + bedrockNextInt(&rng, 16);
    BedrockVillageStronghold results[3] = {0};
    int found = 0;
    for (uint32_t attempt = 0; attempt < maxAttempts; attempt++)
    {
        // Leave room for the search window, biome areas and chunk anchors.
        if (distance > (INT_MAX / 4 - 1024) / 16)
            return BEDROCK_UNSUPPORTED;
        int cx = (int)floor(cos(angle) * distance);
        int cz = (int)floor(sin(angle) * distance);
        int minX = cx - 8, maxX = cx + 7;
        int minZ = cz - 8, maxZ = cz + 7;
        int placed = 0;
        // At most two village regions per axis. Their increasing region
        // order also orders the candidate chunks by X, then Z, matching the
        // reference's full chunk scan and explicit candidate sort.
        for (int rx = floordiv(minX, 34); rx <= floordiv(maxX, 34) && !placed; rx++)
            for (int rz = floordiv(minZ, 34); rz <= floordiv(maxZ, 34); rz++)
            {
                Pos candidate;
                int status = getBedrockStructureCandidate(g->release, Village,
                    g->seed, rx, rz, &candidate);
                if (status != BEDROCK_OK) return status;
                int x = candidate.x / 16, z = candidate.z / 16;
                if (x < minX || x > maxX || z < minZ || z > maxZ)
                    continue;
                BedrockStructureViability village;
                status = checkBedrockStructureViability(g, Village,
                    candidate.x, candidate.z, &village);
                if (status != BEDROCK_OK) return status;
                if (village.state != BEDROCK_VIABILITY_POSSIBLE)
                    continue;
                results[found].candidate = candidate;
                results[found].village = village;
                results[found].searchAttempts = attempt + 1;
                found++;
                placed = 1;
                break;
            }
        if (found == 3)
        {
            memcpy(output, results, sizeof(results));
            return BEDROCK_OK;
        }
        angle += placed ? 0.6f * pi : 0.25f * pi;
        distance += placed ? 8 : 4;
    }
    return BEDROCK_SEARCH_LIMIT;
}

int checkBedrockVillageBiomeVolumeModel(const BedrockGenerator *g,
    int chunkX, int chunkZ, int centerY, int buildMinY, int buildMaxY,
    int *accepted)
{
    if (!bedrockGeneratorReady(g) || !accepted || centerY < INT16_MIN
        || centerY > INT16_MAX || buildMinY < INT16_MIN || buildMaxY > INT16_MAX
        || buildMinY > buildMaxY)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD) return BEDROCK_UNSUPPORTED;
    int64_t cx = (int64_t)chunkX * 16 + 8, cz = (int64_t)chunkZ * 16 + 8;
    if (cx < -29999996 || cx > 29999996 || cz < -29999996 || cz > 29999996)
        return BEDROCK_INVALID_ARGUMENT;
    unsigned lowBits = (unsigned)(centerY - 2) & 65535u;
    unsigned highBits = (unsigned)(centerY + 2) & 65535u;
    int low = lowBits < 32768u ? (int)lowBits : (int)lowBits - 65536;
    int high = highBits < 32768u ? (int)highBits : (int)highBits - 65536;
    if (low < buildMinY) low = buildMinY;
    if (high > buildMaxY) high = buildMaxY;
    // Native modern-source 0x3250900 / 0x324ff70. These are block-space
    // lattice points, not a quart-aligned box or a single lowest-Y plane.
    for (int x = (int)cx - 2; x <= (int)cx + 2; x += 4)
        for (int z = (int)cz - 2; z <= (int)cz + 2; z += 4)
            for (int y = low; y <= high; y += 4)
            {
                int biome;
                int status=getBedrockNativeBiomeModel(g,x,y,z,&biome);
                if(status!=BEDROCK_OK) return status;
                if (!bedrockAreaAllows(BEDROCK_AREA_VILLAGE, biome, none))
                {
                    *accepted = 0;
                    return BEDROCK_OK;
                }
            }
    *accepted = 1;
    return BEDROCK_OK;
}

int getBedrockVillageHeightFromTerrainModel(int release, int buildMinY,
    int buildMaxY, float offset, float factor, int *height)
{
    if (release != MCBE_1_18_30 || !height || buildMinY < INT16_MIN
        || buildMaxY > INT16_MAX || buildMinY > buildMaxY
        || !isfinite(offset) || !isfinite(factor))
        return BEDROCK_INVALID_ARGUMENT;
    int bottom = floordiv(buildMinY, 8), top = floordiv(buildMaxY, 8);
    int result = 32767;
    for (int index = 39; index >= 0; index--)
    {
        int y = (index + bottom) * 8;
        // Separate volatile float assignments retain native SSE rounding and
        // prevent contraction/reassociation across the threshold calculation.
        volatile float density = (float)y * 0.0078125f;
        density = 1.0f - density;
        density = density + offset;
        density = density * factor;
        float multiplier = density > 0.0f ? 4.0f : 1.0f;
        density = multiplier * density;
        density = density - 90.0f;
        if (!isfinite(density)) return BEDROCK_INVALID_ARGUMENT;
        // Native helper 0x33556d0: lerp(-10,density,clamp(top-slide,0,1)).
        volatile float slide = (float)(top - bottom - index - 8) * 0.5f;
        if (slide < 0.0f) density = -10.0f;
        else if (slide <= 1.0f)
        {
            density = density - -10.0f;
            density = density * slide;
            density = density - 10.0f;
        }
        slide = (float)index * 0.3333333432674407958984375f;
        if (slide >= 0.0f && slide <= 1.0f)
        {
            density = density - 15.0f;
            density = density * slide;
            density = density + 15.0f;
        }
        if (!isfinite(density)) return BEDROCK_INVALID_ARGUMENT;
        if (density > 50.0f)
        {
            unsigned raw = (unsigned)y & 65535u;
            result = raw < 32768u ? (int)raw : (int)raw - 65536;
            break;
        }
    }
    *height = result;
    return BEDROCK_OK;
}

int estimateBedrockVillageHeight(const BedrockGenerator *g, int chunkX,
    int chunkZ, int *height)
{
    if (!bedrockGeneratorReady(g) || !height || !g->terrainFactorSpline
        || !g->terrainOffsetSpline)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD) return BEDROCK_UNSUPPORTED;
    int64_t bx = (int64_t)chunkX * 16, bz = (int64_t)chunkZ * 16;
    if (bx < -30000000 || bx > 29999984 || bz < -30000000 || bz > 29999984)
        return BEDROCK_INVALID_ARGUMENT;
    const BedrockClimateNoise *bn = &g->terrainClimate;
    float x = (float)(bx / 4), z = (float)(bz / 4), sx, sz;
    int status = sampleBedrockDoublePerlinFloatModel(g->release,
        &bn->climate[NP_SHIFT],x,0,z,&sx);
    if (status != BEDROCK_OK) return status;
    status = sampleBedrockDoublePerlinFloatModel(g->release,
        &bn->climate[NP_SHIFT],z,x,0,&sz);
    if (status != BEDROCK_OK) return status;
    volatile float px = sx * 4.0f, pz = sz * 4.0f;
    px = px + x;
    pz = pz + z;
    float c, e, w;
    status = sampleBedrockDoublePerlinFloatModel(g->release,
        &bn->climate[NP_CONTINENTALNESS],px,0,pz,&c);
    if (status != BEDROCK_OK) return status;
    status = sampleBedrockDoublePerlinFloatModel(g->release,
        &bn->climate[NP_EROSION],px,0,pz,&e);
    if (status != BEDROCK_OK) return status;
    status = sampleBedrockDoublePerlinFloatModel(g->release,
        &bn->climate[NP_WEIRDNESS],px,0,pz,&w);
    if (status != BEDROCK_OK) return status;
    float ridge = -(fabsf(fabsf(w) - 0.6666667f) - 0.33333334f) * 3.0f;
    float params[] = {c, e, ridge, w};
    float offset, factor;
    status = sampleBedrockSplineFloatModel(g->release,g->terrainOffsetSpline,params,&offset);
    if (status != BEDROCK_OK) return status;
    status = sampleBedrockSplineFloatModel(g->release,g->terrainFactorSpline,params,&factor);
    if (status != BEDROCK_OK) return status;
    offset = offset - 0.50375f;
    factor = factor * 128.0f;
    return getBedrockVillageHeightFromTerrainModel(g->release, -64, 320,
        offset, factor, height);
}

static BedrockStrongholdCandidate bedrockStrongholdRecord(Pos p, uint32_t sources,
    const BedrockVillageStronghold linked[3])
{
    BedrockStrongholdCandidate r = {0};
    r.candidate = p;
    r.sources = sources;
    r.village.biome = none;
    for (int i = 0; i < 3; i++)
        if (linked[i].candidate.x == p.x && linked[i].candidate.z == p.z)
        {
            r.sources |= BEDROCK_STRONGHOLD_VILLAGE;
            r.villageIndices |= 1u << i;
            r.village = linked[i].village;
        }
    return r;
}

static size_t bedrockStrongholdAreaPass(const BedrockGenerator *g,
    int minX, int minZ, int maxX, int maxZ,
    const BedrockVillageStronghold linked[3], BedrockStrongholdCandidate *output)
{
    size_t count = 0;
    for (int rz = floordiv(minZ, 3200); rz <= floordiv(maxZ, 3200); rz++)
        for (int rx = floordiv(minX, 3200); rx <= floordiv(maxX, 3200); rx++)
        {
            Pos p;
            // The caller validated release and coordinate bounds, ensuring
            // this function can only return OK or NO_CANDIDATE here.
            if (getBedrockStaticStrongholdCandidate(g->release, g->seed, rx, rz, &p)
                != BEDROCK_OK)
                continue;
            if (p.x < minX || p.x > maxX || p.z < minZ || p.z > maxZ)
                continue;
            if (output)
                output[count] = bedrockStrongholdRecord(p, BEDROCK_STRONGHOLD_STATIC, linked);
            count++;
        }
    for (int i = 0; i < 3; i++)
    {
        Pos p = linked[i].candidate;
        if (p.x < minX || p.x > maxX || p.z < minZ || p.z > maxZ)
            continue;
        int duplicate = 0;
        for (int j = 0; j < i; j++)
            duplicate |= linked[j].candidate.x == p.x && linked[j].candidate.z == p.z;
        Pos regional;
        if (getBedrockStaticStrongholdCandidate(g->release, g->seed,
            floordiv(p.x, 3200), floordiv(p.z, 3200), &regional) == BEDROCK_OK)
            duplicate |= regional.x == p.x && regional.z == p.z;
        if (duplicate) continue;
        if (output)
            output[count] = bedrockStrongholdRecord(p, BEDROCK_STRONGHOLD_VILLAGE, linked);
        count++;
    }
    return count;
}

int findBedrockStrongholdsInArea(const BedrockGenerator *g,
    int minX, int minZ, int maxX, int maxZ, uint32_t maxRegions,
    uint32_t maxVillageAttempts, BedrockStrongholdCandidate *output,
    size_t capacity, size_t *count)
{
    if (!bedrockGeneratorReady(g) || !count || (!output && capacity)
        || minX > maxX || minZ > maxZ
        || minX < INT_MIN / 4 + 8 || minZ < INT_MIN / 4 + 8
        || maxX > INT_MAX / 4 - 8 || maxZ > INT_MAX / 4 - 8)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD)
        return BEDROCK_UNSUPPORTED;
    uint64_t nx = (int64_t)floordiv(maxX, 3200) - floordiv(minX, 3200) + 1;
    uint64_t nz = (int64_t)floordiv(maxZ, 3200) - floordiv(minZ, 3200) + 1;
    if (nx * nz > maxRegions)
        return BEDROCK_SEARCH_LIMIT;
    BedrockVillageStronghold linked[3];
    int status = findBedrockVillageStrongholds(g, maxVillageAttempts, linked);
    if (status != BEDROCK_OK) return status;
    size_t required = bedrockStrongholdAreaPass(g, minX, minZ, maxX, maxZ, linked, NULL);
    if (output && capacity < required)
    {
        *count = required;
        return BEDROCK_INSUFFICIENT_CAPACITY;
    }
    if (output)
        bedrockStrongholdAreaPass(g, minX, minZ, maxX, maxZ, linked, output);
    *count = required;
    return BEDROCK_OK;
}

static void bedrockConsiderNearestStronghold(Pos p, uint32_t source,
    const BedrockVillageStronghold linked[3], int x, int z, uint64_t radiusSquared,
    BedrockStrongholdCandidate *best, uint64_t *bestDistance)
{
    int64_t dx = (int64_t)p.x - x, dz = (int64_t)p.z - z;
    uint64_t distance = (uint64_t)(dx * dx) + (uint64_t)(dz * dz);
    if (distance > radiusSquared || distance > *bestDistance) return;
    if (distance == *bestDistance && (p.x > best->candidate.x
        || (p.x == best->candidate.x && p.z >= best->candidate.z)))
        return;
    *best = bedrockStrongholdRecord(p, source, linked);
    *bestDistance = distance;
}

int findNearestBedrockStronghold(const BedrockGenerator *g, int blockX, int blockZ,
    int radius, uint32_t maxRegions, uint32_t maxVillageAttempts,
    BedrockStrongholdCandidate *result, uint64_t *distanceSquared)
{
    if (!bedrockGeneratorReady(g) || !result || !distanceSquared || radius < 0)
        return BEDROCK_INVALID_ARGUMENT;
    int64_t x0 = (int64_t)blockX - radius, z0 = (int64_t)blockZ - radius;
    int64_t x1 = (int64_t)blockX + radius, z1 = (int64_t)blockZ + radius;
    if (x0 < INT_MIN / 4 + 8 || z0 < INT_MIN / 4 + 8
        || x1 > INT_MAX / 4 - 8 || z1 > INT_MAX / 4 - 8)
        return BEDROCK_INVALID_ARGUMENT;
    if (g->dimension != DIM_OVERWORLD) return BEDROCK_UNSUPPORTED;
    int rx0 = floordiv((int)x0, 3200), rz0 = floordiv((int)z0, 3200);
    int rx1 = floordiv((int)x1, 3200), rz1 = floordiv((int)z1, 3200);
    if ((uint64_t)(rx1-rx0+1) * (uint64_t)(rz1-rz0+1) > maxRegions)
        return BEDROCK_SEARCH_LIMIT;
    BedrockVillageStronghold linked[3];
    int status = findBedrockVillageStrongholds(g, maxVillageAttempts, linked);
    if (status != BEDROCK_OK) return status;
    uint64_t radiusSquared = (uint64_t)radius * radius, bestDistance = UINT64_MAX;
    BedrockStrongholdCandidate best = {0};
    for (int rz = rz0; rz <= rz1; rz++)
        for (int rx = rx0; rx <= rx1; rx++)
        {
            Pos p;
            if (getBedrockStaticStrongholdCandidate(g->release, g->seed, rx, rz, &p)
                == BEDROCK_OK)
                bedrockConsiderNearestStronghold(p, BEDROCK_STRONGHOLD_STATIC,
                    linked, blockX, blockZ, radiusSquared, &best, &bestDistance);
        }
    for (int i = 0; i < 3; i++)
        bedrockConsiderNearestStronghold(linked[i].candidate, 0, linked,
            blockX, blockZ, radiusSquared, &best, &bestDistance);
    if (bestDistance == UINT64_MAX) return BEDROCK_NO_CANDIDATE;
    *result = best;
    *distanceSquared = bestDistance;
    return BEDROCK_OK;
}
