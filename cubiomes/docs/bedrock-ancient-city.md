# Bedrock ancient city observations (1.19.0.5 through 1.26.50.4)

The user's saved test world records seed 1, default generator, and
`lastOpenedWithVersion` 1.19.0.5. The user reports `/locate` returned
(-1752, -1832). The experimental candidate calculation gives chunk origin
(-1760, -1840), whose center matches that observation. One observation does
not establish general parity or biome viability.

The [cubiomes-bedrock reference](https://github.com/FragrantResult186/cubiomes-bedrock/blob/master/finders.c)
also models the ancient-city candidate with triangular placement and selects
rotation and one of three center templates using the next two regional RNG
draws. `getBedrockAncientCityStartModel` implements this reference stage; for
the seed-1 observation it predicts rotation 3 and center 1. The observed
`/locate` position does not verify that center or rotation. The reference
also implements jigsaw expansion. `getBedrockAncientCityPiecesModel` adapts
that reference expansion, with one important 1.19.0.5 native pool correction
described below. It matches a separately built corrected reference for five
fixed test cases and 128 additional deterministic seed and region cases, using
`tests/bedrock_ancient_city_reference_random_audit.py`. These comparisons test
the adaptation against the reference, not the reference against the game. The
layout remains experimental pending broader game observations.
The native city-start routine at `0x31474c0` independently confirms a
bounded-four rotation draw followed by a draw from the city-center pool using
the same caller-provided RNG. The two call sites are pinned by
`tests/bedrock_ancient_city_pool_native_audit.py`; the audit does not establish
how the caller seeds or positions that RNG.
The reference checks for `deep_dark` at the candidate chunk center, using
unzoomed quart coordinates and quart Y -7. Native inspection instead finds the
default modern source samples the candidate chunk origin. The experimental
`checkBedrockAncientCityBiomeModel` uses that origin and accepts a caller's
quart sampler; it does not supply a 1.19 biome generator.
The 1.19 native structure registry independently associates the Deep Dark
biome ID with the structure type whose factory creates the ancient-city start.
The constructor, ID source, vtable and start factory are pinned by
`tests/bedrock_ancient_city_deep_dark_native_audit.py`; this confirms the
allowed biome identity, not the sample location or complete viability logic.
The native city structure method passes block-origin X/Z, Y=-27, radius zero,
and the allowed-biome list to the modern source's area method. That method
performs one block-coordinate lookup when -27 is inside the source bounds.
The source maps loaded-chunk coordinates to quarts, but its cache-miss climate
path uses the exact block Y. `checkBedrockAncientCityBiomeBlockModel` passes
the exact block coordinates to a caller-provided source and is preferable when
the -27 versus -28 distinction matters. Both models assume the default world
height range and require broader game verification.

Static inspection of the installed 1.19.0.5 executable identifies a
deep-dark parameter emission: after the deep-dark registry object is loaded,
the helper at RVA `0x2ba8b40` constructs six intervals in native climate
order T, H, C, erosion, depth, weirdness. They are respectively
`[-10000,10000]`, `[-10000,10000]`, `[-10000,10000]`, `[-10000,-3750]`,
`[11000,11000]`, and `[-10000,10000]`. The slot identity, integer constants,
and construction instructions are pinned by
`tests/bedrock_ancient_city_deep_dark_native_audit.py`. This single emitted
point is not a standalone deep-dark classifier: other biome points, tree
ordering, ties, climate initialization, and 1.19 sampling must also be
reproduced before it can determine a biome from a world seed. The zero-offset
leaf is available through `getBedrockAncientCityDeepDarkClimateLeaf` in
`bedrock_noise.h` for callers constructing their own classifier.
The 1.19 factory dispatches 13 surface climate slices with the same intervals
and pattern of helper calls as the decoded 1.18 factory. The pinned comparison
is in `tests/bedrock_ancient_city_biome_factory_audit.py`; it does not prove
the corresponding helpers, biome registry, or resulting classifier match.
The common 1.19 surface-pair emitter uses depth points 0 and 10000, while the
cave helper uses the depth interval [2000,8999]. Their depth inputs are now
also checked by the deep-dark native audit. Other entries and tie behavior
still need to be established before using this to classify a world position.
The pinned 1.18 and 1.19 native climate constructors, point samplers and
several major helpers and offset-spline builders have identical instruction
sequences after relocation; their checked constants also match. Reproduce this
comparison with `tests/bedrock_ancient_city_climate_119_audit.py`. The
experimental `BedrockAncientCityClimateModel` reuses the 1.18 climate backend
to sample the six climate coordinates at block Y=-27. Its fixtures come from
an independent 1.18-transcribed model; uninspected callees and 1.19 game parity
remain unverified. `certifyBedrockAncientCityDeepDarkModel` recognizes some
inputs under the default factory: it proves Deep Dark when its leaf is strictly
closer than the lower bound imposed by the other entries' depth ranges, and
proves a negative when a mushroom-island, ocean, river, stone-beach, swamp, dripstone or lush caves leaf is
strictly closer than Deep Dark. The caller must assert Deep Dark is enabled; ties and
other unresolved inputs return unsupported. For seed 1 at the supplied city's
origin, the experimental climate model falls in the sufficient region, in
agreement with the observed city; its climate values themselves were not
observed in game. This is not a complete biome classifier.
An earlier apparent discrepancy came from comparing different sampling paths.
A saved Data3D record for seed 1 at (-128,-27,3616) reports numeric biome ID
29, while direct climate sampling at that block certifies Deep Dark. The
native generated biome volume instead selects a jittered eight-block lattice
point. With provider seed 1, the selected point is (-128,-24,3624); at that
point the 1.18-derived classifier returns project biome ID 29 and the partial
Deep Dark certificate is inconclusive. The matching observation supports this
explanation, but does not prove complete 1.19 classifier or cache parity.
`selectBedrockAncientCityStoredBiomeLatticeModel` exposes the lattice position
at city height; it does not determine city viability. The selector and key
provider instructions are checked against both installed executables by
`tests/bedrock_ancient_city_biome_storage_native_audit.py`. Inspect the saved
sample with `tests/bedrock_ancient_city_biome_record_probe.py DB -128 -27 3616`;
that probe does not read the WAL or manifest and can return stale records.
In one read-only SST scan of 2,704 distinct seed-1 chunk origins at Y=-27,
the lattice-selected experimental climate plus certificate decided 2,055
samples, all agreeing with the saved numeric biome IDs; 649 were inconclusive.
This is a raw SST scan, not a consistent LevelDB snapshot or proof for other
worlds. Ten observed samples are retained in `tests/bedrock_noise.c`.
An experimental fallback, `estimateBedrockAncientCityDeepDarkClimateModel`,
compares the 1.19 Deep Dark leaf with the transcribed 1.18.30 non-Deep-Dark
entries. `estimateBedrockAncientCityStoredDeepDarkModel` composes that estimate
with the lattice selector and experimental climate sampler. In the same raw
2,704-record scan, the fallback produced 1,058 Deep Dark and 1,646 non-Deep-
Dark results, all agreeing with the saved IDs. This assumes the competing
1.19 climate ranges match the 1.18 transcription; that assumption is not
proved, and neither function models biome-cache or blending overrides. Ties
remain unsupported. Treat these functions as estimates, not city viability
proof or general world-generation parity.
The 1.19 factory can split part of the 1.18 swamp temperature interval into
adjacent swamp and mangrove-swamp entries. In the audited weirdness slices,
their union retains the same climate range; the conservative check uses that
union only to prove a non-Deep-Dark result when it is strictly closer.
With `CUBIOMES_BUILD_TESTS=ON`, build `bedrock_ancient_city_biome_compare`,
then run `python tests/bedrock_ancient_city_biome_world_compare.py DB SEED EXE`
to reproduce the SST comparison for a 1.19 world. The script honors tombstones
among the SST records it sees, but does not read the LevelDB manifest or WAL.
`estimateBedrockAncientCityCandidateBiomeModel` combines the regional
candidate with the direct Y=-27 climate estimate, using the conservative
climate certificate first and the reference-guided fallback for other inputs.
It reports whether the climate point was certified, but remains an estimate
of candidate biome viability: source caching, blending, 1.19 factory details,
terrain and complete world-generation parity are not established. Four
observed seed-1 cities yield positive candidate estimates in the test suite.
The saved biome column at (-128,3616) changes from ID 190 to 29 at Y=-28,
back to 190 at Y=-24, and to 29 at Y=-18. The native cache helper called
at `0x2bb12cb` applies additional horizontal noise and threshold checks at
`0x2c426c3..0x2c42759`; it can return null and make the caller use the climate
fallback. The helper's inputs and conditions are not yet fully modeled, and
the SST biome record has not been proven to equal that helper's returned value.
Its instruction anchors are checked by the Deep Dark native audit.
`checkBedrockAncientCityBiomeCacheGateModel` models the final noise gate with
explicit quart coordinates, the cache's double-Perlin noise object and its
column value. It does not construct or find those inputs or select a biome;
the native cache lookup can also fail before reaching this gate.
`estimateBedrockAncientCityCandidateBiomeWithCacheModel` composes that gate
with the direct candidate estimate: the caller supplies whether an entry is
present, whether that entry is Deep Dark and the column value. If no explicit
noise is supplied, it uses the climate model's seeded shift noise. Native
instruction anchors establish that the cache gate uses the same +0x118
field as the climate sampler's X/Z warp; the inherited 1.18 implementation
and its 1.19 game parity remain experimental.
If the gate accepts, the supplied entry determines the result; otherwise the
experimental climate estimate is used. It does not derive cache inputs or
establish that a city exists.
Static inspection identifies the cache column value as a copied nearest
eligible perimeter-sample distance. Its construction considers samples within
28 quart units, ignores missing markers, and may skip resolved destinations.
`updateBedrockAncientCityCacheDistanceModel` computes this distance for one
source chunk's supplied 16 boundary heights and one destination quart column;
callers can accumulate chunks in native order.
`updateBedrockAncientCityCacheBoundaryModel` additionally copies the winning
boundary's biome palette byte at city height, including native missing-value
behavior. That byte still needs the source registry to resolve it to a biome.
The 1.19 native registry uses the biome object's numeric ID as the index into
the same pointer vector consumed by the cache lookup; index 255 is reserved
as a cache miss. The runtime name-to-ID mapping can be dynamic, so the
observed saved Deep Dark ID is not treated as a universal palette mapping.
`estimateBedrockAncientCityCandidateFromBoundariesModel` combines ordered
boundary updates, a caller-supplied normalized biome palette and the cache
gate; callers also supply the initial destination state and resolved flags.
`getBedrockAncientCityCacheSourceChunksModel` enumerates the 193 candidate
source chunks in native order and marks the special 3x3 neighborhood. It
does not determine which chunks have usable boundary metadata.
The audit pins this path, but the library does not yet obtain the boundary
metadata or reconstruct the cache for a generated world.
Microsoft's [chunk-key enumeration](https://learn.microsoft.com/en-us/minecraft/creator/documents/actorstorage)
identifies tag `0x40` as BlendingData. A read-only raw SST scan of the seed-1
world found 2,704 such records with the two bytes `00 03`; it did not inspect
the manifest or WAL. The meaning of those bytes and their relationship to the
boundary loader are not established, so this observation cannot establish
that a cache entry is absent.
The same scan found no dimensionless `0x37` ConversionData records; the
generic 1.19 LevelChunk dispatcher has a handler for that tag but sends
`0x40` to its default return. Those facts do not exclude WAL records, stale
SST state, another dimension, or a separate BlendingData loader.
An asset audit confirms that the reference table's dimensions and ordered
jigsaw block positions, facings, names, pools and targets match all 57
installed NBT templates represented in the table. The remaining entry is a
feature rather than an NBT template. This checks template inputs, not pool
weights or the native expansion algorithm. Reproduce the check with
`tests/bedrock_ancient_city_reference_assets_audit.py` and the installed
`data/structures/ancient_city` directory.
The original reference places three camp templates in its main structures
pool; the installed 1.19.0.5 executable registers the camps in a separate
`structures_camp` pool. Its main structures pool contains 19 weighted entries
instead of the reference's 22. The initializer's ordered names and weights,
including the separate camp pool, are checked by
`tests/bedrock_ancient_city_pool_native_audit.py` against the pinned binary.
The installed city templates do not reference the separate camp pool.
An audit of all installed ancient-city NBT templates finds 14 loot-table-bearing
block entities, all chests already represented in the chest catalog. The asset
exporter now fails if a loot-bearing non-chest entity appears. This does not
rule out RNG consumption by other blocks, features, or overlapping structures.

With that correction, the model predicts 29 city chest positions. They all
match saved block-entity records from the user's seed-1 city, including the
first opened chest. A separate raw-log scan also found a chest at x=-2046;
it is outside this modeled city and may belong to another. The checks compare
chest positions, not complete blocks, individual piece identities, viability,
or the behavior of other seeds. Earlier tests of the uncorrected reference
matched none of the observed chests, so the pool correction is essential.
The reference source used is commit `b790b76f54fdd3afd1cb99674eb3fea1923a1bd7`;
its MIT license is retained in `LICENSES/cubiomes-bedrock-MIT.txt`.

The following unopened chest records appeared in the world's LevelDB write
log. They are raw log observations, not a reconstruction of current live
database state: duplicate or superseded records are possible. Each contained
an empty `Items` list and the ancient-city loot-table path. Coordinates are
block-entity coordinates and seeds are the stored `LootTableSeed` integer.
`tests/bedrock_ancient_city_world_scan.py` can scan a supplied world database
directory read-only for candidate chest records in SSTs and WAL bytes. Its
results can include stale or unrelated opened chests and can miss records; it
does not reconstruct a consistent current LevelDB snapshot.

| X | Y | Z | LootTableSeed |
| ---: | ---: | ---: | ---: |
| -1747 | -50 | -1932 | 919697499 |
| -1854 | -48 | -1821 | 1376910688 |
| -1847 | -47 | -1813 | 1907252808 |
| -1847 | -47 | -1821 | 74127770 |
| -1640 | -48 | -1820 | 124253520 |

## Population-stream evidence

For each of 29 distinct unopened chest records in the later write log, the
1.18.30 population-seed formula was evaluated with world seed 1 and the
chest's own chunk coordinates. Seeding the Bedrock MT from that result and
examining its first million `nextInt31` values finds 28 recorded chest seeds
at offsets 0 through 3. The remaining chest, (-1698,-50,-1786), has a match
at offset 5183; this distant match could be coincidental. Offsets were inferred
by searching for observed seeds, not observed directly in the engine.
The saved records and inferred offsets are retained in
`tests/bedrock_ancient_city_chest_observations.h`.

The 1.19 executable's structure-population routine at `0x2963d76` independently
matches the 1.18 computation's shape: initialize a random object from a getter's
low 32 bits, draw two values and turn them into odd coefficients, multiply by
two coordinates, add, XOR the getter's low word, and reseed that object.
`tests/bedrock_ancient_city_chest_native_audit.py` pins these instructions.
The reseed target initializes a 624-word MT state using the standard
1812433253 recurrence; those instructions are also pinned by the audit.
The standard native RNG class uses this initializer and its vtable's `0x10`
method returns the next MT word shifted right one bit, consistent with the
modeled chest-seed draw. The caller's concrete RNG class is not yet proven.
The saved `RandomSeed` reader passes its 64-bit value to a setter keyed by
`0x3d18e60`. A getter for that same property is at slot `0x368` in three
native vtables, matching the slot called by the population routine. The audit
pins the reader, property references and vtable entries. The population
object's concrete construction and the path from this stream to every city
chest are not yet established; the saved-seed observations provide separate
supporting evidence.
The audit also traces one native generator constructor's vtable to this
population routine, and shows its base constructor saving the source object
from an argument at offset `0xc8`. After reseeding, the population loop passes
the same RNG object through the structure dispatcher and its callback to each
matching structure start. The constructor argument's identity and the remaining
path from a start to the template chest assignment are still unproven.
The ancient-city start constructor installs a vtable whose placement method
walks its piece list, checks each piece's intersection, and forwards that RNG
to the piece's placement method without drawing or reseeding it. The native
instruction and vtable anchors are included in the same audit. Piece placement
and any other structures earlier in the population list can still consume RNG.
The city-center piece factory constructs a piece whose placement method passes
the incoming RNG to its contained pool element on both placement branches.
The registered city-center element forwards that argument to a loaded
template's virtual placement method. One template class implements that slot
with the chest-seed-assignment routine audited below. The exact runtime type
of every loaded city template and intervening RNG consumption still require
verification.

The installed 1.19.0.5 executable also contains a matching seed-assignment
path at RVA `0x2514c00`: it retains an external RNG argument, checks block
entity type 2 and the `LootTableSeed` tag, and, when that tag is absent,
calls the supplied RNG's vtable slot `0x10` and inserts the returned integer
as the tag. The instruction anchors are checked by
`tests/bedrock_ancient_city_chest_native_audit.py`. This establishes a native
conditional draw site consistent with the observations; it does not yet prove
the runtime RNG object's concrete type, the stream's initial seed, the caller
path for every city template, or that a later operation cannot overwrite it.
Within this routine's main unwind range, static disassembly shows the saved
external RNG stack slot is loaded directly only for that conditional chest
draw. The audit checks the two direct slot references. This does not rule out
indirect uses, code outside the inspected range, or draws before this routine.
The installed ancient-city NBT tree has 15 chest block entities and no
structure-block markers, unlike the shipwreck templates. The asset exporter
checks for unexpected structure-block markers when regenerating the catalog.
This asset fact alone does not exclude other code changing a chest seed.

Four observed same-chunk chest pairs at equal Y and eight blocks apart fit
the two local chest coordinates in the `structures/barracks` template. Under
the matching rotations, the chest appearing first in the template NBT has
inferred stream offset 0 and the second has offset 1 in all four pairs. These
are consistent with template traversal order but do not identify the complete
placement order or prove that other stream consumers are absent.

`getBedrockAncientCityChestSeedModel` exposes this formula and an explicit
caller-supplied draw offset. The API does not determine the offset, predict
the placement order, or establish that a specific chest exists. Shared-stream
consumers can change the offset, so assuming zero or ranking known city chests
is not justified. Broader seeds, negative and positive worlds, earlier stream
consumers, and the complete 1.19 native seeding path remain to be verified.
`rollBedrockAncientCityChestSeedModel` models the conditional one-draw step
from an explicit RNG state. A test reproduces all three observed consecutive
seeds in chunk (-116,-114); the caller must still supply the actual placement
and intervening draw order.

`getBedrockAncientCityChestsModel` combines the corrected piece layout with
the installed chest templates. Its `earlierCityChests` field counts earlier
modeled seedless city chests in the same chunk. Comparing this count with the
inferred saved-seed offsets gives 24 matches among the 28 unopened records in
this city, with four mismatches. Other structures or chunk generation may
consume the same stream, so callers must not treat that field as a verified
seed offset. The API also does not determine whether every modeled piece's
chest survives actual block placement.

Three mismatches have inferred offset 3 despite having no earlier modeled
city chests in their chunks: (-1700,-47,-1747), (-1700,-47,-1739), and
(-1692,-44,-1782). Their opened inventories match the saved-seed partial
inventory model for every slot, item, count, and data value; the actual
leggings enchantments remain unresolved. These observations support the
recovered seeds but do not identify the three earlier draws. The fourth
mismatch, (-1698,-50,-1786), also matches its saved-seed inventory; its
offset-5183 stream match may still be coincidental.
For these four chunks, a raw SST palette search finds none of the probe's
rail, plank, fence, cobweb, torch, stone-brick, iron-bar, or bookshelf names
in any saved subchunk. Run `tests/bedrock_ancient_city_overlap_probe.py
<world-db-directory> --first-city` to reproduce it. This does not exclude
an overlapping mineshaft or stronghold: the scan is not a database snapshot,
and structure blocks can be overwritten or absent from retained records.

A second city in the same seed-1 world, region (8,-12), has 27 modeled chest
positions. Raw saved records include 25 unopened ancient-city chests and one
opened ice-box chest at modeled positions; the scan cannot establish whether
the remaining modeled chest exists. The 25 saved seeds match the population
stream at offsets recorded in `tests/bedrock_ancient_city_second_chest_observations.h`.
Seventeen of those offsets agree with the city-only chest count. Eight range
from 232 to 1698; two pairs in the same chunk are consecutive (1017/1018
and 409/410). The intervening consumers are not identified, and the offsets
are inferred from saved seeds rather than observed RNG calls.
All six chunks containing these eight chests also have raw saved subchunk
palettes containing rails, planks, and fences; five contain cobwebs. This is
consistent with an overlapping mineshaft and is a lead for investigating
earlier population draws, not proof of the structure's identity or order.
`tests/bedrock_ancient_city_overlap_probe.py <world-db-directory>` reproduces
the palette search. It scans SST records rather than a consistent database
snapshot, and unused palette entries may survive block replacement.

Two further seed-1 cities were found in raw saved records by selecting chest
loot-table records by area, independent of modeled piece positions. In region
(-8,-8), all 38 recorded ancient-city chest positions match all 38 modeled
positions. In region (-1,9), 22 recorded positions match a model containing
23 positions. The scanner filters records by loot table and certain opened
items, so the unmatched modeled position is not evidence that a chest is
absent. The observations are retained in
`tests/bedrock_ancient_city_additional_positions.h`; SST/WAL records can be
stale or incomplete, and this remains one world seed.
For the 38 saved seeds in region (-8,-8), 15 match the modeled city-only
chest count, one matches a different offset below 12, and 22 do not match any
of the first 12 draws in their respective chunk streams. All 22 saved seeds
in region (-1,9) match the city-only counts. These observed differences
reinforce that city chest order alone is not a general seed predictor.

The 1.19 native structure-list factory appends mineshafts before ancient
cities, and that list is passed to the modern generator's population loop.
Its preceding factory calls construct native structure types 5, 6, 3, 8,
10, 12, 4, 11, and 9 in that order, with type 13 conditionally constructed
before type 15 (ancient city). These numeric IDs are native implementation
details, not this library's structure constants. Their position in the list
does not establish that they intersect a particular city or consume random
draws there; it does show why a mineshaft-only explanation is insufficient
without checking the other generators. Type 5 is a stronghold: its 1.19
vtable's eligibility and start-construction methods and the cold eligibility
initializer match the decoded 1.18 stronghold methods after relocation. This
comparison does not establish that their other callees, generated layouts,
or population RNG are unchanged.
The 1.19 village constructor and eligibility method also match their 1.18
counterparts after relocation, and the linked-village search constants match.
`initializeBedrockStrongholdEligibilityModel` accepts 1.19 for overlap
analysis when the caller supplies village acceptance and the game uses the
34/8 village configuration. The native factory can instead select 27/10;
the model does not detect or implement that configuration. Host sine parity,
the accepted villages, concrete caller state, and final stronghold placement
remain unverified for a 1.19 world.
The fallback static stronghold candidate routine and its coordinate/selection
constants also match 1.18 after relocation. `getBedrockStaticStrongholdCandidate`
accepts 1.19 to help locate possible overlaps; the separate linked-village
path must also be considered. This establishes candidate logic, not the
existence, layout, or population cost of a stronghold in a given chunk.
`checkBedrockAncientCityPriorStrongholdStartModel` combines the initialized
linked-village list and this static fallback for a caller-supplied source seed.
It does not initialize the list or identify the native source seed; it also
does not predict the selected structure's layout or population draws.
For an explicitly supplied construction RNG, `buildBedrockStrongholdLayoutModel`
also accepts 1.19 as an experimental overlap estimate. Its root, pending-piece
traversal, weighted selection, depth gate, and selected corridor/five-way
construction routines match the 1.18 instructions after relocation. Other
piece rules and complete 1.19 layout parity remain unverified; this model does
not determine the construction RNG, retries, or which candidate starts exist.
`buildBedrockSelectedStrongholdLayoutModel` additionally derives the RNG for
an already selected start when the linked-village list has already been
initialized. The 1.19 start machinery matches 1.18 after relocation apart from
the dimension provider pointer's shifted field. The model assumes the supplied
seed is that provider's actual start seed; the provider class is unverified.
For seed 1, scanning the nine static regions around first-city chunk
(-107,-110) gives the nearest selected candidate at chunk (66,76), 186 chunks
away in Chebyshev distance. This bounded scan does not exclude linked-village
strongholds or establish a universal maximum stronghold footprint.
The 1.19 randomized stronghold stone selector also matches its 1.18 counterpart
after relocation, including all three float thresholds. The prison-hall and
five-way-crossing population methods have the same direct instructions apart
from relocations and virtual-method offsets shifted by eight bytes. The prison
shell's selector dispatch and loop are also pinned in the 1.19 executable.
`rollBedrockStrongholdStoneShellModel` consequently accepts 1.19 for an
explicitly supplied shell phase, but does not establish that a stronghold or
shell is present. The targets of the shifted slots and remaining piece methods
are not yet verified, so the complete per-piece population model remains
unavailable for 1.19.
The 1.19 mineshaft eligibility routine matches the decoded 1.18 routine after
relocation. `getBedrockMineshaftStartModel` accepts 1.19 to derive that
eligibility and the construction RNG state assuming the same caller seed as
1.18. A 1.19 structure-search path passes the low word from a source object's
+0x368 getter to this check and initializes its RNG with the audited native
random class. The start factory also passes that getter's low word to the
check and forwards the same RNG object to construction after a successful
check, subject to its start-map handling. In the modern generator the factory
and population use the same source pointer, established by the constructor
and both call chains. The overworld dimension constructor stores its incoming
provider as that pointer and passes the dimension to the generator factory.
Known vtables associate the getter slot with the saved
`RandomSeed` property. The source pointer's concrete class remains unverified,
so its world-seed mapping is not yet established.
`tests/bedrock_ancient_city_mineshaft_order_audit.py` checks both
pinned executables and the list handoff. For world seed 1, the eligibility
model finds starts at chunks (202,-272) and (203,-271). The reference-guided
layout model for the second start intersects all six affected chunks;
the first intersects four. Reproduce this with
`tests/bedrock_ancient_city_mineshaft_overlap_model.py <built-shared-library>`.
Assuming every modeled intersecting corridor from both starts passes its
liquid check and runs before the city chest, the probe's minimum/maximum
corridor draw ranges contain the inferred offset in all six affected chunks.
For example, chunk (199,-271) has a conditional range of 135..249 draws and
the saved chest's inferred offset is 232. These are loose bounds, not a match
of exact draws: other piece types and earlier city draws are excluded, and the
modeled pieces, start order, liquid checks and terrain masks are not confirmed.
The native 1.19 mineshaft start constructor also matches the 1.18 instruction
sequence after relocation, aside from five generator-field offset shifts;
three direct callees, including the initial room constructor, also match
after relocation. The corridor length-selection and child-expansion routines
match at the instruction level too. Other callees and global runtime state
are not all verified.
`buildBedrockMineshaftLayoutModel` accepts 1.19 for this explicit-RNG overlap
estimate, using the same reference-guided rules and height model as 1.18. The
matching native routines do not establish complete 1.19 layout parity, and
the function does not determine the terrain or population draws.
The 1.19 web/rail height predicate matches 1.18 apart from its chunk height-map
field moving from +0xab0 to +0xa68. `getBedrockMineshaftHeightRejectionModel`
accepts 1.19 when supplied that placement-time height value and chunk state;
it does not recover them from a saved world or determine whether they changed.
The 1.19 chunk loader dispatches tag 0x2b to a 512-byte read into +0xa68;
`tests/bedrock_ancient_city_biome_storage_native_audit.py` pins that path.
In raw SST records for the six affected chunks, each saved 256-column height
array has a minimum between 127 and 188, with an overall maximum of 202.
Reproduce the per-chunk ranges using
`tests/bedrock_ancient_city_overlap_probe.py <world-db-directory> --heights`.
Those records can be stale, omit WAL/manifest state, and do not establish that
the queried chunk was loaded or had the same values during population;
neighboring chunks can also be queried by corridor checks.
`tests/bedrock_ancient_city_mineshaft_web_heights.py <shared-library> <db>`
checks the reference-guided coordinates of all web-height queries for modeled
corridors in those six chunks, including outside-chunk probes. In this raw
SST scan, all 1,712 checked heights would allow their web RNG draws. Assuming
the modeled pieces actually ran and the relevant saved chunks were loaded with
those same heights at that time, this narrows chunk (199,-271)'s conditional
corridor draw range from 135..249 to 207..249; its chest offset is 232.
This remains a conditional calculation, not independent proof of those inputs.
`tests/bedrock_ancient_city_mineshaft_roof_probe.py <shared-library> <db>`
also reads the saved block palettes at the modeled three-block support roofs.
Across the six chunks it finds 192 rows with no air and 22 rows with air;
unsupported or absent subchunks are reported separately. As a basic check on
the palette indexing, three observed city chest coordinates decode as chests.
These are saved blocks, which may have been changed by later pieces or player
actions, and the script does not read the LevelDB manifest or WAL. They are
not sufficient to reconstruct the roof state when the corridor ran.
For chunk (199,-271), a conditional replay now reproduces the saved city
chest seed 1382032883 without supplying its offset as an RNG skip. It constructs
the modeled mineshaft at (203,-271), processes its four intersecting corridors
in modeled order, and assumes its two crossings consume no external RNG. The
roof masks inferred from saved blocks are 7, 3, 2, and 3; all 72 web probes pass
using the saved heights. The rail corridor has five floor probes inside the
population chunk; all five saved blocks are deepslate. With those supplied
inputs, the four corridor exit offsets are 81, 133, 180, and 232, followed by
the observed chest seed. `bedrock_mineshaft_stages` includes this replay.
The five predicted rail rolls also agree with the saved sequence air, rail,
air, rail, rail at (3192,-2,-4336)..(3192,-2,-4332); the five blocks directly
below are deepslate. `tests/bedrock_ancient_city_mineshaft_rail_probe.py <db>`
reproduces those raw SST observations. These block matches provide an
additional check on the assumed RNG position and do not establish that the
saved blocks or height maps were identical during population.
The saved blocks and heights are not a population-time snapshot, the model's
1.19 layout and start selection remain unverified, and other intervening RNG
consumers or different piece order could change the result. The exact match
is evidence for this explanation, not a general prediction guarantee.
Applying the same saved-height and saved-roof assumptions to chunk (199,-272)
does not reproduce its chest offset 527: the two possible modeled start orders
give 531 and 529 when all 22 in-chunk rail-floor checks are assumed eligible.
`tests/bedrock_ancient_city_mineshaft_two_start_replay.py <shared-library>`
reproduces these results. If the second order is used and only one of the last
corridor's three rail checks consumes a word, the replay reaches 527; that is
only a sensitivity example. Its three saved floor blocks are stone, and the
placement-time floor, start ordering, exact layout, liquid checks and other
stream consumers remain unverified. A match obtained by choosing the missing
draw count is not independent confirmation.
The 1.19 per-feature dispatcher walks the start map's linked-list head in
forward order. Start creation inserts through an FNV-hashed unordered-map
helper; insertion into an empty bucket occurs before the list sentinel, and
the occupied-bucket and rehash paths use existing map state. The instructions
are checked by `tests/bedrock_ancient_city_mineshaft_order_audit.py`. Therefore
coordinates alone do not establish which of the two starts runs first; actual
insertion, loading and rehash history still need to be established.
The saved rail sequence for that last corridor is rail, rail, air, with stone
under all three positions. Under the same assumptions and three rail draws,
the first start order predicts air, rail, air; the second predicts air, rail,
rail. The single-draw sensitivity case also predicts air for its first roll,
so it does not explain the saved first rail under those assumptions. These
observations can be reproduced with the two-start replay and
`tests/bedrock_ancient_city_mineshaft_rail_probe.py <db> --two-start`.
Later writes or stale saved records can still change the apparent pattern.
With those same masks and three rail draws, trying 0..50 additional draws
before both structures yields no combination of start order and prefix that
matches both the observed rail pattern and chest offset. This finite search
does not rule out different intermediate draws or placement conditions.
The lower start (203,-271) has two rail corridors in this chunk. Assuming it
runs first and the saved roof, height and floor observations match population,
the replay's nine and ten rail outcomes match all 19 saved rail/air cells;
the predicted rail-word offsets are 99..107 and 184..193. Processing the
other modeled start first matches neither full pattern. The C mineshaft test
retains these conditional checks, and the saved cells can be inspected with
`tests/bedrock_ancient_city_mineshaft_rail_probe.py <db> --two-start-lower`.
This favors the lower-start-first explanation but does not prove ordering or
resolve the later upper corridor and final chest-seed discrepancy.
An alternative conditional replay now reproduces the upper rail pattern and
the chest seed without changing any saved roof masks. The last two web-height
queries of upper piece 48 are at (3167,24,-4350) and (3167,24,-4348), both in
chunk (197,-272), two chunks west of the population chunk. If that chunk is
unavailable while the four other queried neighbor chunks are available, those
two web attempts consume no RNG; the upper corridors exit at offsets 422 and
527, their three rail rolls match the saved pattern, and the next chest seed is
275800251. The C mineshaft test checks this sequence. The two-start replay
enumerates the 32 fixed availability combinations of the five queried
neighbor chunks and finds this single combination under the other supplied
terrain, layout and start-order assumptions. Actual chunk availability and
ordering were not observed; this is a coherent explanation, not proof.
If the lower start runs first, all web probes pass, and the saved rail floors
were eligible, an exhaustive search of the two upper corridors' four-bit roof
masks finds four combinations reproducing both the upper rail pattern and the
chest seed: (13,7), (13,11), (14,7), and (14,11). All four require one absent
roof in each upper corridor; the saved blocks show masks (15,15). One such
conditional replay is retained in `bedrock_mineshaft_stages`. These masks were
chosen by searching for the observed result and are not independently observed
at placement time; other missing state could explain the same discrepancy.
All four hypothetical missing-roof checks read outside the population chunk.
However, a fixed unavailable-neighbor explanation alone cannot produce any of
the four masks if unavailable chunk reads return air and the saved non-air
blocks also match population-time blocks:
sections 0/1 of piece 45 query the same two neighboring chunks, and sections
1/2/3 of piece 48 query the same neighboring chunk. The finite enumeration in
`tests/bedrock_ancient_city_mineshaft_roof_availability.py <shared-library> <db>`
finds no matching mask with a fixed availability state per source chunk. This
does not rule out availability changing between checks, earlier terrain or
block differences, a different layout, or other unmodeled RNG consumption.
As a weak cross-version diagnostic only, the experimental 1.18 base-terrain
model predicts stone at all twelve blocks in the four candidate roof rows.
`tests/bedrock_ancient_city_roof_terrain_estimate.c` reproduces this calculation
when linked against the library. It omits structure adaptation, blending,
surface and population writes; 1.19 terrain parity is not established, so
these numbers cannot determine the actual 1.19 placement-time roof state.
The 1.19 modern population routine constructs a block source whose +0x10
getter returns the same air object checked by the roof routine when its chunk
lookup returns null. This constructor, vtable, lookup branch and roof comparison
are checked in `tests/bedrock_ancient_city_mineshaft_order_audit.py`. The
population constructor enables the lookup branch that accepts a chunk only
when its state byte at +0xb9 is at least 2, unless the source's earlier cached
chunk fast path applies. Which neighboring chunks met those conditions at
each roof check remains unresolved.
Spider corridors have an additional interior phase of 30 floats per section,
followed by one bounded-three spawner-position attempt after each section's
web rolls until a spawner is placed. The explicit-state helpers
`rollBedrockAncientCityPriorSpiderInteriorModel` and
`rollBedrockAncientCityPriorSpiderSpawnerAttemptModel` expose these draws;
the caller must supply whether prior placement succeeded and must model the
intervening ceiling, support, and web phases in the correct order. The helpers
do not establish block placement or determine terrain-dependent conditions.
`rollBedrockAncientCityPriorCorridorRngModel` composes those phases with the
rail or non-rail path, given the liquid-check result, placement-time masks, and
the section where a spawner was already or first placed. This is conditional
RNG accounting for one piece, not an automatic world-seed-to-offset model.
The 1.19 mineshaft crossing placement routine matches the 1.18 instructions
after relocation; the 1.18 audit found no use of its incoming population RNG.
This does not prove that other pieces or their environment checks consume no
draws, or that a modeled crossing is actually placed.
The support-piece RNG routine matches after relocation except for a shifted
block-writer vtable slot; its torch probability helper matches as well. The
city-specific `rollBedrockAncientCityPriorSupportRngModel` models this one
stage from an explicitly positioned shared RNG and caller-supplied roof test.
It does not determine the roof condition or preceding draws.
`rollBedrockMineshaftRailCorridorRngModel` also accepts 1.19 for a rail
corridor without spiders. Its ceiling, support, eight web attempts per section,
and rail draws are modeled in native order. The 1.19 audit checks these call
sites, probabilities, and the web helper against the older executable. The
caller must supply the placement-time roof, web and rail eligibility results,
and the initial liquid check must have passed. Neither model reconstructs the
placement environment, and neither has an independent 1.19 runtime observation.
This makes mineshaft population a concrete explanation for the offsets, but
does not prove the starts were generated, their 1.19 piece layouts match the
reference, or their exact RNG consumption. Those remain necessary before
automatically predicting the chest seeds.

## Fixed potion data

The 1.19.0.5 potion entry applies a count range and fixed data value 30.
Static inspection identifies the native `set_data` loader and its apply
overloads; several paths call the inclusive range helper `0x276b780`. When
that helper is called with an integral fixed range `[30,30]`, it still consumes
one RNG word before reducing modulo one. The pinned call sites and helper are
checked by `tests/bedrock_ancient_city_set_data_native_audit.py`.
The apply routine also contains item-dependent branches; the static audit alone
does not identify the potion branch. The opened potion chest at
(-1698,-50,-1786), saved seed 115684204, matches all 27 model slots when the
fixed-range draw is consumed and potions become individual stacks before
randomized splitting. This is one game observation, not exhaustive validation.

## Opened chest observations

The installed templates identify local chest positions and loot-table references;
they do not establish which pieces were placed or their world transformations.

After the user opened the first chest and saved, its block-entity record had
items in slots 1, 3, 5, 6, 8, 9, 18, 19, 20 and 22. The explicit saved-seed
inventory model agrees with all 27 slots, including empty slots, counts and
item IDs; the regression fixture is in `tests/bedrock_loot.c`. This single
chest contains no enchantments, stew effects or potions. A second opened chest
at (-1854, -48, -1821), with saved seed 1376910688, also matches all 27 slots;
its observed inventory is retained in the same test. A third chest at
(-1847, -47, -1813), seed 1907252808, contained enchanted iron leggings
(enchantment ID 4, level 4) and a potion with data 30. The current model
correctly returns unsupported for that seed because the enchantment remains
unmodeled. These samples do not verify world-to-chest seeding.

An opened ice-box chest at (-1803,-50,-1853), seed 70831195, matches all 27
inventory slots. It contains no suspicious stew. An opened chest at
(-1678,-50,-1862), seed 733926776, contains
an enchanted book with Swift Sneak ID 37 at level 1. The inventory model matches
all 27 slots, including the book ID and enchantment metadata in that case.

## Level-based enchantment RNG boundary

Read-only inspection of the installed 1.19.0.5 executable (SHA-256
`7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5`)
shows why the saved loot seed is insufficient by itself for the leggings in
the third observation. The loot function's apply path at RVA `0x276dac0`
samples its level range through `0x276b780` using the supplied loot RNG, then
calls item enchanting at `0x27228d0`. Its enchantment generator `0x2722f90`
calls `0x45e150`, which accesses Windows thread-local storage, and draws from
that returned RNG. The loot RNG is not passed to the enchantment generator.
The saved seed therefore does not determine the enchantment without the
additional native thread state. That state is initialized lazily per thread:
TLS object initializer `0x64ea0` installs the vtable `0x143e22d20` whose `+0x10`
slot reaches constructor `0x46a190`, and that constructor seeds an
`std::mt19937` at object `+0x20` from the imported
`MSVCP140_APP.dll ?_Random_device@std@@YAIXZ`. Consequently enchantment
outcomes are not deterministic from the world seed or saved loot seed. The key
instruction, vtable, TLS-object and import anchors are checked by
`tests/bedrock_ancient_city_enchant_audit.py`.
The partial raw-loot APIs can continue past iron and diamond leggings, recording
the loot-RNG level passed to enchanting (20..39 and 30..50 respectively).
They do not generate or predict the resulting enchantments or NBT. For saved
seed 1907252808 the model selects iron leggings and an input level of 20;
this level is not observable in the saved enchantment. Other rolls, including
the potion branch, have limited game verification as described above.
`generateBedrockAncientCityPartialInventoryModel` also places these leggings,
marking their enchantments unresolved. For that saved seed it matches every
observed item, count, data value and slot; the observed leggings' actual
enchantment remains deliberately unspecified by the model.

## Randomly enchanted books

The 1.19 `enchant_randomly` path draws one loot-RNG word modulo 30 and passes
the result to the item-enchant helper. The latter uses a separate thread-local
RNG, as with level-based enchanting. These call sites and the factory are
checked by `tests/bedrock_ancient_city_random_book_native_audit.py`.
The partial raw and inventory APIs continue after that draw and mark the
book's conversion and enchantments unresolved. The inventory result keeps the
input book ID and sets `itemIdentityUnresolved`; the item may be converted to
an enchanted book. The input level may be zero. The full inventory API still
rejects this selection. Three recovered chests match all slot positions, counts,
and other item data when their observed enchanted books are compared with the
marked unresolved input books; actual conversion and enchantments are not
predicted.

## Diamond hoe damage

The partial models also process the ancient-city diamond hoe's `set_count`,
`set_damage` and enchantment-level draws. Native `set_damage` uses one loot
RNG draw and float arithmetic, then applies the resulting damage to the item;
the instruction path is pinned by `tests/bedrock_ancient_city_hoe_damage_native_audit.py`.
The model uses a maximum durability of 1561 and records the damage separately
from legacy item data. Three recovered chests match modeled hoe damage values
18, 227 and 187. Their actual enchantments remain unresolved because of the
separate thread-local RNG.

## Swift Sneak level selection

The 1.19.0.5 loot table specifies one `specific_enchants` entry for Swift
Sneak with levels 1 through 3. Native registration identifies Swift Sneak as
enchantment ID 37. The specific-enchantment apply path at `0x2796b10` draws
from the supplied loot RNG, reduces the raw word modulo the inclusive range,
and then attempts to apply that enchantment. The relevant loader, vtables,
registration and draw instructions are pinned by
`tests/bedrock_ancient_city_swift_sneak_native_audit.py`.
`rollBedrockAncientCitySwiftSneakLevelModel` exposes just that level draw from
an explicitly positioned RNG. The inventory model represents the converted
book and enchantment ID and level; one level-1 book has been observed. The opt-in
`generateBedrockAncientCityPartialLootModel` continues raw loot RNG past Swift
Sneak selections and labels their selected levels, leaving the raw table item
as a book and treating application and saved NBT as unresolved. Saved seed
733926776 gives a level-1 attempt, matching the opened chest described above.
Other unmodeled functions still return `BEDROCK_UNSUPPORTED` atomically.

## Ice-box stew effect

Both native 1.19.0.5 `set_stew_effect` apply overloads check whether the loot
context's pointer at offset 8 is non-null, then check for a resolved suspicious
stew item. If both conditions pass, they select one configured effect using
the supplied RNG. The ice-box table configures IDs 0 and 3. Their call sites,
item identity and context check are pinned by
`tests/bedrock_ancient_city_stew_native_audit.py`. The normal saved-seed
block-entity fill path passes its non-null source object as that context field;
its call chain is pinned by the same audit.

`rollBedrockAncientCityStewEffectModel` models the conditional draw for an
already selected valid stew. `generateBedrockAncientCityPartialLootWithContextModel`
continues raw ice-box rolls with the caller-supplied pointer-presence flag and
marks attempted effects. The ordinary raw and inventory APIs model the normal
chest context and accept stew selections. `generateBedrockAncientCityPartialInventoryWithContextModel`
also permits an explicit context-pointer presence input. The inventory model
records selected effect IDs separately and uses them as the item data value.

In the seed-1 world, an opened ice-box chest at (3137,-50,-4416) contained six
individual suspicious stews, all with data 0 and no effect NBT in the observed
record. The full 17 occupied slots match the contextual partial inventory
model with context present and seed 543307791, the first modeled population
draw for chunk (196,-276). The unopened chest seed was not recovered, so that
seed and context are inferred from the match. The model selected effect 0 for
the original stew stack. A second opened ice-box chest at (3225,-50,-4462),
with independently saved unopened seed 177918990, matches all 11 occupied
slots with context present. It contains three individual stews with data 3 and
no effect NBT, consistent with the modeled selection of effect 3. This verifies
both configured effect IDs in these samples, not all seeds or custom contexts.
Raw database records can be stale or incomplete.

Static inspection also shows that successful specific-enchantment application
can call a conversion helper, and that helper refers to the global string
initialized as `minecraft:enchanted_book`. The helper first checks the input
item and is conditional; these instruction anchors are included in the Swift
Sneak audit. The opened chest confirms conversion to an enchanted book with
ID 37 and level 1 in that case; the partial result still leaves conversion
and saved NBT unresolved for callers.

## Area search and fifth saved city

`bedrock_ancient_city.h` exposes `findBedrockAncientCityChestsModel()`, which
composes the regional candidate, start rotation/center, experimental climate
candidate estimate and corrected piece/chest model over an inclusive block
rectangle. Candidate chunk origins must lie inside the rectangle; all modeled
chests of a selected city are returned. It supports:
- `BEDROCK_ANCIENT_CITY_BIOME_ANY` (all candidates; inconclusive estimates use
  `deepDark = -1`),
- `BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_ESTIMATE`, and
- `BEDROCK_ANCIENT_CITY_BIOME_DEEPDARK_CERTIFIED`.

The search is bounded by `maxRegions` and uses no heap. It is still a model,
not a game-existence or viability guarantee, and does not determine chest loot
seeds.

A fifth seed-1 city in raw saved records is region `(9,-12)` with candidate
origin `(3600,-4416)`, rotation 0, center template 2 and 29 modeled chests.
Two unopened saved chests `(3498,-44,-4445)` (seed `722687303`) and
`(3499,-47,-4394)` (seed `479527410`) match modeled positions. The second seed
matches the city-only first draw for chunk `(218,-275)`; the first does not match
offsets 0 through 9 in its chunk `(218,-278)`, consistent with earlier shared
stream consumers. The climate candidate estimate is certified Deep Dark for
this region. Neighboring region `(10,-12)` is estimated non-Deep-Dark, which
the area-search test uses to check filtering. SST records can be stale or
partial; only the two observed chests are recorded, not the full city.

The installed 1.19.0.5 enchantment RNG is a lazily constructed thread-local
`std::mt19937` initialized from the `std::random_device` import
(`MSVCP140_APP.dll ?_Random_device@std@@YAIXZ`) in constructor `0x46a190` via
`0x45e150`. Therefore enchantment outcomes for leggings, hoes and random books
are not deterministic from the world seed or saved loot seed. The partial
loot/inventory models expose the loot-RNG inputs and unresolved markers without
inventing that state.

## Bedrock 1.20.0.1 ancient-city support

The installed 1.20.0.1 executable (SHA-256
`fefd76c27defadc9ed269bf8ce3509ea4dfaed6d7049f74b3f83e8065a566789`) keeps the
same 58 ancient-city NBT templates byte-for-byte and the same city-center
selection/start rotation call shape. Its structures pool differs from 1.19:
the three camp templates are back in the main `ancient_city/structures` pool
(22 weighted entries including `empty_element`) and there is no
`ancient_city/structures_camp` string or pool. The ordered pool constants are
pinned by `tests/bedrock_ancient_city_120_pool_native_audit.py`. Both releases
use the same template catalog and chest model, but the pool layout changes the
piece traversal and therefore chest positions.

The 1.20.0.1 `vanilla_1.20.0` ancient-city loot table is the same first pool
(5-10 rolls, weight 86) plus a second one-roll pool:
- `empty` weight 75 (no item stack),
- `minecraft:ward_armor_trim_smithing_template` weight 4,
- `minecraft:silence_armor_trim_smithing_template` weight 1.

The ice-box table is unchanged. `getBedrockAncientCityLootTable()` selects the
release-specific table, and the loot model skips empty selections while still
consuming their roll.

In the seed-1 1.20.0.1 saved world, region `(-5,-5)` has candidate origin
`(-1760,-1840)`, rotation 3, center template 1 and 98 modeled pieces with 26
modeled chests. All 15 raw saved chest records in that area match modeled
positions and loot types. The opened chest at `(-1741,-44,-1928)` contains a
silence smithing template in slot 23, two Swift Sneak books (levels 1 and 3),
and diamond leggings whose enchantment uses the non-deterministic TLS RNG.
Its chunk `(-109,-121)` has a single modeled city chest; the first shared
population draw gives loot seed `334633487`, whose partial inventory model
matches all 23 occupied slots, their counts/data/items, Swift Sneak levels and
the silence template slot. The saved unopened 1.20 chest seeds at offsets 0
or 3 also match the population-seed formula for their chunks. These are raw
log/database observations, not a consistent snapshot or proof for all seeds.

## Bedrock 1.21.0.3 support

The installed 1.21.0.3 executable (SHA-256
`c424c50a7654beffc5243b2040fcce48e6fb11c75e5625bae9ca9f1a7be9edf2`) has the
same 58 ancient-city NBT templates and the same 1.20.0 loot-table files as
1.20.0.1. Its structure-pool initializer matches 1.20: the three camps remain
in the 22-entry `ancient_city/structures` pool with no separate camp pool.
The pool/start anchors are checked by
`tests/bedrock_ancient_city_121_pool_native_audit.py`. Seed-1 region `(-5,-5)`
therefore keeps candidate origin `(-1760,-1840)`, rotation 3, center 1 and 98
pieces / 26 modeled chests. All 16 raw saved chest records in that area match
modeled positions and chest types, including the opened silence chest at
`(-1741,-44,-1928)`.

The 1.21 inventory fill path changed relative to earlier releases. Raw loot
roll consumption still matches the existing table model, but the available
27-slot shuffle (26 draws) now consumes the **continuing main loot RNG** before
splitting, splitting continues from that same RNG, and the finalized-item
shuffle also continues that RNG after splitting. Earlier releases instead
reseed two independent shuffle MT streams from the loot seed. The resulting
inventory model matches:

- the opened `(-1741,-44,-1928)` chest: chunk `(-109,-121)`, first population
  draw `334633487`, all 15 occupied slots including the silence template in
  slot 15, Swift Sneak books at levels 1 and 3, and 9+1 books / 3+1+1 bones;
- the opened `(-1885,-47,-1821)` chest: chunk `(-118,-114)`, offset-0 seed
  `1449953756`, all 15 occupied slots including eight split book stacks.

Saved unopened 1.21 chest seeds also match population-stream offsets 0/1 for
their chunks (seven records in the fixture). These are raw SST/WAL
observations, not a consistent database snapshot or proof for every seed.

## Bedrock 1.21.90.3 support

The installed 1.21.90.3 executable (SHA-256
`160807bf2708d536dc7c9f20e64bed44ca076706de80e834967faa5f7cebc632`) retains the
same 58 ancient-city NBT templates and the same 22-entry main structures pool
(camps included, no separate camp pool). The pool groups are pinned by
`tests/bedrock_ancient_city_12190_pool_native_audit.py`.

The `vanilla_1.21.90` ancient-city loot table differs from earlier releases
while keeping the same entry order/weights (total weight 86) and trim pool:
- entry 8 is `minecraft:leather` with `set_count` 1..5 instead of fixed-count
  saddle;
- entry 22 is a potion with `set_count` 1..3 followed by draw-free
  `set_potion` id `strong_regeneration` instead of fixed-range `set_data`;
  the saved stack still has damage/data 30.

The 1.21 single-stream inventory shuffle pipeline still applies. In the
seed-6754 saved world, region `(27,7)` has candidate origin `(10528,2912)`,
rotation 1, center template 3, 75 pieces and 17 modeled chests. Eight raw
saved chest records match modeled positions/types, and all eight saved seeds
match chunk population offsets 0. The opened silence-trim chest at
`(10460,-47,2937)` also retained unopened log record `LootTableSeed`
`1922664298`, which equals the first population draw for chunk `(653,183)`.
Its partial inventory model matches all nine occupied slots including the
silence template in slot 20. A second opened chest at `(-11397,-50,971)`,
chunk `(-713,60)`, offset-0 seed `1551703097`, matches all ten occupied slots;
it contains four leather, three potions with data 30, a ward template and books,
validating the 1.21.90 leather and draw-free `set_potion` behavior.

## Bedrock 1.21.130.4 support

The installed 1.21.130.4 content (the XboxGames Windows desktop package) keeps
the same 58 ancient-city NBT templates as 1.21.90.3. Its newest ancient-city
behavior-pack loot-table override remains `vanilla_1.21.90` (there is no
`vanilla_1.21.130` override), so the 1.21.90 leather and draw-free
`set_potion(strong_regeneration)` table and the 1.21 single-stream inventory
shuffle pipeline apply unchanged.

In the seed-89 1.21.130.4 saved world, region `(-16,-7)` has candidate origin
`(-6000,-2496)`, rotation 3, center template 1, 106 pieces and 22 modeled
chests. Five raw saved chest records in that city match modeled positions/types,
including the opened silence chest at saved NBT coordinate
`(-5936,-44,-2394)` (the requested coordinate used Y=-43; the saved log record
and modeled chest are Y=-44). The four unopened saved chest seeds in the city
match chunk population offsets 0. For the opened silence chest, chunk
`(-371,-150)`, the first population draw is `1432476071`; its partial inventory
model matches all seven occupied slots, including the silence template in slot
25. The unopened record seed itself was not retained in the scanned WAL/SST
records.

## Bedrock 1.26.10.4 support

The installed 1.26.10.4 content keeps the same 58 ancient-city NBT templates
and 22-entry camps-in-main-pool structure layout. Its `vanilla_1.26.10`
ancient-city loot table removes the `name_tag` entry from pool 0, leaving 27
entries with total weight 84; the trim pool is unchanged. The special-function
entries after the removal shift one index earlier (diamond hoe 4, diamond
leggings 10, Swift Sneak book 11, iron leggings 18, random book 22), which the
loot model handles per release. The 1.21 single-stream inventory shuffle
pipeline continues to apply.

In the seed-45 1.26.10.4 saved world, region `(-13,-19)` has candidate origin
`(-4880,-7216)`, rotation 2, center template 2, 84 pieces and 23 modeled
chests. Eleven raw saved chest records in that city match modeled
positions/types, including the opened silence chest at `(-4790,-49,-7262)`.
The saved unopened record seed for that chest is `695717252` (population stream
offset 532 in chunk `(-300,-454)`; nearby city chest `(-4822,-50,-7259)` has
offset 454, indicating earlier stream consumers). The 27-entry table model with
that saved seed matches all 13 occupied slots, including the silence template
in slot 13 and the data-30 potion in slot 20.

## Bedrock 1.26.30.5 support

The user installed Bedrock 1.26.30.5. The installed
`Content/data/behavior_packs/vanilla/structures/ancient_city` templates remain
the same 58 NBT templates. There is no `vanilla_1.26.20` or `vanilla_1.26.30`
ancient-city loot override, so the effective ancient-city table remains
`vanilla_1.26.10/loot_tables/chests/ancient_city.json` (27 entries, total
weight 84, `name_tag` removed, trim pool unchanged). The executable remains
read-permission denied, so no new native executable audit was added. The
`MCBE_1_26_30` release identifier and wiring were added using the existing
1.26.10 table, the 1.20+ pool layout and the 1.21 single-stream inventory
pipeline.

The world at
`C:\Users\noten\AppData\Roaming\.minecraft_bedrock\installations\noten\1.26.30.5\packageData\Users\14685817319886899459\games\com.mojang\minecraftWorlds\M-Gusa5Xe+c=\db`
has `RandomSeed = 98`, `InventoryVersion = "1.26.30"`,
`lastOpenedWithVersion = [1, 26, 30, 5, 0]` and experiments off. Its modeled
region `(11, 9)` has candidate origin `(4336, 3504)`, rotation 1, center
template 2, 95 pieces and 30 modeled chests. The 18 saved chest positions from
LDB/WAL in this city match modeled positions and loot types, including the
target at `(4417, -49, 3488)` with `earlierCityChests = 0`. Eight independent
unopened LDB chest seeds match the population-stream formula at offset 0 for
their chunks:
- `(4237,-50,3483)` chunk `(264,217)` seed `1047924955`
- `(4293,-50,3486)` chunk `(268,217)` seed `2029096044`
- `(4310,-37,3446)` chunk `(269,215)` seed `881620373`
- `(4322,-48,3535)` chunk `(270,220)` seed `1671319167`
- `(4322,-48,3551)` chunk `(270,221)` seed `523166974`
- `(4350,-50,3534)` chunk `(271,220)` seed `1725280384`
- `(4350,-50,3550)` chunk `(271,221)` seed `1532327678`
- `(4403,-50,3410)` chunk `(275,213)` seed `2038569443`

### Resolved roll-order discrepancy

The opened target chest at `(4417,-49,3488)`, chunk `(276,218)`, retained only
its cleared opened BlockEntity record in the WAL; no earlier unopened
`LootTableSeed` record was found. Its 13 occupied slots are:
- slot 1 `minecraft:sculk` x1
- slot 3 `minecraft:experience_bottle` x1
- slot 5 `minecraft:coal` x4
- slot 7 `minecraft:experience_bottle` x1
- slot 8 `minecraft:sculk` x1
- slot 10 `minecraft:music_disc_13` x1
- slot 11 `minecraft:glow_berries` x1
- slot 12 `minecraft:silence_armor_trim_smithing_template` x1
- slot 16 `minecraft:sculk` x1
- slot 17 `minecraft:disc_fragment_5` x1
- slot 19 `minecraft:coal` x9
- slot 20 `minecraft:sculk` x1
- slot 21 `minecraft:enchanted_book` with Swift Sneak id 37, level 1

The previous puzzle was that population offset 509 in chunk `(276,218)` gives
seed `634118995`. Under the earlier float-then-rolls pool model, `5 + w1 % 6`
is 10 rolls and the resulting inventory has extra leggings, hoe and candle.
That seed's first pool word gives `5 + w0 % 6 = 7` rolls. In 1.26.30 the pool
`rolls` range draw is consumed before the default zero-`bonus_rolls` float
draw; both still consume one word, so subsequent item draws start at the same
word as before. With that order, seed `634118995` produces 7 pool-0 entries
plus the trim pool's silence template and matches all 13 observed target slots
exactly, including the coal splits (4 and 9), the four individual sculk
stacks, the two experience bottles, the silence trim template and Swift Sneak
level 1.

Other opened offset-0 chests in this city independently distinguish the two
orders:
- `(4240,-48,3541)`, chunk `(265,221)`, seed `549719136`: old order gives
  `5 + w1 % 6 = 9` rolls (26 modeled slots); 1.26.30 order gives
  `5 + w0 % 6 = 5` rolls (10 slots), matching all 10 observed item stacks and
  counts, with the saved iron-leggings enchantment left unresolved.
- `(4267,-47,3522)`, chunk `(266,220)`, seed `732678319`: old order gives
  8 rolls and mismatches; 1.26.30 order gives 10 rolls and matches all 25
  observed slots exactly.
- `(4220,-37,3479)` seed `88984473`, `(4267,-49,3462)` seed `1258416296`, and
  `(4267,-49,3538)` seed `451548344` happen to have `w0 % 6 == w1 % 6`, so
  both orders give the same roll count; the last still differs only by the
  unresolved random-book conversion to an enchanted book.

The target's population offset 509 is also within the previously modeled
seed-98 mineshaft conditional range 315..528 for chunk `(276,218)`, so
earlier stream consumption remains the explanation for the non-zero offset.
The target seed itself was inferred from its inventory match because the
unopened record was not retained; the offset and slot match are observation-
based rather than a native instruction audit. Earlier releases retain the
old float-then-rolls order: for example the validated 1.26.10 chest seed
`695717252` has `w0 % 6 = 4`, `w1 % 6 = 1`, so changing its order would change
its modeled roll count from 6 to 9 and break its validated inventory.
The new 1.26.30 fixtures are in
`tests/bedrock_ancient_city_1_26_30_observations.h`.

### Provenance/tooling notes

- WAL parsing used the raw LevelDB log format (32 KiB blocks, CRC/length/type
  headers, WriteBatch sequence/count + put records), decompressing chunk
  subchunk values with raw deflate/zlib to inspect palettes.
- `C:\Users\noten\AppData\Roaming\.minecraft_bedrock\versions\1.26.30.5`
  contains the MSIXVC package rather than an extracted executable/data tree;
  the installed XboxGames executable remains permission-restricted, while
  `C:\XboxGames\Minecraft for Windows\Content\data\behavior_packs` is
  readable for asset checks.

## Bedrock 1.26.50.4 support

The user installed Bedrock 1.26.50.4 and identified it as the counterpart of
Java Edition 26.3. The installed
`Content/data/behavior_packs/vanilla/structures/ancient_city` directory still
has the same 58 NBT templates. There is no `vanilla_1.26.20`, `1.26.30`,
`1.26.40` or `1.26.50` ancient-city loot override, so the effective ancient-city
table remains `vanilla_1.26.10/loot_tables/chests/ancient_city.json` (27
entries, total weight 84, `name_tag` removed, trim pool unchanged). The
`vanilla_1.26.50/__brarchive/loot_tables/chests.brarchive` archive
contains only `abandoned_camp_common_chest.json` and
`abandoned_camp_secret_chest.json`, with no `ancient_city.json` entry (the
substring `ancient_city` appears only in a `buried_ancient_city` map
destination). The executable
remains read-permission denied, so no new native executable audit was added.
`MCBE_1_26_50` was wired to the 1.26.10 table, the 1.20+ pool layout, the
1.21 single-stream inventory pipeline and the 1.26.30+ roll-before-bonus pool
order.

The saved world at
`C:\Users\noten\AppData\Roaming\.minecraft_bedrock\installations\noten\1.26.50.4\packageData\Users\14685817319886899459\games\com.mojang\minecraftWorlds\8HBbdgIijRU=`
has `RandomSeed = 14`, `InventoryVersion = "1.26.50"` and
`lastOpenedWithVersion = [1, 26, 50, 4, 0]`. Its `level.dat` uses the same
little-endian NBT payload with an 8-byte length prefix before the root tag.
Modeled region `(-13, 4)` has candidate origin `(-4880, 1696)`, rotation 2,
center template 3, 93 pieces and 30 modeled chests. The 22 saved/opened chest
positions found in LDB/WAL records in this city match modeled positions and
loot types, including two ice-boxes and the target at `(-4852, -47, 1660)`.
Nine unopened saved seeds match population-stream offsets 0 or 1 for their
chunks:
- `(-4892,-50,1581)` ice-box, chunk `(-306,98)`, offset 0, seed `1014448391`
- `(-4863,-49,1635)`, chunk `(-304,102)`, offset 0, seed `77346381`
- `(-4860,-47,1626)`, chunk `(-304,101)`, offset 0, seed `112903690`
- `(-4852,-47,1626)`, chunk `(-304,101)`, offset 1, seed `715714362`
- `(-4851,-44,1599)`, chunk `(-304,99)`, offset 0, seed `730877300`
- `(-4860,-47,1660)`, chunk `(-304,103)`, offset 0, seed `325051378`
- `(-4838,-49,1729)`, chunk `(-303,108)`, offset 0, seed `1759878653`
- `(-4779,-50,1630)`, chunk `(-299,101)`, offset 1, seed `138525779`
- `(-4771,-50,1634)`, chunk `(-299,102)`, offset 0, seed `588043708`

The target chest at `(-4852,-47,1660)` is opened and its unopened record was
not retained. It is in chunk `(-304,103)`, which also has the earlier modeled
city chest `(-4860,-47,1660)` with saved offset-0 seed `325051378`. Population
offset 1 for the chunk gives seed `1830499872`. Its first two MT words give
`w0 % 6 = 3` and `w1 % 6 = 5`, so the old float-before-rolls order would draw
10 pool-0 rolls, while the 1.26.30+ roll-before-bonus order draws 8. The
corrected order generates the target's 18 occupied slots exactly, including
the silence trim template, split books/sculk/candles and the iron leggings;
the observed iron-leggings enchantment (id 3, level 3) remains unresolved
because the separate thread-local enchanting stream is not predicted. The new
fixtures are in `tests/bedrock_ancient_city_1_26_50_observations.h`.

The partial loot model now also selects the 30..50 diamond-leggings
enchantment input-level range for the shifted new-layout entry index 10;
previously that metadata range still checked the old index 11 while iron
leggings correctly used 20..39.
