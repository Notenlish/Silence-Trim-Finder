# Bedrock 1.18.30 backend progress

## Reference and provenance

The algorithm reference is [FragrantResult186/cubiomes-bedrock](https://github.com/FragrantResult186/cubiomes-bedrock), pinned to commit
[`294c72ab0392dd818a91d293dbd5774d4874d64b`](https://github.com/FragrantResult186/cubiomes-bedrock/tree/294c72ab0392dd818a91d293dbd5774d4874d64b).
It was downloaded into a temporary directory, not vendored as a dependency.
Its placement rules and constants are adapted under its MIT license, with the
Cubitect copyright notice retained in `bedrock.c` and the project's `LICENSE`.
No Chunkbase-derived code from the earlier Chunkbiomes reference was imported.

`bedrock_rng.c` is an explicit-state implementation of MT19937's 2002
single-word initialization and recurrence, by Makoto Matsumoto and Takuji
Nishimura. Conversion behavior is compared with the pinned fork's `mt.h`
and [rbedrock's implementation](https://github.com/reedacartwright/rbedrock/blob/main/src/random.c).
The published [rbedrock seed-5490 vector](https://reedacartwright.github.io/rbedrock/reference/bedrock_random.html)
is also checked. No third-party MT source file is copied into the project.

## Implemented capabilities

Shipwreck template geometry and loot-table/model progress is tracked in
[the shipwreck implementation notes](bedrock-shipwreck-loot.md). It uses exact
installed 1.18.30.4 assets and read-only closed-world chest observations, rather
than assuming Java's variant or loot rules. Fifteen suites now pass; the loot
model now matches all 27 saved slots of one opened chest after correcting its
RNG consumption and implementing native split/shuffle behavior. Broader loot
verification and world-to-chest seeding remain pending. Supply raw loot and
inventory support now include stew variants, with atomic UNSUPPORTED results
when a roll selects enchanted armor. Supply has independent MT/model checks,
but no opened-game inventory comparison yet.
Map-chest item/slot modeling identifies unresolved exploration-map destinations;
target search and world-owned map NBT remain unimplemented. All 27 slots of one
opened map chest now match independently captured game data, including empty
slots, after normalizing the legacy map ID to filled_map.
Explicit placement-RNG APIs now model native shipwreck template selection and
individual chest-marker presence/seed draws. They do not establish the RNG's
world-seed origin or skip unimplemented terrain/palette/block stages.

| Capability | API | Validation |
| --- | --- | --- |
| MT19937 unsigned and nonnegative integers, bounded integers, floats, doubles, skip | `bedrock_rng.h` | Independent C++ standard engine and published vector |
| Region seed mixing | `bedrockRegionSeed` | Exercised by reference structure fixtures |
| Slime chunks | `isBedrockSlimeChunk` | Reference grid and signed-coordinate extremes |
| Selected 1.18.30 structure candidates | `getBedrockStructureCandidate` | Pinned reference-code fixtures |
| Default 1.18.30 Overworld biomes, block/quart scale | `BedrockGenerator`, `getBedrockBiomeAt`, `genBedrockBiomes` | 80 reference volumes and point/volume comparisons |
| Versioned allowed-biome predicates | `isBedrockStructureBiomeAllowed` | 256 IDs for each of 15 types against reference policies |
| Overworld candidate/biome/area/exclusion filtering | `checkBedrockStructureViability` | 7,128 reference candidate decisions and six client locate positions |
| Optional mansion-height and pyramid terrain estimates | `checkBedrockStructureViabilityWithOptions`, `estimateBedrockSurfaceHeight`, `estimateBedrockStructureTerrain` | 96 height samples, 32 footprint samples, 1,944 combined reference decisions |
| Nether block/quart biomes | `applyBedrockSeed(DIM_NETHER)`, existing point/volume APIs | 8 noise-initialization vectors; 255,904 reference point samples in 80 volumes |
| Nether selected-candidate viability | Existing viability APIs for fortress, bastion, Nether portal | 1,944 reference-composed decisions, including rotated bastion-center biomes |
| Static regional stronghold candidates only | `getBedrockStaticStrongholdCandidate` | 11,560 reference queries in 40 seed/region windows |
| First three village-linked stronghold candidates | `findBedrockVillageStrongholds` | 408 reference positions and attempt counts across 136 seeds; bounded-search and atomic-output checks |
| Combined static/village stronghold area query | `findBedrockStrongholdsInArea` | 126 independently constructed reference unions, including an overlapping placement |
| Nearest combined stronghold candidate within a radius | `findNearestBedrockStronghold` | 180 independently ranked reference unions, including circle boundaries and distance ties |
| Exact coarse biome maps, scales 16/64/256 | Existing biome APIs | 340,272 reference quart samples in 192 volumes; End constant and coordinate-boundary checks |
| End-city candidates and optional region/height filtering | Existing candidate/viability APIs, `getBedrockEndTerrainRegion`, `estimateBedrockEndCityTerrain` | 2,704 candidate/region cases; 296 footprints with 1,184 corner heights |

Candidate types: desert pyramid, jungle temple, swamp hut, igloo, village,
ocean ruin, shipwreck, monument, mansion, outpost, ruined portal, buried
treasure, Nether ruined portal, fortress, bastion, and End city. Fortress and bastion
are alternate selections at a shared region candidate; selecting one is not
a statement about biome viability.

The candidate API returns chunk origins in block coordinates. It normalizes
the reference fork's center/anchor offsets, including its different outpost
convention. It does **not** check biomes, terrain, height, actual structure
existence, interiors, or loot. Unsupported types are reported explicitly.

These APIs accept the exact release `MCBE_1_18_30`. The reference uses an
`MC_1_18` alias rather than a patch-specific implementation, so comparisons
alone do not establish game accuracy for 1.18.30. Reference-generated fixtures
and user-reported client observations are kept in separate test suites.

`setupGeneratorForVersion` still rejects Bedrock with `GENERATOR_UNSUPPORTED`.
That API accepts the existing Java `Generator` type. Bedrock biomes now use a
separate `BedrockGenerator`, avoiding accidental calls to Java-only finders.

### Overworld biome API

Call `setupBedrockGenerator(g, MCBE_1_18_30, 0)` at the object's final address,
then `applyBedrockSeed(g, DIM_OVERWORLD, seed)`. The object stores the Bedrock
release separately from the internal shared biome algorithm revision. It has
internal spline and octave pointers and must not be copied or moved after
setup. It owns no heap allocations and needs no destructor.

Block queries use `scale=1`, with block X/Y/Z. Quart queries use `scale=4`,
with X/Y/Z divided by four (floor division for negative block coordinates).
The result uses this library's normalized `BiomeID`, not Bedrock save IDs.
Point queries return a `BedrockStatus` and write an output ID only on success.

`genBedrockBiomes` accepts a `Range`, output pointer, and output capacity in
ints. The output layout is y,z,x. For nonpositive `sy`, a single plane is
generated. It allocates block-scale Voronoi workspace internally; quart-scale
volumes and point queries require no allocation. Invalid ranges, insufficient
capacity, and allocation failures preserve the output. Coordinate bounds
are documented in `bedrock.h` to protect the shared sampler's integer arithmetic.

Default biome generation in all three dimensions at scales 1, 4, 16, 64 and
256 is enabled. Nonzero flags remain unsupported.

### Coarse biome maps

At scales 16, 64 and 256, X/Z are horizontal map coordinates and Y remains in
quart units. With factor = scale/4, Overworld samples map to quart coordinates
(X*factor + factor/2, Y, Z*factor + factor/2). Nether samples map to
(X*factor, Y, Z*factor), matching the reference's corner convention. The End
returns `the_end` at every scale. Cells are point samples, not majority biomes
or terrain-region classifications.

Every coarse point retains full shifted Overworld biome sampling. No cached
tree traversal, no-shift flag or Nether confidence-radius fill is used; volumes
are independent point loops and need no workspace allocation. This deliberately
differs from the pinned reference's optimized coarse Overworld path. Validation
uses its exact scale-4 queries at the mapped coordinates as the oracle instead.

Let lo = INT_MIN/4+8 and hi = INT_MAX/4-8. Existing coordinate bounds still
apply; coarse horizontal endpoints must additionally satisfy X*factor >= lo
and X*factor+factor/2 <= hi, likewise for Z. These conservative limits apply
in all three dimensions, covering both corner and center sampling. Products
and volume endpoints are checked with widened arithmetic before writing output.
Y uses the original quart limits. Nonpositive Range.sy still normalizes to one.

`tests/bedrock_coarse_reference_export.c`, built against the same external pinned
sources as other exporters, emits `tests/bedrock_coarse_fixtures.h`: 340,272 exact
quart-point biome IDs summarized in 192 volume hashes, across eight seeds,
three scales and both Overworld/Nether dimensions. It separately counts
disagreements with the reference's shortcut coarse point path. Tests cover
point/volume/quart mapping parity, all dimensions' safe coordinate boundaries,
scaled overflow, short-buffer preservation, unchanged generators and End
constant IDs. These fixtures establish reference point parity, not game
verification or parity with shortcut coarse maps.

### Static regional stronghold path

`getBedrockStaticStrongholdCandidate(release, seed, regionX, regionZ, pos)`
implements only the pinned reference's `getStaticStronghold` path for 1.18.30.
The early village-linked sequence is exposed through a separate bounded API
below. Generic `Stronghold` config, candidate and viability queries remain
unsupported; they do not silently select only one placement path. The combined
area and bounded nearest queries below expose both paths.

Static regions span 200 chunks. Let a = regionX*200+100 and b = regionZ*200+100.
The MT seed is low32(seed + 97858791 + a*784295783249 + b*827828252345).
Two bounded draws select chunk offsets in [-50,49] from (a,b), then a single
reference-style float draw must be below 0.25. A rejected draw returns
`BEDROCK_NO_CANDIDATE`. Selected results use block chunk origins, removing the
reference's +4 anchor. No biome, height, layout or existence check is implied.

Coordinate arithmetic is widened before region multiplication. RNG mixing
explicitly wraps to 32 bits; all high seed bits are irrelevant on this path.
If the computed candidate cannot fit `Pos`, the API returns
`BEDROCK_INVALID_ARGUMENT` before evaluating the float gate. Null outputs and
unknown releases are invalid arguments. All non-OK results preserve output.

`tests/bedrock_stronghold_reference_export.c`, compiled with the same external
source recipe as the other exporters, emits `bedrock_stronghold_fixtures.h`.
Its 40 windows cover eight seeds, 17x17 regions per window and five centers,
including +/-600,000 region coordinates. The 11,560 reference decisions check
selection, normalized positions and counts. Tests additionally check high-seed
invariance, signed coordinate extremes, output preservation, and isolation from
Java RNG state. All fifteen suites pass with Windows GCC and Zig/Clang. These are
reference comparisons; Bedrock client verification remains pending.

### First three village-linked strongholds

`findBedrockVillageStrongholds(g, maxAttempts, output)` returns three reference
predictions in sequence order, using a seeded Overworld generator. The caller
provides space for three `BedrockVillageStronghold` records. Each reports a
normalized chunk-origin candidate, its supporting village viability diagnostic,
and the cumulative number of search windows used through that result.

An explicit local MT stream initializes a float angle as 2*PI*nextFloat and a
distance of 40+nextInt(16) chunks. Subsequent state uses a double angle, matching
the reference's float-to-double transition and float constants. At each step,
floor(cos(angle)*distance), floor(sin(angle)*distance) centers a 16x16 chunk
window spanning offsets [-8,+7]. Unique village regions are visited in chunk
X/Z order, and the first candidate passing the existing default village checks
is selected. A success advances angle by 0.6f*PI and distance by eight chunks;
a failure advances angle by 0.25f*PI and distance by four chunks. This reproduces
the reference's modern village search without using Java's ring iterator.

The reference helper's remaining-count return is ambiguous and it permits
additional calls. This API explicitly evaluates only its first three results;
the fourth helper call is not interpreted as an additional supported stronghold.
This is a version-scoped reference model, not a game-verified count guarantee.

`maxAttempts` bounds total search windows across the three results. A zero or
insufficient budget returns the newly appended status `BEDROCK_SEARCH_LIMIT`
and preserves the entire output array, including after partial internal search
progress. Retrying recomputes from the initial state. Invalid/unseeded inputs
return `BEDROCK_INVALID_ARGUMENT`; other dimensions and exhaustion of the safe
biome coordinate domain return `BEDROCK_UNSUPPORTED`. No owned memory or global
RNG state is involved, and the generator is unchanged.

Village horizontal-plane checks remain approximate; terrain and stronghold
layout/portal-room acceptance are not checked. A selected village does not
establish actual structure existence. Unlike static stronghold candidates,
the sequence can depend on high seed bits through Overworld village biomes.

`tests/bedrock_village_stronghold_reference_export.c`, built with the same pinned
external sources as the other exporters, emits
`tests/bedrock_village_stronghold_fixtures.h`. It records the first three results
and cumulative attempt counts for seeds 0..127 plus eight seed bit patterns.
All 408 positions and counts agree on GCC and Zig/Clang. Tests exercise exact
and insufficient budgets, output/generator preservation, deterministic retries,
dimension errors, all quadrants, Java RNG isolation and full-seed biome effects.
Client verification remains pending.

### Combined stronghold area query

`findBedrockStrongholdsInArea` unions the static regional path and the first
three village-linked predictions for a seeded Overworld generator. Bounds are
inclusive block coordinates and filter **candidate chunk origins**. A rectangle
containing only the +4 reference anchor, but excluding its chunk origin, will
not include that candidate. Standard biome coordinate limits apply.

Results are unique by chunk. `sources` combines STATIC and VILLAGE flags;
`villageIndices` records matching sequence indices as bits 0..2, and `village`
contains supporting village diagnostics when that source is present. Static-only
records have no valid village diagnostic. Order is static region Z then X,
followed by remaining village-linked entries in sequence order. Results are
not distance-sorted and do not guarantee terrain, layout or structure existence.

`maxRegions` limits the number of static regions intersecting the rectangle,
computed with widened arithmetic before searching. `maxVillageAttempts` bounds
the complete three-result village search, even for distant rectangles. Search
budget exhaustion returns `BEDROCK_SEARCH_LIMIT`, preserving output and count.
The implementation uses fixed local workspace, counts before filling, and may
evaluate each static region twice. It allocates no heap memory.

An output pointer of NULL with zero capacity counts results and returns OK.
With an output buffer, insufficient capacity returns the newly appended status
`BEDROCK_INSUFFICIENT_CAPACITY`, updates only `*count` with the required size,
and preserves the output buffer. Other errors preserve both outputs. Success
writes only the returned number of records. Null count, reversed/out-of-domain
bounds, or NULL output with nonzero capacity are invalid arguments; other
dimensions are unsupported. The generator is unchanged.

`tests/bedrock_stronghold_area_reference_export.c` independently unions both
external reference paths using its own accumulator and duplicate merging.
It emits `tests/bedrock_stronghold_area_fixtures.h`, covering 126 areas across
nine seed patterns: mixed/empty regions, distant coordinates, negative bounds,
single-point inclusion and exclusion of +4 anchors. Optional execution with
`--find-overlap` scans for a duplicate fixture. Seed 26377 selects chunk origin
(1168,-1392) through both static and first village-linked placement; tests
require merged provenance and a single result. Tests also cover exact/insufficient
buffer capacity, budget exhaustion after partial internal village search,
coordinate/count overflow guards, output preservation and immutable generators.
All fifteen suites pass on Windows GCC and Zig/Clang. These are reference-model
unions, not `/locate` comparisons or game-verified stronghold locations.

### Nearest combined stronghold candidate

`findNearestBedrockStronghold(g, blockX, blockZ, radius, maxRegions,
maxVillageAttempts, result, distanceSquared)` searches both reference paths
inside an inclusive horizontal circle. Distance is exact squared integer X/Z
distance to candidate chunk origins; Y does not enter the ranking. Equal
distances prefer smaller X, then smaller Z. Returned records use the same
merged source flags, sequence-index bits and village diagnostics as the area
API. A candidate selected by both paths retains both sources.

The radius is a nonnegative block distance. Its entire bounding square must
fit the standard biome coordinate domain. `maxRegions` budgets all static
regions intersecting that square, including corners outside the circle;
`maxVillageAttempts` budgets the full three-result village sequence. A complete
empty search returns `BEDROCK_NO_CANDIDATE`. Insufficient budget returns
`BEDROCK_SEARCH_LIMIT`, without returning a partial best candidate. Both output
pointers are required, and every non-OK status preserves both outputs. The
implementation uses no heap and leaves the generator unchanged.

The API establishes the nearest **model candidate within the supplied radius**,
not a globally nearest generated structure. It neither checks stronghold
terrain/layout nor models `/locate`'s anchor, search ordering or game viability.

`tests/bedrock_nearest_stronghold_reference_export.c`, compiled against the
pinned external source with the same recipe as the other exporters, emits
`tests/bedrock_nearest_stronghold_fixtures.h`. It independently collects and
deduplicates reference placements, ranks candidates inside each circle, and
constructs equal-distance cases from closest-pair midpoints. The 180 queries
across nine seeds include origin and shifted searches, distant coordinates,
coordinate boundaries, zero-radius exact hits, inclusive radius-five 3-4-5
offsets, radius-four exclusions, equal-distance ties and the seed-26377 overlap.
Tests check positions, distances, provenance, output/generator preservation,
dimension errors, widened coordinate arithmetic and both search budgets.
All fifteen suites pass on Windows GCC and Zig/Clang. Client verification and
exact `/locate` semantics remain pending.

### End biome semantics

`applyBedrockSeed(g, DIM_END, seed)` enables point and volume queries returning
the normalized `the_end` ID everywhere, independent of seed and height. The
same coordinate and capacity validation applies as in the other dimensions.
End seeding also initializes separate MT-based noise for the terrain-region
model; actual biome queries do not sample that noise.

The reference's Java End sub-biome labels classify its modeled terrain; they
must not be reported as actual Bedrock biome IDs. Mojang's
[biome guide](https://help.minecraft.net/hc/en-us/articles/360046470431-Minecraft-Types-of-Biomes)
marks those additional End biomes Java-exclusive. The current official
[Bedrock sample](https://github.com/Mojang/bedrock-samples/blob/main/behavior_pack/biomes/the_end.biome.json)
defines `minecraft:the_end`; it is supporting documentation, not a historical
1.18.30 game oracle.

### End-city candidates and optional terrain-region filter

End-city candidates use salt 10387313, spacing 20 chunks, separation 11 and
triangular spread. The candidate's +8 block anchor must be at least 1008 blocks
from the origin. Excluded regions return `BEDROCK_NO_CANDIDATE`, preserving
the output; viability returns a rejected diagnostic with the raw candidate.

Default viability checks placement and the actual `the_end` biome, leaving
terrain pending. With `BEDROCK_VIABILITY_USE_ESTIMATES`, only modeled highlands
and midlands pass. This check uses `BEDROCK_CHECK_END_REGION`, marked approximate;
it is not a Bedrock biome check. Exact terrain acceptance stays pending.

`getBedrockEndTerrainRegion` exposes five distinct enum values: central,
highlands, midlands, barrens, and small islands. Inputs are block coordinates,
normalized to chunks, independent of Y. Initialization seeds MT with the low
32 seed bits, skips 10,360 draws and initializes Perlin noise. The region
algorithm reproduces the reference's negative-coordinate truncation and
single-precision island weights, without Java's distant-ring override. Float
products are rounded separately to avoid compiler FMA contraction changing
distant weights; distant fixtures caught this difference on Zig/Clang.
The model is restricted to +/-16,000,000 blocks on each axis, beyond which it
returns `BEDROCK_UNSUPPORTED` without changing the output. This bound avoids
undefined float-to-uint conversion in the reference. Actual biome queries
retain their original larger coordinate domain.

`tests/bedrock_end_reference_export.c` reproduces the fixtures using the same
external-source compilation recipe as the Nether exporter (substitute the End
exporter/output filenames). Its 1,352 candidate/region decisions and 1,352
additional region samples cover eight seed patterns, all quadrants, central
boundaries and distant coordinates. Tests cover all five model classes and
all 256 biome-policy slots. Fixtures are reference comparisons, not game
observations. End-city layout, exact terrain, and client verification remain
pending.

### Optional End-city height estimate

`estimateBedrockEndCityTerrain` exposes the reference's rotated four-corner
footprint, normalized to chunk origin +7, with +/-5-block X/Z offsets. Rotation
uses a separate MT stream seeded from low32(chunkX + chunkZ * 10387313), without
the world seed. Returned heights are highest solid blocks, not first air;
the reference passes if the minimum height +1 is at least 60.

Surface noise uses an independent MT stream seeded with the low 32 world-seed
bits. Its 16 lower, 16 upper, and 8 interpolation octaves use the Bedrock Perlin
initializer. Sampling shares the compared surface-noise interpolation routine,
with a private End depth sampler preserving float rounding. Four bordering
8-block noise columns interpolate each corner over Y cells 2..18. Workspace is
local on the stack; no allocation or mutation of the generator is required.

`BEDROCK_VIABILITY_USE_END_HEIGHT` enables this estimate independently of the
region filter. OR it with `BEDROCK_VIABILITY_USE_ESTIMATES` to apply the region
first, then height only for a passing region. A height check marks TERRAIN
checked and approximate, while exact TERRAIN remains pending. Other structure
types return `BEDROCK_UNSUPPORTED` for this option. Existing default and
USE_ESTIMATES behavior is unchanged.

The input domain is +/-250,000 blocks on each axis. The reference's height
routine retains a Java-style distant-ring overflow check, unlike its region
classifier; no game evidence establishes whether that is appropriate for
Bedrock. This initial domain stays below that boundary even at diagonal corner
samples. Calls requiring height outside it return `BEDROCK_UNSUPPORTED`,
preserving the output. Early candidate/region rejections skip the height check.

`tests/bedrock_end_height_reference_export.c`, compiled against the same pinned
external sources as the other exporters, emits
`tests/bedrock_end_height_fixtures.h`: 296 footprints, 1,184 corner heights,
rotations, minimum heights, and the reference helper's pass/fail result. Tests
cover eight seed patterns, all rotations, negative coordinates, boundary
inputs, central/outer islands, combined viability, immutable generators and
error outputs. These are reference-model comparisons, not Bedrock block
observations. Actual terrain acceptance and client verification remain pending.

An invalid or unsupported seeding attempt preserves the previous valid world.
All 64 world-seed bits reach Overworld climate initialization and the Voronoi
seed hash; Nether/End legacy MT noise uses only the low 32 bits.

### Nether biome and structure path

Select the Nether with `applyBedrockSeed(g, DIM_NETHER, seed)`, then use the
same point and volume APIs. Bedrock temperature and humidity noise use separate
MT streams seeded from the low 32 bits of `seed` and `seed+1`, including unsigned
wrapping. Perlin offsets use one-word float draws; permutations use modulo
bounds. The two-octave double-Perlin amplitude is 1.25; there is no Java legacy
octave skip. Java's initializers are unchanged.

The quart biome field ignores Y and depends on those low 32-bit seeds. Block
queries use 3D Voronoi access with the full 64-bit seed hash. Paired seeds can
therefore share quart biomes while differing at block boundaries, and block
biomes can vary with Y. Tests cover this distinction. Supported dimension
switches reinitialize the requested world in separate Overworld/Nether buffers.

Nether volumes use direct point sampling without a temporary allocation. The
pinned reference's batch fill disagrees with its own point queries in 2,921
cells in the test volumes. These differences are recorded in the fixture
header; expected hashes come from individual `getBiomeAt` calls. The new
volume path agrees with its point path instead of importing the confidence-
radius fill. Existing Java code and the reference checkout are unchanged.

Nether viability follows selected candidates:

- Fortresses keep the existing region selection and have no biome restriction.
- Bastions replay the region RNG's rotation and starting-piece choice. The
  sample is at the rotated piece's bounding-box center, preserving the
  reference's signed division behavior. Basalt deltas reject the bastion.
- Nether ruined portals have no biome restriction in the reference.

A fortress/bastion that loses the region selection is rejected with
`BEDROCK_CHECK_CANDIDATE`, even when the other type occupies the shared point.
The reference's raw fortress viability helper can report a fallback at a
bastion-selected location, although its candidate API rejected a fortress
there. The fixtures compose candidate selection and viability; the port
preserves the exclusive candidate API. Replacement at failed bastion locations
is not claimed as validated game behavior.

All Nether structure results retain pending terrain checks. Nether client
observations have not been collected. The terrain-estimate APIs remain
Overworld-only and return `BEDROCK_UNSUPPORTED` on a Nether generator.

### Structure viability API

`checkBedrockStructureViability` checks an initialized Overworld or Nether
`BedrockGenerator` and a block position. A chunk origin and any point within
that chunk, including `/locate`'s +8 anchor, produce the same result. It first
verifies that the seed actually selects this chunk for the requested type.
Wrong chunks return `BEDROCK_OK` with `BEDROCK_VIABILITY_REJECTED`; API errors
leave the output unchanged.

The output separates `checked`, `failed`, `approximate`, and `pending` masks.
`REJECTED` means an implemented rule failed. `POSSIBLE` means none failed;
there is no guaranteed-generation state. Exact block-level terrain is pending
for every type. `pending` describes missing exact checks, not later rules
skipped after an early rejection; it may overlap `checked` when an estimate
has been evaluated but the exact check is still missing. Structure types from
the wrong dimension are unsupported. No Java-only structure validator is called.

| Structure | Applied rules after candidate placement |
| --- | --- |
| Desert/jungle temples, huts, igloos | Type-specific biome at chunk center, quart Y=79 |
| Village | Allowed surface biome and radius-2 biome neighborhood at Y=319 |
| Buried treasure | Shore biome and radius-3 neighborhood at Y=319 |
| Shipwreck | Sea-level biome; identical-biome neighborhood, radius 10 on beaches or 20 in oceans; monument exclusion |
| Ocean ruin | Ocean biome at quart Y=79; monument exclusion |
| Monument | Deep-ocean radius 16 and ocean/river radius 29 around chunk center at Y=63 |
| Outpost | Bedrock surface-biome allowlist at chunk center; no imported Java village-distance rule |
| Overworld ruined portal | No biome restriction in the reference |
| Mansion | Default: placement only. Estimate mode: height-dependent dark-forest area check. Exact height and terrain remain pending |

`isBedrockStructureBiomeAllowed` exposes the pure predicate separately for
all 16 candidate types, including Nether/End types when given a biome ID. IDs
absent from 1.18.30 or outside the structure's dimension are disallowed.
It includes Bedrock-specific allowances such as snowy-taiga villages,
snowy-slope igloos, and stony-shore treasure. It is not a substitute for
selecting the correct biome sampling position or checking an area.

Area checks reproduce the reference's inclusive quart footprint and lowest
horizontal plane, including its per-column climate-tree cache order. They
are marked `BEDROCK_CHECK_BIOME_AREA` in `approximate`: the reference explicitly
uses this shortcut instead of a full vertical biome volume. The same flag
can therefore be present on a rejection. Ocean-ruin and shipwreck exclusion
checks search monument candidates in chunk offsets [-5,+4] on both axes;
they test the monument's biome areas rather than excluding every raw candidate.
Those exclusions inherit the area approximation and mark
`BEDROCK_CHECK_EXCLUSION` in `approximate`.

Mansion biome areas require a height-dependent Y. The reference estimates
height and pyramid terrain, but these estimates are not exact terrain rules.
The default API leaves those dependencies pending. An optional mode now
implements the reference estimators explicitly, as described below. Nearest
structure searches, full vertical biome checks, and actual terrain/layout
acceptance remain separate work.

### Optional terrain estimates

`checkBedrockStructureViabilityWithOptions` with
`BEDROCK_VIABILITY_USE_ESTIMATES` enables two additional reference policies.
Passing options=0 is equivalent to `checkBedrockStructureViability`, preserving
the earlier default results. Unknown option bits return an argument error
without changing the output.

- For mansions, estimate surface height at the candidate center, truncate it
  to an integer, add 23 blocks, and test a radius-32 dark-forest biome area at
  that Y. The sampling-height and area checks are both marked approximate.
  Exact sampling height remains pending, as does terrain acceptance.
- For desert and jungle pyramids that pass the biome check, test the four
  reference footprint corners against climate depth 0.48. The offsets from
  the candidate center are 21x21 for desert pyramids and 12x15 for jungle
  temples. Both pass and rejection are marked approximate terrain results;
  exact terrain remains pending.

The underlying estimates are separately callable:

- `estimateBedrockSurfaceHeight` samples normal, shifted biome climate at
  quart coordinates floor(blockX/4), floor(blockZ/4), Y=0. It divides the
  quantized depth parameter by 76, matching the reference's `mapApproxHeight`.
  It returns a float estimate, not a heightmap of generated terrain.
- `estimateBedrockStructureTerrain` returns the minimum depth across the
  four pyramid corners and whether all meet the threshold. The reference's
  fractional quart samples omit the biome shift; this deliberately differs
  from the surface-height estimator. Only the two pyramid types are supported,
  and this low-level helper does not validate candidate placement or biomes.

The estimators leave the generator immutable. No `nptype` mutation or copying
of a self-referential generator is needed. A footprint query accepts any point
in its chunk and normalizes to the reference's +8 center. The estimate mode
can reject extra candidates and can introduce false negatives; it is opt-in
and is not a substitute for implementing Bedrock's density/surface pipeline.
These additions have reference-code tests, not new client terrain observations.

### Deliberate RNG boundaries

- MT seed inputs and state words are exactly 32 bits; world-seed APIs retain
  64 bits. These candidate algorithms use only the low 32 world-seed bits.
  This does not apply to the modern Overworld biome pipeline.
- Bounded draws use unsigned modulo, including power-of-two bounds. A bound
  of 1 still consumes one word. Positive bounds are a caller precondition.
- Doubles consume one word, divided by 2^32. Floats round that result to
  `float`; the largest values can round to 1.0f. There is no corrective clamp.
- Streams are explicit state objects. There is no thread-local/global RNG,
  hidden population-seed cache, or coupling to Java RNG state.
- Boolean helpers conflict between available ports. Boolean draws, long
  draws, ranged-integer conventions, population/carver/decoration seeding,
  and a complete `RandomSource` adapter are deferred until their contracts
  are established. Java helpers are unchanged.

The pinned fork's `setBiomeSeed` retains xoroshiro climate initialization.
Its `tables/btree18.h` is byte-identical to this checkout, with SHA-256
`ffabeb009aec59bb61dbad24ea6f5c082ca3e7621bdd33ef5a7a7366830989c2`.
The compared Overworld path reuses the shared initialization, sampler, and
Voronoi helpers. Diffs in the complete source also include historical biomes,
newer-version tables, and Nether/End behavior; those are not imported wholesale.
In particular, MT-based Nether Perlin initialization differs from Java's.
The Overworld and Nether are checked against the reference below, but still
lack direct game biome observations. End terrain generation remains separate work.

## Automated checks

Build with `-DCUBIOMES_BUILD_TESTS=ON` and run CTest. The tests include:

- 60,000 raw MT outputs against `std::mt19937`, crossing many state twists;
- bounded draws, integer/float/double consumption, skip boundaries, reseeding,
  state copies, and interleaved independent streams;
- 7,290 candidate queries: 15 types, 6 seed bit patterns, and 81 regions;
- a 129 by 129 slime grid plus extreme signed coordinates;
- version errors, unsupported structures, overflow rejection, unchanged
  outputs on failure, and fortress/bastion selection exclusivity;
- 382,624 biome cells in 80 volumes across 8 seed patterns, including cave
  elevations, biome/block scales, negative coordinates, and distant locations;
- point/volume agreement, single-cell/plane cases, buffer guards, invalid-range
  rejection, and interleaved Java/Bedrock worlds;
- paired seeds 1 and 4294967297 retaining distinct biome results despite
  their identical implemented structure candidate grids;
- all 256 normalized biome-ID slots for each of 15 supported biome policies;
- 7,128 reference viability decisions (11 types, 8 seed patterns, 81 regions),
  with both passing and failing candidates, biome-area failures, and monument
  exclusions; chunk-origin and +8 inputs are also checked for equivalence;
- rejected noncandidate chunks, error/output preservation, pending mansion
  checks, and read-only generator state during viability queries;
- 96 exact reference height-estimate values, 32 pyramid footprint minimums and
  pass/fail results, and 1,944 optional mansion/pyramid viability decisions;
- equivalence of the default API and options=0, origin/center normalization,
  both mansion passes and rejections, pyramid terrain rejections, and overlap
  of approximate checked estimates with still-pending exact checks;
- 8 Nether Perlin initialization hashes (all permutations, offsets, octave
  parameters, and cached vertical values), 255,904 Nether reference point IDs,
  and 1,944 selected-candidate viability/biome results;
- Nether Y invariance at quart scale, full-seed Voronoi differences at block
  scale, dimension switches, output guards, and wrong-dimension rejection;
- existing Java edition/version tests across every supported Java release.

The End suite checks constant biome IDs across seeds, heights and coordinate
extremes, volume queries, error-output preservation, and dimension switching.

All fifteen suites pass locally in Release builds with Windows GCC and
Zig/Clang. Linux/macOS execution is configured in CI but was not run locally.

Candidate fixtures store a 64-bit rolling checksum over the ordered presence
and normalized coordinates for each type/seed. They are generated by compiling
the exporter with the external fork's own headers and sources. The standard
CTest run needs no network or external checkout.

To reproduce the fixture header with PowerShell and GCC:

```powershell
$referencePath = 'C:/path/to/cubiomes-bedrock'
# Verify HEAD is 294c72ab0392dd818a91d293dbd5774d4874d64b first.
git -C $referencePath rev-parse HEAD
$referenceSources = @('finders.c', 'generator.c', 'layers.c', 'biomenoise.c',
    'biomes.c', 'noise.c', 'util.c', 'mt.c', 'cave.c') |
    ForEach-Object { Join-Path $referencePath $_ }
gcc -O0 -fwrapv -I $referencePath tests/bedrock_reference_export.c `
    @referenceSources -lm -o "$env:TEMP/cubiomes-bedrock-export.exe"
if ($LASTEXITCODE -ne 0) { throw 'Reference build failed' }
& "$env:TEMP/cubiomes-bedrock-export.exe" |
    Set-Content -Encoding ascii tests/bedrock_reference_fixtures.h
```

`-O0` is intentional: the fork marks some helpers that mutate thread-local
RNG state as `ATTR(const)`. The new backend does not inherit those attributes.

The biome fixture exporter is `tests/bedrock_biome_reference_export.c`.
Using the same `$referencePath` and `$referenceSources` above:

```powershell
gcc -O0 -fwrapv -I $referencePath tests/bedrock_biome_reference_export.c `
    @referenceSources -lm -o "$env:TEMP/cubiomes-bedrock-biome-export.exe"
if ($LASTEXITCODE -ne 0) { throw 'Reference build failed' }
& "$env:TEMP/cubiomes-bedrock-biome-export.exe" |
    Set-Content -Encoding ascii tests/bedrock_biome_fixtures.h
```

The biome fixtures hash exact normalized IDs in y,z,x order. They exercise the
reference's actual `setupGenerator`, `applySeed`, and `genBiomes` pipeline with
its `MC_1_18` revision, not Java-generated substitute expectations. Local point
queries are also compared against selected cells from every reference volume.

To regenerate the viability-policy fixtures using the same reference sources:

```powershell
gcc -O0 -fwrapv -I $referencePath tests/bedrock_viability_reference_export.c `
    @referenceSources -lm -o "$env:TEMP/cubiomes-bedrock-viability-export.exe"
if ($LASTEXITCODE -ne 0) { throw 'Reference build failed' }
& "$env:TEMP/cubiomes-bedrock-viability-export.exe" |
    Set-Content -Encoding ascii tests/bedrock_viability_fixtures.h
```

The exporter invokes the reference's biome predicate and
`isViableStructurePos` on candidates returned by its own `getStructurePos`.
Mansion/Nether position decisions are excluded from this default-mode comparison.
Mansion estimates and Nether decisions are covered by separate exporters.
Terrain estimates are not folded into these default-mode decisions. These fixtures verify
the port's policy parity, not the correctness of the reference's approximations.

Optional terrain/height fixtures use a separate exporter:

```powershell
gcc -O0 -fwrapv -I $referencePath tests/bedrock_terrain_reference_export.c `
    @referenceSources -lm -o "$env:TEMP/cubiomes-bedrock-terrain-export.exe"
if ($LASTEXITCODE -ne 0) { throw 'Reference build failed' }
& "$env:TEMP/cubiomes-bedrock-terrain-export.exe" |
    Set-Content -Encoding ascii tests/bedrock_terrain_fixtures.h
```

It calls the reference's `mapApproxHeight`, `sampleClimatePara(NP_DEPTH)`,
`isViableStructureTerrain`, and `isViableStructurePos`. Combined decisions are
the conjunction of that fork's biome and terrain estimators. Floating-point
sample values are stored as hexadecimal literals to preserve their exact
representation. The fixtures contain no generated block-height observations.

Nether initialization, point-volume, and selected-candidate fixtures use:

```powershell
gcc -O0 -fwrapv -I $referencePath tests/bedrock_nether_reference_export.c `
    @referenceSources -lm -o "$env:TEMP/cubiomes-bedrock-nether-export.exe"
if ($LASTEXITCODE -ne 0) { throw 'Reference build failed' }
& "$env:TEMP/cubiomes-bedrock-nether-export.exe" |
    Set-Content -Encoding ascii tests/bedrock_nether_fixtures.h
```

The exporter records individual-query biome hashes and counts batch/point
disagreements. It calls the reference's `getVariant` for bastion sampling
offsets. Structure expectations require a selected candidate and successful
reference biome check; raw fallback-only fortress results are outside that
composition. These fixtures are not game observations.

## Client verification packet

A Bedrock **game client** is sufficient for initial manual checks; a Dedicated
Server is not required. Client checks are the next evidence source, not a
prerequisite for running the automated reference tests.

1. Confirm the client reports **1.18.30**. Create a new default/infinite world
   with seed **1**, Creative mode, cheats enabled, and all experiments and
   add-ons disabled. Use a newly created world rather than upgrading one.
2. Run `/tp @s 0 150 0`, then these commands. In this release the old syntax
   is `/locate <type>`, without the later `structure` subcommand:

   ```text
   /locate village
   /locate shipwreck
   /locate temple
   ```

3. Record the exact returned X/Z coordinates (or the error/no-result message)
   for each type. Teleport to each reported location at a safe height, allow
   chunks to generate, and record whether the structure is actually present.
   For `temple`, also identify pyramid, jungle temple, hut, or igloo.
4. Return to `/tp @s 4096 150 -4096` and repeat those three queries. Record
   the search origin with each result; nearest results are origin-dependent.
5. Optionally repeat in a second fresh world with seed **4294967297**. Its
   low 32 bits match seed 1, so the implemented structure candidate grid is
   predicted to match while the biome context may differ. Actual structures
   and nearest `/locate` results need not match.

For each observation, send: release, seed, dimension, search origin,
command/type, located X/Z, and visible presence. Those observations will be
normalized to candidate chunks and added as game fixtures. `/locate` is not
an exhaustive scan, and an anchor discrepancy needs investigation before
classifying a generation error. A candidate missing a viable biome is not
itself a placement failure.

The client packet checks structure locations only. Exact biome, density,
ore, and loot comparisons will need additional observations or exported
world data; this packet does not validate those subsystems.

## Client observations

Round 6, recorded in [the high-seed-bit packet](bedrock-client-round-6.md),
visually confirms seed-4294967297 village locate (216,200) and shipwreck locate
(-728,392), requested from (152,808) and (-184,-136). They match candidate
origins (208,192) and (-736,384) and pass viability. The user found no village
or shipwreck at the old seed-1 sites, which the model retains as regional
candidates but rejects by changed biomes. This supports the placement/biome
seed distinction in two cases; numerical biome IDs and exhaustive absence are
unverified. Raw observations and search origins are retained in game regressions.
These rounds complete the initial manual smoke-test packets across two seeds
and all dimensions, not comprehensive worldgen verification. Broader viability
edge cases, exact terrain/layout and full /locate behavior remain open.

Round 5 reports End-city locate (-600,-1816) from (40,-1256), with no city found
visually near the search origin. The returned candidate chunk (-608,-1824)
passes all current filters; the user subsequently visually confirmed it. The
origin candidate (32,-1264) passes default/region filtering but fails the
optional height check, consistent with the user's search. The game regression
records both facts without asserting exhaustive absence or nearest-search parity.
See [round 5 details](bedrock-client-round-3.md).

Round 4 visually confirms seed-1 End city locate (1336,-1192), matching candidate
chunk (1328,-1200) with +8,+8 offset. All default/optional filter combinations
preserve the observed presence. `tests/bedrock_game.c` records the observation;
ground heights remain unmeasured. See the
[End verification section](bedrock-client-round-3.md) for provenance and the
contrast case that passes modeled region but fails modeled height.

Round 3 (2026-11-01), recorded in
[the Nether verification packet](bedrock-client-round-3.md), visually confirms
the seed-1 fortress at locate (-336,80) and bastion at (-664,744), requested
from Nether (0,0). They match predicted chunk origins (-336,80) and (-672,736)
and pass selected-candidate/biome viability, including the rotated bastion
sample. Observed locate offsets are +0,+0 for this fortress and +8,+8 for this
bastion. `tests/bedrock_game.c` retains the raw observations and checks both
paths. These observations do not verify biome IDs, height/layout/loot rules,
or general anchor/nearest-search behavior; protocol settings were not
independently captured.

Round 2 (2026-11-01) is recorded in
[the stronghold verification packet](bedrock-client-round-2.md). The user visually
confirmed strongholds located at (1058,1218) from origin (0,0), and (-2526,1362)
from (-2524,1364). These normalize to the model's static candidate (1056,1216)
and first village-linked candidate (-2528,1360). In both cases the observed
stronghold locate anchor is +2,+2, differing from the reference's +4,+4.
The user also visually confirmed village (-2520,1368) at the second search
origin and reconfirmed village (152,808). `tests/bedrock_game.c` checks both
stronghold source paths, these two nearest comparisons, the observed anchors,
and the supporting village's biome viability. The updated game-observation
suite passes on GCC and Zig/Clang. Release/settings follow the requested
protocol and were not independently captured. These limited observations do
not establish generalized locate, biome, terrain, layout or portal-room parity.

The user reported these results in response to the seed-1 / Bedrock-1.18.30
test packet. Release, world settings, and search origin follow the requested
protocol and were not independently captured. Y coordinates were unknown.

| Search origin X/Z | Query | Reported X/Z | Predicted candidate chunk origin X/Z | Visual presence |
| --- | --- | --- | --- | --- |
| 0, 0 | village | 152, 808 | 144, 800 | Confirmed by user |
| 0, 0 | shipwreck | -184, -136 | -192, -144 | Confirmed by user |
| 0, 0 | temple | -712, -1528 | -720, -1536 | Unconfirmed: user could not find it |
| 4096, -4096 | village | 3448, -4776 | 3440, -4784 | Not reported |
| 4096, -4096 | shipwreck | 4008, -4872 | 4000, -4880 | Not reported |
| 4096, -4096 | temple | 3448, -2424 | 3440, -2432 | Not reported |

All six reported positions match a predicted candidate chunk. Each reported
point is eight blocks inside that chunk on both axes, including negative
coordinates. The corresponding regions are (0, 1) for village, (-1, -1) for
shipwreck, and (-2, -3) for the shared temple grid in the first batch. The second
batch uses regions (6, -9), (10, -13), and (6, -5), respectively.

`tests/bedrock_game.c` retains these client observations independently of the
reference-code checksums, preserving the search origins as context. Temple
queries are kept generic: their subtypes are unknown, and coordinate matches
are not evidence that structures generated. The first temple is not recorded
as a confirmed absence either. Visual presence was not reported for the second
batch, so those observations are recorded as unconfirmed.
The game regression now also checks that all six located chunks survive the
implemented biome/exclusion filters. The model predicts an igloo in snowy
taiga at the first temple location and a swamp hut at the second. Those
classifications are predictions, not user-confirmed subtypes or presence.
No nearest-search, exact generated-structure, or Y-coordinate assertion is made.
