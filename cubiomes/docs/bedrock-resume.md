# Bedrock 1.18.30: resume checkpoint

## 2026-11-25: 3D sampler implementation started

Biome-storage cleanup layouts (2026-11-26): `2b39300` selects among nine
concrete palette-storage constructors (with one repeated fallback). The pinned
RNG audit verifies all nine constructors' installed vtables and their first
slots, and verifies each corresponding destructor body calls only the shared
allocator deallocation thunk. This classifies cleanup for those constructed
layouts, subject to the allocator qualification below. It does not prove that
all preexisting/replaced chunk entries have one of those layouts or settle
other provider descendants. Surface-entry RNG remains unresolved.

Provider jitter/storage trace (2026-11-26): `2edd9c0`, the provider's
coordinate-jitter selection helper, is a single decoded body with no calls,
indirect jumps or outside branches; the pinned audit checks it. The following
`2b14f90` chunk biome-storage path locks chunk+0x260, replaces entries in the
chunk+0x148 array and invokes virtual cleanup on displaced objects. Its lock,
error and unlock imports and three virtual cleanup sites are pinned, but the
dynamic cleanup types and their descendants are not yet classified. RNG audit
passes 251 anchors; no full surface-entry RNG proof or game parity claim.

Provider classifier call graph (2026-11-26): the concrete provider's
`3212f70` biome classifier calls distance helper `3211da0`, recursive tree
walk `3212ee0`, and the compiler stack checker. The pinned audit checks their
exact call lists, no indirect calls/jumps, and no outside branches except the
stack check's known fast-fail. These bodies contain no known MT/workspace calls.
Together with the previously closed climate sampling graph this narrows the
provider trace; other provider helpers, aliases and custom implementations
remain open. RNG audit passes; no production RNG-position claim is made.

Provider climate sampler call graph (2026-11-26): concrete provider's
`33ad790` climate path has a closed decoded call graph of four unwind bodies:
it calls `3053db0`, which calls `3052d80`, which calls `3052e80`. The pinned
audit checks exact call lists, no indirect calls/jumps and no branch outside
each body. None of these bodies calls the known MT/workspace entry points.
This closes the direct climate sampling graph only; it does not prove memory
non-aliasing, provider classification/other helpers, dynamic provider choices
or the full surface-entry stream. RNG audit passes with 240 anchors.

Absent-blend provider ownership (2026-11-26): on the null +0xc40 branch,
factory `3356b20` packages generator+0x870, passes it through `3359080` and
`3359630`, and base constructor `324b570` stores it at provider+8. Concrete
provider `324f6c0` reads provider+8 and supplies it to climate sampler
`33ad790`. The pinned RNG audit verifies this dataflow, provider vtable and
240 instruction anchors. This establishes the subobject pointer's provenance,
not global non-aliasing or absence of effects in all descendants; default
setup seed provenance and surface-entry RNG remain unresolved.

Modern factory/context handoff (2026-11-26): selector `31c92f0` calls the
modern constructor `3354170` at `31c96fd` and hands its returned pointer to
the output holder. The constructor initially zeroes +0xc40, calls provider
factory `3356b20`, then returns its object. That provider factory itself reads
+0xc40 and branches on null at `3357682..697`. Audit also verifies that modern
vtable `5241208` slot +0x198 selects `3355d90`, whereas adjacent legacy vtable
`5241e10` selects `3359ec0`; do not apply the modern RNG analysis to the legacy
writer. The pinned audit passes 227 anchors. Callback effects during setup,
later aliases/setters and the full pre-surface RNG path remain unresolved.

Blend-context setter search (2026-11-26): the column path `33547b0`, called
from `3354ef6` and `3355384`, has the same +0xc40 null gate before entering
`3508f10`. A raw-byte scan of direct register-to-memory qword stores with
displacement 0xc40 in functions starting 3350000..3360000 finds only the
constructor's zero store at `335423e`. This restricted candidate scan is not
a complete setter proof: aliases, other encodings/functions and indirect writes
remain possible. The pinned RNG audit checks both gates, the calls and 218
anchors. Context activation and surface-entry RNG therefore remain explicit.

Density cache callback gate (2026-11-26): the deeper callback chain is
`3355770 -> 33549b0 -> 3508f10 -> 3509090`. The first helper returns the
unmodified input when generator+0xc40 is null; the memoization wrapper reaches
`3509090` on a cache miss when that context exists. The generator constructor
initially writes null to +0xc40 and +0xc38, but later activation has not been
excluded. The pinned RNG audit checks the gate, miss branch, constructor stores
and 212 instruction anchors. Consequently the provider-dependent callback is
irrelevant only under an explicitly absent-context precondition, not for all
worlds; other paths and surface RNG entry remain unresolved.

Density-stage bounded RNG audit (2026-11-26): `3355770` has no immediate
indirect calls. Its two-level direct call/jump graph contains 21 unwind bodies,
three previously identified memory/fast-fail thunks and one indirect call to
the invalid-parameter handler; no direct targets are known MT/workspace entry
points. The pinned audit verifies the graph and 199 anchors. A three-level
exploratory expansion reaches additional indirect calls in a large helper
around `35090e5`; they are not yet classified, and no claim is made about
deeper calls, unusual aliases or complete surface RNG positioning.

Immediate pre-surface indirect calls (2026-11-26): pinned indirect-call lists
for the modern aquifer factory `3354b10`, biome provider `324f6c0`, and terrain
writer `3355d90` are now exhaustively checked within those decoded bodies. The
writer's two register calls use the allocator singleton +8 slot; its other
indirect calls are performance-counter imports, error handlers and the traced
chunk record callback. The factory's register call uses the allocator +8 slot;
the provider's calls are the inspected Level seed getter and error handlers.
The audit verifies the imports, allocator loads and 198 anchors. This does not
resolve indirect calls inside deeper helpers, uninspected Level implementations,
allocator replacement or possible aliases; surface RNG entry remains unproven.

Biome provider seed-getter callback (2026-11-26): provider `324f6c0` calls
Level slot +0x368 and zero-extends its low32 seed. Three inspected Level
vtables resolve that slot to `2b781b0`, which reads the typed seed property
through `d6e2a0` and `c08990`; their only direct external operation is a
`memcmp` import, with no indirect calls or MT/workspace calls in these bodies.
The pinned RNG audit now verifies the three vtable slots, exact call lists,
memcmp thunk/import and 190 instruction anchors. This covers the inspected
Level implementations only; other provider callbacks, dynamic overrides and
surface-entry RNG remain open.

Terrain record callback bounded graph (2026-11-26): the two-level direct
call/jump scan from `3245d40` covers nine unwind-described bodies and the two
previously inspected call-free record leaves. Its four indirect calls are one
allocation through the singleton's +8 vtable slot and three error-handler
imports (`_invalid_parameter_noinfo_noreturn` twice and std length error once).
The default +8 slot reaches `malloc`, subject to the singleton qualification
below. No scanned direct call targets known MT or workspace entry points. The
pinned RNG audit now checks this graph, imports and 179 instruction anchors;
other terrain/provider callbacks, deeper paths and RNG entry remain open.

Terrain callback collection follow-up (2026-11-26): `2a3d310` uses
`2a3f630` to copy 48-byte records during growth; `2a3d490` calls `2a40200`
to insert by record ordering. Both are call-free leaf routines over their
bounded decoded ranges. Five additional immediate helper bodies show no
direct MT/workspace call, including the allocator wrapper (whose indirect
vtable remains separately qualified). The pinned RNG audit passes with 17
directly checked bodies and the two leaf checks. This narrows the callback
trace but does not settle other indirect/deeper calls or surface-entry RNG.

Terrain-write callback trace (2026-11-26): chunk stage `3245390` captures its
chunk pointer in a function object with vtable `522cbb0` and passes it as the
terrain writer's sixth argument. The conditional indirect call at `33567af`
selects slot +0x10, `3263420`, which forwards the captured chunk and record
data to `3245d40`. That function inserts a 48-byte record into the collection
at chunk+0x108, calls `2a3d310` for growth when necessary, then tail-calls
`2a3d490`. The three immediate bodies contain no direct MT/workspace calls;
their deeper callees and other indirect paths remain open. Pinned RNG audit now
checks this capture, dispatch, vtable slot and 175 instruction anchors. No
zero-consumption claim or production RNG behavior change follows.

Allocator writer investigation (2026-11-26): the `b7e270` write is reached
through a guarded initialization path and stores RSI loaded with the same
default vtable at `b7e02a`; it is not evidence by itself of replacement. A
reproducible raw RIP-relative candidate scan finds 186 unwind-described
functions containing candidate writes to the singleton, each also containing a
candidate reference to the default vtable. Candidate bytes are not complete
decoded dataflow proofs: individual writes, indirect writes, and paths to them
remain unclassified. The RNG audit passes 158 instruction checks and reports
the candidate counts; it still does not prove surface-entry RNG state.

Allocator callback follow-up (2026-11-26): `b76300` returns singleton object
`54679f0`; its initialization at `b76341..34f` installs vtable `4b5ace8`.
Slots +8/+10 resolve to `b76260`/`b76280`, tail-jumping to imported `malloc`
and `free` respectively. The pinned audit verifies both vtable slots, import
names and 154 instruction anchors. Other writes to the singleton address exist
(including `b7e270`); their possible initialization or replacement roles have
not been resolved, so the default-vtable trace is not a proof for all runtime
states. Other pre-surface indirect calls and RNG entry remain open.

Pre-surface non-unwind targets (2026-11-26): all ten targets in the bounded
direct-call scan are now classified and pinned: seven import thunks resolve to
memcpy/memmove/memset and SRW lock acquire/release functions; `33afeb0` is a
call-free arithmetic leaf with two returns; `3ab41a0` is fast-fail; `3ab3ce8`
jumps to allocator wrapper `b75f50`, which itself invokes an indirect callback.
The audit verifies the import names, thunk destinations and leaf/stub shapes.
This removes the mystery around the ten non-unwind targets, but allocator and
other indirect callbacks plus deeper calls still prevent an RNG-entry proof.

Pre-surface direct-call expansion (2026-11-26): the pinned RNG audit now walks
direct calls and tail jumps two levels from the modern aquifer factory, biome
provider and terrain writer. It scans 73 unwind-described bodies and finds no
direct call/jump to the known shared MT seed/raw/wrapper functions or workspace
acquisition. Ten targets lack an unwind-described body and 66 indirect calls
remain in the scanned bodies; runtime callbacks, leaf functions, deeper paths
and aliasing are therefore not excluded. This narrows the next investigation
but does not establish surface RNG positioning or justify reseeding it.

Surface material name consistency (2026-11-26): ordinary, steep, capped, Mesa
and adjustment asset binding now accepts optional `minecraft:` on either name,
matching the registry facts API. Canonical property JSON remains exact and
conflicting normalized-name matches remain invalid. Tests exercise unprefixed
ordinary, mountain, Mesa and adjustment registries; GCC/Zig 26/26 pass. Updated
the plan's stale paused banner; the overall Bedrock goal remains active.

Specialized surface state integration (2026-11-26): optional
`deriveVanillaSpecialized` resolves only the selected builders' vanilla frozen
ice/snow, Mesa painting states and swamp waterlily from the named registry and
uses the explicit-seed shared surface setup. Frozen-ocean, eroded-badlands and
swamp chunk tests compare explicit inputs against derived inputs, blocks,
results and MT; the swamp case verifies actual waterlily placement, and missing
frozen ice checks rollback. GCC/Zig 26/26 pass. Runtime registry overrides,
builder seed provenance, shared surface-entry RNG and game parity remain open.

Surface setup pipeline wiring (2026-11-26): an optional `surfaceSetup` now
supplies temperature and adjustment noise, and can supply missing frozen noise
and modern Mesa noise/bands to specialized inputs. Explicit alternatives remain
available; conflicting general noise inputs are rejected. Frozen-ocean and
eroded-badlands chunk tests compare this path to explicit initialized inputs,
including blocks/results/MT, and the 320-layer generated buffer uses it too.
GCC/Zig 26/26 pass. Setup seed provenance and positioned surface RNG remain
explicit, and the tests are composition checks rather than game observations.

Overworld surface setup composition (2026-11-26):
`initBedrockOverworldSurfaceSetupModel` initializes fixed biome temperature,
frozen shape noise, adjustment noise, modern Mesa noise and Mesa bands from
explicit, distinct resolved builder and generator seeds. Mesa bands use a
fresh MT stream, independent of the named-noise setup. Tests compare all
components with separately initialized models for zero, one and a high-bit
seed and verify rollback; GCC/Zig 26/26 pass. Seed provenance from world
settings, runtime builder state and surface-entry RNG are still unresolved.

Surface registry integration (2026-11-26):
`configureBedrockSurfaceChunkRegistryModel` binds a dense named registry and
installs its facts and native global tokens across 256 caller contexts, with
atomic failure and in-place context support. The full generated-buffer test
now uses the audited 27-state registry, real globals and bedrock floor instead
of synthetic global tokens and stone floor. A bad late token checks rollback;
GCC/Zig 26/26 pass. Runtime palettes, unmodeled states, positioned surface RNG
and independent full-game parity remain outside this integration.

Full temporary-buffer composition test (2026-11-26): a seeded density grid now
feeds all 320 generated layers through terrain selection, biome/material
preparation, surface painting and transfer into a 384-layer initialized volume.
The test compares separate calls with the composed grid API across every token,
surface result, transfer count and MT state. Registry and RNG inputs remain
controlled; this is not an independent game observation. GCC and Zig 26/26
pass, with the full blending test taking 9.76s and 2.01s respectively.

Seeded grid-to-dimension composition (2026-11-26):
`generateBedrockTerrainDimensionModel` builds the seeded density/ore grid and
then invokes terrain, surface and dimension-transfer stages atomically. Grid
blend/cache inputs, structure/provider metadata and surface-entry RNG remain
explicit. The integration test compares the composed path against separate
calls using an actual seeded density grid (16 generated layers, 384-high
dimension), all tokens, count, column results and MT state. GCC/Zig 26/26 pass.
This validates composition, not the complete 320-layer game output or parity.

Fresh dimension integration (2026-11-26): passing NULL initialVolume to
`applyBedrockTerrainGridDimensionModel` now initializes a fresh mode-0 air
volume, using the traced default generator constructor path. Explicit initial
volumes remain supported. A 384-high integration test compares the fresh path
against explicit mode-0 initialization for all blocks, count, surface records
and MT state; GCC/Zig 26/26 pass. The RNG must still be positioned by the caller,
and this does not establish world generation or game parity.

Default generator chunk initialization (2026-11-26): generator vtables
`5241208` and `5241e10` slot +0x30 resolve to `2cc3960`, whose constructor
call `2cc3a14` passes mode 0. Thus that fresh chunk-creation path selects air;
other constructor callers select mode 2 or forward other values, so this is not
a claim about all chunk creation. `initializeBedrockChunkVolumeModel` fills an
aligned, signed-label-range dimension volume from an explicit supported mode.
Tests cover all supported modes and atomic unsupported-mode handling. Pinned
chunk audit passes 300 decoded anchors plus vtable checks; GCC/Zig 26/26 pass.

Chunk initial-fill identity (2026-11-26): `2c6c54b` names
`client_request_placeholder_block`; its registered handle is stored at
`53fd8c0`, and `31dd0d5..0f8` saves that block's default state at `53d1108`.
The constructor's in-range selection is air for modes 0, 1 and 4, placeholder
for mode 3, and a null handle for other modes. This corrects older notes below
that described every other mode as placeholder. New
`getBedrockChunkInitialFillModel` resolves the supported symbolic cases with
explicit tokens; null-handle cases remain unsupported and caller mode discovery
remains open. Pinned chunk audit checks 296 anchors; GCC/Zig 26/26 pass.

Dimension-volume composition (2026-11-26):
`applyBedrockTerrainGridDimensionModel` stages terrain/surface generation and
transfers populated slices into an explicit initialized dimension volume,
committing RNG, surface results and count only on success. A 384-high test
checks composition against the separate stages, retained initial contents and
rollback on a late invalid destination token. GCC/Zig 26/26 pass. Clarification:
the pinned native driver itself uses a 320-high temporary buffer; for -64..320
the upper 64 dimension blocks retain initialized content, as documented below.
This does not prove default initialization, RNG entry or full world parity.

Terrain-grid to surface composition (2026-11-26):
`applyBedrockTerrainGridSurfaceModel` generates block tokens from an existing
density grid and applies the surface pipeline in one atomic operation. It
validates chunk, aligned bottom, vertical extent, seed/dimension/release, sea
level and air binding, while retaining caller-supplied grid provenance,
structure/blending inputs and positioned RNG. A seeded synthetic grid test
compares the composed path with separate terrain and surface stages, including
blocks, results, MT state and incompatible-chunk rollback. GCC/Zig 26/26 pass.
The existing density grid covers only 320 vertical blocks; modern full-height
coverage, entry RNG and independent game parity remain unresolved.

Mesa empty-scan follow-up (2026-11-26): the eroded-badlands pipeline now has a
16-high integration case using actual generated lower bounds, including bounds
above the buffer. Native legacy `3469e15..e1f` likewise skips its exclusive scan
when height-1<=lower bound. The legacy model now accepts those empty scans,
avoids unused fill-threshold overflow, and still consumes its thickness draw.
Tests check boundary and above-buffer cases and full MT state. The pinned Mesa
audit and GCC/Zig 26/26 pass; this does not establish complete game parity.

Modern Mesa empty-scan fix (2026-11-26): native `3223ce5..ced` skips both
painting scans when `height-1 < lowerScanBound`, after the thickness draw.
The model previously rejected lower bounds at or above buffer height. It now
returns unchanged blocks and consumes the draw, allowing short surface buffers
whose generated lower bound lies above them. Tests cover bounds at height and
well above it and compare the complete MT state; the pinned Mesa audit checks
337 instruction anchors and nine slots, and GCC/Zig 26/26 tests pass. Negative
lower bounds are still rejected by this model; full world parity remains open.

Workspace caller classification (2026-11-26): `3245df0` is the previously
traced population/structure stage (see `bedrock-shipwreck-loot.md`), and
`3245390` is the terrain/surface stage. Three pinned generator vtables dispatch
them at slots +0x40 and +0x50 respectively; the population stage reseeds the
same workspace MT first from the low world seed, then from its coordinate-mixed
seed. This establishes distinct virtual stages, not their actual scheduling or
absence of reentrant calls. The RNG audit now checks 145 instruction anchors,
six stage slots, and the absence of direct MT seed/raw or workspace acquisition
calls in nine relevant provider, terrain and aquifer bodies. Nested calls,
indirect calls and scheduling remain unproven; no surface RNG shortcut added.

Workspace acquisition follow-up (2026-11-26): `324c1c0` reads a fiber-local
slot via imported `FlsGetValue`; if absent it allocates an aligned record,
initializes its payload via a callback, and registers the record with
`FlsSetValue`. Both branches return record+0x10. A second native call site,
`32464fd`, acquires through the same generator+0x78 manager and subsequently
seeds the workspace stream at payload+0xa1830. This establishes that workspace
access is not confined to the terrain driver; it does not establish whether
that second path executes during the pre-surface interval. The pinned audit
checks the import identities and 138 decoded anchors. Continue by identifying
that caller and the reachable callback paths before deriving RNG entry state.

Surface RNG workspace trace (2026-11-26): `3245390` obtains a workspace from
`324c1c0`, saves its base, seeds the MT at base+0xa1830, and constructs the
terrain block buffer from base+0x1800 to base+0xa1800 exclusive. It passes the
buffer descriptor to the terrain callback and later passes the workspace base
to surface driver `3244f90`. That driver draws at base+0xa1830 and puts
base+0xa1810 in the surface column context. The pinned static audit now checks
117 instruction anchors and these offsets. Buffer separation narrows the
alias question but does not exclude indirect access through generator, chunk,
provider or callback state; no zero-draw or fresh-seed claim follows. The next
trace should resolve those concrete callback paths and workspace acquisition.

Mesa pipeline exercise (2026-11-26): seed 1 at chunk (-1218,-258) selects
eroded badlands across the tested height-72 surface. A 128-high synthetic
terrain chunk now compares explicit Bryce metadata with `vanillaMesa`, using
initialized seeded noise/bands and a bound registry; it checks changed blocks,
all output records and the entire resulting MT state. The independent Python
provider fixture adds that location (sharing the audited climate tree). The
fixture check and GCC/Zig 26/26 pass. This is a composition test, not an
observed game chunk or proof of correct terrain and entry RNG.

Mesa metadata integration (2026-11-26):
`prepareBedrockMesaChunkColumns118Model` derives Bryce/forest flags for 256
vanilla biome IDs and shares caller-initialized Mesa noise, states and bands.
The terrain surface pipeline can use `vanillaMesa` to derive these columns and
the buffer origin; explicit per-column metadata remains available. Tests cover
the three Mesa IDs exposed by the vanilla provider, ordinary biomes, late-error
rollback and pipeline equivalence for a non-Mesa chunk; GCC/Zig 26/26 pass.
This integration has not yet been compared against a full Mesa game chunk, and
surface-entry RNG and world parity remain open.

Specialized surface material assets (2026-11-26): the extractor also reads
the ordinary five materials and depth from the two `minecraft:swamp_surface`
and six `minecraft:mesa_surface` assets, checking their complete expected
field sets. Mesa's red sand state is retained. These eight biomes previously
selected a supported builder but failed material preparation because their
records were absent. The table now contains 80 explicit asset records; capped
and End surfaces still require their separate models. Tests verify all eight
builder selections, material bindings, red sand properties and depth; the
pinned asset check and GCC/Zig 26/26 tests pass. This alone does not establish
full specialized surface or world-generation parity.

Frozen surface metadata integration (2026-11-26):
`getBedrockBiomeTemperatureChunkParametersModel` resolves all 256 selected
biome IDs atomically. The pipeline's opt-in `deriveVanillaFrozenTemperature`
supplies these parameters to the frozen prepass; frozen shape noise and state
tokens remain explicit, and supplying both derived and explicit temperature
parameters is rejected. The pinned asset exporter now reads the same six
material fields from `minecraft:frozen_ocean_surface`, adding frozen_ocean and
deep_frozen_ocean to the 70 previously exported surface parameter records.
The independent provider fixture includes a frozen-ocean chunk, and a full
256-column pipeline comparison checks derived versus explicit metadata, blocks,
results and MT state. Asset and provider regeneration checks pass, as do GCC
and Zig 26/26 tests. This does not resolve surface-entry RNG positioning or
establish full world parity; the remaining work below still applies.

Surface RNG trace correction (2026-11-26): the older 2026-11-14 note calling
3355d90's fifth argument `surfaceMT` is incorrect. At 3245598/55d0/55d7,
modern vtable slot170 (3354b10) fills the object at rbp+70; 324569e/56a2 passes
that object as the fifth argument to 3355d90, which forwards it as argument six
to 3353fc0. The audited unused argument is thus the aquifer-factory result,
not proof of a dead surface RNG argument. Static inspection also finds no
direct MT seed/raw calls in the 324f6c0, 3355770 and 3355d90 bodies. The
expanded audit checks 98 decoded anchors and vtables and passes, but nested and
indirect callbacks and alias paths remain open: do not infer zero pre-surface
draws or replace positioned surface MT with freshly seeded MT yet. Scratch
disassemblies include cubiomes-terrain-rng-trace.asm and
cubiomes-lower-provider-caller.asm in TEMP. No production behavior changed.

Vanilla steep integration: `prepareBedrockSteepChunkAssetsModel` maps 256
climate biome IDs to installed steep directions/materials, with UINT32_MAX for
absent overrides and atomic errors. `BedrockTerrainSurfacePipeline` has an
opt-in `deriveVanillaSteep` flag; when enabled it derives those records and uses
the generated height map. An explicit steep input remains available, and the
two options cannot be combined. Tests cover all four mountain assets, absent
biomes, missing/unknown rollback and pipeline equivalence to explicit metadata.
Pinned steep asset check and GCC/Zig 26/26 pass. Specialized metadata beyond
steep, shared surface-entry RNG, custom packs and full world parity remain open.

Terrain-to-surface pipeline: `applyBedrockTerrainSurfacePipelineModel` composes
the existing vanilla provider/height/bounds/temperature/asset preparation,
seeded 16x16 surface-noise grid, ordered adjustments and mixed surface painter.
It accepts explicit pre-surface blocks, initialized noise/registry states,
positioned surface MT and optional specialized builder metadata; it supplies the
generated height map to steep selection. A controlled 256-column regression
compares blocks, result records and complete MT state with individually composed
stages and checks invalid-input rollback. GCC/Zig pass 26/26. This is not a
world-seed-to-world port: proving surface MT entry, deriving specialized and
blending metadata, actual terrain/provider state and independent game parity,
features/population/structures remain open.

Surface temperature context integration: `configureBedrockSurfaceChunkTemperatureModel`
maps 256 climate-model biome IDs to vanilla temperature metadata and applies
the previously audited per-column cold/relative-sea calculation atomically.
`prepareBedrockTerrainSurfaceWithTemperatureModel` combines that with terrain
height-map, biome, asset and lower-bound preparation. The caller supplies fixed
temperature noise, sea level, provider/blending/registry data and specialized
metadata; custom biome temperature overrides are not inferred. Tests compare
all 256 columns to individual temperature-model calls, preserve other context
fields and check last-column unknown-biome rollback. GCC/Zig pass 26/26.
Remaining full goal includes default surface-noise grid and shared MT entry,
steep/specialized metadata, structures/features/population and game parity.

Surface lower-bound provider: modern generator vtable slot180 calls 3244ad0,
which builds the 4x4 cache through 3095530; that cache's fallback interface
slot8 resolves to 3355270, the already modeled seeded preliminary-height
sampler. 30956f0 indexes cached quart X*4+Z and returns the stored WORD; driver
324522b then applies signed16(height-8)-dimensionMinY. New
`sampleBedrockSurfaceLowerBoundsModel` samples the 16 quart cells with explicit
blend contexts and expands them in Z*16+X order.
`prepareBedrockTerrainSurfaceWithLowerBoundsModel` joins these bounds to the
terrain/provider asset preparation atomically. Independent NumPy 4x4 fixtures
cover unblended and cached-blend cases, negative origins and late-error rollback;
fixture --check, 233 native anchors/vtable checks, and GCC/Zig 26/26 pass.
Custom provider callbacks/legacy blend discovery and complete world parity are
still open, as are cold/steep metadata and shared surface-entry RNG.

Terrain-to-provider preparation: `prepareBedrockTerrainSurfaceProviderModel`
now composes the audited nonair height-map producer, local biome lookup Y,
surface scan caps, cached biome provider and ordinary asset binding. It takes
explicit pre-surface blocks, symbolic registry and provider seed, and commits
map, biomes, builders and contexts atomically. Tests cover below-zero empty
terrain, varying positive-height columns, transposition and late bad-token
rollback; GCC/Zig 26/26 pass. Native lower-exclusive bounds, cold/steep and
specialized metadata, custom providers, shared surface RNG and independent
whole-game comparisons remain separate; this is not complete world generation.

Biome volume optimization: the volume generator now computes jitter once per
lattice point, then directly fills each 8x8x8 region whose eight candidate
biomes agree; mixed regions use the audited corner selector. This replaces the
repeated per-block jitter path noted below. Python/NumPy reference fixtures now
check two complete 4,096-cell volumes, one uniform ocean and one mixed
plains/river, plus three surface samples. Fixture --check and GCC/Zig 26/26
pass. Scope remains the experimental vanilla provider; custom/blended inputs,
native runtime registry, shared entry RNG and independent game parity remain.

Provider volume: `genBedrockSurfaceProviderVolumeModel` now emits a decoded
modern biome volume in Y/Z/X order, sharing the same cached lattice construction
as the 256-position surface sampler. A Python/NumPy reference (shared saved
tree/native entry transcription) checks every one of 4,096 cells in a 16-high
volume; selection from that volume also matches the independent surface sample
fixtures. Capacity failure preserves output. Fixture --check passes; GCC/Zig
each pass 26/26. This is still an experimental default-provider model; custom
providers, runtime registry overrides, biome blending, larger independent game
comparisons and shared surface RNG remain open. Its per-block repeated jitter
calculation is correct under the scoped model but not yet optimized.

Provider validation and seed follow-up: 324f7b3/ba calls Level vtable +368,
then 324f7c0 zero-extends EAX for lattice jitter. The pinned Level base and
two derived vtables all resolve that slot to 2b781b0, previously traced to
the Level seed property and LevelData overrides (see bedrock-shipwreck-loot.md).
`sampleBedrockSeededSurfaceProviderBiomesModel` uses low32(g->seed); caller must
initialize g with the resolved Level seed. An independent Python/NumPy oracle
now checks two complete 256-column provider outputs, cached vertical tree
traversal and different climate/provider seeds, sharing the audited saved tree
and native entry transcription. This is not an independent game observation.
Fixture --check passes, audit checks 215 anchors plus three getter slots, and
GCC/Zig pass 26/26. Custom/blended providers, native registry overrides,
broader independent parity and pre-surface shared RNG remain open.

Provider cache follow-up: 324f8d0 clears a leaf pointer for each lattice X/Z
column; 324f935/93e supplies it to 3212f70 while Y advances by eight. The
classifier updates that pointer only on a strictly closer candidate, preserving
the cached leaf on ties. `getBedrockNativeBiomeCachedModel` exposes this default-tree
cache; `sampleBedrockSurfaceProviderBiomesModel` now preclassifies the 4x4
horizontal lattice in native X/Z/Y order with one cache per column before
choosing each surface biome. The point-only API remains uncached. Tests compare
the 256 outputs with independently orchestrated per-column cache scans, plus
asset binding and rollback. Native audit checks 211 anchors and GCC/Zig 26/26
pass. Provider seed provenance, custom/blended providers, native registry
overrides, independent whole-volume/game parity and shared surface RNG remain
open; no full port completion claim.

Experimental provider composition: native 324f91e calls 33ad790 with lattice
block Y and cached horizontal climate, then 324f93e calls the biome tree;
33ad86c narrows Y to signed short, matching the existing uncached climate point
model. `getBedrockSurfaceProviderBiomeModel` combines seeded corner choice with
that classifier at selected cell*8; `sampleBedrockSurfaceProviderBiomesModel`
selects all 256 surface points from explicit local heights, and
`prepareBedrockSurfaceProviderAssetsModel` binds their ordinary assets.
All outputs are atomic. The provider seed and height map remain explicit;
uncached tree ties may differ from native cached traversal, and custom providers,
blending, native registry overrides and full-volume parity are not modeled.
Tests compare 256 selected points to explicit corner+climate composition and
exercise asset binding and rollback. Native audit checks 201 anchors; GCC/Zig
pass 26/26. Next prove seed provenance and native provider caching/tie behavior,
then independent volume/game comparisons and shared surface entry RNG.

Biome lattice corner selection: `selectBedrockBiomeLatticeCornerModel`
models 2edd9c0's eight corners in X=4,Y=2,Z=1 order, float32 normalized
coordinates and distance `(dy*dy+dx*dx)+dz*dz`; ties retain the earliest
corner. `selectBedrockSeededBiomeLatticeModel` composes the preceding seeded
offset calculation and returns the chosen signed lattice coordinate. 380
independent Python/NumPy fixtures cover four seeds and negative/positive
positions; synthetic equal-distance and invalid-output cases are also tested.
The pinned audit checks 191 anchors, including the native comparisons; fixture
--check passes and GCC/Zig each pass 26/26. Still derive lattice classification
inputs and provider seed, build the native volume, and validate end to end.

Modern biome provider lattice: 324f6c0 samples an 8-block lattice around the
chunk, classifies cells, and computes a three-component seeded jitter at each
cell before 2edd9c0 chooses a neighboring cell. New
`sampleBedrockBiomeLatticeOffsetModel` implements the hash, 48-bit LCG and
float32 jitter from explicit signed lattice coordinates and low-32 provider
seed. It preserves native 32-bit X product, 64-bit wrapped hash and arithmetic
shift. Independent Python/NumPy fixtures cover 425 seed/coordinate cases,
including negative and extreme coordinates. Native audit now checks 171
anchors and jitter constants; generator --check and GCC/Zig 26/26 pass. This
is only the offset stage: next transcribe 2edd9c0's eight-corner selection,
tie ordering and lattice classification/fill, then prove provider seed source
and compare full volumes. No whole-world parity claim.

Surface biome selection: driver 3245164/169 converts an external height-map
entry to local Y by 16-bit subtraction of buffer origin; fallback map entries
are already local. Native lookup 2b14b96..baa arithmetic-shifts that signed
16-bit Y by four and uses an unsigned section bounds comparison; negative or
out-of-range section indices select local Y15 of the final section. New
`getBedrockSurfaceBiomeSampleYModel`, `selectBedrockSurfaceBiomeVolumeModel`
and `prepareBedrockSurfaceVolumeAssetsModel` connect explicit height maps and
decoded block-resolution modern biome volumes to installed surface assets.
They do not generate the provider volume, resolve native runtime registry IDs,
or implement legacy 2D fallback. Tests cover signed wrapping, section bounds,
index order, chunk binding and late-error rollback. Pinned audit now checks 151
anchors; GCC/Zig pass 26/26. Next derive/generate the native provider biome
volume and height maps and connect the surface entry RNG without assumptions.

Biome identity integration: `bedrock_surface_biome_names_export.py` inverts
the pinned climate factory's audited default registry names to the 50 public
BiomeID values used by its emitted entries, checking for conflicting symbols.
`getBedrockSurfaceBiomeNameModel`, `prepareBedrockSurfaceChunkBiomeAssetsModel`
and `applyBedrockSurfaceChunkWithBiomeAdjustmentsModel` connect these IDs to
installed asset lookup and the adjustment-aware mixed driver. Tests check all
50 IDs for numeric uniqueness, a Bedrock legacy-name alias, unknown rollback,
256-column asset preparation and equality with name-based surface painting.
Pinned PE generator --check passes; GCC/Zig each pass 26/26. These mappings are
vanilla climate-factory identities, not arbitrary native numeric registry IDs,
custom pack overrides or unlisted Nether identities. Provider-position choice,
specialized metadata, world-to-stage RNG and whole-game parity remain open.

Chunk asset preparation: `prepareBedrockSurfaceChunkAssetsModel` takes 256
caller-supplied biome identifiers and a symbolic material registry, resolves
installed builder kinds and ordinary materials, and updates copies of the
column contexts. It validates all state tokens against each context and commits
only after every column succeeds; output contexts may alias input. Tests cover
256-column binding, preservation of explicit context fields, aliasing and a
last-column unsupported-biome rollback. GCC and optimized Zig pass 26/26.
This still needs actual biome-provider identity mapping and specialized builder
metadata; it is not automatic world-to-surface generation.

Generator-seed and asset preparation follow-up: native 31c92f0 looks up the
typed `seed` generator property, falls back to zero if absent/wrong type, and
passes the QWORD in R8 to 3354170; constructor saves it in RBX and passes EBX
to adjustment factory 33587f0. `initBedrockSurfaceAdjustmentNoiseFromGeneratorSeedModel`
now accepts this resolved 64-bit generator seed and truncates it; it does not
claim that generator property always equals the world seed. Eight state fixtures
also check high-bit truncation and rollback. `prepareBedrockSurfaceAssetModel`
combines installed component selection with ordinary asset material binding for
default/swamp/frozen/Mesa, rejecting unsupported custom/capped/End cases. Native
audit now checks 140 anchors and the seed key. GCC and Zig pass 26/26. Automatic
generator property provisioning, full biome/provider contexts, positioned shared
MT and independent whole-world parity remain open.

Resolver verification: `bedrock_adjustment_resolver_export.py` independently
combines the asset inventory with existing NumPy sample-bit fixtures, emitting
492 scenarios for all 17 adjustment biomes, two seeds, exact-scaled positions
and three sea-level/buffer-height pairs. The C test compares rule counts,
ordering, named material tokens and interval endpoints, including no-match
cases; 282 scenarios select at least one rule. Regeneration --check passes.
GCC and optimized Zig suites each pass 26/26. This does not verify native
provider inputs, arbitrary noise thresholds, or whole-game parity. Continue
with provider/biome metadata and world-to-surface RNG/seed wiring.

Nether default-dispatch progress: installed hell, crimson_forest and
warped_forest assets supply ordinary surface parameters, so the mixed Nether
driver now accepts DEFAULT as well as NETHER/CAPPED. It performs the Nether
floor and roof draws/writes before default thickness and column painting.
`applyBedrockMixedNetherSurfaceChunkWithAdjustmentsModel` resolves/folds rules
for those default columns; positioned RNG, biome identities, noise and registry
remain explicit. A controlled 256-column test reconstructs floor/roof, thickness
and painting in stage order and checks final blocks and full MT state. Hell
tests use two independently generated 3D sample fixtures to exercise gravel,
soul sand, sea-level offsets and an empty clamped interval. GCC and optimized
Zig each pass 26/26. General native/game parity and automatic world-to-stage
integration remain open; do not claim full port completion.

Mixed-driver follow-up: `applyBedrockSurfaceChunkWithAdjustmentsModel` resolves
and folds vanilla adjustments for default/swamp/frozen columns before the
existing mixed surface driver; biome names, registry, noise seed and sampling Y
remain caller inputs. Static trace 3245110..132 constructs position as origin
X/Z plus local column and originY minus dimension minimumY; pointer reaches
resolver through context+18 (32452a3/b6, 309c057/06f). Rule's extra DWORD is
copied from rule+240 to record+30 at 2fa68b0/b6; column loop 309cb45..b8c
reads only the five material pointers at +8..+28 before stride38, so it does
not affect that loop. Audit verifies 134 anchors. A controlled 256-column
comparison with manually resolved/folded contexts checks output, full MT and
late-failure rollback. Both GCC and optimized Zig pass 26/26; table check
passes. Remaining: independent broad resolver fixtures (especially hell
heights/boundaries), derive caller data and MT/seed automatically, investigate
specialized builders, and whole-game parity. Full Bedrock support is incomplete.

Adjustment integration progress: generated `tables/bedrock_surface_adjustments_1_18_30.h`
from the hash-backed inventory (17 biomes, 32 ordered rules), with audited
frequency/height defaults. `getBedrockSurfaceAdjustmentRulesModel` exposes
these facts; `resolveBedrockSurfaceAdjustmentsModel` samples an explicitly
positioned noise object, filters rules and binds named states; caller supplies
sampling XYZ, buffer height, sea level and registry. `foldBedrockSurfaceAdjustmentsModel`
implements the ordered initial top-of-buffer material fold for passing its
result as column materials. Empty intervals are now accepted and never match.
Focused tests cover the omitted scale, hell expression tags, gravel binding,
fold precedence, capacity and rollback. Table generator --check passes; GCC
and optimized Zig each pass 26/26. These are scoped APIs, not automatic chunk
integration or independent whole-game validation. Next trace native source of
sampling position, the extra rule DWORD and rule-to-column context, add broad
independent resolver fixtures including hell and boundary cases, then wire the
resolver/fold into the mixed surface driver and validate against native evidence.

Follow-up native audit: `bedrock_surface_adjustment_audit.py` now verifies
115 instruction anchors, the 3D kernel constants and gradient initializer.
The omitted `noise_frequency_scale` default is 1.0: schema registration at
2fa73cb/746e installs vtable 51d4c50, whose +10 callback 2fc8e20 writes
3f800000. Omitted `height_range` defaults to [-FLT_MAX, FLT_MAX]: schema
2fa722f/7368 installs vtable 51d4c80, whose +10 callback 2fc8eb0 jumps to
2fa7e80; its two expression assignments load constants 440a1ec/4409d84.
Resolver then rounds and clamps the endpoints. These defaults are audited but
not yet wired into an asset resolver. Next trace extra rule DWORD and initial
top-of-buffer fold, generate canonical rule bindings and integrate them.
Fixture regeneration is deterministic (SHA256 40e3e487e8a6cd684af186552f556f035f99e9b7131f3d2221879523a3c83280).

`sampleBedrockSurfaceAdjustmentNoiseModel` now implements the transcribed
three-octave 3D simplex calculation with finite coordinate bounds and atomic
invalid-argument handling. An independent NumPy oracle supplies 768 sample
fixtures across eight seeds, rank branches, ties and large coordinates; invalid
output rollback is tested. GCC and optimized Zig suites both pass 26/26; the
adjustment audit now covers native kernel anchors and rule defaults. The remaining resume
sequence below still applies; no automatic adjustment integration is claimed.

Saved 2026-11-24. Start here, then read the newest entries under **Exact
stopping point and next work** in `../BEDROCK_SUPPORT_PLAN.md` and **Native
biome-entry evidence** in `bedrock-noise.md`. Those documents retain the
detailed research history; older status sections can be superseded.

## ACTIVE handoff: paused at user request, 2026-11-24

User requested documentation and continuation later. Stop implementation here.
Full Bedrock 1.18.30 support remains incomplete. All WIP is saved locally,
uncommitted; essential implementation, tests, fixtures and docs are untracked.
Preserve the entire working tree; do not reset/clean. No background work remains.
This checkpoint supersedes older ACTIVE headings below, which retain history.

### Exact stopping point: native 3D simplex decoded, not implemented

Latest research only inspected the pinned native executable statically. No C,
header, exporter or fixture changes were made for this sampler, and no new test
suite was run. Last validated implementation remains the adjustment initialization
checkpoint below: GCC 26/26 (6.79s parallel), optimized Zig 26/26 (1.81s parallel),
adjustment audit 55 anchors and asset inventory check passing. These results do
not validate a 3D sampler: none exists yet.

Native kernel RVA 2c55610..2c55b8b, called by octave accumulator 3050860.
Temporary disassembly is $env:TEMP/cubiomes-simplex3d.asm (UTF-16; regenerate
if unavailable). Durable transcription follows; recheck against native bytes
while implementing, especially equality branches and float operation order.

- Input XYZ floats at rdx+0/+4/+8. Kernel reads permutation at record+c;
  it does NOT add record offsets. Offsets still consume setup RNG words.
- Constants verified directly from pinned PE on pause: F3 at 4408dd0 is
  float(1/3); G3 at 4408cb4 is 0.1666666716337204; radius at 4408f60 is
  0.6000000238418579; output multiplier at 4409a28 is 32.0.
- Skew = ((X+Y)+Z)*F3 (2c55665/685/694). For each C+skew, floor is
  trunc(v) - (v <= 0), including exact nonpositive integers. X anchors
  2c55698/69c/69f/6af, Y 6b3/b6/c6, Z 6ca/cf/de.
- Unskew = float((k+j)+i)*G3 (6e2/6e6/6f0). Each local coordinate is
  C - (float(index)-unskew), preserving both subtraction boundaries.
- Rank comparisons use >=. If x>=y: y>=z gives corner1=(1,0,0),
  corner2=(1,1,0); else x>=z gives (1,0,0)/(1,0,1); else gives
  (0,0,1)/(1,0,1). If x<y: y<z gives (0,0,1)/(0,1,1);
  else x<z gives (0,1,0)/(0,1,1); else gives (0,1,0)/(1,1,0).
  Native comparison anchors 2c55716/722/724/727/737/73b/776/779/7ad/7b1.
- Corner1 coordinates = (local-offset)+G3. Corner2 = (local-offset)+F3,
  using the separately loaded F3 constant. Corner3 = local-0.5 (4408ee0).
- ii=i&255, jj=j&255, kk=k&255. Gradient index for each corner offset
  (di,dj,dk) is p[ii+di+p[jj+dj+p[kk+dk]]] modulo12. Corner1 indexing
  2c5580e..870; corner2 2c558bc..8f5; corner3 +1 indices at 8f8/902/92f;
  corner0 indices at 2c55983/993/99e.
- Gradient table 53effb0 is the existing audited 12 float triplets:
  (1,1,0),(-1,1,0),(1,-1,0),(-1,-1,0), (1,0,1),(-1,0,1),
  (1,0,-1),(-1,0,-1), (0,1,1),(0,-1,1),(0,1,-1),(0,-1,-1).
  Reuse static initializer provenance in bedrock_temperature_simplex_audit.py:
  6fac30 -> 2c5d460, nine 16-byte loads from 440cf90,440cfb0,440ac80,
  440cfb0,440ac20,440cfa0,440ac20,440c1d0,440cfc0.
- Attenuation t = ((radius-x*x)-y*y)-z*z. Negative t contributes +0.
  Dot = (Y*gy + X*gx) + Z*gz; keep all float multiplies/signed zeros.
  Contribution = (dot*t)*((t*t)*t), not another t^4 regrouping.
  Corner0 arithmetic 2c55926..9e1; corner1 2c55a1d/a3e/a47/a4b;
  corner2 a87/a8b/aa8/ab1/ab5; corner3 af5/b16/b1f/b23.
- Final sum = (corner2+corner3)+(corner1+corner0), then multiply32
  (2c55b39/b42/b5f/b72).
- Octaves: frequency starts1, then .5,.25; sample XYZ*frequency,
  divide sample by frequency, accumulate float (3050902/907/90b/912/917).
  Multiply final accumulated result by owned amplitude1/7 separately,
  as resolver2fa657e does after3050860.

### Resume sequence

1. Implement private 3D simplex using existing float boundary helpers and add
   an explicit-input sampleBedrockSurfaceAdjustmentNoiseModel API (suggested
   name, not yet declared). Review safe finite-coordinate/int32 bounds and
   atomic invalid-output behavior. Do not substitute existing 2D simplex.
2. Extend bedrock_adjustment_noise_export.py with independent NumPy float32
   sample-bit fixtures: eight seeds, all rank branches/ties, zero/negative
   exact integers/epsilon, random points, world border and values above2^24.
   Extend surface adjustment audit with kernel constants/arithmetic/indexing
   anchors and native gradient-table provenance. Test output rollback.
3. Build then run complete GCC and optimized Zig suites, check deterministic
   fixture regeneration and static audit. Record actual results.
4. Continue resolving omitted rule defaults, height expressions, extra native
   record DWORD, initial top-of-buffer material fold and canonical bindings
   before automatic asset/context integration. Prior handoff below has exact
   filtering/setup evidence and outstanding uncertainties.
5. Full goal still includes provider/caps metadata/shared MT entry, ultimate
   world-seed wiring, terrain/climate/aquifer/cave/ore/base-block integration,
   features/population/structures/loot and independent whole-game parity.
   Scoped explicit-input tests do not establish complete worldgen support.

### Reproduction and safety

Workspace C:/Users/noten/Documents/GitHub/cubiomes; PowerShell. Pinned EXE:
$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe,
SHA256 de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42.
Never execute the client or mutate worlds for this research. Native probe:
`python -B tests/bedrock_native_probe.py --exe <path> --function 0x2c55610
--objdump C:/msys64/mingw64/bin/objdump.exe` (one command line).
Probe --calls finds direct E8 refs; --rip finds LEA refs only. Leaf functions
without unwind need raw objdump at a known aligned start. NativePE exposes
.data/.offset/.base/.function/.sections and verifies pinned SHA. Capstone absent.
Build commands: `cmake --build build -j 4`, `cmake --build build-zig -j 4`;
then `ctest --test-dir build --output-on-failure -j 4` and equivalent build-zig.
Zig build may need existing approved escalation for external cache access.
No commits or remote backup created; local saved files are the handoff.

## ACTIVE handoff: adjustment rule provenance and modern noise setup added, 2026-11-24

Previous goal turn made progress (automatic steep dispatch); this turn traced
ordered material adjustment resolution, inventoried assets and implemented its
modern MT noise initialization. Full goal active/incomplete. Preserve all WIP
and untracked files. No client execution/world mutation/commits/cleanup.

### Implemented setup and factual inventory

BedrockSurfaceAdjustmentNoise in bedrock_noise.h owns offsets[3][3],
permutation[3][512], amplitude. initBedrockSurfaceAdjustmentNoiseModel takes
explicit uint32 setup seed, seeds MT, discards20202 raw words, initializes
three sequential reverse-offset simplex records with existing audited helper,
sets amplitude float(1/7). Atomic invalid-release errors. This does NOT yet
sample3Dnoise or resolve adjustment rules, and does not establish ultimate
world-seed provenance.

New tests/bedrock_adjustment_noise_export.py and generated fixture provide
eight independent NumPy state hashes including all offsets/permutations/
amplitude, seeds0,1,3,42,85,2345,80000000,ffffffff. C verifies all and invalid
release rollback. Regeneration deterministic bySHA256.

New tests/bedrock_adjustment_assets_export.py inventories ordered installed
rules into tests/bedrock_adjustment_assets_manifest.json with each source
filename/SHA256, canonical material names/states and ORIGINAL omissions.
17biomes/32rules; all32 have noise_range/materials,31explicit frequency scales.
Only hell's two rules have height_range, both literal expression strings
variable.sea_level-3 / variable.sea_level+2. Material fields present: top28,
mid14,sea_floor5. It does not infer omitted scale/height defaults or emit a
runtime C rule table yet. Inventory --check against installed assets passes.

### Native setup and filtering evidence

Modern generator vtable base5241208, +188slot5241390->3355250 returns gen+848
(existing surfacegrid). +190slot5241398->3355260 returns gen+c30: a pointer
holder, NOT an inline simplex object. Driver324526c invokes+190; holder goes
to context+28. Builder309c05b/05f dereferences holder and passes actual noise
object to resolver2fa64a0 at309c082.

Generator ctor3354170 saves gen+c30 address inr15 at335422d; calls factory
33587f0 at33544c3 with low32 seed argument edx fromebx at33544bc, then moves
owned pointer into+r15 at33544dd. Factory capturesseed3358811, seeds MT via
c3f1e0 at335887f, calls discard c3eeb0 at335888f with edx0x4eea=20202 (3358885),
sets octave count3 at33588c2 and calls3050390 at33588df with flag0 at33588d4.
3050390's previously proven normalization sum1+2+4 gives amplitude1/7.
Read-only c3eeb0 inspection confirms MT state-index/twist skip loop. Do not
use 5241188 as this generator's vtable base (it belongs to another interface).

Adjustment component getter30a6090 uses key0200fc80 at30a6099. Builder calls
getter309bf28 then resolver2fa64a0. Rule vector stride3d8, input frequency
float at rule+0. ALL THREE position coordinates are convertedfloat then
multiplied by scale at2fa6549/6550/655b. Resolver calls3050860 at2fa6579,
then multiplies result by noiseobject+20 at2fa657e. Noise lowerbound is rule+4,
upper+8: comparisons2fa6583/658a and6590/6597 prove **lower inclusive, upper
exclusive**. Accepted rules retain original vector order; next rule increment
2fa6925. Do not substitute the existing2Dsimplex sampler.

3050860 is3D octave accumulation: invokes kernel2c55610 at3050902, divides
each sample by frequency3050907, stride80c305090b, halvesfrequency3050912,
adds3050917. Need transcribe2c55610 and independentfloatbit reference next.
Position Y comes from builder context position, not the Y currently painted;
trace driver origin/buffer mapping before exposing automatic asset resolution.

Height endpoints are scalar/Molang values: helper checks type61 for direct
float, otherwise eval/string handling. Both endpoints use imported roundf
(IAT408e370) at2fa667a/6763. Lower max0 at6680; upper min(bufferHeight-1
callerargument) at6774. Caller309c06b supplies height-1. Result records store
min/max then5nullable material states; native stride38, append2fa690a. An
extra DWORD is written from native rule+3d0 into record+30 (2fa68b0/b6): its
semantics/use still need checking before expanding explicit interval contracts.
Do not assume all raw accepted intervals fit existing min<=max validation.

Builder initially folds accepted intervals containing bufferHeight-1 at
309c0d3/d6/d8/db (inclusive endpoints), updating only nonnull state fields via
cmovne309c0e3/f2/101/110/11f, stride38309c127. This initial fold is separate
from per-Y interval application in309c880; verify how its adjusted base feeds
the explicit C kernel before composing the asset resolver. Literal43ca420 is
variable.sea_level, injected into the Molang context in this builder.

### Validation and resume point

New tests/bedrock_surface_adjustment_audit.py passes55pinnedinstructionanchors,
modern noise getter slot and exact roundf import. Asset inventory check passes.
Fresh GCC build/all26CTests pass (6.79s parallel); optimized Zig build/all26
pass (1.81s parallel). Sessions23030/34007 terminal exit0, all processes
terminal. Existing unrelated warnings remain. Full completion audit not passed.

Durable audit/manifest retain evidence. TEMP scratch (UTF16, disposable):
cubiomes-surface-adjust-ranges.asm=2fa64a0,
cubiomes-surface-adjust-resolve.asm=2fa6340 (five material resolves, NOTnoisefilter),
cubiomes-modern-adjust-noise-setup.asm=3354170,
cubiomes-mt-discard.asm=c3eeb0,
cubiomes-default-surface-builder.asm=309bd50. Probe --function2fc0cd0 fails
because leaf lacks unwind metadata; do not infer filtering from that name.

NEXT3Dkernel2c55610 plus3050860 sampler and independent seeded sample fixtures;
then prove omitted frequency/height defaults, evaluate vanilla hell sea-level
expressions with native round/clamps, bind materials/order and integrate interval
resolution before steep/defaultfloat in dispatch. Current asset inventory
retains omissions intentionally. Then provider metadata/native surface grid/
terrain callback/shared-MT entry/ultimate seed wiring, features/population/
structures/loot and independent full-game parity remain. Explicit setup-seed
state hashes do not prove world-seed parity.

## Previous handoff: current-block steep overrides integrated into chunk dispatch, 2026-11-24

Previous goal turn made progress (vanilla steep binding); this turn integrated
selection at the native per-column stage and validated order-sensitive output.
Full Bedrock goal remains active/incomplete. Preserve all WIP/untracked files.
No client execution, world mutation, commits or cleanup.

### Dispatch and staging

Added BedrockSteepSurfaceChunkInput (directions[256], material tokens[256],
optional height map/count/int16 origin) and additive
applyBedrockSurfaceChunkWithSteepModel. Supports the same six Overworld builder
kinds as WithMesa, including both Mesa versions. Automatic steep selection
replaces context.steepOverride for default/swamp/frozen columns only; other
context fields stay explicit. NULL steep preserves the old explicit context
behavior. Other builders ignore steep metadata. Required direction/material
arrays are validated only when a default-derived column uses them.

Private surfaceChunk gained optional steep metadata; all older APIs pass NULL.
For automatic selection it first copies the ENTIRE input chunk to private
generated storage. Every builder reads its column from that current storage,
so completed earlier columns remain visible to later neighbor queries. For
default-derived columns, private seededSurfaceColumn stages the current
floor and optional swamp/frozen prepass into private full-chunk storage,
then calls the steep selector, then consumes the default thickness float
and paints. Thus neighbor queries see both earlier painting and the current
floor/prepass, including self at clamped boundaries. Whole chunk remains
transactional: even failed selection after prior writes only changes private
storage, which is freed on failure. Blocks/results/full MT publish at success.
Output may alias original blocks; metadata and other outputs stay disjoint.

sampledFrozenSurfaceColumn is now a private shared helper accepting optional
selection metadata. Public sampled frozen API delegates with NULL; sampling,
prepass and RNG behavior are unchanged. Old APIs retain signatures/support sets.
No automatic biome/provider/seed discovery is implied.

### Independent actual-painting validation

Expanded tests/bedrock_mixed_overworld_export.py with independent current-chunk
directional selection and steep-aware ordinary painting. New generated
tests/bedrock_mixed_overworld_steep_fixtures.h is a third full256-column fixture,
beside original five-builder and both-Mesa fixtures. All three regenerate
deterministically by SHA256. New C scenario binds all four vanilla steep
parameters/materials from named registry; uses generated heightMap128/origin0
(effective start127), current-block selection and the same shared stream/layout
as prior fixture. Override tokens: frozen_peaks packed_ice12, other three stone2.

New fixture uses both-Mesa builder pattern (X+2Z)%6, Mesa biome(index/5)%6,
noise[-12,0,6,10][(index/4)%4], rather than prior index%4 pattern. Four explicit
terrain heights create a threshold-sensitive query: local(1,3) starts90 and is
painted to highest nonair89; local(1,5) starts93. At later(1,4), north slope
gap changes3->4, switching selection. Local(0,4)/(2,4) start80 to avoid an
independent east-slope trigger; (0,4) skips the usual synthetic swamp solid
upper cap. Exporter asserts one changed-neighbor decision versus initial heights,
so a stale initial override grid is not equivalent.

Independent counters: default steep20, swamp steep24, frozen steep43,
changed-neighbor decision1, sand draws18, modern forest2/pillar fills221,
legacy forest2/fills6, swamp water19/lilies4, frozen ice15. All256 column hashes,
all results and next4MT words match. Alias mode checks full blocks/results/MT.
Final-column NaN and final default column with invalid direction flag each
roll back all blocks/results/full MT after prior staged writes. Existing
old-API compatibility/missing metadata checks remain. This is independent
synthetic explicit-input validation, not captured-game/world-seed parity.

Steep audit now85instructionanchors/4callbacks/5strings, passes. Added default
float at309c1d4 and swamp322596e/frozen32255ae tails to default309bd50, proving
selection-before-default-float and after specialized prepass ordering. Fresh
GCC build/all26CTests pass (6.66s parallel); fresh optimized Zig build/all26
pass (2.36s parallel). All processes terminal. No full completion audit passed.

NEXT ordered surface material adjustments and remaining provider metadata.
Installed minecraft:surface_material_adjustments.adjustments occurs in e.g.
extreme_hills, extreme_hills_mutated, extreme_hills_plus_trees_mutated,
frozen_peaks and crimson_forest. Inspect full schemas and native builder
309bd50: candidate calls2fc0cd0 at309be4a and2fa6340 at309be60 are next useful
trace points (not yet decoded as adjustment semantics). Scratch
TEMP/cubiomes-default-surface-builder.asm=309bd50 is available. Need actual
condition/range/noise resolution and ordering before binding asset adjustments
to existing explicit BedrockSurfaceAdjustment intervals. Then native surface
grid/terrain callback/shared-MT entry/setup-seed wiring, features/population/
structures/loot and full independent game parity remain. Green scoped surface
tests do not prove complete Bedrock support.

## Previous handoff: vanilla steep mountain assets and material binding added, 2026-11-24

Previous goal turn made progress (steep selection); this turn established
native omitted-flag defaults and added hash-backed vanilla lookup/binding.
Full goal active/incomplete. Preserve all untracked WIP. No client execution,
world mutation, commits or cleanup. Newest handoff supersedes old next steps.

Added tests/bedrock_steep_assets_export.py, generated
tables/bedrock_steep_surface_parameters_1_18_30.h and
tests/bedrock_steep_assets_manifest.json. Exporter reads installed biome JSON
with existing comment/trailing-comma parser; validates exact steep sub-schema,
material reference, boolean flags and four unique definitions. Records each
source filename/SHA256 and canonical material name/state JSON. Other mountain
fields such as peaks_factor/top_slide remain outside this scoped table.
--check reproduces both table and manifest against installed assets and passes.

Exact four rows: frozen_peaks -> minecraft:packed_ice {}; jagged_peaks,
snowy_slopes and stony_peaks -> minecraft:stone {}. All explicitly enable north
and east; omitted south/west resolve false using native defaults proven below.

New BedrockSteepSurfaceParameters {biome,material,directions},
getBedrockSteepSurfaceParametersModel (optional minecraft: biome prefix,
unknown/absent UNSUPPORTED), and bindBedrockSteepSurfaceMaterialModel.
Binder matches exact canonical material name/state JSON like existing vanilla
binders, validates boolean flags/symbolic entries, returns opaque caller token;
missing material UNSUPPORTED, multiple distinct matching tokens INVALID_ARGUMENT.
Output errors atomic. Does not implement custom pack overrides/runtime palettes,
other mountain fields or automatic per-column steep selection yet.

Native default proof: key650937b6 emplace326fb60 ->32768e0 at326fc41.
Temporary component begins rbp-39, address passed3276950/54 to insertion
32769f0 at3276961. EAX zero32768ff remains zero; DWORD[rbp+37]=eax at327693f
therefore zeros component+70..73. Insertion copies four bytes individually:
3276a4d/a51 (+70), a54/a58 (+71), a5b/a5f (+72), a62/a66 (+73).
This establishes false defaults separately from the four typed JSON callbacks
proved in the previous handoff. Expanded static steep audit82anchors,
4callback slots,5schema strings passes.

Scratch TEMP/cubiomes-mountain-component-emplace.asm=32768e0,
cubiomes-mountain-component-insert.asm=32769f0,
cubiomes-mountain-steep-schema-object.asm=2fbe770. UTF16; disposable.
A raw pattern hit at309fd3a was inside an unrelated stack QWORD store, NOT
component flag initialization; do not reuse it as evidence. Native inspection
remains static/read-only on the pinned client.

Tests in testSteepSurface cover all four rows, both materials, canonical binding,
unknown biome preservation, missing material, ambiguous tokens and invalid flag
rollback. Previous32768 independent slope decisions remain. Fresh GCC build/
all26CTests pass (6.75s parallel), optimized Zig build/all26pass (1.88s parallel).
GCC session86307 terminal exit0; all processes terminal. Asset --check passes.

NEXT integrate per-column steep metadata into default-derived chunk paths.
Important staging constraint: native builder309bd50 resolves steep at309c176..
1aa BEFORE its MTfloat at309c1d4, but AFTER outer floor placement and any
specialized swamp/frozen prepass (which tail/delegate into default). Selection
must inspect current full chunk blocks including previously painted columns
AND current column's floor/prepass writes. Current surfaceChunk allocates an
uninitialized generated buffer and writes one finished column at a time; do
not feed that partial buffer to neighbor scans. Initialize it with all input
blocks for the new path, and stage current floor/prepass in private chunk
storage before steep selection. Keep whole-chunk error publication atomic.
Do not precompute all slope overrides once from initial terrain. Older APIs
should retain explicit-context semantics; introduce additive metadata/API as
needed, with independent actual painting/shared-MT/order-sensitive fixtures.

After that, ordered interval material adjustments/provider metadata, native
surface grid/terrain callback/shared-MT entry and ultimate setup-seed wiring,
features/population/structures/loot and full independent game parity remain.
No full completion audit passed; explicit-input surface models are scoped.

Reproduce assets:
python -B tests/bedrock_steep_assets_export.py --biomes <installed>/data/definitions/biomes --table tables/bedrock_steep_surface_parameters_1_18_30.h --manifest tests/bedrock_steep_assets_manifest.json --check

## Previous handoff: native steep-material selection implemented, 2026-11-24

Previous goal turn made progress (both Mesa dispatch paths); this turn addressed
the remaining default-surface metadata gap. Goal active/incomplete. Preserve
all WIP and untracked files; no client execution/world mutation/commits/cleanup.

### New selection model

Added BedrockSurfaceSlopeDirections {north,south,west,east} and
selectBedrockSteepSurfaceOverrideModel in bedrock_noise.h/.c. Inputs are
explicit resolved material token (UINT32_MAX absent), context registry facts,
CURRENT full chunk blocks, optional generated height map with int16 origin,
height and world X/Z. Returns material token only when steep, otherwise
UINT32_MAX. Flags must be boolean; world coordinates within +/-30m. Errors
preserve output; no MT or terrain writes. It does not yet bind biome mountain
assets or install overrides automatically in chunk dispatch.

Native309bbe0 masks X/Z to local0..15, clamps each neighbor within the SAME
chunk (no cross-chunk query). North/south use heights at Z-1/Z+1; west/east
use X-1/X+1. north triggers southHeight-northHeight>3; south is the inverse;
west triggers eastHeight-westHeight>3; east is inverse. Strictly greater than3,
not >=3. Z-axis predicate short-circuits success before querying X-axis.

Private steepColumnHeight matches309bb10. Start at height-1, optionally cap
with signextend16(map[Z*16+X]-origin), using existing validated scan-cap helper.
Scan current blocks downward while Y>0 until non-air TYPE (native air handle
53fd8b8). Water and other nonair types count; even a state with air TYPE and
nonzero material kind is skipped. Nonpositive start/no hit returns0. Y0 is
never examined. Reads blocks(X*16+Z)*height+Y. Validates encountered tokens.
It intentionally does not cache a pre-surface height field: earlier column
writes can change the next column's slope decision.

### Native provenance and assets found

Default builder309bd50 looks up optional component via30a6280 at309c176;
component key650937b6 loaded30a6289. Predicate309bac0 checks any direction
byte70..73 and resolved material presence (+68 after dirty resolution), then
builder calls309bbe0 at309c19e and resolves material via2ba88d0 at309c1aa.

Mountain schema in function containing2fabd54 (scratch below):
north_slopes literal43c2040 loaded2fabf6e, functor vtable51d4120 at2fabf39,
+10 callback2fc8480 writescomponent+70 at2fc8490.
south_slopes43c2030 loaded2fac05a, table51d4090 at2fac025, callback2fc8440
writes+71 at2fc8450. west_slopes43c1ff0 loaded2fac146, table51d40c0 at2fac111,
callback2fc8400 writes+72 at2fc8410. east_slopes43c1fe0 loaded2fac23f,
table51d41b0 at2fac20a, callback2fc83c0 writes+73 at2fc83d0.
Strings are loaded using movsd/mov pieces, not LEA, so --rip search alone
misses directional strings. steep_material_adjustment literal43c2010 referenced
2fabd54. Raw objdump used for known-start leaf callbacks; client never executed.

Installed biome assets with minecraft:mountain_parameters /
steep_material_adjustment: frozen_peaks, jagged_peaks, snowy_slopes, stony_peaks.
Observed north_slopes/east_slopes true; frozen_peaks material packed_ice.
NEXT exporter must inspect all four exact materials/flags and defaults with
hash provenance; do not infer remaining material names from biome names.

Scratch TEMP/cubiomes-mountain-schema.asm contains schema function;
cubiomes-default-surface-builder.asm=309bd50;
cubiomes-surface-driver.asm=3244f90. UTF16 PowerShell redirect; disposable.
Key height anchors309bb16/bb21, bb54/bb59/bb5d/bb61 (signed cap), bb66/bb70
(Y>0), bbad/bbb0 (air identity), bbb2/bbba (scan). Neighbor clamp/polarity
and strict thresholds are preserved in new durable audit.

### Validation and next work

New tests/bedrock_steep_surface_export.py generates
tests/bedrock_steep_surface_fixtures.h: eight origin/map configurations times
16 directional masks times256positions =32768 independent decisions, hashed
per mask/config. Synthetic heights (17X+11Z+3XZ)%63, alternating default/other
air tokens above surface, selected water tops. Origins -32768,-64,0,32767;
mapped inputs mix wrapped relative caps,0,65535,32768. Tests cover edges,
negative world coordinates, signed wrap, short maps/invalid flags/tokens and
absence sentinel. Hand case changes current water neighbor14->13 against
height10: gap4 selects override, gap3 clears it. Exporter regeneration
deterministic bySHA256.

New tests/bedrock_steep_surface_audit.py verifies pinned67instructionanchors,
4typed callback slots and5schema strings; passes. Fresh GCC build/all26CTests
pass (7.22s parallel), optimized Zig build/all26pass (2.24s parallel). Session
27966 completed exit0; all processes terminal. Existing warnings unrelated.

NEXT bind vanilla mountain/steep parameters and apply selection immediately
before each ordinary/default-derived column in current-block chunk order;
do not precompute all overrides from initial terrain. Then ordered material
adjustment discovery/provider metadata, surface grid/shared-MT entry/setup seed
wiring, features/population/structures/loot/full independent game parity remain.
Full completion unproven; scoped tests do not establish full world-seed parity.

## Previous handoff: both Mesa versions integrated into mixed Overworld dispatch, 2026-11-24

Previous goal turn made progress (sampled legacy composition); this turn added
the floor/driver/chunk composition and independent actual painting coverage.
The full Bedrock goal remains active and incomplete. Preserve all uncommitted
and untracked work. No client execution, world mutation, commits or cleanup.

### Implementation and contracts

`applyBedrockSeededSampledLegacyMesaSurfaceColumnModel` composes the existing
floor helper (one raw MT draw, depth2+(word&3), floor token at buffer0..depth-1)
with sampled legacy Mesa (one MT float plus painting). Result sandDraws=0.
Temporary blocks and local stream/result make the whole operation atomic;
output may alias input. Native legacy sampling/painting behavior is unchanged.

New `BedrockLegacyMesaSurfaceChunkColumn` borrows an owned legacy surface,
painting state bindings and Bryce/forest flags. New additive
`applyBedrockSurfaceChunkWithMesaModel` accepts both modern and legacy metadata
arrays and supports NONE/default/swamp/frozen/legacyMesa/modernMesa. Arrays may
be NULL when their version is unused; missing required arrays/pointers are
INVALID_ARGUMENT. Metadata is indexed Z*16+X; blocks are (X*16+Z)*height+Y;
native visit order is X outer, Z inner. Caller supplies explicit setup seeds,
surface noise, biome/registry metadata and positioned shared MT. Whole chunk
publishes only after every column succeeds; output may alias blocks, other
buffers must be disjoint. No automatic version/biome/provider selection or
world-seed wiring is implied.

Private surfaceChunk takes an optional legacy array; every older API passes
NULL, retaining its support set and signature. In particular the existing
WithMesa118 API still returns UNSUPPORTED for legacy Mesa. No End/Nether
dispatch was added to this Overworld entry point.

### Independent validation

`tests/bedrock_mixed_overworld_export.py` now also writes
`tests/bedrock_mixed_overworld_both_fixtures.h`. Its new independent NumPy
legacy painter composes the existing independently transcribed setup/simplex
references, including the floor draw and legacy float/threshold/64-band rules.
The original five-builder fixture is retained unchanged in behavior.

Second fixture uses the same 33 named state tokens, vanilla plains/beach and
six Mesa parameter bindings, setup seed42 for all surface noise/bands, shared
MT seed123 skip137, chunk origin(-32,16), height128, sea64 and scan floor0.
Pattern (X+2*Z)%6 selects NONE/default/swamp/frozen/modernMesa/legacyMesa;
Mesa biome index is ((Z*16+X)/5)%6, ensuring both versions exercise vanilla
forest/Bryce flags. Synthetic terrain/noise formulas remain in the exporter
and C test. Modern uses bufferMinY=-64; legacy feeds combined height directly.
The independent second fixture records 86 sand draws, 3 modern forest
placements, 227 modern pillar fills, 2 legacy forest placements, 4 legacy
fills, 19 swamp water replacements, 4 lilies and 8 frozen ice replacements.
Exporter requires branch coverage; this remains explicit-input synthetic
validation, not captured-game/world-seed parity.

`testMixedOverworldPainting` runs both modes, checks all256 full-column block
hashes, all floor/thickness/sand results and next4 words of the shared MT.
In-place output matches separate output with complete result/full-MT equality.
Forced final-column NaN (legacy in the new mode) rolls back all blocks/results/
full MT after prior painting. Missing required legacy array rolls back too;
an unused NULL legacy array succeeds. Old WithMesa118 API matches the original
mode and rejects the new legacy mix without changes to output/RNG/results.
Both generated mixed fixtures regenerate deterministically by SHA256.

Fresh GCC build + all26 CTests pass (6.34s parallel); fresh optimized Zig
build + all26 pass (2.23s parallel). Native Mesa audit333 instruction anchors/
9 vtable slots plus constants/imports/names passes. All processes terminal.
No full-goal completion audit has passed.

NEXT resume the remaining provider/climate caps/material adjustments, native
surface-noise grid/terrain callback/shared-MT entry and ultimate setup-seed
wiring; both Mesa painting paths are now explicit-input composable, not a
complete native world generator. Features/population/structures/loot and full
independent game parity remain. Inspect current implementation and detailed
historical plan to identify the next unimplemented native provider/driver
stage, rather than assuming green scoped tests prove complete support.

## Previous handoff: sampled legacy Mesa painting composition implemented, 2026-11-24

Previous goal turn made progress (explicit legacy kernel); this turn added
combineBedrockLegacyMesaPillarModel and
applyBedrockSampledLegacyMesaSurfaceColumnModel in bedrock_noise.c/.h.
Goal active/incomplete; preserve all WIP/untracked files. No game execution,
world mutation, commits or cleanup. Newest entry supersedes older next steps.

Scalar pillar helper validates finite abs(inputs)<=32768, computes
v=min(raw4octavePillar,abs(surfaceNoise)); ifv<=0 returns0, otherwise
min(ceil(abs(roof)*50)+14,v*v*2.5)+64, retaining SSE float boundaries.
Modern helper remains separate (different inputs/scales/roof cap).
Sampled wrapper uses owned BedrockLegacyMesaSurface: band group2 at
float(intXZ)/512; Bryce-only group0 atXZ*.25, roof group1 atXZ/512 only when
group0>0 andabs(surfaceNoise)>0. Delegates explicit64band kernel with combined
height; NO modern minY/relative-ceiling conversion. WorldXZ +/-30m, flag0/1,
finite surface noise validated. Underlying kernel provides atomic blocks/
MT/thickness and alias output contract. No driver floor placement yet.

Expanded tests/bedrock_legacy_mesa_noise_export.py and generated fixture:
144 independent scalar pillar floatbit cases including roof-cap-dominant and
shape-dominant branches. 120 independent sampled input rows =5setupseeds*
4XZpoints (origin,negative,>2^24,worldborder)*3surfaceNoises*2Bryce flags.
Each row supplies independently sampled bandnoise/combinedheight. C runs both
forestflags for240 fullcolumn/depth/fullMT composition comparisons against
the independently validated explicit kernel (previous216fullcolumn fixtures
remain). Also verifies border-invalid output/MT/thickness rollback. This is
composition coverage, not240additional independently generated fullblocks.
Previous rawstate8hashes/168rawsamples/50signedlookups remain unchanged.
Fixture regeneration deterministic before final grid expansion; final expanded
fixture generated successfully and consumed by both fresh builds below.

Native Mesa static audit expanded to333instructionanchors/9vtables plus
constants/imports/names; passes. New pillar anchors3469b8f (Bryce flag),
3469c10/c24/c29/c2e (field+48/scaled sample), c45/c49/c4d/c51 (abs/min/positive),
c53/c5b/c5f/c6f (roof+50 andscale), c78/c7c/c83/c8b (square/abs/scales),
c93/c97/c9b/c9e/ca1/ca4 (ceil), ca9(+14), cb2(min), cb7(+64).
Constants4408d44=.25,4408914=1/512,4409974=14,4409a80=50,
44096e8=2.5,4409ab8=64. Native column scratch as below remains useful.

Final fresh GCC build/all26CTests pass (3.79s parallel), optimized Zig
build/all26pass (2.87s parallel). Earlier same-turn passes6.38s/1.73s predate
the expanded144scalar grid; final results supersede them. All processes terminal.
No new unrelated warnings/issues. Full-goal completion unproven/incomplete.

NEXT floor-to-sampled-legacy driver composition (rawfloor draw thenonelegacy
float, sandDraws0), then mixed chunk API supporting both Mesa versions while
preserving older API support sets. Current applyBedrockSurfaceChunkWithMesa118Model
still rejects legacy. Add independent seeded/fullmixed fixtures, fullMT/alias/
finalcolumnrollback, namedregistry/vanillaparameter integration. Then provider/
climate caps/material adjustments, native surfacegrid/terraincallback/shared
MT entry, ultimate setup-seed wiring, features/population/structures/loot and
independent full-game parity. Explicit setup seed is not world-seed parity.

## Previous handoff: explicit legacy Mesa painting kernel implemented, 2026-11-24

Previous goal turn made progress (legacy setup/sampling/selector); this turn
decoded and implemented applyBedrockLegacyMesaSurfaceColumnModel in
bedrock_noise.c/.h. Full Bedrock goal active/incomplete. Preserve all WIP and
untracked sources/fixtures/docs. No client execution, world mutation, commits
or cleanup. Newest handoff supersedes older next-step/validation summaries.

Explicit kernel inputs: shared BedrockMesaSurfaceStates118 property bindings,
64 bands, column and context facts/materials/seaLevel/lowerScanBound, scalar
surface noise, sampled band noise, combined finite pillarHeight0..32768,
forest flag and positioned MT. Height1..32768, EXCLUSIVE lowerScanBound
-1..height-1. Required material slots0/1/3 only. One MT float; depth is
trunc((random*.25 + surfaceNoise/3)+3), unlike modern random+(noise/3+3).
Cosine sign is cosf((surfaceNoise/3)*pi)>0. Temporary blocks/local MT preserve
all outputs and thickness on any error; output may alias column.

Legacy native3469af0 differences from modern:
- No preliminary above-gap/water abort scan and no persistent seen-terrain flag.
- Main scan height-1 down while Y>lowerScanBound, bedrock TYPE stops.
- Air/water material kinds0/5 become default stone when
  Y<lowerScanBound-35+trunc(pillarHeight), including caves/water below earlier
  terrain. Fill happens before15processed limit and filled cells do not count.
- Air TYPE resets remaining=-1; stone TYPE only painting; other types preserve
  remaining. Stone counts toward15 even when remaining<=0, unless just filled.
- Exposure resets top marker; depth<=0 sets persistent filler=foundationslot3;
  else sea-4..sea+1 updates filler=midslot1. remaining=depth+max(0,Y-sea).
- At/above sea-1: forest ifY>sea+23+2*depth (modern33), signpositivecoarsedirt
  elsegrass; otherwise high surface ifY>sea+3+depth (modern10). High interval
  sea+1..sea+64 chooses hardclay ifcospositive, else band; outside interval
  usesorange1. Low surface writes topslot0 and sets top marker.
- Belowsea-1: filler equal CURRENT clay mutates orange/currentclay; else filler.
- Continuation remaining>0 decrements, top marker choosesorange otherwiseband;
  uncolored16writeshardclay, colors0..15 mutate CURRENT clay then write.
  UINT32_MAX mapping retains CURRENT clay including earlier mutations.
- Scalar selector error (e.g. negative signed remainder) rolls back complete
  operation, avoiding native out-of-table access. No floor stage/noise sampling
  or driver invocation is implied by explicit kernel.

New tests/bedrock_legacy_mesa_column_export.py generates independent NumPy
tests/bedrock_legacy_mesa_column_fixtures.h:216 full64block/depth/next4MT rows
(3seeds*3surfaceNoises*2forest*3pillarHeights*2sea*2lowerBounds). Synthetic
water63/30/5, gaps60+/45/25/10, bedrock0. bandNoise.25 doubles to half and
nearbyintf ties-to-even offset0. Independent branch counts: hard438,
color3024, fill684, fill_after_quota324, forest90, top48. Exporter asserts
coverage, regeneration deterministic bySHA256. C verifiesallrows, in-place
output, NaN rollback, lookup error after partial painting, all-missing-color
fallback. Hand-derived4block case first resolvesorange12 belowsea then missing
color2 retains12, proving fallback preserves updatedclay rather than base4.

Expanded Mesa static audit307instructionanchors/9vtable slots passes plus
legacy depth/cos constants, rounding import, names/otherconstants. Key scan
anchors3469e15/e1c/e1f; materialfill3469e7e/e82/e87/e8c/e92/e94/e9d/ea8;
quota3469eb2; forest3469fdc (23), high346a072 (3), bandrange346a08a (64);
top346a1f9; filler/currentclay346a21a; continuations346a2ce/2d0/391;
filled exclusion346a444/450, exclusive end346a45e/461. Depth3469da8/db9/dbe/
dca/dd2 and cos3469ddd. Native column scratch remains
TEMP/cubiomes-mesa-legacy-column.asm (3469af0, UTF16; disposable).

Fresh GCC build/all26CTests pass (4.36s parallel), optimized Zig build/all26
pass (2.42s parallel). Sessions50225 and99278 terminal exit0, all processes
terminal. Existing compiler warnings unrelated. No full-goal completion audit.

NEXT add combined legacy pillar helper/sampled column composition using owned
setup; native value=min(group0(XZ*.25),abs(surfaceNoise)), ifpositive
height=min(ceil(abs(group1(XZ/512))*50)+14,value^2*2.5)+64 else0, onlyBryce.
Bandnoise group2(XZ/512); legacy painting uses height with exclusive scan floor
as described, not modern bufferMinY-relative ceiling. Add floor-to-legacy
driver and mixed chunk dispatch (currently legacy unsupported), independent
seeded/fullmixed parity and rollback. Then remaining provider/climate caps/
material adjustments, native surfacegrid/terraincallback/shared-MT entry,
ultimate setup-seed wiring, features/population/structures/loot/fullgame parity.
Explicit setup-seed models do not prove world-seed parity.

## Previous handoff: legacy Mesa owned setup/noise/band lookup implemented, 2026-11-24

Previous turn made progress (64-band generator); this turn added owned setup
and raw sampling plus exact scalar legacy selector. Goal active/incomplete;
no native code execution/world mutation/commits/cleanup. Preserve all WIP.

BedrockLegacyMesaSurface in bedrock_noise.h owns offsets[6][3],
permutation[6][512], bands[64]. initBedrockLegacyMesaSurfaceModel(release,
uint32seed,out) initializes five sequential records from MT A, reseeds MT B
to same seed, initializes record5 then calls legacy band generator on B's
continued state. Uses audited initSurfaceNoiseRecord(reverse=1); no self
pointers. sampleBedrockLegacyMesaNoiseModel groups0=records0..3 (pillar),
1=record4 (roof),2=record5 (band offset), raw30504a0 simplex, caller-scaled
finite XZ within +/-30m. Explicit setup seed provenance remains separate.

selectBedrockLegacyMesaBandModel accepts64bands,Y,samplednoise. Native346ac20
samples group2 at float(intXZ)*1/512 (constant4408914), doubles sample and
calls IAT408e328. Verified exact PE import is **nearbyintf**, NOTroundf.
Model uses nearbyintf, respecting current FP rounding mode; native default
ties-to-even. Then uint32wrap(Y+64+offset), signextendint32 and signed%64.
Negative resulting indices INVALID_ARGUMENT with output preserved, rather
than reproduce native out-of-table access. Negative exact multiples64 are
valid index0. Scalar noise finiteabs<=32768; validatesallcolors0..16; no RNG.
Modern selector remains different (roundf*4,unsigned64mod192).

New tests/bedrock_legacy_mesa_noise_export.py generates
tests/bedrock_legacy_mesa_noise_fixtures.h: eight fullownedstate hashes including
alloffsetfloatbits/permutationentries/bands,168rawsamplebit fixtures (8seeds*
3groups*7points),50lookupcases with half ties,int32limits,negative residues.
Tests inbedrock_blending.c verify all, invalidsetup/sample/lookup rollback,
NaN/group errors and malformedbands. Regeneration deterministic bySHA256.
Expanded Mesa audit267instructionanchors/9vtable slots plusconstants/import
passes. New imported_symbol helper walks bounded PE importdescriptors and
nullterminated thunktables, verifies408e328=nearbyintf. Fresh GCC26/26 (6.56s
parallel), optimizedZig26/26 (2.07s parallel) pass; session37330 terminal exit0,
allprocessesterminal. Compiler warnings remain unrelated.

Additional native column evidence for NEXT painting work:
3469c2e samples field+48 atworldXZ*.25 (4408d44), value=min(sample4,
abs(explicitsurfaceNoise)); ifvalue>0 then3469c6f samplesfield+50 atXZ/512.
height=min(ceil(abs(roof)*50)+14,value*value*2.5)+64; capconstant4409974=14
(modernuses24 anddifferentinputs). Callsbandselector viafield+58 at346a0ba
and346a391. Need audit exact scan, Y origin, forest/top/filler and15quota,
pillarfill, bedrock and MT ordering before writing/reusing paintingkernel.
Native fullcolumn scratch TEMP/cubiomes-mesa-legacy-column.asm=3469af0.

NEXT implement legacy pillar/column composition and dispatch with independent
fullcolumns/chunkfixtures; then remaining provider/climatecaps/material
adjustments, native surfacegrid/terraincallback/sharedMT entry, ultimategame
setup-seed wiring, features/population/structures/loot/fullindependentgame
parity. No full-goal completion audit passed. Older handoffs retain setup,
bandgenerator andmodernintegration evidence; newest entry supersedes their
nextsteps/validation summaries.

## Previous handoff: legacy Mesa 64-band generator implemented, 2026-11-24

Previous goal turn made progress (actual mixed Overworld painting); this turn
traced legacy setup and implemented generateBedrockLegacyMesaBandsModel in
bedrock_noise.c/.h. Full goal remains active/incomplete. Preserve all WIP and
untracked sources/fixtures. No client execution/world mutation/commits/cleanup.

Native setup346a4b0 takes uint32 seed from r8d (346a4e6). MT A seeded at
346a558/562, constructs count4 at346a59c, calls3050390 at346a5bb with flag0,
stores field+48; then count1 at346a63c/call346a65b, continued same MT,
stores field+50. Fresh MT B with same uint32 seed at346a6f5/6fc constructs
count1 at346a736/call346a752 flag0, stores field+58. Finally346a951 passes
MT B (already advanced by one octave) to band generator346a9c0 at346a958.
These are simplex octave vectors, not modern named DoublePerlin fields.
3050390 invokes2c55210, known false flag stores offsets Z/Y/X. Threefloat+
256bounded draws per record, offsets unused by 2D sample but consume RNG.
Existing initSurfaceNoiseRecord(reverse=1) and frozen simplex sampling are
likely reusable after completing the setup/sample audit. Do not reuse the
modern Xoroshiro Mesa noise configuration.

Legacy bands346a9c0 fill64 bytes with16 (uncolored; literal440ba00 contains
16copies16). Orange pass index0 then bounded5+1 before write and loopincrement.
For colors4/12/14 each: count bounded4+2; width bounded3+[1,2,1], startbounded64,
clip runs at64. White pass count bounded3+3, index0; each iteration FIRST adds
bounded16+4, writes0 if index<64. Gray8 at previous/next cells conditionally
uses same native MT bit27 booleans as modern; bounds index>1 / index<63.
Crucially all white iterations consume the offset even after index>=64;
do not break when table end is exceeded. API takes positioned caller MT,
does not seed or skip; copies MT/table transactionally, same color codes as
modern but fixed64length. Setup positioning remains separate.

New tests/bedrock_legacy_mesa_bands_export.py generates
tests/bedrock_legacy_mesa_bands_fixtures.h with16 independent NumPy full64table/
next4MT fixtures: seeds0,1,3,42,85,2345,80000000,ffffffff times skip0/259.
Skip259 is a positioned-stream case, not yet a complete setup composition
test. Seed85 skip0 count5 reaches index64 at iteration3, then consumes the
remaining offset: exporter asserts coverage after table end. Tests in
bedrock_blending.c also check invalidrelease rollback. Expanded Mesa static
audit passes243instructionanchors/9vtable slots plus constants/enum strings.
Fresh GCC26/26 (5.73s parallel), optimizedZig26/26 (1.82s parallel) pass.
Build/test session52122 completed exit0; all processes terminal.

Read-only scratch TEMP: cubiomes-mesa-legacy-setup.asm=346a4b0,
cubiomes-mesa-legacy-bands.asm=346a9c0,
cubiomes-mesa-legacy-column.asm=3469af0,
cubiomes-legacy-simplex-octave-init.asm=3050390. Scratch disposable; essential
addresses/rules above are durable. Native probe --function for unwind code;
raw objdump for known-start leaves. PowerShell redirected asm is UTF16.

NEXT finish legacy noise init/sampling and composition with positioned bands,
then legacy painting and dispatch. Native band selector346ac20 samples
30504a0 at intXZ convertedfloat *constant4408914, doubles noise, calls IAT
408e328 (exact import still needs verification), convertsint then computes
SIGNED int32 (Y+64+offset)%64 before reading bands. Do not substitute modern
unsigned64/mod192 behavior; negative remainder may access outside table, so
define a validated model domain from actual native callers. Column3469af0
samples fields+48/+50 at3469c2e/6f, and selector+58 at346a0ba/346a391.
Trace exact coordinate scales/pillar arithmetic/scan differences before
reusing modern paint. Remaining provider/climate caps/material adjustments,
native surface grid/shared MT entry, seed wiring, features/population/
structures/loot/full independent game parity still outstanding. No full-goal
completion audit has passed; explicit setup-seed models are scoped.

## Previous handoff: independent mixed Overworld painting integration passes, 2026-11-24

Previous goal turn made progress (vanilla Mesa state binder); this turn added
actual painting integration and independent validation. Full goal stays active
and incomplete. No library API changes this turn. Preserve all untracked WIP.

New tests/bedrock_mixed_overworld_export.py uses NumPy MT19937, existing
independent named Perlin/simplex references and separately composed painting
rules; it never calls the C library. Generates
tests/bedrock_mixed_overworld_fixtures.h: per-column full-block hashes,
floor/thickness/sand draws and next four words after the shared chunk stream.
Regeneration verified deterministic by SHA256 before/after. This is synthetic
terrain with explicit setup seeds, not captured-game/world-seed parity.

testMixedOverworldPainting in tests/bedrock_blending.c binds a 33-state named
registry in reversed entry order, default globals, vanilla plains/beach
parameters, all six vanilla Mesa parameter sets and the Mesa painting states.
Initializes Mesa noise/bands and frozen noise with setup seed42, fixed biome
noise normally; frozen temperature input is base0, modifier0, sampled at sea64.
Positioned shared MT seed123, skip137; chunk origin(-32,16), height128, sea64,
Mesa bufferMinY=-64. Builder pattern kind=(X+2*Z)%5 selects NONE/default/swamp/
frozen/Mesa; biome index=(Z*16+X)%6, surface noise[-9,0,6,10] by index%4.
Metadata Z*16+X, blocks(X*16+Z)*128+Y, native X-outer/Z-inner visitation.
Terrain stone top60+(index*7)%64, air gap25, hardened-clay interruption45,
bedrock0. Swamp columns deliberately have highest air63 and solid blocks above
to exercise native material-kind scan; frozen columns have water55..63.

Independent reference records 77 sand draws, 20 swamp water replacements,
4 lilies, 8 frozen ice replacements, 227 pillar-fill blocks and 2 forest
surface placements. These branches are required by exporter assertions.
C checks every output column hash, every result and final next4 MT words;
in-place painting equals separate output with full MT/result equality.
NaN noise in forced final-column Mesa rolls back blocks/results/full MT after
all earlier painting. Prior synthetic nonstone driver fixture remains useful.

Fresh GCC build + all26 CTests pass (3.66s parallel); fresh optimized Zig
build + all26 pass (3.01s parallel). Focused integration also passes. All
processes terminal, fixture regeneration deterministic. No native executable
execution/world changes/commits/cleanup. Existing compiler warnings unrelated.

NEXT legacy Mesa: native factory3253210/vtable522cc70, setup346a4b0,
column3469af0. Modern version gate321e0f0 already audited. Need trace legacy
MT octave construction, bands/painting and actual setup seed behavior rather
than reuse modern Xoroshiro noise spec. Also remaining provider/biome climate
caps/material adjustments, native surface-noise grid/terrain callback/shared
MT entry, ultimate setup-seed wiring, features/population/structures/loot and
independent full-game parity. Explicit setup-seed surface models remain scoped;
no full-goal completion audit has passed. Read older entries for exact APIs,
native addresses and validation evidence.

## Previous handoff: vanilla Mesa painting state binder implemented, 2026-11-24

Previous goal turn made progress (property tests); this turn resolved the
default alias question and added bindBedrockMesaSurfaceStates118Model in
bedrock_noise.c/.h. The full goal remains active and incomplete. Preserve all
untracked WIP; no commits, game execution, world mutation or cleanup occurred.

Native evidence: state table builder 0x2d51760 starts edi=0 at 0x2d517d9/dc,
passes di as raw state bits into 0x2d4ccd0 at 0x2d518cb/d1; that constructor
stores bits at state+8 (0x2d4ccec). It installs vector entry zero as default
block+0x2b8 at 0x2d5195c/63/66. These anchors already existed in the facts
audit. The missing check was the post-table override: registry initialization
0x2c69b50 calls the table builder at 0x2c69bd7 then virtual+0x4c8 at
0x2c69be6. Stained clay constructor installs vtable 0x51bd0f0 (0x2cf5c82),
dirt constructor installs 0x51edc38 (0x2ccb838). Both +0x4c8 entries point to
leaf 0x2d52b90, which only adjusts friction at block+0x118 and returns rcx;
it leaves the default pointer unchanged. With verified enum serialization
0=white / 0=normal, this supports default aliases used by symbolic registry.
The +0x500 property-add target is 0x2d567b0; it records descriptor cardinality
and bit packing, not a default color. Leaf 0x2d56910 only copies property ID.

Expanded tests/bedrock_surface_facts_audit.py passes 246 instruction checks,
22 material slots and two post-table hook pointers, output TEMP/
cubiomes-clay-default-audit.json. Session 44975 completed exit 0. Native
scratch TEMP/cubiomes-block-state-init.asm and cubiomes-block-base-ctor.asm
are disposable; authoritative function addresses are recorded above.

Binder contract: validates a dense symbolic registry via existing binder;
resolves default air/stone/bedrock/grass/hardened_clay/stained_hardened_clay,
explicit coarse dirt and all 16 color variants. Optional minecraft: prefix
accepted by registry facts. Default stained clay supplies white; a separate
explicit white entry conflicts with that default and is rejected. All colors
are required: omitted caller entries must not masquerade as failed native
property lookups. Missing inputs return UNSUPPORTED, malformed/duplicate
registries INVALID_ARGUMENT; output errors atomic. No runtime palette or
custom block definition support is implied. Material parameters still bind
through the existing vanilla Mesa parameter/material APIs.

tests/bedrock_blending.c composes the binder with a 45-state registry whose
original 27 entries are reversed in entry order, verifies every token/color,
missing coarse dirt and missing black, white/default and normal/default
ambiguities, and complete output rollback. Fresh GCC build + all 26 CTests
pass (6.26s parallel); fresh optimized Zig build + all 26 pass (1.95s parallel).
All build/test/audit sessions terminal; unrelated unused-parameter warnings
remain. LastTestsFailed.log can be stale; latest completed CTest is authoritative.

NEXT: compose the named registry, vanilla Mesa parameter/material binding,
resolved painting states, owned noise/bands and actual painting through mixed
Overworld chunk dispatch. Add an independent mixed actual-painting fixture
covering NONE/default/swamp/frozen/Mesa; existing NONE/Mesa mixed fixture uses
synthetic nonstone columns and proves driver ordering only. Then legacy Mesa,
provider/biome caps/material adjustments, native surface-noise grid/shared-MT
entry, ultimate setup-seed wiring, features/population/structures/loot and
independent full-game parity remain. Explicit setup-seed models do not prove
world-seed parity. No full-goal completion audit has passed.

## Previous handoff: clay property regression coverage passes, 2026-11-24

User reactivated the full goal after the pause. Previous goal turn was a
requested pause; this turn made implementation/validation progress. Added
tests in tests/bedrock_blending.c for hardened clay facts, all 16 canonical
stained-clay colors, both dirt variants, invalid light_gray/case/empty/extra
property/trailing-whitespace rejection, and unchanged output on errors.
Updated bedrock_noise.h's state-property contract. Fresh GCC build and all
26 CTests pass (parallel run 4.52s); fresh optimized Zig build and all 26 pass
(parallel run 3.33s). Both build processes and test runs are terminal.
Existing unrelated unused-parameter compiler warnings remain.

Default-state alias proof is still outstanding; these tests validate explicit
properties, not native default selection. Dense-registry Mesa composition and
the rest of the full scope remain incomplete as listed below.

Correction to earlier evidence interpretation: leaf 0x2d56910 loads [rdx+8]
into [rcx+0x298] and returns rcx; it copies the descriptor's property identity,
not a color/default value. Stained-clay constructor installs vtable 0x51bd0f0
at 0x2cf5c82. Its +0x508 entry (0x51bd5f8) points to leaf 0x2d567a0:
load r8=[rdx+0x10], tail dispatch via block vtable +0x500. Thus the registration
call at 0x2c8aabd proceeds through this property-add path. Both leaves lack
unwind entries: use raw objdump at these known starts; the probe's --function
correctly rejects them. Next resolve +0x500 implementation and native default
state construction/property-value selection, then add alias/dense-registry
coverage and Mesa state assembly. Do not treat enum numbering as default proof.

## Previous handoff: paused at user request, clay registry changes untested, 2026-11-24

The user requested documentation so work can continue later. Stop implementation
here. Full Bedrock 1.18.30 support remains incomplete. This entry supersedes
older next-step and validation summaries; preserve all existing WIP and untracked
files. Nothing was committed, cleaned, reset, or executed in the game.

### Changes since the last tested checkpoint

`bedrock_noise.c` now includes hardened_clay (native type handle 0x53fdf38,
material kind 3) and stained_hardened_clay (0x53fdef0, kind 3) in default facts.
`getBedrockSurfaceStateFactsModel` additionally parses exact canonical dirt JSON
(`{"dirt_type":"normal"}` / `{"dirt_type":"coarse"}`) as variants 0/1 and
stained clay `{"color":"NAME"}` as variants 0..15 using the verified enum map
below. Dense-registry duplicate detection was extended from sand to dirt and
stained clay by comparing parsed variants. These C changes have NOT been built
or tested. Header documentation and regression tests have NOT yet been updated.

Important unresolved assumption: duplicate detection currently treats `{}` as
equivalent to explicit dirt normal / stained clay white because default facts
use variant 0. Native enum numbering is proven, but default-state property
selection still needs native evidence. Prove this or revise alias handling
before claiming the new binding behavior is correct. A string at 0x43af1d8
examined during research is `itemGroup.name.stainedCl...`, NOT evidence of a
default white color. The color parser's prefix length 10 and total length
name length + 12 were checked; keep exact canonical JSON behavior intentional.

### Native evidence and completed audit

`tests/bedrock_surface_facts_audit.py` gained both clay registration chains and
constructor/material forwarding anchors. Its last process (session 98863)
completed with exit code 0; output is in TEMP/cubiomes-clay-facts-audit.json.
No processes from this work remain pending. This static audit passes; it is
separate from C compilation and regression testing.

Hardened clay: literal 0x42c87a0 -> static initializer loads 0x706c26/stores
0x706c75 -> hashed key 0x4e27570 -> registration 0x2c8c218 -> constructor
0x2cc7e00 -> final handle 0x53fdf38 assigned at 0x2c8c3a9 via 0xf1ac70.
Material kind 3 is supplied at 0x2c8c1eb to 0x2c57370 (call 0x2c8c1f0).
Constructor captures r8 at 0x2cc7e32, forwards to r9 at 0x2cc7ef0, calls
base 0x2d519a0 at 0x2cc7efd.

Stained clay: literal 0x42cb420 -> loads 0x711cf6/stores 0x711d45 -> key
0x4e2c070 -> registration 0x2c8a9f4 -> constructor 0x2cf5b80 -> handle
0x53fdef0 assigned at 0x2c8aba1 via 0xf1ac70. Kind 3 supplied at 0x2c8a9c7
to 0x2c57370 (call 0x2c8a9cc). Constructor captures r8 at 0x2cf5bb2,
forwards to r9 at 0x2cf5c70, calls base 0x2d519a0 at 0x2cf5c7d.
Color descriptor 0x53ffbe0 is referenced at 0x2c8aaae and bound by
0x2d56910 at 0x2c8ab0d.

Pinned client: `%APPDATA%/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe`,
SHA256 `de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.
Use static read-only inspection only. Objdump is
`C:/msys64/mingw64/bin/objdump.exe`; the reusable probe is
`tests/bedrock_native_probe.py --exe <client> --function 0xRVA --objdump <objdump>`.
Its --rip mode finds LEA references only. For leaf functions without unwind
metadata use raw objdump from a known instruction boundary. PowerShell `>`
scratch output is UTF-16. TEMP scratch files include
cubiomes-stained-clay-ctor.asm and cubiomes-block-registration.asm; they are
convenient but disposable, and all essential addresses are preserved here.

### Resume sequence and validation boundary

1. Read this entry and the enum evidence immediately below; inspect current C
   changes before continuing. Prove default property aliases or adjust them.
2. Add meaningful tests for both clay facts, all 16 color values, normal/coarse
   dirt, rejection of light_gray and extra properties, error rollback, and
   dense-registry alias/ambiguity behavior. Update the public header comment
   which currently describes only sand/stone property support.
3. Fresh-build GCC and optimized Zig configurations, then run all 26 CTests in
   each. Latest PRE-CHANGE passes were GCC 26/26 (14.69s), Zig 26/26 (4.22s);
   these do not validate the current C edits. Native Mesa audit previously
   passed 195 anchors / 9 vtables plus enum strings. Vanilla Mesa asset check
   also passed before these edits. Old LastTestsFailed.log can be stale.
4. Assemble BedrockMesaSurfaceStates118 from the named registry and vanilla
   Mesa materials, including grass, coarse dirt and all clay colors. Add an
   independent actual-painting mixed Overworld fixture covering the builders;
   the existing NONE/Mesa mixed test isolates driver/RNG behavior using
   synthetic nonstone columns.
5. Continue legacy Mesa and remaining provider/biome climate caps/material
   adjustments, native surface-noise grid/terrain callback/shared MT entry,
   ultimate setup-seed wiring, features/population/structures/loot and full
   independent game parity. Explicit setup-seed models do not prove world-seed
   parity. No full-goal completion audit has passed.

Poll live build sessions to completion rather than restarting on observation
timeouts. Zig may require the existing approved `cmake --build build-zig`
escalation for its external cache. Preserve all untracked sources, generated
tables, exporters, fixtures and documentation: they contain essential work.

## Previous handoff: native Mesa enum names/numbers confirmed, 2026-11-24

Resumed from current worktree; prior turn's native enum investigation had not
yet been saved. Confirmed numeric serialization maps, not inferred Java order:
color0white,1orange,2magenta,3light_blue,4yellow,5lime,6pink,7gray,8silver,
9cyan,10purple,11blue,12brown,13green,14red,15black.
Bedrock canonical value8 is `silver`, not `light_gray`.
dirt_type0=`normal`,1=`coarse`; this proves Mesa's dirtvariant1 meanscoarse.

Color property ctor2eaedf0 initially installs genericvtable518c008 but FINALLY
replaces with51ae110 at2eaee6f. Final+8 serialization callback2eaed60 calls
2e8c790 at2eaed89. That function builds static numeric->string map:
zero index initializedfromesi0 at2e8c92e; 1..15immediates at2e8c963,
99d,9da,a0d,a40,a66,a8c,ab2,aeb,b23,b6b,ba3,bea,c31,c7a
(all prefixed2e8c). Adjacent stackstrings are literals or inlineimmediates.
Verified literalnames including8silver at4329774; inline5lime/6pink/7gray/
9cyan/11blue. Mapentries40bytes apart beforeconstruction e08d70 at2e8ccef.

Dirt property finalvtable51ae158; +8 callback2eae040 calls numericserializer
2e8e5b0 at2eae069. Map0initialized2e8e743,1immediate2e8e779;
normalstring42c592c, coarsestring43b56ac. Twoentries inserted e08d70 at2e8e7df.
These final vtables supersede temporary generic518c008 seenearlier.

Expanded Mesa audit195instruction anchors/9vtables plus13enum strings and
priorattributes/noises/constants passes onpinnedclient. No C changes thisstep;
latest GCC26/26(14.69s),Zig26/26(4.22s) frompriorentry remain C validation.
ScratchTEMP cubiomes-color-value-serialize.asm=2e8c790,
cubiomes-dirt-value-serialize.asm=2e8e5b0. Read-only staticinspection only;
no clientexecution/worldmutation/commits. Preservealluncommitted/untrackedWIP.

NEXT add clay/hardenedclay native blocktype/materialfacts, support verified
canonical color/dirt properties in symbolicregistry, and assembleMesaStates
fromvanillaparameters plusresolvedcolors/grass/coarsedirt. Thenfullmixedpainting,
legacyMesa andremainingprovider/grid/MTentry/setupseed/features/population/
structures/fullindependentgameparity. Fullgoalactiveandincomplete.

## ACTIVE handoff: vanilla Mesa asset parameters and token bindings added, 2026-11-21

Added tests/bedrock_mesa_assets_export.py, hash-backed
tests/bedrock_mesa_assets_manifest.json and generated
tables/bedrock_mesa_surface_parameters_1_18_30.h. Scans installed biome JSON,
requires exact Mesa schema, canonical materialname/statesJSON, bool flags and
signed16 seafloordepth; records eachsourceSHA256. --check verifies table and
manifest againstinstalledassets. Sixrows: mesa,mesa_bryce,mesa_plateau,
mesa_plateau_mutated,mesa_plateau_stone,mesa_plateau_stone_mutated.

All share seafloordepth7, topred sand, midhardened_clay, seaFloorgravel,
foundationstone,seawater, claystained_hardened_clay, hardclayhardened_clay.
Onlymesa_bryce hasbryce=true; onlymesa_plateau_stone hasforest=true.
Mutatedforest counterpart explicitlyfalse inasset; do not inferflagsfromnames.

Added BedrockMesaSurfaceParameters andBedrockMesaSurfaceMaterials in.h,
getBedrockMesaSurfaceParametersModel andbindBedrockMesaSurfaceMaterialsModel
in.c. Getter acceptsoptional minecraft:prefix, returnsinstalledfacts only,
notruntimeoverrides/versionselection. Binder reusesordinary5materialbinder
andsharedprivate canonical resolver forclay/hardclay, validates0/1flags,
returnsopaquecaller tokens/flags/seaFloorDepth. Missingentry UNSUPPORTED,
malformed/ambiguousreferences INVALID_ARGUMENT; allerrors atomic.
Colors, grass/dirtvariants andblockfacts remainseparate, not guessed.

Tests coverall6rows/flags/materialIDs/depth, missingclay rollback andinvalidflag
rollback. FreshGCCbuild/all26pass14.69s; optimizedZigbuild/all26pass4.22s;
exporter--check passes. Allsessions terminal. No clientexecution/worldmutation/
commits. Preserve allnewuntrackedtable/manifest/exporter andpreviousWIP.

NEXT nativecolor/dirt enumvalue mapping andclay blockfacts needed fordense
namedregistry->MesaStates assembly; thenactualmixed5builder paintingfixture,
legacyMesa andremainingprovider/grid/MTentry/seedwiring/features/population/
structures/fullindependentgameparity. Fullgoalactive/incomplete.

Reproduce assetcheck:
python -B tests/bedrock_mesa_assets_export.py --biomes <installed>/data/definitions/biomes --table tables/bedrock_mesa_surface_parameters_1_18_30.h --manifest tests/bedrock_mesa_assets_manifest.json --check

## ACTIVE handoff: modern Mesa mixed Overworld chunk dispatch implemented, 2026-11-21

Added BedrockMesaSurfaceChunkColumn118 (noise/states/bands pointers plus
bufferMinY/Bryce/forest flags) and applyBedrockSurfaceChunkWithMesa118Model.
Additive API accepts previous fixed/frozen metadata plus percolumnMesa array.
Private surfaceChunk gains optionalMesa input; all previous callers passNULL,
retaining their supported builder sets/signatures. New API supports NONE,
DEFAULT,SWAMP,FROZEN_OCEAN,MESA_118; otherdimensions/legacyMesa UNSUPPORTED.
Required metadata validated only for selectedbuilders; NULLMesa/frozen array
with relevantbuilder returns INVALID_ARGUMENT. ModernMesa delegates seeded
sampledcolumn, preserving sharedfloorrawdraw thenMesafloat.

Native visitorder Xouter/Zinner, contexts/builders/noise/results Z*16+X,
blockbuffer(X*16+Z)*height+Y unchanged. Completefootprint originbounds retained.
All256columns succeed before blocks/fullMT/results published; outputmayalias
blocks, othermetadata/outputs disjoint. No automatic biome/registry/provider
or surface-noise generation; inputs still explicit.

New256column mixed NONE/MESA fixture inbedrock_blending.c uses synthetic
nonstonecolumns to isolate floorwrites/draworder, nonsymmetric builderpattern
andforcedMesa finalcolumn. Independently draws rawfloor for eachcolumn and
onefloat onlyforMesa, checks allblocks, fullMT andresults. FinalMesa minYerror
after255columns proves wholetransaction rollback; aliasoutput matches. Existing
independentpainting/noise fixtures cover kernel details separately. Actual
painting with all5buildertypes inonechunk still needs broaderintegrationcase.

FreshGCCbuild/all26pass14.27s; optimizedZigbuild/all26pass4.35s. Sessions
terminal. No clientexecution/worldmutation/commits. NativeMesa audit169anchors
unchanged. Preserve alluncommitted/untrackedWIP. Fullgoalactive/incomplete.

NEXT broadenmixedchunk fixture toactualpainting/default/swamp/frozen/Mesa and
seededsampled alias/errorcases. Then vanillaMesa asset/material/color/dirt
binding (nativeenumname mappings) andlegacyMesa; remainingprovider/grid/
MTentry/seedwiring/features/population/structures/fullindependentgameparity
unchanged. ModernMesa integrationexistsbut isnot fullBedrocksupport.

## ACTIVE handoff: seeded Overworld floor-to-Mesa pipeline implemented, 2026-11-21

Added `applyBedrockSeededMesaSurfaceColumn118Model` and
`applyBedrockSeededSampledMesaSurfaceColumn118Model` in bedrock_noise.c/.h.
Private seededMesaColumn shares existing floorOnlyColumn (also used by NONE):
copy positioned MT -> rawdraw floor2+(word&3) -> floorprefix -> modernMesa.
No roofstage or additional RNG draws. Explicit helper accepts bandnoise and
relativepillarceiling; sampled helper accepts noise/worldXZ/minY/Bryceflag.
Public sampled entry rejects NULLnoise so privateNULLmeans explicit mode only.
Result existing BedrockSurfaceColumnRandomResult has floorDepth/thickness and
sandDraws0. Allerrors preserve blocks/fullMT/result through temporary storage;
output mayaliascolumn. Height1..32768 and actualfloordepthmustfit as other
Overworld driver wrappers. This does not resolve earlier terrain RNG position.

Independent bedrock_mesa_column_export.py now generates both original72 and
new72seeded full64-layer fixtures. Seeded reference placesbedrock2..5before
theonefloat andpainting; exactblocks/floordepth/thickness/next4MT words match.
Original fixture struct adds floorfield0 forunseeded tests, no behavior change.
Tests also NaNrollback after localfloorwork. Sampledseeded entry composes
previouslyvalidated pieces but direct composition/alias cases still to add.
New untracked tests/bedrock_seeded_mesa_column_fixtures.h must be preserved.

Fresh GCCbuild/all26 pass14.27s; optimized Zigbuild/all26 pass4.32s. Both
sessions terminal. Prior nativeMesa audit169anchors remains baseline. No
clientexecution/worldmutation/commits; preserve all uncommitted/untrackedWIP.

NEXT test seeded sampled composition andaliasing, then integrate modernMesa
into mixedOverworldchunkdispatch. Existing private surfaceChunk handles
NONE/default/swamp/frozen/End branches with explicitmetadata; keep existing
APIs compatible and transaction/layout/visitorder exact. Need explicit
percolumnMesa noise/bands/states/flags/minY metadata. VanillaMesa asset/color/
dirt binding, legacyMesa andremaining provider/grid/MTentry/seedwiring/features/
population/structures/fullgameparity remain incomplete. Fullgoalactive.

## ACTIVE handoff: Mesa painting edge contracts validated, 2026-11-21

Added hand-derived full-column cases in tests/bedrock_blending.c; production
kernel unchanged. Cases deliberately isolate previously untested behavior:

- All color bindings absent exceptcolor0; first upper exposure writeshardclay,
  nextlayer resolvescolor0, later missingcolor1 retains that newly selected
  clay variant instead of reverting tobaseclay. Validates currentstate fallback.
- Same column withlowerScanBound60 leaves allblocks below60 unchanged. With
  lowerbound0, exactly15originalstonelayers areprocessed beforelimit.
- Nondefault-air token withmaterialKind0 atY63 getsfilledasstone belowexplicit
  pillarceiling63; that newlayer doesnotconsume15-layerquota, so15original
  stonelayers62..48 stillpaint. This distinguishes materialidentity fromexactair
  type/default state tests and checks counter exclusion.

FreshGCCbuild/all26pass9.26s; freshoptimizedZigbuild/all26pass5.53s.
Allsessions terminal; no nativeclient/world execution orcommits. Existing
independent72column/64sampledcomposition/120noise fixtures retained.
Latest nativeMesa audit169anchors remains applicable. Preserve allWIP.

NEXT compose modernMesa with nativeOverworldfloor driver beforecolumnpass,
then mixedOverworldchunk dispatch. Read existing seeded default/swamp/frozen
driver APIs and sharedprivate surfaceChunk before choosing API/refactor; do
not accidentally reuse Nether roofstage or addnativeEndfloor. Validate exact
sharedMT rawfloor draw followedbyMesafloat, aliasing/wholetransaction andmixed
visitorder. RemainingvanillaMesa assets/colors/dirtbinding, legacyMesa,
provider/grid/MTentry/setupseed/features/population/structures/fullgameparity
unchanged. Fullgoalactiveandincomplete.

## ACTIVE handoff: sampled modern Mesa columns implemented, 2026-11-21

Added `applyBedrockSampledMesaSurfaceColumn118Model` in bedrock_noise.c/.h.
Accepts owned Mesa noise, worldintegerXZ, explicit bufferMinY and Bryce flag,
then existing context/states/bands/surfaceNoise/forest flag/positionedMT.
Samples normalized field0 at(X,0,Z). IfBryce, field1 atXZ andfield2 atXZ*.2;
only if bothscaled surfaceabs andpillar arepositive samplesfield3 atXZ*.75,
then callsverified pillar combiner. Preserves conditionalroof sampling.
Relativepillarceiling=floor(pillarHeight)-bufferMinY, including height0 when
Bryce isfalse (important whenbufferMinY=-64). WorldXZ +/-30000000,
bufferMinY int16. Delegatespainting toexplicitkernel, so blocks/RNG/thickness
remainatomic and outputmayaliasinput. No outerdriverbedrock orproviderwork.

Independent exporter bedrock_mesa_noise_export.py nowalsoemits32inputfixtures
(fourXZpairs xBryce0/1 xminY-64/0) withbandnoise bits andrelativepillarceiling.
Tests runbothforestsettings =64compositioncases, comparing sampledcolumn to
explicitcolumn fedindependentfixtures: allblocks, depth, fullMT. Bordererror
checksblocks/RNG/depthunchanged. Existing72independentpaintingfixtures remain.
This composition reliesonindependentnoise/pillar inputs andindependentkernel
fixtures; notindependentgame-worldterrainproof.

Fresh GCCbuild/all26 pass14.64s; freshoptimizedZigbuild/all26 pass. Both
sessions terminal; no nativeclientexecution/worldmutation/commits. Latest
nativeMesa audit169anchors remainsbaseline. Preserve alluncommitted/untracked
WIP, includingupdatedfixtures. Fullgoalactive/incomplete.

NEXT expand explicitkernel edgefixtures (missingcolorfallback, lowerbound,
material0nonair andidentityaliases). Then composeOverworlddriverfloor with
sampledMesa, integrateinmixedOverworldchunkdispatch, andbindvanillaMesa
assets/colors/grass/dirtvariant. LegacyMesa, provider/grid/MTentry/seedwiring,
features/population/structures/fullindependentgameparity remainopen.

## ACTIVE handoff: explicit modern Mesa painting implemented, 2026-11-21

Added `BedrockMesaSurfaceStates118` and
`applyBedrockMesaSurfaceColumn118Model` in bedrock_noise.c/.h. Explicit states:
air, stone, bedrock, clay, hardClay, grass, resolved dirtVariant1, plus16
property-preserving clay color tokens. Color UINT32_MAX means native absent/
failed property lookup: retain CURRENT clay token (which may have changed in
earlier layers), not always original clay. Other state tokens must be valid.
Uses context facts/materials(top,mid,foundation), seaLevel/lowerScanBound;
full buffer height, explicit buffer-relative pillar ceiling and hasForest.
Normalized field0 bandNoise passed explicitly. No provider/driver floor work.

Kernel reproduces previously audited branches: one MTfloat, thickness
trunc(rand*.25+(surface/3+3)), cosf(surface/3*pi)>0, initial above-gap abort,
exact default-air skip check, type bedrock stop, material0 pillar fill before
first non-air, stone-only painting, air-type remaining reset,15 processed-stone
limit excluding pillar fills, persistent filler/currentclay/topmarker, forest
grass/dirt and band/uncolored branches. Uses caller facts' air/stone/bedrock
type IDs (caller must supply actual identity bindings). Native property enum
strings still unresolved; explicit variants avoid inventing name maps.
All input validation precedes publication; local MT/tempblocks ensure atomic
outputs. Output may alias column. RNG/results/metadata must be disjoint.
Returns computed thickness even when above-gap initial scan aborts painting,
and consumes its one float in that case as native does.

New independent NumPy bedrock_mesa_column_export.py / generated
bedrock_mesa_column_fixtures.h:72 full64-layer fixtures across3seeds,
3surfaceNoise values(-12/0/6), forest0/1, pillarceilings-1/55, sea8/40.
Controlled column contains topair, buried airgaps, nonstone and bottom bedrock.
Exact blocks, thickness, next4MT words, alias output checked. Also NaN full
rollback and above-gap abort preserving blocks but advancingexactly1float.
Fixture uses all16 color tokens; missingcolorfallback/nonzero lowerbound and
additional property-equivalent types need expanded coverage next.

Fresh GCC build/all26 pass9.23s; optimized Zig build/all26 pass4.23s.
Both latest suites include final rollback/abort cases; no live processes.
Prior native audit169anchors remains baseline (no audit edits this step).
No client execution/world mutation/commits. Preserve new untracked exporter/
fixture and all WIP. Full support remains incomplete and goal active.

NEXT broaden kernel cases for missingcolorfallback, lowerbounds, material0
non-air, and aliases of exact default/type identities. Add sampled wrapper
connecting field0 atworldXZ, field1/2/3 pillar coordinate transforms and flags,
native pillar ceiling conversion fromdimension/buffer coordinates. Add seeded
floor driver and mixedOverworld integration. Then vanilla Mesa asset/material/
color binding, legacyMesa and remaining provider/grid/MTentry/seedwiring/
features/population/structures/fullindependentgameparity.

## ACTIVE handoff: Mesa color/dirt properties and cosf confirmed, 2026-11-21

Resolved remaining native property identities. Color resolver1edb630 uses
global53ffbe8 initialized to propertyID59 by ctor2eaedf0 at2eaedfd.
Static initializer7c9e90 builds name `color` from literal42d005c and passes
valuecount16 (7c9edb), calls2eaedf0 at7c9ee6. Dirt resolver28487f0 uses
53ffdc8 initializedID66 by2eae0d0 at2eae0dd. Initializer7ca310 constructs
`dirt_type` from43b56a0, passescount2 at7ca35c, callsctor7ca367.
Thus IDs are59/color and66/dirt_type; exact enum name-to-number mapping
(especially dirtvariant1/coarse and all16colors) still needs proof before
automatic namedproperty registry binding. Explicit resolved token mapping can
already support painting without guessing strings. Basalt etc default facts
from earlier handoffs unchanged.

Paint math callbfdc2a at3223c92 is trampoline jmpIAT408e3c8. Parsed PE import
descriptor table (OriginalFirstThunk/FirstThunk, walking until null) confirms
that IATentry names `cosf`; no gamecode executed. Roundf import proven earlier.
Do not cite the earlier scratch script's broad-range import candidates as
proof; exact thunk index within actual descriptor bounds was used.

Native Mesa audit expanded169anchors/9vtables, propertystrings andcounts plus
priornames/constants passes. No C changes this step; latest GCC26/26(14.01s)
andZig26/26(4.46s) remain latest implementation checks. Allprocessesterminal.
ScratchTEMP cubiomes-mesa-property-init.asm=2eaedf0; dirtctor2eae0d0 and
initializers7c9e90/7ca310 reproduciblevia nativeprobe. A 32bit MOV/RIP scan was
required forproperty constructors (LEA-only probe givesnoresults).

NEXT implement modern explicitpainting kernel3223bf0 with caller-provided
claycolors[16], claydefault, hardclay, grass, resolveddirtvariant1, default
stone/air/bedrockidentity andpackedtop/mid/foundation. Preserve verified
thicknessaddorder, cosf sign, initialabovegap scan, pillarfill, 15layercounter,
remaining/persistentfiller andbranchfallbacks. Independent NumPy columnfixtures
must exercise forest/bryce flags, sea/transitions/negative depths andalias/
rollback. Then sampled/seeded andmixedOverworld integration, native enumname
binding, legacyMesa andallremainingfullscope. Goalactive/incomplete; preserve
alluncommitted/untrackedWIP. No clientexecution/worldmutation.

## ACTIVE handoff: Mesa attribute slots/high-surface globals resolved, 2026-11-21

Decoded Mesa schema32232f0 (scratchTEMP cubiomes-mesa-attributes-schema.asm).
clay_material literal43d5878: factory32548e0 called3223342 installs
vtable522cce8 (+10 callback2fc8db0). That existing material-record setter
writes component+0 (resolved state+60). hard_clay_material literal43d5440:
factory3254990 called32233d8 installs522cc88 (+10 callback2fc8d40), writes
component+70 (resolvedstate+d0). Thus firstMesa material isclay, secondhardclay.
bryce_pillars43d5458: factory3254a40 called3223468 ->vtable522ccb8,
+10 callback3263540 ->writesbyte+e0 at3263576.
has_forest43d5468: factory3254af0 called32234ff ->vtable522cbe0,
+10 callback32634d0 ->writesbyte+e1 at3263506.
Outercolumn loads flags+e0/+e1 to paint'sattrs+10/+11 respectively.

Resolved high-surface global identities from native default-state setup:
53d10b0=grass default fromhandle53fd970, load2c6cf75, state+2b8 load2c6cf91,
store2c6cf98. 53d1370=dirt default from53fd978 load2c6cf9f,
state+2b8 load2c6cfbb, store2c6cfc2. Hence high forest Mesa branch usesgrass
when cos<=0, dirt variant1 when cos>0. Dirtvariant helper28487f0 uses property
global53ffdc8; still trace its name before asserting coarse_dirt in registry.
Colorvariant helper1edb630 usesdifferent propertyglobal53ffbe8.

Raw RIP MOV-store xref scan found relevant default-state initializer2c6cf..
(fullcontainingfunction savedTEMP/cubiomes-block-default-states.asm).
Earlier LEA-only probe misses these loads/stores; no xrefabsence conclusion.
Scratch cubiomes-mesa-global-state-init.asm=2838180 usesglobals but doesnot
initialize them; use2c6cf.. evidence above. All static/read-only.

Expanded Mesa audit passes162instruction anchors/9vtable slots, fourattribute
strings plus priornoise names/constants. No C changes this step; latest
GCC26/26 (14.01s)/Zig26/26 (4.46s) remain implementation verification.
No client/world execution or commits; preserve all uncommitted/untrackedWIP.

NEXT confirm colorproperty53ffbe8/dirtproperty53ffdc8 and cosfunctionbfdc2a;
implement modern explicitpainting kernel with explicitcolor-state bindings,
packed surfaceparameters, flags, pillar ceiling, bandnoise and exact counters.
Then sampled/seeded wrappers and mixedOverworld. LegacyMesa and remaining
provider/grid/MTentry/seedwiring/features/fullparity scope remainincomplete.
Fullgoalactive. Do not mistake audited branchinventory forcompleted painting.

## ACTIVE handoff: modern Mesa painting branch inventory audited, 2026-11-21

Static decode of3223bf0 advanced; no C algorithm changes this step. Expanded
native Mesa audit146anchors/5vtables passes. Previous fresh GCC/Zig26/26
remain latest implementation validation. Do not claim full Mesa paint yet.

Outer3223860 Mesa attrs+e0 is pillar flag; +e1 secondary flag copied alongside
at322397d..98. If +e0 false,322399e skips all pillar sampling/height arithmetic
and passes0. Paint args include surfaceparameters packed by2fa6340 (top,mid,
seaFloor,foundation,sea), Mesa states pair atstack+e8, attr flags at+10/+11
relative to that pair. Packedstates pair from component firstmaterial+60 and
secondmaterial+d0. Need map attribute field names from assets/schema.

Paint starts one shared MTfloat at3223c65. Thickness uses native ordering:
t=surfaceNoise*float(1/3); trunc(rand*.25 + (t+3)). Unlike ordinary helper
which adds random before3, preserve this operation order. It computes cosf
of t*pi at3223c92 and records >0. Import/function identity for that cosine
call still needs confirmation (bfdc2a). Pillar ceiling passedfloat atstack+f8
is floored then adjusted by buffer minY (3223c97..ce1).

Initial top-down scan frombufferheight-1 toward lower bound: read material
flag+8; if set abort wholepass3223d30. Otherwise skip exactdefaultair until
firstnonair (3223d36..40). Main scan stops exactbedrock TYPE via53fd998 at
3223d77..86. materialKind0 at/below pillarceiling gets defaultstone53cfdc0
only until firstnon-air material has been seen (r13b). Pillar fills set
temporaryflag stack+22; they do NOT count toward15-layer counter. Non-air
material sets seen flag permanently. Once counter>=15, skip painting; airfill
checks still precede that limit. Exactair TYPE resets remaining=-1; onlystone
TYPE53fd928 is surface-painted. Non-stone preserves remaining.

Newstone exposure: clear top-marker stack+20; thickness<=0 chooses packed
foundation as persistent filler, else atsea-4..sea+1 chooses packedmid.
remaining=thickness+max(0,Y-sea). AtY>=sea-1, secondaryflag +11 and
Y>sea+33+2*thickness selects alternate high-surface state: cospositive goes
through statevariant resolver28487f0 with variant1 ofglobal53d1370;
cosnegative usesglobal53d10b0. Thoseglobals NOT identified byname yet.
Otherwise Y>sea+10+thickness enters band selection between sea+1 andsea+192;
cospositive or uncolored16 uses secondMesa material; outside range usescolor1.
Lower surface nearsea writes packedtop and sets top-marker. Belowsea-1,
persistentfiller==firstMesa material changescolor1; otherwise writesfiller.
Continuation remaining>0 decrements; top-marker choosescolor1, otherwise uses
bandlookup (uncolored16 =>secondMesa material). Only processedstone after
this branch increments15-layer counter, except pillarfilledstones. Need finish
all state/fallback/counter details before implementation.

Color resolver1edb630 finds propertykeyglobal53ffbe8 in blocktype+248 map,
checks uint8value againstdescriptor+34, replaces descriptor mask in existing
variantword r9w, retrieves state from type+2a0 vector if indexvalid. Color
property NAME/ID and globals still need proof. If property missing, retain
originalfirstMesa material; failedresolve also falls back tooriginalmaterial.
This supports explicit percolor token mapping, preservingotherproperties;
do not assume stained_hardened_clay color IDs without schema evidence.

NEXT trace Mesa attribute schema names/materialpair andglobal53d1370/53d10b0,
property53ffbe8, cosfimport; then implement fullmodern explicitcolumn with
independent fixtures for flags/pillars/scanbounds/counters/materialfallbacks.
LegacyMesa and full remaining scope unchanged. Goalactive/incomplete; preserve
all WIP, staticnativeinspectiononly, no clientexecution/worldmutation.

## ACTIVE handoff: modern Mesa pillar arithmetic implemented, 2026-11-21

Added `combineBedrockMesaPillar118Model` (bedrock_noise.c/.h) implementing
outercolumn3223860 arithmetic from normalized field1(surface),2(pillar),3(roof).
v=min(abs(surface*8.25),pillar*15); if v<=0 returns0. Otherwise returns
min(ceil(abs(roof*1.5)*50)+24, (v*v)*2.5)+64, with native float boundaries.
Inputs finite abs<=32768; atomic error output; no RNG or block writes.
Caller still applies biome flags and sampling coordinate transforms.

Extended independent bedrock_mesa_noise_export.py with80scalar fixtures:
surface[-1,0,.125,1], pillar[-1,0,.001,.5,2], roof[-.125,0,.125,1].
Exactfloatbits and NaN rollback tested, including zero/nonpositive and capped
versus quadratic branches. Previous120noise and45band lookup fixtures retained.
Fresh GCC26/26 pass14.01s; optimized Zig26/26 pass4.46s. Native Mesa audit
expanded110anchors/5vtables plus7pillar constants, passing. All terminal.

Native outer sampling: pillar field2 at worldXZ*.2 (3223a0d/19), second
group additionally*1.0181268453598022, sums*normalization then*15.
Surface field1 at unscaled worldXZ, secondgroup*same1.018..., sums*norm,*8.25,
abs then min with signed pillar (3223aba/bd). Ifpositive, roof field3 sampled
worldXZ*.75 at3223ad1/ae1 then doublePerlin3053f60 at3223af5. Multiply1.5,
abs,*50, ceil via trunc/floatcompare+1 at3223b20..2e; min withv²*2.5,+24/+64.
Need verify whether outer samples these even when biome pillarflagfalse before
building sampledcolumn API (no hidden sharedRNG consumption in pure noise).

Paint3223bf0 begins with one shared MTfloat draw (3223c65), thickness
trunc(surfaceNoise/3+3+rand*.25) with particularaddorder; computes cos(surface/3*pi)
at3223c92 and signflag. Scans top downward and initially stops/aborts atmaterial
above-gap flag via material+8 at3223d2c; exact scan bounds/component flags and
all transitions still pending. Do not substitute default Overworld kernel.
Scratch modern paint/outer files from earlier handoffs still available.

NEXT finish modern paint3223bf0 branches/material-color resolver1edb630,
decode Mesa attrs and state binding, implement full explicit then sampledcolumn
and mixedOverworld. Legacy Mesa, provider/grid/MTentry/seedwiring/features/
population/structures/fullgameparity still open. Goalactive/incomplete.
No clientexecution/worldmutation; preserve all uncommitted/untrackedWIP.

## ACTIVE handoff: modern Mesa named noise initialized/sampled, 2026-11-21

Added `BedrockMesaNoise118` (four value-owned fields, up to8 PerlinNoise
records each), `initBedrockMesaNoise118Model` and raw normalized sampler
`sampleBedrockMesaNoise118Model` in bedrock_noise.c/.h. Field order0..3:
clay_bands_offset, badlands_surface, badlands_pillar, badlands_pillar_roof.
Native configurations and paired forks from previous handoff reused through
private initCaveOctaveField. Incoming uint32 seed explicitly sign-extends to64
before xSetSeed; root's firsttwo words form positional factory. Initializer
zeroes unused records and publishes only after complete initialization.

Extended shared initCaveOctaveField MD5 table from octave_-8..0 to..1:
octave_1 big-endian halves0398cb4009cd6fdb/01dc5b7dc977a2ec (independently
computed via Python hashlib). Existing cave fields still covered by fullsuite.
Mesa name digests likewise independently generated from exact native strings.
Uses same32198d0 named fork already implemented/proven for cave/ore noise,
rather than introducing a different hasher. This step did not separately
reconstruct the TLS hash-provider factory; that earlier open low-level trace
does not change that native call-site identity/reuse evidence.

Sampler builds DoublePerlinNoise views with counts1/3/4/1, normalization
float((1.0/6.0)/double(float(.1*(1+1/count)))) and calls existing verified
sampleBedrockDoublePerlinFloatModel. Coordinates are raw, without column-specific
transforms; caller supplies field index andXYZ. Invalid field/release/pointers
return INVALID_ARGUMENT with output unchanged; coordinate checks delegated to
existing sampler. This is noise support, not complete Mesa columns/terrain.

New tests/bedrock_mesa_noise_export.py and generated
bedrock_mesa_noise_fixtures.h independently calculate120NumPy samples:
5seeds0/1/42/80000000/ffffffff x4fields x6coordinates including negative,
world-border and >2^24float rounding. Tests compare exactfloatbits and invalid
field rollback. Exporter reuses independent cave initializer with Mesa config,
not C implementation. Reproduce python -B tests/bedrock_mesa_noise_export.py.

Fresh GCC build/all26 pass14.20s; optimized Zig build/all26 pass4.46s.
Sessions terminal; no client execution or world mutation, no commits. Preserve
new untracked exporter/header and all prior WIP. Latest native Mesa audit
101anchors/5vtables remains applicable; this step did not alter audit.

NEXT decode modern paint3223bf0 and outer3223860 coordinate/pillar transforms;
combine new noise sampler with band generation/lookup, resolve color material
binding, implement complete explicit then sampled/seeded Mesa column and mixed
Overworld integration. Legacy Mesa remains open, as do provider/grid/MTentry/
seedwiring/features/population/structures and independent fullgame parity.
Fullgoalactive/incomplete; do not equate passingmodel fixtures with completion.

## ACTIVE handoff: modern Mesa octave fork semantics confirmed, 2026-11-21

Traced30532f0's mode1 path used by all Mesa paired groups. It calls incoming
RNG virtual+50 at3053388 to create a positional fork, then selects active
amplitudes and derives octave_N strings from firstOctave+index (30533ad,
305340b, bec8e0 formatting, c40bf0 concatenation). Positional named method
loaded fromfork vtable+10 at3053407 and called305348a. This is the same
design as existing private initCaveOctaveField in bedrock_noise.c (~2140).

Named Mesa stream has vtable522d240 set3219a1b; slot+50 (522d290) =>3219b00.
3219b00 advances Xoroshiro twice inline, stores advanced state at3219b6b/6f,
returns positional object with outputwords stored+8/+10 at3219b93/ba1 and
vtable522d298 at3219b97. Thus first and second octave groups consume
successive pairs from the SAME named field stream, not independently reseeded
identical groups. Existing initCaveOctaveField already does two xNextLong per
half and named octave fork per active record, so reuse is justified for this
part. Still verify hash provider identity/name digest when integrating.

32198d0 named-field fork reverses each8-byte digest half and XORs with
positional seed halves+8/+10 at32199d4/3219a27. Hasher string feed virtual+10
3219971 and digest virtual+18 321997f; TLS hasher factory remains unresolved
in this trace. Earlier cave algorithms already use MD5 namedStream; inspect
their evidence before claiming the new path's provider identity.

Implementation caveat: initCaveOctaveField hash table only covers octave_-8
through octave_0. Mesa pillar first=-2,length4 reaches octave_1; EXTEND that
table with independently generated MD5 big-endian halves before reusing it,
otherwise out-of-bounds access. Other Mesa ranges fit current table. Incoming
setup seed is int32 sign-extended to64 before xSetSeed; not zero-extended.
Initializer root takes two xNextLong outputs as positional seed aspreviously
traced in3224270. Need preserve normalization and float sampling exact order.

Expanded native Mesa audit101anchors/5vtables passes. No C changes this step;
latest GCC26/26/Zig26/26 from prior checkpoint remain C validation. ScratchTEMP
cubiomes-modern-octave-init.asm=30532f0, existing name-fork file retained.
NEXT confirm digest provider, extend octave hashes, implement owned4-field
Mesa noise state using existing PerlinNoise/initCaveOctaveField and independent
state/sample fixtures. Then modern painting/materials/column integration;
legacy Mesa and full provider/MTseed/features/parity scope remain unfinished.
Goal active. Preserve uncommitted/untracked WIP; static native inspection only.

## ACTIVE handoff: all four modern Mesa noise configurations traced, 2026-11-21

Decoded3219be0 actual modern noise aggregate initialization. It invokes named
fork helper32198d0 for four strings and constructs two octave groups via
30532f0 per name, with identical firstOctave/amplitude arrays for both groups.

| Aggregate offset | Name after minecraft: | First octave | Amplitudes |
| --- | --- | --- | --- |
| 0 | clay_bands_offset | -8 | [1] |
| 38 | badlands_surface | -6 | [1,1,1] |
| 70 | badlands_pillar | -2 | [1,1,1,1] |
| a8 | badlands_pillar_roof | -8 | [1] |

Offsets are hexadecimal; each pair occupies38bytes, secondgroup+18 and
normalization+30. Name literals43d3e38/58/78 and43d4d20; fork calls3219c65,
3219e90,321a0bc,321a2ea. FirstOctave loads3219d21 (-8),3219f69 (-6),
321a18e (-2),321a3a2 (-8), repeated for second group at3219d48/3219f90/
321a1b5/321a3c6. Pillar amplitude vector440c790 is four float1 values.
First/last arrays onefloat1; surface constructs three float1 values3219f0a/11/18.
Native normalization scans nonzero amplitude indices and uses304fc50 plus
double constant4409360; exact arithmetic still needs integration/verification.

Fork helper32198d0 resolves hash provider through captured+40, feeds string
bytes and length via virtual+10 at3219971 and gets16-byte digest via+18 at
321997f. Then reverses bytes in each8-byte half and XORs with positional seed
halves (32199d4 shows first half). Looks like the already used named MD5
Xoroshiro fork; trace concrete provider and second half before claiming reuse.
Both octave groups receive the same fork stream pointer (not independently
reseeded per group); inspect30532f0 for consumption/fork semantics.

Expanded tests/bedrock_mesa_surface_audit.py passes86instruction anchors,
4vtables, all4names and pillar amplitude vector. No production changes this
step; previous fresh GCC26/26 (13.88s)/Zig26/26 (4.76s) remain latest C checks.
ScratchTEMP cubiomes-mesa-named-noise-init.asm=3219be0,
cubiomes-mesa-noise-name-fork.asm=32198d0 (PowerShell UTF16).

NEXT trace named digest provider/seed mix and30532f0 octave initialization,
reuse verified modern noise primitives where exact, add allfour Mesa noise
states/samples with independent NumPy fixtures. Then modern paint3223bf0,
material/color mapping, fullcolumn and mixed Overworld integration. Legacy
Mesa and remaining provider/grid/MTseed/features/parity unchanged. Fullgoal
active/incomplete. Preserve all WIP, no native client/world execution.

## ACTIVE handoff: modern Mesa band lookup implemented, 2026-11-21

Added `selectBedrockMesaBand118Model` for native3224980, using an explicitly
supplied normalized band-offset noise sample and existing192color table.
Computes roundf(noise*4), wraps Y+offset as int32, sign-extends to64, adds192
as unsigned64 and computes remainder192. Negative Y below -192 therefore uses
native unsigned arithmetic, not a conventional positive mathematical modulo.
Validates all colorIDs0..16, finite abs(noise)<=32768; error leavesoutput
unchanged. Does not sample noise, bind materials or consume RNG.

Independent NumPy exporter now emits45lookup fixtures (9Y values including
INT32_MIN/MAX and negative wrap boundaries x5noise values on positive/negative
half-integer rounding boundaries). Synthetic bands[i]=i%17; checks wrap/round
result plus NaN rollback. Existing6full-band/next-MT fixtures retained.
Fresh GCC26/26 pass13.88s; optimized Zig26/26 pass4.76s. Expanded native Mesa
audit63anchors/4vtables passes. All builds/tests terminal, no client execution.

Native lookup evidence: builder+c8 aggregate; sample second octave ataggregate
+18 with worldfloatXZ *floatconstant440915c=1.0181268453598022, Y0 (32249b4,
32249db); sample first octave at unscaled worldfloatXZ,Y0 (32249f0). Add,
multiply aggregate+30 normalization, multiply4 (4409838), roundf through
3ab5078 -> importIAT408e370. Import descriptor was independently parsed and
confirmed api-ms-win-crt-math-l1-1-0.dll!roundf. AddY3224a27, signextend
3224a29, unsignedadd192/mulmod3224a36..4c, tablebyte3224a4f.

Important noise investigation correction:32575e0 is an aggregate COPY/MOVE
constructor, not named-noise initialization. It copies four pairs ofoctave
objects via324b610 at offsets0/18,38/50,70/88,a8/c0 and normalizationfloats
+30/+68/+a0/+d8. Actual setup occurs in3219be0 called3224380 before copy.
Trace3219be0 for names/configurations before implementing noise initializer.
Modern outercolumn3223860 resolves surfaceparameters2fa6340, Mesa attrs3254ba0,
samples octave pairs and computes optional pillarheight, then delegatespaint
to3223bf0 at3223bb3. Paint calls bandlookup3224980 at3223f48 and322416a;
many material-color resolution calls1edb630 still need decoding.

ScratchTEMP: cubiomes-mesa-modern-column.asm=3223860,
cubiomes-mesa-modern-paint.asm=3223bf0,
cubiomes-mesa-noise-aggregate.asm=32575e0. UTF16 redirections.
NEXT decode actual named-noise setup3219be0 and modern paint3223bf0; integrate
band helper, material identities/colors, explicit-noise column kernel and then
sampled/seeded/mixed Overworld. Legacy Mesa still open. Full remaining scope
unchanged, goal active/incomplete. Preserve all uncommitted/untracked WIP.

## ACTIVE handoff: modern Mesa 192-band generation implemented, 2026-11-21

Added `generateBedrockMesaBands118Model` in bedrock_noise.c/.h, native helper
32246f0. Takes explicitly positioned caller MT; returns192 color bytes and
advanced MT atomically. Color16 means uncolored; this is a color table, not
registry state tokens. Does not claim legacy64-band behavior or initialize
the separate modern named noise aggregate. RNG/output must be disjoint.

Algorithm: fill192 bytes16; starting index0, advance bounded5+1, writeorange1
if inside table, then increment index once more each loop. Three later passes
write colors4,12,14; each pass count=raw%10+6, width=bounded3+[1,2,1],
start=bounded192, clip end192. Last pass count=raw%7+9, startingindex0:
writewhite0; optional previousgray8 only if index>1, nextgray8 only if
index+1<192; each optional neighbor consumes separate bool draw. Then advance
index by bounded16+4 even on final count iteration. Bool is MT raw bit27:
vtable501ce60+20=>ef79d0, test0x08000000 at ef79dd, seta ef79e2.
Do not use lowbit or signbit, or draw for skipped neighbor conditions.

New independent NumPy exporter bedrock_mesa_bands_export.py produces six full
192-byte tables plus next4MT words for seeds0/1/42/2345/80000000/ffffffff.
Generated bedrock_mesa_bands_fixtures.h included by blending test; verifies
every byte, subsequent MT output and unsupported-release rollback. Native
Mesa audit expanded to50instruction anchors/4vtables, passing. ScratchTEMP
cubiomes-mesa-bands.asm is full32246f0 static disassembly (UTF16).

Fresh GCC build/all26 pass14.59s; optimized Zig build/all26 pass4.30s.
All build/test sessions terminal. No client/world execution or commits.
Preserve new untracked exporter/fixtures and all prior WIP.

NEXT decode modern noise aggregate32575e0, modern column3223860 and band
lookup with vertical/noise offset, then expose complete Mesa column model.
Legacy3469af0/346a4b0 still open. Trace material/color property binding and
Mesa attributes before integrating mixed Overworld dispatch. Remaining
provider/noise-grid/shared MT entry/setup seed/features/population/structures/
independent full game parity unchanged; full goal active and incomplete.

## ACTIVE handoff: Mesa gate and distinct setup streams traced, 2026-11-21

Static inspection confirms gate321e0f0 selects factory32530d0 when version
predicate is true (321e17f/18b), otherwise3253210 (321e19a). This matches the
existing modern-version resolver. Modern vtable522cd48 has setup32244f0,
column3223860; legacy522cc70 has setup346a4b0,column3469af0.
Global version flags and stored threshold initialization remain covered by the
earlier builder/version research; do not replace them with a biome-name guess.

Modern setup32244f0 forwards incoming r8d seed to3224270 at3224510.
3224270 sign-extends that int32 to64 at322429e, performs existing Xoroshiro
seed mixing (xor6a09e667f3bcc909, golden-ratio addition, splitmix constants),
constructs positional factory3219be0 at3224380 and noise aggregate32575e0
at32243af, stored builder+c8 via32243bb/cf. Do not substitute the legacy MT
octave setup for this aggregate; its exact named noises still need decoding.
Separately constructs MT from original low32seed via c3f1e0 at32244a8 and
calls32246f0 at32244b5 (band/setup helper, inspect next).

Legacy setup346a4b0 retains incoming uint32 seed in r15d, seeds MT via
c3f1e0 at346a562, builds octave object with count4 (346a59c) using3050390
at346a5bb. A second octave setup occurs346a65b using same initial stream;
exact count/order must be read from surrounding instructions. It then seeds a
separate MT from original seed at346a6fc before another3050390 at346a752.
Do not infer all three use a single stream. Component lookup3261700,
surface setup309cdb0 and Mesa attributes lookup3254ba0 follow at346a7b1/b9/d0.
Both setup routines also resolve component material references/flags; not yet
implemented as Mesa public models.

New tests/bedrock_mesa_surface_audit.py verifies27instruction anchors and4
vtable slots against SHA256-pinned client, passing. No C changes this step;
previous fresh GCC26/26 and Zig26/26 remain latest implementation validation.
Scratch TEMP: cubiomes-mesa-0x321e100.asm (actual unwind start321e0f0),
cubiomes-mesa-0x32244f0.asm, cubiomes-mesa-0x346a4b0.asm,
cubiomes-mesa-modern-noise-init.asm=3224270. PowerShell redirects UTF16.

NEXT decode band helper32246f0 and modern noise aggregate32575e0, then modern
column3223860, followed by legacy setup/column. Implement actual band/noise
and column algorithms with independent fixtures, integrate Mesa in mixed
Overworld dispatch. Remaining provider/grid/shared MT entry/setup seed,
features/population/structures and full game parity unchanged. Goal active and
incomplete. All WIP uncommitted/untracked, preserve it. Static inspection only;
no native client execution or world mutation, no live build/test processes.

## ACTIVE handoff: named-registry Nether integration; Mesa entry points, 2026-11-21

The independent mixed Nether painting test now obtains all facts through
`bindBedrockSurfaceRegistryModel`, using a shuffled dense 15-state named
registry. Added required air/water/stone/bedrock and the existing seven-global
dependencies (ice, sandstone, red sandstone, sand). Tokens 0..10 still match
the independent NumPy oracle; additional tokens11..14 are registry dependencies.
Both capped component binders use that same full registry. Removed synthetic
material/type assignments. Independent block/result hash, next MT words and
in-place output still match. Fresh GCC26/26 pass9.26s and optimized Zig26/26
pass5.28s, both fresh builds terminal. No production changes this step.

Started remaining Mesa native inspection. Factory32530d0 (branch321e18b)
loads/stores vtable522cd48 at325313b/42. Its destructor3263020,
setup32244f0, column3223860. Factory3253210 (branch321e19a)
loads/stores vtable522cc70 at3253273/7a. Its destructor3263080,
setup346a4b0, column3469af0. Both register predicate325f1f0. First factory
zeros a larger state object and owns field+c8; second zeros through+58.
Version resolver already exists, but recheck which branch corresponds to
modern vs legacy using actual321e100 gate before naming these implementations.
Addresses confirmed by static decoded functions and vtable pointer reads.

NEXT: inspect321e100 gate, then Mesa setup32244f0/346a4b0 and column3223860/
3469af0. Trace terracotta bands, seed/noise setup, mesa attributes and MT use,
implement both variants with independent fixtures and mixed Overworld support.
Preserve full scope: provider/surface-noise grid/shared MT entry/setup seed,
features/population/structures and independent full game parity remain open.
Goal active/incomplete. No client/world execution; preserve all uncommitted and
untracked WIP. Existing capped/Nether evidence and fixtures retained below.

## ACTIVE handoff: capped block registry facts implemented, 2026-11-21

`getBedrockSurfaceTypeFactsModel` now recognizes basalt (type handle 53fe878,
material kind 3), blackstone (53fe9c8, kind 3) and soul_soil (53fe888, kind 15).
Default `{}` symbolic references use variant 0 and above-gap flag 0 under the
existing surface-facts contract. Arbitrary properties remain unsupported; this
does not reconstruct full basalt pillar-axis state serialization.

Native name/registration/material evidence, now in surface_facts_audit.py:

| Name | Literal | Hashed key | Registration | Wrapper | Handle assignment |
| --- | --- | --- | --- | --- | --- |
| basalt | 42c5eb0 | 4e22e60 | 2ca1753 | 2cfd6f0 | 2ca18d3 |
| blackstone | 42c6250 | 4e233d0 | 2ca5398 | 2cc7e00 | 2ca54e0 |
| soul_soil | 42cb180 | 4e2bc20 | 2ca1ac2 | 2cc7e00 | 2ca1bd1 |

Hash initialization load/store: basalt6fc3b6/6fc405,
blackstone6fd096/6fd0e5, soul_soil7112e6/711335. Registration calls material
getter2c57370 with ecx3 at2ca1726/2ca536b, ecx15 at2ca1a95; passes result r8
to wrapper. Wrapper captures r8 in r14 at2cfd722/2cc7e32 and forwards as r9
to base constructor2d519a0 at2cfd7e0/ed and2cc7ef0/fd. Thus material kinds
are traced from registration, not inferred from names. Global assignments call
f1ac70 after loading each handle. Full static registration disassembly saved
TEMP/cubiomes-block-registration.asm (UTF16).

Dense-registry test extended from30 to33 states; checks all three new facts,
preservation of seven global bindings/floor, unsupported property rollback.
Fresh GCC build/all26 pass14.21s; optimized Zig build/all26 pass4.32s.
Expanded native surface-facts audit passes, including final wrapper capture
checks. No game/client execution/world mutation; all builds/tests terminal.
All WIP is uncommitted, many essential files untracked; preserve everything.

NEXT: replace synthetic facts in controlled mixed painting integration with a
complete dense named registry, and add convenient assembly of vanilla Nether
builder descriptors from resolved biome names if warranted. Then move to
remaining Mesa builders, provider/noise-grid/shared MT entry, setup seed wiring,
features/population/structures and independent full game parity. Goal active;
complete Bedrock support remains unproven and incomplete.

## ACTIVE handoff: independent mixed Nether painting validation, 2026-11-21

Added `tests/bedrock_mixed_nether_export.py` and generated
`tests/bedrock_mixed_nether_fixtures.h`. The NumPy oracle computes a complete
controlled 256-column chunk mixing ordinary Nether, basalt deltas, and soulsand
valley. Uses MT seed 123, builder noise seed 42, origin (-32,16), height 20,
non-symmetric builder pattern `(x+2*z)%3`, alternating sea levels 4/8 and
surface noise -9/0/6. Tokens are air0, water1, lava2, stone3, netherrack4,
gravel5, soul_sand6, soul_soil7, basalt8, blackstone9, bedrock10.

The oracle independently computes floor/roof writes, legacy material noise,
candidate selection, patch sign, both painting algorithms and shared MT order.
Fixture hashes every block followed by all four result fields in metadata
order, and records the next four raw MT words. It uses existing independent
NumPy noise primitives, not production C. Reproduce with
`python -B tests/bedrock_mixed_nether_export.py`.

New test in `tests/bedrock_blending.c` performs vanilla parameter lookup ->
token binding -> owned noise initialization -> borrowed views -> mixed chunk
dispatch. Checks absent basalt patch versus present soulsand patch, complete
independent hash and following RNG words, then in-place block output. Registry
facts here are controlled: native air/netherrack type identities plus synthetic
solid states. This validates composition, not native terrain or complete block
registry reconstruction. Previous atomic rollback and seed-wrap tests remain.

Fresh GCC build and all 26 tests passed (9.20 s); fresh optimized Zig build
and all 26 passed (5.67 s). Both processes terminal. No production changes in
this step, no game execution or world mutation. All WIP remains uncommitted;
preserve the new untracked exporter/fixture and all previous files.

NEXT: resolve exact native default state properties/material facts for basalt,
blackstone and soul_soil, allowing the dense symbolic registry binder to feed
these vanilla capped builders. Then advance remaining Mesa/provider surface
integration, native surface-noise grid and post-terrain shared MT position,
setup seed provenance, features/population/structures and independent game
parity. Full goal remains active and incomplete. Existing passing fixtures do
not prove end-to-end Bedrock world generation.

## ACTIVE handoff: owned capped candidate noise setup implemented, 2026-11-21

Added BedrockBoundCappedSurface in bedrock_noise.h: ownsbindings, floor[2],
ceiling[2] andpatchnoise valueswith NO selfpointers. initBedrockBoundCappedSurfaceModel
validatesbindings/counts/requiredtokens, initializesfreshindependentlegacyMT
perfloor thenceiling candidate usinguint32seed++ (wrapdefined), patchusing
originalseed, publishesonlyonsuccess. Unusednoiserecordszeroed; nativeglobal
componentlazycacheownership isnotmodeled. Itacceptsresolvedbindings, so existing
vanilla getter->binder->initializer composeswithoutassumingworldseedprovenance.

viewBedrockBoundCappedSurfaceModel buildsborrowedCandidate arrays suppliedby
caller, MaterialSet withpointersintothosearrays/ownednoise, andstatescopy from
caller'sexactdefaultair/water/lava/stonetokens. Floor/ceilingplaceholderUINT32_MAX
getsselectedby sampledcolumn; scalarreplacements frombindings. PatchpointerNULL
whenpatchMaterialabsent. Outputbuffersmustbedisjoint; ownerandcandidatearrays
mustoutliveviewuse. Copyownedvaluefreely; recreateviewsaftercopy/move. All
argumenterrorsbeforeoutputwrites. No selfreferential pointer fixup hidden.

IndependentNumPy bedrock_capped_noise_export.py nowemits8combinedhashfixtures
forseed0/42/fffffffe/ffffffff withfloor2, ceiling1or2 andpatchoriginalseed.
Hashcoversallactiveoffsetbits/permutationbytesinorder, catchesfreshMTvsone
stream, ceilingseedoffsetandwrap/patchseedmistakes. tests/bedrock_blending.c
verifiesall8, copiedownerviewpointers/tokens/scalars andinvalidcountrollback.
Existing42pointfixtures/selector/columncasesremain. FreshGCC26/26pass14.53s;
optimizedZig26/26pass4.55s, bothfreshbuildscompleted. No liveprocesses.
No clientexecution/worldmutation/commits. Fullgoalactive/incomplete; preserve
alluncommitted/untrackedfiles.

NEXT: real transitionpainting composition throughmixedNetherchunk usingvanilla
lookup/bind/ownednoise/view (existingmixedchunkfixtureisolatesdriverwithsolid
syntheticcolumns). Includeoptionalbeachabsentview anderrorrollbackcoverage.
Resolvebasalt/blackstone/soul_soil exactdefaultfacts/propertiesforregistrybinder
whenneeded; opaque materialbinderdoesnotinventblockfacts. ThenremainingMesa,
provider/surfacenoisegrid, MTentry/setupseed, features/population/structures and
independentfullgameparity. Previousnativeaudit132anchorsandassetorderproofvalid.

## ACTIVE handoff: vanilla capped parameter/token binding implemented, 2026-11-21

Added BedrockCappedSurfaceParameters (vanilla bound2entries/list) and
BedrockCappedSurfaceBindings in bedrock_noise.h; getter and binder in.c.
getBedrockCappedSurfaceParametersModel accepts optionalminecraft: prefix,
returns factual installed basalt_deltas/soulsand_valley components with confirmed
native listorder. Otherbiomes UNSUPPORTED, invalidargs INVALID_ARGUMENT;
allerrors leaveoutput unchanged. General cappedcolumn APIsstillunboundedlists.

bindBedrockCappedSurfaceMaterialsModel resolves exact canonicalname/statesJson
againstcaller BedrockSurfaceNamedState registry. Preserves candidate order,
unusedcandidate slots UINT32_MAX, optionalabsentsea/foundation/beach ->UINT32_MAX.
Scalarbindings mapwaterReplacement/stoneReplacement/patchMaterial asnative.
Missingentry UNSUPPORTED, conflictingidentitytokens/malformedreferences/count>2
INVALID_ARGUMENT. Localresult publishedonlyonsuccess. This bindsopaquetokens,
not blockfacts or noise; no registrydiscovery/defaultpropertyexpansion inferred.

Exporter tests/bedrock_capped_assets_export.py now supports--table; generates
new tables/bedrock_capped_surface_parameters_1_18_30.h fromsamehash-backed
assetfacts. Capacityguardprevents silentlytruncatingnewassets. --check verifies
both tableandmanifest againstinstalledassets. Manifestorder descriptionstill
saysruntimeauditedseparately; nativeproofinprevioushandoff satisfiesit.

Tests inbedrock_blending.c checkbothbiomes, nontrivialcallerIDs, floor/ceiling
order, scalarbindings/optionalbeach absence, missinggravel, ambiguoussoul_sand,
capacityerror, getterunsupportedrollback. FreshGCCbuild/all26pass14.52s;
freshoptimizedZigbuild/all26pass4.66s; exporter--checkpasses. Builds/tests
terminal. No clientexecution/worldmutation; no commits. Preserveuntrackedtable
andallpreviousWIP. Fullgoalactive/incomplete.

NEXT: composebindings withindependentfreshlegacy noise states seed++ acrossfloor
thenceiling, patchoriginalseed; preferownedvaluestoragewithoutselfpointers so
copiesremainvalid. Exposeview/referencesasneeded. Addindependentseedassignment
fixtures andactualtransitionpaintingwithvanillabindings throughmixedNetherchunk.
Resolveexactdefaultblockstateproperties/factsforbasalt,blackstone,soul_soil as
needed (opaque tokenbinderdoesnotinventthem). RemainingMesa/provider/noisegrid/
MTentry/setupseed/features/population/structures/fullparityscopeunchanged.

## ACTIVE handoff: native capped array order CONFIRMED, 2026-11-21

Resolved the remaining array-order question. Expanded pinned capped native audit
passes132instruction anchors/10vtables/5schema names. No C changes this step;
latest GCC/Zig26/26 remain applicable to unchanged implementation.

Complete array wrapper linkage: capped schema2faaea0 calls2fbdb20 forfloor
andceiling property (2faaf93/2fab135);2fbdb60 calls2fc5c40;
2fc5cd0 calls2fd19c0, which installs array schema vtable51d29c0 at2fd1a06.
That vtable+30 is10211e0, the actual array JSON reader. Genericinterface
51d2e38 resolveswrappedarray via+48 just asprevious materiale lement wrapper.
Array reader initializesebx0 at1021236/39, obtainsJSONsize via c5e620 at
1021243, looksup element by numeric ebx index inJSON's indexed tree, passes
index asr8d toschema selector10253a0 at10212a7/b0, gets selectedelement
virtual+18 at10212c1, passesindex instackarg1021330, calls at102133f,
then increments ebx102137c and repeats whileindex<size via1021385/8a/8c.
No reorder between reading elements and callbacks. Earlier proven element
wrappers callmaterialdecoder then appendfloor+0/ceiling+18 vectors. Therefore
installed asset array order is native candidate vector order, absentlater
registry overrides. Candidate init2faabc0 visitsfloor thenceiling vectors
seed++ perentry. This now justifies assigning seeds in saved asset listorder.

Correction: vtable51d2988+38=1040260 is a deleting destructor, NOT parser;
raw inspected function destroys capturedcallback at+1e0. Arrayvtable startsat
51d29c0 with same destructor then genericmethods; +30=10211e0 (not scalar
2fb6900). Do not conflate adjacent vtables in futuredisassembly.
ScratchTEMP cubiomes-generic-schema-read.asm=10211e0,
cubiomes-array-element-dispatch.asm=10253a0;
cubiomes-schema-visitor.asm=1020ad0 is schema description generation,
cubiomes-generic-json-parser.asm=1040260 is destructor (misnamed).

NEXT implement vanilla capped parameter lookup/state/material binding from
verified twoasset listorders. Constructindependentfresh noise seed++ across
floor thenceiling; patchnoise originalseed. Handleoptionalbeach absence, exact
registry state properties/defaults andtransactionality. Add independent
candidate-seed fixtures and real painting throughmixedNetherchunk. Asset
extraction/--check alreadyavailable. Fullsupport remainsincomplete; goalactive.
AllWIP preserved/uncommitted/untracked; static inspectiononly, no client/world
execution. Remaining Mesa/provider/MTseed/terrain/features/parity scopeunchanged.

## ACTIVE handoff: distinguish capped element decoder from array traversal, 2026-11-21

Static research narrowed the generic parser path. Expanded pinned capped audit
passes117anchors/9vtables/5schema strings; no C changes/tests needed this step.
Previous handoff's proposed +48 concrete-object investigation is now resolved:
it is the BLOCK MATERIAL element schema, not the generic array loop.

2fab660 wraps floor/ceiling callback with2fc5d00 at2fab6d4. 2fc5d90 calls
2fd1780 to construct interface atsharedallocation+10. That constructor installs
vtable51d2988 at2fd17cd and stores cloned append callback atinterface+1e0
(function pointer+218). Capped generic innerinterface51d36c0 is storedat
2fab761; wrappedmaterial pointer storedshared+58 at2fab785 =>innerinterface+48.
Therefore1020640's [r14+48] virtual+18 at102070a invokes concrete2fd1780
materialschema vtable51d2988+18 =>1020a80. It invokes virtual+30 at1020a93
=>2fb6900, then calls1024e20 (default/finalization) at1020a9c.

2fb6900 handles JSON block-material values: tests tag4 string at2fb695b,
extracts string via c5e1e0 then resolves via2a10600 at2fb6999. Its later
branches handle non-string material objects. It is not the array traversal.
Schema1024e20 loops schema field descriptors/default callbacks, NOT JSON
candidate order; do not cite that loop as proof of candidate visitation.
13ae5a0 calledby2fab7a7 constructs/finds schema array-item entry keyed -1;
2fab7af addswrapped schema+e8 toentry metadata, registers elementinterface
through entry+78/+80 list inforwardappend order. Need find caller that invokes
this entry for actual JSON array items, using its index key and generic schema
parser, rather than follow materialdecoder internals further.

ScratchTEMP (all static, UTF16 from PowerShell redirection):
cubiomes-capped-array-wrapper.asm=2fd1780,
cubiomes-material-json-parse.asm=2fb6900,
cubiomes-schema-parse.asm=1024e20.
Further relevant concrete vtable51d2988 slots: +10=1020930,+18=1020a80,
+28=2fb6d10,+30=2fb6900,+38=1040260. Generic element51d36c0 slots listedbelow.
No runtime order claim or automatic vanilla bindings yet. Asset facts and
ceiling/scalar mappings remain confirmed. NEXT trace generic parent JSON array
parser/caller of element virtual+18; then implement seeded vanilla bindings and
real mixed-painting fixtures. Fullgoalactive and incomplete; preserve WIP.

## ACTIVE handoff: capped ceiling/scalar schema mapping proven, 2026-11-21

Read-only native research completed ceiling append and all three scalar mappings.
No C changes this step; previous GCC/Zig26/26 still latest C validation.
Expanded capped audit now passes107instruction anchors,9vtable slots,5schema
names plus prior constants. Installed capped manifest --check passes.

Ceiling schema2fab180 calls factory2fbe170; factory storesvtable51d5010 at
2fbe1bc. Slot+10=>2fc8730: component ceiling vector is+18 (lea2fc8740),
end+20, capacity+28 (loads/compare2fc873c/44). Appends incoming[r8] state,
zero noise pointer, advances16 (2fc874a..58); growth tail2fbde60. Together
with prior floor callback2fc8800 this proves distinct +0/+18 destination
vectors and append behavior, but generic array visitation still unverified.

Scalar schema correspondence:
- sea_material string43c2430, factory2fbe220 called2fab25e;
  factory vtable51d5100 load2fbe26c; slot+10=2fc86d0;
  setter2fc8705 writes component+30 (waterReplacement).
- foundation_material43c2440, factory2fbe2d0 called2fab3aa;
  vtable51d50a0 load2fbe31c; slot+10=2fc8650;
  setter2fc8685 writes component+38 (stoneReplacement).
- beach_material43c2060, factory2fbe380 called2fab4fd;
  vtable51d51c0 load2fbe3cc; slot+10=2fc85d0;
  setter2fc8605 writes component+40 (patchMaterial).
All setters obtain component through captured function+40 virtual+10 before
writing. Runtime column predicates/replacement use these same offsets as
already audited. No automatic vanilla runtime binding added yet.

Array schema setup2fab660 constructs shared object with outervtable51d5930
and inner interface51d36c0 atobject+10 (2fab753/761). This is schema assembly,
not array iteration itself. Inner slots:103b370,1020790,1020770,1020640,
1020630,10204f0,1020440. 1020640 builds parsing context then forwards through
[r14+48] virtual+18 at102070a. Need trace concrete object atthat+48 and method
before claiming sequential JSON order is preserved. Constructor also wraps
callback using2fc5d00 at2fab6d4. ScratchTEMP cubiomes-capped-array-schema.asm.
Do not use unrelated disassembly beginning2fc8540: it starts midinstruction;
aligned beach function2fc85d0 was independently inspected and is authoritative.

NEXT: finish generic array iteration/callback invocation order, final registry
writes/overrides as applicable; implement vanilla capped parameter/state/noise
binding using verified order and seed++ semantics. Test real transition painting
through mixed chunk dispatch. Full Mesa/provider/terrain MT and seed provenance,
features/population/structures/parity work remains. Goal active. Preserve all
uncommitted/untracked files; no native client execution/world mutation.

## ACTIVE handoff: capped asset facts and floor append evidence, 2026-11-21

Latest research adds tests/bedrock_capped_assets_export.py and generated
bedrock_capped_assets_manifest.json. Export scans installed definitions/biomes,
parses comment/trailing-comma JSON, validates capped field names/material shapes,
retains array order and explicit state objects, and records source SHA256 for
both capped biome files. --check matches installed assets. No runtime binding
or candidate-order promise added yet. Existing GCC/Zig26/26 from prior entry
remain latest C verification; this step only changes Python/data/docs.

Installed basalt_deltas: floor [basalt, blackstone], ceiling [basalt],
sea lava, foundation netherrack, beach absent. soulsand_valley: floor AND ceiling
[soul_sand, soul_soil], sea lava, foundation netherrack, beach gravel.
All names use minecraft: prefix and omitted asset states are {}. These are
asset facts, not proof of final registry overrides or runtime seed ordering.

Native schema registration2faaea0: floor_materials literal43c2050,
field callback constructed via2fbe010 at2faafde; schema setup2fab660 at2faaff2.
2fbe010 stores vtable51d5040 (2fbe05c), whose +10 callback2fc8800.
Leaf2fc8800 resolves callback destination through context+40; takes vector end
+8 (2fc880c), compares capacity+10, appends state from[r8] (2fc8816/19),
sets appended noise pointer+8 to zero (2fc881c), advances vector end by16
(2fc8824). Reallocation tail2fbde60. Thus this callback appends and does not
sort; generic parser traversal order and final component destination still
need tracing before using asset order as native seed assignment order.
Ceiling literal43c2070 referenced2fab0e3; callback factory2fbe170 at2fab180.
Beach literal43c2060 at2fab541. Foundation43c2440, sea43c2430.

Expanded bedrock_capped_surface_audit.py passes88instruction anchors,
5vtable slots,3schema strings (and prior constants). Native is pinned by
SHA256 through NativePE. Leaf callbacks have no unwind records; inspect with
raw objdump aligned start2fc87f0 stop2fc8830. Saved scratch TEMP:
cubiomes-capped-assets.asm (2faaea0 full schema function),
cubiomes-capped-init.asm (2faabc0). PowerShell redirection writes UTF16.

NEXT: decode ceiling factory2fbe170 and its callback; schema generic2fab660
and array traversal; verify destination vectors +0/+18 and scalar field
mapping to component+30/+38/+40. Then expose asset parameters/bind runtime
states with explicit native order, independent candidate-seed fixtures and
actual-painting mixed chunk coverage. Preserve all WIP/untracked files. Full
goal active, remaining Mesa/provider/seed/terrain/features/parity scope unchanged.

Reproduce:
python -B tests/bedrock_capped_assets_export.py --biomes <installed>/data/definitions/biomes --manifest tests/bedrock_capped_assets_manifest.json --check
python -B tests/bedrock_capped_surface_audit.py --exe <installed>/Minecraft.Windows.exe

## ACTIVE handoff: mixed Nether chunk dispatch, 2026-11-21

User reactivated the full goal. This entry supersedes the paused entry below.
Added `BedrockNetherSurfaceBuilder` and
`applyBedrockMixedNetherSurfaceChunkModel` in bedrock_noise.c/.h. Each of 256
explicit descriptors selects ordinary Nether or capped and supplies its own
noise/state/material-set pointers. Only selected-path pointers are required.
Other known builder kinds return UNSUPPORTED; invalid kinds INVALID_ARGUMENT.
Caller still resolves biome components, registry tokens, candidates and MT entry.

Preserves X outer/Z inner, metadata Z*16+X, block (X*16+Z)*height+Y; full
world-border footprint validation; per-column driver floor/roof before selected
pass. Temporary blocks/results and local shared MT make the complete chunk
atomic, including late errors. Output may alias input. Result uses existing
BedrockCappedSurfaceColumnResult; ordinary thickness maps to floorThickness,
ceilingThickness=0. Old ordinary-only API retains its signature/behavior.

New mixed hand fixture in tests/bedrock_blending.c independently draws floor,
roof and 2/3 builder floats for a non-symmetric mixture. Synthetic all-solid
capped columns isolate driver writes and shared stream order. Checks full
blocks/full MT/results, aliasing and invalid final sea-level rollback. Existing
independent column fixtures still verify actual painting. Initial new fixture
failed because its capped sentinel token2 exceeded stateCount2; corrected to
stateCount3 for capped contexts, no production workaround.

Fresh latest-code GCC build and all26 tests pass (9.49s); optimized Zig build
and all26 pass (4.45s). Zig needs compiler-cache access outside workspace;
approved build escalation succeeded after ordinary sandbox AccessDenied.
Both builds/tests terminal. No game/client execution or world mutation.
All work remains uncommitted and important files untracked; preserve everything.

NEXT: inspect installed capped_surface assets and native final candidate order/
state properties, implement vanilla metadata/bindings backed by evidence. Add
mixed actual-painting composition coverage as binding becomes available.
Native surface-noise grid, exact post-terrain shared MT entry, setup seed
provenance, Mesa/provider integration, features/population/structures and full
independent game parity remain incomplete. Goal remains active and full scope.

## PAUSED handoff: seeded capped driver composition, 2026-11-21

User requested documentation and continuation later. Stop implementation here.
This entry supersedes older active/next-task statements below. Full Bedrock
1.18.30 support remains incomplete. Preserve all tracked and untracked files;
no commit, reset, clean, client execution or world mutation was performed.
No cmake/ctest/zig processes were present when saving this checkpoint.

### Latest code and contracts

- `bedrock_noise.c/.h`: added `BedrockCappedSurfaceColumnResult` with
  floorDepth, ceilingDepth, floorThickness and ceilingThickness;
  `applyBedrockSeededCappedSurfaceColumnModel` and
  `applyBedrockSeededSampledCappedSurfaceColumnModel`.
- Private `netherBedrockStage` is shared by ordinary Nether and capped seeded
  columns. Copy caller MT; draw raw floor depth 2+(raw&3), then bounded(5)+1
  roof depth; write floor prefix then roof suffix. Height is 1..32768;
  each depth must fit, overlap is allowed. Validate registry tokens first.
- Private `seededCappedColumn` composes that stage with explicit or sampled
  capped painting. Publish blocks, RNG and result only on complete success.
  Output may alias input; keep RNG/results/metadata disjoint. Sampled public
  entry requires a non-NULL material set. Preserve native painting behavior:
  capped solid predicate includes bedrock, so painting MAY replace bedrock.
- Candidate setup/noise/selection and native evidence from the previous
  checkpoint remain applicable. No mixed ordinary/capped chunk dispatcher or
  automatic vanilla capped asset/state binding has been added yet.

### Tests and exact verification state

- `tests/bedrock_capped_surface_export.py` now also emits
  `tests/bedrock_seeded_capped_surface_fixtures.h`: 80 independent NumPy
  fixtures covering floor/roof placement, capped painting, all four result
  fields and the next four MT words. Original unseeded fixtures remain.
- `tests/bedrock_blending.c`: all 80 seeded fixtures, input/output aliasing,
  NaN transaction rollback, and 12 sampled seeded composition cases comparing
  blocks, full MT and result against explicit selections from independent
  material/patch fixtures. Existing ordinary Nether fixtures exercise the
  shared bedrock helper too.
- Latest GCC build finished successfully (TEMP/cubiomes-seeded-capped-gcc.log).
  `build/Testing/Temporary/LastTest.log`, Nov 21 01:47, records all 26 tests
  passed, including bedrock_native_blending. LastTestsFailed.log is older
  (01:20) and stale. No latest-code Zig build/test has been run; previous
  checkpoint's optimized Zig 26/26 predates seeded capped changes.
- These are controlled model/reference fixtures, not independent game-world
  parity. Do not claim complete Bedrock support based on passing tests.

### Resume in this order

1. Read this entry, then the detailed historical notes below and the support
   plan/noise notes. Check git status; most new implementation is untracked.
2. Run fresh optimized Zig build and all tests for latest seeded capped code:
   `cmake --build build-zig -j 4`, then
   `ctest --test-dir build-zig --output-on-failure` only after build succeeds.
   Compiler cache may require the previously approved build escalation.
   Poll a running session until terminal; do not duplicate builds on timeout.
3. Add mixed ordinary-Nether/capped chunk dispatch preserving native X outer,
   Z inner iteration, metadata Z*16+X, blocks (X*16+Z)*height+Y, shared positioned
   MT and whole-chunk atomicity. Current Nether chunk API is ordinary only.
4. Resolve installed capped_surface assets, native final candidate order and
   state properties; do not infer candidate order from names. Bind vanilla
   materials/providers with explicit provenance and fixtures.
5. Continue remaining Mesa, biome/provider integration, native surface-noise
   grid, exact shared MT entry and setup seed provenance, then remaining
   features/population/structures and independent game parity validation.

Pinned native image remains static/read-only: 1.18.30.4 Minecraft.Windows.exe,
SHA256 de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42.
Use tests/bedrock_native_probe.py and C:/msys64/mingw64/bin/objdump.exe.
Existing detailed native addresses, algorithms, limitations and reproduction
commands are retained below and in bedrock-noise.md/BEDROCK_SUPPORT_PLAN.md.

## Active handoff: capped noise/material selection and sampled pass implemented, 2026-11-21

Resumed after the documentation pause; goal is active.
The overall Bedrock 1.18.30 support goal is still incomplete. All work is saved
locally, uncommitted; many essential sources, tables, tests and these notes are
untracked. Preserve the entire working tree. Do not reset, clean or discard it.
No game/client code was executed and no worlds were changed. No live build or
test processes remain. No subagents were used.

### Latest implementation and validation

Added `applyBedrockSurfaceChunkModel` in `bedrock_noise.c/.h`. It composes
DEFAULT and SWAMP columns using explicit per-column builder kinds, contexts,
surface noise, initialized fixed temperature noise, registry/floor/upper tokens
and an already-positioned shared MT state. The old default-only API delegates
to the common private `surfaceChunk` implementation.

- Visits X outer / Z inner. Metadata, builders, noise and results use Z*16+X;
  block buffers use (X*16+Z)*height+Y.
- Validates every builder before processing. Other known kinds, including NONE,
  return UNSUPPORTED; invalid kinds return INVALID_ARGUMENT. Frozen/Mesa/
  capped/Nether/End and NONE floor-only behavior are not implemented here.
- Mixed API origin must keep the full 16-column footprint inside the world
  border: each origin coordinate -30000000 through 29999985. Fixed noise is
  required only when at least one column is swamp. The legacy default API
  retains its previous coordinate contract.
- Uses local MT, temporary blocks and temporary results. All 256 columns must
  succeed before publishing any output, RNG or result. Output can alias input
  blocks; keep metadata/RNG/results disjoint as required by the API contract.
- `tests/bedrock_blending.c` covers a 256-column default/swamp mixture with
  independently checked swamp samples, hand-built expected floor/water/
  waterlily blocks, both layouts, exact full MT state, final-column invalid
  registry rollback and final-column unsupported Mesa rollback.

Fresh GCC build and all 26 tests passed (17.44 s); fresh optimized Zig build
and all 26 tests passed (4.94 s). Zig completed on November 21; GCC log is
dated November 20. The prior Zig escalation failure was an automatic approval
review service usage-limit error; retry succeeded, so it is no longer a blocker.
An old LastTestsFailed.log can remain after a passing run; use the latest
completed ctest output/LastTest.log. Do not infer full game parity from these
controlled model fixtures. No source changes followed this validation.

### Exact next work: Nether driver integration

Latest code adds `BedrockCappedSurfaceNoise` (single legacy record), init/sample
APIs, `BedrockCappedSurfaceCandidate`, material selector and material-set wrapper.
One-octave init is native304fca0(seed,1): freshMT, orderedXYZ floats*256,
shrinking-bound shuffle. Shared private legacy sampler now accepts recordcount;
ordinaryNether retains4 records, capped uses1, so normalizedweight is exactly1.
All existing Nether noise/column fixtures unchanged. Native capped component
lazyinit2faabc0 constructs eachfloor candidate withseed++ theneachceiling with
continuedseed++, eachindependentMT (NOT successive records fromoneMT).
Patchnoise isindependentoneoctave atoriginalbuilderseed. Public APIsinitialize
explicitstates fresh; no global lazycache or registry ownership is inferred.

`selectBedrockCappedSurfaceMaterialModel` matches2faadf0: empty->UINT32_MAX,
singleton->tokenwithoutreadingnoise/coordinates, multi samplesallcandidates,
baseline-1 andstrictgreater updates (firsttie). Tokensopaqueuntilcolumnvalidates
registry. `BedrockCappedSurfaceMaterialSet` holdsfloor/ceiling arrays/counts
andoptionalpatchnoise. `applyBedrockSampledCappedSurfaceColumnModel` samples
candidatepoints(X*.0625,sea,Z*.0625), patch(X*.03125,109,Z*.03125)>0 when
patchtoken/noise present, locally overridesfloor/ceilingchoices, runscappedpass.
IntegerworldXZ bounds checkedbeforeconversion. Atomic output/RNG/result;
output mayaliascolumn. No outerdriverbedrock, asset/provider resolution or
mixedNetherchunkdispatch yet. Successfuldraworderstilltwo sharedfloatdraws;
pure sampling canoccurbeforethosedraws inmodel without changingstream.

Independent NumPy bedrock_capped_noise_export.py generates sixstatehashes,
42pointbitfixtures (negative/border/>2^24/offsetcancelled lattice),12material
selections andpatchflags. Tests compareinit/samples/selector, empty/singleton
bypass (NULLnoise/NaNcoords), ties andinvalidmultinoise rollback. Twelve sampled
column composition cases compareblocks/fullMT/thickness toexplicitpass fed
independent material/patchchoices; out-of-border rollback checked. Existing80
independent transitionfixtures and354Nether pointfixtures remainpassing.
Fresh GCC26/26 (17.75s), optimizedZig26/26 pass; cappednativeaudit75anchors/
fourvtables/threeconstants passes. Allsessions terminal; no gameexecution.

New audit evidence: lazyinitguardcomponent+48 at2faabda/de, floorseedincrement
2faac00/03 andoneoctave ctor2faac40, ceiling2faacd0/d3+ctor2faad1f,
flagset2faad6e. Freshseed constructor304fca0 storesseededx, countR8D,
seedsMT304fd41 andcalls304fe30 at304fd81. Selector empty2faae08/singleton
2faae23, sample2faae5a/norm2faae5f, strictcomparison2faae67/cmovbe2faae6e.
ScratchTEMP cubiomes-capped-material-noise-init.asm reproduciblefrom2faabc0.

NEXT capped floor/roof driver composition andmixedNether ordinary/capped
dispatch; considerrefactoring sharedNether bedrockstage topreventorderdrift.
Then mapinstalled capped_surface assets andfinalcomponentcandidate order/state
properties (do NOT infer listorderfromblocknames), addvanillametadata/bindings.
Remaining Mesa, provider/noisegrid/sharedMT/seedwiring/features/population/
structures andindependentfullgameparity remainincomplete. Fullgoalactive;
preserveall saveduncommitted/untrackedfiles.

Latest code: `BedrockCappedSurfaceStates`, `BedrockCappedSurfaceResult` and
`applyBedrockCappedSurfaceColumnModel` implement the capped column transition
pass with explicitly selected floor/ceiling material tokens and patch flag.
Context only needs stateCount/seaLevel; no facts/type/material inference.
Default air/water/lava tokens define non-solid; ALL other states are solid.
Default stone/water token equality determines optional base replacement.
Lastfive state fields accept UINT32_MAX for absence. Missing cap material
returns UNSUPPORTED atomically only when a layer actually needs its callback.
Two MTfloats determine floor and ceiling thickness from surfaceNoise/3+rand*.25+3.
No outerfloor/roof, material selection/noise sampling, provider or chunkdispatch.

Native behavior: scans bottom-up, initializes previoussolid fromY0, detects
transitions using current pre-paint classification. Non-solid->solid atY paints
ceiling upward [Y,Y+ceilingThickness), solid->non-solid paints floor downward
fromY-1 exclusiveendY-1-floorThickness. Rangehelper clampsend to[-1,height],
choosesdirection fromend-start andstops onfirstnon-solid. Negative thickness
is retained andcanreversepainting; no generic positive-depth assumption.
Floor callback usespatchMaterial onlywhenpatchActive andY in[sea-5,sea].
Aftertransition, optional exactdefaultstone/defaultwater replacements occur
atcurrentY. Previous classification stays the pre-paint value as native.
LocalMT/tempblocks preserve blocks/RNG/result onanyerror; output mayaliasinput.

Independent NumPy exporter bedrock_capped_surface_export.py generates80
fixtures (five seeds, four noise/depth regimes includingnegative, twosealevels,
patchon/off), compares20blocks, boththicknesses andnext4MT words. In-place,
NaNrollback andmissingcap-material midpass rollback covered. Fresh GCC26/26
(17.62s), optimized Zig26/26 (6.06s); cappednativeaudit50anchors/fourvtable
slots passes. All sessions terminal; no client execution. Work uncommitted.

Capped finalvtable520ba60 CONFIRMED: registration3252ef2 loadsit/stores3252ef9,
setup309b4f0, column309b680. Setup stores incomingseed atbuilder+8 (309b500),
constructs one legacy octave via304fca0 at309b53d, owns atbuilder+10. Column
finds CappedSurfaceAttributes via30a5ea0 andlazy init2faabc0 beforetwofloats.
Componentfloorcandidate vector+0, ceilingvector+18; choices via2faadf0 at
309b7bb/7ce from point(X*.0625,sea,Z*.0625), constants4408b64=.0625.
Patch samplesbuilder+10 at(X*.03125,109,Z*.03125), normalizes byobject+20 and
checks>0 onlywhencomponent+40 patch material present. Constant4408ac8=.03125.
Component+38 stoneReplacement, +30 waterReplacement, +40 patchMaterial.

Predicates vtable5208738:309b430 exactglobal53cfdc0 defaultstone,
309b440 exact53d1070 defaultwater,309b450 excludesdefaultair53cfdc8,
lava53d10f8,water53d1070, returningtrueotherwise. Rangehelper309b5a0;
floorcallback30a9e30 (vtable52084c8), ceilingcallbackb7b250 (52084f8).
TEMPcaptures cubiomes-capped-surface-setup.asm/column.asm reproduciblevia
pinnedprobe; leafpredicate/callbacks requirealignedrawobjdump (no unwind).

NEXT decode2faabc0 candidate material-noise initialization andbiome asset
mapping, implement2faadf0 selector andsampled capped wrapper, thenNetherdriver
composition/mixeddispatch. Selector returnsnull forempty andsingleentrywithout
sampling; multi-entry normalizes legacy noise by+20, startsmax=-1
(constant4409f88), updates onlystrictgreater, firsttie wins. Do NOT replace
with unconstrained genericmax: below-1 scores retainfirstentry baseline behavior.
Native shader/globalclass metadata flags are explicit, no inferredJavafallthrough.
RemainingMesa/provider/seedwiring/sharedMT/features/population/structures and
independentfullgameparity incomplete. Fullgoalactive; preserveall savedfiles.

Latest code: `BedrockNetherSurfaceColumnResult` reports floorDepth,
ceilingDepth and thickness. `applyBedrockSeededNetherSurfaceColumnModel` takes
explicit first/second noise samples and positioned MT, places floor2..5 from
raw&3, then ceiling1..5 from bounded5+1, then runs the three-float Nether
builder. Both bedrock regions use one explicit token. Validates tokens and
rejects required out-of-column writes; floor/ceiling overlap is allowed. Local
MT and temporary blocks make blocks/RNG/result atomic. Output may alias input.
`applyBedrockSeededSampledNetherSurfaceColumnModel` samples the already verified
(X,Z,0)/(X,109,Z) legacy noise pair then invokes that pipeline.

`applyBedrockNetherSurfaceChunkModel` composes 256 ordinary Nether-builder
columns, X outer/Z inner, blocks (X*16+Z)*height+Y versus context/noise/results
Z*16+X. Requires explicit initialized legacy noise, surfaceNoise grid, contexts,
tokens and already-positioned shared MT; validates full world-border footprint.
Whole chunk blocks/RNG/results atomic; output may alias blocks. It is NOT a
general Nether biome dispatcher: capped builders remain unimplemented, and
callers must establish all columns use the ordinary Nether builder. No inferred
surface-noise grid, provider metadata, initial seed-to-entry-MT or base terrain.

Exporter bedrock_nether_surface_export.py now also generates180 independent
seeded pipeline fixtures (bedrock token6), checking all20 blocks, floor/ceiling/
thickness and next4MT words. In-place/error rollback,36 sampled composition
cases and a small-height overlapping-bedrock/fullMT check pass. Controlled
256-column chunk fixture uses synthetic non-netherrack blocks to isolate
floor/roof writes and allfive draws percolumn, checks fullMT/layout/results,
in-place and final-column invalid-sea rollback. These controlled fixtures do
not prove independent fullgameparity. Fresh GCC26/26 (17.15s), optimized
Zig26/26 pass. All sessions terminal. No game/client code executed.

Next either close remaining Nether driver surfaceNoise grid (2c55b90 from
generator+80) and pre-surface terrain callback MT consumption (32411e4), or
implement capped biome builder then mixed Nether dispatch. Capped constructor
registration3252e40 and candidate vtable520ba60 need final-vtable confirmation
(earlier notes marked it provisional); trace actual final setup/column slots
before coding. Mesa builders also pending. Provider/seedloader wiring/features/
population/structures and independent fullgameparity remain incomplete. Preserve
all saved uncommitted/untracked implementation/tests/docs/tables; goal active.

CRITICAL CORRECTION: End surface driver3248a40 (called32483e7 in32482a0)
does NOT place an outer bedrock floor or consume floor RNG. It initializes a
local MT from virtual world-seed getter, loopscolumns, resolves builder and
callsvirtual10 at3248c6b. Endbuilder32259d0 itself consumesnoRNG. Previous
Endchunk floor behavior was an unproven Overworld assumption and is corrected.
`applyBedrockEndSurfaceChunkModel` now takes no floorState argument, placesno
bedrock and preserves RNG exactly; resultfloorDepth/thickness/sandDraws all0.
CommonprivateEnd branch callsdirectEndcolumn. The old seededfloorwrapper was
renamed `applyBedrockFloorThenEndSurfaceColumnModel` and documented as an
explicit composition utility, NOT the nativeEnddimensiondriver. Its tests
remain utilitytests. WIP callers/tests updated to new API name/signature.
Endchunk expectedblocks/fullMT/alias/finalerrorrollback now testnofloor/nodraw.
Older notes claiming nativeEndfloor are WRONG and superseded.

Fresh GCC26/26 (18.08s), optimized Zig26/26 pass. Native Endaudit49anchors/
twovtables and Netheraudit116anchors/8constants/twovtables/gradienttable pass.
All sessions terminal; no nativeclientexecution. Changes saveduncommitted.

NETHER DRIVER FOUND:3240800 called32411f7 in32410a0. Generatorvtable522d4f8,
entry32410a0 at522d548; ctor323f770 storesvtable at323f7e5. Endgenerator
vtable522cf28, entry32482a0 at522cf78; ctor3247bd0 storesvtable3247c3a.
No RTTI type name was recovered; identity follows distinct dimension generator
paths andsurface behavior. Getallcomponentgetter callers via--calls30a6c10:
3240bd4(Nether),3245303(Overworld),3248c56(End).

Nethercolumn order Xouter/Zinner. Firstrawdraw3240a8b -> floor2+(raw&3)
at3240a90/93; writes globalbedrock53d10b8 at3240ac5 forY0..floorDepth-1.
Thenbounded5 virtual8 at3240aed (bound5set3240ad3), startsroofY=height-draw-1
at3240af3/af5 andwrites throughheight-1 at3240b24/2b: roofdepthdraw+1=1..5.
Then biomegetter3240b35, componentgetter3240bd4, columnvirtual3240be8.
For ordinaryNetherbuilder, next3floatdraws are the alreadyimplementedcolumn.
No per-columndefaulttail. Must preservefloor/roof overlap behavior forsmall
controlledheights, though nativeNetherbufferheight128 (set324117e).

Generator32410a0 seeds chunk MT at324112e using32-bit wrapped arithmetic:
X*0x9939f508 - Z*0x0ea9a42b (324111b/22/28). It invokes base terrain virtual108
at32411e4 before surface32411f7; that mayconsumeMT and still needs auditing.
Do NOT assume freshlyseededstream is at firstsurfacecolumn. Surfacefunction
gets sharedstatevia324ca00 andusesstate+20. It also computes surfaceNoise grid
via2c55b90 beforecolumns, sourcedgenerator+80; modern/simplex/grid provenance
stillneedsdecoding. ContextseaLevel fromdimension+cc, relativepositionY from
chunk+64 minusdimension+minimumY. OriginXZ fromchunk+60/+68.

Captures TEMP cubiomes-nether-surface-driver-candidate.asm is3240800;
cubiomes-nether-surface-driver.asm isactuallyEnd3248a40 (name predatesidentity).
Reproducefunctiondisassemblyratherthantrustscratchfilenames.
NEXT implement positionedNetherfloor->roof->sampledcolumncomposition then
wholechunktransaction with explicit surfaceNoisegrid, contexts andalready
positionedMT. Seed/surfaceNoise/provider derivationremainseparatependingwork.
Othercapped/Mesa/features/population/structures/fullgameparity incomplete.

Latest code: `applyBedrockSampledNetherSurfaceColumnModel` takes initialized
legacy noise, integer world XZ, explicit context/state tokens, surface noise and
positioned shared MT. Samples raw legacy noise at (floatX,floatZ,0) and
(floatX,109,floatZ), then invokes the explicit Nether pass. World bounds are
checked as integers before float conversion. No driver floor/ceiling placement.
Errors preserve blocks/RNG/thickness; output may alias input per column contract.

NumPy sampler exporter now adds36 first/second sample pairs (six seeds, six
XZ pairs including negatives/border/>2^24). Composition tests compare blocks,
fullMT and thickness against explicit column pass fed independent samples;
out-of-border errors preserve all outputs. Existing180 independent block/RNG
fixtures cover the column kernel separately. This does not prove full game
parity or Nether outer driver integration.

Named soul_sand facts now supported: type53fdc60, material15, variant0,
aboveGapFlag0. Strict state API accepts{} and rejects unverified properties
atomically. Dense registry fixture extended to30 entries including soul sand;
existing floor/globals unchanged. Corrected synthetic soul-sand facts in the
Nether test to15 (previous1 was only a synthetic nonzero kind, not a claim).
Native proof: literal42cb198 loads711276, hashes4e2bbf0 at7112c5;
registration2c827c7 -> constructor2ce2450 at2c827ce; handlebound2c828ec.
Constructor loads material vector53effc8, slot15/[rax+78] at2ce2562,
passesr9 at2ce2566 toparent2d519a0 at2ce2573. Existing material-table audit
proves15/flag0. Native Nether audit101anchors/8constants/twovtables plus16
gradient triples passes. Fresh GCC26/26 (12.78s), optimized Zig26/26 (6.01s).
All processes terminal; no client execution. Files saved uncommitted/untracked.

NEXT locate actual Nether terrain/surface driver, its floor/ceiling placement,
column order and sharedMT positioning before seeded/chunk composition. Do not
reuse the Overworld outer-floor model without evidence. Legacy setupseed still
explicit. Remaining capped/Mesa builders, provider/seedwiring/features/
population/structures/fullgameparity incomplete. Full goal active; preserve
entire worktree. Older sampled-wrapper/soul-facts pending notes superseded.

Latest code: `sampleBedrockNetherSurfaceNoiseModel` implements304ff60 with
the four initialized records. Takes raw float XYZ (finite +/-30000000), adds
per-record offsets after frequency scaling, standardfloor, native quinticfade,
corner dot order Y+X+Z, interpolation X thenY thenZ, point/frequency summed,
frequency halves eachrecord. No normalization/no RNG. Shares existing verified
float fade/gradient/blend helpers after confirming float gradient table427b560
matches the integer triples used by modern kernel. It does NOT route through
modern grid sampling/quantization. Checks finite bounded offsets before integer
casts; errors preserveoutput, output mayaliasstate as publication is last.

New `tests/bedrock_nether_sample_export.py` independently constructs44 MT
records and samples with NumPyfloat32, generating354 exact-bit fixtures across
six seeds: ordinary/random, negative, worldborder, >2^24 andoffset-cancelled
lattice boundaries plus nextafter neighbors. NaN andout-of-range rollback
tested. Initial out-of-range assertion usedinteger30000001, which rounds to
30000000 when convertedfloat32; corrected torepresentable30000002. No
production change was needed for that test mistake. Fresh GCC26/26 (12.55s),
optimized Zig26/26 pass. Native Nether audit93anchors/8constants/twovtables
plus16 gradient triples passes. All sessions terminal; no native execution.

Corner helper304f860 uses floatgradients427b560, h&15, duplicatedperm lookup
P[P[P[X]+Y]+Z]. Dot terms multiplyY*gy, X*gx, Z*gz andadd inthatorder.
Helper returns X-lerps for fourYZ corners;304eeb0 Y-lerps thenZ-lerps. Fade
is (((v*6-15)*v+10)*v)*(v*v) withfloatroundingaftereach operation. Exact
negativeinteger floors are preserved (unliketemperature simplex).
Capture TEMP cubiomes-legacy-perlin-corners.asm reproducibleviafunction304f860.

NEXT add sampledNether column wrapper: firstsample atintegerXZ->float
(X,Z,0), second(X,109,Z), thenexplicitNethercolumnwithsamepositionedMT;
surfaceNoise remainsseparatecontextinput. Addindependent scaled sample/
composition cases. Then soul_sand namedregistryfacts andNether driver outer
floor/ceiling/sharedstream beforechunkintegration. Remaining capped/Mesa,
provider/seedwiring/features/population/structures/fullgameparity still open.
Keepall uncommitted/untracked files; fullgoal remainsactiveandincomplete.

Latest code: `BedrockNetherSurfaceNoise` holds offsets[4][3] and four doubled
permutations. `initBedrockNetherSurfaceNoiseModel(release,uint32 seed,*output)`
implements3224a60's single MT stream: discard16+16+8 records, retain4. Each
record consumes three float draws*256 in X/Y/Z order, then256 shrinking-bound
shuffle draws includingbound1. Discard implemented as skip40*259; MT bounded
modulo consumes exactlyoneword perdraw. Shared private initSurfaceNoiseRecord
now accepts offset-order flag; fixedtemperature/frozen keep reverseorder and
their old independent fixtures still pass. Errors preserve initializer output.

New NumPy exporter `tests/bedrock_nether_noise_export.py` actually constructs
all44 records (rather than matching production skip optimization), hashes only
the retained4. Six seed hashes (0,1,42,2345,80000000,ffffffff) and invalidrelease
rollback pass in bedrock_blending. Fresh GCC26/26 (18.13s), optimized Zig26/26
pass. Native Nether audit expanded to72 instruction anchors,8constants andtwo
vtable slots, passes. All sessions terminal, uncommitted files preserved.

Native construction evidence:304fdc0 storescount andskip0, passes zerooptions
to304fe30 at304fe12. Builder loopsrecords, ctor304ed20 at304fec7, stride818
at304fecc. Record ctor callsvirtualfloat28 at304ed70/ed87/ed9e, scales256,
stores orderedXYZ atstack20/24/28, then304edf0. That copiesoffsets torecord
+0/+4/+8, initializes256 int32 permutation entries at+c, boundedshuffle
304ee60..ee94 withindex+i, bound--, duplicate+400. Extra options record+80c
are zero for this state. Initializer public storage compressespermutation to
uint8; values are proven0..255, not rawbinary serialization.

Next implement legacy sampler304eeb0 and octave304ff60. Captures TEMP:
cubiomes-legacy-octave-init.asm (304fdc0), cubiomes-legacy-octave-build.asm
(304fe30), cubiomes-legacy-octave-sample.asm (304ff60),
cubiomes-legacy-perlin-sample.asm (304eeb0). Reproduce withpinnedprobe.
Point adds XYZ offsets, standard floor with exactnegativeinteger preserved
(NOT temperature simplex nonpositive decrement), fractions, quinticfade in
specific operation order, then helper304f860 returningfour corner-pair values.
Need trace304f860 gradients/interpolation; do not reuse modernterrain kernel
without proof. Octave startsfrequency1, halves eachrecord, sums point/frequency
with float32 adds. General sampler has skip optimization (.5^skip;8step uses
constant1/256), but Nether skip0 and4records. Normalization storedobject+20
by304fe30 is NOT applied in304ff60. No sampler API implemented thisturn.

After sampling: sampledNethercolumn wrapper, soul_sand namedfacts, nativeNether
outerdriver floor/ceiling ordering andchunkcomposition. Othercapped/Mesa/
provider/sharedMT/seedwiring/features/population/structures/fullgameparity still
open. Fullgoalactive; preserveall essential untracked source/tests/docs/tables.

Latest code: `BedrockNetherSurfaceStates` supplies netherrack, air, gravel,
soulSand and lava default-state tokens. `applyBedrockNetherSurfaceColumnModel`
implements native3224cc0 from explicit first/second legacy noise samples and
surface noise, with context facts/stateCount/seaLevel and positioned shared MT.
Three unconditional floats: soul=(first+rand*.2)>0, gravel=(second+rand*.2)>0,
depth=trunc(surfaceNoise*.3333333432674408+rand*.25+3), using separate float32
operations in native order. No further draws/default tail. No outer floor or
ceiling placement is included; their Nether driver provenance remains open.

Full-height downward scan resets remaining only on air TYPE53fd8b8 (not kind0).
Only netherrack TYPE53fdc58 is replaced; other types preserve counter. Top and
filler start netherrack and persist across air resets. At a new surface,
depth<=0 sets top air/filler netherrack; positive depth only resets/selects
materials inside inclusive sea-4..sea+1: gravel sets top, soul flag overrides
both top/filler. Outside that band, previous choices persist. Below sea,
air-type or materialkind0 top becomes lava. Set remaining=depth; use top at
Y>=sea-1, filler below. Positive continuation decrements/writes filler.
Errors preserve output/RNG/thickness, output may alias input; other outputs
and metadata disjoint. All tokens/noises/height/sea validated first.

Independent NumPy exporter `tests/bedrock_nether_surface_export.py` creates180
fixtures: five seeds, two sea levels, three surface noises and six first/second
noise pairs including -.1 thresholds. Checks all20 blocks, thickness and next4
MT words; in-place and invalid-token/NaN rollback covered. Synthetic non-air
type with materialkind0 checks type-reset distinction. Synthetic facts are not
proof of soul-sand material identity. Fresh GCC26/26 (18.09s) and optimized
Zig26/26 pass. New native audit41anchors/5constants/2vtable slots passes.
All sessions terminal; no native client execution.

Native captures in TEMP: cubiomes-nether-surface-setup.asm (3224a60),
cubiomes-nether-surface-column.asm (3224cc0), reproducible via pinned probe.
Vtable522ce90 setup3224a60/column3224cc0. Setup MT incoming r8d saved3224a8e,
seeded3224af4, constructs/discards octave objects with counts16,16,8 through
304fe30 (calls3224b42/4b9a/4bf2) before constructing final4 object at3224c3d
via304fdc0 and storing builder+8 at3224c56. Exact record init and stream
advancement must be decoded; do not reuse modern xoroshiro/surface Perlin.
Column calls legacy304ff60 at3224d2f with (floatX,floatZ,0) and3224d5a with
(floatX,109,floatZ). Constants:4409b20=109,4408d04=.2,4408dd0=1/3float,
4408d44=.25,4409798=3. Material flags stack21=soul/stack20=gravel.
Soulhandle53fdc60, gravel53fd9c8, netherrack53fdc58, lava53fd9b8.

Next decode304fdc0/304ff60/304fe30 for MT legacy noise, or close soul_sand
named registry provenance and Nether outer driver ordering before seeded/chunk
integration. Capped/Mesa, provider/sharedMT/seed loader wiring/features/
population/structures/fullgameparity remain incomplete. Full goal active; all
work saved locally uncommitted, essential untracked additions must be kept.

Latest implementation: end_stone is supported by the named type/state facts
APIs (handle `53fdd40`, material kind 3, variant 0, above-gap flag 0).
The strict state API accepts `{}`; dense registry binding now has a test with
29 entries including packed ice and end stone. Existing globals/floor remain
unchanged. Material proof: `2c8694c` selects slot 3, accessor `2c86951`,
store `2c86956` to stack `7e38`, reload into r8 at `2c86969`, then generic
wrapper `2cc7e00` at `2c86980`. Existing audited wrapper forwards r8 material
through `2cc7e32`, `2cc7ef0`, parent call `2cc7efd`. End audit now passes
38 instruction anchors and two vtable slots.

Added `applyBedrockEndSurfaceChunkModel` for 256 End columns with explicit
floor/end tokens and a positioned shared RNG. It delegates to common private
chunk code with all builders set to End and an explicit end-state pointer.
Existing mixed APIs retain their scope and still reject End. No new biome or
terrain generation is implied. Layout is blocks `(X*16+Z)*height+Y`, metadata
`Z*16+X`, iteration X outer/Z inner. Atomic output/RNG/results; output may
alias blocks. Each End column consumes exactly its outer floor raw draw.

Controlled chunk tests hand-build expected two-stone replacements and floor
layers, check all blocks, result indices and full MT state after 256 raw draws.
They cover in-place output and final-column missing-facts rollback after earlier
columns completed locally. Fresh GCC 26/26 pass (17.85 s); optimized Zig
26/26 pass. All sessions terminal, all work saved locally and uncommitted.
No native client code executed. These remain controlled model fixtures, not
independent full-game chunk parity.

Next implement Nether builder: vtable `522ce90`, setup `3224a60`, column
`3224cc0` (read from pinned PE this session). Trace setup/noise/state ordering
and column material/RNG rules before implementation. Capped/Mesa, provider,
seed loader wiring, exact shared-MT positioning, features/population/structures
and independent full-game parity remain incomplete. Earlier End material/chunk
pending notes below are superseded. Full goal remains active; preserve the
entire uncommitted tree, including essential untracked sources/tests/docs.

LATEST: End builder APIs `applyBedrockEndSurfaceColumnModel` and
`applyBedrockSeededEndSurfaceColumnModel` added. Direct scans wholeheight
topdown: remaining=-1; materialkind0 resets; other nonstone preservescounter;
stone type53fd928 withremaining==-1 sets1/writesendState, withremaining>0
decrements/writes, elsekeepsstone. No defaulttail/RNG. Seeded placesouterfloor
using one rawdraw first thenEnd; thickness/sandDraws0. Atomic errors preserve
blocks/RNG/result; output mayaliasinput, metadata/outputsotherwise disjoint.
Onlyfacts/stateCount needed fromcontext. endState remains explicit globaltoken.

Hand-built fixtures cover airresets, interveningwater preservingcounter,
deeperstone leftunchanged, kind0 stone-type precedence, in-placealias andinvalid
token rollback. Twentyseeded cases verifyfloor, fullMT andresult plusinvalid
endState rollback afterlocalfloordraw. Firstnewtest incorrectlyassumed repeated
Endpass wasidempotent; correctedaliasfixture tostartfromsameoriginalinput.
Productionmatchesnative: repeatedpassescanreplace deeperstone, sinceexisting
endstonesdo notadvancecounter. Fresh GCC26/26 (12.59s), optimized Zig26/26
(6.34s). All sessions terminal; no gamecodeexecuted.

Nativevtable522ce60: setupb762c0, column32259d0. Columnallscalar, replacement
global53cfeb8 loaded3225a00, material0reset3225a40..4a, stonecomparison
3225a4c..5b, remainingstate3225a5d..6f; return3225a82 (no defaulttail).
Endstateidentity: literal42c7d78 minecraft:end_stone loaded7040f6; hash4e26340
stored704145. Registration2c86979 useshash andcalls2cc7e00 at2c86980;
handle53fdd40 bound2c86ad7. Defaultstate+2b8 loaded2c6e39f fromhandleloaded
2c6e383, storedglobal53cfeb8 at2c6e3a6. Newread-onlyaudit
tests/bedrock_end_surface_audit.py recordscolumn/name/state/vtable anchors.
ScratchTEMP cubiomes-end-surface-column.asm reproduciblewithpinnedprobe.

NEXT establishend_stone materialargument beforegenericwrapper2cc7e00
(registration2c86979), addnamedregistryfacts, thenEndchunkdispatch with explicit
endStatetoken. CurrentmixedchunkAPIs stillreturnUNSUPPORTED forEnd. Other
Nether/capped/Mesa builders, seedloaderwiring/provider/sharedMT/features/
population/structures/fullgameparity remainopen. Earlier frozen-next sections
below arehistorical. Fullgoalactive; preserveuncommitted/untrackedwork.

LATEST CODE: both mixed chunk APIs now support BEDROCK_BUILDER_NONE as the
native absent-component path: one raw floor-depth draw, floor placement, NO
builder/defaultfloat/sand draws. Result thickness/sandDraws=0. Private
floorOnlyColumn needs only stateCount and input/floor tokens; facts/material/
temperature metadata unused. Validates all input tokens and insufficientheight
before publication. Entirechunk atomicity/layout/order unchanged. The controlled
256-column fixture now cycles NONE/default/swamp/frozen and verifies full MT
and expected floor writes; NONE contexts deliberately have NULL facts.
Other existing late-error rollback cases remain. Nativeproof: driverrawdraw
32451a4, mask32451a9, floor2+32451ae/write32451d5; componentgetter3245303,
NULLbranch324530b skipsvirtualcolumn3245318 directly to324531b. Older notes
calling NONE unsupported are superseded. This models componentabsence, not
the separate biomelegacy flag branch32452e5.
Fresh GCC26/26 (17.75s), optimized Zig26/26 (6.09s); audit132anchors +ten
floatconstants/twovtables passes. All sessions terminal; no game code executed.

LATEST SEED EVIDENCE: assignment2a4a010 transfers both base+550 andoverride
+590 maps via1e45380 calls2a4a397/2a4a3af (sameaddress guard). Whether helper
moves/copies individual values remains to inspect; do not describe as a simple
scalar seed assignment. Persisted loader2a4d120 reads StorageVersion key43ac018
intoobject+380. It looks up RandomSeed key43ac040 via1ea9940 at2a4d212;
helper checksNBTtagid4 at1ea99cd (Long). Value+8 loaded64-bit at2a4d21c,
missing/wrongtype ->0. IfStorageVersion<9, signextendslow32 at2a4d22f;
otherwise preserves64-bit. Calls base seed setter2a4f150 at2a4d238. Serialization
2a4bd50 selects effective mapseed and writes RandomSeed via1ea8fc0 at2a4be15.
NBT loadcallers15a1d53 and2aad66a (2aad1e0), whose callers1d4d88c/2aade50
are next bridge candidates for actual storage loader virtual28 used bysetup.
Scratch TEMP cubiomes-leveldata-nbt-loader.asm captures2aad1e0. No blanket
worldseed derivation API added: explicit overrides/context and loader wiring
still need proof. StorageVersion gate does not alterlow32 ultimately passed
to frozen setup, but it matters for fullmetadata semantics.

NEXT: trace actual loader virtual28/context using these candidates if closing
seed integration, or implement remaining specialized builders (End/Nether/
capped/Mesa) from their pinned vtables. Provider/sharedMT/features/population/
structures and independentfullgameparity remain incomplete. Preserve all saved
uncommitted/untracked source/tests/tables/docs. Full goal remains active.

LATEST RESEARCH (no C changes this turn): seed receiver is setup object RCX
savedR14 at2b6a281; its configuration holder isR14+250 (R12 set2b6b48f),
not the earlier unrelated R12 function argument. Seed call2b6b643 dereferences
holder[0] at2b6b62e, else uses inlineholder+8 at2b6b637. Setup first either
installs supplied R9 pointer fromstack70 intoholder at2b6b4a0, or asks virtual
method atobject+238 vtable28 to load intoholder2b6b4d0; if unavailable/fails,
constructs settings via2a48b70 at2b6b528 and assigns via2a4a010 at2b6b53f.
That constructor savesincomingRDXinRSI at2a48ba3, loads64-bit[RSI] at2a48f24,
and calls base seed setter2a4f150 at2a48f2a. Setter writes thisvalue withtag7
to map+550 underkeyseed. Complete tag7 case2a4f2d5..2f7 now audited.

Accessor semantics: map+590 overrides map+550. It searches overridefirst,
falls back tobase ONLY ifkey absent; wrongtyped existingoverride returnszero
(does NOT fallback). Existingtag7 value copied64-bit, missing/wrongtypezero;
builder caller truncateslow32 as previously traced. Configuration factory
source first64-bit field is now traced, but loadedworld/explicitoverride and
ultimate worldsettings seed provenance remain open. Do not collapse allpaths
into a blanket low32(worldSeed) promise. Frozen audit adds24 anchors for holder,
constructor/setter and map precedence; run it against pinned client.
Reproducible TEMP captures: cubiomes-biome-setup-seed.asm (2b6a240),
cubiomes-level-settings-init.asm (2a48b70), UTF16 PowerShell redirects.
NEXT inspect assignment2a4a010/copy and loader virtual28 at2b6b4d0, plus
settings seed writers; or continue remaining builders without assuming seed.

LATEST: `getBedrockSurfaceTypeFactsModel` now supports packed_ice handle53fdf40,
materialkind20/variant0/aboveGapFlag0. Strict state API supports{} and rejects
unverified properties; dense registry binder accepts it. Snow was ALREADY
supported (kind22), contrary to earlier pending-work notes. Tests extend the
existing27-state registry with packedIce at token27, checking snow/floor/global
bindings unchanged plus property-error atomicity. Native material audit now190
instruction checks/22 material slots passes. Fresh GCC26/26 (10.93s), optimized
Zig26/26 (5.44s); all sessions terminal. No native game code executed.

Material proof: registration2c8c5a5 storesbooltrue atstack84;2c8c5b8 passes
address asr8 to2cdef20 at2c8c5cf. Wrapper savesr8inr15 at2cdef4a,
loadsbyteintor9 at2cdf008 and calls2e07080 at2cdf016. That copiesbooltoEDI
at2e07099;2e070b1 chooses slotbool+19=20;2e070c5 loads material,2e070c9
passesr9 toparent2d519a0 at2e070d5. Existing material table audit proves
slot20kind20/flag0. Snow slot22 via2cdf5f2/+b0 is already covered.

Seed provenance advanced: only direct caller309f110 of30aa6d0 saves incoming
r8d atstack28 (309f135), then calls30aa6d0 at309f173. Only direct caller
2b6b655 loads r8d from[rax] at2b6b648 after2a4efe0 call2b6b643.
Accessor2a4efe0 searches two maps at object+590/+550 with key4de6d70;
key is preinitialized static hashed-name with inline string `seed` at4de6d78
(NOT a runtime-zero global; destructor3fae150 was not initializer). It returns
the full64-bit payload only if varianttag+20==7; otherwise returnszero. Caller
explicitly truncateslow32 for builder setup. Audit now includes this call chain
and seed literal. Need trace r12/LevelData context in caller2b6a240, establish
which seed map entry is supplied and writers/overrides, before claiming exact
world-seed-to-setup-seed integration. Prior note saying scalar accessor unknown
is superseded. Next inspect setup2b6a240 register provenance, then remaining
builders/provider/sharedMT/features/population/structures/fullgameparity.

LATEST: added `BedrockFrozenSurfaceChunkInput` (initialized frozen noise,
temperature parameters[Z*16+X], packedIce/snow tokens) and additive
`applyBedrockSurfaceChunkWithFrozenModel`. Shared private surfaceChunk dispatches
DEFAULT/SWAMP/FROZEN_OCEAN, preserving Xouter/Zinner, block(X*16+Z)*height+Y,
metadataZ*16+X and whole-chunk output/RNG/results atomicity. Old default and
default/swamp APIs retain prior behavior (frozen remains UNSUPPORTED there).
New API requires frozen input and fixed noise for frozen columns; frozen input
may be NULL when none exist. No inferred provider metadata or setup seed.

New256-column controlled fixture alternates all three kinds, empty default
scans, zero surface noise, solid above floor. Hand-built expected block buffers
and fullMT model initialfloor plus frozen bounded4/bounded10/everyvisited
bounded5/defaultfloat, verifying stop at outer floor and native layouts/order.
Final-column invalid default global and invalid frozen temperature, absent
frozen inputs and unsupported Mesa preserve entire blocks/RNG/results.
Existing independent sampled/seeded/shape fixtures cover nonzero frozen effects
separately; this mixed fixture is not an independent game chunk comparison.
Fresh GCC26/26 (11.73s), optimized Zig26/26 pass. All processes terminal.

NEXT: close named packed_ice/snow registry material facts/binding support.
PackedIce constructor2cdef20 (call2c8c5cf); snow constructor2cdf4e0
(call2c81b4a). Trace actual material to parent, not hashed-name copy helper.
Complete remaining state/handle provenance anchors, then seed context callers
for30aa6d0 (incomingRDX+8 loaded as setup seed). Continue other specialized
builders/provider/exact sharedMT/features/population/structures/fullgameparity.
All files saved locally uncommitted, many essential files untracked. Older
chunkdispatch-pending entries below are superseded; full goal remains active.

LATEST: `applyBedrockSampledFrozenSurfaceColumnModel` added. Takes initialized
frozen state, fixed biome-temperature state, explicit BedrockBiomeTemperatureParameters
(vanilla metadata API can supply these), world block XZ, context and registry
tokens. Samples temperature at Y=context.seaLevel, first noise at integerXZ
converted float32 then*.1, conditional second noise at*.9765624403953552
(bits3f79ffff) only if first and abs(surfaceNoise)>1.8. Calls seeded frozen
pipeline and keeps default context.cold unchanged. Validates world border,
signed-short sea and finite surface noise; no output/RNG/result publication
before successful composition. Does not establish frozen setup seed provenance.

NumPy `bedrock_frozen_noise_export.py` now adds36 scaled coordinate samples
(six seeds times six integerXZ pairs: zero, negative, border, >2^24 etc).
Tests compare sampled wrapper blocks, fullMT and result fields against explicit
seeded composition fed these independent first/second samples and temperature0
(base0, modifieroff atsea20). This is a composition test, not independent full
game parity or a new frozen-modifier temperature oracle; existing temperature
fixtures cover that kernel separately. Out-of-border error preserves outputs;
test confirms context.cold retained. Fresh GCC26/26 pass (17.10s); fresh Zig
run completed successfully (see latest terminal output/LastTest.log). All
processes terminal. Work remains locally saved/uncommitted/untracked.

NEXT: extend mixed chunk dispatch to DEFAULT/SWAMP/FROZEN with explicit frozen
noise state, per-column temperature parameters and packedIce/snow tokens;
preserve old API and whole-chunk atomicity/layout/ordering. Add mixed controlled
fixtures and late-error rollback. Need native packedIce/snow material facts for
named registry binding, exact setup seed provenance and independent fullgame
parity. Older notes saying sampled wrapper is pending are superseded.

LATEST: added `applyBedrockSeededFrozenSurfaceColumnModel` with explicit raw
first/second noises, temperature-at-sea and packedIce/snow/floor tokens. Shared
private seededSurfaceColumn now accepts optional FrozenSurfaceInput: localMT
-> outer raw floor draw -> floor placement -> frozen prepass -> default float
thickness -> default replacement/conditional sand draws -> atomic publication.
Existing default/swamp APIs pass NULL; old fixtures unchanged.
Default cold flag remains explicit in context and is NOT overwritten using the
frozen shape temperature (native calls evaluate different positions).

Exporter `tests/bedrock_frozen_column_export.py` now also writes
`bedrock_seeded_frozen_column_fixtures.h`:40 independent NumPy block/RNG
fixtures, comparing64 blocks, floorDepth, thickness, zero sandDraws and next4
raw MT words. They intentionally use an empty default scan to isolate outer
floor-before-frozen-before-default-draw order; default material/sand behavior
is covered by existing separate fixtures, not claimed as a new full frozen
game comparison. NaN injected after local floor draw preserves blocks/RNG/
result. Both seeded and direct prepass fixtures pass. Fresh GCC26/26 (16.72s)
and optimized Zig26/26 (5.44s). All sessions terminal, changes uncommitted.

NEXT: sampled frozen column wrapper using initialized frozen state and fixed
biome temperature state; integerXZ->float32, firstscale.1f, secondscale
bits3f79ffff; evaluate shape temperature at Y=context.seaLevel. Keep default
context.cold separately resolved by its driver contract. Add independent scaled
sample/composition fixtures, then mixed default/swamp/frozen chunkdispatch.
World-seed provenance, packedIce/snow named material facts and fullgameparity
remain open. Prior instructions below to implement seeded composition are done.

LATEST: `applyBedrockFrozenSurfacePrepassModel` now implements shape arithmetic
and native downward replacement/RNG scan with explicit first/second noise,
surface noise, temperature-at-sea, floor/packedIce/snow registry tokens and
positioned RNG. It does NOT place the outer driver's initial floor or run the
default tail. Validates all tokens/inputs before any publication; temporary
blocks/local MT preserve output/RNG on error; output may alias input.
`tests/bedrock_frozen_column_export.py` independently generates40 NumPy MT/
float32 fixtures (five seeds, two sea levels, four shape/temperature inputs),
checking all64 blocks and next four raw MT words. Tests also cover in-place
output, invalid token/NaN rollback, hand-checked no-shape bounded5 floor writes
and top-bedrock early exit with full MT state comparison.
Fresh GCC and optimized Zig each26/26 pass after latest tests (Zig5.42s).
All sessions terminal. Still no full frozen seeded-column or chunk dispatch.

Next extend shared seededSurfaceColumn with frozen prepass AFTER outer floor
and BEFORE default float/sand draws; sample noise with exact native scales,
sample temperature at sea, and add independent composition/order fixtures.
Then extend chunkdispatch with explicit per-column frozen inputs and registry
binding facts. Do not call the public seeded default wrapper after the prepass:
it would place/draw the outer floor in the wrong order.
Seed trace: setup virtual8 call30aa813 loads r8d from[r15+8] at30aa80c;
r15 is incoming RDX saved30aa6f9 in selection30aa6d0. Trace callers/that context
before asserting worldseed provenance. Prior next-task notes below superseded.

LATEST IMPLEMENTATION: added `BedrockFrozenSurfaceNoise`,
`initBedrockFrozenSurfaceNoiseModel(release,uint32 seed,*output)` and
`sampleBedrockFrozenSurfaceNoiseModel(release,*state,group,floatX,floatZ,*out)`.
Separate five-record state initializes all records from ONE MT stream; group0
samples records0..3, group1 record4. Coordinates are raw caller-scaled simplex
coordinates, finite +/-30000000. Seed remains explicit setup input, not yet
claimed to be a particular world-seed derivation. Output is atomic and may alias
state for sampling. Shared private record initialization and simplex sampling
also serve temperature APIs, with prior fixtures unchanged.

Independent NumPy exporter `tests/bedrock_frozen_noise_export.py` writes
`bedrock_frozen_noise_fixtures.h`: six state hashes (seeds0,1,42,2345,80000000,
ffffffff), 84 exact float samples, negative/border/>2^24/fractional coordinates.
`tests/bedrock_blending.c` checks them plus invalid group/NaN/init rollback.
Fresh GCC26/26 pass (15.06s), optimized Zig26/26 pass (4.49s); all sessions
terminal. No game code executed. No frozen column/prepass/chunk dispatch yet.

Block identity evidence: packed_ice literal42c9dc8 loads70c416, hash stores
4e29ac0 at70c465; constructor2c8c5c8 uses hash, assigns handle53fdf40 at
2c8c6ce. State initialization2c6ebff uses handle, calls2d56a10 at2c6ec16,
stores global53cfe08 at2c6ec1f. Snow literal42cb170 loads710fea, hashes into
4e2bad0 at711025; constructor2c81b43 uses hash, handle assignment is2c81c49
to53fdc08. State load fromhandle at2c6dcbf (aligned start), default+2b8 at
2c6dcdb, stored53d10c0 at2c6dce2. Add remaining handle/load anchors when
finishing provenance audit; byte windows beginning2c6dcc0 were misaligned.
Next trace incoming seed at30aa813, implement sampled shape/prepass and seeded
column with exact conditional MT draws, floor/default ordering, registry binding
and atomic fixtures. Do not guess packed_ice/snow material facts from names.
Historical descriptions below saying no frozen noise implementation are superseded.

Resumed research on 2026-11-21. Added read-only
`tests/bedrock_frozen_surface_audit.py`; run with `--exe` and the pinned client
path described below. Initial run passed 54 column instruction anchors, ten
exact float constants and two vtable slots. Ten further setup anchors now
verify four/one octave counts, mode0 calls and builder+8/+10 ownership stores.
No C implementation changes yet; the previous C build/test baseline remains.

Decoded constants (RVA -> float): 4408bf0=.1, 44094c8=1.8,
4409108=0.9765624403953552 (bits3f79ffff, NOT .9765625), 4409a58=40,
440904c=.8, 4409974=14, 440a02c=-2, 44098dc=7,
44089f0=.01, 4408c88=.15. Exact float bits are in the audit.
Thus amplitude=min(ceil(abs(second)*40)+14, first^2*.8), minus2 when
temperature>.1; upper=sea+1+amplitude, lower=sea+1-amplitude-7.
This shape is computed only when min(first,abs(surfaceNoise))>1.8.

Remaining column control flow is now decoded (identities partly unresolved):
bounded4+2 is snow count limit; bounded10+sea+18 is snow Y threshold.
Scan height-1 down to0. Encountering type handle53fd998 (known bedrock)
immediately exits to default tail, before that layer's bounded5 draw.
For materialkind0, strict int-truncated lower<Y<upper and randomFloat>.01
select global53cfe08. Otherwise materialkind5 can select the same global if
strict bounds, Y<sea, lower!=0 and randomFloat>.15. Float draws happen only
after those predicates pass. The replacement updates local current-state RSI.
Every visited non-bedrock layer then draws bounded5, even if no replacement.
If Y<=draw, overwrite with global53d10b8 (known floor placement global).
Otherwise, if the current state's type equals handle53fdf40, snowCount<=limit
(comparison is > to skip, so inclusive!), and Y>snowYThreshold, overwrite with
global53d10c0 and increment snowCount. Replacements use X/Z/Y buffer layout.
Tail32255ae jumps309bd50 (default driver). Next resolve53cfe08/53fdf40/
53d10c0 identities/default-state relationships and trace exact setup seed;
then implement frozen noise/state and column composition with independent
float/RNG/block fixtures. The old pending-scan description below is superseded.

Only static research has started; there is no frozen-ocean implementation or
production frozen model yet. Native vtable 522ce78 has setup 32255c0 and column
3225220. Reproducible disassembly scratch files are in TEMP:
`cubiomes-frozen-ocean-setup.asm` and `cubiomes-frozen-ocean-column.asm`
(PowerShell redirects are UTF-16). These scratch files are not durable
repository artifacts; reproduce them with the pinned probe below if missing.

Setup accepts incoming r8d as a 32-bit seed (saved at 32255e5); its exact caller
and seed provenance still need tracing. It initializes one local MT engine at
3225652, constructs a four-octave object via 3050390 at 32256a7, then a
one-octave object via 3050390 at 3225745 using the SAME advanced MT stream.
Both constructors use mode 0. First object is builder+8, second builder+10;
confirm their stores in the capture before implementing. Setup finally calls
3261700 and default material setup 309cdb0. Likely next refactor: extract a
generic float 2D simplex sampler from the fixed five-record temperature state,
then initialize a separate seeded 4+1 frozen state. Do not reuse the fixed
temperature seeds for this builder.

Column constructs temperature position with Y=seaLevel at 322528a and calls
2fa1b90 at 322528f. This differs from the default driver Y=0-relative contract.
It samples four octaves at XZ*constant4408bf0 (call32252d1), then takes
min(sample, abs(context surfaceNoise+20)). If this exceeds constant44094c8,
it samples the second object at XZ*4409108 (call3225317), computes
ceil(abs(sample)*4409a58), and compares its sum with4409974 against
firstValue^2*440904c (the latter constant is .8). If temperature exceeds
4408bf0, it adds440a02c. Bounds are based on float(signed sea+1), with the
lower additionally subtracting44098dc. Decode the other constants and verify
all instruction/rounding order before coding. Bounds otherwise start at zero.
At32253ba it always draws bounded(4), adds2 at32253c1, then draws bounded(10)
at32253d1. The remaining scan, block globals, snow logic and default tail have
NOT been traced. Continue reading the full column capture from there.

After frozen: remaining builders, provider/biome integration, exact pre-surface
shared MT positioning, features/population/structures and independent full game
parity are still open. Earlier entries below and the plan/noise documents retain
the completed research, APIs, caveats, fixtures and reproduction procedures.

## Previous handoff: waterlily registry facts supported, 2026-11-20

Added minecraft:waterlily type facts (handle53fdd10, materialkind9,
variant0/aboveGapFlag0) to getBedrockSurfaceTypeFactsModel. Existing strict
state-facts API accepts default{} and rejects unverified properties, so dense
registry binder can now include waterlily without invented facts. Seven required
global bindings/floor contract unchanged; caller still supplies upperstate token.

Constructor material proof: hashed waterlily name4e2d390 invokes2ce82e0 at
2c84e35;2ce82e0 calls2ea5f20 at2ce83d7. Base2ea5f20 loads material vector
53effc8 and slot9 at2ea5f5a ([rcx+48]), passes materialinr9 at2ea5f5e to
parent2d75f60 at2ea5f6a. Existing material table audit establishes slot9kind9,
aboveGapFlag0. Short fallback path calls2c57370 if table undersized; intended
fully initialized table uses slot9. Captures TEMP cubiomes-waterlily-material-ctor.asm
and cubiomes-waterlily-base-ctor.asm preserve research; reproduce statically.

Native builder audit86 instruction anchors plusnames/asset hooks passes.
Tests check default waterlily facts and invalid properties output atomicity.
Fresh GCC26/26 and optimized Zig26/26 pass. All sessions terminal/no processes.
All source/tests/docs saved uncommitted, essential untracked files preserved.

Next implement mixed default/swamp chunkdispatch using explicit builder kinds
and initialized fixednoise, preserving Xouter/Zinner stream order, native
X/Z/Y blocks versusZ*16+X metadata, and entirechunk/RNG/results atomicity.
Reject remaining unsupported variants before publishing partial output. Extend
controlled fixtures to exercise mixedcolumns and lateerror rollback. Later
frozen/Mesa/capped/Nether/End builders, provider/sharedMTposition/features/
population/structures and independentfullgameparity remain incomplete.

## Previous handoff: sampled swamp column and waterlily identity, 2026-11-20

Added sampleBedrockSwampSurfaceNoiseModel and
applyBedrockSampledSwampSurfaceColumnModel. Sampler uses initialized fixed
temperature-noise record4/group2(seed2345,oneoctave), integerXZ->float32->*.25.
Worldborderbounds+/-30000000; errors atomic. Sampled wrapper joins this noise
to positioned seeded floor/pre-pass/default stages. Explicit noise wrapper
remains available. No chunkdispatch yet; context/registry/upperstate explicit.

Verified global53d0520 identity is minecraft:waterlily. Chain: literal42cbed0
loaded714a66, hashed-name4e2d390 stored714ab5; constructor uses4e2d390 at
2c84e2e (legacyid111 at2c84e1b), downstream constructor2d57cf0 at2c84f0a,
handle53fdd10 bound2c84f2f/36. Defaultstate+2b8 fromhandle53fdd10 loaded
2c6e1df/1fb, stored53d0520 at2c6e202. Builder audit now82anchors plus component
names/asset slots/waterlily literal passes. Earlier candidate3dac110 is a
hashed-name destructor, not initializer; actual hash initializer is714ab5.
Waterlily material facts/strict named registry binder support still pending;
upperstate token stays explicit, no guessed materialkind in production.

Tests: six floatbits generated independently with existing NumPy simplex oracle
(seed2345record4, XZ*.25): zero,negative,worldborder,above2^24,positive cases.
Six sampled-composition cases hand-check water/no-op and exact two MTdraws.
Invalidworldborder sampler preserves output. Existing.12/prepass/seeded/default
fixtures all run. Fresh GCC26/26 and optimized Zig26/26 pass. Allsessions
terminal, no liveprocesses. All files saved/uncommitted/untracked additions
must be preserved. Scratch cubiomes-waterlily-ctor.asm is helper2d57cf0 only;
full provenance addresses above are authoritative and reproducible statically.

Next extend named waterlily registry facts/binding after materialkind audit,
then chunk builder dispatch for default/swamp with full atomicity and explicit
unsupported handling for remaining variants. Frozen/Mesa/capped/Nether/End,
provider/exactpre-surfaceMT/features/population/structures/gameparity remain.

## Previous handoff: seeded swamp column composition, 2026-11-20

Added applyBedrockSeededSwampSurfaceColumnModel with explicit swampNoise and
upper global token. Refactored seeded default implementation into shared private
seededSurfaceColumn: local MT copy -> floor raw draw -> allocate/copy/place
floor -> optional swamp pre-pass -> default float/thickness -> trial bounded4
draws -> default replacement -> publish blocks/RNG/result only on success.
Default public API delegates with swamp disabled; existing independent seeded
default and chunk fixture results remain unchanged. Allocation/error timing can
differ from client but observable successful draw/block order is preserved.

Tests hand-check an empty default scan so swamp/floor effects are isolated:
sea-1 hit above floor gets water+upper; hit atY1 is removed by floor placement
before swamp scan (would differ with reversed stage order). Both consume exact
one raw+one float MTdraw and no sand draws; full MT states compared. NaN
swampNoise error preserves output, RNG and randomResult after local floor draw.
Existing pre-pass branches and default sand/conditionaldraw fixtures still run.
Fresh GCC26/26 and optimized Zig26/26 pass. Sessions terminal/no live processes.
All work saved/uncommitted; preserve untracked additions.

Next close upper global53d0520/handle53fdd10 named binding provenance and
connect fixed simplex noise sampling (existing record4/group2, XZ*.25) to
swamp wrapper/chunk dispatch. Explicit-noise seeded composition is now present
but not automatic full swamp chunk generation. Specialized frozen/Mesa/capped/
Nether/End implementations, provider/fullsharedMTstate, features/population/
structures and independent game parity remain required. Native builder audit
still75anchors from prior research; no audit changes this turn.

## Previous handoff: swamp pre-pass implemented, 2026-11-20

Added applyBedrockSwampSurfacePrepassModel in bedrock_noise.c/.h. Inputs:
explicit column context/registry, isolated column, sampled swamp noise, token
for upper global53d0520. It validates all tokens and finite noise before any
write; scans downward for first materialKind0 only when noise>0; requires
hitY==signed16sea-1 and block type!=53fd9a8; writes context water token and,
if noise<float.12, upper token atY+1. No RNG use. Atomic errors, in-place
column supported. Required upper write past isolated column returns invalid
instead of emulating native cross-column/OOB access. Height1..32768, seaint16.
This is the pre-pass ONLY, not a completed swamp builder composition.

Tests hand-check native branch outcomes: water+upper, exact.12 wateronly,
zero/negative/-0 no-op, topkind0 prevents reaching lower sea-1, water-type
exclusion even with synthetickind0, upperout-of-rangeatomicity, invalidlate
token/NaNatomicity, and in-place mutation. Fresh GCC and optimized Zig each
26/26 pass. All sessions terminal/no live processes. No nativeaudit edits this
turn; latest builderaudit75 anchors remains preceding research checkpoint.

Existing surface facts audit identifies native air materialkind0, consistent
with current registry model. Preserved decoded branch despite unusual behavior;
no substitution from Java. Seed2345/oneoctave noise equals initialized temperature
noise record4 (group2), sampleatfloat32(X/Z)*.25. Composition still pending.

Upper global identity tracing progressed:53d0520 defaults fromhandle53fdd10,
constructor registers handle at2c84f2f/2c84f36 after2d57cf0 at2c84f0a.
Need trace earlier hashed-name argument to2d57cf0 before declaring waterlily
identity or adding named-state binder support. Short disassembly2c84ed0 starts
inside a prior instruction; discard first partial bytes, use aligned addresses.
Pre-pass API keeps upper token explicit until registry provenance is proved.

Next close upper global name/type provenance, sample fixed swamp noise via
existing state, and compose seeded swamp column preserving floor BEFORE
pre-pass, then default float/sand draws. Existing seeded default wrapper draws
floor raw then float before block mutation; refactor common internal stage if
needed, preserving all error atomicity/output/RNG tests. Broader specialized
builders/provider/sharedMT/features/population/gameparity remain incomplete.
All source/tests/docs saved uncommitted; preserve untracked additions.

## Previous handoff: swamp builder transcription research, 2026-11-20

Decoded swamp vtable522cec0: destructor3263140, setup32257f0, column32258c0.
Setup32257f0 gets component store through3261700, invokes309cdb0, allocates
0x28 octave-noise object, constructs3050290(seed0x929=2345,count1) at3225859,
stores owned pointer atbuilder+8. Same seed/count/mode as existing fixed biome
modifierB record4: reuse verified float simplex kernel/state rather than Java
double noise. No worldseed or shared surface MT consumption in this setup.

Column32258c0 gets positionX/Z from context+18, converts integer->float32,
multiplies constant4408d44=.25, calls30504a0 at32258fd. If noise<=0, tails
directly309bd50 default at322596e. Else scans Y=bufferheight-1 down to0,
using native(X*width+Z)*height+Y indexing. Native stops on materialkind==0
(cmp3225950, je3225953), NOT the Java algorithm's presumed first non-air.
Existing facts identify air as kind0; verify/preserve native branch before
deciding whether this apparent unusual behavior reflects a native quirk or
another context assumption. Do not silently replace with Java swamp logic.

On hit: only if Y==signed16(contextsea)-1 (3225973..597b) continue. If block
type object equals native water globalhandle53fd9a8, skip. Otherwise replace
with default water state53d1070 at322599c. If noise<float.12 (bitsconstant
4408c3c=.11999999731779099), also write globalstate53d0520 atY+1 via32259c0.
Then always tail309bd50. No random draws in swamp pre-pass. Driver bedrock
floor occurs before builder dispatch; combined seeded wrapper must place floor
BEFORE swamp pre-pass, but default float/sand draws AFTER it. Don't naively
call existing seeded default wrapper before/after whole swamp pass without
preserving this ordering and error atomicity.

Global53d0520 is loaded fromhandle53fdd10 defaultstate+2b8 at2c6e1df..e202;
name not yet proved (likely waterlily but DO NOT assert until descriptor/
constructor mapping checked). Read-only MOV/LEA refs include2adb696,2aecb75,
2afac9a,2c6e202,2c74710,2ecedc6/ee1c,32259a6,32fc22e/260. Scratch raw
objdump starting2c6e1d0 began mid-instruction; discard garbage before2c6e1df.
Next identify handle53fdd10 name, verify materialkind0 identity, implement
exact pre-pass with explicit/seeded noise and independent branch fixtures,
then compose with default stage in native RNG order. Sample0.25 points with
existing record4; initialized state is already independently verified.

Builder native audit now75 anchors/6names/2asset slots passes. No C changes
or new builds this research step; latest GCC/Zig26/26 are previous checkpoint.
No live processes; all work saved/uncommitted. TEMP captures
cubiomes-swamp-column.asm and existing probe reproduction support continuation.
Full specialized builders/provider/RNG/features/population/gameparity incomplete.

## Previous handoff: all-biome surface asset mask lookup, 2026-11-20

Added getBedrockSurfaceAssetComponentsModel and generated84-row table
tables/bedrock_surface_builder_assets_1_18_30.h. New exporter
tests/bedrock_surface_builder_assets_export.py maps only proved schema-created
component contributions, writes per-file SHA256 manifest, supports --check.
Lookup accepts bare/minecraft: names, unknown=>UNSUPPORTED, invalid=>
INVALID_ARGUMENT, output atomic. It intentionally reports asset contributions;
caller must supply later registry additions/removals or inherited/custom pack
changes separately before resolving actual selection. No automatic full native
registry reconstruction claimed. Controlled terrain->surface fixture now checks
plains assetmask and resolves DEFAULT before invoking default builder.

Inventory:70 ordinarymask1,2cappedmask16,2frozenmask5,6Mesamask65,
2swampmask3,1Endmask32,1legacy_frozen_oceanmask0. Notably hell/crimson_forest/
warped_forest have ordinaryparameters in these installed definition assets,
not minecraft:nether_surface; do not infer flags just from dimension/name.

Regenerate/check (add --check to validate without writing):

```powershell
python -B tests/bedrock_surface_builder_assets_export.py --biomes "$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/data/definitions/biomes" --table tables/bedrock_surface_builder_assets_1_18_30.h --manifest tests/bedrock_surface_builder_assets_manifest.json
```

Read-only --check passes for all84rows/hashes. Tests cover11 named cases across
allfamilies, namespace, zero-mask legacy, Nether names withordinarymask,
unsupported/invalidoutputatomicity and controlledfixtureselection. Fresh GCC
and optimized Zig each26/26 pass. All sessions terminal; no live processes.
All work saved/uncommitted, including essential untracked tables/scripts/docs.

Whole-PE immediate-key candidate inventory found no obvious extra nativeflag
writers outside decoded schemas/predicates/descriptors: swampkey only325d250/
3271480/32765a0/3277330; frozenonly325d4a0/3271700/3276620/3277210;
Netheronly325d860/3271980/32770f0; Endonly325da80/3271c10/3276fd0.
Data-key candidates3051680/3055c10/3261700/326ed30 plusprioritypredicates;
Mesa3254ba0/3262f80/326f470/3271e20; capped30a5ea0/30a9c90/326f940/3271b90.
This scan is candidate evidence only (inline writes/storepointer reuse can evade
key scans), so final lifecycle parity remains open. Direct326ed30 callers are
only decodedordinary/swamp/frozen/Mesainit hooks;326f470 onlyMesa hook.

Next implement specialized builders starting with swamp522cec0 (inspect
virtual8setup/virtual10column) and frozen522ce78, preserving their noise/RNG
and shareddefaultcalls. Also confirm cappedfinalvtable520ba60 and actual
provider/completepre-surfaceMTconsumption. Features/population/structures and
independentfullgameparity remain required. Prior native builderaudit62anchors
still latest; no nativeaudit edits this step.

## Previous handoff: remaining asset hooks and shared-data creation proved, 2026-11-20

Confirmed326ed30 is get-or-emplace for DataDrivenBiomeSurface(cc1bb777):
presence3271400 at326ed4e, key326ed55, absent ->store32617b0 at326ed61 ->
insert326a140 at326ed72; present returns existing0x238-byte entry. No reset
of existing entry proved here. Helper3268720 separately inserts flag739fc726
if missing (presence3276390, store326edd0, d68eb0 at3268772); this flag is
NOT the swamp flag and is not one of seven builder-selection mask bits.

Mapped all remaining asset pre-parse callbacks by decoding actual factory
vtable stores, slot10, and leaf tailjump (not just matching asset names):

| Schema | Factory vtable | Slot10 target | Initialization action |
| --- | --- | --- | --- |
| ordinary325cd70 | 522aba0 | 3273520 | calls326ed30 at3273554 |
| Mesa325d550 | 522b3e0 | 3273040 | data326ed30 at3273071, commonflag3268720 at3273079, Mesa get/emplace326f470 at327308d |
| Nether325d6f0 | 522b470 | 3272ef0 ->325d860 | inserts flag3eb05142 via326f6c0/d68eb0 at325d8db |
| End325d910 | 522b260 | 3272db0 ->325da80 | inserts flag74d535bc via326f800/d68eb0 at325dafb |
| capped325db30 | 522b2f0 | 3272c80 | attributes get/emplace326f940 at3272cb4 |

Swamp/frozen hooks proved in prior handoff. Mesa326f470 uses ba1c1080;
absent branch gets store326f570 then inserts32666a0 at326f54d; present returns
existing0xe8-byte attributes. Capped326f940 checks3271b90, key6e431639 at
326f965, creates missing attributes via its absent branch, existing records
stride0x50. These verify asset contribution mapping:
surface_parameters=>DATA; swamp_surface=>DATA|SWAMP;
frozen_ocean_surface=>DATA|FROZEN; mesa_surface=>DATA|MESA;
nether_surface=>NETHER; the_end_surface=>END; capped_surface=>CAPPED.
This is schema-created presence, not yet proof of final vanilla registry after
all hardcoded setup/overrides. In particular do not assume an asset with no
surface component can never receive one later.

Next generate/inspect all84 asset component masks with provenance, audit any
later native component additions relevant to those biomes, and connect lookup
to resolver. Specialized block algorithms remain missing. Surface builder
audit now62 instruction anchors/6names/2callbackslots passes. No C changes or
builds this step; prior fresh GCC/Zig26/26 remain latest. No live processes.
All work saved/uncommitted, including untracked files. TEMP captures
cubiomes-surface-data-emplace.asm, cubiomes-capped-attributes-emplace.asm,
cubiomes-mesa-attributes-emplace.asm can be recreated with native probe.

## Previous handoff: swamp/frozen asset initialization hooks, 2026-11-20

Located named asset registration in321d530:

| Asset component | Literal RVA | Registration call | Schema function |
| --- | --- | --- | --- |
| minecraft:surface_parameters | 43d4cd8 | 321d8f0 | 325cd70 |
| minecraft:swamp_surface | 43d4e10 | 321da80 | 325d0b0 |
| minecraft:frozen_ocean_surface | 43d4e28 | 321db48 | 325d300 |
| minecraft:mesa_surface | 43d4e48 | 321dc10 | 325d550 |
| minecraft:nether_surface | 43d4e60 | 321dcd8 | 325d6f0 |
| minecraft:the_end_surface | 43d4d88 | 321dda0 | 325d910 |
| minecraft:capped_surface | 43d4da8 | 321de68 | 325db30 |

Swamp325d0b0 passes factory hook vtable522aa80 into3268010 at325d109;
schema constructor3279c90 captures factory callback into schema+1e0 storage,
whose pointer+38 is+218. Object parser1021b10 invokes schema+218 virtual10
before member parsing (1021b4d..5c). Slot522aa90 ->leaf32732e0 ->325d250.
That pre-parse hook gets biome context+40, registry+108, calls326ed30 at325d28a
and3268720 at325d292 (shared data preparation, inspect internals next), checks
swamp flag via32765a0 at325d2ac; if absent gets storeaf74f6ba through326f1f0
and inserts throughd68eb0 at325d2df. This proves swamp flag insertion path.

Frozen325d300 analog: factory hookvtable522ab10, slot522ab20 ->3273190
tailjump325d4a0. Shared preparation326ed30 at325d4da and3268720 at325d4e2;
checks frozen flag3276620 at325d4fc; absent ->store2bd0e1ea via326f330,
insertiond68eb0 at325d52f. Thus specialized flags are installed by pre-parse
hooks, not inferred from material fields or temperatures.

Post-parse hook registration uses1021690 to store callable atschema+160/+198.
Swamp post vtable522aab0/slot522aac0 ->3273240 only performs lookups/checks
(3051680 data,3276390 key739fc726,32765a0 swamp). Do NOT call3276390 or
32765a0 emplace routines: both are presence checks. TEMP file named
cubiomes-swamp-flag-emplace.asm actually holds32765a0 and is misleading;
cubiomes-swamp-flag-create.asm holds3276390 and is also a check. Actual flag
insertion is in325d250/325d4a0 above. Data getter3051680 is read-only and
returnsNULL when absent; creation must be established via326ed30/3268720.

Next inspect shared data preparation internals and remaining five schemas'
factory hooks, then derive installed vanilla component masks/lookup. Capped
constructor final vtable confirmation still open. New expanded builder audit
passes50 instruction anchors,6 component names,2 asset callback slots. No C
changes/builds this step; prior GCC/Zig26/26 remain latest. No live processes.
All work saved/uncommitted. Full support still incomplete.

## Previous handoff: component-based builder resolution implemented, 2026-11-20

Added BedrockSurfaceComponentMask, BedrockSurfaceBuilderKind,
resolveBedrockSurfaceBuilderModel and getBedrockMesaBuilderVersionModel.
Resolver scores the native seven ordered candidates from explicit presence:
default=data?1; swamp=data&&swamp?2; frozen=data&&frozen?2; Nether?1;
capped?1; End?1; Mesa=data&&mesa?2. Uses existing priority selector and
returns semantic builder kind rather than native pointer. Unknown mask bits,
invalid Mesa boolean/release/null output reject atomically. Component presence
is still explicit; no unproved asset-to-ECS inference or specialized block
placement claimed. Default-only path remains implemented separately.

Verified remaining component identities and native predicates:

| Predicate | Required component(s) | Type-name RVA |
| --- | --- | --- |
| 3271480 | cc1bb777 + af74f6ba (SwampBiomeSurface flag) | 43dba80 |
| 3271700 | cc1bb777 + 2bd0e1ea (OceanFrozenBiomeSurface flag) | 43dba00 |
| 3271980 | 3eb05142 (NetherBiomeSurface flag) | 43db990 |
| 3271b90 | 6e431639 (CappedSurfaceAttributes) | 43ca550 |
| 3271c10 | 74d535bc (TheEndBiomeSurface flag) | 43db920 |

Type descriptor functions3277330/3277210/32770f0/30a9c90/3276fd0 hold
names and keys respectively. Mesa gate321e0f0 compares fixed1.18.0 global
53dc270 (initializer258530 proven in earlier height research). Reinspected
bf03e0: genuine less-than, wildcard RHS greater; numeric comparison then
prerelease ordering. Gate accepts threshold equality or threshold<input,
wildcard input; nativeFlag70 rejects. It does NOT consult inputnativeFlag68
or substitute fallback! Thus zeroed actual version selects pre118 Mesa, unlike
getBedrockModernHeightPredicateModel's context fallback. Ordinary1.18.30
selects32530d0/vtable522cd48 (MESA_118); old/prerelease-threshold selects
3253210/vtable522cc70 (MESA_PRE_118). Do not reuse prior labels that called
522cc70 newer simply because it was inspected first.

Tests cover10 component sets incl prerequisites and all-flags tie order,
both Mesa variants, invalid masks/booleans atomicity, version1.18.30,
threshold prerelease, zeroed input, wildcard, rejectingflag70. First build
found prototype before version typedef; moved prototype after typedef, then
fresh GCC and optimized Zig both26/26 passed. Builder audit38 instruction
anchors/6 component names passes. All processes terminal; no live sessions.
All work uncommitted, preserve untracked additions.

Next prove installed asset component ->ECS presence mapping and add resolved
vanilla builder lookup, then specialized surface implementations. Inventory
order below remains valid with Mesa branch labels now resolved. Capped final
vtable520ba60 still needs constructor confirmation. Provider/sharedMT stage,
features/population/structures and independent fullgame parity remain required.

## Previous handoff: builder registration inventory and Mesa identity, 2026-11-20

Confirmed component key `ba1c1080` is `MesaSurfaceAttributes`: descriptor
3262f80 loads name43db7b0 at3262fac and stores key at3262fc1. Name bytes are
`struct MesaSurfaceAttributes>(void) noexcept`. Candidate522cc70/column3469af0
is therefore a Mesa builder, not the frozen-ocean builder. Its priority2
requires both DataDrivenBiomeSurface and MesaSurfaceAttributes.

Located registration owner321e0f0..321e19f. It appends six candidates in this
order, then chooses exactly one of two Mesa registrations through a version
gate. The ordered inventory below comes from decoded register functions;
component predicates except the default/Mesa pair remain to identify.

| Order | Registration | Priority callback | Predicate | Score when present | Builder vtable |
| --- | --- | --- | --- | --- | --- |
| 0 | 32529c0 | 325ef10 | 3271400 | 1 | 522cea8 |
| 1 | 3252ae0 | 325f100 | 3271480 | 2 | 522cec0 |
| 2 | 3252c00 | 325f130 | 3271700 | 2 | 522ce78 |
| 3 | 3252d20 | 325f160 | 3271980 | 1 | 522ce90 |
| 4 | 3252e40 | 325f190 | 3271b90 | 1 | 520ba60 (verify final constructor stores) |
| 5 | 3252fb0 | 325f1c0 | 3271c10 | 1 | 522ce60 |
| 6, branch A | 32530d0 | 325f1f0 | 3271e20 | 2 | 522cd48 |
| 6, branch B | 3253210 | 325f1f0 | 3271e20 | 2 | 522cc70 |

Call anchors321e100/108/110/118/120/128 establish first six ordering.
Gate321e12d..17f uses fixed version global53dc270 and its flags+68/+70,
input flags+69/+70, equalitybf07b0 and orderingbf03e0. Branch result1 tails
to32530d0 at321e18b; result0 tails to3253210 at321e19a. Do NOT assign
modern/legacy labels before proving threshold identity and comparison direction
for this exact gate (earlier height predicate research may help). Both Mesa
variants share priority callback but have distinct implementations/state.

Next inspect predicates3271480/3271700/3271980/3271b90/3271c10 for required
component keys, map names via descriptors, and decode Mesa version gate using
existing version model evidence. Then automatic candidate scoring/selection can
be implemented without guessing from JSON component names.

Read-only surface builder audit now passes27 instruction anchors plus Mesa
type name. No C changes or builds this step; previous fresh GCC/Zig26/26 remain
latest. No live processes. All work saved/uncommitted, including untracked files.
TEMP capture cubiomes-special-builder-register.asm holds3253210; registration
owner can be reproduced with native probe --function0x321e0f0. Full support
remains incomplete, including specialized builders, provider/RNG/features/parity.

## Previous handoff: surface builder priority selection implemented, 2026-11-20

Implemented selectBedrockSurfaceBuilderModel with opaque uint64builder identities
and already resolved uint32priorities. Native2fb5bc0 initializesnullwinner/score0,
selectsfirststrictlyhigherpositiveunsignedscore, then diagnosticpass only for
nonnullwinner; counts equal-topscore candidates ofdifferentidentity. Sameidentity
duplicates aren't conflicts; zero priorities don't select. Null candidate can
winpositivepriority and suppressdiagnostics, matchingnative. selectedIndexSIZE_MAX
ifnopositivepriority; localresult enablesatomicoutput/mayaliasinput. No callback
invocation/logging: priorities must be stable caller-resolved scores. Native
reinvokes some prioritycallbacks during diagnosticpass; thisAPI doesn't model
callback sideeffects. Generalcallback/registryresolution stillopen.

Tests: default1vspecialized2,firsttie,duplicateidentity,maximumunsignedscore,
nullpositivewinner,empty,inputerroratomicity. New pinnedread-only
tests/bedrock_surface_builder_audit.py passes18instructionanchors forunsigned
comparison/identityties/defaultandspecializedpresence. FreshGCC/Zig26/26each
pass; allsessions terminal/noliveprocesses. Allworkuncommitted.

Reinspectedpriorities: default325ef10 calls3271400=>boolscore1;3271400
requirescomponentkeycc1bb777(DataDrivenBiomeSurface). Candidatevtable522cea8.
Special325f1f0 calls3271e20=>score2; predicate3271e20 requiresBOTH
cc1bb777(checkfirst) AND ba1c1080(secondkeyat3271e96,storelookup3254c40).
Candidatevtable522cc70, column3469af0 registered3253210. DO NOT labelthis
candidatefrozen-ocean merelyfromspecialized status. Next identifyba1c1080
componenttypenameandregistration, inventoryallcandidatevectorregistration
order/callbacks,thenconnectactualassetcomponentpresence toselection.
Selection30aa6d0 storeswinnerat30aa7fc andinvokesvirtual8setup30aa813;
nullwinnerremovesSurfaceBuilderComponent through2fc2680/d888b0. Driverlater
invokesvirtual10column3245318. Candidatearraybiome+26a0recordsstride16.

TEMPcapturescubiomes-default-builder-presence.asm(3271400),
cubiomes-special-builder-presence.asm(3271e20). Recreatewithstaticprobe.
Specializedbuilders/provider/sharedMTproof/features/population/structures and
independentfullgameparity stillrequired. Controlledfixture stillplains/noise0/
skip77 and isnotgameparity. Priorcontexttemperaturehandoffbelowremainsvalid.

## Previous handoff: default surface temperature context integrated, 2026-11-20

Important correction to old notes: driver3244f90 temperature positionY is
chunkOriginY-minimumY, NOT height-map height-minimumY or scanStartY. Reads
full int32 chunk+64 at3245114, subtracts minimumY at3245125, stores XYZ.Y
stackd4 at3245132. XYZ pointerstackd0 stored buildercontext+18 at32452b6.
Default309bd50 passes that unchanged XYZ pointer to2fa1b90 at309c1b7/be.
Heightmap-derived value goes separate localcoordinateforbiomelookup atstackc2
and scan cap metadata, not temperature XYZ.Y. Constructor2b0ad20 reads signed
dimensionminimumY at2b0ad7e and stores fullint32 chunk+64 at2b0ad94, so ordinary
fresh chunk temperatureY is0. Relative sea uses WORD(worldsea-minY) at32450d9.
Thus normal modernminimumY=-64/sea63 uses Y0/sea127; no altitude subtraction
in this default-driver cold check. General temperature API still supports real
altitude queries elsewhere; do not globally remove its altitude logic.

Implemented configureBedrockSurfaceColumnTemperatureModel: named vanilla
sampling with int32-wrapped originY-minus-minimumY and signed16-wrapped sea
difference, atomically sets only context.cold/context.seaLevel. Does not select
builder or other metadata. Terrain->surface controlledfixture now initializes
fixed temperature noise and uses helper for all256plains columns. Surface,
storage/finalvolume hashes unchanged. Tests cover12origin/minimum combinations,
signed16sea extremes, preservation of othercontextfields and unknownbiome
atomicity; existing independent samplingfixtures still run. Fixed a test-local
declaration placement after first compiler attempt; fresh builds then passed.

Native metadata audit63anchors/3names/5slots passes. Fresh GCC26/26 and
optimized Zig26/26 pass. Sessions terminal; no liveprocesses. All work saved
uncommitted, preserve untracked sources/scripts/headers/docs. TEMP captures
cubiomes-default-surface-context.asm, cubiomes-surface-driver-current.asm,
cubiomes-chunk-origin-ctor.asm can be regenerated via pinned static probe.

Next actual provider/builders metadata and specialized builders; exact shared
pre-surface MT consumption still unproven. The controlledfixture remains
plains/default/noise0/skip77 and is NOT full-game chunk parity. Features,
population, structure parity and independent game observations remain required.

## Previous handoff: named vanilla biome temperature sampling, 2026-11-20

Added BedrockBiomeTemperatureParameters/getBedrockBiomeTemperatureParametersModel
and sampleBedrockVanillaBiomeTemperatureModel. Resolver combines84 explicit
asset temperatures with modeled native321ea50 modifier setup: frozen_ocean and
deep_frozen_ocean enabled, others disabled. Named sampler resolves metadata and
calls verified fixed-noise/temperature arithmetic. Bare/minecraft: names,
unknown=>UNSUPPORTED, invalid=>INVALID_ARGUMENT, errors preserve output.
This models installed vanilla definitions plus the decoded named setup; it
does not emulate arbitrary/custom/persisted registry state. Explicit metadata
sampler remains available for overrides. Full exhaustive inline registry writer
absence and all lifecycle permutations remain unproven; don't advertise this as
general registry reconstruction or full game parity.

Native321ea50 has direct setup callers313415c in3134150..313417c and31d5f28
in31d5ed0..31d62d5. First calls modifier setup then321fc10 then3222080;
second calls321fc10,3222080,321e1a0 before321ea50. Second uses world+2690
biome registry and then iterates registry via2fb0880 at31d5f4b. It is also
referenced by stored pointer52298b0. Do not assume identical ordering across
both setup paths. TEMP cubiomes-biome-final-setup.asm retains31d5ed0.

Tests verify6 named biome metadata cases (including river/legacy ocean not
getting frozen modifier),30 named-vs-explicit sampler integration cases at
negative, worldborder, above2^24 and altitude threshold coordinates, unsupported
and invalid output atomicity. Underlying independent1500 temperature/1275
simplex fixtures still run. Native metadata audit53 anchors/3names/5slots passes.
Fresh GCC and optimized Zig both26/26 pass. All build sessions terminal;
no live processes. All work uncommitted/untracked additions preserved.

Next integrate named sampler's cold result with surface context construction
using native caller positionY/relative sea basis (inspect309bd50/309c1c3),
then actual provider/builders metadata. Specialized frozen-ocean builder is
still distinct from its modifier; do not route it through default builder just
because named temperature now works. Broader sharedMT pre-surface position,
features/population, structure parity and independent full-game tests remain.

## Previous handoff: base temperature lookup implemented, 2026-11-20

Implemented getBedrockBiomeBaseTemperatureModel for84 explicit installed
vanilla definition climate temperatures. New generated table
tables/bedrock_biome_temperatures_1_18_30.h stores exact uint32 floatbits;
lookup accepts bare/minecraft: identifiers, unknown=>UNSUPPORTED, invalid
release/empty/null=>INVALID_ARGUMENT, errors preserve output. No inferred
temperature default for unknown biome and no inferred modifier flag. Scope is
installed asset values, not custom packs/persisted overrides. Regenerate via:

```powershell
python -B tests/bedrock_temperature_assets_probe.py --biomes "$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/data/definitions/biomes" --output tests/bedrock_temperature_assets_manifest.json --table tables/bedrock_biome_temperatures_1_18_30.h
```

Confirmed setter capture: float constructor2fd3490 setsrdi=schema+1f0 at
2fd34fb, clears callable+38 at2fd3507, clones supplied callback via virtual0
at2fd351a and stores result to[rdi+38] at2fd351c =>schema+228. Float
application10207a0 loads+228, converts JSON throughc5e4c0 at10207ba, passes
floatpointerr8 and calls settervirtual10 at10207d3. This closes captured
temperature callback ->biome+30 write chain. Metadata audit51 anchors,3names,
5slots PASS. Missing-field wrappervirtual28=10204f0 only calls optional typed
schema+1d8 posthandler; constructor initializes+1d8NULL. No evidence of resetting
temperature to.5 on absent field; broader overrides still need lifecycle proof.

Tests check plains, namespace, both frozen oceans, frozen peaks/river/legacy
ocean, unknown and invalid atomicity. Fresh GCC and optimized Zig builds both
pass26/26. Build/test sessions terminal, no live processes. All work uncommitted;
preserve source/scripts/generated headers/docs, including untracked files.

Next resolve frozen modifier lifecycle/exhaustiveness and connect named vanilla
biome metadata plus sampled temperature into surface contexts. Actual provider,
specialized builders, exact shared pre-surfaceMT position, features/population,
structures and full independent game parity remain incomplete.

## Previous handoff: object and float schema application, 2026-11-20

Located concrete climate schema:3268010 calls326df00 at3268050; shared
allocation326df00 calls3279c90 at326df90, constructor installs vtable522a118
at3279cd6/9cdd. Its virtual30 slot522a148 ->1021b10. This is the actual
object-schema parser, distinct from temporary getter/callback vtables.
1021b10 walks JSON object members, matches field via1025670 at1021d39,
collects member/handler pairs, then traverses registered fields stride98
(1021f23), handlers stride40 and collected members stride30. Matching handler
virtual18 invoked1021ef6. Thus present fields apply in schema field order,
not just raw JSON iteration order. Exact duplicate/override behavior pending.

Temperature field registration2fa56e0 creates typed float schema via2fc4f80
at2fa5753 (constructor2fd3490 via2fc5010, vtable51d31b8 at2fd34d6), and
field-handler wrapper vtable51d3998 at2fa57e0. Handler virtual18=1020640:
builds per-field context, delegates typed schema virtual18 at102070a via
object+48. Float schema virtual18=1020a80: invokes float virtual30, then
missing-field pass1024e20, then optional postcallback+198. Float virtual30
slot51d31e8=10207a0: if schema+228 callback exists, converts JSON value to
float via c5e4c0 at10207ba, passes float pointer inr8 to callbackvirtual10
at10207d3. Next prove temperature setter capture is installed atfloatSchema+228
by2fa56e0/helper10218e0 or1027f70, and inspect its virtual28 missing-field
handler to establish defaults. Do not assert missing climate resets to.5.

Audit passes44 instruction anchors,3 names,5 virtual slots. No C changes or
new builds; latest prior GCC/Zig26/26. No live processes. Static captures TEMP:
cubiomes-climate-schema-factory.asm, cubiomes-climate-schema-ctor.asm,
cubiomes-schema-apply.asm, cubiomes-schema-field-apply.asm,
cubiomes-temperature-field-register.asm, cubiomes-temperature-float-schema.asm,
cubiomes-temperature-float-schema-ctor.asm. Recreate via pinned static probe.
Full support incomplete; preserve all local/untracked files.

## Previous handoff: queued loader and missing-field dispatch, 2026-11-20

Inspected2fb5f40..2fb61ef (TEMP cubiomes-climate-loader-dispatch.asm).
It builds a dependency queue from registry nodes, marks each node+d8=1 at
2fb6124, invokes supplied callback virtual10 at2fb6145 when node+10>0,
then enqueues dependencies fromnode+c0..c8 at2fb6148..6173. Caller2fb09d0
supplies vtable51d4510; slot10 at51d4520 points to leaf2fc7d30 (addrcx,8;
tailjmp2fb3190). Do not describe2fb5f40 itself as direct climate parser.

2fb3190 resolves biome via2fb0920 at2fb31c4, prepares definition data via
2fb5e10 at2fb3284, acquires schema virtual68 at2fb32e5, gates application
through2fb6460 at2fb32f6 (semantics need full inspection), and on success
calls2fb62d0 at2fb3338 with biome/context/definition data. 2fb62d0 constructs
root parser context and invokes schema virtual30 at2fb63c7, then absent-field
pass1024e20 at2fb63d2, then optional postcallback object+198 virtual10 at
2fb63eb. Next identify actual schema virtual30 implementation/field traversal
and setter dispatch (schema returned by owner virtual68; do not use temporary
getter vtable522ade0 as if it were the schema vtable).

1024e20 traverses0x98-byte field records fromschema+148..150. Reads presence
bitmapcontext+48, tests bit at1024e89 and SKIPS absent-field callbacks when
bit is set (1024e8c). For unset bits traverses callback records atfield+78..80
stride0x40, invoking callback+30 virtual28 at1024eba. This establishes a
separate missing-field path, NOT yet exact default value or override order.
Full capture TEMP cubiomes-definition-field-dispatch.asm.

Extended metadata audit passes37 decoded instruction anchors,3 names and2
virtual slots. No C changes/builds; prior fresh GCC/Zig26/26 remain latest.
No live processes. Continue schema virtual30 and missing-field callback
semantics before automatic metadata lookup. Full support remains incomplete.

## Previous handoff: temperature setter callback located, 2026-11-20

Broadened candidate search to2fa0000..2fc0000 and found actual scalar biome
temperature setter2fa5650..2fa56d3 (previous narrow search ended2fa4000).
It loads incoming float fromr8 at2fa566d, retrieves writable climate field
through callback virtual10 at2fa569f, stores suppliedfloat at2fa56a2, then
reloads inputfloat at2fa56aa, resolves biome handle through context+40, and
writes biome+30 at2fa56c8. This proves field application logic exists; it was
missed by direct-call searches because dispatch uses an adjust-this thunk.

Exact callback chain: temperature schema2fa5020 calls constructor2fbb530
at2fa5082, before temperature-name registration2fa5112. Constructor allocates
0x48 object and installs vtable51d5310 at2fbb57c/583; its virtual10 entry at
51d5320 points to leaf2fc94f0: addrcx,8 then tailjmp2fa5650 at2fc94f4.
No unwind metadata for leaf; raw objdump2fc94f0..2fc94f9 confirms whole thunk.
2fbb530 transfers captured getter callback from caller; thus climate field
registration supplies both component storage and matching biome-field setter.
Earlier statement schema registration alone is not a setter remains correct,
but setter is now explicitly connected to that schema's temperature field.

Extended tests/bedrock_temperature_metadata_audit.py: 26 instruction anchors,
3 names and setter virtual slot all PASS against pinnedPE. No native client
execution. Remaining before automatic lookup: prove loader actually dispatches
field setters on asset application and determine override/default precedence.
Candidate broader loader2fb09d0 builds context and dispatches2fb5f40; inspect
that next. Also audit frozen modifier installation lifecycle/other potential
writers before assuming only two named biomes globally. Do not conflate NBT
climate parser2fa6100 with schema-driven asset application.

No C changes/builds this step; prior fresh GCC/Zig26/26 remain latest. No live
processes. Preserve all uncommitted/untracked work; full support incomplete.

## Previous handoff: metadata audit and callback distinction, 2026-11-20

Added/reran read-only tests/bedrock_temperature_metadata_audit.py against
pinned PE: 17 instruction anchors and3 literal names pass. Covers constructor
default, climate parse call/store, distinct registry keys, explicit modifier
assignments, and climate callback registration. No client execution.

Inspected325c3f0..325c538: constructs component description using3268010,
sets vtables522ade0/522ae10/522ad80, stores getter callback3268290 at325c4c5,
then calls2fa5020 at325c4e3 to register named fields. This is schema/component
field registration, NOT proof of climate data application to biome+30. Do not
implement an inferred application merely from this callback. 3268290 and
3273970 are component getter wrappers, not setters.

Narrow byte-candidate searches in2fa0000..2fa4000 found no scalar movss/store
register instruction with direct disp8+30 (not an absence proof; SIMD copies,
pointer arithmetic, inlining, and other code regions remain possible). LEA+30
candidates2fa0442/2fa095c belong to large2f9faa0..2fa0b8b and appear in generic
container work; not proven climate writes. Capture TEMP
cubiomes-biome-climate-candidate.asm retains that candidate, not an established
application function. Constructor2fa0bc4 default.5 reconfirmed. Next trace
climate component consumption/application through broader biome loader, rather
than treating schema callback registration as update. No C edits/builds;
latest fresh GCC/Zig26/26 remain integrated-temperature checkpoint below.
No live processes. All work uncommitted and full support still incomplete.

## Previous handoff: native frozen modifier installation proved, 2026-11-20

Static inspection proved frozen modifier installation independently of assets.
Temperature lookup2fb8c50 uses type key42350ecf; type descriptor2fc6e10 stores
key at2fc6e51 and name pointer43c2db0 at2fc6e3c. Name bytes decode to
`class NoiseBasedTemperatureAttributes>(void) noexcept` (length0x25 stored).
Component is four bytes per entity. Getter2fb8c50 returns optional component;
temperature2fa1be6 uses value0 to enable modifier noise branch.

Writable get/emplace3260ee0 uses key42350ecf and default DWORD0. Its only two
direct callers are321faf6 and321fb61 inside321ea50..321fc0a. Setup constructs
name frozen_ocean from42f05f0 (12 bytes) and deep_frozen_ocean from42f0600
(17 bytes), resolves each through2fb0920 at321facb/321fb3a, gets component
storage3260ee0, and writes ESI=0 at321fafb/321fb66. ESI explicitly zeroed
at321f9f1 and remains zero across both assignments. Both paths require biome
registry presence+118; absent registry traps. Thus these two named biomes
definitely receive frozen modifier in this setup, not merely inferred from
specialized surface components. Do not yet claim exhaustive no-other-writer
proof: inline component insertion or broader setup phases not audited.

Climate component keyd773c25d confirmed in getter326e240, writable getter
326e4c0, store setup326dfc0. 326e240 is a lookup, not an apply/update operation
(correct earlier handoff wording "then326e240"). Entries stride32 bytes.
Other direct lookup callers:325c6c9 (serialization via2fa5f60),32682b9 and
32739a5 (biome-handle wrappers). Wrapper3268290 address passed via LEA325c4c5
inside325c3f0..325c538; next inspect that registration/dispatch and the biome
climate application callback to find actual+30 temperature update.
3273970 has no direct LEA refs found by current probe (not absence proof).

Static captures TEMP: cubiomes-frozen-component-install.asm (321ea50),
cubiomes-temperature-component-store.asm (3260ee0). Recreate with native probe
and pinned executable; no native code executed. No C edits/builds this step;
latest fresh GCC/Zig26/26 remain prior integrated-temperature validation.
No live processes. Full support incomplete; preserve all uncommitted files.

## Previous handoff: climate asset and parser research, 2026-11-20

New read-only `tests/bedrock_temperature_assets_probe.py` inventories installed
`data/definitions/biomes/*.json` (NOT behavior_packs/vanilla/biomes).
Saved factual output in tests/bedrock_temperature_assets_manifest.json: 84/84
biomes explicitly specify minecraft:climate.temperature; aggregate SHA256
c8dd2bc41e25de03c5a355100bb2be4587e0ae013678773d724cddb2aa3d6cb7.
Each row retains identifier, file/hash, temperature and float32 bits, surface
component names. Plains .8; frozen_ocean/deep_frozen_ocean 0 with specialized
minecraft:frozen_ocean_surface; frozen_peaks -.7 with ordinary parameters plus
adjustments; frozen_river 0 ordinary parameters; legacy_frozen_ocean 0 has no
surface component. Do NOT infer frozen-modifier presence from temperature,
tags, or specialized surface name before proving native registry wiring.

Native string minecraft:climate RVA43d4d50 has LEA at321d580 in registration
function321d530 (capture TEMP cubiomes-climate-registration.asm). Temperature
string438e280 LEAs:2f9f6e8,2fa50cb,2fa6116,2fa9ed6,2fa9fa3. Candidate
2fa5020 is schema/field registration, not yet proven direct asset application.
2fa6100 reads named temperature via1ea9a20 and writes float result to output+0
at2fa616d; downfall output+4 at2fa61c5, more climate fields follow. Sole direct
caller325c780 gets compound via1ea9cd0 at325c7cf, obtains registry component
via326e4c0 at325c7ee, calls parser2fa6100 at325c7f9, then326e240 at325c810.
Next trace this component's application to biome+30 and frozen modifier
component lookup2fb8c50. Registry parser output+0 alone does not prove biome
field update or precedence. TEMP cubiomes-climate-candidate.asm holds2fa6100;
cubiomes-climate-parser.asm holds2fa5020; cubiomes-climate-apply.asm is unrelated
candidate2fa9dd0 and must not be treated as proven climate apply function.

Probe ran successfully; no C changes in this step, so previous fresh GCC/Zig
26/26 results remain latest. No processes live. Full support remains incomplete.

## Previous handoff: integrated biome temperature sampling, 2026-11-20

Added `BedrockBiomeTemperatureInput` and `sampleBedrockBiomeTemperatureModel`
in bedrock_noise.c/.h. Uses initialized fixed noise state plus caller-supplied
base temperature, frozen-modifier boolean, integer XYZ and signed16 sea level.
Converts X/Z to float32 before multiplying native scales .05/.2/.09/.125.
Preserves native conditional third modifier sample (only A+B<.3) and altitude
sample (only Y>signed16(sea+1)); then calls existing temperature arithmetic.
X/Z restricted to +/-30000000. Output atomic and may alias input/noise storage.
No automatic biome metadata lookup yet. Y and sea must share coordinate basis.

Reinspected complete 2fa1b90..2fa1da5: scale operations/calls at 2fa1c23..37,
2fa1c47..5e, 2fa1c7b..8f, 2fa1caf..cd0; modifier branch at 2fa1c67/6e,
altitude threshold at 2fa1ca8..cad. Native caller requires biome component
registry presence (+118) and traps if absent; this API accepts already resolved
metadata and does not claim to emulate that registry lifecycle.

New `tests/bedrock_biome_temperature_export.py` uses independent NumPy simplex
oracle and emits 1500 integrated float-bit/cold fixtures: 125 XZ positions,
both modifier settings, six Y/sea cases including signed16 wrap. Includes
coordinates beyond 2^24 to test integer-to-float rounding before scaling.
bedrock_blending.c verifies fixtures, state preservation, invalid coordinate
output atomicity. Fresh GCC and optimized Zig builds both pass 26/26. Sessions
30593 and the Zig call are terminal; no live processes. git diff --check passed
with existing line-ending warnings. All work uncommitted; preserve untracked
source, generated headers, scripts, docs.

Next inspect biome assets/native parser for base temperature and frozen
modifier metadata, then connect resolved metadata to surface contexts.
Existing JSONC asset helpers: tests/bedrock_surface_asset_export.py (`document`)
and tests/bedrock_biome_height_assets_probe.py (`load_jsonc`). Native biome base
default temperature is .5 at +30; actual per-biome parser/override precedence
still needs proof. Major provider/builders/RNG/features/parity gaps below remain.

## Previous handoff: float temperature simplex implemented, 2026-11-20

Implemented `sampleBedrockBiomeTemperatureNoiseModel` in bedrock_noise.c/.h.
Groups 0/1/2 select altitude(1 octave), modifierA(3), modifierB(1). Samples the
fixed initialized state with float32 SSE boundaries; ignores record offsets
and normalization as native 30504a0 does. Preserves native nonpositive
fastfloor, unskew subtraction order, gradient dot order, dot*t*t-cubed corner
order, separate *70 per corner, middle+first+third accumulation, and division
by octave frequency. Finite coordinates bounded +/-30000000 keep int32 floor
conversions/sums safe. Errors preserve output; output may alias state because
the sole write follows all sampling. No noise state mutation during sampling.

Independent NumPy float32 oracle `tests/bedrock_temperature_simplex_export.py`
generates 1275 bit-exact cases in bedrock_temperature_simplex_fixtures.h:
three groups at 425 points (random, negative/zero, adjacent float values, and
world border). bedrock_blending.c checks every bit pattern plus invalid NaN
and group atomicity. Fresh GCC and optimized Zig builds and all 26 tests on
each passed. Both build/test sessions are terminal; no live processes remain.
Pinned constant/gradient audit passed in the preceding inspection turn.

Next connect sampler to temperature arithmetic using native coordinate scales
(.05/.2/.09/.125), then resolve actual biome temperature/modifier metadata.
Provider lower query, builder selection/specialized builders, shared MT stage
consumption, features/population, structures, and independent game parity
remain open. These fixtures are independent arithmetic model checks, not
observed full-game parity. Preserve all uncommitted and untracked files.

## Previous handoff: resumed simplex inspection, 2026-11-20

Resumed from the saved checkpoint. Inspected the complete 30504a0 disassembly:
both skewed-coordinate floors decrement on <=0 (305059b and 30505a8),
including exact zero and negative integers. The unskew uses signed int32 i+j
before conversion to float at 30505ae..30505b5. First input is xmm1/X,
second xmm2/Z. No record offsets or constructor normalization coefficient are
read anywhere in this sampler. Corner and octave operation ordering in the
previous handoff is confirmed by the complete function.

Pinned-PE constants independently read on 2026-11-20:

| RVA | float32 bits | Value |
| --- | --- | --- |
| 440914c | 3f800000 | 1 |
| 4408ee0 | 3f000000 | 0.5 |
| 4409ac8 | 428c0000 | 70 |
| 42b9854 | 3e58658c | 0.21132487058639526 (G2) |
| 44095e8 | 40000000 | 2 |
| 42b9364 | 3ebb67ae | 0.3660253882408142 (F2) |

Gradient pointer 53effb0 is in unbacked zero-initialized PE storage, so reading
it directly from the file with NativePE.offset fails as expected. It is a
runtime vector, not a static pointer relocation. MOV/LEA candidate scan found
references at 2c55416, 2c55916, 2c5d4b5, 30504f0, and 3fc7174. Decoded
3fc7170..3fc71ec is the vector destructor (12-byte elements, begin/end/capacity
at 53effb0/b8/c0), not its initializer. Next find the initializer's stores
(include SIMD stores and immediate stores, not only MOV pointer opcodes),
then recover all 12 gradient triplets before implementing the kernel.
Initializer now located: sole call to 2c5d460 is 6fac9a inside 6fac30..6facb2.
It assembles 144 stack bytes from nine SIMD loads, then copies 12 float3
elements into the global vector. Ordered source RVAs: 440cf90, 440cfb0,
440ac80, 440cfb0, 440ac20, 440cfa0, 440ac20, 440c1d0, 440cfc0.
Recovered triplets are the standard 12 simplex gradients:
(1,1,0),(-1,1,0),(1,-1,0),(-1,-1,0),(1,0,1),(-1,0,1),
(1,0,-1),(-1,0,-1),(0,1,1),(0,-1,1),(0,1,-1),(0,-1,-1).
New read-only `tests/bedrock_temperature_simplex_audit.py --exe <pinned-exe>`
checks six constant bit patterns and reconstructs all twelve triplets.
Next implement the float kernel with these verified data and independent
fixtures. No C changes or new build results in this resumed inspection step.

## Previous handoff: paused during float simplex research, 2026-11-17

User requested documentation and a pause for a later session. No sampler code
was implemented after the fixed temperature noise state checkpoint below. No
builds or tests were run for this documentation-only checkpoint. Latest prior
fresh GCC and optimized Zig runs both passed 26/26. No live build/probe sessions
remain. All changes are saved locally and uncommitted; many essential source,
fixture, and documentation files are untracked. Preserve them; do not reset or
clean the working tree. Leave unrelated silence.exe, silence.pdb, and
silence_trim_find.c alone if present. Full Bedrock support is still incomplete.

Next action: finish inspecting native sampler RVA 30504a0..3050854, then
implement its float32 simplex kernel and an independent NumPy float32 oracle.
Full static disassembly was captured in TEMP as
`cubiomes-biome-simplex-sampler.asm` (PowerShell UTF-16 output). TEMP is not a
durable source: recreate with the command below if missing. This is static,
read-only inspection; never execute the pinned client or mutate game worlds.

```powershell
python -B tests/bedrock_native_probe.py --exe "$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe" --function 0x30504a0 --objdump C:/msys64/mingw64/bin/objdump.exe > "$env:TEMP/cubiomes-biome-simplex-sampler.asm"
```

Pinned executable SHA256:
`de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.

Partial sampler findings below are research notes, not yet tested contracts:

- Object octave count is at +0, vector begin at +8, record stride 0x80c.
  Records have three float offsets followed by 512 int32 permutation entries.
  The inspected sampler appears to scale coordinates without adding offsets;
  verify the complete function before implementing this. Constructor +20
  normalization coefficient also has no proven sampler use.
- Octave frequency starts at 1 and appears to halve each octave. Each octave
  contribution is divided by its frequency and added to the running sum.
- Inspect float constants at RVAs 440914c (1), 4408ee0 (likely 0.5),
  4409ac8 (likely 70), 42b9854 (likely G2), 44095e8 (likely 2), and
  42b9364 (likely F2). Gradient table pointer is at 53effb0; contents remain
  unverified. Do not substitute Java's double sampleSimplex2D.
- Around 305058a..305059b, truncation followed by cmovbe decrements the
  first skewed coordinate when nonpositive, including exact zero and negative
  integers. Inspect the remaining floor branch at 305059e..30505be and the
  original argument orientation before settling the coordinate convention.
- Residual coordinates are xmm5 (first) and xmm3 (second). First > second
  selects step (1,0), otherwise (0,1). Hashes appear to be
  p[i+p[j]] % 12, p[i+i1+p[j+j1]] % 12, and p[i+1+p[j+1]] % 12.
- Attenuation is evaluated as 0.5 - x*x - y*y; negative gives zero. Native
  corner multiplication order appears to be cube=(t*t)*t, dot=y*gy+x*gx,
  contribution=(dot*t)*cube. Preserve every float32 boundary with the existing
  volatile helpers; t squared times t squared can round differently.
- At 30507b3..30507dd each corner is separately multiplied by the scale
  constant, then accumulated middle + first + third, divided by frequency,
  and added to the octave sum. Verify against the complete disassembly.

After sampler validation, connect the fixed noise state to temperature
arithmetic and resolve actual biome temperature/modifier metadata. Remaining
major scope includes provider metadata and lower-bound query, specialized
surface builders, exact shared pre-surface MT consumption, structures,
features/population, and independent game parity. Existing controlled fixture
hashes and native instruction audits establish model consistency, not complete
game parity. See the plan and noise research documents for the full history.

Build a fresh target before ctest; latest passing results predate this docs-only
save. Use `cmake --build build -j 4` then
`ctest --test-dir build --output-on-failure`, and the equivalent `build-zig`
commands. Zig's external cache requires the previously approved build escalation.
Poll an existing live build session to completion instead of restarting it.

## Previous handoff: fixed biome temperature noise state, 2026-11-17

Previous turn progressed throughtemperaturearithmetic. Locatedactualbiomebase
constructor2fa0b90: baseTemperature+30 defaultsfloat.5 (2fa0bc4), altitudeobject
+b8 initialized3050290(seed1234,octaves1) at2fa0c22..32; modifierobject+e0
seed3456/octaves3 at2fa0c38..4a; sharedmodifierobject+120 seed2345/octaves1
at2fa0c57..6e. Fixedseedsindependentofworldseedinthisconstructorpath. Earlier
candidate2b6a240 isbroaderconstructioncontext, notthisdirectnoiseinitializer;
don'trepeatthatcandidateasprovenbiomebaseconstructor.

3050290 seedsMTc3f1e0 at305032e andcalls3050390 withr8=0 at3050334.
Octavestateconstructor2c55210 withmode0 consumes3virtual28floatdraws in
reverseoffsetorder: firstZ,secondY,thirdX, multiplied256; then256shrinking
boundvirtual8 draws includingbound1. Offset3floats precede512int32native
permutationentries, stride80c. 3050390 computesnormalizationcoefficient+20
but30504a0 samplingdoesnotyetprovenuseit (inspectbeforeassumingnormalization).

ImplementedBedrockBiomeTemperatureNoise/initBedrockBiomeTemperatureNoiseModel:
5recordsorderedaltitude1/modifierA3/modifierB1; floatoffsets andcompactuint8
duplicatedpermutations. LocalMTstreamsperfixedseed, no sharedsurfaceMT use.
IndependentNumPyoracletests/bedrock_temperature_noise_export.py emitsfullstate
hash inbedrock_temperature_noise_fixtures.h; Cmatchesall15offsetbitpatterns
and2560permutationvalues throughhash. Invalidreleaseatomicitytested.
ThisinitializesstateONLY; simplexkernelandseededtemperature samplingstillopen.

FreshGCC26/26 andoptimizedZig26/26 pass. Surfaceaudit92anchors plus6constants
passes; fullpre-surfaceMTconsumptionproofstillFALSE. Sessions44756/4445 terminal,
no liveprocesses. Allwork saved/uncommitted. TEMPcaptures
cubiomes-biome-temperature-init.asm (initialbroadcandidate),
cubiomes-biome-simplex-init.asm (3050290) preservestaticinspection.

Nexttranscribe30504a0 float32simplex2Dkernel usingnewstate andindependent
fixtureoracle; inspectskew/unskewconstants, negativeintegerfloorbehavior,
gradienttable53effb0, andoctavefrequency/accumulationorder. ExistingJava
sampleSimplex2D usesdoubleandmustnotbesubstituted. Thenconnecttemperature
noise toarithmeticandbiomeassetbaseTemperature/modifierresolution. Fullgoal
stillincludesactualprovider/builders/RNG/features/population/gameparity.

## Previous handoff: surface temperature arithmetic, 2026-11-17

Previous turn progressed throughlowerbound/emptyscans. Implemented
getBedrockSurfaceTemperatureModel with explicitbaseTemperature, frozenmodifier
toggle, three modifiernoise samples, altitudenoise, positionY andseaLevel.
Model2fa1b90: optionalcomponentlookup2fb8c50, typeDWORD0 at2fa1be6 selects
modifierbranch; iffloat32(noiseA+noiseB)<float.3 andnoiseC<float.8, replacebase
withfloat.2. Thresholdsigned16(seaLevel+1); ifpositionY>threshold, subtract
float32(((altitudeNoise*4 +float(positionY))-float(threshold)) *floatcoef)
wherecoef bitsfrom440890c=.0016666668234393. Defaultbuildercold flag istemp
<float.15 at309c1c3/1ca. Usesexistingvolatilefloathelpers toavoidFMA/reordering.

Noiseinputscomefrom30504a0: biome+e0 sampledXZ*.05, biome+120 XZ*.2 then
same+120 XZ*.09, altitudeobjectbiome+b8 XZ*.125. Theirinitialization/seeds and
componentpresence/biomeassetbaseTemperatureresolution areNOTyetimplemented.
30504a0 isasimplex-octavestyle2Dsampler(stride80c), notsurface4octavePerlin;
don'tsubstituteexistingnoise withoutbit-levelproof. positionY andseaLevelmust
usethesamecoordinatebasis asnativecolumncontext. Corrected2026-11-20:
driverpositionY is chunkOriginY-minY (normally0), not mapheight-minY;
seaLevel isrelative. See newest active handoff for decoded assignments.

Newtests/bedrock_surface_temperature_export.py NumPyfloat32 oracle andgenerated
fixturescover300cases: base/coldthreshold, modifierbranches/rounding, altitude
andwrappedsea+1 extrema. Allbits/coldflagsmatch; NaNerroratomicitytested.
Inputsfinite, noisesbounded32768, toggleboolean; resultatomicandcanaliasinput.
No terrainfixturecoldintegrationyetbecauseactualbiomenoiseseedsstillopen.

FreshGCC26/26 andoptimizedZig26/26 pass. Surfaceaudit78decodedanchors plus
6temperatureconstantchecks passes; fullpre-surfaceMTproofstillFALSE. Sessions
26121/90377 terminal; no liveprocesses. Allwork saved/uncommitted. Nexttrace
biome+30 basetemperatureand+ b8/e0/120 constructors, orproviderquerymetadata;
otherbuilders/features/population/gameparity remainrequiredforfullgoal.

## Previous handoff: surface lower bound and empty scans, 2026-11-17

Previous turn progressed throughgeneratedheightmapintegration. Implemented
getBedrockSurfaceLowerBoundModel: providerresultpresent ->signed16(height-8)
minusdimensionminimumY; absent ->0. InputsproviderPresentboolean/providerHeight
int16/minimumYint16, atomicinvalidargumenthandling. Native324522b provider
returnsoptionalWORD atstackc8, presencebyteca; subtract8 at3245239, fallback
dimension+c8 at3245243, signextend32452a7/subtractminY32452aa ->context+34
at32452ae. DriverstoresdimensionminY at32450c8/50dc. Providerqueryitselfstill
external; noautomaticblend/cachemetadata discoveryclaimed.

FixedapplyBedrockSurfaceColumnModelvalidation: native309c95f/966 skipsloop
whenstartY<=lowerbound, evenifstartnegative/lowerabovebuffer. Previouslymodel
rejectedthoseemptyscans. Nowacceptsemptyscanswithstart<height, preservescolumn/
draws; stillrejectsnonemptyscansthatwouldreadnegativeorout-of-bufferindices.
Seededwrapperstillplacesbedrockfloorandconsumesraw/floatdraws for anempty
replacementloop, matchingexistingnativeordering. Higheststart>=height remains
invalidbecauseactualcaphelperneverproducesit. Headercontractupdated.

Testscoverwrappedproviderheight-minus8 across5minYvalues, absentresultzero,
atomicinvalidpresence/release. Column testsnegative/positiveemptyscan and
negativeunsafe-nonempty rejection; seededemptycaseverifiesfloor andexactMT
stateaftertwodraws, no sanddraws. Terrainfixture nowuseshelper'sno-provider
lowerbound0insteadliteral-1; hashesunchangedbecausefloorblocksarepreserved.
FreshGCC26/26 andoptimizedZig26/26 pass. Surfaceaudit65anchors (was53) passes,
fullpre-surfaceMTproofstillFALSE; chunklayoutaudit279unchanged. Sessions20113/
4787 terminal, no liveprocesses. Allwork saved/uncommitted.

Nextresolveproviderquery324522b'sactualimplementation andcoldflag2fa1b90,
steep/adjustmentmetadata; surfacebuilderdispatchandspecializedbuildersstill
incomplete. Fullworldgen/features/population andindependentgameparity remain
required. Do notmarkgoalcompletebasedonthesemodeltests.

## Previous handoff: generated surface height map implemented, 2026-11-17

Previous turn progressed throughheightmapownership/producerpath. Tracedmodern
3355d90 mapwrites: arg8 savedrbp+0 at3355dfc, vectorzero-filled3095f10 call
3355e30. After3353fc0 finalstatestored335676f, comparestateagainstairglobal
53cfdc8 at33567c9; airskips33567d0. LoadlowWORDworldY fromposition+4 at
33567d2, increment16bits33567d9. CompareexistingmapWORDtonewWORD33567f1,
signedGEselectexisting33567f4, store33567fb. Hencemapstarts0 andrecords
signed16max(worldY+1) fornonair; belowworldY=-1 neverraiseszerobaseline.
NotarelativeYheight, nothighestsolidonly (fluidsalsoqualify). PositionworldY
isgeneratedwindoworigin+[localY] at3356701/704/706. Index3356679 useslocalX
r10(z*bufferWidth;33565da/5e1) thenstoredrbp+8 at335667f, matchingZ*16+X.

ImplementedbuildBedrockSurfaceHeightMapModel: pre-surface registrytokens in
nativeX/Z/Y layout, explicitactualfirstWorldY int16, air token, height1..32768;
atomic256uint16map, signed16wrap/max0. RejectsreservedUINT32_MAX tokens even
lateinvolume. Modelhasnocallbacksideeffects; optionalnativecallback33567af
couldmutateotherstate, stillnotgenerallyaudited. Nativecomparesselectedstate
pointer (r13), soordinarytokenmappingmustpreserveairidentity.

Tests verifytransposition/negativeworldYbaseline across256columns, allair,
signedoverflownear32767, lateinvalidtokenatomicity. Controlledterrain/surface
integrationbuildsmapbefore surfaces andderivesallcontextstartY throughcaphelper;
fullsolidcaseallmapentries256, cap319fororigin-64. Priorhashesunchanged.
FreshGCC26/26 andoptimizedZig26/26 pass. SurfaceRNGaudit53anchorspasses
(was41), fullpre-surfaceMTproof remainsFALSE. Chunklayoutaudit279unchanged.
Session15817/62760 terminal; no liveprocesses, allsaved/uncommitted.

TEMPcubiomes-modern-heightmap-writes.asm preservesfull3355d90range. Next
resolveprovider-basedlowerexclusivebound (queryheight-8/fallbackminY), cold
temperatureflag2fa1b90, steepoverridesandorderedadjustments, thenactualbuilder
dispatch/specializedsurfaces/sharedMT. Fullworldgeneration/features/population
andindependentgameparity remainincomplete; do notmarkgoalcomplete.

## Previous handoff: surface height-map ownership/producer path, 2026-11-17

Previous turn progressed throughscancapimplementation. Tracedviewin3244f90:
chunk r14=r9 (3244fce), mapchunk+cb0 ->[rsp+68] at3245272/279; originlowWORD
chunk+64 ->[rsp+70] at324527e/28b; viewaddress[rsp+68] at32452b1 passedas
buildercontext+38 via[rpb-50] at32452bf. Chunkconstructor2b0ad20 sets+64 from
dimensionminY(edx) at2b0ad94 andinitializes+cb0=NULL at2b0aed7.

Realproducerpathin3245390: allocates24bytevectorobject, zeroesitsheader,
constructs256uint16entries via2d7ce90 at324564e (count256 at3245646), rbx
holdsvector; generatorvirtual198 receivespointerasarg8/currentcallerstack38
at324568b beforecall32456b8. Setter2b0dc70 at32456ec movestheuniquepointer
intochunk+cb0 (add2b0dc76/store2b0dc97), beforesurfacecall324573b.
Therefore mapisgenerator-produced, notnecessarilygenericnonairheight. Need
tracewritesduringmodern3355d90 andits3353fc0; previouslyauditedMTargdead
doesnotimplymapargunused. Other settercaller3247238 in3245df0..32473fa.

Scopedstore/LEA+cb0 scanfirstfoundonlyctor/moveobject; add-immediateform
foundsetter2b0dc70. Don'ttakeabsencefromsingleinstructionformasproof.
Move2b0bc90 transferscb0; notheightcalculation. TEMPcaptures:
cubiomes-surface-driver-context.asm, cubiomes-generation-heightmap-caller.asm,
cubiomes-chunk-heightmap-init.asm, cubiomes-chunk-heightmap-copy.asm
(PowerShellUTF16). Lowerboundproviderquery324522b remainsseparatefrommapcap;
its optionalheightminus8 /fallbackdimensionminY flowstillneedmodelintegration.

SurfaceRNGaudit nowpasses41anchors (was27), stillreportsfullpre-surfaceMT
consumptionFALSE. No productionCchange; latestfreshGCC/Zig26/26 scancapbaseline
retained. No liveprocesses, allsaved/uncommitted; fullgoal incomplete.

## Previous handoff: surface height-map scan cap, 2026-11-17

Previous turn progressed throughdecodedsettingsresolver/tests. Switchedto
remainingdefaultsurfacecontext. ImplementedgetBedrockSurfaceScanStartModel:
bufferHeight1..32768, optionaluint16heightmap/count, int16origin, worldX/Z.
Index=(Z&15)*16+(X&15). Subtractmapheight-origin with16bitwrap, signextend,
minwithbufferHeight-1. Emptyviewleavesheight-1; negativecapvalid. Invalidmap
entry/arguments preserveoutput. Thisresolvescapfromexplicitproviderdata;
itdoesNOTgenerateproviderheightmaps orclaimfullsurfacecontextdiscovery.

Native309c880: height=r15+14, startheight-1 at309c8eb. Heightmapviewargat
currentrsp148 ->r10 at309c8ad, view[0] pointsvector, view+8 origin. Vector
begin/end loaded309c916/919; nonemptyvectorreads16bitentry309c93d after
z*16+x309c928/92b. SubtractWORDorigin309c941, signextend309c946, min309c949/
94b. Lowerexclusiveboundseparatelytested309c95f. Inbuilder309bd50, context
rsi+38 ispassedvia callerstack58 (309c204/208), becomingheightmapviewarg.
Nexttracecreationofthatcontext+38 viewin3244f90/driver; don'tconfuseorigin
withdimensionseaLevel orassumeheightmapisterrainhighestnonairwithoutproof.

Tests1280entries across5origins{-32768,-64,0,63,32767}, everylocalX/Z and
negative/borderworldcoordinates useindependentsignedmodulooracle. Emptyview,
shortmap andinvalidheight/null errorscovered. FreshGCC26/26 andoptimizedZig
26/26 pass. SurfaceRNGauditextended17->27decodedanchors (capdataflow), passes;
itsfull_pre_surface_consumption_proven remainsFALSE. Chunkaudit279unchanged.

TEMPcapturescubiomes-default-surface-column-caller.asm and
cubiomes-surface-cap-loop.asm (PowerShellUTF16). Othernewresearchnotimplemented:
309c1be calls2fa1b90 forfloat, comparesconstant408c88 tosetcoldflag; builder
looksoptionalrecordvia30a6280, tests309bac0/309bbe0 thengetssteepoverride via
2ba88d0. Needtracebeforeautomaticcold/steepinputs. Allsessions93256/81118
terminal, no liveprocesses. Allwork saved/uncommitted; fullsupport incomplete.

## Previous handoff: decoded-settings height resolver, 2026-11-17

Previous turn progressed through freshversionparser and760fixtures. Added
BedrockOverworldHeightSettingsModel andresolveBedrockOverworldHeightsModel.
Inputs: constructorinitialVersion, effectivegeneratorMode, initialTemplate,
hasPrid, storedTemplate(-1absent/0false/1true), optionalbaseGameVersionstring
(NULLabsent), optionalconfiguredbounds. Modelsverifiedloaderfallbacks and
heightchoice, notNBT/preset/callbackdiscovery. Missingtemplatekey plusprid sets
template true, otherwise preservesinitialflag. Missingbaseversion withtemplate
true chooses1.13.0 ifpridpresent, wildcardotherwise; non-templatepreservesA.

Importantreusefinding: ordinarybef790 writescomponents/+68 butdoesnotclear
existing+69 wildcardflag; wrapper1c5b31e/322 skipsnormalizationwhenitremains
nonzero. Malformedparse(status2) resetsversion entirely; wrapperclears+70.
Resolverpreservespriorwildcardforvalidstoredordinaryversions, whichaffects
heightselection. Freshparserretainsitsseparateinitializationcontract. Resolver
outputsONLYheights, notselectedversionobject: retainedsuffixdetailswhenwildcard
can'taffectpredicate, so nofalseclaimofcompleteinplacenativeobjectmodel.

For modes1/2, verifiedmodecap B=wildcard meansaccessorselectsA; othermodes
havefixedboundsregardlessofpredicate (mode0's1.17.40 capdoesnotalterbounds).
Resolverthereforedoesnotneedgenericprereleasestringordering. Effectivemode
afteroverrides remainscallerinput. Initialversion'sopaque+70stillmodeled.

Tests:12hand-derivedsettingscases x4modes, withconfiguredboundsoverrides and
atomicinvalidinput checks; includeswildcardreuseofoldstoredversion, template
missing/explicitfalse, malformedreset, normalizedthresholdprerelease, special
flagpreservation/clear. Controlledterrain/finalvolume fixture nowusesresolver
withdecoded1.18.30 setting; previoushashes unchanged. FreshGCC26/26 and
optimizedZig26/26 pass. Static audit279anchors plusfivepointer/keydata passes.
Sessions23595/70375/34778 terminal; no liveprocesses. Allsaved/uncommitted.

Nextadvanceautomaticprovider/surface/RNGintegration andspecializedbuilders or
resolveactualdefault/presetmetadataingestion. Heightresolver nowclosesexplicit
decodedsettings pathonly; fullworldgeneration/features/population andindependent
gameparity remainincomplete. Preserveoriginalfullgoal andalluntrackedartifacts.

## Previous handoff: baseGameVersion parser implemented, 2026-11-17

Previous turn made progress provingfullmatch/conversion. Importantnewwrapper
finding:1c5b2f0 reconstructsordinaryparsedversions withEMPTYprerelease/build
strings, keepingonlynumericcomponents. Emptystringscreated1c5b336..34d,
componentsread1c5b350/354/358, storedintotemporary+0/+2/+4, emptystringdata
copied1c5b367..383, WORDflags+68=1 at1c5b3a2, resultassigned1c5b3b9. Thus
baseGameVersion '1.18.0-pre' normalizesto1.18.0 andselectsmodernheights;
directgetBedrockModernHeightPredicateModel rawselectedprereleasedata still
rejectsexactthreshold. Earlierplansretainingwrapperprereleasearesuperseded.

ImplementedparseBedrockBaseGameVersionModel inbedrock_noise.c/.h: freshresult,
optionalminor/patch, '*' sentinel, fullASCIIidentifier/suffixvalidation, signed
32bitsaturationthen16bittruncation, nativeparseStatus0/1/2. Malformedtext
returnsBEDROCK_OK withstatus2/emptyversionmetadata, matchingfreshwrapperreset.
NULL/badrelease areatomicAPIerrors. Outputandstatusmustnot overlap; strings
areNULterminated. NoNBT/missing-settingdefaults/contextselectionimplicit.
Freshresultdeliberatelydoesnotclaimnativeinplaceobjectreuse/flag69behavior.

Newindependentregex/CRToracletests/bedrock_version_parse_export.py andgenerated
bedrock_version_parse_fixtures.h cover760cases: malformed/partial/suffixes,
numericboundaries65535/65536/INT_MAX/overflow, mixedcomponents. Cmatchesall
fixtures; independentPythonoracleregexacceptancealsomatchesstorednative234byte
regexforall760texts (staticread, noexecutablecode). Terrainfinalvolumetestnow
parses'1.18.30' beforepredicate/bounds; allprevioushashesunchanged.

FreshGCC26/26 andoptimizedZig26/26 pass. Nativeaudit274anchors plusfivepointer/
keydata checks pass, includingwrappernormalizationanchors. Sessions44956/9533/
91251 terminal. No liveprocesses. NewparserhelpersareASCII/localeindependent;
CRTpositiveoverflowcontractlinkedinearlierentry. Allwork saved/uncommitted.

Nextintegratecontextselection/missingbaseGameVersion template/prid rules using
normalizedversions andverifiedmodecap. Needretainopaque+70 andpresetordering
limitations; fullworldgen/provider/builder/RNG/features/parityscope remainsopen.

## Previous handoff: version fullmatch and numeric conversion, 2026-11-17

Previous turn progressed through grammar/flag evidence. Fullmatch nowproved:
befb3e callsbcb5e0 onmatchrecord; helperreturnsend-begin atbcb60a/60f, result
comparedtoinputstringlengthbefb43, mismatchesbranchtofailurebeffd0 atbefb47.
Major/minor/patch eachcallIAT408e0b0 atbefc80/befd45/befe09 thenstoreAX
atbefc86/befd4b/befe0f. Read-onlyobjdump-p identifiesIAT408e0b0 as `atoi`.
MicrosoftCRT documentation sayspositiveoverflow saturatestoINT_MAX2147483647:
https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/atoi-atoi-l-wtoi-wtoi-l?view=msvc-170
CombinewithverifiedWORDstore: saturate32bitsfirst, thentruncate16bits; don't
usehostatoi withundefinedoverflow orunboundedmodulo65536. Sourceattribution
isCRTcontract, notexecutedgameparity orruntimeDLLbinaryaudit.

Regex-derived Pythonfullmatchchecks againststored234bytes confirmed: '1' and
'1.18' accepted; '1+build', '1.18+build', '1.18-pre' rejected; '1.18.0+build',
'1.18.0-pre' accepted; numericprerelease'01' rejected, alphanumeric'01a'
accepted. Suffixesrequireallthreecomponents. Native r13status0 whenminorand
patchcapturepresent (befbf4), otherwise1(befbf9); failure2(beffef). Wrapper
1c5b2f0 permitsnonzero-r8mode0 andclearsflag70; wildcardstrictmoderejection
bef8bc/c1 appliesonlywhenparserthirdargumentnonzero. Do notovergeneralize.

Nextimplementfresh string->BedrockHeightVersionModel parser with explicit
nativeStatus0/1/2, all-or-nothingAPIargumenterrors, andmalformedversionempty
statehandlingmatchingwrapper. Keepflag70=0 forfreshwrapperresult. Needcheck
normalparseflag69reusebehavior beforeclaiminginplacenativeobjectequivalence;
modelcanexplicitlydocumentfreshresult. Buildindependentregex/CRTfixtureoracle,
coverpartial, invalid, prerelease/build,65535/65536 andINT_MAX/overflow cases.
Thenconnectparsed1.18.30 throughpredicate/heights/volume pipeline, freshGCC/Zig.

Audit267anchors plusfivepointer/keydata checks passes. Session59415 polled
samehandle toterminalsuccess. objdump-p session38879 alsoterminalsuccess.
NoCchange; latestfreshGCC/Zig26/26 baseline retained. No liveprocesses;
allwork saved/uncommitted. Fullsupport stillincomplete.

## Previous handoff: native version grammar evidence, 2026-11-17

Previous turn progressed byconnectingpersistedcompoundload toversionloader.
Inspectedbef790..bf0124 parser. Lazyinitializerbf00f2 loadsregexsource42bffa0,
length234 atbf00f9, installsstring52665e8 via b7b9e0 atbf0101; nextlazyinit
buildsregex5467b18 via bcf3d0 atbf00b5. Sourcegrammarstartswithunsignedmajor
`0|[1-9][0-9]*`, makes `.minor` optional and `.patch` optionalinsideit; supports
prerelease/buildidentifiers. Therefore don'trequireexactlythreecomponents in
futureparser. Fullmatch/trailingtext behavior andnumericoverflow rules still
needdecodedmatching/conversiondataflow; don'tinferfromregexprefixalone.

Wildcardisspecialcasedexactlength1 atbef821 andcharacter '*' atbef82b;
temporaryWORD+68/+69=0101 atbef88c. Failurepathclearsdestination+68 atbef8c1
andreturnsstatus2 atbef8c6; ordinarysuccesswrites+68=1 atbeffc9. Majorstored
asWORD atbefc86, minoratbefd4b; conversionusesruntimeatoiimport408e0b0 in
inspectedpath (musttraceoverflow/truncationbeforeCimplementation). Parsewrapper
1c5b2f0 clears+70 andhandlesstatus2 separately, aspreviouslydocumented.
No+70writeidentifiedinscopedbef790search; notproofabsenceinallversionpaths.

TEMPcubiomes-native-version-parser.asm (PowerShellUTF16) retainsfullmerged
unwindrangeinclcoldlazyinitializers. Audit256anchors plusfivepointer/keydata
checks passes. Session95936 polledsamehandle toterminal. NoCchanged; latest
freshGCC/Zig26/26 selectedpredicatebaseline applies. No liveprocesses;
allwork saved/uncommitted. Nextcompleteparserflags/grammar/conversionsemantics
thenimplementstring->versioninput/contextresolution. Fullsupport incomplete.

## Previous handoff: persisted compound-settings loader connected, 2026-11-17

Previous turn progressed through concrete backend andownershipcorrection.
Closed inspectedbackend's compoundformat link to2a4d120:
2ab2230 ->2aadfc0 at2ab22a0, retainssettingsr9 inr13 at2aadfed;
2aadfc0 ->2aad7e0 at2aae18b or2aae34d withsettingsr9 restored;
2aad7e0 retainssettings inr12 (2aad80d), forwardsr8 at2aade46 to2aad1e0
(2aade50). Thatdispatcher retainsettingsr8 inr14 at2aad20c.

Formatfield[rbp+64] loaded2aad597: equals1 at2aad59a callsolderbinaryreader
2a4ba90 at2aad5b0. Otherwisecmp2 at2aad625, signedJL skipsreadforvalues<2.
For>=2, decoder1c67400 at2aad652 returnscompoundpointer; ifnonnull settings
r14->rcx2aad667, compound->rdx2aad664, call2a4d120 at2aad66a. Thusinspected
compoundformat branchreaches baseGameVersion/contextloader andmodecapordering
alreadyproved. DoNOTclaimformat1 reaches2a4d120; itusesdifferentreader.
Headerfieldreading/validation andordinaryworldformatdefault stillneedtrace.

TEMPcapturescubiomes-persisted-settings-parser.asm,
cubiomes-persisted-settings-decode.asm, cubiomes-persisted-settings-apply.asm,
cubiomes-settings-nbt-wrapper.asm (PowerShellUTF16). Lastfilenamewasanearly
guess:2a4ba90 isolderbinaryreader, NOT thecompoundwrapper; don'tinferformat
fromscratchfilename. Probe2a4f390 issettingvector update, notversionloader.

Audit245anchors plusfiveinterfacepointer/keydata checks passes. Session65423
polledsamehandle toterminal. NoCchange; freshGCC/Zig26/26 baseline retained.
Allwork saved/uncommitted, no liveprocesses; fullsupport remainsincomplete.
Nextresolveversioncontextparsing/effectivepresetinputs forautomaticheight
selection, oradvanceprovider/surface/RNGintegration againstremainingfullscope.

## Previous handoff: settings move semantics and concrete backend, 2026-11-17

Previous turn progressed through recordinitialization. Importantcorrection:
2a49990 is not a plaincopyconstructor. It clearsownedsourcefields (e.g.
source+1d8 at2a499e0), so earliercopy-onlywordingissuperseded. Forcontext+8,
itcalls2a49f50 at2a499bd; thathelper reconstructsversionA=context+a0 through
b97ed0 at2a49fac andB=context+118 at2a49fcc, copyingflagbytes+110/+188 and
booleans+190/+191. Broader b97ed0 ownershipsemantics notyetinspected; doNOT
reuseearliersourcesbasedoncopy-onlyassumption. No currentCAPIusesnativeobjects.

Resolvedonebackendpath: cfdcd0 calls2ab0dd0 atcfdf25; returnedrdi becomes
factoryd5f1c0'srdx atcfdf88. Constructor2ab0dd0 installs vtable5179568 at
2ab0df7/dfe. Virtualslot10 pointer5179578 ->2ab2230. Thatmethod forwards
calleroutput, key andsettingsdestination to2aadfc0 at2ab22a0 (r9settings
restored2ab2292), after obtainingastringfromownvirtual+a0. Nextinspect
2aadfc0 parsingchain andidentifylinkto2a4d120. Constructorbasebackendcomes
fromparent+40 virtual1c0 beforewrapping; otherbackendroutes remainpossible.

NewTEMPcaptures: cubiomes-settings-copy-constructor.asm,
cubiomes-store-backend-source.asm, cubiomes-store-backend-constructor.asm
(PowerShellUTF16). Audit230decodedanchors plusfiveinterfacepointerchecks and
key/sentineldata passes. Session20804 polledsamehandle toterminal. NoCchange;
latestfreshGCC/Zig26/26 baseline retained. Allsaved/uncommitted, no live
processes. Fullgoal incomplete; keepautomaticcontextdiscoveryunadvertised.

## Previous handoff: settings-store record initialization, 2026-11-17

Previous turn progressed through concrete store/getter identification. Traced
suppliedsettingsinstall2a50cc0: calls2a5f3e0 at2a50d26, whichallocates5f8bytes
andcopyconstructsvia2a49990 at2a5f430. Pointermovesintolocalrecord[rsp+40]
atrelative+270 (store[rsp+2b0] at2a50d47). Maphelper2a60390 at2a50d8b gives
node; node+30 passedasdestinationto2a52540 at2a50d9c. Movehelperexplicitly
transferssource+270 todestination+270 (2a52555/55c/57a), deletesoldsettings,
copiesflags+278/+279. Thusgetterrecord+270 is verifiedinstalledsettingscopy.

Persistedload2a52e50 constructs stacksettings[rbp+550] via2a47f40 at2a53202,
passesr9=stacksettings tobackingobject(store+18) virtualslot10 at2a53238.
Onfollowingpath copyconstructsheapsettings via2a49990 at2a533f5; eventually
2a52540 at2a5356b movesrecordintomap. Parsingtargetbehindvirtualslot10 still
unresolved: doNOTclaimlinkto2a4d120 untilconcretebackendproven. Nexttrace
storebackingpointer+18 constructorargument (factoryd5f1c0 forwardsitsrdx),
andcopyconstructor2a49990 versioncontextcopy. Otherfollowinghelpers2a52730
mayalsomutate/persistsettings; theirsemanticsstillopen.

TEMPcapturescubiomes-config-store-install.asm andcubiomes-config-store-record.asm
(PowerShellUTF16) preservefullfunctions. Audit218anchors plusfourinterface
pointerchecks/keydata passes. Session72388 polledsamehandle toterminalsuccess.
No productionC changes; freshGCC/Zig26/26 predicatebaseline retained. No live
processes, allwork saved/uncommitted; fullsupport remainsincomplete.

## Previous handoff: concrete settings-store version source, 2026-11-17

Previous turn progressed through interfacecallchain. Resolved one concrete
constructionpath: constructorceded0..ceff67 storesvtable5007440 atobject+40
(cedf62/69), vtable5004df0 at+48 (cedf6d/74). Slot5004e08 isd1d710, whose
calltod17fe0 adjusts thisby-48; consequently itsparent+40 isverifiedinterface.
Vtable5007440+1b8 (slot50075f8) pointsleafcf2d10, returning[rcx+d78]. Since
rcx=fullobject+40, returnedpointerlivesfull+db8, notfull+d78.

Initializationcfdcd0..cfed9f callsfactoryd5f1c0 atcfdf8f thenmovesreturned
uniquepointertofull+db8 atcfdf94/aa. Factorycalls2a50a10 atd5f248; itsfinal
vtable51764c8 isinstalled2a50a7f/86. Thisstore'sslot8=2a50cc0,
slot80=2a51c00 (storedpointers51764d0/5176548).

Concretegetter2a51c00 locksstore+c8, looksupkey via2a525d0 at2a51c3a.
Ifmissing, obtainsstringthroughbackingstorevirtual+a8 at2a51c5a, invokes
2a52c80 at2a51cae, looksupagain2a51ccf. Foundrecordreturns[record+270]
(2a51cd9 ->rsi ->rax2a51ce9). Thusconfigwriteback'ssource canbeloadedfrom
backingdata; itisnotnecessarilyearliertemporarysettings. Exacttypelabelnot
claimed. Needtrace2a50cc0 installpath and2a52e50 (calledby2a52c80 at2a52daf)
toidentifyrecord+270 initialization andlinkto2a4d120/versionloader.
TEMPcapturecubiomes-config-store-load.asm has2a52c80..2a52e43.

Audit204decodedanchors, fourinterfacepointerchecks andexistingkey/sentinel
data checks pass. No productionC changes; latestfreshGCC/Zig26/26 applies.
No liveprocesses, allwork saved/uncommitted, fullgoal incomplete.

Researchcorrection: scanningbackwardtofirstnoncodepointerincorrectlyproposed
table5003cb0, becauseadjacentvtablestouchwithoutRTTI/zero separators. Direct
RIPreference scanfoundactual5004df0 andconstructorstoresprovedit. NoRTTI
locatorfoundinlimitedprecedingwindow; thatisnotproofRTTIabsentglobally.
cf2d10 hasno unwindentry; rawobjdumpverifiedleafbytes. Discardmidinstruction
garbagefrompartialwindowstarts; onlydecodedanchors above areauthoritative.

## Previous handoff: version source interface chain, 2026-11-17

Previous turn progressed through selected-version configwriteback. Resolved
the indirectcall's input chain, not its concrete target: d18044 setsr14 to
parentobject+40. Interfacecallslot1b8 atd18249 returnsobject; itsvtable+8
functionreceivestemporarysettings[rpb+2aa0] inr8 atd18261 andconfigurationkey
parentconfig+500 inrdx, calld1826b. Lateranother slot1b8 atd18288 returns
object; vtable+80 loadedatd18291 receives thesameconfigkey+500 (d1829c),
calld182a6 returnsr15. Accessor2a5de10 thenusesr15+8 (d182fd/18308).

Thisdemonstrates interface-mediated settingssource; don'tequate r15 with the
earliertemporarysettings orassert no mutation/copy alongtheinterface. Slot8
looks like install/update andslot80 retrieval from dataflow, butsemanticnames
andconcreteimplementationremainunproven. Candidate directcallers ofd17fe0:
d1d88d inside d1d710..d1d8a3; d1e06c inside d1e030..d1e12f. Nextinspect
parentobject+40 construction/vtable toresolve slot1b8, thenreturnedslot80.

Audit187decodedanchors plusdata checks passes. Theaudit brieflyran inexec
session5801; polledsamehandle toterminalsuccess. No liveprocesses. NoCchange,
freshGCC/Zig26/26 predicatebaseline stillapplies. Allwork saved/uncommitted;
fullsupport andautomaticcontextdiscovery remainincomplete.

## Previous handoff: selected-version writeback into config, 2026-11-17

Previous turn made progress implementing/testing the selected-version predicate.
This turn traced a writeback in functiond17fe0. Constructorinput atd181f8 is
parent+18, making its version+290 equalparent+2a8. Laterd18308 calls2a5de10
withcontext=r15+8; testsselected+70/+68 atd18310/316, substituteswildcard
4c5d060 atd1831c ifbothzero, copiesversion via bf0130 atd1832d toparent+2a8
(LEAd18326), copiesselected+70 toparent+318 atd18336. This proves one producer
of the stored configversion; it is selectedcontextversion, not releaseconstant.

Objectr15 comesfrom anindirectcallr8 atd182a6 (savedr15d182a9), so doNOT
assume itis the earlier temporarysettings withouttracingthatcall. Next inspect
d18243..d182a9 toresolve target/input. Otherinput producers remainpossible.
TEMPfullcapturecubiomes-world-config-version.asm (PowerShellUTF16) preserves
d17fe0..d1a41d; canregenerate. Nativeaudit176anchors plusdata checks passes.

Researchpitfalls: broadLEA+290 scaninitiallyproducedmanyunrelatedstackobjects
andstopped atmissingunwind; narrowerrescan handledmissingunwind andexcluded
RBP/RSP. IncludeREX48..4f (notjust48/49), because r9argumentuses4c. Scoped
2a00000..2b70000 nonstackLEA+290 foundonly knownconsumer2a48bc2; notproof
ofabsenceofotherforms/producers. Partialrawstarts canmisdecodeinstructions;
onlyfullfunctionverifiedanchors wereaddedtoaudit.

No productionC change; latestfreshGCC/Zig26/26 predicatebaseline applies.
Allprocessesterminal, workuncommitted; automaticcontextdiscovery/fullsupport
remainincomplete. CurrentCpredicate stillrequiresalreadyselectedmetadata.

## Previous handoff: selected-version height predicate implemented, 2026-11-17

Previous turn made progress identifying the post-load callback boundary. Added
BedrockHeightVersionModel and getBedrockModernHeightPredicateModel in
bedrock_noise.h/.c. This consumes an ALREADY SELECTED native version, not a
world-settings string. Fields: uint16 major/minor/patch; byte nativeFlag68,
nativeFlag69 (wildcard), nativeFlag70 (broader meaning unresolved), and
hasPrerelease. Nonzero bytes are true. Models predicate2b80ad0 with pinned
threshold1.18.0: flag70 rejects; empty flag68=0 falls back to wildcard; wildcard
accepts; otherwise compare unsigned components to1.18.0, rejecting prereleases
at exactly1.18.0. Later patches accept even with prerelease. Native equality
ignores build metadata. Invalid release/null arguments leave output unchanged.

Tests in bedrock_blending.c cover old1.17.40, thresholdrelease/prerelease,
laterpatch/prerelease,1.18.30, unsigned component boundaries, wildcard/empty,
flag70 precedence, noncanonical nonzero flagbytes and atomic invalidinputs.
Controlled final-volume pipeline now derives modern predicate from selected
1.18.30 metadata rather than literaltrue. All previous volume/storage hashes
remain unchanged. Fresh GCC and optimized Zig builds pass26/26 suites each;
both sessions terminal. Native audit remains166anchors plusdata checks.

This closes selected-version predicate implementation only. Context selection,
serialized parsing, preset/override ordering and callback effects remain caller
responsibilities; do not advertise automatic default-world height discovery.
Next integrate fully verified context resolution (A/B/wildcard/template rules)
or advance automatic provider/surface metadata, sharedMT audit and specialized
builders. Fullworldgeneration and independentgameparity remain incomplete.
Everything saved/uncommitted; preserve essential untracked source/test/docs.

## Previous handoff: post-load settings reset callback boundary, 2026-11-17

Previous turn was progress: loader parse/cap ordering. Inspected2ab3e70,
called by2a50850 onsettings+1a0 whenpridpresent. It calls2ab57b0 for a tree,
iteratesentries, usesindexatnode+20 intovector[rdi]/[rdi+8] with176byte records
(2ab3ebf multiplyb0). Forrecords+29nonzero andmatchingtype, dispatches float
2ab2ae0 (2ab3ef6), int2ab2a40 (2ab3f06), bool2ab2990 (2ab3f17), drawing
valuesfromtree node+2c. Thisis a typedsettings-reset/update loop, not a direct
versioncontextsetter. Exactsemanticname ofsettingscollection isnotyetproven.

Important remaining aliasboundary: boolsetter2ab2990 loadsrecord+a8 at
2ab299f; whennonnull itinvokes virtualslot10 at2ab29c6 beforestoringvalue
atrecord+4 (2ab2a15). Thoughcallerpassesr8/r9zero, recordcallbackcanstillrun.
Therefore doNOTclaim post-loadhelperhasnoindirectversioneffects. Needidentify
installedcallbacks/types forrelevantrecords, orfinishversioncontext viaother
provenpaths. Float/intsettercallbacks notyetinspected. Audit nowpasses166
decodedanchors plusdata checks; latestGCC/Zig26/26 baseline unchanged because
no productionC changed. No liveprocesses; allsaved/uncommitted, goalincomplete.

Next practicalwork: trace settingsinput+290 assignments andmodeoverride
ordering, orresolve selectedversion+70/prerelease semantics toimplement the
fullheightpredicate. Preserveexisting explicitAPIuntilautomaticinputs proven.

## Previous handoff: loader ordering for version cap, 2026-11-17

Previous turn progressed through mode-dependent candidateB and template flag.
Confirmed loader2a4d120 ordering: settings r14/context+8 at2a4e35b,
serializedinputrsi->rdx at2a4e35f, parsecontext2a5dea0 at2a4e362, then
settings->rcx2a4e367 and applymodecap2a50870 at2a4e36a. CandidateB is capped
AFTER baseGameVersion/template fallback loading in this path. Nextcall2a50850
at2a4e372 checkssettings+18 (context+10/pridpresence), conditionallytailcalls
2ab3e70 onsettings+1a0. Itdoesnotdirectlysetversioncontext; nestedhelper
effectsarenotyet audited. Missingunwindfor2a50850 requiredrawobjdump; no
clientexecution. Audit nowpasses155instructionanchors plusdata checks.

TEMPfullcapture cubiomes-settings-load-version.asm (PowerShellUTF16) records
2a4d120..2a4efd4. Scopedsearchfoundno direct+5f0/+5f4writes inthatfunction;
this isn'tproof that nestedhelpers/presetoverrides don'tchange mode. Next
trace contextinput+290 assignment and modepreset ordering, or implement the
versionpredicate/contextselection fromcompleteverifiedsemantics. Needretain
prerelease/sentinel/invalid+70 behavior; simple>=1.18 numericcheck isinsufficient.
No productionC changed; latestfreshGCC/Zig26/26 baseline applies. Allprocesses
terminal, worklocallysaved/uncommitted; fullgoal remainsincomplete.

## Previous handoff: generator-mode version cap and template flag, 2026-11-17

Previous turn made progress through the 1.13.0 fallback. This turn identified
context+190 as `isFromWorldTemplate`, whose key is at 43ac5c0. Loader key LEA
2a5dfa5, boolean lookup 2a5e038, store 2a5e042. When that key is absent and
the parsed prid identifier is nonzero, 2a5e04f sets the flag true. Thus the
earlier unnamed compatibility flag has a verified serialized meaning.

Found candidate B setter 2a50870, taking the larger settings object whose
context starts at +8: B lives at settings+120, its +70 at settings+190 (do NOT
confuse this with context+190, which is settings+198). It gets effective mode
from cached +5f0 when +5f4 is set, otherwise calls 2a4f640 at 2a5088a. Mode0
copies global53dc1e0 into B at 2a5089a/a1; every nonzero mode copies wildcard
4c5d060 at 2a508b9/c0. Initializer258500 constructs 53dc1e0 as (1,17,40):
r9d40 at258504, r8d=r9-23=17 at258511, call1c5afb0 at258515 hardcodesmajor1.
Only candidate direct caller of setter is2a4e36a inside2a4d120..2a4efd4.

Next inspect caller2a4d120 around2a4e36a to establish initialization ordering
relative to preset overrides/version loading. Also trace input+290 provenance
and any other B setters; the scoped byte scan found2a50870 but is not a proof
of no other writes. Older scan missed +120 because context is nested at+8;
account for containing-object offsets before interpreting negative results.

Audit now passes145 decoded anchors plus key/sentinel data checks. No production
C changed; latest fresh GCC/Zig26/26 baseline applies. No live sessions. All
changes saved/uncommitted; automatic height selection and full support remain
incomplete. No client code executed; static pinned-file inspection only.

## Previous handoff: missing-baseGameVersion fallback, 2026-11-17

Previous turn progressed through namedsetting/copy evidence. Resolvedalternate
fallbackglobal53dc8c0: initializer2588b0 clearsr9d at2588b4, loadsobject
2588b7, setsr8d13 at2588be, calls1c5afb0 at2588c2. Its hardcodedmajor1
therefore givesversion1.13.0, not1.18.30 orwildcard.

Context+10 is populatedfromserialized 'prid' at43ac5b4, loaded2a5dec2.
2a5df75 callsbc6660 toparse a16byteidentifier; code2a5df7d..df98 testsboth
64bithalves;2a5df9a setsal1 fornonzero,2a5df9f storescontext+10. Thusabsent
baseGameVersion withcontext+190 true chooses1.13.0 fornonzero parsedprid,
wildcardforzero. If+190false itleavesA unchanged. 'prid' broadermeaning and
flag+190 population stillneedtrace; don't inventpacktype/defaultsemantics.

Audit nowpasses129instructionanchors plusprid/baseGameVersion/sentineldata.
ProductionC unchanged, latestfreshGCC/Zig26/26 baseline retained. Next trace
caller-providedinput+84 ->context+190, and versioncandidateB setters, before
implementingautomaticcontextresolution. The ordinaryworlddefault isn'tyet
proven; both1.13.0 compatibility andwildcardpaths matter. No liveprocesses;
allchanges saved/uncommitted, fullsupport incomplete.

## Previous handoff: baseGameVersion serialization, 2026-11-17

Previous turn made progress tracing constructor inputs. Now found concrete
serialized key 'baseGameVersion' atRVA43ac310. Its sole LEAxref2a5e263 is
inside2a5dea0: keyexistence1ea9590 at2a5e2ab, stringlookup1ea9ad0 at2a5e2f8,
stringpayload+8 at2a5e302, destinationcontext+a0 at2a5e306, parser1c5b2f0
at2a5e310. This identifies contextA's serializedsetting, but doesnotyet prove
constructorinput+290 is populated from thissamefield onallpaths.

If keyabsent, code2a5e317 testscontext+190: false leavesA unchanged. Iftrue,
context+10 test2a5e327 selects global53dc8c0 whennonzero (2a5e32d), otherwise
wildcard4c5d060 (2a5e342), copyingintoA andupdating+110 at2a5e355. Next trace
global53dc8c0 initialization andcontext+10/+190 semantics. Do not assume the
absent-key branchalwaysuseswildcard. Parser1c5b2f0 callsbef790 at1c5b30a,
clearsversion+70 at1c5b311, checksparserstatus2 at1c5b315/318; status2 resets
toemptyversion (1c5b46d onward). Fullparsergrammar/statussemantics stillopen.

2a4a010 calls2a4a420 at2a4a03d withsource/destination+8. That helper moves
versions atcontext+a0 and+118 throughbf0130 at2a4a477/497, retainingflagbytes
at+110/+188 andbooleans+190/+191. Thuscontextsurvives settingsmove, rather
thanbeing reconstructed fromrelease. ScratchTEMP (PowerShellUTF16):
cubiomes-version-settings-copy.asm andcubiomes-version-context-serialization.asm.

Audit nowpasses114instructionanchors plusbaseGameVersion/wildcarddata checks.
Firstkeycheck failedbecauseassertionincludedtwoNULs for16bytes; correctedto
exact15characterkey+oneNUL, rerunpasses. No productionC changed; freshGCC/Zig
26/26 baseline unchanged. No liveprocesses; allsaved/uncommitted, goalincomplete.

## Previous handoff: version-context constructor paths, 2026-11-17

Previous turn was progress: identified wildcard storeddata and88-anchor audit.
This turn traced both direct callers of2a5dd60 (candidatecallscan):2a48bd8
inside2a48b70, and2a5dd2b inside2a5dd00. The latter defaultconstructor calls
bef690 for a temporaryversion, explicitlysets its+70=0 at2a5dd16, passes
boolean0/0 andthatversion into2a5dd60. bef690 zeroscomponentsandWORD+68
(bef69d/69f/6a1/6de). Thus defaultcontext A isempty/invalid, B iswildcard;
accessorselectsB. This establishes the defaultcontext path, not everyworld.

The suppliedinput constructor2a48b70 constructs context atoutput+8, takes A
version frominput+290 (2a48bc2), booleansinput+84/+85 (2a48bc9/bd1), then
calls2a5dd60 at2a48bd8. Input type/serializationname stillunidentified.
Two candidatecallers of2a48b70: d18221 ind17fe0 and2b6b528 in2b6a240.
Atd181f8 input=rax+18, so storedversionparent+2a8; at2b6b51e input=rdi
from[rsp+78], version+290. Both feedreturned temporary into2a4a010
(d18231 /2b6b53f). Traceinput construction/setters and2a4a010 next.

Chunk-layout audit nowpasses100decodedanchors pluswildcarddata checks,
includingdefaultversionzeros andconstructorargumentpaths. No production C
changed; latestfreshGCC/Zig26/26 remainsbaseline. No liveprocesses, allwork
uncommitted; fullsupport incomplete. Partialwindowdisassembly canstart/end
midinstruction: onlyuse verifiedboundaries above; firstgarbageinstructions at
2b6b4c0/d181c0 were discarded. EarlierSelect-Object-first piping truncated
probeoutput andreturnedexit1; complete2a48b70 range wasnotneeded forprefix
evidence, but futureinspection shouldcapturefulloutput beforeselecting.

## Previous handoff: wildcard fallback version, 2026-11-17

Previous turn was progress: version accessor evidence and81-anchor audit.
Inspected pinned PE stored fallbackglobal4c5d060: components(0,0,0), bytes
+68/+69/+70=(1,1,0), empty prerelease/build strings, formatted display '*'.
All three string capacities15, lengths0/0/1 at+8/+28/+48. This identifies
the fallback as a wildcard sentinel, not an ordinary version0.0.0. Audit now
checks these data fields plus88decodedinstruction anchors and passes.

Native predicate2b80ad0 uses fallback at2b80b04 if selectedversion+70/+68
bothzero. For the observed threshold initialization (WORD+68=1, +70=0),
selectedwildcard+69=1 branches2b80b27 totrue2b80b4f, after threshold+70 and
selected+70 rejection checks. Thus the stored wildcard fallback selects modern
heights in this predicate; don't treat it as numerical0.0.0. This is static
data/branch evidence, not proof that no later runtime mutation exists or that
every existing world selects fallback. No game/client code was executed.

Next trace setters/callers of versioncontext2a5dd60 and fallback/global writes,
or implement the complete predicate with verified sentinel/version semantics.
Worldsettings automatic selection remains unresolved; keep explicit model
inputs. Production C unchanged; latest fresh GCC/Zig26/26 applies. No live
sessions; everything uncommitted. Full Bedrock support remains incomplete.

## Previous handoff: version-context selection evidence, 2026-11-17

Previous turn made progress through final-volume integration and threshold
initialization evidence. This turn inspected the pinned client read-only and
expanded chunk-layout audit to81decodedanchors; audit passes. No production C
changed, so the latest fresh GCC/Zig26/26 baseline remains applicable.

Correction: bf0900 is a version-string formatter, NOT a flag updater. It emits
WORDcomponents0/2/4 with separators, optional strings+8/+28, then stores the
formatted string at+48 (bf0a83 onward). Earlier 'flag updater' wording below
is superseded. Constructor writes WORD+68=1 independently of this formatter.

Accessor2a5de10 candidates A=context+a0 and B=context+118. B+69 is context+181:
if nonzero, returnA. Otherwise, if both A+70(context+110) and A+68(context+108)
are zero, returnB. Otherwise compare A and B: bf07b0 equality, then bf03e0
less-than; returnA if equal or A<B, otherwiseB. bf07b0 treats two +69-marked
objects as equal, one marked as unequal; ordinary equality compares unsigned
WORDmajor/minor/patch and prerelease string+8, not build string+28.

Constructor2a5dd60 copies argumentr9 version intoA via b97ed0 at2a5ddba,
copies its+70 tocontext+110 at2a5ddc3; copies fallbackglobal4c5d060 intoB at
2a5ddd8 and its+70 tocontext+188 at2a5dde4. Caller booleanargumentsdl/r8b
are stored+190/+191; their meaning is not established. Don't name these flags
from guesses. Predicate2b80ad0 additionally replaces selectedversion with
global4c5d060 when both selected+70/+68 are zero, then compares tothreshold.

Next resolve fallbackglobal4c5d060 initialization and flag+69/+70 semantics,
and trace callers populating A/B. Candidateconstructor2a5dd60 and equality/
less-than helpers can be reproduced with bedrock_native_probe.py --function.
Current API must keep modernHeights explicit until these inputs are proven.
No processes remain live; all changes uncommitted. Full support incomplete.

## Previous handoff: final-volume integration and version threshold, 2026-11-14

Previous turn was progress: transfer tests and two fresh compiler validations.
Now connected testTerrainVolume's terrain -> plains surface output to explicit
modern dimension bounds and in-place final transfer. Independent Python oracle
appends 64 air tokens (token4) to each 320-height surfaced column; full 98304-token
dimension hash is 48e5f28be18c0934. Fixture regeneration retained all earlier
hashes/MT outputs. Fresh GCC and optimized Zig builds both pass 26/26 suites.
This remains controlled model validation, not captured game parity.

Resolved threshold object 53dc270 initializer: function258530 clears r9d at
258534, loads object at258537, r8d=18 at25853e, calls1c5afb0 at258542.
Constructor hardcodes major1 at1c5aff7/ffc, stores r8w/r9w at+2/+4 at
1c5afff/1c5b004, hence threshold components (1,18,0). It writes WORD+68=1
at1c5b046, calls flag updater bf0900 at1c5b04a, writes BYTE+70=0 at1c5b0df.
bedrock_chunk_layout_audit.py now passes64anchors and reports these components.
No default-branch proof: context+250/fallback+258 selection and flags remain
unresolved. Next inspect bf0900, bf07b0 and context accessor2a5de10, then derive
the predicate only from verified version semantics. bf03e0 is a less-than
comparison: unsigned WORDmajor/minor/patch at0/2/4, then prerelease handling
when equal; do not simplify equal-version behavior without inspecting it.

All sessions terminal; changes locally saved/uncommitted. Full goal incomplete.

## Previous handoff: generated-volume transfer validation, 2026-11-14

Resumed by the subsequent goal-continuation request. Previous documentation
turn was progress (saved the complete stopping point). Added testVolumeTransfer
in tests/bedrock_blending.c: patterned initialized 384-height volumes, all-air
one-slice transfer, last-column highest Y=15/16/31/319, preservation of every
uncopied token including the upper 64 blocks, initial/output aliasing, late
invalid generated/initial tokens, invalid alignment/reversed/empty/too-small
bounds, and unchanged output/count on errors. Both fresh builds and all 26
CTest suites pass with GCC and optimized Zig. The transfer helper is now
compiled and covered by these tests; older unvalidated notes below are history.

Next connect the existing controlled terrain/surface fixture to final dimension
transfer with an independent final-volume oracle, then continue unresolved
version-context predicate and automatic provider/builder metadata. Full support
is still incomplete; passing model tests do not establish game parity. No
background processes remain. All work remains locally saved and uncommitted.

## Previous handoff: paused at user request, 2026-11-14

The user requested documentation so work can continue later. Stop implementation
here. Bedrock 1.18.30 support remains incomplete; do not mark the goal complete.
Everything is saved locally and uncommitted. Many essential sources, fixtures,
audits and this document are untracked: preserve the entire working directory,
not only `git diff`. Do not reset, clean or commit without instructions. Leave
unrelated silence.exe, silence.pdb and silence_trim_find.c alone.

### Exact unvalidated change at the stopping point

Confirmed present in bedrock_noise.h and bedrock_noise.c:
`transferBedrockGeneratedVolumeModel`. This is the only implementation change
after the last successful GCC and optimized Zig runs (26/26 suites each).
**The transfer function has not been compiled or tested.** Those earlier green
runs must not be reported as validation of the current source tree.

The function takes explicit dimension bounds, generated tokens/height, an air
token, initialized dimension-volume tokens, output and transferred-count output.
Both buffers use `(X*16+Z)*height+Y` order. It requires aligned bounds and a
positive span below 32768. It delegates generated-buffer validation/counting to
countBedrockGeneratedSubchunksModel, copies that many bottom 16-block slices
per column into a temporary copy of initialVolume, then commits the whole
volume and count. All-air input still transfers one slice. Remaining initialized
records are retained. UINT32_MAX is reserved and rejected in initialVolume.
Output may alias either input, but must not overlap the count output.

This does not discover world settings, initialize native record storage, derive
runtime palette IDs, or prove default world layout. For explicit bounds -64..320
the dimension has 384 blocks / 24 slices, labels -4..19; the native 320-block
temporary generation buffer covers the bottom 20 slices, leaving the upper 64
blocks initialized. Initial contents must remain explicit: native constructor
modes 0/1 select air, another mode selects unresolved global 53d1108.

### Resume in this order

1. Review the new transfer implementation/header contract, then add meaningful
   tests in tests/bedrock_blending.c. Cover 320-to-384 transfer preserving the
   upper 64 blocks, patterned initial contents, all-air input transferring one
   slice, non-air around Y=15/16/31, invalid bounds, late invalid tokens, output
   and count atomicity, and aliasing initialVolume/output.
2. Extend tests/bedrock_terrain_volume_export.py if useful with an independent
   final-volume hash. Existing controlled full-height surfaced output has
   81920 tokens; append 64 initial tokens per column for a 384-height case.
   The controlled registry mapping is `(i*5+7)%13`; its air token is 4.
3. Require fresh successful builds before ctest for both build and build-zig.
   Poll an existing live build session until terminal rather than restarting it.
   Zig's external cache may require the previously approved escalation prefix
   `cmake --build build-zig`. Then update this checkpoint with actual results.
4. Continue version-context predicate research and automatic metadata/builder
   integration; the preceding height-selection entry records exact addresses.

Current controlled terrain -> surface -> palette/packed-word integration hashes:
surfaced tokens af180e28a3f35934; storage c5e9f633faa2bc21; following four MT
outputs c45419ba, 3ea57b1a, 3c864b5d, fbada7cb. These are independent model
fixtures, **not captured game parity**. Canonical zero padding is an explicit
packing choice, not native heap-byte identity. Six controlled volume cases
cover 193792 tokens; packing fixtures cover 16 cardinalities through 4096.

### Remaining scope and evidence boundaries

- dimension+c8 is minimumY, +ca maximumY, +cc SEA LEVEL. Older statements
  calling +cc the top bound are superseded. Default modern-height predicate
  and threshold/context initialization remain unresolved; do not assume true
  for every 1.18.30 world. Latest chunk-layout audit passes 53 anchors.
- Shared MT consumption before surfaces remains incompletely audited. The
  chunk surface RNG seed uses chunk coordinates, not worldseed; starting RNG
  position remains explicit. Scoped non-consumption evidence is not a complete
  alias/call-chain proof.
- Automatic biome/provider metadata, priority-based builder selection and
  specialized surfaces remain incomplete. The default surface column/chunk
  model, registry bindings and asset-derived parameters are implemented, with
  explicit caller inputs. Structures/provider metadata collection, features
  and population also remain incomplete.
- Stronghold/mineshaft/shipwreck models and public viability estimates do not
  establish complete placement or world parity. Independent game validation
  is still required. BedrockTerrainState owns interior pointers: initialize at
  its final address and do not copy/move it.
- Inspect the pinned client statically/read-only only. Never execute client
  code, launch the game or mutate worlds. The reproduction section below gives
  the executable path, hash and probe command. No subagents are authorized.

Recent TEMP disassemblies (not durable; regenerate if missing):
cubiomes-dimension-height-choice.asm, cubiomes-chunk-constructor.asm,
cubiomes-subchunk-array-init.asm, cubiomes-chunk-transfer-callback.asm,
cubiomes-subchunk-transfer.asm, cubiomes-subchunk-storage-build.asm,
cubiomes-subchunk-packed-constructor.asm and cubiomes-packed3-constructor.asm.
Native final transfer loop is 3245a48..3245b1c, calling 2b1d020 at 3245b12;
its palette builder is 2b2c0f0. Feature callback 3245901 is not final transfer,
and 2b14b60 is biome lookup, not a vertical-origin setter.

No build, test or other background process was running at this handoff.

## Previous handoff: explicit Overworld height selection, 2026-11-14

Added BedrockOverworldHeightsModel and selectBedrockOverworldHeightsModel.
Inputs are explicit effective nativegeneratorMode, resolvedmodernheightpredicate,
optionalconfiguredheightpair. Mode0 chooses0..128; modes1/2 choose-64..320
whenpredicate true, otherwise0..256; othernonnegativemodes choose0..256.
Mode2sea5, others63. Configuredpair overridesheightselection but notexplicit
mode/sea semantics. Invalidbounds/min>=max, badrelease/boolean/mode orNULL
output returnINVALID_ARGUMENT atomically. This modelsverifiedselection, not
worldsettings/version lookup. Presetoverrides mayalsochange effectivemode;
caller mustsupply thatresolvedmode, not a stale preoverride setting.

Tests cover modes0..3,predicate0/1,configuredpairs andatomic invalidinputs.
Fresh GCC26/26 and optimized Zig26/26 pass. New modeldoesnot derive version
flags from seed and doesnot yetassign finalsubchunklabels/initializecontainer.
No livesessions; work locallysaved/uncommitted. Fullgoal active/incomplete.

Nativegetter2a4f640 looks up keyglobal4de7040 insettings maps+590/+550,
returns typedinteger ifpresent, defaults1 at2a4f6a3. Keystring identity was
notclosed: a limitedsearchfor directMOVhashstores foundnone, not absence.
Heightchooser31c8e00 usescachedmode ifworldsettings+5f4valid, elsecallgetter
31c8fd7. Mode0->31c908f; subtract1/branch31c8fe4/fe7 meansmode1->31c906e
andpredicatehelper2b80ad0 at31c9073; mode2->31c8ffd/inlinepredicate; others
31c8ff2 packed0..256. Thepredicate resultbranches31c9078/907d tolegacybounds
or31c907f modernbounds. Configuredentrywritespair31c8fae/fb6 beforefallback.

Predicate2b80ad0 accesses level/world versioncontextpointer+250 orfallback+258,
then2a5de10 andcompares againstthresholdobjectglobal53dc270 usingbf07b0/
bf03e0 andglobalflags53dc2d8/2e0. Resolvingactualversionthreshold/context
initialization is next; don't substitute modernHeights=true for everyworld.
Existingtestmoderncase(-64,320) remains anexplicitpredicate case, notdefault
worldsettings proof. Readonlychunklayoutaudit nowpasses53anchors (was41),
includingmodegetterdefault andbranch/configuredpair anchors. Reproduceaudit
with --exe <pinned-exe> --objdump C:/msys64/mingw64/bin/objdump.exe.

Next verifyversionthreshold/context selection orimplementfinalcontainerlayout
fromthe now explicitheightpair. For(-64,320), alignedbounds imply24slices
labels-4..19,whiletemporarygenerationbuffer covers20bottomslices; preserve
unwritteninitializedrecords and tracecaller modes beforefullgenerationclaim.
Automaticprovider/buildermetadata, sharedpre-surfaceMT, specializedsurfaces,
features/population andindependentgameparity remain outstanding.

## Previous handoff: dimension height pair and sea-level correction, 2026-11-14

Important nativefield correction: dimension+c8=minY, +ca=maxY, +cc=SEA LEVEL.
Earlier handoffs calling+cc theupper/top bound are superseded. Located named
Overworldconstructor31c90b0 (string42f04c8=Overworld). It calls height-pair
chooser31c8e00 at31c9105; loads packedpair tor9d31c911a ->baseconstructor
2b21d20 at31c912a. Base savesr9d toebx2b21d52 andwritesDWORD dimension+c8
at2b21e0c, populatingboth c8/ca signedshorts. Sea levelis separatelywritten
byOverworldconstructor: ecx63 at31c9189,edx5 at31c918e, modecomparison2
31c9193/cmove31c9196, writesWORD+cc at31c919a. Defaultsea63/alternate5.

Height chooser31c8e00 haspacked constants:31c907f=0140ffc0 ->(-64,320),
31c9087=01000000 ->(0,256),31c908f=00800000 ->(0,128). Branchselection is
world/preset/featuredependent. Earlierpart checks external configuredheight
entries andworldsettings, so do NOT assert every1.18.30world picks(-64,320).
Need resolve theordinarymodernbranch condition next. Known choices are now
proven but actualdefaultbranch remainsunproven. Constructorfunctionname is
provenOverworld; avoid mapping the(0,128)choice toanotherdimension byguess.

Read-only bedrock_chunk_layout_audit.py nowpasses41instruction anchors plus
Overworldnamebytes. Reports dimension_cc_role=sea_level andpairchoices, while
modern_default_branch_selection_proven=false. TEMP UTF8scratch added:
cubiomes-dimension-height-choice.asm. Reproduce with --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe. No clientcode execution.

Checked potential implementationimpact: density top slide33556d0 already
consumes+c8/+ca, documented inbedrock-noise.md; applyBedrockDensitySlidesModel
correctlytakesbottom/top separately. BedrockTerrainMetadata retainsdistinct
top/seaLevel fields; clarifiednativeoffsets inheadercomment. No arithmetic
behavior changed. Existingcontrolledfixturetop320/sea63 is compatible with
modernheightchoice, but isnot independentproof of defaultbranch. Pre-surface
caller33562f9/2fc lowbyte computationusing+cc must nowbeinterpreted assea-level
related, NOT a truncated dimensionheight calculation. Itscomplete purpose is
stillunresolved; don't implement unproven optimization/capfromthosebytes.

Initial packedconstant scan accidentally reused '_' for sectionnameandvsize,
thus skippedallsections; that negativeoutput wasinvalid. Correctedscan found
0140ffc0 uniquelyat31c9081 immediateinside31c8e00. Immediatewordstore-only
scan also missedpackedDWORDwrites; use decoded dataflow ratherthan absence.

Next classifyheightchooserworldmode/featureconditions, then deriveordinary
moderncontainerlayout24slices(-4..19) fromverifiedinputs and map320generated
bufferintoit. This24slice example follows(-64,320) and isnotyet the default
worldselectionclaim. Remainingcontext/builder/RNG/features/population/game
parity work persists. LatestproductionGCC/Zig26/26 baseline unchanged; only
static audit/docs/headercomment changedthisturn, so nofulltestrepeat. No live
sessions; allwork locallysaved/uncommitted. Fullgoal active/incomplete.

## Previous handoff: chunk dimension fields and subchunk labels, 2026-11-14

New read-only tests/bedrock_chunk_layout_audit.py passes27decodedinstruction
checks. Located chunkconstructor2b0ad20. Its dimensionpointer is saved at
chunk+58 (2b0ad7a); subchunkvector is chunk+118 (2b0ae75), clearedthenresized.
It sizes the array from dimensionWORD+ca minusWORD+c8 (2b0b0e3/0ea), signed16
wrap, signextend, truncatingdivision16 (2b0b0f1..0f8). Countcachedchunk+d00
at2b0b0fe, later passedto2b2b4b0 at2b0b24f. Importantly the true upperbound
field used HERE is +ca, not generator-consumed+cc. Do not equate these fields.
Vanilla fieldvalues and the meaningof+cc still need actual initializationtrace.

Resizehelper2b2b4b0 uses96byte records; growthhelper2b418e0 loopsconstructing
2b1c310 at2b41923, stride60hex at2b41928. Base record initializesmetadata,
includingINT_MIN flagword at2b1c322, andNULL storage/secondaryfields initially.
Later chunkconstructor initializes every record through2b1c7b0 at2b0b626.
At2b0b5a0..5af it computes trunc(minY/16); upper analog2b0b5b7..5c4.
Bothnarrowthrough signed8bit at2b0b5c7/5ca forrangecomparison. Recordlabel is
minimumSubchunk+slot at2b0b610, passedasbyte at2b0b613. Initialization loop
strides96 at2b0b62e. AbsoluteYinterpretation must respect thatbytewidth.

Initialfill selection: airglobal53cfdc8 at2b0b57b. For constructor mode0/1
branchlands2b0b599 settingr12=air; othermodes selectglobal53d1108 at2b0b661
(unresolvedblockidentity). Slotsoutside computedsubchunkrange chooseair at
2b0b609, withair refreshed2b0b654. Token/label passedto2b1c7b0. No claim
that every mode/world is empty or that NULL storage itself meansair; thelater
explicitinitializer matters. Getter/writehelper2b0d0c0 dereferencesrecord+38
storage directly, supportingthe needtofollow completeinitialization.

Discarded searchcandidate2b0c320 is destruction, notconstruction (+118 is passed
to2ab84e0 at2b0c4a2). Initial narrow store-onlyscan missedvector initialization
throughLEA r13 thenrelative stores. The successful scan searched all displacement
118 references in2b00000..2b20000 anddecoded actualfunctions.
TEMP UTF8scratch: cubiomes-chunk-constructor.asm,cubiomes-subchunk-array-init.asm.
Reproduceaudit with --exe <pinned-exe> --objdump C:/msys64/mingw64/bin/objdump.exe.

No production changes thisturn; previous fresh GCC/Zig26/26 baseline is intact,
including full controlledvolume->surface->packedstorage composition. No live
sessions. All work locallysaved/uncommitted; preserve tracked/untracked files.
Next trace actual dimensionconstructor c8/ca/cc values andcaller modes, and
absoluteY->localY access. Then implement containerlayout/initialfill withproven
inputs. Automaticprovider/builder contexts, pre-surfaceMT, specializedsurfaces,
features/population and independent gameparity remain. Full goal active.

## Previous handoff: composed packed storage validation, 2026-11-14

Extended testTerrainVolume and independent bedrock_terrain_volume_export.py
through the full currentlyimplemented representation chain: controlled seeded
base-stone volume ->permuted registrytokens ->saved plains surfacepack/shared
MT ->generated subchunkcount ->firstseenpalette ->canonicalpackedwords.
All20slices are assembled bottomup; every81920token decodesback to the
surfaced buffer. Independent Python hash covers eachslice's palettecount,
bitwidth, orderedpalette and packedwords: c5e9f633faa2bc21. Existing surfaced
hashaf180e28a3f35934 andnext4MTwords remainunchanged. Canonicalzero padding
is intentional and doesnotclaim nativeallocator byteidentity.

Fresh GCC26/26 and optimized Zig26/26 pass. No production behavior changed
thisturn; this closes composition/order validation between recentlyadded
stages. It is a controlledpositive-density fixture, not a fullworldseed/game
reference. Existing independent seedednoise/block fixtures remain separate.
No live sessions. All work savedlocally/uncommitted; preserve entiretree.
Reproducefixture via python -B tests/bedrock_terrain_volume_export.py pipedto
Set-Content -Encoding ascii tests/bedrock_terrain_volume_fixtures.h.

Revisited candidate2b14b60: it is biome lookup, NOT anorigin setter. It reads
chunkflag+e0a and biome metadata; fallback2b14cf5..2b14cfe forms a lowbyte
localindex fromcoordinatebytes, reads biomeindex fromchunk+160 at2b14d01,
resolves through generator+2690's vector+3f0/+3f8, fallingbacktodimension
virtual178 at2b14d3d. Its return feeds featurecallback3245901. No proof of
origin mutation or finaldimension transfer should be based on thiscall.
Prior notes suggesting it as origin investigation are superseded.

Next resolve actual finalsubchunk container initialization/absoluteY using
chunk+118 anddimensionmetadata, ratherthanbiomelookup/featuredispatch. Then
close automatic provider/builder contexts and pre-surfaceMT audit; specialized
surfaces/features/population and independent gameparity remain outstanding.
Full goal active/incomplete. Audits unchanged: vertical/transfer61anchors,
packing9dispatch+18instructions, surfacefacts182instructions.

## Previous handoff: generated subchunk count, 2026-11-14

Added countBedrockGeneratedSubchunksModel(release,blocks,height,airState,output).
Counts bottom-up16block slices through highest nonair buffer index. Native
highestindex starts0, so entirelyair buffer returns1, not0. Empty interior
slices below highest are included. Heightmultiple16 in16..32768; exactairtoken
comparison; UINT32_MAXreserved inallbufferstates. Validates fullbuffer and
preserves output onerror. Does NOT assign absolute dimension/subchunkY.

Native anchors:3245a48 zerosebx ->3245a79 movzx edx,bx initializeshighest0;
height-1 computed3245a9f; airglobal3245aae; compare3245ac4/cmovne dx,ax
3245ac8 raises highest. Addorigin to16bitdx3245adc;signextend3245ae3;
subtractfullorigin3245ae6;SAR16bitax by4 at3245aec;addone3245af8.
Forvalidatedheight<=32768, add/suborigin modulo16 recovers nonnegativehighest
beforeSAR, hence floor(highest/16)+1 independently of signedshortorigin.
This arithmetic cancellation does not prove how finaldimensionY is assigned.

Tests cover empty, onlyY0, topY15/16/31/32/255/256/319 inlastcolumn with
interiorair slices, customairtoken42, lateinvalidtoken, badheight/release and
atomic count preservation. Fresh GCC26/26 and optimized Zig26/26 pass. No live
sessions. Native vertical/transfer audit expanded50->61decodedanchors and
passes; all inspectedclientcode remains static/read-only. Work saveduncommitted.

Next use count with palette/packed models to assemble generated chunk slices,
then resolve origin/subchunk-container initialization and dimensionfieldvalues.
Existing temporarybuffer320height evidence remainsvalid; no full finaldimension
coverage claim. Automatic provider/builder contexts, pre-surface MT stream,
specializedsurfaces/features/population and gameparity remain incomplete.
Full goal active; preserve all tracked and essential untracked files.

## Previous handoff: packed subchunk indices, 2026-11-14

Added BedrockPackedSubchunkModel and packBedrockSubchunkIndicesModel. Logical
4096indices pack into32bit words withfloor(32/bits)entries perword, never
crossing wordboundaries. Counts forwidth0/1/2/3/4/5/6/8/16 are respectively
0/128/256/410/512/683/820/1024/2048. Width16 uses indexmask0xfff inside each
16bitlane, preserving4unused bits perlane. Otherformats preserve highpadding
and unconsumed finalword slots. Explicit initialWords must have exactwordcount;
NULL/initialCount0 requests canonicalzero padding. That option is NOT a claim
that native heap bytes arezero. Native writes read/modify/write existingwords.
Output includes words/count/width, no wireheader/endianness/runtimepaletteIDs.
Validates palettecount1..4096,minimalnativewidth and allindices; palette token
values themselves are not consumed. All failures preserve output.

Extended independent subchunk paletteexport/header with canonical and patterned
initialword hashes for all16cardinality cases. Tests decode all4096indices,
verifywordcounts/fullwordhashes and preservepadding, then verifylatebadindex
and wronginitialcount failures atomically. Fresh GCC26/26 and optimized
Zig26/26 pass. No live sessions; locallysaved/uncommitted. Nativegamecode was
not executed. git diff --check has only normal lineendingwarnings.

New read-only tests/bedrock_subchunk_packing_audit.py passes nineconstructor
switchdispatch checks and18decodedinstruction anchors. Switchtables2b38f00
(byteindices) and2b38ed4(RVAtargets), interpretedby2b38900. Width->constructor:
0:2b51aa0;1:2b4eb60;2:2b4e690;3:2b4e190;4:2b4dc50;5:2b4d740;
6:2b4d230;8:2b4cd20;16:2b4c820. Audit report explicitly leavesnativeinitial
paddingbytesunproven. Use --exe <pinned-exe> --objdump C:/msys64/mingw64/bin/objdump.exe.

3bitconstructor divideslinearindexby10 using magiccccccccccccccccd at2b4e368,
shift3 at2b4e3c6, computesremainder*3 at2b4e3ce..3d4, mask7 2b4e3e4,
RMWwordread2b4e3f5/write2b4e3fd. 6bitconstructor dividesby5, shift2 at
2b4d485/remainder*6 at2b4d489..494, mask3f2b4d4a3. 16bitconstructor:
index/2 2b4ca63,lanemod2 2b4ca66,shift*16 2b4ca69,maskfff2b4ca78/81,
RMWread2b4ca8b/write2b4ca92. Nativewordoffset isobject+8. Exactpowertwo
indexshifts and laneoffsets were inspected in eachspecialization as well.
TEMP UTF8scratch: cubiomes-subchunk-packed-constructor.asm,
cubiomes-packed3-constructor.asm. Regenerate fromfunctions withnativeprobe.

Next integrate palettes/packed storage with actual generated/surfaced volumes,
resolve finaldimension origin/container initialization and transfercount rules.
Do not spend time inferring native padding bytes from worldseed: those are
allocator/inputstate outside the deterministic logicalindex model. Automatic
provider/builder metadata, pre-surface MT, specializedsurfaces, features and
population/gameparity remain incomplete. Full goal active; preserve entiretree.

## Previous handoff: subchunk transfer and palette selection, 2026-11-14

Added buildBedrockSubchunkPaletteModel and BedrockSubchunkPaletteModel. It
extracts16Yvalues percolumn from an explicit16xheightx16tokenbuffer, traverses
X/Z/Y and constructs first-seen palette order plus4096logical palette indices.
Nativewidths0/1/2/3/4/5/6/8/16 are reproduced; >256states selects16bits.
Inputheight16..32768;firstY0..height-16; validates consumed slice only,
UINT32_MAXreserved. Atomic output, mayaliasinput. This is logical palette
selection, not packed-word encoding, wire serialization or runtime palette IDs.

Independent tests/bedrock_subchunk_palette_export.py/header cover cardinalities
1,2,3,4,5,8,9,16,17,32,33,64,65,256,257,4096 with permuted firstoccurrences,
full palette/index hashes and pervoxel decode checks. Unconsumed buffer cells
are UINT32_MAX toverify slice-onlyvalidation. Lastconsumed invalidtoken
preserves output; height/window/release failures tested. Fresh GCC26/26 and
optimized Zig26/26 pass. No live sessions remain; all work uncommitted.

Resolved actual transfer path: chunk3245390 after surfaces scans highestnonair
at3245a7c..3245adc, startsheightindex0 (soallair still impliesatleastone slice),
computes subchunkcount via signedshort arithmetic3245adc..3245af8. Loopcalls
2b1d020 at3245b12;Ybase increments16 at3245b17;destinationrecord increments
0x60 at3245b1c. Origin and untouched-dimension behavior remain unresolved.
2b1d020 copies buffer view, calls2b2c0f0 at2b1d0cd and installs storage into
destination+28/+38. Palettebuild2b2c0f0 startsatbuffer+firstY, visits256columns
(counter2b2c163),16Yvalues(counter2b2c15e), loadsstate2b2c190, linearfirstseen
comparison2b2c1a0, advancesYpointer2b2c1e9 then nextcolumn byviewheight stride
2b2c1f3/1f6/1fb. Widthdecisions2b2c210..268; constructs storage via2b38900
at2b2c284. That constructor is the next packedstorage investigation.

Discarded candidate: generatorvtable5241208 slot148=3240c60 (verified pointer),
called3245901. It iterates32byte namedfeatureentries fromcontext+70/+78 and
calls309ef60 at3240da6; it is NOT finalbuffertransfer. Earlier checkpoint's
suggestion toinvestigate it fortransfer is superseded. Driver2b14b60 at32458d2
receives negateddimensionc8offset beforethatcallback; origin semanticsnotclosed.

Read-only bedrock_vertical_range_audit.py expanded to50decodedanchors plus
slot148pointercheck, confirms actualtransfer and palettebuilder chain/widths.
Reproduce with --exe <pinned-exe> --objdump C:/msys64/mingw64/bin/objdump.exe.
Model/exporttestfixture commands follow existing Python-B/Set-Content ASCII
pattern. TEMPnew UTF8scratch: cubiomes-chunk-transfer-callback.asm,
cubiomes-subchunk-transfer.asm,cubiomes-subchunk-storage-build.asm.

Next inspect2b38900 packedword constructor and finaldimension origin/subchunk
container initialization. Then close automatic provider/builder context and
pre-surface MT audit; specialized surfaces/features/population/game parity
remain incomplete. Full goal active; preserve all tracked/untracked work.

## Previous handoff: native vertical buffer audit, 2026-11-14

Added read-only tests/bedrock_vertical_range_audit.py. It passes26decoded
instruction checks on the pinned executable. Production behavior unchanged;
latest fresh GCC/Zig26/26 baseline remains the previous volume/surface turn.
No live sessions remain. Full goal active/incomplete; all work uncommitted.

Confirmed native chunk3245390 creates a temporary16x320x16block pointer buffer
and clears it entirely toair BEFORE density/provider calls. Airglobal53cfdc8
loaded32454fc; endpointer=begin+a0000 bytes at324550a; width16 at3245521,
height320 at324552b/3245531,depth16 at3245538. Count14000hex=81920qwords
at3245548; rdxair->rax3245559 ->repstos324555c. Thus the current320block
volume matches the temporarynativebuffer, not merely a guessed noise cutoff.
Do NOT expand this buffer/densitygrid to384/49rows just from build-height lore.

Legacydensity3355770 passes41rows to all3octavegrids at33558c3/3355920/
335596f; outputloop41 at3355ca5. Modernwriter3355d90 ALSO uses41rowstride
at3356393/335639d, initializesverticalcap40 at335640c/335640f, and loops
8blocks percell at3356801,cellcounter335684a/capcompare335684d. Therefore
40*8=320fieldspan is native evidence. Actual dimension field values and final
whole-dimension transfer remain unproven; audit reports bothfalse.

Field c8 signedload3355e04 andcc3355e0c feed lowbyte operations33562f9
subal,r13b and33562fc shral,3. Preserve instruction widths in further analysis;
don't simplify these to full-width(top-bottom)/8 on assumption. Columnheight
cap path33563dc calls preliminaryheight3355270, defaults tobottom+320 at
33563e1, narrows/chooses cap beforecell interpolation. Detailed scope still
requires register/dataflow tracing; no new top/bottom interpretation claimed.

Scratch cubiomes-density-column-caller.asm is UTF8 in thisworkspace; an initial
UTF16decode failed. Detect BOM beforedecoding rather than assuming allTEMP
files usePowerShellUTF16. Existing cubiomes-density-assembly.asm maydiffer.
Reproduce: python -B tests/bedrock_vertical_range_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe (onecommand). Neverexecuteclient.

Next trace transfer from temporary320buffer to final chunk/dimension, including
origin field values and behavior outside that span. Surfacecall324573b ->
3244f90; remainder324573b..3245d38 includes virtualcalls3245811/3245899,
2b14b60 at32458d2 and generatorvirtualcallback3245901. Resolve actual callback
and buffer arguments; no final-fill conclusion yet. Existing provider MT,
automatic contexts, specializedbuilders/features/population and independent
game parity remain outstanding. Registry and volume APIs are saved below.

## Previous handoff: terrain volume to registry and surface, 2026-11-14

Added bindBedrockTerrainStatesModel: binds all13BEDROCK_TERRAIN_* outputs
to caller named-state tokens. Exact {} references are required except granite's
stone_type=granite. Optional minecraft: prefix. Identical duplicate mappings
are accepted; conflicting mappings or one token shared by distinct terrain
states are INVALID_ARGUMENT; missing required states are UNSUPPORTED. Atomic
13token output. This composes with the dense surface registry binder.

Added sampleBedrockTerrainBlockVolumeModel(state,grid,metadata,states,count,
firstY,height,output). It samples16x16columns from the existing composed block
sampler, remaps symbols and writesnative(X*16+Z)*height+Y token order. Entire
output commits together. A late density corner error preserves all output.
Supports localYwindow firstY>=0,height>=1,firstY+height<=320. WorldY origin
remainsfloor(grid.heightBias/8)*8. Metadata/state/grid matching is explicit;
this does NOT extend the existing5x5x41 model beyond its320block field span.
Do not promote this to verified full Overworld vertical coverage or game parity.
No biome/provider selection, surfaces or features are hidden in this sampler.

New independent tests/bedrock_terrain_volume_export.py/header use the positional
base-stone oracle with controlled positive density, disabled noodle and ore.
Six cases cover193792outputtokens, permuted registry IDs, negative/border
chunks, firstYoffsets and full320localspan. These verify adapter/order behavior;
they are not whole seeded density/game observations. Existing128independent
seeded terrain block fixtures remain unchanged and still cover that graph.
Tests also reject missinggranite, conflicting/collapsed tokens, badwindows and
lateNaN, with atomic output checks. Duplicate identical state bindings pass.

One full controlled volume (seed42/chunk3,-7) then feeds the existing default
surface chunk API using the same27state registry, saved plains parameters and
automatically bound facts/globals/floor. The terrain token permutation applies
to the first13tokens; additional symbolic states are13..26. Surface noise is
explicit0 and MT is explicitlypositioned withskip77, so thickness3, independent
floor2..5, grass/dirt layers, preserved base transition and finalnext4MTwords
can be calculated independently. Expectedvolume+surfacehashaf180e28a3f35934;
nextwords c45419ba/3ea57b1a/3c864b5d/fbada7cb. No assumedzero pre-surface skip.

Reproducefixtures(onecommand): python -B tests/bedrock_terrain_volume_export.py
| Set-Content -Encoding ascii tests/bedrock_terrain_volume_fixtures.h.
Fresh GCC26/26 and optimized Zig26/26 pass after final composed test. No live
sessions; git diff --check only normal line-ending warnings. Native audits were
not changed this turn; surface facts audit remains182instruction anchors.
All work savedlocally/uncommitted; preserve essential untracked files.

Next replace explicit biome/provider surface metadata with proven native
selection/caps/cold/adjustment inputs, and close nested pre-surface MT audit.
The newly composed path can now consume actual generated density grids and
registry tokens without a hand-written block conversion. Verify native vertical
coverage before any full-height claim: local0..319 withbias-64 currently spans
world-64..255, while metadata.top320 alone does not prove upper region support.
Specialized surface builders, remaining structure/provider state, features/
population and independent game parity are still outstanding. Full goal active.

## Previous handoff: canonical state and registry binding, 2026-11-14

Added getBedrockSurfaceStateFactsModel and bindBedrockSurfaceRegistryModel.
State facts support strict canonical JSON: {} vanilla defaults, sand_type
normal/red on sand, and stone_type granite on stone. Unsupported properties
returnUNSUPPORTED; no arbitrary JSON is parsed or silently ignored. Type names
accept optional minecraft: prefix. Default sand is normal; explicit red sand
retainsvariant1. Granite keeps the native stone type. Palette IDs remain unknown.

Registry input is caller-owned BedrockSurfaceNamedState entries with dense
symbolic tokens forming a permutation0..count-1. Entry order can differ from
token order. Binder derives facts[count] indexedbytoken, seven globals in the
existing native order, and floorState. Requires explicit {} entries for air,
water,ice,sandstone,red_sandstone,sand,gravel and bedrock. Missing required
bindings returnUNSUPPORTED. Duplicate tokens, holes/out-of-range tokens,
duplicate state identities and normal-sand/default-sand aliases with distinct
tokens are INVALID_ARGUMENT. Unknown types/properties are UNSUPPORTED. All
outputs commit together only on success; outputs must be disjoint. Existing
material binder still matches exact name/JSON and does not substitute defaults.

Integration test now uses a reverse-ordered27state registry: the13terrain
enum states including granite,13additional surface types includingnetherrack,
and explicit red sand. It derives facts/globals/floor binding with the new API,
binds saved plains assets from the same registry and runs existing surface
behavior checks. No manual global array or material facts needed in that path.
Tests include late unsupported properties, duplicate/out-of-range tokens,
normal-sand alias rejection and missingfloor; all preserve priorfacts/bindings.
Fresh GCC26/26 and optimized Zig26/26 pass. No live sessions remain.

Read-only surface facts audit now passes182decodedinstruction checks plus
22material slots and prior string/vtable checks. New proof:2d51760 builds state
table indexedby16bit raw statebits, starting0. Zero r13d at2d517d9 ->edi at
2d517dc; statebits edi->edx at2d518cb ->constructor2d4ccd0 at2d518d1.
Constructorstoresdx tostate+8 at2d4ccec. Table[index] slotcomputed2d5190c/15,
statepointer stored2d51929. Afterloop firstvectorpointer2d5195c/63 is stored
as defaultblock+2b8 at2d51966. Leafdefaultgetter2d56a10 reads+2b8.
Audit report scopes this as initial_table_default_bits=0, not proof of arbitrary
customregistry default overrides. Existing sand_type enumproof maps0normal1red.
State refresh2d4ed70 readsstatebits at2d4ef33; no directstatebitswrite observed.

Other inspected leaves:2d56910 copies propertyID fromproperty+8 toblock+298
(sandregistration2c7acd8/2c7ace7). It does not itself choose a default state.
Baseconstructor2d519a0 initializes+2b8 NULL at2d51c29; actual table generation
fills it later. Default override/replacement2d57150 also assignsfirstvectorentry
at2d571b9; avoid generalizing vanilla models to custom registries.

Next connect actual seeded terrain block arrays to registry tokens and build
biome/provider contexts for the existing default surface chunk stage. The new
binder resolves registry metadata, not builder selection, provider caps,
cold flags, adjustment intervals or first-column MT entry position. Close the
nested pre-surface provider MT audit; add specialized surface builders and
remaining features/population. Independent game parity is still required.
Full goal active/incomplete; all work savedlocally/uncommitted, including
essential untracked files. Preserve the entire working tree.

## Previous handoff: named surface material facts, 2026-11-14

Added getBedrockSurfaceTypeFactsModel(release,name,sandVariant,output). It
supports25vanilla block-type names: the12distinct terrain block names (granite
is a stone property, not a separate named type), all13installed biome surface
material names, plus bedrock/sandstone/red_sandstone. Optional minecraft: prefix.
Explicit sandVariant0=normal/1=red; non-sand types require0. Unknown names are
UNSUPPORTED; invalid args preserveoutput. It resolves type/material facts only,
not arbitrary properties, default state selection or numeric runtime palettes.
Existing terrain enum facts API remains available for granite's symbolic token.

New types: grass53fd970 kind1, dirt53fd978 kind1, mycelium53fdd08 kind1,
snow53fdc08 kind22, crimson_nylium53fe868 kind3, warped_nylium53fe870 kind3,
ice53fdc00 kind19, netherrack53fdc58 kind3, sand53fd9c0 kind15,
gravel53fd9c8 kind15, bedrock53fd998 kind3, sandstone53fda38 kind3,
red_sandstone53fdf58 kind3. These all have aboveGapFlag0; terrain water/lava
facts retainflag1. This closes lookup coverage for the13asset material names,
not full surface generation. Registry state tokens remain caller-supplied.

Integration test now builds actual grass/dirt/ice/sand/etc facts, loads the
saved plains asset parameters, binds them to named states, and runs column
replacement. Icekind19 sets reference height without the gap flag; snowkind22
sets neither, verified separately from the fourfluid kinds. Additional tests
preserve named solid materials, sand normal/red variants, namespace handling,
unknownnames and atomic errors. Fresh GCC26/26 and optimized Zig26/26 pass;
no live sessions remain. All changes locally saved/uncommitted.

Read-only tests/bedrock_surface_facts_audit.py now passes170decoded instruction
checks plus22initial material slots and name/vtable bytes. Added complete
string/hash/registration/wrapper/handle links for grass,dirt,mycelium,snow and
bothnyliums; actual name LEAs were corrected from scanner opcode candidates.
The exact rows are saved in the script and older entry below.

Grass wrapper2ccb140 calls2e01970 at2ccb237. Materialvector+8 load2e019ad
->r9 at2e019b1 ->base2d519a0 at2e019bd, provingkind1.
Ice registration2c8197d writesfalse tostack5b, r8pointer2c8198d ->wrapper2cdef20
at2c8199a/2c8199a+7. Wrapper savesr8 tor15 at2cdef4a, loadsflagtor9d at
2cdf008 ->2e07080 at2cdf016. It savesr9b toedi2e07099, computes19+flag
at2e070b1, loads material2e070c5, forwardsr9 2e070c9, basecall2e070d5.
Thus ordinary ice is kind19, not kind20. Audit checks this path.
Bedrock wrapper directvector+18 load2cccfd2 ->r9 2cccfd6 ->base2cccfe3.
Snow helper material22 chain and dirt/mycelium/nylium traces are now in audit.

Reproaudit: python -B tests/bedrock_surface_facts_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe ononecommandline. No game code ran.
Native block registry audit136 and surface material field audit remain separate
checks; no claim that all blocks/custom registries are understood.

Next bind caller named states into the complete indexed facts/global registry
and feed actual terrain chunk output plus biome/provider contexts into the
surface chunk stage. Sand state properties/default mapping needs explicit
handling; type facts alone must not silently accept unknown state JSON. Close
nested biome-provider/pre-surface MT consumption before deriving first-column
stream automatically. Specialized builders, provider/structure state collection,
features/population and independent game parity remain. Full goal active.

## Previous handoff: terrain-to-surface facts bridge, 2026-11-14

Added getBedrockTerrainSurfaceFactsModel(release,block,output). The13symbolic
BEDROCK_TERRAIN_* states can now populate the initial surface registry facts
without guessed runtime palette IDs. Airkind0 flag0; stone/deepslate/ores/raw
ore blocks/tuff kind3 flag0; water/flowing_water kind5 flag1;
lava/flowing_lava kind6 flag1. Granite uses native stone type53fd928, not a
separate block type. Variant initialized0 is unused for these terrain states.
Additional surface material registry states still need separate binding.
Invalid release/block/null output is rejected atomically.

Behavioral integration tests in bedrock_blending.c use all13facts: water vs
lava reference height, all4fluid gap flags converting sand above, deepslate
and ore preservation, granite treated as stone, and atomic argument failures.
Fresh GCC26/26 and optimized Zig26/26 pass. No production edits since those
successful builds. Full worldgen remains active/incomplete.

Expanded tests/bedrock_surface_facts_audit.py to99decodedinstruction checks
plus22material slots and sand serializervtable/name bytes. It passes. New
chains close water/lava/flowing states, deepslate, copper ore, deepslate iron
ore, raw blocks, tuff and air material provenance. Air wrapper2cc9fa0 saves
r8 at2cc9fd2 ->r9 at2cca090 ->309fdf0 at2cca09d ->base2d519a0 at309fdfd.
Rock wrapper direct material loads: deepslate2d24f12/r9=2d24f16/basecall2d24f23;
copperore2ccedc2/2ccedc6/2ccedd3;deepslateiron2d25522/2d25526/2d25533.
Rawblocks/tuff wrapper2cc7e00 savesr8 at2cc7e32 ->r9 at2cc7ef0 ->base2cc7efd.
Their caller material3 sequences and fluid wrapper chains are encoded in audit.

Correction to earlier notes: global53ffe28 is property ID67 (0x43), NOT a
pointer. The previous RIPscan missed C7 immediate MOV stores. Constructor
2eade30 writes immediate67 at2eade3d; propertyobjectbase53ffe20, vtable51ae140.
Staticinitializer7ca390 loads sand_type string43b5db8 at7ca3be, count2 at
7ca3dc, calls2eade30 at7ca3e7. Serializer vtable+8=2eadda0, calls enum map
2e91fa0 at2eaddc9. Enum map0=normal string42c592c (zeroesi at2e91fce,
store2e92133, stringload2e9214e),1=red string42d0080 (valuestore2e92169,
stringload2e92188). Getter300a7e0 searches this numeric key inblock+248 tree,
thenextracts statebits+8; no runtime pointer should be read from53ffe28.
Previous BSS read failure remains expected for static PE data.

Additional next-step discovery (not yet encoded in audits):

| Name | String RVA | Hashed name | Name init/load | Hash store | Registration/name load | Wrapper | Handle assignment / handle |
| --- | --- | --- | --- | --- | --- | --- | --- |
| grass | 42c8638 | 4e271e0 | 7063b0/7063b1 | 706425 | 2c7973d | 2ccb140 | 2c7987c / 53fd970 |
| dirt | 42c7978 | 4e25c80 | 703110/703111 | 703175 | 2c798b7 | 2ccb710 | 2c79a4c / 53fd978 |
| mycelium | 42c9840 | 4e291f0 | 70af80/70af86 | 70afd5 | 2c84cce | 2ce7ce0 | 2c84df3 / 53fdd08 |
| snow | 42cb170 | 4e2bad0 | 710fc0/710fc1 | 711025 | 2c81b43 | 2cdf4e0 | 2c81c49 / 53fdc08 |
| crimson_nylium | 42c71c8 | 4e24f00 | 701180/701186 | 7011d5 | 2ca1489 | 2d17300 | 2ca15b4 / 53fe868 |
| warped_nylium | 42cbdc8 | 4e2d0f0 | 714420/714426 | 714475 | 2ca15e1 | 2d17300 | 2ca170c / 53fe870 |

Name-load candidates above from generic byte scanner can point at opcode after
prefix; decode from function start to get actual instruction address. Multiple
namespaces initialize the same string many times. Broad scanning generated
hundreds of unrelated initializers; constrain name-hash range6f0000..720000 and
verify selected hashed name is used by block registration, rather than taking
the first string xref. Warped string also appears at6f1d30 ->4e21298, NOT the
block registry hashed name used here. No code/client execution occurred.

Dirt material vector+8 at2ccb822 ->r9 2ccb826 ->base2ccb833 (kind1 flag0).
Mycelium analogous2ce7df2/2ce7df6/2ce7e03 (kind1 flag0).
Nylium shared wrapper2d17300 vector+18 at2d17412 ->r9 2d17416 ->base2d17423
(kind3 flag0). Grass wrapper2ccb140 ->2e01970 at2ccb237; follow that next.
Snow wrapper2cdf4e0 vector+b0 at2cdf5f2 ->r9 2cdf5f9 ->base2cdf606; slot22
is built via helper2c5ca50, called2c57be5 withkind22 set2c57bda. Helper copies
kindat2c5ca90/92, setsbyte+8 false2c5ca9b, appends2c573a0 at2c5cac4.
So snow material kind22/flag0; only+6 modified after registration at2c57bea.
This closes why simply matching direct appends beyondslot21 misses snow.

Next finish identities/materials for remaining biome asset states (grass,dirt,
mycelium,snow,crimson_nylium,warped_nylium), default sandvariant binding and
ice/builder-specific facts. Then close provider MT audit and join actual
terrain chunk output to biome/provider contexts and default surface chunk API.
Specialized builders, features/population and independent game parity remain.
Work saved locally/uncommitted; preserve tracked and essential untracked files.

## Previous handoff: default surface chunk stage, 2026-11-14

Added applyBedrockDefaultSurfaceChunkModel in bedrock_noise.c/.h. It applies
all 256 default-builder columns using one explicitly positioned shared MT.
Contexts/noise/result metadata use Z*16+X; block buffers use
(X*16+Z)*height+Y. Traversal is X outer/Z inner, matching native3244f90.
Each column delegates floor2..5/thickness/conditional sand draws to the seeded
column model. The chunk transaction commits blocks, stream and all column
results together; a failure in the last column preserves every output and RNG.
In-place block output is supported. Height1..32768; floorState token must be
valid in every supplied context. No automatic builder/provider/biome selection
or earlier-stream skip assumption was added. This is a chunk stage, not full
world-seed-to-chunk generation. Other surface builders still need implementation.

New independent tests/bedrock_surface_chunk_export.py uses NumPy MT and the
separately transcribed Python column oracle. Fixtures cover two whole chunks,
seeds from chunk(-8,11)/skip137 and chunk(13,-7)/skip911, all512columns,
full64-block per-column hashes, floor/thickness/sand counts and next4MTwords.
Tests verify block/noise index transpose, continuous draw order, in-place output,
late-column atomic failure, invalid release/height. New generated header is
bedrock_surface_chunk_fixtures.h, included in tests/bedrock_blending.c.
Reproduce: python -B tests/bedrock_surface_chunk_export.py | Set-Content
-Encoding ascii tests/bedrock_surface_chunk_fixtures.h (one command).
Fresh GCC26/26 and optimized Zig26/26 pass following implementation. No live
sessions remain. git diff --check passes except normal line-ending warnings.

Also added read-only tests/bedrock_surface_facts_audit.py; passes25decoded
instruction checks plus22initial material slots. Material vector begin53effc8,
end53effd0,capacity53effd8. Initializer2c57420 constructs20byte records;
first22appends have kind0..21 and byte+8 false except kinds5/6 true.
Do NOT assume later slot index always equals kind: subsequent kinds have gaps
and helpers. Append2c573a0 transfers ownership into vector, realloc2c5c8b0,
replacement2c5d6e0. Leaf2c57370 is a MATERIAL ACCESSOR, not a throw helper:
returns vector[index], with observed unsigned index>size fallback1. No unwind
record; inspect rawobjdump2c57370..2c57397. Don't simplify its boundary check.

Confirmed constructor material chain: sand wrapper2cce080 loads vector+78 at
2cce192 ->r9 at2cce196 ->base2d519a0 at2cce1a3; gravel2cce6a0 analogous
2cce7b2/7b6/7c3. Stone wrapper2ccab40 uses vector+18 at2ccac52 ->r9 at
2ccac56 ->base at2ccac63. Netherrack2ce1e50 uses+18 at2ce1f62 ->r9 at
2ce1f66 ->base2ce1f73. Base2d519a0 storesr9 toblock+d8 at2d51a88.
Thus sand/gravel materialKind15/aboveGapFlag0, stone/netherrack kind3/flag0.
Surface readsblock+d8 at309ca33 andmaterial+8 at309ca3a; kind read309cd39/40.
Audit reports all_block_materials_proven=false,state_variants_proven=false.
Run with --exe <pinned-exe> --objdump C:/msys64/mingw64/bin/objdump.exe.

Additional inspected but not yet audit-closed constructor paths:
water registration2c7a45e setsmaterial5 ->2c57370 at2c7a463 ->stack5788 ->r8
at2c7a47b ->wrapper2ccdaa0 at2c7a492. Lava2c7a94c sets6 ->accessor2c7a951
->stack58a8 ->r8 at2c7a969 ->samewrapper2c7a980. Wrapper savesmaterialr8
and forwardsr9 at2ccdb90 ->2f016b0 at2ccdb9d ->base2d519a0 at2f016c5.
Flowingwrapper2ccd4c0 forwardsr9 at2ccd5b0 ->2f016b0 at2ccd5bd; inspect
registration caller toclosemateriallink. Sandstone/red_sandstone registration
2c7c0db/2c8cd80 setmaterial3 ->accessor ->r8 ->wrapper2cd1020, forwardsr9
at2cd1110 ->base2cd111d. Icewrapper2cdef20 ->2e07080; material index is
19+boolean constructor flag, check registrationflag to distinguish ice kinds.

State variant getter300a7e0 uses property pointerglobal53ffe28 and statebits+8,
block+248 property layout tree. No direct global MOVstore found; it lives in
unbacked/BSS RVA, so reading a staticqword fails. Likely aggregate/indirect
initialization needs tracing; no property-name claim made. Existing generic
RIPscanner found reads at284889a,2ffda5e,2ffdb4e,300a7fc. Initial failed
staticread gave Unmapped RVA; this is not evidence of absent runtime property.

TEMP scratch: cubiomes-material-table-init.asm (UTF16 fromPowerShell),
cubiomes-material-2d519a0.asm and-material-2d2fe50.asm (UTF8 Python).
Next finish material/variant registry binding and pre-surface provider MT audit,
then feed actual terrain output and biome/provider contexts into this new chunk
stage. Specialized builders/features/population and independent game parity
remain outstanding. Full goal active/incomplete; all work saved uncommitted.

## Previous handoff: surface registry identities, 2026-11-14

User resumed the full goal after the documented pause. Goal active/incomplete.
Expanded tests/bedrock_block_registry_audit.py from 91 to 136 decoded instruction
checks; pinned-client read-only audit passes. No executable client code ran.
Confirmed surface globals: 53d0fe0=sand, 53d0ff0=gravel, 53d0cc0=sandstone,
53d13a8=ice, 53d0548=red_sandstone. Special types: 53fd998=bedrock,
53fdc58=netherrack. All names have minecraft: prefix. Header globals comment
now names these bindings; state tokens remain caller-owned, not runtime IDs.

Repro: python -B tests/bedrock_block_registry_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe (one command). This checks exact
name bytes, string-to-hashed-name initializer, constructor name load, handle
assignment, global load/store, direct default-state +2b8 loads (four surface
states), and red_sandstone helper chain f1aad0/cc2b00/2d56a10.

New trace table (all RVAs; full rows also encoded in the audit):

| Name | String | Hashed name | Name load | Hash store | Constructor name load | Handle assignment |
| --- | --- | --- | --- | --- | --- | --- |
| bedrock | 42c5f10 | 4e22f20 | 6fc586 | 6fc5d5 | 2c7a027 | 2c7a1d4 |
| sand | 42cad18 | 4e2b350 | 70fdda | 70fe15 | 2c7abeb | 2c7ad48 |
| gravel | 42c8608 | 4e27240 | 7064b6 | 706505 | 2c7ad83 | 2c7aec4 |
| sandstone | 42cad00 | 4e2b380 | 70fe36 | 70fe85 | 2c7c108 | 2c7c262 |
| ice | 42c89d0 | 4e277e0 | 7071f9 | 707235 | 2c8199a | 2c81b08 |
| netherrack | 42c9af8 | 4e29670 | 70ba06 | 70ba55 | 2c8264d | 2c8278c |
| red_sandstone | 42caad8 | 4e2af60 | 70f466 | 70f4b5 | 2c8cdad | 2c8cf07 |

Native constructor IDs observed: bedrock7, sand12, gravel13, sandstone24,
ice79, netherrack87, red_sandstone179; these are legacy IDs, not palettes.
Registry name identities are resolved; material kind/above-gap flags and state
variant extraction still need native provenance before automatic facts binding.
Next trace those facts and/or close nested biome-provider MT consumption, then
join seeded terrain/surface chunk paths. No zero-skip assertion is justified yet.
Latest production GCC/Zig 26/26 baseline is unchanged; only audit and comments
changed this turn, so full suites were not repeated. No live sessions remain.
Everything saved locally and uncommitted; preserve essential untracked files.

## Paused handoff: native surface material audit, 2026-11-14

User requested documentation and continuation later. Stop implementation here.
Bedrock 1.18.30 support remains incomplete; this checkpoint supersedes earlier
next-step statements. Everything is saved locally, uncommitted; important
implementation, fixtures and documentation are untracked. Preserve the entire
working tree. Do not reset/clean, discard files, or assume a remote backup.
No build, client or tool sessions remain running. No external blocker is known.

### Latest completed work and evidence

Added `tests/bedrock_surface_material_audit.py`, a read-only pinned-executable
audit. It passes and proves the native schema adapters and packed material order:

| Field | Record offset | Adapter constructor | Adapter vtable | Invoke RVA | Packed offset |
| --- | --- | --- | --- | --- | --- |
| top_material | 0x0 | 0x2fbcca0 | 0x51d4d40 | 0x2fc8db0 | 0x0 |
| mid_material | 0x70 | 0x2fbcd50 | 0x51d4d70 | 0x2fc8d40 | 0x8 |
| sea_floor_material | 0xe0 | 0x2fbce00 | 0x51d4ce0 | 0x2fc8cd0 | 0x10 |
| foundation_material | 0x150 | 0x2fbceb0 | 0x51d4d10 | 0x2fc8c60 | 0x18 |
| sea_material | 0x1c0 | 0x2fbcf60 | 0x51d4e00 | 0x2fc8bf0 | 0x20 |

Schema registration is 0x2fa8310. Invokes assign records through 0x2ba8640.
Pack function 0x2fa6340 reads each resolved state at record+0x60; depth moves
from component+0x230 to pack+0x28. Audit checks SHA, field bytes, registration,
vtable/invoke pointers, record assignments, resolved pointers and pack stores.
It explicitly reports runtime_state_id_mapping_proven=false. This closes the
field-to-slot question for bindBedrockSurfaceMaterialsModel, not runtime IDs.

Reproduce without executing client code:

```powershell
python -B tests/bedrock_surface_material_audit.py --exe "$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe" --objdump C:/msys64/mingw64/bin/objdump.exe
```

Last production validation remains fresh GCC 26/26 and optimized Zig 26/26
following asset-to-state binding tests. No production code changed after that;
only static research/audit and documentation. Independent fixtures validate
models against separately transcribed references, not comprehensive game parity.

### Exact next investigation

Continue mapping surface globals to named registry states. Static initializer
0x2c6cf30 establishes the following links; names are NOT proven yet:

| Global | Registry handle | Handle load | Default +0x2b8 load | Global store |
| --- | --- | --- | --- | --- |
| 0x53d0fe0 | 0x53fd9c0 | 0x2c6d119 | 0x2c6d135 | 0x2c6d13c |
| 0x53d0ff0 | 0x53fd9c8 | 0x2c6d143 | 0x2c6d15f | 0x2c6d166 |
| 0x53d0cc0 | 0x53fda38 | 0x2c6d311 | 0x2c6d32d | 0x2c6d334 |
| 0x53d13a8 | 0x53fdc00 | 0x2c6dc95 | 0x2c6dcb1 | 0x2c6dcb8 |

Global 0x53d0548 uses handle 0x53fdf58 (LEA 0x2c6ece9), helpers
0xf1aad0 / 0xcc2b00 / 0x2d56a10, store 0x2c6ed09. Trace these handles in
registry constructor 0x2c79530 to IDs/name objects and their name initializers;
extend tests/bedrock_block_registry_audit.py only after confirming identities.
Also resolve type handles 0x53fd998 (surface skip/floor) and 0x53fdc58
(above-gap deep-filler exclusion). Do not guess names from behavior.
TEMP scratch: cubiomes-block-global-init.asm and cubiomes-block-types-init.asm.
Regenerate with bedrock_native_probe.py --function if missing. PowerShell >
produces UTF-16 scratch output; decode accordingly when searching in Python.

### Remaining integration and limits

1. Finish registry facts and pre-surface MT consumption audit. Existing RNG
   audit deliberately reports full_pre_surface_consumption_proven=false;
   no zero-skip claim is justified by the current scoped dead-argument proof.
2. Join seeded terrain/surface grids, biome material binding, provider height
   caps, builder selection and correctly positioned shared MT into chunk output.
   Current column APIs still take explicit context and positioned state.
3. Implement remaining specialized surface builders and structure/provider
   metadata collection, then remaining block placement/features/population.
4. Establish independent game parity before promoting approximate public
   terrain/viability paths or claiming complete Bedrock support.

Existing implemented stages and detailed evidence remain in the entries below,
BEDROCK_SUPPORT_PLAN.md and bedrock-noise.md: climate/biomes/caves, density,
noodles/ore, aquifers, structure adaptation, base stone, symbolic block selection,
surface noise/assets/column models and explicit structure models. Surface assets
cover 84 files, 70 explicit parameter records and 13 material names; presence
of parameters does not identify the builder. Numeric runtime palettes remain
unresolved. BedrockTerrainState contains interior pointers: initialize at its
final address and never copy/move it. Preserve float rounding boundaries.

Resume using this file first. Keep pinned-client inspection static/read-only;
do not launch or execute client code or mutate worlds. Preserve unrelated
silence.exe, silence.pdb and silence_trim_find.c. Build successfully before
ctest after code changes; inspect build failures instead of testing stale
binaries. Latest commands, pinned SHA and older implementation details follow.

## Previous handoff: surface asset-to-state binding, 2026-11-14

Added BedrockSurfaceNamedState and bindBedrockSurfaceMaterialsModel. It
binds the saved asset parameters to explicit caller registry tokens by exact
material name and canonical properties JSON. Output is the five-state pack
and sea-floor depth for the column model. Missing matches return UNSUPPORTED;
conflicting tokens for one consumed name/properties pair return INVALID_ARGUMENT.
Duplicate identical mappings are accepted; token0 is valid, UINT32_MAX is
reserved. All failures preserve output. No default-state substitution or
automatic registry discovery is performed.

Tests verify plains and beach, a distinct properties variant, duplicate and
conflicting mappings, missing material, token0 and atomic errors. Fresh GCC
26/26 and optimized Zig26/26 pass. All sessions terminal; work uncommitted.
The production path can now obtain70biome asset records and bind them to an
explicit registry instead of manually assembling each pack. Native schema
offset correspondence and automatic registry facts remain separate work.

Revisited provider324f6c0: calls33ad790 for sampled climate data and3212f70
for classifier lookup, then caches/fills biomes. No direct MT draw observed
in inspected path, but this does not close the nested consumption audit.
No new proof or zero-skip claim was added to surface_rng_audit.py. Earlier
dead-argument and provider-dispatch findings below remain valid and scoped.

Next finish native material field-slot proof and map vanilla material names
to state facts/global bindings; then join the seeded terrain/surface grids,
provider caps, biome builder selection and shared stream. Full generation
still requires other surface builders, structure/provider state, population
and independent game parity. Goal active and incomplete.

## Previous handoff: pre-surface RNG argument audit, 2026-11-14

Added read-only tests/bedrock_surface_rng_audit.py. It passes17decoded
instruction checks plus pinned executable hash and concrete provider pointer.
It explicitly reports full_pre_surface_consumption_proven=false. This turn
added audit/evidence only; production baseline remains fresh GCC/Zig26/26.

Confirmed modernvtable5241208 slot170=3354b10 (aquifer constructor), not
3354bc0 (slot168). The latter was an initial wrong-slot candidate, scratch
pre-surface-density-init.asm; don't treat it as the actual callback. 3354b10
allocates50byteaquifer via33add30 usinggenerator+550/provider/coords;
it receives no explicit surface MT pointer.

Modernslot198=3355d90 forwards arg5 (aquifer-factory result, corrected by the
2026-11-26 note above) only at3356730/3356734 to3353fc0 arg6.
Save3355ddf/3355de6 from rbp+2280 to rbp-10; nootheruses
ofthatlocal. 3353fc0 pushes8bytes/sub50, soarg6 lives atcurrentrsp+88.
Its entire decoded body never reads or takes the address of thatslot. Final
selection uses private position-derived streams instead. Audit records those
anchors and asserts the unused stack slot stays unreferenced in pinned code.
This is a scoped dead-argument check, not arbitrary whole-program alias proof.

Modernslot120 getter3356b10 returns generator+c20 provider. Factory3356b20
can build explicit delegatevtable520ba78 (virtual8=309b130) ordefaultwrapped
climateprovider. Default path33577f2->3358f90->33594c0 builds climate state,
then335780e->3359080->3359630 wraps it withvtable5241188. Itsvirtual8 is
324f6c0, matching chunkcall32455ea. 324f6c0 fills biome/height data; relevant
helpers33ad790,3212f70, d64e90,2edd9c0,2b14f90. No direct MTdraw calls
seen in this function, but nested/provider accesses remain to audit. Don't
replace that remaining investigation with an assumed skip count.

NewTEMPdisassemblies(cubiomes- prefix):pre-surface-aquifer-init.asm3354b10;
pre-surface-provider-factory.asm3356b20;pre-surface-provider-delegate.asm
309b130;pre-surface-provider-ctor.asm3358f90;pre-surface-provider-wrapper.asm
3359080;pre-surface-climate-provider.asm33594c0;
pre-surface-height-provider.asm3359630;pre-surface-biome-fill.asm324f6c0.
Data526bbc0/526ba20 in factory are climate intervals, NOTvtables; an initial
pointerdump gave negativeRVAs and was discarded. Concretevtable is5241188.

Run `python -B tests/bedrock_surface_rng_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe` on onecommandline. No live
sessions; all work uncommitted. Next close provider/helper consumption audit
and continue actual registry/material mapping and seed-to-surface integration.
Full worldgen goal remains active/incomplete; no external blocker.

## Previous handoff: shared MT surface stream, 2026-11-14

Added initBedrockSurfaceRandomModel and applyBedrockSeededSurfaceColumnModel.
The initializer reproduces the initial chunk-stage MT seed, with32bit wrap:
`chunkX*341872712 + chunkZ*132899541`. No world seed is added here.
These are NOT the region-placement constants341873128712/132897987541;
do not reuse bedrockRegionSeed. Initial stage state is not yet proven to be
the first surface-column state because earlier callbacks can consume it.

The column wrapper takes an already positioned BedrockRandom. It consumes
one raw word for floorDepth2+(word&3), writes the explicit floorState at
bufferY0..depth-1, consumes one float for thickness, then consumes only the
bounded4 draws required by sand continuation. Thickness is native float
`trunc(noise*float(1/3)+randomFloat*.25+3)`. It uses a private stream copy
and commits column/RNG/result together on success. Explicit context supplies
materials, registry facts, provider cap and flags; no RNG-consuming dynamic
material expressions are evaluated by this wrapper. Other builder variants
can have a different schedule. Driver order is localX outer/localZ inner.

Independent NumPy MT fixtures added to surface_column exporter/header:
256 seeded columns, negative/positive chunk coordinates, varying initial
skip counts, noise and prior explicit context cases. Verify every block,
floor/thickness/sand count and next4MTwords. EarlyNaN and lateinvalidcontext
preserve column/RNG/result; invalid seed args preserve stream. Fresh GCC26/26
and optimized Zig26/26 pass; no live sessions remain. Work uncommitted.

Evidence: chunk stage3245390 computesseed32454d4/32454dc(add32454e3),
seedscratch+a1830 via c3f1e0 at32454ec. Scratch+a1810 wrapper owns the same
inner MT at+20: ctor f04020 storesvtable501ce60 andconstructsinner+c20
(wrapper+20, not generator offset). Scratchowner32632e0 callswrapperctor.
Raw floor drawc3f280 at32451a4 usesinnerstate. Wrappervtable501ce60+28
=>ef79f0: rawMTword to double times2^-32 thenfloat. +8=>ef7aa0:
rawMTword modulo unsignedbound. These match existing bedrock_rng primitives.
Seedc3f1e0 native lazyinitialization398words produces standardMTstream;
existing MT tests/independent NumPyfixture comparisons support this mapping.

Before324573b calls surface driver3244f90, chunkstage invokes generator
virtual170 at32455d7, virtual120-related callback32455ea andvirtual198 at
32456b8. The last receives scratch+a1810 explicitly (stackarg5). Trace
those callbacks' RNG consumption before claiming worldseed/chunk-to-surface
entry parity. Mainmodernvtable5241208+198=>3355d90, likelythisthirdcall;
verify argument use there. Surface seed alone cannot skip this stage audit.

TEMP scratch(cubiomes- prefix):surface-chunk-stage.asm3245390,
surface-rng-owner.asm32632e0,surface-random-wrapper.asmf04020.
surface-floor-rng-draw.asm isemptyfromleafprobe; c3f280 requiresrawobjdump.
Earlier commentary briefly likened the constants to classic region mixing;
decimal decoding corrected that before implementation. Header/code use the
verified native constants above. Next registry/material mapping and complete
pre-surface consumption/provider integration. Full goal active/incomplete.

## Previous handoff: vanilla surface material assets, 2026-11-14

Found pinned installed biome definitions under
`$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/data/definitions/biomes`.
There are84JSONfiles;70 explicitly contain minecraft:surface_parameters.
Added tests/bedrock_surface_asset_export.py and generated
tables/bedrock_surface_parameters_1_18_30.h, plus source SHA256 manifest
tests/bedrock_surface_asset_manifest.json for all84files. Export handles
JSON comments/trailing commas while preserving quoted content; parser check
includes a quoted URL with comma/brace. All70records use default block states
(canonical propertiesJSON `{}`). Thirteen distinct material names occur.

Added getBedrockSurfaceParametersModel, BedrockSurfaceParameters and
BedrockSurfaceMaterialName in bedrock_noise.c/.h. Lookup accepts identifier
with optional minecraft: prefix. Returns material names/properties in order
top,mid,sea_floor,foundation,sea plus seaFloorDepth. Strings have static
lifetime. Missing explicit parameter records/unknown identifiers return
UNSUPPORTED atomically; no arbitrary biome/default fallback. Specialized
surface builder selection remains separate, including Nether asset records.
Tests check plains/beach materials, optional prefix and atomic errors.
Fresh GCC26/26 and optimized Zig26/26 pass. External `--check` validates
saved table and all84asset hashes without writes. No live sessions remain.

Reproduce (one command line; omit --check only when intentionally regenerating):
`python -B tests/bedrock_surface_asset_export.py --biomes <pinned-version>/data/definitions/biomes --output tables/bedrock_surface_parameters_1_18_30.h --manifest tests/bedrock_surface_asset_manifest.json --check`.
Plains facts: topgrass,middirt,sea_floorgravel,foundationstone,seawater,
depth7 (all minecraft:). Beach top/midsand,otherwise same. Asset names/order
are factual; mapping those names to native block-state facts still open.

Native leads examined:2fc0cd0 is a leaf constructor initializing empty
material records, not a proof of vanilla grass/dirt defaults; rawobjdump
needed (probe --function hasno unwind). Schema path3268010->326df00
allocates/refcounts238bytewrapper, then3279c90 builds nested schema; do not
mistake schema-wrapper offsets for material record offsets. String
top_material43c2560 has MOVSD references2fa6be2/2fa8396, notLEAxrefs.
2fa8310 and2fa69xx register/deserialize material field adapters; captured
wrapper2fbcca0 vtable51d4d40 invokes2fc8db0, whichcalls2ba8640 toassign
a material record. Native field-slot mapping needs that adapter chain or
explicit schema getters, not unexamined offset coincidences.

NewTEMPdisassemblies(allcubiomes- prefix):surface-material-defaults.asm
emptyfromleafprobe;surface-material-schema-fields.asm3268010;
surface-material-field-names.asm326df00;surface-material-fields.asm3279c90;
surface-material-deserialize.asm2fa69xx;surface-parameters-register.asm
2fa8310(overwrites earlier samefilename, nowmaterialschema code).
One inline shell parser-check command failed quoting before execution;
rerun with literal PowerShell here-string passed. It did not modify files.

Next resolve native registry facts/material slot correspondence, surface RNG
and provider-height schedule, then seed-to-surface integration. Other builders,
floor, structure state/population and game parity remain required. Full goal
active/incomplete, all work uncommitted.

## Previous handoff: surface column model implemented, 2026-11-14

Added `applyBedrockSurfaceColumnModel` in bedrock_noise.c/.h. It implements
the transcribed309c880 loop with explicit registry facts, five materials,
ordered interval overrides, steep override, provider-capped start index,
sea/reference mode, freezing, sand continuation and updates above gaps.
Block-state IDs index caller-supplied facts. Facts carry the native registry
handle RVA, material kind/flag and variant; they are not palette IDs.
The seven global-state bindings are explicit in header order. Missing interval
overrides use UINT32_MAX; state0 remains a valid token. Column Y is native
buffer Y, not an implicit world coordinate.

Bounded4 draws are supplied explicitly and only consumed on sand continuation.
The API reports drawsUsed; insufficient draws/invalid inputs preserve both
output and draw count. It copies the column before processing, permits input/
output aliasing, and reports allocation failure. Height1..32768; sea level,
thickness and material depth currently limited to signed-short values.
Native signed32 subtraction/addition wrap is retained with surfaceSub,
including the reference sentinel INT32_MIN+1000. No seeded surface RNG or
material/provider discovery has been inferred yet.

Independent tests/bedrock_surface_column_export.py generates256 complete
64-block output columns and exact draw counts. Cases exercise all implemented
branches:21 sand draws,534 freezing events,4372 interval matches, both above
variants, unchanged third variant,21 above-material replacements,1148 skipped
blocks, air resets and top/filler/deep layers. Inputs cover overlapping ordered
intervals, steep overrides, provider caps, reference modes, negative/large
depth/thickness, all reference-material kinds and the excluded above-gap type.
Tests also verify aliasing and atomic invalid-coordinate/draw-exhaustion paths.
A targeted1024-block case reaches sand continuation atY999 with distance
INT32_MAX and draw1: remaining wraps toINT32_MIN and deeper blocks use the
deep filler. This avoids C signed-overflow UB while matching native arithmetic.
Fresh GCC26/26 and optimized Zig26/26 pass; no live sessions remain.

Next derive the vanilla material fields/defaults and registry facts, connect
the native surface RNG/height-provider schedule, then join this column model
to the owned seeded terrain and surface-noise grids. Also implement other
surface builders and the bottom floor; the new explicit model alone does
not establish complete surface or game parity. Existing world structure/
population gaps remain. Full goal active/incomplete; work uncommitted.

## Previous handoff: surface loop branch transcription, 2026-11-14

Read all309c880 branches andmappedstackarguments; no productionchange or
newtestrun. BaselinefreshGCC/Zig26/26 remains. Implementthefollowingnext
with explicit registryfacts/materials/providerinputs andindependentfixtures;
do notsilentlyskip optionalbranches orsubstituteJava surfacebehavior.

Materialpack from2fa6340:5resolvedblockstatepointers at+0,+8,+10,+18,+20
andint32depth at+28. ConstructorcopiesDataDrivenBiomeSurface5records stride70
andfield230. Native pack function resolvesrecord+60, lazyupdatesflag+69,
thenstoresmaterialpointer. Thuspack+28 isint32, NOTsixthblockpointer.
Likelysemanticnames top/filler/deepTop/deepFiller/fluid; retainoffsets until
assetfieldmapping provesnames. Scratchcubiomes-surface-material-pack.asm
is2fa6340.

309c880 entryargs:rcx=materialpack,rdx=optionalsteepoverrideblock,
r8=orderedadjustmentvector,r9=explicitRNG;stackarg5=blockbuffer,
6=XYZpointer,7=seaLevelshort,8=layerThicknessint,9=coldflag,
10=referenceModeint(context+30),11=lowerScanBound(context+34),
12=heightprovider(context+38),13=aboveGapUpdates(context+40).
After6pushes/subb8, args5..13 arecurrentrsp+110..150. Bufferheight+14,
depthstride+18; columnindex=(localX*depth+localZ)*height+Y. StartYheight-1,
capwithsignedshort(providerHeight-providerOrigin) ifproviderhascolumn.
LoopwhileY>lowerScanBound(exclusive). Nativeheight/worldoriginsemantics
needmatchingcallcontext, notassumingYisabsolute. RNGsurfacefloordraws
werealreadyconsumedbydriver beforethisloop.

State:remaining=-1;lastReference=0x800003e8 (signedsentinel). Mutabletop/
fillerstartpack0/8. Deepfillerpack18,fluidpack20,depthpack28.
Registryobjectidentity comparescurrentblock+10 againstglobalhandles.
Handle53fd998 is skippedentirely (preserveslayerstate); identitynotyet
namedhere. Air53fd8b8 resetsremaining=-1 andsentinel. Fornonair with
adjustments, resetcurrent5materials/depthfromoriginalpack eachiteration,
thenapplyallinclusiveYinterval records stride38 ininputorder;nonnull
blockfields+8/+10/+18/+20/+28 overridecorresponding5slots. Lastmatching
nonnullwins. Ifsteepoverrideexists, itsetsbothtop/filler(currentandmutable).

Reference=seaLevel whenreferenceMode!=0, elselastReference. Onlystone
handle53fd928 enterssurface-layerreplacement. Onfirststone(remaining==-1):
if thickness<=0 mutabletop=air,mutablefiller=deepFiller; elseifYin
[reference-4,reference+1], resetmutabletop/filler tocurrentadjustedtop/filler.
IfY<reference andmutabletoptypeisair, replaceitwithcurrentfluid; iffluid
pointerequalsglobal53d1070 andcoldflag, useglobal53d13a8 instead.
remaining=thickness. Y>=reference-1 writesmutabletop. LowerY writes
material+10 ifY<reference-depth-thickness (alsoresetmutabletop=air,
mutablefiller=deepFiller), otherwisemutablefiller. Subsequentstonewith
remaining>0 writesmutablefiller anddecrements. Atzero, iffillerobject
matcheshandle53fd9c0, drawbounded4, setremaining=max(Y-reference,0)+draw,
mutablefiller=global53d0cc0. Ifremaining<=0 writesdeepFiller.

Nonstone: currentobject==waterhandle53fd9a8 ->writecurrentfluid. Original
blockmaterial(+d8)->int32kind5/19/20 updateslastReference=max(Y+1,old).
Otherblocksleaveitunchanged. Nativealwaysusesoriginalblockmetadata for
thisreferenceupdateevenifwaterwasreplaced. Branchesfordeepslate/ores thus
mustnotbeimplicitlytreatedasstone unlessnativeobjectidentitymatchessaysso.

OptionalaboveGapUpdates beforeairreset: ifdeepFillerobjectisNOThandle
53fdc58, remaining>=0 andcurrentisair ORmaterial(+d8)+8 flagtrue, inspect
blockY+1. Ifabove==global53d0fe0, calls300a7e0 forvariant:0->global53d0cc0,
1->global53d0548. Ifabove==global53d0ff0, replacewithdeepFiller. Consumed
aboveindexrequiresvalidbuffer. Globals/handleidentitiesandmaterialflag
namesstillunresolved; modelasexplicitfactsuntiltraced. Keeporiginalcurrent
blockpointerforremainderofiterationevenifabovechanges.

Nextimplementfullexplicitcolumnmodel (includingadjustments/aboveupdates/
boundedRNGconsumption), derivevanillamaterials/registryfacts, thenintegrate
driver. Surfacehelpersnotyetimplemented,fullgoalactive/incomplete.

## Previous handoff: default surface replacement loop located, 2026-11-14

Static researchprogress: defaultbuilder vtable522cea8 has destructor b76380,
setup309ba70, column309bab0. Leaf309bab0 movesrdx->rcx andjumps309bd50.
Registration32529c0 allocates8bytebuilder andappendsit withprioritycallback
325ef10 (return1 if3271400 reports DataDrivenBiomeSurface componentpresent,
else0). Thusordinarycolumnmethod is309bd50, notmerelya guessedcandidate.
Itsblockreplacementloop is309c880,calledat309c250.

Surface_parameters schema321d530 ->325cd70 at321d8f0 setscomponentaccess
callback3268790;thatcalls3051680. Getter3051680 querieshashcc1bb777,
theDataDrivenBiomeSurface component. 309ba70 setupgetsit thenjumps309cdb0.
Default309bd50 getsit at309bdb4;copies5materialrecords stride70 from
offsets0/70/e0/150/1c0 plusfield230,orconstructsdefault238byteparams via
2fc0cd0. Converts/materializesvia2fa6340; obtainsconditionaladjustments via
30a6090/2fa64a0, thenpassesmaterialpacktoreplacementloop309c880.
Steepmaterialoverrideoptionalvia30a6280,309bac0,309bbe0,2ba88d0.

Native309c1cd..309c1f8 takesRNGvirtual28 float, multiplies.25, adds
surfaceNoise*.3333333432674408, adds3, truncatesint32 forlayerthickness.
Constants4408d44=.25,4408dd0=float1/3,4409798=3. Preservefloatboundaries.
Inputcolumncontext hasnoise+20, RNGpointer+8, blockbuffer+10, XYZpointer+18,
seaLevelshort+24, otherbounds/providerfields+28..40. Fullparametersemantics
andblockloopstillneedtranscription; no productionchangeorclaimofsurfaceparity.

Specializedbuilder vtable522cc70 has setup346a4b0,column3469af0;
registration3253210 allocates60byteobject andappendspriority325f1f0.
ItalsoconsumesDataDrivenBiomeSurface pluscomponent3254ba0, usesadditional
simplex, soitsbiomekindnotyetasserted. Don'tmistakeitforordinarybuilder.

Next implement309c880 with explicitmaterial/column/providerinputs and
independentfixtures, thenderivevanillamaterialsfromcomponentassets andjoin
thevalidatedsurfacegrid/context. Trace309cdb0 setup andpriorityregistration
forotherbuilderkinds; retainfullsurface/population/structure/parityscope.
No code/testchanges thisturn; lastfreshGCC/Zig26/26 remainsbaseline.

NewTEMP scratch(allcubiomes- prefix,UTF16):surface-parameters-schema.asm
325cd70;surface-parameters-register.asm2fa8310;surface-params-get.asm
3051680;surface-params-consumer.asm3048f50(unrelatedblockquery);
surface-standard-column.asm309bd50(actualdefaultmethod);
surface-replace-column.asm309c880(actualblockloop);
surface-thickness-helper.asm309bbe0(misleadingname,steepoverridepredicate);
surface-default-register.asm32529c0;surface-rule-column-candidate.asm
3469af0(specialized). surface-default-column.asm isempty:309bab0leafneeds
rawobjdump range309bab0..309bab8. Usepinnedprobeandrawleafobjdumpasneeded.
Allworkuncommitted; goalactiveandincomplete; no liveprocesses.

## Previous handoff: surface builder selection traced, 2026-11-14

Static research only this checkpoint; no production changes/test reruns.
Last fresh GCC/Zig26/26 and7680surfacegridbits remain baseline. Previous
turn was implementation progress; this turn establishes the next native path.

Surface ECS hash98c39699 is `SurfaceBuilderComponent` (type-name string
RVA43c2f20 confirms name). 309f110 attaches it via30aa6d0, calledonlyfrom
2b6b655 in biome registration2b6a240. At2b6b64b, rdx=biomeobject+26a0,
r8d=entityID,rcx=registry wrapper. 30aa6d0 iteratesentities thencalls
2fb5bc0 at30aa7f7 withthe26a0list andentitycontext. The resulting builder
pointer isstored inECSslot at30aa7fc. Non-null builder virtual+8 invoked
at30aa813 forsetup. Later3245318 invokesvirtual+10 forcolumnsurface.

**Selection is not execution of an ordered composite:**2fb5bc0 enumerates
16-byte entries{candidatePointer,priorityCallback}. Callback(entitycontext)
returnsuint32. Startsmax0/winnerNULL; strictlygreaterpriority replaceswinner,
sofirsthighestpositivewins; allzero/empty yieldsNULL. Secondpass reevaluates
other candidates andlogs a warning forothercandidatepointers tiedatmax.
Warningstring43c20f0 says multiplepossible surface builders likelyfrom
multiple JSONsurfacecomponents. Don't model this asrunningallrules inlist.

Owner ctor2b68b60 allocates0x18vector atbiome+26a0, zeroes3qwords
(2b698d9..2b6990f). Getterleaf2b7b750 returns26a0, primaryvtable5184740
entries51849c8/49d0 (offset288/290). Dtor2b6c707 calls2b949d0 thenfrees18.
Registration/listpopulation andselectedbuilder vtables stillunresolved.
Naive searchforMOV/LEAdisp26a0 returnsstacklocals/RIPdisplacements too;
inspectdecodedbase registerbeforeassigningmeaning. Inparticular33f814e and
340f178 arestackstores, NOTbiomefieldwrites. Callsvirtual288 foundat
2d4cc02/301cfe3/3280970/34ac3c1 useunrelatedinterfaces, notsurfacegetter.

Newroute: biomeJSON `minecraft:surface_parameters` string43d4cd8 referenced
at321d8aa in321d530. Relatednamesbadlands_surface43d3e58,
surface_material_adjustments43d4cf8,the_end_surface43d4d88,
capped_surface43d4da8,swamp_surface43d4e10,frozen_ocean_surface43d4e28,
mesa_surface43d4e48,nether_surface43d4e60. Trace theircomponentregistration
andfactory callbacks tofindactualbuildervtable/virtual+10. 321d530 appears
component/schemahandling, notyetidentified asruleexecution. 2fb09d0 called
at2b6b5e6 materializesbiomecomponents butnotyetfullytraced. These arethe
nextavailable staticleads; no externalblocker.

New scratch files(allcubiomes- prefix,TEMP,UTF16):
surface-component-attach.asm309f110;surface-component-access.asm30aa6d0;
biome-surface-registration.asm2b6a240;biome-surface-owner-ctor.asm2b68b60;
surface-rules-build.asm2fb5bc0 (actuallypriorityselector);
surface-json-registration.asm321d530;
biome-component-materialize.asm2fb09d0.
surface-reg-candidate*.asm andsurface-rule-register.asm areunrelated
virtualslotcandidates, notprovenrules;surface-rule-factory.asm is2b25c61
unrelatedblockmethodcandidate. RegeneratewithpinnedprobeifTEMPmissing.
Keepfullgoalactive: actualsurfaceblockrules/worldstate/population/parityopen.

## Previous handoff: seeded surface input grid, 2026-11-14

Added `BedrockSurfaceNoise`, initBedrockSurfaceNoiseModel and
sampleBedrockSurfaceGridModel, and included initialized surface noise in
BedrockTerrainState. Four sequential simplex octaves from minecraft:surface
(MD5 halves5417997184927261100/17624099743590321640), true/forward offset
order. Each octave consumes3floatdraws*256 then256bounded permutation draws.
Native grid uses offsetX/offsetY (NOT offsetZ), scale=.125*frequency,
amplitude=.55/frequency, frequency1 halved per octave. Accumulate256floats,
indexz*16+x; no normalization. Existing simplex arithmetic extracted into
simplex2D without changing blending results. Offset checks/domain errors
preserve output. API only generates surface input noise, not block rules.

Independent tests/bedrock_surface_noise_export.py + fixture header compare
all7680gridvalues:6seeds,5chunks including both world-border signs.
All values bit-exact; invalid coordinate/late NaN/init atomicity pass.
Fresh GCC26/26 and optimized Zig26/26 pass. Afterwards only indentation in
simplex2D changed (no arithmetic). No live sessions; work uncommitted.

Native trace: factory33578d0 requestssurface string43ded80, count4/true
init3050390 at3357b28, bundle+6f0 ->generator+848. Getter3355250 returns
gen+848 (leaf,no unwind), vtable5241208 slot188 containsgetter at5241390.
Caller3244f90 invokesvirtual188 at3245085, originsfloat(chunk*16), scale
.125 stored32450b1/32450b8, calls3050970 at32450bf into scratch+1000.
3050970 clears1024bytes and calls2c55b90 per octave withamplitude.55/f,
scale.125*f. 2c55b90 loopsZouter/Xinner16each, usesoffset+0/+4 and
calls2c55360 float simplex, thenmultiply amplitude/addoldvalue.

Next actual surface rules:3244f90 getscolumn biome via2b14b60 at3245185,
loadsnoiseindex(localZ*16+localX) at324525c. Biome+108 registry/+110entity
feeds30a6c10 at3245303, which queriescomponenthash98c39699 via2fca8d0.
Ifpresent, loadscomponentpointer and invokesvirtual+10 at3245318 with
columncontext. Trace creation/registration of that component anditsvtable
tofind blockreplacement rules. Contextcontainsnoise at rbp-68 and bounds,
block buffer/RNG/provider metadata. Column driver also writes2..5bottom
blocks fromglobal53d10b8 usinglow2bits ofRNG c3f280 at32451a4; block
identity/RNGprovenance stillunresolved, don't assume completebedrockfloor.

Scratch files (all cubiomes- prefix in TEMP):surface-column-driver.asm
(3244f90),surface-noise-grid.asm(3050970),surface-octave-grid.asm(2c55b90),
biome-surface-component.asm(30a6c10). Regenerateusingpinnedprobeifmissing.
surface-stage-candidate.asm is33550b0 densityassembly, notsurface;
surface-stage-candidate2.asm is3244f40 smallvirtualdispatcher;
surface-dispatch.asm from3247ba0 isempty dueleaf(no unwind), actualleaf
returns320. Mainvtablestart5241208, NOT5241218 (earliermentaloffsetwrong).
Surface/population/structureworldstate/gameparity remainopen; goalactive.

## Previous handoff: owned seeded terrain pipeline, 2026-11-14

Added `BedrockTerrainState` owning density/generator/blending, noodle, ore,
aquifer and baseFactory, initialized from one seed by
`initBedrockTerrainStateModel`. Initialize at final address; do not copy/move
because density owns interior pointers. `generateBedrockTerrainGridModel`
builds the seeded raw/noodle/ore lattice. `sampleBedrockTerrainBlockModel`
joins it to adaptation, seeded aquifer, base/ore selection and symbolic vanilla
block resolution, returning both selection details and block identifier.
`BedrockTerrainMetadata` retains explicit ordered pieces/kernel, height blends,
top/seaLevel and update flag. Grid/state seed and top/bottom must match;
the current grid has no seed tag, so this remains a caller precondition.

Independent tests/bedrock_terrain_block_export.py generates full seeded grids
and128 final samples: seeds1/42, chunks(0,0)/(-17,31), bottom-64/top320,
sea63, no legacy blending/cache/structure adaptation. Every density bit,
selection/update/base/ore and block matches. Counts:32deepslate,18stone,
70air,5water,3flowingwater. All128ore choices0: these end-to-end fixtures do
NOT cover ore replacements orlava. Existing independent selector fixtures
and19resolver mappings cover those separately. Invalid local/null state
preserves output; invalid initializer arguments tested. Fresh GCC26/26 and
optimized Zig26/26 pass; no live sessions. Static registry91check audit
unchanged from previous checkpoint. All changes remain uncommitted.

Next address actual generated structure adaptation metadata/cache order,
legacy provider state and full surface/population stages, with independent
game parity still required. The joined API is an experimental density-stage
pipeline, not complete generated chunks; no promotion of approximate public
terrain/viability to exact support. Consider end-to-end fixture seeds/chunks
that actually hit ore and lava before claiming that integration coverage.
Full support remains incomplete; goal active.

## Previous handoff: named terrain block resolution, 2026-11-14

Resolved air and positive ore filler. Added enum `BedrockTerrainBlock` and
`resolveBedrockTerrainBlockModel` mapping successful selection results to
13 symbolic vanilla states. These are library identifiers, not palette IDs.
Granite represents `minecraft:stone[stone_type=granite]`; ore replacement
overrides the base stone/deepslate choice. Non-solid results ignore unused
base/ore fields. Invalid consumed fields/release/pointers preserve output.
Tests cover all14 solid base/ore combinations and5 fluid/air selections,
plus invalid inputs. Fresh GCC26/26 and optimized Zig26/26 pass. Static
registry audit now91decoded instruction checks plus name bytes/hash passes.

Air trace:2c6c220 ctor builds name `air` from string4364c98 and ID0,
calls2cc9fa0 at2c6c2cd, stores handle53fd8b8 at2c6c2f7. Default state
loads31dd0ab/31dd0c7 and stores53cfdc8 at31dd0ce. A second store2c6c759
also exists (not used in this identity proof). Scratch air-registry-assign.asm
is2c6c220, air-global-init.asm contains31dd0ce; names prefixed cubiomes-.

Positive filler:7ca290 initializes property name `stone_type` from43b5810,
calls2eae370 (7values) at7ca2e8, which initializes53ffd60. Its vtable
51ae170 has serializer2eae2e0 calling enum-name helper2e93e80. The latter
initializes enum1 at2e94054 and string `granite` from43b5820 at2e94073.
Thus346cb50(value1)/346cb54(property)/346cb5b(lookup) select granite.
Vanilla variant lookup is expected to succeed; native fallback remains plain
stone if a custom registry omits it. The new resolver explicitly targets
default vanilla states, not custom registries. Scratch stone-type-name.asm
is2e93e80 (cubiomes- prefix).

Next integrate a world-seeded owned terrain context (generator/density,
ore,aquifer,baseFactory) and connect seeded lattice generation directly to
the composed sampler and named resolver. Keep pointer-bearing density state
at its final address; no copying. Structure layout/cache/provider metadata
still explicit; full surface/population and independent game parity open.
Goal active/incomplete; all changes uncommitted, no live sessions remain.

## Previous handoff: ore registry identities, 2026-11-14

Expanded static block registry audit to75 decoded instruction checks; all
pass with pinned executable hash and name bytes. New mappings:

| Global | Name | Handle | Hashed name |
| --- | --- | --- | --- |
| 53d0dc0 | minecraft:copper_ore | 53feae0 | 4e24ab0 |
| 53d0ef8 | minecraft:deepslate_iron_ore | 53fed68 | 4e257d0 |
| 53d0e38 | minecraft:raw_iron_block | 53feda8 | 4e2ac90 |
| 53d0ea0 | minecraft:raw_copper_block | 53fedb0 | 4e2abd0 |
| 53d0e98 | minecraft:tuff | 53fedf0 | 4e2cbe0 |

Constructor IDs respectively566/656/706/707/588. Audit blocks table
retains string, initializer, constructor and assignment anchors. Registry
initializer uses f1aad0/cc2b00/2d56a10 for these handles. Ore positive record
slots+0/+8 are copper/raw copper; negative+0/+8/+10 are deepslate iron/raw
iron/tuff. **Positive filler is NOT established as plain stone:**346cb26
loads stone default,346cb50 sets r8d=1,346cb54 loads property53ffd60,
346cb5b calls18b9de0 for a state variant. Non-null variant is used; missing
variant falls back to default. Trace property identity/value1 before mapping
choice3 to a named block state (possible granite, unproven here).

Air global53cfdc8 assigned31dd0ce from handle53fd8b8, object+2b8.
Scratch cubiomes-air-global-init.asm contains this path. No LEA xrefs to
handle53fd8b8 found; registry assignment likely uses another store form.
Inspected2c6b000 (scratch cubiomes-air-registry.asm) did not directly resolve
it. Next find its MOV store xrefs, then trace name. Ore construction scratch
cubiomes-ore-records.asm is346ca20. PowerShell redirection creates UTF-16
scratch files: Python read_text must use encoding='utf-16' for these files;
plain read_text silently leaves NULs and hides searches.

No production/arithmetic changes this checkpoint. New static audit passes;
last fresh GCC/Zig26/26 baseline stands. Continue air/positive filler mapping
then owned seeded context/named block output, structure/provider state,
surface/population and independent game parity. Full goal active/incomplete.

## Previous handoff: stone and fluid registry identities, 2026-11-14

Extended tests/bedrock_block_registry_audit.py: 45 decoded instruction checks
plus pinned hash/name bytes pass. Newly confirmed default states:

| Global | Name | Registry handle | Hashed name |
| --- | --- | --- | --- |
| 53cfdc0 | minecraft:stone | 53fd928 | 4e2c190 |
| 53d1128 | minecraft:flowing_water | 53fd9a0 | 4e26970 |
| 53d1070 | minecraft:water | 53fd9a8 | 4e2d330 |
| 53d1120 | minecraft:flowing_lava | 53fd9b0 | 4e26940 |
| 53d10f8 | minecraft:lava | 53fd9b8 | 4e28050 |

Constructor IDs are1/8/9/10/11 respectively. State initializer2c6cf30
loads each handle's object and default-state pointer+2b8. Names are from
string RVAs42cb530/42c81b8/42cbf00/42c8108/42c8e28. Static initializer
anchors and handle assignments are recorded in the audit's blocks table.
Final3353fc0 loads53d1120/1128 when update permitted and needed, otherwise
53d10f8/1070. Updated API enum comments with confirmed fluid names.
Runtime palette IDs remain unresolved; these enum values are abstract.

Next trace air53cfdc8 and ore record globals (positive53d0dc0/53d0ea0,
negative53d0ef8/53d0e38/53d0e98), then complete named block resolution and
owned seeded terrain context. No arithmetic changes in this checkpoint;
new static audit passes, last fresh GCC/Zig26/26 baseline still applies.
Full support remains incomplete and goal active. Earlier unresolved-fluid
notes below are historical.

## Previous handoff: base-stone alternate identified, 2026-11-14

Confirmed alternate global `0x53cfe60` is the default state of
`minecraft:deepslate`, constructor legacy ID633 (`0x279`). This is not a
runtime palette ID. Static chain: name initializer702140 uses string42c7618
and writes hashed-name object4e255c0; constructor call2cb1141 takes that
object and ID279; its fluent result is assigned registry handle53feca0
at2cb12ba/2cb12c1. Default-state initialization2c73336..2c73359 resolves
that handle via f1aad0/cc2b00/2d56a10 and stores53cfe60. Noise factory
3357c6a loads it into r13,3357f8f stores output+ab8, later generator+c10.
Added `tests/bedrock_block_registry_audit.py`; pinned hash, name bytes, and
15 decoded instruction checks pass. It checks anchors of this manually
traced chain, not a general dataflow proof or client execution oracle.

Reproduce with `python -B tests/bedrock_block_registry_audit.py --exe
<pinned-exe> --objdump C:/msys64/mingw64/bin/objdump.exe` (one command line).
Scratch disassemblies in TEMP: cubiomes-block-global-init.asm (2c6cf30),
cubiomes-block-types-init.asm (2c79530), cubiomes-base-stone-block-ctor.asm
(2d24e00). Regenerate using bedrock_native_probe.py if missing.

Next resolve default/fluid/ore registry slots, starting default53cfdc0
which loads handle53fd928 at2c6cf4b and state+2b8 at2c6cf67. Fluids:
53d1128<-53fd9a0,53d1070<-53fd9a8,53d1120<-53fd9b0,
53d10f8<-53fd9b8. These identities are not yet asserted. Continue owned
seeded context integration and remaining structure/surface/population work.
No production changes this checkpoint; prior fresh GCC/Zig26/26 remain
the baseline. New static audit passes. Full goal remains active/incomplete.

## Previous handoff: seeded base-stone factory, 2026-11-14

User resumed the goal after the pause below. Added
`initBedrockBaseStoneFactoryModel(release,factory,worldSeed)`. It forks the
world-seed root's first two outputs with MD5 of
`minecraft:depth_based_layer`, then returns that named stream's first two
xoroshiro outputs. Digest words (big-endian halves) are
17846409543766909324 and 12885891150208185640. Independent hashlib/Python
integer-stream vectors cover seeds 0, 1, 42, 4294967297, UINT64_MAX, and
2^63; argument failures preserve output. Fresh GCC 26/26 and optimized Zig
26/26 pass. No live sessions remain; all changes remain uncommitted.

Evidence: native33578d0 loads name RVA43ded98 (length27) at3357b96;
32198d0 returns named stream at3357bba; inlined two draws3357bc2..3357c21
produce r12/[rsp+48]. Alternate-block r13 loads global53cfe60 at3357c6a.
The later stores recorded below connect these values to the selector object.

Next resolve global53cfe60's registry identity, plus default/fluid/ore slots;
then use the seeded initializer in a complete owned terrain-generation
context instead of requiring callers to supply factory words. Existing
composed sampler still accepts explicit baseFactory. Structure metadata,
cache traversal/order, surface/population, and independent game parity remain
open. Full support is incomplete. Older pause and explicit-factory status
below are historical and superseded by this entry.

## Previous paused handoff, 2026-11-14

The user requested documentation and will continue later. Stop implementation
here. The full Bedrock 1.18.30 goal is incomplete. This entry supersedes older
next-step instructions; the composed terrain selection below remains the latest
implemented and tested feature. No code changes or test runs followed that
feature's successful fresh GCC 26/26 and optimized Zig 26/26 runs.

### Exact next investigation: world-seeded base-stone factory

Static inspection located the base-stone object in native factory `0x33578d0`.
All addresses are RVAs in the pinned client, not absolute virtual addresses:

```text
3357f6e  lea rax, vtable 522d298
3357f75  [rbx+aa0] = rax
3357f7c  [rbx+aa8] = r12
3357f83  rax = [rsp+48]
3357f88  [rbx+ab0] = rax
3357f8f  [rbx+ab8] = r13
```

The factory result is subsequently moved into the generator at offset `0x158`.
Thus `aa0+158=bf8` is the base-stone selector object; its two RNG words at
generator `+c00/+c08` come from `r12` and `[rsp+48]`, and its alternate-block
pointer at `+c10` comes from `r13`. **The seed derivation and block identity are
still unresolved.** Next trace earlier assignments to those three sources in
the full `0x33578d0` function. Do not assume a named stream or deepslate mapping
until the constructor establishes it. The existing selector API intentionally
still accepts explicit factory words.

Scratch disassembly: `$env:TEMP/cubiomes-noise-factory.asm`. Another inspected
file, `cubiomes-modern-generator-init.asm` (`0x3354170`), mostly aliases
subobjects; the noise factory is the useful next trace. Searches for string
`minecraft:deepslate` (RVA `0x42c75a8`) return many registration references and
have not established the selector's block identity.

Regenerate the scratch file if missing; TEMP is not durable project state:

```powershell
python -B tests/bedrock_native_probe.py --exe "$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe" --function 0x33578d0 --objdump C:/msys64/mingw64/bin/objdump.exe > "$env:TEMP/cubiomes-noise-factory.asm"
```

Pinned executable SHA256:
`de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.
Keep inspection static and read-only: do not execute client code, launch the
game, or mutate worlds. The probe's `--pointer-refs RVA` searches references;
`--pointers RVA` instead dumps qwords at the address. `--rip` finds LEA
references only. This distinction matters when tracing constructors.

### Remaining work and repository precautions

After factory derivation, resolve actual block registry identities and connect
piece modes, ground deltas, and native cache order/deduplication to generated
structure layouts. Surface generation, population, prior world/provider state,
and independent game parity remain open. Abstract selection slots and fixtures
from independent arithmetic transcriptions do not establish complete worldgen
parity. `BedrockDensityNoise` owns interior pointers: initialize at its final
address and do not copy or move it.

All work is saved but uncommitted; many essential implementation files,
exporters, fixtures, and this document are untracked. Preserve the entire
working tree. Do not reset, clean, discard, or assume a remote backup exists.
Leave unrelated `silence.exe`, `silence.pdb`, and `silence_trim_find.c` alone.
No live build or probe sessions remain. This documentation-only pause does
not require rerunning the previously passing suites.

When code work resumes, build before testing and check the build exit code
before invoking ctest, so stale binaries cannot produce misleading results:

```powershell
cmake --build build -j 4
if ($LASTEXITCODE -ne 0) { throw "GCC build failed" }
ctest --test-dir build --output-on-failure
cmake --build build-zig -j 4
if ($LASTEXITCODE -ne 0) { throw "Zig build failed" }
ctest --test-dir build-zig --output-on-failure
```

The Zig compiler cache is outside the writable workspace and may require the
existing approved build escalation. Do not restart a build merely because a
tool poll times out; poll its existing session.

## Previous handoff: composed final terrain selection, 2026-11-14

AddedBedrockTerrainSelectionContext/Result andsampleBedrockTerrainSelectionModel.
Composes3353fc0sequence: existingraw/noodleblockcut -> pieceadaptation ->
conditionalterrainseededaquifer -> finaldensity/fluidboundary -> positivesolid
base-stone thenorechoice. Outputsabstractfluid/air/solidslot,densitybits,
updateflag,baseAlternate,oreChoice. Contextstates shareseed; pieceorder/
layout,blendmetadata andbaseFactory still explicit. Generator/aquifer used
onlynonpositiveadaptedpath;ore/basefactory onlyfinalsolid. Atomicerrors.
No finalregistryblockID/surface/population claim.

192 independent tests/bedrock_terrain_selection_export.py cases usepatterned
rawdensity/noodle/ore lattices withseededaquifer/oreconsumers,2seeds,48local
positions,with/without4mixedadaptationpieces andrealnativekernel. Compare
alloutputfields;invalidlocalcoordpreservesoutput. Fresh GCC26/26 and
optimized Zig26/26.No processesremain;allworkuncommitted.

NextresolvebaseFactory fromworldseed/nativeconstructor andactualblockregistry
identities,thenconnectlayoutmode/grounddelta/cacheordering metadata. Existing
fullseededrawgridbuilder remainsseparate,butitsoutput alreadyaccepted by
newcomposedsampler. Fullsupportstillmissingactualworldstructure/providerstate,
blockmapping,surface/populationandindependentgameparity. Preserveallfiles.

## Previous handoff: piece adaptation modes/composition, 2026-11-14

AddedBedrockDensityPiece/sampleBedrockPieceAdaptationModel: explicitordered
piecebox/groundDelta/mode -> nativegeometry -> radial/kernel/bury groups.
Dispatchfrom2e0ef30:mode0kernel,1radial(lower1/upper5),2bury(originalbox),
othersignored. Sumradialthenkernel,conditionalbury ifsum+input<=0. Uses
generatednativekernel suppliedbypointer;no cachetraversal/dedup/layoutgeneration.
300independentreal-kernel mixedpiecefixtures+invalidgeometryatomicity pass;
fresh GCC26/26 andoptimized Zig26/26.No processesremain;uncommitted.

Nativeevidence:2c56510 initializeslower1(440914c)/upper5(4409884);callback
2c56660 createsradial0x48record via3095420andcopiesadditions+30/+34.
2c567d0 callback2c568e0 copiesoriginalboxintobury0x28record. Entry2e0ef30
calls virtualpiece+80 forrawmode aftervirtual+28()==0 eligibility check.
Callscollector2c56280(mode0),2c56510(mode1),2c567d0(mode2).
Generic2c56e50 cachemanager/callbackprocessor notlayoutgenerator.
Correction:2c569c0(previoustracecandidate) is cacheeviction,NOTmodedispatch.
Scratchfiles:structure-collector-radial.asm(2c56510),structure-mode-entry.asm
(2e0ef30),structure-collect-generic.asm(2c56e50),structure-mode-dispatch.asm
(2c569c0;historicalmisleadingfilename,actuallyeviction).

Nextconnectpieceadaptation tofinalseededdensity/aquifer/solid/fluidmodel,
whiletracingactualpiece-mode values/grounddelta provenance andcachegroup
order/dedup. CurrentAPIrequiresnativeorderedlayoutinputs,notpredicting
allworldstructures. Basefactory/registryidentities/surface/population/game
parity stillopen;fullgoal incomplete.

## Previous handoff: piece-to-adaptation geometry, 2026-11-14

Added initBedrockStructureGeometryModel from3095420. Takesinclusivepiecebox,
explicitgroundDelta andkernelpointer; expandsX/Zby2,anchor=originalminY+
groundDelta,pivot=expandedMin+floor(inclusiveWidth/2),radius=max(width,depth)*.5.
Returnsradialrecord withlower/upper additions0; collectorsmayreplacethem.
256 independentgeometryfixtures includingodd/evenwidthsandnegativecoords,
invalidanchoratomicity pass. Fresh GCC26/26 andoptimized Zig26/26;
no processesremain;allworkuncommitted.

Kernelowner resolved:335b2e0 ctor buildsvalidatedtable atobject+198 via
2c55dd0(call335b3b3). Scratch%TEMP%/cubiomes-structure-kernel-owner.asm.
Recordcollector2c56280 enumerateschunks via2c560f0,expandedby12blocks,
then2c56e50 genericcollection. Callback2c563d0 calls3095420 usingpiecebox
andgrounddelta, appends0x40record/kernelpointer. Needtracemode selection,
radialradius additions andburycollector. Knownneighborfunctions2c56510,
2c56660,2c567d0,2c568e0,2c569c0 are nextcandidates,notyetmapped.

Nextfinishrecordconstruction/discovery andfinaldensity/fluid/solidpipeline.
Kernelgeneration andexplicitgeometry/helpersdone,worldseedstructure
adaptationstillincomplete. Basefactory/blockidentities/surface/population/
independentgameparity remainopen. Preserveentireworktree/untrackedfixtures.

## Previous handoff: full structure kernel validated, 2026-11-14

User resumed the goal. The paused constructor below is now validated.
Added tests/bedrock_structure_kernel_export.py and generated fixture header;
independent NumPy float32 transcription calls only system ucrtbase.powf,
never Minecraft code. All13824 table entries match C bit-for-bit on fresh
GCC and optimized Zig builds; both suites26/26 pass. Argument/capacity
failure and trailing-canary checks also pass. No tolerance was needed on
these Windows builds. Other host math libraries remain unverified.

Confirmed native IAT408e218 belongs to api-ms-win-crt-math-l1-1-0.dll by
bounding each import descriptor's thunk range. Namepowf at4b4c6a2.
An initial import inspection omitted the descriptor upper-bound check and
incorrectly associated multiple DLLs with the shared contiguous thunk data;
that diagnostic was corrected. It does not affect code or fixture values.
All tool sessions are terminal; no processes remain.

Kernel constructor code from previous pause did not need arithmetic changes.
Current exact formula/constants and source disassembly are retained below.
Next trace callers of2c55dd0 and structure-record constructors/collection,
connect generated kernel to actual records and final3353fc0 pipeline. Full
goal remains incomplete: record provenance, base factory/block identities,
final integration, surfaces/population and independent game parity remain.
Everything is saved but uncommitted, including essential untracked fixture
and exporter files. Preserve the entire worktree. Do not reset/clean.

## Historical PAUSED handoff: constructor initially unvalidated, 2026-11-07

User explicitly paused the goal. Stop implementation until resumed. No live
exec sessions were started in this interrupted turn; all read-only commands
and the code patch completed. No client code was executed.

**New unvalidated change:** added `initBedrockStructureKernelModel` in
bedrock_noise.c/.h from native2c55dd0. It writes24^3floats (capacity>=13824).
No exporter/fixtures/tests for this constructor have been added yet, and
neither compiler build nor tests have run since this code edit. Last green
baseline remains GCC26/26 and optimized Zig26/26 from the previous radial/
ordered-adaptation implementation. Do NOT report the constructor as verified.

Native constructor evidence: full disassembly saved at
%TEMP%/cubiomes-structure-kernel-init.asm; regenerate with native probe
--function0x2c55dd0. Looporder Zouter,Xmiddle,Yinner, offsets-12..11.
horizontal=float(X*X+Z*Z); vertical=float(double(Y)+double.5);
square=vertical*vertical;total=square+horizontal;
half=total*float.5; inverseBits=0x5f3759df-(floatBits(half)>>1);
inverse=floatFromBits(inverseBits). Exponent=horizontal*float(-1/16)
-square*float(1/16). exponential=powf(float2.7182817459106445,exponent).
correction=((total*float.25)*inverse)*inverse;
gradient=((float1.5-correction)*inverse)*vertical;
value=(exponential*gradient)*float(-.5). Preserve everyfloatboundary.
Index=((Z+12)*24+X+12)*24+Y+12. Native writes temporary then copies0xd800
bytes to output. Current C writes directly after argument checks; arithmetic
domain fixed/finite, no further failures. API warns hostpowf rounding may
differ from native Windows CRT.

Constants decoded: RVA4409468 double.5;4408ee0 float.5;4408b64 float1/16;
4409748 float e;4408d44 float.25;4409320 float1.5;
4409e30 float-1/16;4409eec float-.5. Call2c55f40->3bfdc4e is an import
thunk throughIAT408e218. Import hint/name atRVA4b4c6a2 identifies `powf`.
Important: approximation starts from bits(total*.5), NOTbits(total).

**Exact next actions after resume:**
1. Independently transcribe the full constructor into a Python exporter;
   generate all13824 expected table values. Planned oracle: Python float32
   arithmetic plus Windows CRT powf via ctypes (system CRT only, never client
   code). Identify imported CRT library if exact matching needs verification.
2. Add meaningful whole-table C validation and argument-preservation checks;
   assess hostpowf differences explicitly, without silently relaxing parity.
3. Build fresh GCC then optimized Zig, running26test suites only after each
   successful build. Record actual results and any math-library limitation.
4. Trace native record constructors/collectors, connect generated kernel to
   structure adaptation and full3353fc0 density/fluid/solid pipeline.

Research detours:2c55b90 is a16x16 sampling/add routine, NOTkernelinit.
30950b0/3094de0 are unrelated ownership/record assembly routines; they did not
establish kernel construction. Actualkernelconstructor is2c55dd0 immediately
after radial density helper. Its0xd8e0 stackframe includes0xd800table bytes.

All work is saved but **uncommitted**, including essential untracked modules,
exporters, fixtures and Markdown. Preserve the whole worktree; do not reset/
clean. Leave unrelated silence.exe/silence.pdb/silence_trim_find.c alone.
Full goal is NOT complete: constructorvalidation, recordcollection, final
pipelineintegration, basefactory/registry mapping, surfaces/population and
independent game parity remain open. Earlier checkpoints below retain
implemented APIs, provenance, test baselines and reproduction instructions.

## Previous handoff: radial and ordered structure adaptation, 2026-11-07

AddedBedrockRadialDensityRecord/BedrockKernelDensityRecord,
sampleBedrockStructureRadialModel(2c55cb0),sampleBedrockStructureAdaptationModel
(2c56d80). Radialusesverticalreferenceclamp[anchorY,maxY],radius+lower/upper
selectedY>anchor,weight1.5-distance/radiusinsidepositiveradius,unscaledkernel.
Orderedcomposition sumsradial then .8kernel groups,onlyifsum+input<=0 adds
burygroup. Returndelta,notresultingdensity. EmptygroupsNULLallowed; bypassed
buryignored;atomicerrors/consumedtablevalidation. Explicitrecords/tablesonly.

1000 independent tests/bedrock_structure_adaptation_export.py cases verify
radialbits andcompositedelta usingasymmetric synthetic24^3kernel andtwo
recordspergroup. BuryNULLbypass/zerogate/erroratomicity tests pass. Fresh
GCC26/26 andoptimized Zig26/26.No processesremain;allworkuncommitted.

Nexttrace nativekernelconstruction andrecordcollectors/constructors so
structureadaptation can derivefromactualstructurelayout. Currentrecords
explicit,NOTworldseedstructureadaptation. Thenintegratefull3353fc0 path
withseededdensity/aquifer/finalbase/ore/fluidchoice. Basefactory/registry,
surface/population andindependentgameparity stillopen.

## Previous handoff: structure kernel/bury helpers, 2026-11-07

AddedBedrockDensityBox, sampleBedrockStructureKernelModel(native3095380)
and sampleBedrockStructureBuryModel(2c56030), explicitrecords. Kernelhelper
uses caller24^3table, horizontaloutsideboxdistances,dy=Y-anchor,range[-12,11],
index((dz+12)*24+dx+12)*24+dy+12,scale.8. BuryclampsYtobox,halvesvertical
floatthenTRUNCATES,sumsint32wrappingsquares,sqrt*float1/6,clamp[0,1],1-minus.
Negativewrappedsum=>NaN=>nativeMAXSS0=>contribution1 (retained,notnormalized).
1004independent cases,synthetic asymmetrickernel,bounds/overflow/NULLkernel
bypass/atomicerrors pass;fresh GCC26/26 andoptimized Zig26/26.No processes.
Workuncommitted,includingnewexporter/header.

Next implementfirst2c55cb0 radialweightedkernelhelper, kernelconstruction
and3recordgroupcollector/composition. NativehelperdetailsbelowinnoiseMD.
Scratch%TEMP%/cubiomes-structure-density-a.asm (2c55cb0),-c.asm(2c56030).
Thenintegrate actualadaptation intofinaldensity/fluid/solidpipeline. Base
factory/registryidentities,surfaces/population/fullgameparity remainopen.

## Previous handoff: final density/fluid boundary, 2026-11-07

AddedselectBedrockDensityFluidModel from3353fc0: explicitpostnoodle density
+structureDelta;onlynonpositive adds aquiferpressure;positive=>solid,
remainingnonpositive selectsair ifY>=fluidlevel,elsefluidvariant fromlavaflag
and callerallowUpdate&&aquiferneedsUpdate. Returnsdensity/explicitregistry
slot/updateflag;doesnotassign actualblockIDs orrunbase/oreselection.
NULLaquifer allowed onpositiveadaptedpath;atomicerrors.648independentPython
fixtures coverzero/pressurecrossing/levelties/updatevariants;GCC26/26 and
optimized Zig26/26 pass.No processesremain;uncommitted.

Next integrate scalarboundary withseededblockdensity+terrainaquifer and
solid/ore path. StructureDelta still explicit;native2c56d80 sums group0x48-byte
records via2c55cb0,then0x40-byte records via3095380;onlyifsum+inputdensity<=0,
adds0x28-byte records via2c56030. Tracehelpers/recordconstruction next. Base
factory/blockregistryidentities/surfaces/population/fullgameparity remainopen.
Fullnative3353fc0 scratch%TEMP%/cubiomes-final-density.asm regeneratesprobe.

## Previous handoff: terrain-derived seeded aquifer, 2026-11-07

Added sampleBedrockTerrainAquiferModel: nearestsites -> nativequartheight
queries -> seededpreliminaryheights -> fluidstatus -> pressure. No explicit
heightrows required. Optionalblends[3][13] stillexplicitprovider metadata;
NULLmeanscontextabsent,notinferredactualworldstate. Queryheightshorts with
same13offsets/order, stopsatnativeheightsea-return conditions, skipremaining
siteswhen similarity<=-1. Below-54NULLstates bypass remains. Atomicoutput.

Preliminary-only quartguard extended +/-7500032;fullcolumn guardunchanged.
Legacyblend helperextendedsamemargin. Nativeprovider hasno worldborder
clamp;derive conservative32quartmargin fromsitegeometry+heightoffsets.
Modernclimatesamples staywithin existingPerlin guards;no jaggedsample here.
Updatedoldlegacyinvalidcoordtest to7500033,firstbeyondnewacceptedbound.

54 independenttests/bedrock_terrain_aquifer_export.py fixtures:3seeds,
6positionsincludingbothworldborderdirections,3metadata modes(absent,cached,
legacyabsent). Comparefluidlevel/correctionbits/lava/update. Invalidfirst
blendentry preservesoutput. Fresh GCC26/26 and optimized Zig26/26 pass;
no processesremain;allworkuncommitted.

Next integrateaquifer correction into3353fc0 densityorder,afterstructure
adaptation andonlynonpositive density. Resolvebase-stonefactory+registry,
finalsolid/ore/fluid/air selection. Fullsupportstillmissingstructureadaptation,
surface/populationand independentgameparity. Metadata/modernfarjagged onraw
density remainlimits; do notclaimfullworldgenerationcomplete.

## Previous handoff: seeded preliminary heights, 2026-11-07

Added sampleBedrockPreliminaryHeightModel: seeded Overworld climate and
offset/factor graphs -> explicit columnblend -> native preliminaryscan.
Refactored internal sampleTerrainColumn(preliminaryflag) toskipjaggednoise
andjaggedspline onheightpath; existingfullcolumnbehavior preserved. Native
33ada20 uses32183d0/32184d0 sameoffset/factorgraphs andnormalization as
existingcolumnmodel; outputoffset+14/factor+18 loaded335534c..360.
NULLblend=contextabsent; explicitcached/legacy modes supported. No world
provider inference. No farjaggedguard onheightpath becauseunusednoise skipped.

126 independent tests/bedrock_seeded_height_export.py fixtures across6seeds,
7quartpositionsincluding +/-7500000,3blendmodes(contextabsent,cached,
legacyabsent withnonalignedbounds). Invalidblendatomicity covered;existing
fullcolumn/gridfixtures stillgreen. Fresh GCC26/26,optimized Zig26/26;
no processesremain;uncommitted.

Next generate eachnearestsite's13queries floor((siteX+16dx)/4,similarZ),
callseededpreliminaryheight withperquery explicitblend metadata, thenfeed
sampleBedrockAquiferModel. Needhandlequeries justoutsideworldborder: current
publicquartguard +/-7500000 mayrejectgeneratedneighbors. Resolvebounded
internalquerydomain fromnativeevidence beforeclaimworldbordercomposition.
Thenfinal3353fc0 structureadaptation/fluiddensity/solidselection;remaining
basefactory/registry/surface/population/gameparity stillopen.

## Previous handoff: native preliminary-height provider resolved, 2026-11-07

Traced actualaquiferheight provider to3355270, added
getBedrockPreliminaryHeightModel(explicit blendedoffset/factor,bottom/top).
Native scans39..0;Y=(floor(bottom/8)+index)*8;g=(1-Y/128+offset)*factor;
density=g*(g>0?4:1)-90;top/bottomslides;firstdensity>50 returnswrappedY;
nohit32767. This is a dedicatedaquiferpreliminaryheight,NOTactualsurface,
anddoes notusejaggedness/cavenoise/fullrawterrainnoise.

420 independentPython parameterfixtures cover6dimensionboundpairs,
7offsets,10factors,negative/zero/signedshortwrapping/sentinel,NaNatomicity.
Fresh GCC26/26 and optimized Zig26/26 pass;no processesremain;uncommitted.

Next derive seededblendedoffset/factor atquartqueries using existingcolumn
model andexplicitblending, callpreliminaryheight, generate3x13heightrows for
sites thenfeedseededaquiferAPI. Needinspect3355270's33ada20 data producer
and33547b0blend toconfirm columnparameter units. Do notuseactualsurface or
rawdensitygrids toinferthisheight. Providercache/metadata semanticsinnoiseMD.
Scratch%TEMP%/cubiomes-aquifer-height.asm regenerates3355270;callerchain
scratch%TEMP%/cubiomes-aquifer-provider-caller.asm regenerates3244bf0.
Structures/finalfluid/solid/basefactory/registry/surface/population stillopen.

## Previous handoff: composed seeded aquifer, 2026-11-07

Added sampleBedrockAquiferModel: ownedfactory nearest3sites -> seededfluid
status using explicitheights[3][13] -> seededbarrierpressure. Heightrows
follow findBedrockAquiferSitesModel order and documented13query offsets.
Y<-54 bypass acceptsNULLnoise/heights;similarity<=-1 skips second/third
status queries;barrier sampled onlyif pairpressure consumesit. Atomicoutput.
Internalnoise sampling permits nearby sitecoords just outsideworldborder;
publicsampler domain unchanged. SiteY mustremain statusmodel signedshort.

180 independent tests/bedrock_seeded_aquifer_export.py cases cover6seeds,
10positions(includingworldborder/below-54),3heightpatterns;comparelevel,
pressurebits,lava/updateflags. NULLbypass/errorspreserveoutput checks pass.
Fresh GCC26/26 and optimized Zig26/26;no processesremain;uncommitted.

Still requires explicitterrainheightrows, not a worldseed-only aquifer API.
Next traceaquifer ctor33add30 callers to identify heightprovider object+8
whosevtable+8 handles13quartheightqueries. Then derive nativeheightqueries
and integrate aquifercorrection into3353fc0 order afterstructureadaptation,
followed by solid/fluidblockselection. Basefactory/registry/surface/population
remainopen. Existingpublicterrain estimates notpromoted bythiscomposition.

## Previous handoff: seeded aquifer noise/factory, 2026-11-07

AddedBedrockAquiferNoise owned8Perlins+factorywords,initBedrockAquiferNoiseModel,
sampleBedrockAquiferNoiseModel. Constructor33504b0 named singleoctaves[1]:
aquifer_barrier(-3),aquifer_fluid_level_floodedness(-7),
aquifer_fluid_level_spread(-5),aquifer_lava(-1),factoryminecraft:aquifer
forktwo nextLong. Publicfieldorder barrier,flood,spread,lava (native swaps
lasttwo). Nativecoordinate transforms establishedpreviously;rawnormalized
outputs,no clamp. Statusmodel clampsflood whenconsumed.

42 independentfourfieldfixtures+factorywordchecks cover sixseeds,negative
divisionedges,worldborder/Ysignedshortlimits;invalidcoordoutput preservation.
Fresh GCC26/26 and optimized Zig26/26 pass;no processesremain;uncommitted.
Scratchconstructor%TEMP%/cubiomes-aquifer-noise-init.asm regenerates33504b0.

Next integrate ownedfactory sitegeometry->seededstatus(explicitheights)->
barrierpressure, then finalfluid/soliddensityselection. Needtrace actual
13heightquery provider;currently explicitshorts,notinferredterrain. Root
constructor33504b0 called3357b38 withsametopfactory asore/cave/noodle.
Structures/basefactory/registry/surface/population/fullgameparity stillopen.

## Previous handoff: explicit aquifer fluid status, 2026-11-07

Added getBedrockAquiferStatusModel(native33ae820), explicit13signedshort
terrainheight inputs,seaLevel and[floodedness,spread,lava]noise values.
Preserves heightbranch ordering, center-waterinfluence, signedshortwrap,
floodclamp/thresholds, emptyfluidlevel-4096,40blockbands+spreadquantization,
minheightcap andstrictlava threshold. Onlyconsumednoise finite;NULLaccepted
on heightbypass. Result correction/updatefields zero;notpressureevaluation.
13heightquery offsets documentedinheader/noisenotes. Missingnativeheight
provider throws; model requires explicitheights rather thaninventingfallback.

1200 independent tests/bedrock_aquifer_status_export.py cases + NULLnoise
bypass/erroratomicity pass. Fresh GCC26/26 and optimized Zig26/26;no processes
remain. Allwork uncommitted. Next implement seeded aquifer4noises/factory
and heightprovider, then compose sites->status->pressure->finalfluidselection.
Fullworldsupport stillmissing structure/basefactory/registry/surface/population.

Nativefullstatus scratch%TEMP%/cubiomes-aquifer-status-generate.asm regenerates
--function0x33ae820. Noisebundlefields+0barrier,+38floodedness,+70lava,+a8spread,
factory+e8/f0. Needfindconstructor/namedconfigs. Floodsample(X,Y*float.67,Z),
spreadsample(floorX/16,floorY/40*float.7142857313156128,floorZ/16),
lava(floorX/64,floorY/40,floorZ/64). Readlatestnoisenotes for exactformulas.

## Previous handoff: aquifer-site geometry, 2026-11-07

AddedBedrockAquiferPoint/findBedrockAquiferSitesModel from33adeb0. Explicit
positionalfactory,blockX/Zwithin30million,Ysignedshort. Cellorigin floor
((X-5)/16,(Y+1)/12,(Z-5)/16); loopX0..1,Y-1..1,Z0..1. Positionalhash on
cellcoords;drawnextInt10/9/10 -> site(cellX*16+dx,cellY*12+dy,cellZ*16+dz).
Distanceint64native butlocaldeltasfitint32;later traversal entries win ties.
No cache needed for fresh deterministicgeometry. Does not generatefactory
or fluidstatus; connect resultingpoints to statusprovider then pressureAPI.

512 independentgeometry fixtures pass across fourfactories,negative cell
boundaries,worldborder/Ylimits;errorspreserveoutput. Fresh GCC26/26 and
optimized Zig26/26;no processesremain.Allwork uncommitted.

Next33ae700 is cachewrapper:maps sitecoords floorX/16,Y/12,Z/16 to20byte
entry;entry+0c INT_MAX meansmissing, then calls33ae820 to compute status,
cacheslevel+0c/lava+10. Trace33ae820 next, aquiferfactory/noise constructors,
barriersampler3053f60. Fullfluid/solidselection and structures stillmissing.
Scratchwrapper:%TEMP%/cubiomes-aquifer-status.asm,regenerateprobe33ae700.

## Previous handoff: explicit aquifer pressure composition, 2026-11-07

Added BedrockAquiferSite/Result and combineBedrockAquiferModel: native33adeb0
nearest-three pressure arithmetic,33adcb0 piecewise shape, explicit barrier
noise and fluidlevel/flags. Sites must be nearestsorted,squared distances
0..INT32_MAX,levels signedshort,lava0/1. BelowY-54 bypass acceptsNULLsites,
returnslevel-54/lava/zero correction,needsUpdate onlyY-55. Otherpath preserves
native weights1-abs(distanceDelta)*.04, update threshold>-.4, pressuregate>-1,
pairshape/barrier[-2,2]range and positivezero finalMAXSS behavior.

1200 independent tests/bedrock_aquifer_export.py cases pass, plus consumed
NaNatomicerror and below-54NULL bypass. Initialoracle used Pythonmax that
retainednegativezero at tie; corrected to nativeMAXSS secondoperand+0.
Fresh GCC26/26 and optimized Zig26/26 pass;no processes remain. Uncommitted.

Still explicit nearestsites/barrier, NOT seeded aquifer generation. Need
trace33adeb0 site search/cache initialization at33add30,fluidstatus provider
33ae700 and barrier sampler3053f60 (calledatblockX,Y*.5,blockZ). Scratch
%TEMP%/cubiomes-fluid-density.asm regenerates --function0x33adeb0.
Leaf33adcb0 lacks unwind;rawobjdump VA1433adcb0..1433add2a.
Next implement seeded sites/fluidstatus/barrier, then densitycorrection and
finalfluid/solidselection; structures/basefactory/registry/surface stillopen.

## Previous handoff: integrated density and ore slots, 2026-11-07

Added BedrockSolidDensityGrid (existing raw/noodle grid,three ore lattices,
chunkcoords), sampleBedrockSolidDensityGridModel and sampleBedrockSolidDensityModel.
Builder composes seeded raw/noodle/ore fields with explicit blend/cache
metadata. Block sampler applies density interpolation/squeeze/noodlecut;
when positive, interpolates ore fields, samples gap directly at blockcoords,
uses owned ore factory with proven defaultrecordbounds0..50/-60..-8.
Returns density and oreslot0..6, NOT finalblock. Nonpositive path skips ore
and accepts NULLorestate. Atomicerrors preserve both outputs.

Independent tests/bedrock_solid_density_export.py: two complete eightfield
grid digests (16400 floats) and384 density/oreslot pairs:seed1originbias-64,
seed4294967297(-17,31)bias-65. Invalidlocalcoord preserves outputs;
negative-density NULLore bypass checked. Existing48000selector cases still
cover allslots/rarevariants. Fresh GCC26/26 and optimized Zig26/26 pass;
no processes remain. All work uncommitted, including newexporter/header.

Importantlimitation: these densities precede structureadaptation and fluid
adjustment; actualnative3353fc0 performs those before finalpositive test.
Thus integrated oreslot result is an experimental prestructure model, not
actualworldblock parity. Also gap samples eagerly on positivepath even if
oreselector laterbypasses; valid initializedstate is required. Next trace
base-stone factory and registryidentities, structure2c56d80 and fluid33adeb0,
then actualsolid/fluid selection. Surface/population/gameparity stillopen.

## Previous handoff: seeded ore factory and lattice, 2026-11-07

BedrockOreNoise now owns factory[2] derived from namedminecraft:ore stream
and two nextLong draws. Rootprovenance:33578d0 saves RDXfactory inRDI at
3357900;3357b4e passes sameRDI to346d220, same as cave/noodle constructors.
Native346ca20 fills allthree1025cell orearrays with1;3355770 samples three
fields only when finalcached rawdensity>=-150. AddedsampleBedrockOreGridModel
with gate, originalnative X/Z/Ycoordinates, floor(bias/8), atomicoutput and
NULLnoise bypass when everycell<-150. No gap lattice:gap sampled atblocks.

Independent tests/bedrock_ore_grid_export.py: three full3075float grid digests
plus factorywords;seed1originbias-64,seed4294967297(-17,31)bias-65,
seed42worldborder(1875000,-1875000)bias7. Thresholdmix-151/-150/0,
lateNaNatomicity and allbypassNULL tests pass. Fresh GCC26/26, optimized
Zig26/26;no processes remain. All work uncommitted.

Native recordbounds now proven346ca20:positive[0,50],nonpositive[-60,-8].
Next connect raw/noodle blockdensity, ore lattice interpolation, directblock
gap and ownedfactory selector; resolve sixblockregistry identities (global
addresses recorded in noise notes). Base-stone factory remains explicit;
traceits constructor. Structureadaptation/fluid/surface/population stillopen.

## Previous handoff: ore-vein selector, 2026-11-07

Added selectBedrockOreVeinModel(native346cd90): explicit interpolated toggle,
A/B, directly sampled gap, positionalfactory words and positive/nonpositive
record Ybounds. Returns0default or1..3positive slots/4..6nonpositive slots.
Preserves strict boundaries, float arithmetic and positional RNGdraworder.
Oreconsumer converts blockcoords tofloat before flooring/hash; basestone
uses integercoords. Factored common stonePositionStream; existingbasestone
fixtures remain green. Roundedcoords outsideint32 rejected on consumedpath.
Independent tests/bedrock_ore_selector_export.py covers48000 cases, allseven
outputs including both rarevariants, gapthreshold adjacentfloats, skipped
NaNfields and atomicerror. Fresh GCC26/26 and optimized Zig26/26 pass;
no processes remain. All edits/newfixtures uncommitted.

Decoded inline13bytefactoryname at43ea098: minecraft:ore; MD5bigendianwords
11207227798492025197/3091299299654006625. Constructor346d220 names stream
then takes two nextLong outputs for positionalfactory (see native notes).
Still need prove rootfactory provenance and integrate factorywords into owned
state. Next implement native threeorefield lattice densitygate/defaults,
interpolation, directblock gap and selector composition, resolve registry
records and integrate solidselection. Structureadaptation/fluid/surface and
fullgameparity remain open. Selector fixtures are transcriptions, not gameoutput.

## Previous handoff: seeded ore-noise fields, 2026-11-07

Added BedrockOreNoise owned8Perlin state, initBedrockOreNoiseModel and
sampleBedrockOreNoiseModel. Nativeconstructor346d220 establishes names
ore_veininess(-8),ore_vein_a(-7),ore_vein_b(-7),ore_gap(-5),all[1].
Sampler scales1.5/4/4/1, nativeDoublePerlin and clamp[-1,1].42 independent
four-field fixtures cover six seeds, fractional/negative/worldbordercoords,
and invalid-coordinate output preservation. Fresh GCC26/26 and optimized
Zig26/26 pass; no processes remain. All work uncommitted.

Next implement346cd90 ore-vein decision and integrate three lattice fields
plus separately sampled block-coordinate gap. Current ore sampler samples
allfour together; it does not implement native densitygate/lattice defaults,
interpolation, positionalfactory or registryblock selection. Constructor
scratch %TEMP%/cubiomes-ore-init.asm regenerates via probe --function0x346d220.
Constructor also builds positionalfactory from a13byte inline string at
RVA43ea098; decode it and finish tracing rootfactory->namedstream->two
nextLong words at346daf5..346dbb7. Actual solidregistryrecords still open.
Read latest noise notes for native offsets and previous ore branch mapping.
Full support remains incomplete, including structure/fluid/surface/population.

## Previous handoff: base-stone selection, 2026-11-07

Added `selectBedrockBaseStoneModel` native33afae0. Takes explicit positional
factory words object+8/+10, returns alternate(object+18) versus caller default;
registry identities and worldseed->factory constructor remain unresolved.
Y<0 alternate,Y>8 default;0..8 compare 1-Y*.125 strictly greater than first
position-seeded xoroshiro24bitfloat. Native32bit Xproduct/sign extension,
64bit wrapping hash/arithmeticshift16 and zero fallback retained.
Independent tests/bedrock_base_stone_export.py:1925 cases, five factories,
worldborder/int32extremes, zero fallback, endpoints. Fresh GCC26/26 and
optimized Zig26/26 pass; no processes remain. Work remains uncommitted.

Next implement ore-vein selector346cd90 and named auxiliary samplers
346dd70/de30/def0; scalar branch mapping/constants are saved at top of noise
notes. Then resolve factory/block registry construction and integrate solid
selection. Structure adaptation and fluid/aquifer stages still open. All
current fixtures are independent transcriptions, not executed game oracles.

## Previous handoff: seeded block-density integration, 2026-11-07

Added `BedrockBlockDensityGrid` (raw1025, noodle4x1025, signedheightBias),
`sampleBedrockBlockDensityGridModel` and `sampleBedrockBlockDensityModel`.
Caller initializes existing BedrockDensityNoise and separate BedrockNoodleNoise
with the same seed. Grid builder composes raw pipeline with seeded noodle
sampling at identical X/Z/Y native coordinates; rawdensity<-150 uses all1
noodle defaults. Explicit blend/cache metadata retains existing semantics.
Block sampler interpolates allfive fields and applies squeeze/noodlecut.
LocalY0..319 maps to floor(heightBias/8)*8+localY. Atomic output on failures.

Independent exporter `tests/bedrock_block_density_export.py` generates two
complete five-field grid digests and192 blockdensity samples, seed1 origin
bottom-64/top320 and seed4294967297 chunk(17,-31) bottom7/top327; absent
blend/cache inputs. Includes late-noodle-corner invalid-input atomicity.
Fresh GCC26/26 and optimized Zig26/26 pass; no processes remain.
Native coordinate evidence:3355b69/77/7c stores xmm11/7/8 into coordinate
vector consumed by33b0100 after cached-density, before rawdensity store.
This integration is before structure adaptation/fluid/solid selection; it
does not produce block types. Next trace3353fc0 callees2c56d80(structures),
33adeb0(fluid state),33afae0/346cd90(solid selection), and auxiliary fields
346dd70/346de30/346def0. Full support remains incomplete, all work uncommitted.

## Previous handoff: interpolation implemented, 2026-11-07

Added `interpolateBedrockDensityGridModel` to bedrock_noise.c/.h. Native
corner axes are now verified: r12 indexes X, r15 indexes Z; base is
41*(5*X+Z)+Y, next-X base adds205 and next-Z adds41. Quad at RVA440be30
decodes (0,0,0,.25); vertical reciprocal is .125. Native order Z->X->Y.
Local coordinates x/z0..15,y0..319, relative to floor(heightBias/8)*8.
Only consumed corners require finiteness; errors preserve output.

Independent exporter `tests/bedrock_interpolation_export.py` and generated
header verify an asymmetric irregular-mantissa grid at all81920 block
positions by digest; C tests also check invalid coordinates, late-corner NaN
atomicity and ignoring unconsumed NaNs. Fresh GCC26/26 and optimized Zig26/26
pass. No running processes remain. Tests are transcription parity, not game
execution. Next compose rawdensity and four seeded noodle grids, interpolate
all five and apply existing noodle-density consumer. Other auxiliary fields,
structure adaptation and fluid/solid block stages remain open. Work remains
uncommitted, including essential untracked exporter/header files.

## Previous handoff: interpolation investigation, 2026-11-07

The most recent work after the noodle-density implementation was read-only
inspection. No interpolation implementation or new tests have been added yet.
Last completed validation remains **26/26 GCC and 26/26 optimized Zig**, with
540 independent noodle-density scalar fixtures. No processes are running.
This documentation update does not claim a new test run or full game parity.

Resume by resolving the corner bases and axis order in native `3355d90`, then
implement float-order-preserving interpolation and connect raw-density and
noodle grids to `applyBedrockNoodleDensityModel`. Detailed offsets and the
unverified axis hypothesis are recorded at the top of `bedrock-noise.md`.
Do not treat those hypotheses as established native behavior.

The prior scratch disassembly is `%TEMP%/cubiomes-density-column-caller.asm`.
Scratch files are conveniences; regenerate them from the pinned executable
using `tests/bedrock_native_probe.py` if missing. The last constant-decoding
command had an unmatched parenthesis; it did not reveal a tool/native blocker.
Decode four floats at RVA `440be30` next and inspect assignments to
`[rbp-40]` and `[rbp-44]` before the corner-loading loop.

All work remains saved **but uncommitted**, with essential untracked C modules,
Python exporters and fixture headers. Preserve the entire working tree, and
leave unrelated `silence.exe`, `silence.pdb`, `silence_trim_find.c` alone.
Read-only client inspection is authorized; do not launch or execute client
code, modify worlds, or claim these transcription fixtures are game output.
The full Bedrock 1.18.30 goal remains incomplete: interpolation integration,
other auxiliary fields, structure adaptation, fluid/aquifer and solid-block
selection, surfaces, population, provider state, far-jagged coordinates, and
independent game parity still need work.

**Newest noodle-density consumer checkpoint:** implemented
applyBedrockNoodleDensityModel (3353fc0 squeeze then33afeb0 noodle cut).
540 independent scalar fixtures pass, fresh GCC/optimized Zig26/26.
No live processes remain. Native leaf33afeb0 has no unwind entry; use raw
objdump VA1433afeb0..1433aff61 if regenerating.
**Next interpolation/blocks:** finish mapping corner index/axis order in
3355d90 around33564d0 and3356550..33566dc, connect rawdensity/noodle grids
to block samples.3353fc0 then conditionally adds structure adaptation via
2c56d80, uses fluid state33adeb0 for nonpositive density, solid selection
33afae0 and346cd90 for positive density, else fluid/air branching. Need trace
those stages; scalar noodle model does not generate blocks or add structure
adaptation. Detailed formulas in noise notes. Full support remains incomplete.

**Newest noodle auxiliary checkpoint:** resolved four arrays33b0100 as
noodle/toggle,thickness,ridgeA,ridgeB; added owned8PerlinBedrockNoodleNoise,
constructor and seeded sampling.126 independent samples pass (threshold
neighbors, world-bordercoords, all fourfields). Fresh GCC/Zig26/26; no processes.
Noise configs[1], first-8/-8/-7/-7; ridges coordinates*float8/3; outputsclamp
[-1,1]. Fresh work arrays defaultALL1; density<-150 skipsampling and retains1.

**Next interpolation/consumer trace:**33afc00 loads eightgrid corners into
interpolator, called33564e1.3356550..33566dc performs successive float
interpolation in caller3355d90, then **335675c calls3353fc0** for block/density
selection. Trace3353fc0 and field interpolation order/rates. Workctor33afca0
stores signedshortwrap(heightBias+4) at+8 (likely noodle verticalbounds; exact
consumer still to trace). Auxiliary346dd70/de30/def0 fields also remain open.
Rawdensity state/API does not include noodle grids yet. Full blocks/world parity
still incomplete.

**Newest end-to-end rawdensity checkpoint:** implementedBedrockDensityNoise,
initBedrockDensityNoiseModel andsampleBedrockRawDensityGridModel. Initializes
all components from one64bit seed and composes8x8columns/explicitblends,
three terrain grids,5x5x41 pre-cave density, seeded caves, slides and explicit
cacheentries. Contains interior generator/spline pointers: initialize at final
address, do not copy/move. Three independent seeded1025-cell final fixtures
pass, including mixed all4columnblend branches, densitycache and fractional
dimension bias. Fresh GCC/optimized Zig26/26. No live processes remain.

**Next full-world steps:** trace auxiliary33b0100 fields and consumers,
346dd70/de30/def0 auxiliary arrays; implement native interpolation/auxiliary
combination, aquifers/fluid/block selection, surface and population stages.
Rawdensity API does not generate blocks or infer provider/cache state. Modern
far-jagged guards and independent game parity remain open. Existing public
terrain estimates have not been promoted/replaced by this model pipeline.
Independent end-to-end exporter:tests/bedrock_raw_density_export.py.

**Newest slides/cache checkpoint:** addedapplyBedrockDensitySlidesModel and
finishBedrockDensityGridModel. Native top/bottom slides then optional per-cell
cached-density entries; temporary output supports aliasing and atomic failures.
1435 scalar fixtures and three complete1025-cell finish grids pass. Fresh GCC
and optimized Zig26/26; no live processes remain.
**Next end-to-end rawdensity integration:** combine column8x8 + explicit blends,
terrain rawgrids, pre-cave combination, seeded cave grid, slides/cache into one
reviewable API; generate independent complete seeded fixtures (including no
cache and mixed explicit cache/blend inputs). Then address auxiliary arrays,
interpolation/aquifers/blocks/surface and remaining parity gaps. Components now
exist separately; complete world terrain is not yet integrated or game-verified.

**Newest complete seeded cave checkpoint:** added ownedBedrockCaveNoise,
initBedrockCaveNoiseModel, sampleBedrockCaveDensityModel andshapeBedrockCaveGridModel.
Native branch-specific sampling and scale128;2D base=float(rawheightBias)*.125.
432 independent six-seed point cases and two complete1025-cell patterned-density
cave grids (including world border) pass. Tests cover in-place grid operation,
late-cell preservation, disabled dense fields on sparse branch and full bypass
with NULL state/coords. Fresh GCC/optimized Zig26/26; no live processes.

**Important next-step refinement:**33b0100 does NOT modify the density buffer
in3355770. It writes four auxiliary noise arrays and restores callee-saved
xmm6; caller ignores return and stores its unchanged xmm6 density at3355c97.
Thus native rawdensity is cave->topslide33556d0->bottomslide->cached-density
33549b0; later calls compute auxiliary grids. **Next implement slides and
cached-density grid composition, then seeded end-to-end raw density.** Auxiliary
noise arrays remain required for full block/world support, but are not a missing
density transformation. Inspect top-slide dimension shorts at+c8/+ca, floor-div8;
bottom factor=index*float(1/3), blend toward15. Originalnotes calling33b0100
"final density processing" are superseded. Full blocks/provider/far-jagged remain open.

**Newest pillar checkpoint:** implementedBedrockPillarNoise, named constructor,
native33af0a0 sampler and scalar combination. Configs pillar(-7,[1,1]),
pillar_rareness(-8,[1]),pillar_thickness(-8,[1]).42 seeded samples (oneactive
pillar) and57 scalar cutoff/sentinel fixtures pass; fresh GCC/optimized Zig
26/26. No live processes remain. All primitive cave terms now have seeded
models, but they are not yet composed into a seeded shaper or cave grid.

**Next implement composite seeded33aecf0:** aggregate roughness/spaghetti3D/
spaghetti2D/body/pillar states, sample only the native branch's consumed fields,
then shapeBedrockCaveDensityModel(scale128). BaseElevation is now proven
**float(raw signed dimension short+0xc8)*.125**, not floor(short/8):
constructor335443f..3354451. Below-150 bypass;[-150,200) roughness+3D+entrance;
>=200 additionally cheese,layer,2D,pillars. Then validate complete cave grids
with the pre-cave density pipeline, slides/cached-density/final33b0100.

**Newest entrance/layer/cheese checkpoint:** implemented pointer-free
BedrockCaveBodyNoise, native named initialization and field-selective sampling.
Entrance(-7,[.4,.5,1]), layer(-8,[1]), cheese(-8,[.5,1,2,1,2,1,0,2,0]).
234 independent six-seed vectors pass, including fade-knot adjacentfloats and
world-border samples. Fresh GCC/optimized Zig pass26/26; no live processes.
**Next: pillar helper33af0a0 plus named pillar/pillar_rareness/
pillar_thickness configuration audit** (bundle0/+38/+70; first-7/-8/-8).
Then all primitive cave terms exist: compose seeded33aecf0 with branch-specific
sampling and native work+8 baseElevation, validate cave grids, then slides,
cached density and final33b0100 output. Full public terrain remains incomplete.

**Newest seeded spaghetti2D checkpoint:** implemented33af6b0 with four
named single-octave[1] fields(-7/-8/-11/-11), explicit baseElevation(work+8),
rarity/thickness/shape/elevation arithmetic and elevation bypass at base8.
84 seeded samples and648 scalar fixtures pass; fresh GCC/optimized Zig26/26.
No live processes remain.
**Correction to older notes/API labels:**33aef80 is cave entrance, not2D;
33af6b0 is2D, not entrance. BedrockCaveTerms now has correct names in the
same positional order; branch arithmetic/fixture outputs unchanged.
**Next:** seeded entrance33aef80 (bundle2d8; constructor335252b first-7,
amplitude vector still to audit), cheese33afa10, pillars33af0a0 and layer.
Then assemble seeded cave terms and grid, slides/cached density/final output.
Resolve work+8 dimension-derived baseElevation when composing with generator.
Correct2D scratch: TEMP/cubiomes-spaghetti-2d.asm; oldcave-2d.asm is entrance.

**Newest seeded spaghetti3D checkpoint:** implemented owned8-Perlin
`BedrockSpaghetti3DNoise`, initialization, seeded33af3c0 sampler and explicit
field-output arithmetic. All4 fields are single-active-octave[1]; configs
-7/-7/-11/-8 verified in3351230. Independent42 seeded samples and275
threshold/thickness/clamp fixtures pass; roughness remains validated after
sharing internal single-octave helpers. Fresh GCC/optimized Zig26/26. No
live processes remain.
**Next: decode33aef80 completely and audit/init its spaghetti2D fields**
(bundle+a8/+e0/+118/+150, configs-7/-8/-11/-11), then cave entrance,
pillar, layer and cheese helpers and seeded shaper/grid composition. Use
TEMP/cubiomes-cave-2d.asm and cave-noise-init.asm. Full caves/public world
terrain, modern far-coordinate behavior and later density stages remain open.

**Newest seeded cave-roughness checkpoint:** implemented named
spaghetti_roughness(-5,[1]) and spaghetti_roughness_modulator(-8,[1]),
pointer-free four-Perlin state and native33af280 sampling.42 independent
six-seed sample fixtures (including world-border triplets) pass; fresh GCC and
optimized Zig26/26. No processes remain. Full seeded cave shaping is unfinished.

**Constructor breakthrough / next:** factory33578d0 calls **3351230** into
temporaryrbp+3c0 at3357b48, then moves through33581d0 into factory-output+78
(generator+1d0). Constructor3351230 names all16 cave fields; mover3352de0
confirms offsets (table in noise notes). Scratch TEMP/cubiomes-cave-noise-init.asm,
cubiomes-cave-noise-move.asm, cubiomes-noise-factory.asm. Next implement seeded
spaghetti3D: fields188/1c0/1f8/230, firstoctaves-7/-7/-11/-8; verify each
amplitude-vector length/value before constructing. Then remaining helper fields
and cave-grid composition, slides, cached-density/final output. Do not mistake
3358620(climate move) for the cave constructor.

**Newest cave composition checkpoint:** added `shapeBedrockCaveDensityModel`
for33aecf0 control/arithmetic from explicit helper outputs.180 independent
fixtures cover bypass/sparse/dense paths and threshold neighbors. Fresh GCC
and optimized Zig pass26/26. No live processes remain. This is not seeded
cave sampling yet: helper outputs still must be computed from native noise.

**Next cave work:** resolve cave noise initialization in factory33578d0 for
bundle at generator+1d0, starting roughness DoublePerlins at bundle+268 and
+2a0. Trace/init their named parameters, implement33af280, then33af3c0,
33aef80,33afa10,33af6b0,33af0a0 and layer DoublePerlin+310. Work object+c
scale is128 (constructor3354488); +0 points to generator+1d0, +8 dimension
derived value. TEMP holdscubiomes-cave-shaper.asm, cubiomes-cave-2d.asm,
cubiomes-cave-cheese.asm, cubiomes-modern-generator-init.asm. Detailed new
helper arithmetic/addresses recorded in noise notes. Modern far-coordinate
guards and full cave/density integration remain open.

**Newest grid/blending/pre-cave checkpoint:** implemented
`sampleBedrockTerrainColumnGridModel` (8x8 quart columns at chunk*4-2),
explicit per-column dispatcher blending, and
`combineBedrockTerrainDensityGridModel` (select5x5 columns and assemble1025
pre-cave cells with dimension-bias Y origin). All four native dispatch paths
are represented explicitly: absent/cached context and absent/present legacy
patch. NULL blend array means context-absent, not inferred world state.
Independent fixtures verify three full640-float column grids and three1025-
cell density grids, including mixed branches and late-error preservation.
Fresh GCC and optimized Zig pass26/26. No live processes remain.

**Next: native cave shaping `0x33aecf0` and its seeded noise dependencies.**
Trace helper calls33af280/33af3c0/33aef80/33afa10/33af6b0/33af0a0 and constructor
state before composing caves, then top/bottom slides, cached density and final
33b0100 output. Column provider/storage inference and modern point-Perlin
large-coordinate conversion remain open. Full public world terrain still
does not use these explicit stage models.

**Newest seeded column implementation checkpoint:** added
`BedrockTerrainColumn` and `sampleBedrockTerrainColumnModel` reproducing the
unblended33ad300 record: warpedX/Z,C,W,E,offset,factor,jagged,T,H. It uses the
seeded generator's existing climate/offset/factor state and explicit same-seed
jagged state/graph. Independent Python validates72 full ten-field records
over6seeds/12positions;3 records exercise nonzero jagged contribution. All
26 suites pass on fresh GCC/optimized Zig. No live processes remain.
**Next: compose native8x8 column grid at chunk*4-2 with dispatcher33547b0
blending, then feed selected5x5 columns and raw terrain grids into density
assembly. Cave shaper33aecf0 and later stages are still open.** Existing
modern point-Perlin coordinate guards still limit large-coordinate jagged
sampling; this turn does not establish world-border column parity.

**Newest native jaggedness spline checkpoint:** implemented
`createBedrockJaggednessSplineModel`, decoded from3213280/32178a0/3217d70/
32181d0. Independent Python provides2241 exactfloat fixtures including every
knot's adjacent floats. Fresh GCC and optimized Zig pass26/26 suites.
No live processes remain. Graph owns caller SplineStack pointers and must not
be moved after construction. Existing biome/offset/factor state is unchanged.

**Next: seeded column composition.** Sample warped quart X/Z and C/E/W from
existing native climate; evaluate offset-.50375, factor*128 and this new
jagged coefficient with coords(C,E,ridges,W); invoke seeded jagged contribution
at ORIGINAL quartX/Z; then native33547b0 blend dispatcher consumes the triplet.
33ad300 output40bytes contains warpedX/Z,C,W,E,offset,factor,jagged,T,H.
Add independent column fixtures before full8x8 and5x5x41 density composition.
Caves and modern point-noise out-of-range conversions remain open.

**Newest seeded jagged implementation checkpoint:** added separate pointer-free
`BedrockJaggedNoise`, `initBedrockJaggedNoiseModel` and
`sampleBedrockJaggedContributionModel`. Named minecraft:jagged,32 Perlins,
octaves-16..-1, native coefficients/normalization and33ad920 sign-dependent
contribution. Independent Python provides216 seeded contribution vectors.
Fresh GCC and optimized Zig pass26/26 suites. No live processes remain.

**Next jagged graph trace:** saved full3213280 disassembly to TEMP
`cubiomes-default-terrain-graphs.asm`. Jagged outer nodes at continentalness
-0.11/0.03/0.65 (code321406b..321412a), with zero then helper32178a0(.5,0)
then32178a0(1,1). Helper32178a0 calls3217d70 twice; decode both completely to
establish nested erosion/ridge/weirdness nodes before porting the graph.
Existing Java createJaggednessSpline is a comparison only, not proven native.
Then construct seeded columns, blend their triplets and assemble density.
**Remaining sampling domain gap:** jagged uses modern point Perlin which still
rejects out-of-int32 floor coordinates at high quart*6000 frequencies. The
legacy-grid overflow fix does not automatically establish modern semantics.
Trace modern conversion before claiming world-border jagged parity.

**Newest column-producer research checkpoint:** resolved concrete generator
vtable `0x5241208`, slot+0x178 -> **`0x3354d20`**. It builds an 8x8 grid
at quart origin `(chunkX*4-2,chunkZ*4-2)`, record stride40, calling
`0x33ad300` then existing blend dispatcher `0x33547b0` for every column.
Fields +14/+18 are blended offset/factor; +1c is overwritten by blending
with the already noise-modulated jagged contribution, not a raw coefficient.

**Next implement seeded column state:** native climate includes additional
named `minecraft:jagged`, first octave-16 with16 amplitudes1, and a jaggedness
spline. Existing Bedrock climate struct has only46 Perlins and offset/factor
graphs, so extend separately or carefully preserve existing initialization.
Jagged coefficient graph is constructed by **`0x3213280`** (called from
33acf00 at33ad249), evaluated by32185e0. Trace its default graph before using
the existing Java reference `createJaggednessSpline`. Native jagged sample uses
quartX/Z *6000, and coefficient<=0 returns0; otherwise negative/zero noise
halves coefficient before multiplying. Exact operation order is in noise notes.
No runtime changes or new test run in this static-research turn; latest
validated implementation remains26/26 GCC/optimized Zig. No live processes.

**Newest coordinate-overflow checkpoint:** the terrain grid now reproduces
finite SSE conversion overflow instead of rejecting it. Native floor leaves
the float unchanged when cvttss2si produces INT32_MIN; re-conversion gives
masked lattice zero and fraction zero. Reference-Y truncation uses the same
sentinel, while quantization uses this native floor. Nonfinite derived values
still fail atomically. Independent grid fixtures expanded to 128; density
fixtures now include four complete triplets, one at chunk(1875000,-1875000).
Fresh GCC and optimized Zig pass 26/26. No live processes remain.

**Next column trace:** `0x3355d90` receives its column view in R9 (does not
produce it). Query `0x3244ad0` converts packed chunk coordinates to quart
origins, builds a view via `0x3095530` using generator+0x38, invokes generator
virtual **+0x178**, then composes via `0x3470b60`. Resolve that virtual target
from the concrete generator vtable and trace the column fields +14/+18/+1c.
Scratch caller assembly: TEMP/cubiomes-density-column-caller.asm.
The previous signed-int32 coordinate gap below is superseded for finite
legacy-grid coordinates; broad game terrain parity is still unproven.

**Newest density-input checkpoint:** `sampleBedrockTerrainDensityInputsModel`
now derives native caller origins/scales and samples the three 5x5x41 volumes.
`combineBedrockTerrainDensityModel` implements their exact pre-cave mixing and
base gradient with explicit native column fields. Independent fixtures cover
three complete triplets and 378 scalar combinations; GCC and optimized Zig
pass 26/26 suites. No live processes remain.
**Next: trace column-field production through `0x3355d90` and cache query
`0x3244ad0`, then cave `0x33aecf0` and later stages. Also resolve native
out-of-int32 coordinate conversion before claiming world-border terrain:**
the existing grid model rejects those coordinates, and scale 684.412 can
produce them inside the nominal world border. Do not claim complete terrain
or full world-border support from these model tests.

**Newest octave/seed checkpoint:** implemented
`sampleBedrockTerrainOctaveGridModel` (native `0x30500d0`) and
`initBedrockTerrainNoiseModel` (named terrain stream, 16/16/8 sequential
legacy records). The state is pointer-free. Six independent seeded-state hashes
and 147 full-cell octave fixtures pass, including three complete 5x5x41 grids.
Fresh GCC and optimized Zig pass 26/26 suites. No processes remain.
**Next: decode the density caller `0x3355770` completely enough to derive its
three grid origins/scales, native combination and base-gradient arithmetic;
implement/validate those before the cave, slide and final-output stages.**
Seeded grids now work as explicit models but are not yet public world terrain.
See `tests/bedrock_terrain_octave_export.py` and `tests/bedrock_blending.c`.

**Newest grid-kernel checkpoint:** added `addBedrockTerrainPerlinGridModel`
for native `0x304f100`, both general cached/quantized Y and separate 2D paths.
Independent `tests/bedrock_terrain_grid_export.py` generates 80 full-cell cases
(two streams, eight flag combinations, five geometries), with controlled offsets
for negative initial-Y and cross-column cache cases. C tests also cover invalid
state, capacity, late nonfinite output, preservation and input/output aliasing.
Fresh GCC and optimized Zig both passed **26/26** suites; no processes remain.
**Next: implement octave wrapper `0x30500d0` and named terrain 16/16/8
construction, validate skipped octaves and complete grids, then density assembly.**
The kernel currently adds to an explicit buffer and is not integrated into the
world-seeded terrain pipeline. Full support remains incomplete.

Gradient comparison is resolved: legacy `0x427b560` stores float32 triples;
modern `0x427b620` stores int32 triples. Decoding their respective types gives
exactly equal numeric gradients. Earlier raw-float comparison was not meaningful.

**Latest implementation checkpoint:** `initBedrockTerrainPerlinModel` now
implements the float-draw legacy record constructor and duplicated permutation.
Independent exporter `tests/bedrock_terrain_perlin_init_export.py` provides eight
stream-state/full-permutation fixtures; C tests cover all eight flag combinations
per stream, offsets, final RNG state and invalid-input preservation. Fresh GCC
and optimized Zig builds both passed **26/26** suites. No live processes remain.
Next: trace the kernel's separate 2D branch and implement the grid oracle/model.

## Goal and working rules

Complete Bedrock **1.18.30** support in this Java world-generation project.
The goal is **not complete**. Passing explicit-model tests does not establish
full world-generation parity. The user wants autonomous continuation and
durable Markdown notes; ask for help when evidence or access is truly missing.

Workspace: `C:\Users\noten\Documents\GitHub\cubiomes`, PowerShell.
Changes are saved **but uncommitted**, including essential untracked modules,
tables, tests, fixtures and this document. Do not run reset/clean or discard
untracked files. Preserve unrelated `silence.exe`, `silence.pdb` and
`silence_trim_find.c`. No commit or remote backup has been made by this handoff.

Inspect the installed client statically and read-only. Do not execute client
code, launch the game, or mutate worlds. Running project code and independent
oracles is allowed. No subagents have been authorized. No live tool processes
remain at this checkpoint.

## Implemented versus unfinished

- Edition/version APIs, RNGs, slime chunks and release-specific structure
  candidates exist. Structure candidates do not prove generated structures.
- Native-derived Overworld climate initialization, float splines, quantization,
  default biome table/tree and public point/volume biome queries are integrated.
  The table has 7,578 leaves and its built tree 8,528 nodes. Broad independent
  in-game parity remains unproven. Nether/End paths also exist.
- Village/shipwreck biome viability uses the native biome path. Search geometry,
  terrain estimates and parts of general structure viability remain approximate.
- Stronghold and mineshaft construction/population RNG models exist, with
  important entry-state/eligibility/world-state limitations. See
  `bedrock-strongholds.md` and `bedrock-mineshafts.md`.
- Shipwreck templates, selection, marker/chest RNG and much saved-seed loot
  generation exist. General world-to-placement/chest RNG, actual placement,
  enchanted armor and generated treasure-map contents remain incomplete. See
  `bedrock-shipwreck-loot.md` and `bedrock-reference.md`.
- Explicit native-derived terrain blending helpers now cover cached terrain
  parameters, named blending simplex, patch interpolation/build/conversion,
  stored-height averaging, seeded legacy patch composition and cached density.
  Their inputs still include world-state data not generally predicted.
- Full density grids, caves, surface/block generation and general population
  are unfinished. Public surface/structure height estimates must not be
  presented as exact Bedrock terrain. Current implementation focus is the
  legacy octave-grid Perlin machinery needed by full density generation.

Primary current implementation is `bedrock_noise.c/.h`; independent Python
exporters and generated C fixtures live in `tests/`. CMake test
`bedrock_native_blending` exercises the recent terrain helpers. The latest
completed validation was **26/26 suites on GCC and optimized Zig**, plus eight
Python probe/parser tests. Subsequent constructor/gradient research changed no
runtime code; these are historical results, not fresh tests of future edits.

## Exact next task

Implement the native terrain octave-grid sampler, with an independent oracle.
Do not replace it with repeated modern point-Perlin calls: its RNG draws,
vertical quantization/cache and 2D behavior differ.

1. Initializer **RVA `0x304edf0`** is decoded and implemented. It copies config
   bytes 0..11 to record +0x80c..+0x817, initializes permutation 0..255, then
   swaps index i with i+bounded(256-i), immediately duplicating finalized i.
   Keep this verified state when implementing the grid sampler.
2. Decode/compare the legacy gradient table **`0x427b560`** against modern
   point-Perlin table **`0x427b620`**. Their distinct addresses alone do not
   prove different values. Legacy triples are now decoded (see noise notes).
   Reading 48 floats from the modern address did not yield an identical table;
   establish the modern table's element representation before interpreting it.
3. Finish the separate 2D kernel branch at **`0x304f191`**.
4. Write an independent Python float32 oracle and fixtures covering RNG state,
   negative coordinates, skipped octaves, repeated Y lattice cells, column
   transitions, initial-Y handling and 2D behavior. Then implement the C model
   and meaningful error/alias tests without claiming unsupported inputs.
5. Connect the 16/16/8 terrain grids to density assembly only after grid parity
   is established; trace cave/output dependencies before claiming full density.

### Newest constructor findings, not yet implemented

`0x304ed20`: destination RCX, virtual RNG RDX, config R8. Clears record offsets,
512 int32 permutation entries, flag bytes and extra fields. Calls RNG virtual
slot **+0x28 (`nextFloat`) three times**, multiplies each float by **256**, and
passes ordered X/Y/Z offset floats to `0x304edf0`. The helper receives record,
offset-triplet pointer, same RNG, and copied config in RCX/RDX/R8/R9. Config
copy comprises its first eight bytes and DWORD at +8.

This differs from modern `initBedrockPerlinFloatModel`, whose initializer
consumes three double draws. Reusing that initializer would change the stream.

`0x304f860`: legacy gradient helper loads float triples at **`0x427b560`**, with
`(hash & 15)*12` indexing. Nested 512-entry permutation hashes follow X then Y
then Z. Dot arithmetic is **Y*gy + X*gx + Z*gz**, with separate float rounding.
It interpolates X pairs as `(right-left)*fadeX+left` and returns four values:
Y-low/Z-low, Y-high/Z-low, Y-low/Z-high, Y-high/Z-high. The grid caller blends
Y and then Z. Fractional Y passed to gradients can differ from Y used for fade.

### Grid findings already documented in detail

Wrapper `0x30500d0` clears output and visits octave records of stride **0x818**.
Count is object +0, skip +4, vector begin +8. Frequency starts 1, halves for
each skipped octave and after every sampled octave. Steps multiply by frequency;
kernel adds sampled value divided by frequency.

Record: float offsets +0/+4/+8; int32 permutation[512] +0x0c; flags +0x80c and
+0x80d; reference-Y float +0x810; 2D flag +0x814. General kernel `0x304f100`
(general branch `0x304f41b`) traverses X outer, Z middle, Y inner. The Y-cache
index is initialized once outside those loops. Preserve the observed retention
across columns until evidence establishes otherwise. See `bedrock-noise.md`
for the reference-Y/truncation, quantization and cache branch formulas.

Constructor `0x304fb50` builds 16/16/8 octaves on one RNG, configs bytes 1/1,
reference float 0 and final byte 1. Named stream is **minecraft:terrain**,
constructed through factory `0x33578d0`. Full density `0x3355770` makes three
5x5x41 grid calls, combines them and invokes cave/slide/cached-density/final
noise stages. Cave `0x33aecf0` and final output `0x33b0100` are not implemented.

## Reproduce static inspection and checks

Pinned client: `%APPDATA%/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe`.
SHA256: `de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.
Do not check binary bytes into the repository. All addresses here are RVAs.

```powershell
python -B tests/bedrock_native_probe.py --exe "$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/Minecraft.Windows.exe" --function 0x304edf0 --objdump C:/msys64/mingw64/bin/objdump.exe
```

The probe verifies the pinned hash. Leaf functions may need raw objdump with
VA = RVA + `0x140000000`. `--rip` finds LEA references only, not MOV. Candidate
xrefs require instruction-level verification. The call scanner now handles
overlapping matches; earlier negative scans may have missed candidates.

Scratch disassemblies in TEMP are conveniences, not durable evidence storage:
`cubiomes-octave-grid.asm`, `cubiomes-perlin-grid.asm`,
`cubiomes-octave-grid-init.asm`, `cubiomes-octave-grid-config.asm`,
`cubiomes-density-assembly.asm`, `cubiomes-density-output.asm`.
Constructor and gradient helper can be regenerated from the command above.

Always require a successful build before testing, to avoid stale executables:

```powershell
cmake --build build -j 4 *> "$env:TEMP/cubiomes-bedrock-gcc.log"
if ($LASTEXITCODE -ne 0) {
    Get-Content "$env:TEMP/cubiomes-bedrock-gcc.log" -Tail 20
    throw "Build failed"
}
ctest --test-dir build --output-on-failure
python -B tests/bedrock_native_probe_tests.py
git diff --check
```

Repeat build/test for `build-zig` after code changes. Its external compiler
cache can require sandbox escalation; the build command has previously been
approved. Do not rerun full suites merely for documentation edits.
