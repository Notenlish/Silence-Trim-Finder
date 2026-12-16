# cubiomes

Cubiomes is a standalone library, written in C, that mimics the biome and feature generation of Minecraft Java Edition.
It is intended as a powerful tool to devise very fast, custom seed-finding applications and large-scale map viewers with minimal memory usage.

## Relationship to upstream

This project is an active fork of [Cubiomes by Cubitect](https://github.com/Cubitect/cubiomes). I will add features to it as I need them. Some of the features I have added, I have also opened PRs for. Others are outside the scope of Cubiomes as indicated by Cubitect. For example, he has said that things like chest loot are not within Cubiomes' scope. These features will just be maintained in this repository. You can see all my PRs [here](https://github.com/Cubitect/cubiomes/issues?q=is%3Apr%20author%3Axpple).

Below is a list of all the major additions:

- Ore generation (1.13+).
- Ore vein generation (1.18+).
- Stronghold generation (1.8+).
- Structure loot support (1.13+). At the time of writing, the following structures are supported: Bastions (limited), Buried Treasures, Desert Pyramids, End Cities, Igloos, Jungle Temples, Nether Fortresses, Pillager Outposts, Ruined Portals (OW/NE), Shipwrecks and Strongholds.
- Fast Xoroshiro128++ state advancement.
- Canyon/cave carvers (1.13+).
- Terrain generation (1.18+).
- Various bug fixes.

## Edition and release selection

The existing APIs, including `setupGenerator()` and `MCVersion`, select Java
Edition. An additive API accepts an explicit edition and release:

```C
WorldgenVersion version = {MC_EDITION_JAVA, MC_1_18_2};
Generator g;
int status = setupGeneratorForVersion(&g, version, 0);
if (status == GENERATOR_OK)
    applySeed(&g, DIM_OVERWORLD, 262);
```

Bedrock releases have separate identifiers. Selecting
`{MC_EDITION_BEDROCK, MCBE_1_18_30}` currently returns
`GENERATOR_UNSUPPORTED`: this API takes the Java `Generator` type. Use the
separate `BedrockGenerator` API below for Bedrock biomes. Unknown editions/releases
and a null generator return
`GENERATOR_INVALID_ARGUMENT`. A failed setup leaves the generator unchanged;
check the status before using it. `MC_1_18` remains a Java alias for
`MC_1_18_2`.

Bedrock 1.19.0, 1.20.0, 1.21.0, 1.21.90, 1.21.130, 1.26.10, 1.26.30 and
1.26.50 support is
experimental and limited to ancient cities and their loot. `getBedrockStructureCandidate()` gives a regional
candidate; `getBedrockAncientCityStartModel()`,
`getBedrockAncientCityPiecesModel()` and
`getBedrockAncientCityChestsModel()` model the start, layout and chest
positions. The layout adapts the [cubiomes-bedrock reference](https://github.com/FragrantResult186/cubiomes-bedrock)
with native-audited release pools: 1.19.0.5 uses 19 main structures entries
with camps separate, while 1.20.0.1, 1.21.0.3, 1.21.90.3, 1.21.130.4,
1.26.10.4, 1.26.30.5 and 1.26.50.4 keep the three camps in the 22-entry main
pool. Observed chest positions agree in four full
1.19 seed-1 cities, two saved chests of a fifth, all 15 saved 1.20 seed-1
chests and all 16 saved 1.21.0.3 seed-1 chests, each including the opened
silence-trim chest at `(-1741,-44,-1928)`. In a seed-6754 1.21.90.3 world, the
opened silence-trim chest at `(10460,-47,2937)` and seven other saved chests
match the modeled city. In a seed-89 1.21.130.4 world, the opened silence chest
at saved coordinate `(-5936,-44,-2394)` and four saved chest seeds match the
modeled city layout. In a seed-45 1.26.10.4 world, the opened silence chest at
`(-4790,-49,-7262)` and ten other saved chest positions match the modeled city.
In a seed-98 1.26.30.5 world, 18 saved/opened chest positions match the modeled
city layout in region `(11,9)`. In a seed-14 1.26.50.4 world, 22 saved/opened
chest positions match the modeled city layout in region `(-13,4)`.
Broader seed, terrain and biome parity remain unverified. A candidate or modeled chest is not a guarantee of generation.

`checkBedrockAncientCityBiomeBlockModel()` accepts a caller-provided 1.19 biome
source. `BedrockAncientCityClimateModel` and
`estimateBedrockAncientCityCandidateBiomeModel()` provide an experimental
alternative using a partial native climate certificate and a 1.18-derived
fallback. The estimate assumes default settings and no cache or blending
override; it is not a reliable city viability check. `bedrock_noise.h` documents
the underlying climate, lattice and certificate functions.

`bedrock_loot.h` exposes the 1.19, 1.20, 1.21.0, 1.21.90, 1.21.130, 1.26.10,
1.26.30 and 1.26.50 ancient-city and ice-box loot tables (1.21.130 uses the
same override as 1.21.90; 1.26.30 and 1.26.50 use the 1.26.10 table). 1.26.10,
1.26.30 and 1.26.50 remove `name_tag`, leaving 27 pool-0 entries with total
weight 84 and shifting the special-function entry indices by one. 1.26.30+
consumes the pool rolls range draw before the default zero `bonus_rolls` float
draw; earlier releases consume the float first. 1.20+ share a one-roll trim pool (weight 75 empty, 4 ward,
1 silence smithing template). 1.21.90 changes the old saddle roll to 1-5
leather and the fixed potion data function to draw-free `set_potion`
(`strong_regeneration`, still saved as damage 30). 1.21+ consumes the
available-slot shuffle and finalized-item shuffle from the continuing main
loot RNG (slot shuffle before splitting, item shuffle after), while earlier
releases reseed each shuffle from the loot seed.
`generateBedrockAncientCityLootModel()`
uses an explicitly positioned RNG; `generateBedrockAncientCityInventoryModel()`
models an empty chest from an explicit saved loot seed. Both handle the
observed ice-box stew effects, potions, Swift Sneak and the 1.20 trim pool.
The partial inventory model continues past leggings, diamond hoes and
random-enchant books, marking their actual enchantments and possible book
conversion unresolved because the game uses a separate non-deterministic TLS
RNG state. The opened 1.20 silence-trim chest matches all 23 occupied slots
from its inferred first chunk-population draw; the opened 1.21 silence-trim
chest matches all 15 occupied slots from its first chunk-population draw, and
a second opened 1.21 chest matches all 15 of its slots too. The 1.21.90
silence chest matches all 9 occupied slots using its also-saved seed
`1922664298`, and a leather/potion chest matches all 10 of its slots. The
1.21.130 silence chest at `(-5936,-44,-2394)` matches all 7 of its slots with
first population draw `1432476071`. The 1.26.10 silence chest at
`(-4790,-49,-7262)` matches all 13 of its slots using its saved seed
`695717252`. In 1.26.30, the opened target chest at `(4417,-49,3488)` matches
all 13 observed slots from population offset 509 seed `634118995`; its
unopened seed record was not retained, and the roll-order correction explains
the match. In 1.26.50, the opened target chest at `(-4852,-47,1660)` matches all
18 observed slots from chunk `(-304,103)` population offset 1 seed
`1830499872`; its chunk's earlier city chest retains offset-0 seed `325051378`.

For example, the following estimates a candidate and generates the inventory
for an independently known ice-box loot seed:

```c
#include <stdio.h>
#include "bedrock_noise.h"
#include "bedrock_loot.h"

int main(void)
{
    BedrockAncientCityClimateModel climate;
    BedrockAncientCityCandidateEstimate candidate;
    BedrockLootInventory inventory;
    if (initBedrockAncientCityClimateModel(MCBE_1_19_0, &climate, 1) == BEDROCK_OK &&
        estimateBedrockAncientCityCandidateBiomeModel(&climate, -5, -5, &candidate) == BEDROCK_OK)
        printf("Candidate %d, %d; estimated Deep Dark: %d\n",
               candidate.candidate.x, candidate.candidate.z, candidate.deepDark);
    if (generateBedrockAncientCityInventoryModel(MCBE_1_19_0,
            BEDROCK_ANCIENT_CITY_ICE_BOX, 177918990, &inventory) == BEDROCK_OK)
        printf("Occupied slots: %zu\n", inventory.occupiedSlots);
    return 0;
}
```

`bedrock_ancient_city.h` adds a bounded area search,
`findBedrockAncientCityChestsModel()`, returning candidate start/rotation/center
metadata, the experimental Deep Dark estimate certificate and modeled chest
predictions for every candidate whose chunk origin lies in an inclusive block
rectangle. It accepts 1.19.0, 1.20.0, 1.21.0, 1.21.90, 1.21.130, 1.26.10,
1.26.30 or 1.26.50 and can optionally require the experimental Deep Dark
estimate or a proven climate certificate. It still does
not model biome cache/blending, terrain, block placement, overlapping
structures or loot seeds.

`getBedrockAncientCityChestSeedModel()` requires an **explicit number of prior
draws** from the chunk's shared population stream. The city chest list's
`earlierCityChests` is not that number: mineshafts and other world generation
can consume hundreds of earlier draws. Automatic world-to-chest seed and loot
prediction are not implemented. The game's enchantment thread-local RNG is
seeded lazily from `std::random_device`, so enchantment results are not
deterministic from the world or loot seed. See [the ancient-city notes](docs/bedrock-ancient-city.md)
for observations, reproducible audits and remaining limitations.

Bedrock 1.18.30 default biomes in all three dimensions are available at scales 1, 4, 16, 64 and 256
through `bedrock.h`:

```C
BedrockGenerator g;
int biome;
if (setupBedrockGenerator(&g, MCBE_1_18_30, 0) == BEDROCK_OK &&
    applyBedrockSeed(&g, DIM_OVERWORLD, 1) == BEDROCK_OK &&
    getBedrockBiomeAt(&g, 1, 0, 63, 0, &biome) == BEDROCK_OK)
    printf("Biome: %d\n", biome);
```

Shipwreck work is available through `bedrock_shipwreck.h` and `bedrock_loot.h`:
20 installed-template metadata records, explicit template/rotation/origin bounds
and chest geometry, all three 1.18.30 loot-table definitions, and an experimental
loot model accepting an independent `BedrockRandom`, plus an empty-chest
inventory model from an explicit saved loot seed. The corrected RNG consumption
and slot pipeline match all 27 slots of one opened 1.18.30 game chest. This does **not**
yet predict variants or chest loot from the world seed. Supply loot and stew
variants are modeled, but a roll selecting enchanted armor returns `UNSUPPORTED`
without changing output or RNG. Map-chest items and slots are modeled, with a
non-NULL `mapDestination` marking unresolved exploration-map targets and NBT.
One map chest now matches all 27 saved slots (including empty slots); supply
inventories still need game verification. Map target search, map
NBT, enchantments and world-to-chest seeding remain unimplemented.
Native template choice, wood-palette/provisional-chest-seed draws, and
chest-marker chance/seed draws are exposed as separate experimental stages from
explicit placement RNG states. The template RNG stage requires a caller-supplied
count of seedless chests actually placed. Beach choice
excludes upside-down templates; supply/treasure markers can remove their chests.
`getBedrockStructurePopulationSeedModel` derives the initial shared Overworld
structure stream seed from the low 32 world-seed bits. Earlier intersecting
structures can consume that stream before a shipwreck; their draw counts are
not predicted, so this still does not derive shipwreck/chest state end to end.
Native marker-container traversal is also modeled from an explicit insertion
list; template-loader insertion order and placement filtering remain unresolved.
See [shipwreck implementation and evidence](docs/bedrock-shipwreck-loot.md).

`bedrock_mineshaft.h` adds explicit-input normal-mineshaft height adjustment,
height rejection, support RNG and rail-corridor RNG stages. Callers supply
construction state/bounds or placement-time environment/population state.
`buildBedrockMineshaftLayoutModel` constructs normal piece layouts from an
explicit construction RNG, including collision checks, piece order and flags.
`getBedrockMineshaftStartModel` derives RNG start eligibility and construction
state from the world seed. Normal/mesa classification, placement-time state
and general earlier-structure population consumption remain unresolved.
See [mineshaft stage evidence and limits](docs/bedrock-mineshafts.md).

`bedrock_stronghold.h` adds an explicit-input stronghold layout attempt,
including native height adjustment, branch variants, doorway rolls and chest
attempt coordinates. `buildBedrockSelectedStrongholdLayoutModel` derives setup
from a world seed at an already selected chunk with initialized eligibility.
Population RNG stages cover all thirteen stronghold piece types, including
conditional chest seeds, stone details, webs, torches and portal-eye rolls.
Cold eligibility's native scan/RNG schedule is available with an explicit
village-acceptance callback. Native village biome/height acceptance and general
placement-time state remain unresolved.
`checkBedrockVillageBiomeVolumeModel` implements the native 3D village sample
footprint using the backend's biome model and caller-supplied height/bounds.
`getBedrockVillageHeightFromTerrainModel` implements the native fallback height
scan from an explicit final native terrain offset/factor pair.
`estimateBedrockVillageHeight` and
`initializeBedrockStrongholdEligibilityEstimate` connect these stages to a
seeded world using native-derived climate initialization and float spline math.
Height caches, blending and full world parity remain unverified.
`bedrock_noise.h` supplies native-derived float32 noise math from initialized
noise objects; the village-height estimate uses it. Explicit-stream Perlin and
default seeded climate constructors are also available. Public Overworld biome
queries and the native village footprint use this climate and default tree; see
[noise construction evidence](docs/bedrock-noise.md).
`sampleBedrockClimatePointModel` exposes native-derived block-point climate
inputs, including the native block-Y depth and float quantization. The native
biome classifier uses the audited 7,578-entry default table and mapped biome IDs.
An explicit-tree native classifier lookup model covers seven-axis distances
and cached ties. A portable native ordering model covers midpoint keys and
introsort/heap ties. The complete constructed tree has independent model checks.
The estimate also uses native float Hermite evaluation, including exact-knot
selection. The factor and default offset graphs have independent
native-transcribed fixture coverage, including Bedrock's offset-constructor
float constants and operation order.
See [stronghold construction evidence](docs/bedrock-strongholds.md).

`genBedrockBiomes()` fills a caller-owned array for a `Range`, with an explicit
output capacity. Biome IDs use this library's normalized `BiomeID` values.
Scale 1 uses block coordinates. At all other scales, Y remains in quart units;
X/Z use the selected horizontal map scale. Coarse maps sample Overworld cell
centers and Nether cell corners, retaining exact shifted biome sampling.
Point and volume queries agree; a coarse cell is a sample, not a majority vote.
Scaled X/Z must fit the coordinate limits documented in `bedrock.h`.
Overworld queries use native block positions without Java Voronoi zoom and
require mapped X/Z within +/-30,000,000 blocks. Broad direct game parity remains
unverified; structure-area/search geometry and terrain estimates retain
documented reference approximations, using native Overworld biome classification.
Nonzero generator flags are
unsupported. Initialize each `BedrockGenerator`
at its final address and do not copy it, because it contains internal pointers.
Use `applyBedrockSeed(&g, DIM_NETHER, seed)` to select the Nether; the same
point/volume APIs then query Nether biomes. Switching back to `DIM_OVERWORLD`
reinitializes that dimension with the supplied seed.
Use `DIM_END` for the End: every biome query returns `the_end`.
`End_City` candidates include the central-radius exclusion. Default viability
leaves terrain pending; `BEDROCK_VIABILITY_USE_ESTIMATES` adds the reference's
highlands/midlands terrain-region filter, marked `BEDROCK_CHECK_END_REGION`
and approximate. `getBedrockEndTerrainRegion()` exposes that model separately
from actual biomes, within +/-16,000,000 blocks.
`BEDROCK_VIABILITY_USE_END_HEIGHT` adds a separate four-corner surface-height
estimate within +/-250,000 blocks; combine the flags to apply both filters.
`estimateBedrockEndCityTerrain()` exposes corner heights and rotation directly.
Height results mark `BEDROCK_CHECK_TERRAIN` checked and approximate, with exact
terrain and End-city game verification still pending.

Standalone Bedrock helpers are available through `bedrock.h` for slime chunks
and selected 1.18.30 structure candidates:

```C
Pos p;
int status = getBedrockStructureCandidate(MCBE_1_18_30, Village,
    1, 0, 0, &p); // seed 1, region (0, 0)
if (status == BEDROCK_OK)
    printf("Candidate chunk origin: %d, %d\n", p.x, p.z);
```

`getBedrockStaticStrongholdCandidate()` implements the reference's static
regional stronghold path, returning chunk origins or `BEDROCK_NO_CANDIDATE`.
`findBedrockVillageStrongholds()` returns the first three reference village-linked
positions, in order, with the supporting village's approximate viability checks.
It takes a total search-window budget and writes all three results only on
success; `BEDROCK_SEARCH_LIMIT` means retry with a larger budget. For example:

```C
BedrockVillageStronghold strongholds[3];
int status = findBedrockVillageStrongholds(&g, 10000, strongholds);
if (status == BEDROCK_OK)
    for (int i = 0; i < 3; i++)
        printf("Village-linked candidate: %d, %d\n",
            strongholds[i].candidate.x, strongholds[i].candidate.z);
```

Both paths have reference-code coverage and no in-game verification yet.
`findBedrockStrongholdsInArea()` combines them in an inclusive rectangle of
block coordinates, filtering by candidate chunk origins and merging duplicates:

```C
BedrockStrongholdCandidate area[64];
size_t count;
int status = findBedrockStrongholdsInArea(&g, -10000, -10000, 10000, 10000,
    256, 10000, area, 64, &count); // static-region and village-window budgets
if (status == BEDROCK_OK)
    for (size_t i = 0; i < count; i++)
        printf("Candidate: %d, %d (sources %u)\n",
            area[i].candidate.x, area[i].candidate.z, area[i].sources);
```

Passing `NULL, 0` as the output/capacity counts results. An insufficient buffer
returns `BEDROCK_INSUFFICIENT_CAPACITY` and the required count, leaving the buffer
unchanged. Budget exhaustion preserves both buffer and count. Source flags
identify static and/or village-linked predictions; linked results retain village
diagnostics. `findNearestBedrockStronghold()` ranks the same two paths inside
an inclusive circle, using exact squared horizontal distance to chunk origins:

```C
BedrockStrongholdCandidate nearest;
uint64_t distanceSquared;
int status = findNearestBedrockStronghold(&g, 0, 0, 10000, 256, 10000,
    &nearest, &distanceSquared);
```

Equal distances prefer smaller X, then Z. `BEDROCK_NO_CANDIDATE` means the
completed radius search is empty; `BEDROCK_SEARCH_LIMIT` means the supplied
budgets were insufficient. Both preserve outputs. Generic `Stronghold`
candidate/viability queries remain unsupported. These are model predictions
measured to chunk origins, not `/locate` anchors or generation guarantees.

`getBedrockStructureCandidate()` only computes placement. Filter its results
with the seeded world's viability API:

```C
BedrockStructureViability v;
if (checkBedrockStructureViability(&g, Village, 152, 808, &v) == BEDROCK_OK &&
    v.state == BEDROCK_VIABILITY_POSSIBLE)
    printf("Candidate passed available checks; pending mask: %u\n", v.pending);
```

The result reports applied, failed, approximate, and pending checks. It covers
Overworld biome rules, surrounding biome areas, and monument exclusions for
shipwrecks/ocean ruins. Terrain checks remain pending for all types, and
the default mode leaves mansion height-dependent biome checks pending. Area rules use the
reference's horizontal-plane approximation; inspect `approximate` even when a
candidate is rejected. Passing these checks does not guarantee a structure.

In a Nether-seeded world the viability API also accepts `Fortress`, `Bastion`,
and `Ruined_Portal_N`. It checks region selection and uses the rotated bastion
starting-piece center to reject basalt deltas. Structure types from the wrong
dimension return `BEDROCK_UNSUPPORTED`.

To enable the reference's mansion-height and pyramid-footprint estimates:

```C
Pos mansion;
int status = getBedrockStructureCandidate(g.release, Mansion, g.seed, 0, 0, &mansion);
if (status == BEDROCK_OK)
    status = checkBedrockStructureViabilityWithOptions(&g, Mansion,
        mansion.x, mansion.z, BEDROCK_VIABILITY_USE_ESTIMATES, &v);
```

This mode can reject candidates using approximate checks. It keeps exact
terrain pending; check `approximate` and `pending` when interpreting results.
`estimateBedrockSurfaceHeight()` and `estimateBedrockStructureTerrain()` also
expose the underlying estimates independently. The default API is unchanged.

These helpers match a pinned reference implementation, with limited
client observations so far. See [Bedrock backend progress](docs/bedrock-reference.md)
for supported types, RNG details, fixture provenance, and client test commands.

To build and run the automated tests:

```sh
cmake -S . -B build -DCUBIOMES_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Java bindings
I have set up the automatic creation of Java bindings based on commits to the master branch. See the [java-bindings](https://github.com/xpple/cubiomes/tree/java-bindings) branch for more information.

#### Cubiomes-Viewer

If you want to get started without coding, there is now also a [graphical application](https://github.com/Cubitect/cubiomes-viewer) based on this library.


#### Audience

You should be familiar with the C programming language. A basic understanding of the Minecraft biome generation process would also be helpful.


## Getting Started

This section is meant to give you a quick starting point with small example programs if you want to use this library to find your own biome-dependent features.


### Biome Generator

Let's create a simple program called `find_biome_at.c` which tests seeds for a Mushroom Fields biome at a predefined location.

```C
// check the biome at a block position
#include "generator.h"
#include <stdio.h>

int main()
{
    // Set up a biome generator that reflects the biome generation of
    // Minecraft 1.18.
    Generator g;
    setupGenerator(&g, MC_1_18, 0);

    // Seeds are internally represented as unsigned 64-bit integers.
    uint64_t seed;
    for (seed = 0; ; seed++)
    {
        // Apply the seed to the generator for the Overworld dimension.
        applySeed(&g, DIM_OVERWORLD, seed);

        // To get the biome at a single block position, we can use getBiomeAt().
        int scale = 1; // scale=1: block coordinates, scale=4: biome coordinates
        int x = 0, y = 63, z = 0;
        int biomeID = getBiomeAt(&g, scale, x, y, z);
        if (biomeID == mushroom_fields)
        {
            printf("Seed %" PRId64 " has a Mushroom Fields biome at "
                "block position (%d, %d).\n", (int64_t) seed, x, z);
            break;
        }
    }

    return 0;
}
```

You can compile this code either by directly adding a target to the makefile via
```
$ cd cubiomes
$ make
```
...or you can compile and link to a cubiomes archive using either of the following commands.
```
$ gcc find_biome_at.c libcubiomes.a -fwrapv -lm   # static
$ gcc find_biome_at.c -L. -lcubiomes -fwrapv -lm  # dynamic
```
Both commands assume that your source code is saved as `find_biome_at.c` in the cubiomes working directory. If your makefile is configured to use pthreads, you may also need to add the `-lpthread` option for the compiler.
The option `-fwrapv` enforces two's complement for signed integer overflow, which is otherwise undefined behavior. It is not really necessary for this example, but it is a common pitfall when dealing with code that emulates the behavior of Java.
Running the program should output:
```
$ ./a.out
Seed 262 has a Mushroom Fields biome at block position (0, 0).
```

### Biome Generation in a Range

We can also generate biomes for an area or volume using `genBiomes()`. This will utilize whatever optimizations are available for the generator, which can be much faster than generating each position individually. (The layered generators for versions up to 1.17 will benefit significantly more from this than the noise-based ones.)

Before we can generate the biomes for an area or volume, we need to define the bounds with a `Range` structure and allocate the necessary buffer using `allocCache()`. The `Range` is described by a scale, position, and size, where each cell inside the `Range` represents an amount of `scale` blocks in the horizontal axes. The vertical direction is treated separately and always follows the biome coordinate scaling of 1:4, except for when `scale == 1`, in which case the vertical scaling is also 1:1.

The only supported values for `scale` are 1, 4, 16, 64, and (for the Overworld) 256. For versions up to 1.17, the scale is matched to an appropriate biome layer and will influence the biomes that can generate.

```C
// generate an image of the world
#include "generator.h"
#include "util.h"

int main()
{
    Generator g;
    setupGenerator(&g, MC_1_18, LARGE_BIOMES);

    uint64_t seed = 123LL;
    applySeed(&g, DIM_OVERWORLD, seed);

    Range r;
    // 1:16, a.k.a. horizontal chunk scaling
    r.scale = 16;
    // Define the position and size for a horizontal area:
    r.x = -60, r.z = -60;   // position (x,z)
    r.sx = 120, r.sz = 120; // size (width,height)
    // Set the vertical range as a plane near sea level at scale 1:4.
    r.y = 15, r.sy = 1;

    // Allocate the necessary cache for this range.
    int *biomeIds = allocCache(&g, r);

    // Generate the area inside biomeIds, indexed as:
    // biomeIds[i_y*r.sx*r.sz + i_z*r.sx + i_x]
    // where (i_x, i_y, i_z) is a position relative to the range cuboid.
    genBiomes(&g, biomeIds, r);

    // Map the biomes to an image buffer, with 4 pixels per biome cell.
    int pix4cell = 4;
    int imgWidth = pix4cell*r.sx, imgHeight = pix4cell*r.sz;
    unsigned char biomeColors[256][3];
    initBiomeColors(biomeColors);
    unsigned char *rgb = (unsigned char *) malloc(3*imgWidth*imgHeight);
    biomesToImage(rgb, biomeColors, biomeIds, r.sx, r.sz, pix4cell, 2);

    // Save the RGB buffer to a PPM image file.
    savePPM("map.ppm", rgb, imgWidth, imgHeight);

    // Clean up.
    free(biomeIds);
    free(rgb);

    return 0;
}
```


### Structure Generation

The generation of structures can usually be regarded as a two-stage process: generation attempts and biome checks. For most structures, Minecraft divides the world into a grid of regions (usually 32x32 chunks) and performs one generation attempt in each. We can use `getStructurePos()` to get the position of such a generation attempt, and then test whether a structure will actually generate there with `isViableStructurePos()`; however, this is more expensive to compute (requiring many microseconds instead of nanoseconds).

Note: some structures (in particular desert pyramids, jungle temples, and woodland mansions) in 1.18 no longer depend solely on the biomes and can also fail to generate based on the surface height near the generation attempt. Unfortunately, cubiomes does not provide block-level world generation and cannot check for this, and may therefore yield false positive positions. Support for an approximation of the surface height might be added in the future to improve accuracy.


```C
// find a seed with a certain structure at the origin chunk
#include "finders.h"
#include <stdio.h>

int main()
{
    int structType = Outpost;
    int mc = MC_1_18;

    Generator g;
    setupGenerator(&g, mc, 0);

    uint64_t lower48;
    for (lower48 = 0; ; lower48++)
    {
        // The structure position depends only on the region coordinates and
        // the lower 48-bits of the world seed.
        Pos p;
        if (!getStructurePos(structType, mc, lower48, 0, 0, &p))
            continue;

        // Look for a seed with the structure at the origin chunk.
        if (p.x >= 16 || p.z >= 16)
            continue;

        // Look for a full 64-bit seed with viable biomes.
        uint64_t upper16;
        for (upper16 = 0; upper16 < 0x10000; upper16++)
        {
            uint64_t seed = lower48 | (upper16 << 48);
            applySeed(&g, DIM_OVERWORLD, seed);
            if (isViableStructurePos(structType, &g, p.x, p.z, 0))
            {
                printf("Seed %" PRId64 " has a Pillager Outpost at (%d, %d).\n",
                    (int64_t) seed, p.x, p.z);
                return 0;
            }
        }
    }
}
```

#### Quad-Witch-Huts

A commonly desired feature is Quad-Witch-Huts or similar multi-structure clusters. To test for these types of seeds, we can look a little deeper into how the generation attempts are determined. Notice that the positions depend only on the structure type, region coordinates, and the lower 48 bits of the seed. Also, once we have found a seed with the desired generation attempts, we can move them around by transforming the 48-bit seed using `moveStructure()`. This means there is a set of seed bases that can function as a starting point to generate all other seeds with similar structure placement.

The function `searchAll48()` can be used to find a complete set of 48-bit seed bases for a custom criterion. Given that in general, it can take a very long time to check all 2^48 seeds (days or weeks), the function provides some functionality to save the results to disk which can be loaded again using `loadSavedSeeds()`. Luckily, it is possible in some cases to reduce the search space even further: for Swamp Huts and structures with a similar structure configuration, there are only a handful of constellations where the structures are close enough together to run simultaneously. Conveniently, these constellations differ uniquely at the lower 20 bits. (This is hard to prove, or at least I haven't found a rigorous proof that doesn't rely on brute forcing.) By specifying a list of lower 20-bit values, we can reduce the search space to the order of 2^28, which can be checked in a reasonable amount of time.


```C
// find seeds with a quad-witch-hut about the origin
#include "quadbase.h"
#include <stdio.h>

int check(uint64_t s48, void *data)
{
    const StructureConfig sconf = *(const StructureConfig*) data;
    return isQuadBase(sconf, s48 - sconf.salt, 128);
}

int main()
{
    int styp = Swamp_Hut;
    int mc = MC_1_18;
    uint64_t basecnt = 0;
    uint64_t *bases = NULL;
    int threads = 8;
    Generator g;

    StructureConfig sconf;
    getStructureConfig(styp, mc, &sconf);

    printf("Preparing seed bases...\n");
    // Get all 48-bit quad-witch-hut bases, but consider only the best 20-bit
    // constellations where the structures are the closest together.
    int err = searchAll48(&bases, &basecnt, NULL, threads,
        low20QuadIdeal, 20, check, &sconf);

    if (err || !bases)
    {
        printf("Failed to generate seed bases.\n");
        exit(1);
    }

    setupGenerator(&g, mc, 0);

    uint64_t i;
    for (i = 0; i < basecnt; i++)
    {
        // The quad bases by themselves have structures in regions (0,0)-(1,1)
        // so we can move them by -1 regions to have them around the origin.
        uint64_t s48 = moveStructure(bases[i] - sconf.salt, -1, -1);

        Pos pos[4];
        getStructurePos(styp, mc, s48, -1, -1, &pos[0]);
        getStructurePos(styp, mc, s48, -1,  0, &pos[1]);
        getStructurePos(styp, mc, s48,  0, -1, &pos[2]);
        getStructurePos(styp, mc, s48,  0,  0, &pos[3]);

        uint64_t high;
        for (high = 0; high < 0x10000; high++)
        {
            uint64_t seed = s48 | (high << 48);
            applySeed(&g, DIM_OVERWORLD, seed);

            if (isViableStructurePos(styp, &g, pos[0].x, pos[0].z, 0) &&
                isViableStructurePos(styp, &g, pos[1].x, pos[1].z, 0) &&
                isViableStructurePos(styp, &g, pos[2].x, pos[2].z, 0) &&
                isViableStructurePos(styp, &g, pos[3].x, pos[3].z, 0))
            {
                printf("%" PRId64 "\n", (int64_t) seed);
            }
        }
    }

    free(bases);
    return 0;
}
```

#### Strongholds and Spawn

Strongholds, as well as the world spawn point, actually search until they find a suitable location, rather than checking a single spot like most other structures. This causes them to be particularly performance expensive to find. Furthermore, the positions of strongholds have to be generated in a certain order, which can be done in iteratively with `initFirstStronghold()` and `nextStronghold()`. For the world spawn, the generation starts with a search for a suitable biome near the origin and will continue until a grass or podzol block is found. There is no reliable way to check actual blocks, so the search relies on a statistic, matching grass presence to biomes. Alternatively, we can simply use `estimateSpawn()` and terminate the search after the first biome check under the assumption that grass is nearby.


```C
// find spawn and the first N strongholds
#include "finders.h"
#include <stdio.h>

int main()
{
    int mc = MC_1_18;
    uint64_t seed = 3055141959546LL;

    // Only the first stronghold has a position that can be estimated
    // (+/-112 blocks) without biome check.
    StrongholdIter sh;
    Pos pos = initFirstStronghold(&sh, mc, seed);

    printf("Seed: %" PRId64 "\n", (int64_t) seed);
    printf("Estimated position of first stronghold: (%d, %d)\n", pos.x, pos.z);

    Generator g;
    setupGenerator(&g, mc, 0);
    applySeed(&g, DIM_OVERWORLD, seed);

    pos = getSpawn(&g);
    printf("Spawn: (%d, %d)\n", pos.x, pos.z);

    int i, N = 12;
    for (i = 1; i <= N; i++)
    {
        if (nextStronghold(&sh, &g) <= 0)
            break;
        printf("Stronghold #%-3d: (%6d, %6d)\n", i, sh.pos.x, sh.pos.z);
    }

    return 0;
}
```





