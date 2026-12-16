#include "bedrock.h"
#include "bedrock_loot.h"
#include "bedrock_noise.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "bedrock_reference_fixtures.h"
#include "bedrock_ancient_city_reference_fixtures.h"
#include "bedrock_ancient_city_chest_observations.h"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint64_t mix(uint64_t hash, uint32_t value)
{
    return (hash ^ value) * UINT64_C(1099511628211);
}

static int sampleAncientCityBiome(void *context,int x,int y,int z,int *biome)
{
    int *mode=(int *)context;
    if(x!=-440 || y!=-7 || z!=-460) return BEDROCK_UNSUPPORTED;
    if(*mode<0) return BEDROCK_SEARCH_LIMIT;
    *biome=*mode;
    return BEDROCK_OK;
}

static int sampleAncientCityBlockBiome(void *context,int x,int y,int z,int *biome)
{
    int *mode=(int *)context;
    if(x!=-1760 || y!=-27 || z!=-1840) return BEDROCK_UNSUPPORTED;
    if(*mode<0) return BEDROCK_SEARCH_LIMIT;
    *biome=*mode;
    return BEDROCK_OK;
}

static int testAncientCityBiome(void)
{
    BedrockClimateTreeNode leaf;
    CHECK(getBedrockAncientCityDeepDarkClimateLeaf(MCBE_1_19_0,&leaf)==BEDROCK_OK);
    for(int i=0;i<6;i++)
    {
        int64_t lo=i==4 ? 11000 : -10000;
        int64_t hi=i==3 ? -3750 : i==4 ? 11000 : 10000;
        CHECK(leaf.range[i][0]==lo && leaf.range[i][1]==hi);
    }
    CHECK(leaf.range[6][0]==0 && leaf.range[6][1]==0 && leaf.isLeaf==1 && leaf.childCount==0);
    BedrockClimateTreeNode savedLeaf=leaf;
    CHECK(getBedrockAncientCityDeepDarkClimateLeaf(MCBE_1_18_30,&leaf)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&leaf,&savedLeaf,sizeof(leaf))==0);
    int biome=deep_dark;
    BedrockAncientCityBiomeCheck check;
    CHECK(checkBedrockAncientCityBiomeModel(MCBE_1_19_0,1,-5,-5,
        sampleAncientCityBiome,&biome,&check)==BEDROCK_OK);
    CHECK(check.allowed && check.biome==deep_dark && check.quartX==-440 &&
        check.quartY==-7 && check.quartZ==-460);
    BedrockAncientCityBiomeCheck blockCheck;
    CHECK(checkBedrockAncientCityBiomeBlockModel(MCBE_1_19_0,1,-5,-5,
        sampleAncientCityBlockBiome,&biome,&blockCheck)==BEDROCK_OK);
    CHECK(blockCheck.allowed && blockCheck.quartX==-440 && blockCheck.quartY==-7 && blockCheck.quartZ==-460);
    BedrockAncientCityBiomeCheck newBlockCheck;
    CHECK(checkBedrockAncientCityBiomeBlockModel(MCBE_1_26_30,1,-5,-5,
        sampleAncientCityBlockBiome,&biome,&newBlockCheck)==BEDROCK_OK);
    CHECK(newBlockCheck.allowed && newBlockCheck.quartX==-440 &&
        newBlockCheck.quartY==-7 && newBlockCheck.quartZ==-460);
    BedrockAncientCityBiomeCheck newestBlockCheck;
    CHECK(checkBedrockAncientCityBiomeBlockModel(MCBE_1_26_50,1,-5,-5,
        sampleAncientCityBlockBiome,&biome,&newestBlockCheck)==BEDROCK_OK);
    CHECK(newestBlockCheck.allowed && newestBlockCheck.quartX==-440 &&
        newestBlockCheck.quartY==-7 && newestBlockCheck.quartZ==-460);
    biome=plains;
    CHECK(checkBedrockAncientCityBiomeModel(MCBE_1_19_0,1,-5,-5,
        sampleAncientCityBiome,&biome,&check)==BEDROCK_OK);
    CHECK(!check.allowed && check.biome==plains);
    BedrockAncientCityBiomeCheck saved=check;
    biome=-1;
    CHECK(checkBedrockAncientCityBiomeModel(MCBE_1_19_0,1,-5,-5,
        sampleAncientCityBiome,&biome,&check)==BEDROCK_SEARCH_LIMIT);
    CHECK(memcmp(&check,&saved,sizeof(check))==0);
    BedrockAncientCityBiomeCheck savedBlock=blockCheck;
    CHECK(checkBedrockAncientCityBiomeBlockModel(MCBE_1_19_0,1,-5,-5,
        sampleAncientCityBlockBiome,&biome,&blockCheck)==BEDROCK_SEARCH_LIMIT);
    CHECK(memcmp(&blockCheck,&savedBlock,sizeof(blockCheck))==0);
    biome=256;
    CHECK(checkBedrockAncientCityBiomeModel(MCBE_1_19_0,1,-5,-5,
        sampleAncientCityBiome,&biome,&check)==BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(&check,&saved,sizeof(check))==0);
    return 0;
}

static uint64_t mixCityWord(uint64_t hash, uint32_t word)
{
    for(int i=0;i<4;i++)
        hash=(hash^((word>>(8*i))&255))*UINT64_C(1099511628211);
    return hash;
}

static int testAncientCityPieces(void)
{
    size_t unchanged=123;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_18_30,1,0,0,NULL,0,&unchanged)==BEDROCK_INVALID_ARGUMENT);
    CHECK(unchanged==123);
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0,1,INT_MAX,0,NULL,0,&unchanged)==BEDROCK_INVALID_ARGUMENT);
    CHECK(unchanged==123);
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0,1,0,0,NULL,1,&unchanged)==BEDROCK_INVALID_ARGUMENT);
    CHECK(unchanged==123);
    for(size_t i=0;i<sizeof(cityReferenceFixtures)/sizeof(*cityReferenceFixtures);i++)
    {
        const uint64_t seed=cityReferenceFixtures[i].seed;
        const int rx=cityReferenceFixtures[i].rx,rz=cityReferenceFixtures[i].rz;
        BedrockAncientCityPiece pieces[512]; size_t count=0;
        CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0,seed,rx,rz,NULL,0,&count)==BEDROCK_OK);
        CHECK(count==cityReferenceFixtures[i].count);
        CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0,seed,rx,rz,pieces,512,&count)==BEDROCK_OK);
        uint64_t hash=UINT64_C(14695981039346656037);
        for(size_t j=0;j<count;j++)
        {
            const BedrockAncientCityPiece *p=pieces+j;
            for(const unsigned char *s=(const unsigned char *)p->name;;s++)
            { hash=(hash^*s)*UINT64_C(1099511628211); if(!*s) break; }
            int values[]={p->origin.x,p->origin.y,p->origin.z,p->min.x,p->min.y,p->min.z,
                p->max.x,p->max.y,p->max.z,p->rotation,p->depth};
            for(size_t k=0;k<sizeof(values)/sizeof(*values);k++) hash=mixCityWord(hash,(uint32_t)values[k]);
        }
        CHECK(hash==cityReferenceFixtures[i].hash);
        BedrockAncientCityPiece sentinel; memset(&sentinel,0x5a,sizeof(sentinel));
        BedrockAncientCityPiece saved=sentinel; size_t required=0;
        CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0,seed,rx,rz,&sentinel,1,&required)==BEDROCK_INSUFFICIENT_CAPACITY);
        CHECK(required==count && memcmp(&sentinel,&saved,sizeof(sentinel))==0);
    }
    /* Compare all chest coordinates in the seed-1 city with saved world NBT.
     * The record at x=-2046 lies in a different city and is not included. */
    BedrockAncientCityPiece pieces[512]; size_t count=0;
    CHECK(getBedrockAncientCityPiecesModel(MCBE_1_19_0,1,-5,-5,pieces,512,&count)==BEDROCK_OK);
    int observedMatches[sizeof(cityChestSeeds)/sizeof(*cityChestSeeds)]={0};
    int openedMatch=0, chestCount=0;
    for(size_t i=0;i<count;i++)
    {
        for(size_t j=0;j<getBedrockAncientCityChestTemplateCount(MCBE_1_19_0);j++)
        {
            const BedrockAncientCityTemplate *t;
            CHECK(getBedrockAncientCityChestTemplate(MCBE_1_19_0,j,&t)==BEDROCK_OK);
            if(strcmp(t->name+strlen("ancient_city/"),pieces[i].name)!=0) continue;
            BedrockAncientCityTemplatePlacement p;
            CHECK(placeBedrockAncientCityChestTemplate(MCBE_1_19_0,j,pieces[i].rotation,
                pieces[i].origin,&p)==BEDROCK_OK);
            for(int k=0;k<p.chestCount;k++)
            {
                Pos3 pos=p.chests[k].pos; chestCount++;
                if(pos.x==-1747 && pos.y==-50 && pos.z==-1932) openedMatch++;
                for(size_t q=0;q<sizeof(cityChestSeeds)/sizeof(*cityChestSeeds);q++)
                    if(pos.x==cityChestSeeds[q].x && pos.y==cityChestSeeds[q].y && pos.z==cityChestSeeds[q].z)
                        observedMatches[q]++;
            }
        }
    }
    CHECK(chestCount==29 && openedMatch==1);
    for(size_t i=0;i<sizeof(cityChestSeeds)/sizeof(*cityChestSeeds);i++)
        CHECK(observedMatches[i]==(cityChestSeeds[i].x==-2046 ? 0 : 1));
    return 0;
}

static int testReferenceCandidates(void)
{
    for (size_t i = 0; i < sizeof(candidateFixtures) / sizeof(*candidateFixtures); i++)
    {
        uint64_t hash = UINT64_C(14695981039346656037);
        BedrockStructureConfig c;
        CHECK(getBedrockStructureConfig(MCBE_1_18_30,
            candidateFixtures[i].type, &c) == BEDROCK_OK);
        for (int z = -4; z <= 4; z++)
        {
            for (int x = -4; x <= 4; x++)
            {
                Pos p = {123, 456};
                int status = getBedrockStructureCandidate(MCBE_1_18_30,
                    candidateFixtures[i].type, candidateFixtures[i].seed, x, z, &p);
                CHECK(status == BEDROCK_OK || status == BEDROCK_NO_CANDIDATE);
                int ok = status == BEDROCK_OK;
                hash = mix(hash, ok);
                if (ok)
                {
                    CHECK(p.x % 16 == 0 && p.z % 16 == 0);
                    CHECK(p.x / 16 >= x * c.spacing);
                    CHECK(p.x / 16 < x * c.spacing + c.spacing - c.separation);
                    CHECK(p.z / 16 >= z * c.spacing);
                    CHECK(p.z / 16 < z * c.spacing + c.spacing - c.separation);
                    hash = mix(hash, (uint32_t)p.x);
                    hash = mix(hash, (uint32_t)p.z);
                }
                else
                    CHECK(p.x == 123 && p.z == 456);
            }
        }
        if (hash != candidateFixtures[i].hash)
        {
            fprintf(stderr, "type=%d seed=%" PRIu64 " got=%016" PRIx64
                " expected=%016" PRIx64 "\n", candidateFixtures[i].type,
                candidateFixtures[i].seed, hash, candidateFixtures[i].hash);
            return 1;
        }
    }
    return 0;
}

static int testSlimeChunks(void)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (int z = -64; z <= 64; z++)
        for (int x = -64; x <= 64; x++)
            hash = mix(hash, isBedrockSlimeChunk(x, z));
    CHECK(hash == slimeFixtureHash);
    for (size_t i = 0; i < sizeof(slimeFixtures) / sizeof(*slimeFixtures); i++)
        CHECK(isBedrockSlimeChunk(slimeFixtures[i].x, slimeFixtures[i].z)
            == slimeFixtures[i].slime);
    return 0;
}

static int testErrorsAndSelection(void)
{
    Pos p = {123, 456};
    BedrockStructureConfig city;
    CHECK(getBedrockStructureConfig(MCBE_1_19_0, Ancient_City, &city) == BEDROCK_OK);
    CHECK(city.salt == 20083232 && city.spacing == 24 && city.separation == 8);
    CHECK(city.spread == BEDROCK_SPREAD_TRIANGULAR);
    CHECK(getBedrockStructureCandidate(MCBE_1_19_0, Ancient_City, 0, -1, 0, &p) == BEDROCK_OK);
    CHECK(p.x >= -384 && p.x < -128 && p.z >= 0 && p.z < 256);
    /* User's 1.19.0.5 seed-1 /locate observation: -1752, -1832.
     * The locator reports the chunk center; this API reports its origin. */
    CHECK(getBedrockStructureCandidate(MCBE_1_19_0, Ancient_City, 1, -5, -5, &p) == BEDROCK_OK);
    CHECK(p.x == -1760 && p.z == -1840);
    BedrockAncientCityStart cityStart;
    CHECK(getBedrockAncientCityStartModel(MCBE_1_19_0,1,-5,-5,&cityStart)==BEDROCK_OK);
    CHECK(cityStart.candidate.x == -1760 && cityStart.candidate.z == -1840);
    CHECK(cityStart.rotation == 3 && cityStart.center == 1);
    CHECK(getBedrockStructureCandidate(MCBE_1_19_0, Village, 0, 0, 0, &p) == BEDROCK_UNSUPPORTED);
    p = (Pos){123, 456};
    CHECK(getBedrockStructureCandidate(MC_1_18_2, Village, 0, 0, 0, &p)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village, 0, 0, 0, NULL)
        == BEDROCK_INVALID_ARGUMENT);
    const int unsupported[] = {Stronghold, Mineshaft, Ancient_City,
        Trail_Ruins, Trial_Chambers, End_Gateway, -1, FEATURE_NUM};
    for (size_t i = 0; i < sizeof(unsupported) / sizeof(*unsupported); i++)
        CHECK(getBedrockStructureCandidate(MCBE_1_18_30,
            unsupported[i], 0, 0, 0, &p) == BEDROCK_UNSUPPORTED);
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village, 0, INT_MAX, 0, &p)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village, 0, 0, INT_MIN, &p)
        == BEDROCK_INVALID_ARGUMENT);
    CHECK(p.x == 123 && p.z == 456);

    BedrockStructureConfig c;
    memset(&c, 0xa5, sizeof(c));
    unsigned char saved[sizeof(c)];
    memcpy(saved, &c, sizeof(c));
    CHECK(getBedrockStructureConfig(MCBE_1_18_30, Stronghold, &c) == BEDROCK_UNSUPPORTED);
    CHECK(memcmp(saved, &c, sizeof(c)) == 0);
    CHECK(getBedrockStructureConfig(MCBE_UNDEF, Village, &c) == BEDROCK_INVALID_ARGUMENT);
    CHECK(memcmp(saved, &c, sizeof(c)) == 0);
    CHECK(getBedrockStructureConfig(MCBE_1_18_30, Village, NULL) == BEDROCK_INVALID_ARGUMENT);

    // Exactly one selection per Nether region, with no biome claim.
    for (int x = -20; x <= 20; x++)
    {
        Pos fortress, bastion;
        int f = getBedrockStructureCandidate(MCBE_1_18_30, Fortress, 1, x, -x, &fortress);
        int b = getBedrockStructureCandidate(MCBE_1_18_30, Bastion, 1, x, -x, &bastion);
        CHECK((f == BEDROCK_OK && b == BEDROCK_NO_CANDIDATE)
            || (b == BEDROCK_OK && f == BEDROCK_NO_CANDIDATE));
    }
    // These legacy structures use only low 32 bits for their candidates.
    Pos a, b;
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village, 1, -2, 3, &a) == BEDROCK_OK);
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village,
        UINT64_C(0x8000000100000001), -2, 3, &b) == BEDROCK_OK);
    CHECK(a.x == b.x && a.z == b.z);

    uint64_t java, expected;
    setSeed(&java, 1234);
    expected = java;
    isBedrockSlimeChunk(0, 0);
    CHECK(getBedrockStructureCandidate(MCBE_1_18_30, Village, 1, 0, 0, &p) == BEDROCK_OK);
    CHECK(nextLong(&java) == nextLong(&expected));
    return 0;
}

int main(void)
{
    CHECK(testAncientCityBiome() == 0);
    CHECK(testAncientCityPieces() == 0);
    CHECK(testReferenceCandidates() == 0);
    CHECK(testSlimeChunks() == 0);
    CHECK(testErrorsAndSelection() == 0);
    puts("Bedrock candidate and slime checks passed (reference parity, not game validation).");
    return 0;
}
