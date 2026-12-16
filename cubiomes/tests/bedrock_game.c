/* User-reported client observations, separate from reference-code fixtures.
 * Context: docs/bedrock-reference.md, "Client observations".
 * World settings and release are taken from the requested test protocol.
 * Y coordinates are unknown. These checks do not claim nearest-search parity.
 */
#include "bedrock.h"

#include <stdio.h>

enum ObservedPresence
{
    OBSERVED_PRESENT,
    OBSERVED_NOT_CONFIRMED,
};

static const struct
{
    const char *command;
    int type;
    Pos searchOrigin;
    Pos located;
    int presence;
} observations[] = {
    {"village", Village, {0, 0}, {152, 808}, OBSERVED_PRESENT},
    {"shipwreck", Shipwreck, {0, 0}, {-184, -136}, OBSERVED_PRESENT},
    // /locate temple groups pyramids, jungle temples, huts, and igloos.
    // The user could not find this one; its subtype and presence are unknown.
    {"temple", Feature, {0, 0}, {-712, -1528}, OBSERVED_NOT_CONFIRMED},
    {"village", Village, {4096, -4096}, {3448, -4776}, OBSERVED_NOT_CONFIRMED},
    {"shipwreck", Shipwreck, {4096, -4096}, {4008, -4872}, OBSERVED_NOT_CONFIRMED},
    {"temple", Feature, {4096, -4096}, {3448, -2424}, OBSERVED_NOT_CONFIRMED},
    {"village", Village, {-2524, 1364}, {-2520, 1368}, OBSERVED_PRESENT},
};

/* Round 2: user-reported locate coordinates AND visual presence. Version,
 * seed and settings follow the requested protocol; not independently captured.
 * Observed +2 anchors differ from the reference fork's +4 convention.
 */
static const struct { Pos origin, located; uint32_t source; } strongholds[] = {
    {{0,0}, {1058,1218}, BEDROCK_STRONGHOLD_STATIC},
    {{-2524,1364}, {-2526,1362}, BEDROCK_STRONGHOLD_VILLAGE},
};

static int checkGameStrongholds(const BedrockGenerator *g)
{
    for (size_t i=0; i<sizeof(strongholds)/sizeof(*strongholds); i++)
    {
        BedrockStrongholdCandidate result;
        uint64_t distance;
        if (findNearestBedrockStronghold(g,strongholds[i].origin.x,
            strongholds[i].origin.z,10000,256,10000,&result,&distance)!=BEDROCK_OK)
            return 1;
        Pos observed=strongholds[i].located;
        if (result.candidate.x!=floordiv(observed.x,16)*16
            || result.candidate.z!=floordiv(observed.z,16)*16
            || observed.x-result.candidate.x!=2 || observed.z-result.candidate.z!=2
            || result.sources!=strongholds[i].source)
            return 1;
        if (result.sources & BEDROCK_STRONGHOLD_STATIC)
        {
            Pos p;
            if (getBedrockStaticStrongholdCandidate(g->release,g->seed,
                floordiv(observed.x,3200),floordiv(observed.z,3200),&p)!=BEDROCK_OK
                || p.x!=result.candidate.x || p.z!=result.candidate.z)
                return 1;
        }
        if (result.sources & BEDROCK_STRONGHOLD_VILLAGE)
        {
            if (result.villageIndices!=1 || result.village.state!=BEDROCK_VIABILITY_POSSIBLE)
                return 1;
        }
        printf("Stronghold from (%d,%d): confirmed chunk (%d,%d), observed locate offset (+2,+2)\n",
            strongholds[i].origin.x,strongholds[i].origin.z,result.candidate.x,result.candidate.z);
    }
    return 0;
}

static int checkCandidate(int type, uint64_t seed, Pos located)
{
    BedrockStructureConfig config;
    if (getBedrockStructureConfig(MCBE_1_18_30, type, &config) != BEDROCK_OK)
        return 1;
    int chunkX = floordiv(located.x, 16);
    int chunkZ = floordiv(located.z, 16);
    int regionX = floordiv(chunkX, config.spacing);
    int regionZ = floordiv(chunkZ, config.spacing);
    Pos predicted;
    if (getBedrockStructureCandidate(MCBE_1_18_30, type, seed,
        regionX, regionZ, &predicted) != BEDROCK_OK)
        return 1;
    if (predicted.x != chunkX * 16 || predicted.z != chunkZ * 16)
    {
        fprintf(stderr, "type %d region (%d,%d): predicted (%d,%d), located (%d,%d)\n",
            type, regionX, regionZ, predicted.x, predicted.z, located.x, located.z);
        return 1;
    }
    return 0;
}

static int checkViability(const BedrockGenerator *g, int type, Pos located,
    int *possible)
{
    BedrockStructureViability r;
    if (checkBedrockStructureViability(g, type, located.x, located.z, &r) != BEDROCK_OK)
        return 1;
    if (r.state == BEDROCK_VIABILITY_POSSIBLE)
    {
        (*possible)++;
        printf("  biome-eligible type=%d biome=%d; terrain remains pending\n", type, r.biome);
    }
    return 0;
}

/* Round 3: seed-1 Nether /locate results from (0,0), both visually confirmed.
 * The reported protocol provides release/settings; actual Y is unknown. */
static int checkGameNether(void)
{
    static const struct { int type; Pos located; int offset; } nether[] = {
        {Fortress, {-336,80}, 0},
        {Bastion, {-664,744}, 8},
    };
    BedrockGenerator g;
    if (setupBedrockGenerator(&g,MCBE_1_18_30,0)!=BEDROCK_OK
        || applyBedrockSeed(&g,DIM_NETHER,1)!=BEDROCK_OK)
        return 1;
    for (size_t i=0;i<sizeof(nether)/sizeof(*nether);i++)
    {
        if (checkCandidate(nether[i].type,g.seed,nether[i].located)) return 1;
        BedrockStructureViability result;
        int status=checkBedrockStructureViability(&g,nether[i].type,
            nether[i].located.x,nether[i].located.z,&result);
        if (status!=BEDROCK_OK || result.state!=BEDROCK_VIABILITY_POSSIBLE)
        {
            fprintf(stderr,"Confirmed Nether structure type=%d rejected: status=%d\n",nether[i].type,status);
            return 1;
        }
        if (nether[i].located.x-result.candidate.x!=nether[i].offset
            || nether[i].located.z-result.candidate.z!=nether[i].offset
            || !(result.checked & BEDROCK_CHECK_BIOME)
            || !(result.pending & BEDROCK_CHECK_TERRAIN)) return 1;
        printf("Confirmed Nether type=%d locate=(%d,%d) candidate=(%d,%d) biome=%d offset=(%d,%d)\n",
            nether[i].type,nether[i].located.x,nether[i].located.z,
            result.candidate.x,result.candidate.z,result.biome,nether[i].offset,nether[i].offset);
    }
    return 0;
}

/* Round 4: End-city locate (1336,-1192) from the same X/Z, visually confirmed.
 * Presence constrains pass/fail only; no corner heights were measured in game. */
static int checkGameEndCity(void)
{
    BedrockGenerator g;
    if (setupBedrockGenerator(&g,MCBE_1_18_30,0)!=BEDROCK_OK
        || applyBedrockSeed(&g,DIM_END,1)!=BEDROCK_OK
        || checkCandidate(End_City,g.seed,(Pos){1336,-1192})) return 1;
    const uint32_t options[]={0,BEDROCK_VIABILITY_USE_ESTIMATES,
        BEDROCK_VIABILITY_USE_END_HEIGHT,
        BEDROCK_VIABILITY_USE_ESTIMATES | BEDROCK_VIABILITY_USE_END_HEIGHT};
    for (size_t i=0;i<sizeof(options)/sizeof(*options);i++)
    {
        BedrockStructureViability result;
        if (checkBedrockStructureViabilityWithOptions(&g,End_City,1336,-1192,
            options[i],&result)!=BEDROCK_OK
            || result.state!=BEDROCK_VIABILITY_POSSIBLE || result.failed
            || result.candidate.x!=1328 || result.candidate.z!=-1200
            || !(result.pending & BEDROCK_CHECK_TERRAIN)) return 1;
        if ((options[i] & BEDROCK_VIABILITY_USE_ESTIMATES)
            && !(result.approximate & BEDROCK_CHECK_END_REGION)) return 1;
        if ((options[i] & BEDROCK_VIABILITY_USE_END_HEIGHT)
            && !(result.approximate & BEDROCK_CHECK_TERRAIN)) return 1;
    }
    BedrockEndCityTerrainEstimate estimate;
    if (estimateBedrockEndCityTerrain(&g,1336,-1192,&estimate)!=BEDROCK_OK
        || !estimate.passes) return 1;
    puts("Confirmed End city locate=(1336,-1192), candidate=(1328,-1200); all optional filters preserve presence.");
    /* Round 5: /locate from (40,-1256) returned (-600,-1816). The user
     * found no city near the origin and subsequently visually confirmed the
     * returned city. The unsuccessful visual search is not exhaustive absence;
     * do not assert generalized nearest ordering or measured ground heights. */
    if (checkCandidate(End_City,g.seed,(Pos){-600,-1816})) return 1;
    for (size_t i=0;i<sizeof(options)/sizeof(*options);i++)
    {
        BedrockStructureViability located, rejected;
        if (checkBedrockStructureViabilityWithOptions(&g,End_City,-600,-1816,
            options[i],&located)!=BEDROCK_OK
            || located.state!=BEDROCK_VIABILITY_POSSIBLE
            || located.candidate.x!=-608 || located.candidate.z!=-1824) return 1;
        if (checkBedrockStructureViabilityWithOptions(&g,End_City,40,-1256,
            options[i],&rejected)!=BEDROCK_OK) return 1;
        if (options[i] & BEDROCK_VIABILITY_USE_END_HEIGHT)
        {
            if (rejected.state!=BEDROCK_VIABILITY_REJECTED
                || rejected.failed!=BEDROCK_CHECK_TERRAIN
                || !(rejected.approximate & BEDROCK_CHECK_TERRAIN)
                || !(rejected.pending & BEDROCK_CHECK_TERRAIN)) return 1;
        }
        else if (rejected.state!=BEDROCK_VIABILITY_POSSIBLE) return 1;
    }
    puts("End contrast: no city found near (40,-1256); model height rejects that candidate; returned city (-600,-1816) visually confirmed and passes filters.");
    return 0;
}

/* Round 6: fresh seed 4294967297, visually confirmed alternate locate results.
 * No structure found at the two old seed-1 sites; not exhaustive absence. */
static int checkGameHighSeed(void)
{
    const uint64_t seed=UINT64_C(4294967297);
    const struct { int type; Pos origin, located; } cases[]={
        {Village,{152,808},{216,200}},
        {Shipwreck,{-184,-136},{-728,392}},
    };
    BedrockGenerator g;
    if (setupBedrockGenerator(&g,MCBE_1_18_30,0)!=BEDROCK_OK
        || applyBedrockSeed(&g,DIM_OVERWORLD,seed)!=BEDROCK_OK) return 1;
    for(size_t i=0;i<sizeof(cases)/sizeof(*cases);i++)
    {
        if (checkCandidate(cases[i].type,seed,cases[i].located)) return 1;
        BedrockStructureViability located,oldSite;
        if (checkBedrockStructureViability(&g,cases[i].type,cases[i].located.x,
            cases[i].located.z,&located)!=BEDROCK_OK
            || located.state!=BEDROCK_VIABILITY_POSSIBLE) return 1;
        if (cases[i].located.x-located.candidate.x!=8
            || cases[i].located.z-located.candidate.z!=8) return 1;
        if (checkBedrockStructureViability(&g,cases[i].type,cases[i].origin.x,
            cases[i].origin.z,&oldSite)!=BEDROCK_OK
            || oldSite.state!=BEDROCK_VIABILITY_REJECTED
            || oldSite.failed!=BEDROCK_CHECK_BIOME) return 1;
        Pos low,high;
        BedrockStructureConfig config;
        if (getBedrockStructureConfig(g.release,cases[i].type,&config)!=BEDROCK_OK) return 1;
        int rx=floordiv(floordiv(cases[i].origin.x,16),config.spacing);
        int rz=floordiv(floordiv(cases[i].origin.z,16),config.spacing);
        if (getBedrockStructureCandidate(g.release,cases[i].type,1,rx,rz,&low)!=BEDROCK_OK
            || getBedrockStructureCandidate(g.release,cases[i].type,seed,rx,rz,&high)!=BEDROCK_OK
            || low.x!=high.x || low.z!=high.z) return 1;
        printf("Seed 4294967297 type=%d: confirmed locate=(%d,%d), candidate=(%d,%d), biome=%d; old site rejected by biome=%d.\n",
            cases[i].type,cases[i].located.x,cases[i].located.z,located.candidate.x,
            located.candidate.z,located.biome,oldSite.biome);
    }
    return 0;
}

int main(void)
{
    BedrockGenerator g;
    if (setupBedrockGenerator(&g, MCBE_1_18_30, 0) != BEDROCK_OK
        || applyBedrockSeed(&g, DIM_OVERWORLD, 1) != BEDROCK_OK)
        return 1;
    if (checkGameStrongholds(&g))
        return 1;
    if (checkGameNether())
        return 1;
    if (checkGameEndCity())
        return 1;
    if (checkGameHighSeed())
        return 1;
    const int templeTypes[] = {Desert_Pyramid, Jungle_Temple, Swamp_Hut, Igloo};
    for (size_t i = 0; i < sizeof(observations) / sizeof(*observations); i++)
    {
        int possible = 0;
        if (observations[i].type == Feature)
        {
            // These types share a candidate grid; this does not identify
            // which type /locate selected or verify that a structure exists.
            for (size_t t = 0; t < sizeof(templeTypes) / sizeof(*templeTypes); t++)
                if (checkCandidate(templeTypes[t], g.seed, observations[i].located)
                    || checkViability(&g, templeTypes[t], observations[i].located, &possible))
                    return 1;
        }
        else if (checkCandidate(observations[i].type, g.seed, observations[i].located)
            || checkViability(&g, observations[i].type, observations[i].located, &possible))
            return 1;
        if (possible == 0)
        {
            fprintf(stderr, "%s locate result rejected by biome/exclusion rules at (%d,%d)\n",
                observations[i].command, observations[i].located.x, observations[i].located.z);
            return 1;
        }
        printf("%s from (%d,%d): locate chunk matches; visual presence %s\n",
            observations[i].command, observations[i].searchOrigin.x,
            observations[i].searchOrigin.z,
            observations[i].presence == OBSERVED_PRESENT ? "confirmed" : "unconfirmed");
    }
    return 0;
}
