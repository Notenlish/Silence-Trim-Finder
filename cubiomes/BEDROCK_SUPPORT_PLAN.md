# Bedrock world generation: research and implementation plan

> **Active:** start with the newest checkpoint in [docs/bedrock-resume.md](docs/bedrock-resume.md). The historical pause and older implementation status below are superseded. Full Bedrock support is incomplete; preserve all uncommitted/untracked WIP.

**Active resume checkpoint, 2026-11-21:** read the first entry in the resume
document above, then the newest handoff
under "Exact stopping point and next work" below. The goal remains full
Bedrock 1.18.30 support; it is not complete. Work is saved but uncommitted,
including important untracked implementation and fixture files.

see https://github.com/TrinTragula/seeder and https://github.com/anupamme/seeder 

## Restart handoff — current checkpoint, 2026-11-02

**Read this section first when resuming.** It supersedes the historical progress
notes and original research below. The active task is adding Bedrock 1.18.30
support to this Java-worldgen project, currently focused on shipwreck structure
selection, placement RNG, chest seeds and loot. The work is not complete.

### Saved work and repository state

- Workspace: `C:\Users\noten\Documents\GitHub\cubiomes` (Windows, PowerShell).
- All implementation edits, tests, fixtures and notes are saved as files in this
  workspace. They survive a normal laptop restart independently of this chat.
- **Changes are uncommitted and not known to be pushed.** Many new files are
  untracked. Do not confuse saved files with a Git commit or remote backup.
  Preserve the working tree; do not reset, clean or discard it when resuming.
- Existing modified tracked files include `CMakeLists.txt`, `README.md`,
  `biomes.h`, `generator.c`, `generator.h` and
  `.github/workflows/compile-and-create-java-bindings.yml`.
- New implementation modules: `bedrock.h/.c`, `bedrock_rng.h/.c`,
  `bedrock_loot.h/.c`, `bedrock_shipwreck.h/.c`, plus
  `tables/bedrock_shipwreck_1_18_30.h`, `tests/` and the Bedrock documentation.
- Pre-existing unrelated user files `silence.exe`, `silence.pdb` and
  `silence_trim_find.c` must be left alone.
- Detailed implementation/provenance: [backend notes](docs/bedrock-reference.md)
  and [shipwreck notes](docs/bedrock-shipwreck-loot.md). Game test protocols are in
  `docs/bedrock-client-round-2.md`, `-3.md` and `-6.md`.

### What is implemented now

| Area | Current implementation | Practical limit |
| --- | --- | --- |
| Edition boundary | Additive, release-specific Bedrock generator APIs; explicit unsupported/error results; build/test integration | Only claim the release/stages actually implemented; no silent Java fallback |
| RNG/slime | Explicit-state MT19937, bounded/raw/31-bit draws, float/double, skip, region mixing and Bedrock slime chunks | Each generation stage needs its correct seed and draw order |
| Population seed | `getBedrockStructurePopulationSeedModel`: native-derived initial shared Overworld structure stream, using low32(worldSeed) | Earlier structures' consumption is not predicted; this is not shipwreck/chest entry state |
| Biomes | Overworld and Nether queries/volumes, cave-biome adaptation, coarse sampling; End returns `the_end` | Reference comparisons are not exhaustive game verification; coarse cells are samples |
| Structure locations | Versioned candidate configurations and placement/selection paths for supported types, including Nether and End | Candidates are distinct from viable or generated structures |
| Viability | Biome checks, neighborhood rules, optional terrain estimates; Nether selection/biome rules; End radius/region/height filters | Terrain estimates and reference-derived rules are not exact Bedrock terrain |
| Stronghold locations | Static regional candidates, first-three village-linked path, bounded area union and nearest search, source flags/budgets | Universal `/locate` parity remains unverified |
| Stronghold layout | Explicit-input and selected-start world-seeded construction, native height, branch/door variants and chest attempts | Cold eligibility and broad independent native construction parity remain open |
| Stronghold population | All thirteen piece RNG stages: shells, details, torches, webs, eye rolls and conditional chest seeds | No actual block placement or general prediction of prior structure/block/entity state |
| Shipwreck geometry | All 20 installed template dimensions and local chest positions, four explicit rotations, inclusive bounds/overflow checks | No block placement, terrain adaptation or world-seed-derived origin/height |
| Shipwreck selection | `selectBedrockShipwreckTemplateModel`: native resource order, rotation draw, twenty-way choice, extra fourteen-way beach draw | Caller supplies beach classification and an already-positioned placement RNG |
| Shipwreck template RNG | `rollBedrockShipwreckTemplateRngModel`: nine-way wood settings and provisional chest seeds | Caller supplies seedless placed-chest count; no placement success/filtering or marker-order prediction |
| Shipwreck marker order | `getBedrockShipwreckMarkerOrderModel`: native position hash and eight-bucket traversal | Caller supplies transformed DATA-marker positions in insertion order; loader order/filtering unresolved |
| Chest presence/seeds | `rollBedrockShipwreckChestSeedModel`: map seed draw; supply/treasure 50% gate then seed draw if chest exists | Caller supplies marker processing order, bounds/entity state and RNG positioned at marker handling |
| Loot metadata | Actual 1.18.30 map/supply/treasure tables, five pools and 32 entries | Use the `vanilla_1.17.0` supply override, not the outdated base table |
| Treasure loot | Raw item/count/data generation and empty 27-slot inventory from a saved loot seed | One captured treasure inventory matches; world-to-chest seeding remains unresolved |
| Map loot | Item/count/data and inventory slots, canonical `filled_map` ID, `mapDestination` marks unresolved treasure-map search | No target coordinates, map UUID/name/pixels/marker NBT generation |
| Supply loot | Non-armor rolls, all seven suspicious-stew data values, raw stacks and slots | Any selected enchanted armor returns `UNSUPPORTED` atomically; no opened supply inventory verified yet |

`Model` API names intentionally remain experimental. A nonzero explicit saved
loot seed is sufficient for implemented inventory generation, but does not
establish prediction from the world seed. Saved seed zero is the native entropy
fallback sentinel and returns `UNSUPPORTED`. Errors preserve output/RNG.

### Game evidence already captured

User tested the installed **1.18.30.4 game client**, not a dedicated server.
Read-only `level.dat` inspection confirms seeds 1 and 4294967297, default
generation and experiments never used. Keep manual structure observations
separate from reference fixtures and independently read saved inventories.

- Seed 1: village `(152,808)` and shipwreck `(-184,-136)` visually present.
  Strongholds `(1058,1218)` and `(-2526,1362)` visually present; village
  `(-2520,1368)` also present. Stronghold observed anchors are chunk origin +2,+2.
- Seed 1 Nether: fortress `(-336,80)` and bastion `(-664,744)` visually present.
  Their observed anchors differ: fortress +0,+0; bastion +8,+8.
- Seed 1 End: cities `(1336,-1192)` and `(-600,-1816)` visually confirmed.
  One separate modeled rejection had no city seen near its teleport spot;
  this is limited support for that filter, not exhaustive absence proof.
- Seed 4294967297: village `(216,200)` and shipwreck `(-728,392)` visually
  present; no village/shipwreck found at the old seed-1 origin sites, agreeing
  with the model's biome rejections. Initial temple reports were not visually
  confirmed and must not be promoted to positive fixtures.

Saved shipwreck chest observations (X,Y,Z, table and pre-opening saved seed):

| World seed | Chest | Table | LootTableSeed | Verification |
| --- | --- | --- | --- | --- |
| 1 | `(-180,39,-146)` | Map | `1031213336` | Captured unopened; opening not yet verified |
| 4294967297 | `(-727,48,389)` | Map | `665211772` | Opened; all 27 item/count/data/empty slots match |
| 4294967297 | `(-733,50,390)` | Treasure | `1545921123` | Opened; all 27 item/count/data slots match |
| 1 | `(-2521,48,1429)` | Supply | `1152557260` | Newly found in the existing immutable snapshot; unopened |

The treasure totals are 9 iron ingots, 5 gold ingots, 15 iron nuggets, 8 gold
nuggets and 5 lapis. All 27 slots are occupied. Its initial failed prediction
was fixed by tracing the missing zero-bonus and fixed-data draws plus the
native splitting/shuffling streams; the failure is documented, not hidden.

The map totals are one treasure map, four books and eleven paper, confirmed
by the user and saved NBT. Eleven slots are occupied and sixteen empty. The
map saves as `minecraft:filled_map`, Damage 5, with `map_display_players=1` and
`map_uuid=-12884901843`. UUID and other world-owned map NBT are not modeled.
Exact slots are retained in the opened-observation headers in `tests/`.

### Exact stopping point and next work

**2026-11-21 latest:** cappedone-octave noise, materialselector andsampledcolumn
wrapper implemented withindependentstate/point/materialfixtures. FreshGCC/Zig
26/26 andcappednativeaudit75anchors pass. Nextdriverfloor/roofcomposition,
mixedNetherdispatch andvanillaassetcandidateorder/bindings. Fullgoalactive;
activehandoff recordscontracts/evidence/remaining scope.

**2026-11-21 latest:** capped explicit transition pass implemented; finalvtable
confirmed. Independent NumPy80fixtures and rollback/alias checks pass, fresh
GCC/Zig26/26 andnativeaudit50anchors pass. Next material-noise candidate init/
selection, sampled capped wrapper andmixedNetherdispatch. Fullgoalactive;
currenthandoff records exactrules, unknowns andallremaining scope.

**2026-11-21 latest:** positioned Nether floor/roof/builder column APIs and
ordinary Nether chunk pipeline implemented. Independent NumPy180 seeded
fixtures,36 sampled composition and controlled chunk/fullMT/rollback cases pass;
fresh GCC/Zig26/26. Capped dispatch, surfaceNoise/provider derivation and
pre-surface MT positioning remain open, along with remaining fullgoal scope.
Active handoff records exact APIs, limits and next research candidates.

**2026-11-21 current:** dimensiondriver trace corrected Endchunk to nofloor/
noRNG (prior Overworldfloorassumptionwaswrong). FloorthenEndutility renamed;
WIPAPI signature/testsupdated. Netherdriver floor2..5/roof1..5 beforebuilder
confirmed; nextpositionedcolumn/chunkcomposition. FreshGCC/Zig26/26 andnative
driveraudits pass. Fullgoalremainsactive/incomplete; seecriticalresumecorrection.

**2026-11-21 latest:** sampled Nether column wrapper and verified soul-sand
registry facts implemented. Thirty-six independent sample-pair composition
cases pass; fresh GCC/Zig26/26 andnativeaudit101anchors pass. Next traceactual
Nether floor/ceiling/order/sharedMT driver beforechunkintegration. Fullgoal
remainsactiveandincomplete; currentresumeentry records exactcontracts/evidence.

**2026-11-21 latest:** legacyNether four-octave sampler implemented andverified
against354 independentNumPy float-bit fixtures. FreshGCC/Zig26/26 andnativeaudit
93anchors/gradienttable pass. Next sampledNether column wrapper, soul-sandfacts
anddriverordering/chunkintegration. Fullgoalremainsactiveandincomplete.

**2026-11-21 latest:** legacyNether noise initializer implemented; six independent
NumPy state hashes andoldfixednoise fixtures pass. Fresh GCC/Zig26/26 andnative
audit72anchors pass. Next point304eeb0/helper304f860 sampler thenNether sampled
column/driverintegration. Fullgoal remainsactiveandincomplete; detailsinresume.

**2026-11-21 current:** explicit-input Nether surfacecolumn implemented.
Independent NumPy180 block/RNG fixtures and alias/rollback checks pass;
fresh GCC/Zig26/26, nativeaudit41anchors passes. Next legacy MT-Perlin noise,
soul-sand named facts and Nether driver ordering/integration. Fullgoal remains
incomplete/active; activehandoff has contracts, captures and addresses.

**2026-11-21 latest:** End named registry facts and full256-column End surface
dispatch implemented. Controlled block/layout/fullMT/alias/rollback checks pass;
fresh GCC/Zig26/26 pass, native End audit38anchors passes. Next Nether builder
setup3224a60/column3224cc0; active handoff records contracts and remaining full
scope. Full Bedrock support is still incomplete and the goal remains active.

**2026-11-21 current:** Enddirect/seeded surfacecolumn implemented fromnative
32259d0 withhandfixtures/fullMT/rollback checks; freshGCC/Zig26/26 pass.
Endstoneidentity traced; next materialfacts thenchunkdispatch. Fullgoal remains
incompleteandactive. Activehandoff hasexactaddresses/contracts/reproduction.

**2026-11-21 latest:** NONE floor-only chunkdispatch implemented and tested
with default/swamp/frozen inone controlled chunk. Fresh GCC/Zig26/26 pass;
nativeaudit132anchors passes. Persisted RandomSeed NBTLong tobase-map seed
setter traced (StorageVersion<9 signextension); loader virtual wiring and
overrides still open. Resume notes record remaining candidates and full scope.

**2026-11-21 seed research:** traced caller configuration holder+250 and its
supplied/loaded/settings fallback paths. Settings constructor writesfirst64-bit
field via seed setter; override map takes precedence and wrongtyped override
returnszero. Audit extended; loadedworld/ultimate settings provenance remains
open. No C changes or new full-parity claim; see latest resume evidence.

**2026-11-21 newest:** packed-ice named material facts/dense registry binding
supported; snow already supported. Material audit190checks and fresh GCC/Zig
26/26 pass. Frozen setupseed traced tolow32 of `seed` map accessor; caller
context/writers/overrides still need proof. See active resume for addresses.

**2026-11-21 latest:** mixed default/swamp/frozen chunk dispatch implemented
through additive API with explicit frozen inputs. Controlled256-column layout/
fullMT and late-error rollback checks pass; fresh GCC/Zig26/26 pass. Next
packed_ice/snow material facts and setup seed context, then remaining specialized
builders/provider/sharedMT/features/population/structures/fullgameparity. Full
goal remains active; detailed current contracts are in docs/bedrock-resume.md.

**2026-11-21 current:** sampled frozen-column wrapper implemented with native
scales and sea-level temperature position. Thirty-six independent scaled-noise
composition cases pass; fresh GCC/Zig suites pass. Next extend mixed chunk
dispatch with frozen inputs, preserving prior API and chunk atomicity. Resume
document records explicit parameters, test limits and other unresolved work.

**2026-11-21 newest:** seeded frozen-column composition implemented: outer
floor -> frozen prepass -> shared default tail. Forty additional independent
NumPy ordering/block/MT fixtures and rollback checks pass. Fresh GCC26/26 and
optimized Zig26/26 pass. Next sampled noise/temperature wrapper then mixed
frozen chunkdispatch. See active handoff for contracts and validation limits.

**2026-11-21 latest:** frozen explicit-input prepass implemented, including
shape math and exact conditional float/bounded draw order. Forty independent
NumPy block/RNG fixtures plus floor/bedrock/rollback cases pass; fresh GCC/Zig
each26/26 pass. Next compose outer-floor -> frozen prepass -> default tail,
then sampled temperature/noise and mixed chunkdispatch. Full goal incomplete.

**2026-11-21 later checkpoint:** frozen-ocean seeded noise state and raw
four/one-octave sampling APIs implemented; six NumPy state hashes and84 exact
float fixtures pass. Temperature sampling shares private initialization/kernel
code with all old fixtures passing. Fresh GCC26/26 and optimized Zig26/26 pass.
Frozen column/prepass/dispatch and setup seed provenance remain pending.
Packed-ice/snow identities traced; active resume document records addresses,
implementation contracts and next actions. Goal is active after user resumed.

**2026-11-21 checkpoint (supersedes older next-task notes):** mixed DEFAULT/
SWAMP chunk dispatch is implemented by `applyBedrockSurfaceChunkModel`, with
whole-chunk blocks/RNG/results atomicity, native X/Z iteration and distinct
block/metadata layouts. Controlled mixed-column and late-error rollback tests
pass; fresh GCC and optimized Zig builds both pass all 26 tests. Full Bedrock
support and independent game parity remain incomplete. Paused at user request;
all work is saved locally, uncommitted, including essential untracked files.

Next trace frozen-ocean setup32255c0/column3225220 (vtable522ce78). Setup uses
one incoming-seeded MT stream to construct four octaves then one octave; it
does not use fixed temperature noise seeds. Column evaluates temperature at
Y=seaLevel, unlike the default path. Initial shape math and two unconditional
bounded draws (4 then10) are identified, but scan/material/snow logic remains
untraced. Full addresses, scratch filenames, pending constants, implementation
contracts and validation caveats are saved in the active resume handoff.

**2026-11-20 waterlily registry facts:** verifiednative materialslot9 andadded
type/defaultstatefacts, allowing existingdensebinder inclusion. GCC/Zig26/26,
nativeaudit86anchors pass. Next mixeddefault/swamp chunkdispatch and rollback
fixtures; full objective remains incomplete. Seeactivehandoff.

**2026-11-20 sampled swamp:** fixednoise sampling now feeds seeded swamp column.
Proved upperstate minecraft:waterlily identity; nativeaudit82anchors passes.
Fresh GCC/Zig26/26. Next waterlily registryfacts/binding and chunkdispatch;
otherbuilders/provider/RNG/features/fullgameparity remain incomplete.

**2026-11-20 seeded swamp:** composed floor->swamp->default with atomic shared
MT handling. GCC/Zig26/26 pass, existing fixtures unchanged. Next upperstate
name provenance, fixed swamp sampling and chunkdispatch; full parity incomplete.

**2026-11-20 swamp pre-pass:** implemented exact decoded branch with explicit
noise/upper token and atomicity/boundary tests. Fresh GCC/Zig26/26 pass. Next
upper global name provenance and seeded composition (floor->pre-pass->default
draws/replacement). Full specializedbuilder/gameparity scope remains incomplete.

**2026-11-20 swamp research:** decoded fixedseed2345/oneoctave/XZ*.25 setup
and pre-pass beforedefault. Native scans untilmaterialkind0; water/.12 upper
placement branches mapped. Verify upperstate53d0520 identity, preserve driver
floor/pre-pass/defaultdraw order. Audit75anchors passes; active resume detailed.

**2026-11-20 asset mask lookup:** added84-biome schema contribution table,
lookup and hashed exporter --check. Controlledfixture verifiesDEFAULT selection.
Fresh GCC/Zig26/26 pass. Next specializedswamp/frozen builders and later registry
lifecycle/provider/RNG proof. Full objective remains incomplete; seeactivehandoff.

**2026-11-20 all surface asset hooks:** proved ordinary shared-data creation and
Mesa/Nether/End/capped initialization hooks. Asset contribution masks mapped;
next inventory all84 and audit later native additions before final lookup.
Builder audit62anchors passes. Full sites/table in active resume checkpoint.

**2026-11-20 asset-to-component hooks:** proved swamp/frozen asset schemas
install pre-parse flag creation hooks. Shared-data preparation326ed30/3268720
and remaining schema hooks are next. Full registration table in active resume;
native builder audit50anchors/6names/2asset slots passes. No C changes this step.

**2026-11-20 component builder resolution:** mapped all7 presence predicates,
implemented ordered scoring and exact direct Mesa version gate (no inputflag68
fallback). 1.18.30=>vtable522cd48. Fresh GCC/Zig26/26, audit38anchors/6names
pass. Next asset-to-ECS mapping and specialized builders; full scope incomplete.

**2026-11-20 builder inventory:** identified MesaSurfaceAttributes keyba1c1080
and owner321e0f0's six ordered registrations plus gated Mesa alternatives.
Active resume has full table. Next map remaining component predicates and prove
gate direction before automatic scoring. Native audit27anchors/name passes.

**2026-11-20 builder priority selector:** implementednativefirsthighestpositive
unsignedselectionandidentitytiediagnostics withresolvedinputs;GCC/Zig26/26,
newnativeaudit18anchorspass. Specializedscore2 requirescc1bb777 ANDba1c1080;
nextidentifysecondcomponentandcandidate registrationorder. Seeactivehandoff.

**2026-11-20 surface temperature context:** proved driver usesoriginY-minY
(normally0), not map/scan height, and signed16relativesea. Added context helper
and wired256-column controlledfixture; hashes unchanged. GCC/Zig26/26 each,
nativeaudit63anchors pass. Next actualprovider/builders metadata/specialized
builders and sharedMT proof. Full scope remains incomplete; see active resume.

**2026-11-20 named temperature integration:** added vanilla named metadata
resolver and sampler; two-ocean modifier setup modeled from decoded native
assignments. Fresh GCC/Zig26/26 and native audit53 anchors pass. Next connect
cold result to correctly based surface contexts; specialized builders, provider,
sharedMT and broader game parity remain incomplete. See active resume handoff.

**2026-11-20 base temperature lookup:** added84-biome vanilla asset lookup
getBedrockBiomeBaseTemperatureModel and generated exact-floatbits table.
Confirmed setter capture installation atfloatSchema+228; metadata audit51anchors
passes. Fresh GCC and optimized Zig26/26 each. Next resolve modifier lifecycle
and connect named metadata/temperature to surface contexts. Full scope remains.

**2026-11-20 concrete schema application:** located climate schema522a118
virtual30=1021b10 and float application10207a0 (JSON float ->callback+228).
Next prove temperature setter capture at+228 and missing-value semantics.
Metadata audit44 instruction anchors/3 names/5 slots passes. See active resume.

**2026-11-20 queued loader:** traced2fb5f40 ->2fb3190 ->2fb62d0 and separate
missing-field pass1024e20 (unset presence bits invoke virtual28 callbacks).
Next identify schema virtual30 traversal and default/override semantics.
Metadata audit passes37 anchors,3 names,2 slots; no C changes this step.

**2026-11-20 temperature setter:** located schema-installed virtual callback
2fbb530/vtable51d5310 ->thunk2fc94f0 ->2fa5650, which writes biome+30 at2fa56c8.
Extended metadata audit passes26 anchors,3 names and setter slot. Next trace
asset loader dispatch and precedence via candidate2fb09d0 ->2fb5f40 before
automatic lookup. Full active handoff in docs/bedrock-resume.md.

**2026-11-20 metadata audit:** new read-only audit passes17 decoded instruction
anchors and3 names. 325c3f0 is climate schema registration, not proven biome
field application; trace broader climate consumption before automatic lookup.
Active resume checkpoint retains candidate exclusions and remaining work.

**2026-11-20 native modifier wiring:** proved explicit NoiseBasedTemperatureAttributes
value0 installation for frozen_ocean/deep_frozen_ocean in321ea50. Climate
registry keyd773c25d and getter wrappers located; next trace325c3f0 callback
registration to actual biome+30 field application. See active resume handoff.

**2026-11-20 climate metadata research:** inventoried all 84 installed biome
temperature values with asset hashes and float bits; located native component
parser2fa6100 and caller325c780. Next prove application to biome+30 and frozen
modifier component wiring before automatic lookup. See active resume checkpoint.

**2026-11-20 integrated temperature:** added sampleBedrockBiomeTemperatureModel
to connect fixed simplex noises, native coordinate scaling/conditional sampling,
and temperature/cold arithmetic. 1500 independent integrated fixtures pass;
fresh GCC and optimized Zig suites each 26/26. Next resolve actual biome base
temperature/frozen-modifier metadata and feed surface contexts. Full scope and
remaining provider/builders/RNG/features/game-parity requirements unchanged.

**2026-11-20:** native float temperature simplex sampler implemented as
`sampleBedrockBiomeTemperatureNoiseModel`, with 1275 independent NumPy bit
fixtures across all three fixed noise groups. Fresh GCC 26/26 passed;
see docs/bedrock-resume.md for current optimized Zig status. Next connect
native coordinate scales and arithmetic, then resolve actual biome metadata.
Full Bedrock parity remains incomplete.

**Paused at user request, 2026-11-17:** the authoritative current handoff is
`docs/bedrock-resume.md`, under "Active handoff: paused during float simplex
research". It preserves partial RVA 30504a0 findings, the static disassembly
reproduction command, validation status, remaining scope, and safe resume steps.
No sampler implementation followed the fixed temperature noise state work;
latest prior GCC and optimized Zig test runs passed 26/26. Full support remains
incomplete. Preserve all uncommitted and untracked work.

**Latest seeded state, 2026-11-17:** biomeconstructor2fa0b90 fixesnoiseseeds
1234x1/3456x3/2345x1. Implemented5recordMTinitializer, independentNumPyfull
statehashmatches. FreshGCC/Zig26/26, surfaceaudit92anchors passes. Nextnative
30504a0 float simplexkernel thenbiometemperatureintegration; newestresumehas
drawordering andremainingfullscope. Goalactive/incomplete.

**Latest temperature model, 2026-11-17:** implementedfloat32modifier/altitude
temperature andcoldcomparison fromexplicitnoises/baseinputs.300independent
fixturespass, freshGCC/Zig26/26. Surfaceaudit78anchors plusconstants passes.
Biometemperature/noiseinitialization remainsnext; newestresumehasobjects/scales
andcoordinatebasiswarning. Fullgoal active/incomplete.

**Latest surface work, 2026-11-17:** lowerboundhelpermodelsproviderheight-8
withsigned16wrap/minYtranslation, absentresult0. Columnvalidationnowaccepts
nativeemptyscans; seededfloor/RNG behaviorverified. Terrainfixtureuseshelper,
hashesunchanged. FreshGCC/Zig26/26, surfaceaudit65anchorspasses. Providerquery/
cold/steep/specializedbuildersremainopen; newestresumehasdetails.

**Latest surface integration, 2026-11-17:** nativeheightmap iszero-initialized
signed16max(worldY+1) fornonair, notrelativeheight. Implementedbuilder and
connectedterrain->map->scancap->surface fixture; hashesunchanged. FreshGCC/Zig
26/26; surfaceaudit53anchorspasses. Nextlowerbound/cold/steepmetadata; newest
resumehasexactwrites andremainingfullsupportscope. Goalactive/incomplete.

**Newest heightmap producer path, 2026-11-17:** generatorvirtual198 receives
256entryuint16vector, installedchunk+cb0 beforesurfaces. Driverpassesitwith
chunk+64 origin(minY) tobuildercontext+38. Surfaceaudit41anchorspasses; next
trace3355d90/3353fc0 mapwrites, notassumehighestnonair. Newestresumehasexact
argument/ownershipchain. NoCchange; GCC/Zig26/26 baseline retained.

**Latest surface implementation, 2026-11-17:** getBedrockSurfaceScanStartModel
derivesstartfromexplicitheightmap/originwithnative16bitwrapping.1280oracle
cases pass; freshGCC/Zig26/26. SurfaceRNGaudit27anchorspasses, stilldoesnot
provefullpre-surfaceconsumption. Nexttracecontext+38 heightmapviewcreation;
newestresumeentryhasaddresses andcold/steep leads. Fullgoal incomplete.

**Latest implementation, 2026-11-17:** decodedsettingsresolver nowcombines
versionparsing, template/prid fallbacks, priorwildcardreuse andeffective-mode
heightchoice.12cases x4modes plusoverrides pass; terrainfixtureusesresolver.
FreshGCC/Zig26/26, static279anchors pass. NBT/preset/callbackdiscovery remains
explicit; newestresumeentrydetailslimits andremainingfullscope.

**Latest implementation, 2026-11-17:** parseBedrockBaseGameVersionModel now
modelsfreshwrapperparsing/status0/1/2, optionalcomponents,wildcard,suffixgrammar
andnumericconversion. Newfinding: wrapperSTRIPS prerelease/build; rawpredicate
retainsitsseparateexplicitmetadata semantics.760independentfixtures pass and
matchnative-regexacceptance. FreshGCC/Zig26/26; nativeaudit274anchors. Next
context/template/prid integration; firstresumeentryhasdetails. Fullgoalactive.

**Latest conversion evidence, 2026-11-17:** nativeparserrequireswholeinput
match, usesimportedMicrosoftatoi thentruncates16bits. CRTpositiveoverflow
saturatesINT_MAX perofficialdocs (linkedinresume). Partialstatus1 vsfull0,
invalid2; suffixesrequirethreecomponents. Audit267anchors plusdata pass.
Nextimplementfreshstringparser/independentfixtures asdetailedinnewestresume.

**Latest parser evidence, 2026-11-17:** nativebef790 specialcases '*' and
usesregex42bffa0 withoptionalminor/patch, notstrictthreecomponentonlyversions.
Success/failureflag68 writesverified; fullmatch/overflow/+70 semanticsstillopen.
Audit256anchors pluspointer/data pass. Newestresumeentryrecordsnextparserwork;
noCchange, GCC/Zig26/26 baseline retained. Fullsupport incomplete.

**Latest persisted-load link, 2026-11-17:** backend2ab2230->2aadfc0->
2aad7e0->2aad1e0: format1 usesolderbinaryreader2a4ba90; format>=2 decodes
compoundandcalls2a4d120 at2aad66a. Thuscompoundbranchreachesverifiedversion
loader/modecap. Audit245anchors pluspointer/data pass; newestresumehasargument
flow andremainingdefault/formatlimitations. NoCchange, fullsupport incomplete.

**Latest backend evidence, 2026-11-17:** 2a49990 clearsownedsourcefields;
earlierplain-copywording corrected. Contexthelper2a49f50 preservesversions/
flags. Backend2ab0dd0 installs5179568, slot10=2ab2230 ->parser2aadfc0.
Audit230anchors plusfivepointer/data passes. Nextinspect2aadfc0 parsingchain;
detailsinfirstresumeentry. NoCchange; fullgoal incomplete.

**Newest record evidence, 2026-11-17:** install2a50cc0 copyconstructssettings
via2a49990 andmovespointerintorecord+270 with2a52540. Persistedload initializes
stacksettings thenpassesitto backingvirtual10; concretedeserializertargetstill
unresolved. Audit218anchors pluspointer/data pass. Newestresumeentryhasnext
backend/copyconstructorwork; productionbaseline unchanged, goalincomplete.

**Latest concrete source, 2026-11-17:** constructorprovesparent+40 vtable
5007440; slot1b8 returnsfull+db8 store, factory2a50a10/vtable51764c8.
Getter80=2a51c00 looksup/loadskey thenreturnsrecord+270 settingspointer.
Audit204anchors plusfourpointerchecks/data passes. Nexttrace2a50cc0 and
2a52e50 recordinitialization. Exactchain innewestresume; fullsupport incomplete.

**Newest source chain, 2026-11-17:** selectedversionwriteback sourcecomes
throughparent+40 virtualslot1b8, thenreturnedinterfacevirtualslot80 keyedby
config+500. Slot8 previouslyreceivestemporarysettings; concreteimplementations
stillunresolved. Audit187anchors plusdata passes; newestresumehasexactchain
andnextparentvtablework. NoCchange, GCC/Zig26/26 baseline applies.

**Newest config evidence, 2026-11-17:** d18308 selectscontextversion and
d1832d writesit toconfigparent+2a8 (nestedinput+290), withwildcardfallback.
Sourceobject comesfromindirectcalld182a6; resolveitnext. Audit176anchors plus
data pass; productionGCC/Zig26/26 unchanged. Latestresumeentryhasexactpaths
andscanlimitations. Fullsupport incomplete.

**Latest implementation, 2026-11-17:** getBedrockModernHeightPredicateModel
now derives the height predicate from already-selected version components,
nativeflags and prereleasepresence. Terrain/finalvolume fixture uses1.18.30
metadata. Fresh GCC/Zig26/26 each pass. Context discovery/parsing staysexplicit;
see firstresumeentry forboundary tests andremainingfullsupport work.

**Latest callback boundary, 2026-11-17:** post-load2ab3e70 updates typed
176byte settingsrecords. Boolsetter2ab2990 mayinvokeinstalledcallback+a8,
so indirectversioneffects arestillunproven. Audit166anchors plusdata pass;
no productionC change. Exactaddresses/nextwork innewestresumeentry. Fullgoal
active/incomplete; GCC/Zig26/26 baseline retained.

**Latest ordering evidence, 2026-11-17:** loader parses versioncontext at
2a4e362 thenapplies modecap at2a4e36a. Followinghelper2a50850 checksprid
presence andtailcalls2ab3e70 onsettings+1a0; nested effectsstillopen. Audit
155anchors plusdata pass. Exactrange/nextwork innewestresumeentry; noCchange,
GCC/Zig26/26 baseline retained. Fullsupport incomplete.

**Newest checkpoint, 2026-11-17:** context+190 is serialized
isFromWorldTemplate. Setter2a50870 sets versioncandidateB to1.17.40 for
effective mode0, wildcard fornonzero modes. Caller2a4e36a ordering is next;
newestresumeentry records offsets andwarns settings/context+190 differ.
Audit145anchors plusdata pass. Productionbaseline unchanged; fullgoal active.

**Newest fallback evidence, 2026-11-17:** global53dc8c0 initializes1.13.0.
MissingbaseGameVersion withcontext+190 true choosesit whenparsed 'prid' is
nonzero, wildcardotherwise; +190false leavesA unchanged. Audit129anchors plus
data pass. Next trace+190/input+84 andcandidateB setters; newestresume has
addresses/evidence limits. Productionbaseline unchanged; goalincomplete.

**Latest serialization evidence, 2026-11-17:** baseGameVersion key43ac310 is
parsedinto context+a0 by2a5dea0. Absentkeybranch uses+190/+10 toselect
global53dc8c0 orwildcard; tracefirstglobal next. Settingsmove2a4a010 preserves
contextversions via2a4a420. Audit114anchors plusdata checks pass; newestresume
entry records parser/copyaddresses. Fullsupport remainsincomplete.

**Latest constructor evidence, 2026-11-17:** defaultversioncontext receives
empty A andwildcard B, while suppliedinput path2a48b70 usesinput+290 and
booleans+84/+85. Audit passes100anchors plusdata checks. Next traceinput
serialization/setters and2a4a010; exactcalleraddresses innewestresume entry.
Production baseline GCC/Zig26/26 unchanged; fullsupport remainsincomplete.

**Newest evidence, 2026-11-17:** fallbackversion4c5d060 is stored wildcard '*',
flags+68/+69/+70=(1,1,0), not ordinary0.0.0. Its wildcard branch selects modern
heights with the observed threshold state. Audit passes88anchors plus sentinel
data checks. Existing-world context selection/runtime writes still unresolved;
see newest resume entry. No production C change; full support incomplete.

**Latest evidence, 2026-11-17:** chunk-layout audit now81anchors. Version
context accessor selects between+a0/+118 using flags and equality/less-than.
bf0900 formats a string; earlier flag-updater wording is incorrect. Details,
constructor evidence and unresolved fallback initialization are in the first
resume entry. Production baseline unchanged (GCC/Zig26/26); full goal active.

**Newest checkpoint, 2026-11-14:** controlled terrain/surface output now reaches
the final 384-height volume with independent hash 48e5f28be18c0934. Fresh GCC
and Zig: 26/26 each. Static threshold initializer proves components (1,18,0)
for global53dc270; chunk-layout audit passes64anchors. Context/flag semantics
still prevent automatic modern-height selection. Details and next functions
are in the first docs/bedrock-resume.md entry. Full support incomplete.

**Latest checkpoint, 2026-11-14:** resumed and validated generated-volume
transfer. Tests cover initialized-volume preservation, slice boundaries,
aliasing and atomic errors. Fresh GCC and optimized Zig builds: 26/26 suites
each. See the first handoff in docs/bedrock-resume.md; the unbuilt status below
is historical. Full world-generation support remains incomplete.

**Paused at user request, 2026-11-14.** Read the first active handoff in
docs/bedrock-resume.md before continuing. A new
transferBedrockGeneratedVolumeModel implementation/header is saved but has
NOT been compiled or tested. The preceding GCC/Zig 26/26 results predate this
change. Next add transfer/preservation/atomicity tests, then build and test both
toolchains. Full remaining scope, evidence limits and reproduction instructions
are recorded in that handoff. Preserve all untracked files; nothing committed.

**Active checkpoint, 2026-11-14: explicit Overworld height selection.** Added
selectBedrockOverworldHeightsModel for nativeeffective modes, resolvedmodern
predicate, configuredbounds andsea5/63. Version/settings predicate lookup stays
explicit; no unconditionalmodern-default claim. Fresh GCC26/26 andoptimized
Zig26/26 pass. Chunklayoutaudit nowpasses53anchors. Exactmodebranch evidence
andnextversion/containerwork are infirstresumeentry. Fullgoalactive/incomplete.


**Active checkpoint, 2026-11-14: dimension bounds/sea-level correction.**
Overworldconstructor proves+c8/+ca heightpair and+cc SEA LEVEL(63,alternate5).
Heightchooser contains(-64,320),(0,256),(0,128) andconfiguredoverrides; ordinary
modernbranch selection stillneedsproof. Chunklayoutaudit nowpasses41anchors
plusOverworldnamebytes. Existingdensityslides alreadyuse+c8/+ca, so no broad
arithmeticchange made. Exactcorrection/nextbranchtrace in firstresumeentry.
PreviousfreshGCC/Zig26/26 baseline holds; fullgoal active/incomplete.


**Active checkpoint, 2026-11-14: chunk bounds/labels.** New read-only
bedrock_chunk_layout_audit.py passes27instruction anchors. Chunkconstructor
2b0ad20 sizes subchunkvector+118 using dimensionc8/ca, notc8/cc; initializes
96byterecords and assigns signed8bit labels fromtrunc(minY/16)+slot. Constructor
mode0/1 passesair asinitialfill; othermodes requirefurtheridentitytrace. Actual
vanillafieldvalues remainunproven. Exactevidence/nextdimensionconstructor work
are in firstresumeentry. No production changes; GCC/Zig26/26 baseline retained.
Fullgoal active/incomplete; no live sessions; changes saveduncommitted.


**Active checkpoint, 2026-11-14: composed packed storage validation.** The
independent controlledterrain fixture now verifies all20subchunks through
surface/count/palette/packedwords; all81920tokens decodeback correctly and
independentstoragehashc5e9f633faa2bc21 matches. Fresh GCC26/26 and optimized
Zig26/26 pass. No production changes thisturn. Candidate2b14b60 is biome
lookup, not anorigin setter; next trace chunk+118 container initialization.
Exact findings/limitations are in firstresumeentry. Full goal active/incomplete.


**Active checkpoint, 2026-11-14: generated subchunk count.** Added
countBedrockGeneratedSubchunksModel: highestnonair/16+1, including one slice
for an entirelyair buffer. Boundary/empty/sparse/atomic tests pass; fresh
GCC26/26 and optimized Zig26/26 pass. Transfer audit now passes61anchors.
The signedshortorigin add/sub cancels within supportedheight, but absolute
finaldimension/subchunkY is still unproven. Exactevidence and nextassembly/
originwork are in firstresumeentry. Fullgoal active/incomplete; no livesessions.


**Active checkpoint, 2026-11-14: packed subchunk indices.** Added
packBedrockSubchunkIndicesModel with native32bit non-crossing lanes and
12indexbits in16bitlanes. Explicit initialwords preserve unusedbits; NULL
requests canonicalzero padding without claiming nativeheapcontents. Independent
fullword fixtures cover allwidths; fresh GCC26/26 and optimized Zig26/26 pass.
New staticpacking audit passes9dispatch mappings and18instructionanchors.
Exactcontracts/evidence/nextdimension-transfer work are in firstresumeentry.
Full goal active/incomplete; no live sessions; all changes uncommitted.


**Active checkpoint, 2026-11-14: subchunk transfer/palette selection.** Added
buildBedrockSubchunkPaletteModel with first-seen palette/index order and native
widths0/1/2/3/4/5/6/8/16. Independent fixtures cover all cardinality boundaries
through4096states; fresh GCC26/26 and optimized Zig26/26 pass. Actualtransfer is
2b1d020 ->2b2c0f0; callback3245901 is namedfeaturedispatch, nottransfer.
Vertical/transfer audit now passes50anchors plusvtablepointer. Exacttraces and
next packedstorage/origin work are in firstresumeentry. Full goal incomplete.


**Active checkpoint, 2026-11-14: native vertical buffer audit.** New read-only
bedrock_vertical_range_audit.py passes26instruction anchors. Native3245390
allocates/clears16x320x16temporaryblocks toair; modernwriter retains41rowstride,
40verticalcells and8blocks/cell. Current320span is native evidence. Final
dimension transfer/origin values remainunproven; do not expand to49rows by
assumption. Exact anchors/nexttransfer investigation are in first resume entry.
No production changes; previous fresh GCC/Zig26/26 baseline holds. Goal active.


**Active checkpoint, 2026-11-14: terrain volume/registry/surface composition.**
Added bindBedrockTerrainStatesModel and sampleBedrockTerrainBlockVolumeModel.
Volumes now contain caller registry tokens in nativeX/Z/Y buffer order, with
atomic failures and explicit localYwindows inside the existing320block span.
Independent controlled-field fixtures verify193792tokens; a full volume then
runs through the plains/default surface chunk stage and verifies final blocks
and shared MT. Fresh GCC26/26 and optimized Zig26/26 pass. See first handoff in
bedrock-resume.md for contracts, reproduction and exactnextwork. Full vertical
coverage, automatic provider/builder metadata, pre-surface RNG, specialized
builders/population and game parity remain incomplete. Goal active.


**Active checkpoint, 2026-11-14: canonical state/registry binding.** Added
getBedrockSurfaceStateFactsModel and bindBedrockSurfaceRegistryModel. A dense
unordered symbolic registry now yields indexed facts, seven surface globals
and floor binding atomically; unsupported properties and duplicate state
identities are rejected. Integration tests bind a27state registry and plains
assets before column replacement. Fresh GCC26/26 and optimized Zig26/26 pass.
Static surface facts audit passes182instruction anchors. Exact state contracts,
native default-table evidence and next terrain/provider integration work are in
the first bedrock-resume.md entry. Full support remains active/incomplete.


**Active checkpoint, 2026-11-14: named surface facts.** Added
getBedrockSurfaceTypeFactsModel covering25vanilla named types, including all13
biome asset material names. Sandvariant is explicit; palette/state-property
binding remains separate. Integration tests bind saved plains assets and run
surface columns with actual material facts, including ice/snow distinctions.
Fresh GCC26/26 and optimized Zig26/26 pass. Read-only surface facts audit now
passes170instruction checks. Exact traces/contracts and next registry/provider
integration work are in the first bedrock-resume.md handoff. Full support is
active/incomplete; no live sessions; work saved uncommitted.


**Active checkpoint, 2026-11-14: terrain-to-surface facts.** Added
getBedrockTerrainSurfaceFactsModel for all13symbolic terrain states. Behavioral
surface tests cover water/lava height and flags, solid preservation and granite.
Fresh GCC26/26 and optimized Zig26/26 pass. Surface facts audit now passes99
instruction checks plus22material slots. Corrected sand_type provenance:
53ffe28 holds numeric property ID67, not a pointer; enum0=normal,1=red.
Exact traces and next work are saved in the first bedrock-resume.md handoff.
Remaining asset registry materials, provider MT, full chunk joining, specialized
builders, population and game parity are incomplete; goal remains active.


**Active checkpoint, 2026-11-14: default surface chunk stage.** Added
applyBedrockDefaultSurfaceChunkModel: 256 default columns, shared positioned MT,
X-outer/Z-inner traversal, native block indexing and Z*16+X metadata indexing,
atomic chunk outputs/RNG. Independent continuous-stream fixtures cover512columns
and final draws; fresh GCC26/26 and optimized Zig26/26 pass. New read-only
surface_facts audit passes25instruction anchors plus22initial material slots;
stone/netherrack kind3 flag0, sand/gravel kind15 flag0. Other materials and state
variants remain toclose. Exact new API contract, reproduction, constructor traces
and next work are in the first docs/bedrock-resume.md handoff entry. Earlier
MT consumption, automatic biome/provider context, other builders and full game
parity remain incomplete; no world-seed-to-surface completion claim.


**Active checkpoint, 2026-11-14:** resumed after pause. Registry audit now passes
136 decoded instruction checks and confirms surface globals sand/gravel/
sandstone/ice/red_sandstone plus special type handles bedrock/netherrack.
Exact name/constructor/global trace is saved in the first handoff entry in
`docs/bedrock-resume.md` (relative `bedrock-resume.md` from docs). Numeric runtime
palettes and automatic material facts are still unresolved. Next trace material
kinds/flags/variants and pre-surface provider MT consumption before chunk joining.
No production behavior changes this turn; previous GCC/Zig 26/26 baseline holds.


**Paused checkpoint, 2026-11-14:** user requested documentation and continuation
later. The authoritative handoff is [docs/bedrock-resume.md](docs/bedrock-resume.md),
first entry: native surface material audit. New read-only
`tests/bedrock_surface_material_audit.py` passes and proves schema field order,
component records 0/0x70/0xe0/0x150/0x1c0, packed state slots 0/8/0x10/0x18/0x20,
and depth component+0x230 -> pack+0x28. Runtime IDs remain unproven.
Latest production baseline: fresh GCC 26/26 and optimized Zig 26/26; no production
changes since. Next trace remaining surface registry handles through 0x2c79530,
then finish pre-surface MT audit and chunk integration. Exact addresses, commands,
scratch files, limitations and remaining work are saved in the handoff.
All work locally saved, uncommitted, with essential untracked files; no live
sessions. Full support is incomplete. Do not reset/clean or assume game parity.


**Surface material binding, 2026-11-14.** Added exact name/properties-to-state
binding from saved biome parameters into the five-material column pack.
Token0/duplicate/conflict/missing-state and atomic-error checks pass; fresh
GCC/Zig26/26. Registry discovery/native field-slot proof and full seeded
surface integration remain open. Latest resume entry records the boundary.

**Pre-surface RNG scoped audit, 2026-11-14.** New read-only audit passes
17instructionchecks:3355d90 forwards MT onlyto3353fc0's unusedarg6.
Providergetter3356b10->gen+c20; defaultwrappedvtable5241188 virtual8
is324f6c0. No direct MTdraws seen; nestedprovider/helpers stillunproven,
so no first-surface skipcount claim. Aquifer slot170 is3354b10 (corrected
wrongslot168candidate). Latestresumeentry recordsallpaths/negativeleads.

**Shared MT surface integration, 2026-11-14.** Added chunk-stage seed
initializer using wrapped chunkX*341872712+chunkZ*132899541 (no worldseed)
and positioned-MT column wrapper for floor/thickness/conditional sand draws.
256independent NumPycolumns verify blocks, metadata andnext4MTwords;
atomic errors pass. FreshGCC/Zig26/26. Earlier stagecallbacks consume shared
stream potentially: trace modernvirtual198/3355d90 beforeassuminginitial
chunkseedisfirstsurfaceentry. Details/exactscratchpaths innewestresumeentry.

**Vanilla surface assets integrated, 2026-11-14.** Added immutable parameter
lookup for70biomes from84pinnedinstalled definitions, material names/properties
and sea-floor depth; no default/specialized-builder inference. Reproducible
exporter and84sourcehashmanifest pass --check. FreshGCC/Zig26/26. Next
native registry/material correspondence andseededRNG/providerintegration.
Read newest resume entry for exact paths, commands and schema-trace cautions.

**Surface column model implemented, 2026-11-14.**
applyBedrockSurfaceColumnModel covers309c880 with explicit registry/material/
provider/RNG-draw inputs, ordered overrides, freezing, sand and above-gap
branches. Independent256column fixtures and exact draw counts pass, plus
aliasing/atomic errors and a native signed32-overflow case. Fresh GCC/Zig26/26.
Next vanilla materials/facts, seeded surface RNG/provider schedule and joined
surface placement, other builders/floor. See newest resume entry for limits.

**Surface loop branches transcribed,2026-11-14:** newestresumeentry maps
309c880 arguments,5materialslots+intdepth, inclusiveorderedadjustments,
air/reference tracking,stoneidentitygate,top/filler/deeplayerplacement,
waterfreezing,sandbounded4continuation,andoptionalabove-gapupdates.
No implementationyet; registryfacts/providerYsemantics remainexplicitnext
inputs. Materialpackprovenvia2fa6340. BaselineGCC/Zig26/26unchanged.

**Default surface block loop located,2026-11-14:** vtable522cea8
setup309ba70,column309bab0(leafthunk->309bd50),registration32529c0,
priority325ef10 (DataDrivenBiomeSurfacepresent=>1). Parameterscomponent
hashcc1bb777 via3051680. Actualreplacementloop309c880 called309c250;
thickness=trunc(noise*float1/3+randomFloat*.25+3). Nexttranscribethatloop
andmaterial/contextinputs,notfurthergenericECSsearch. Details/newTEMPfiles
innewestresumeentry. Researchonly; priorGCC/Zig26/26 baselineunchanged.

**Surface builder selection traced,2026-11-14:** ECS98c39699 is
SurfaceBuilderComponent. Attach309f110->30aa6d0 calls2fb5bc0 usingbiome
+26a0vector{pointer,priorityCallback}. Selectfirsthighestpositiveuint32score,
notallrules;setupvirtual8 at30aa813, columnvirtual10 at3245318. Nexttrace
JSONsurfacecomponent registrations (surface_parameters string43d4cd8,
reference321d8aa) toactualbuildervtable. Latestresumeentry recordsexact
callchain,negativeleads andscratchfiles. Researchonly;baselineGCC/Zig26/26.

**Seeded surface input grid,2026-11-14:** added4octave surface noise/grid
APIs andownedstate field. Native3244f90->virtual188(getter3355250/gen848)
->3050970->2c55b90 establishes16x16grid, X/Yoffsets,scale.125*f,
amplitude.55/f, no normalization.7680independentfloatbitsmatch6seeds/
5chunksinclworldborder; freshGCC/Zig26/26. Next surfacebiomecomponent
hash98c39699 via30a6c10, virtual+10 at3245318, actualblockrulesunresolved.
See newest resume entry forfullcallchain/scratchnames. Fullgoal incomplete.

**Owned seeded terrain pipeline,2026-11-14:** BedrockTerrainState plus
init/generateGrid/sampleBlock model APIs now join seeded lattices, adaptation,
aquifer/base/ore and symbolic block resolution. Explicit structure/blending
metadata still required; state must remain at final address.128independent
full-seeded samples match all fields, covering stone/deepslate/air/water/
flowingwater; no ore/lava hits in these cases (separate selector tests remain).
Fresh GCC/Zig26/26. Read newest resume entry for preconditions and next gaps.

**Named terrain states implemented,2026-11-14:** air trace and stone_type=1
granite mapping resolved; static registry audit91checks passes. Added
BedrockTerrainBlock/resolveBedrockTerrainBlockModel for13vanilla symbolic
states,19valid combinations and atomic-invalid checks. Fresh GCC/Zig26/26.
Next owned world-seeded context and seeded-grid-to-named-block integration.
Detailed nativeaddresses and remaining worldstate/surface/population gaps
are in newest resume entry. Full support remains incomplete, goalactive.

**Ore registry slots confirmed,2026-11-14:**75instruction static audit passes.
53d0dc0 copper_ore;53d0ea0 raw_copper_block;53d0ef8 deepslate_iron_ore;
53d0e38 raw_iron_block;53d0e98 tuff. Positive filler requires stone state
variant via18b9de0(property53ffd60,value1), not yet named. Air53cfdc8
comes fromhandle53fd8b8 at31dd0ab..31dd0ce; handle/name trace stillopen.
See current resume entry for scratch files and exact next investigation.

**Stone/fluid slots confirmed,2026-11-14:** read-only registry audit now
passes45instructionchecks and names:53cfdc0 stone;53d1070 water;
53d10f8 lava;53d1128 flowing_water;53d1120 flowing_lava. Enum comments
updated, runtime palette IDs still unproven. Resume notes record complete
handle/name/state addresses. Next air/ore identities and owned context.

**Base alternate identified, 2026-11-14:** global53cfe60 is the default
`minecraft:deepslate` state, constructor legacy ID633, registry handle53feca0.
New read-only tests/bedrock_block_registry_audit.py passes pinned-name and
15 decoded instruction checks along the name/constructor/handle/state/factory
path. Runtime palette ID remains unproven. See newest resume entry for all
addresses and next default/fluid-slot traces. No production code changed;
last fresh GCC/Zig26/26 baseline stands. Full worldgen support remains open.

**Seeded base-stone factory implemented, 2026-11-14.**
`initBedrockBaseStoneFactoryModel` derives positional words using the root
fork and named `minecraft:depth_based_layer` stream. Native33578d0 name
RVA43ded98, two draws3357bc2..3357c21, and alternate-block global53cfe60
at3357c6a establish the constructor sources. Six independent Python seed
vectors and atomic argument checks pass; fresh GCC and optimized Zig suites
both26/26. Next resolve registry identities and integrate an owned seeded
terrain context. See the current resume checkpoint for exact evidence.
The user resumed after the historical pause below; the full goal is active.

**Paused at the user's request, 2026-11-14.** Read
[the current resume checkpoint](docs/bedrock-resume.md) first. The latest
research found base-stone object initialization in `0x33578d0`: output `+aa0`
is vtable `0x522d298`, `+aa8` is `r12`, `+ab0` is `[rsp+48]`, and `+ab8`
is `r13`. After the generator's `+158` move these are object `+bf8`, RNG
words `+c00/+c08`, and alternate block `+c10`. Next trace the earlier source
assignments; seed derivation and registry identity remain unproven. No code
changes or tests followed the composed-selection checkpoint below. Its fresh
GCC and optimized Zig suites both passed 26/26. Preserve all uncommitted and
untracked work; full support is incomplete.

**Newest finalterraincomposition,2026-11-14:** sampleBedrockTerrainSelectionModel
joinsdensitycut,pieceadaptation,conditionalterrainseededaquifer,fluidboundary,
base/oreselection.192independentcasespass;fresh GCC/Zig26/26. Returnsabstract
slots;layout/blend/basefactory metadataexplicit. Nextbasefactory/registry
mapping,actualworldmetadata,thenremainingworldstages.Fullgoal incomplete.

**Newest piecemodepipeline,2026-11-14:** rawmodes0kernel/1radial(lower1,
upper5)/2bury/othernone tracedandimplemented fromorderedexplicitpieces.
300independentreal-kernelcasespass;fresh GCC/Zig26/26. Nextfinalseeded
pipelineintegration,actualmode/grounddelta/cacheordering provenance.
Fullsupportincomplete;checkpoint inresumeMD.

**Newest piecegeometry,2026-11-14:** native3095420 conversion implemented:
expandedbox,anchor,pivots,radius.256independentcasespass;fresh GCC/Zig26/26.
Kernelowner335b2e0+198 andrecordcollectionpath2c56280->2c56e50->2c563d0
located. Nextadaptationmode/radius-addition/burycollectors andfullintegration.
Fullsupportincomplete;resumeMDholdsdetails.

**ACTIVE kernel checkpoint,2026-11-14:** user resumed. Full13824float
initBedrockStructureKernelModel table now matches independent NumPy/system
UCRTpowf transcription bit-for-bit on GCC and optimized Zig;fresh26/26
suites pass. Nativepowf import confirmed api-ms-win-crt-math-l1-1-0.dll.
No arithmetic correction or tolerance required on testedWindows builds.
Next nativekernel callers/recordconstruction/collection and finalpipeline
integration. Fullsupport incomplete; details at top ofdocs/bedrock-resume.md.
Historical paused/unvalidated checkpoint below is superseded.

**PAUSED by user,2026-11-07:** latest handoff is at top of
docs/bedrock-resume.md. Added unvalidated `initBedrockStructureKernelModel`
from native2c55dd0 immediately before pause. No new constructor fixtures,
builds or tests yet. Last green GCC/Zig26/26 is from prior radial/adaptation
work. Next independently export/validate full13824float table, check native
CRTpowf behavior, fresh builds/tests, then recordcollection/integration.
All work saved/uncommitted; fullsupport incomplete. Stop until resumed.

**Newest radial/orderedadaptation,2026-11-07:** allthree explicitrecord
helpers and2c56d80grouporder/conditionalbury implemented.1000independent
radial/compositecasespass;fresh GCC/Zig26/26. Stillneedsnativekernel
construction/recordcollection,thenfinalpipelineintegration.Fullsupportincomplete.

**Newest structurehelpers,2026-11-07:** explicit3095380kernelbox and2c56030
buryfalloff implemented;1004independentcasespass,fresh GCC/Zig26/26.
Kernelstillcallerprovided. Next2c55cb0radialhelper,kernelconstructor,
recordcollection/composition andfinalpipelineintegration.Fullsupportincomplete.

**Newest finaldensity/fluid boundary,2026-11-07:** scalar3353fc0 adaptation+
conditionalaquiferpressure thenpositive/air/fluid/update selection implemented.
648independentcasespass;fresh GCC/Zig26/26. Still explicitstructuredelta/
registry slots,notfinalblocks. Nextseededpipelineintegration/structurehelpers
2c55cb0,3095380,2c56030/basefactory/blockmapping. Fullsupportincomplete.

**Newest terrainseededaquifer,2026-11-07:** sampleBedrockTerrainAquiferModel
derives3x13heightqueries fromseededpreliminaryprovider,thensites/status/
pressure;onlyblendmetadata remainsexplicit. Borderneighbor quartmargin
supported;54independentcasespass,fresh GCC/Zig26/26. Next3353fc0density/
structure/fluidintegration andbasefactory/blockregistry/finalselection.
Fullsupportstillincomplete;resumeMDholdscheckpoint.

**Newest seededpreliminaryheight,2026-11-07:** implementedseededcolumn/
explicitblend/nativeheightscan, skipsunusedjaggednoise.126independentcases
across6seeds/3blendmodes/worldborder pass;fresh GCC/Zig26/26. Next3x13site
heightquery integrationwithperquerymetadata andboundarydomainhandling,
thenfinalstructure/fluid/solid path. Fullsupportstillincomplete.

**Newest aquiferheight provider,2026-11-07:** tracedcache/delegate to3355270,
implementednativepreliminaryheightscan fromblendedoffset/factor.420independent
casespass;fresh GCC/Zig26/26. Nextseededcolumnparameter integration/3x13height
queries,thenfullyseededaquiferandfinaldensity/fluidselection. Notactualsurface;
details/resumechain innoise/resumeMD.Fullsupportremainsincomplete.

**Newest composedseededaquifer,2026-11-07:** sampleBedrockAquiferModel joins
factorysitegeometry,seededstatus andbarrierpressure with explicit3x13height
rows.180independentcasespass;fresh GCC/Zig26/26. Heightprovider remains
untraced:nextctor33add30 callers/object+8vtable+8. Thenstructure/fluiddensity
integration andfinalblocks;fullsupportstillincomplete.

**Newest seeded aquifer noise,2026-11-07:** implementedowned8Perlin4field
state/factory,native33504b0 initialization andfieldcoordinate samplers.
42independentfourfieldfixtures+factorywords pass;fresh GCC/Zig26/26.
Next compose sites/status/barrierpressure with explicitheights,traceactual
heightprovider,thenfinalfluid/solidselection. Fullsupport remainsincomplete.

**Newest explicitfluidstatus,2026-11-07:** implemented33ae820 decision logic
from13terrainheights andthreeexplicitnoisevalues;1200independentcasespass,
fresh GCC/Zig26/26. Next seeded4aquifernoises/factory,heightprovider,compose
sites/status/pressure andfinalfluidselection. Fullsupportincomplete; durable
formulasandnexttrace inresume/noiseMD.

**Newest aquifer geometry,2026-11-07:** addednearest-three sites from explicit
factorywords, native12cell traversal/draws andlater-first ties.512independent
casespass;fresh GCC/Zig26/26. Next33ae820actualfluidstatus (33ae700cachewrapper),
seededfactory/barriernoise, then aquifercomposition/finalblockselection.
Checkpointdetails inresume/noiseMD;fullsupport remainsincomplete.

**Newest aquifer pressure model, 2026-11-07:** implemented33adeb0 explicit
nearest-three pressure composition/33adcb0 shape with barrier input and
belowY-54lava bypass.1200independent cases pass;fresh GCC/Zig26/26.
Still missing seedednearestsites,fluidstatusprovider33ae700/barriernoise and
finalfluid/solidintegration. Detailed formulas/checkpoint innoise/resumeMD.

**Newest integrated density/ore model, 2026-11-07:** added
BedrockSolidDensityGrid and seeded builder/blocksampler: raw/noodle/ore
lattices, interpolation, directgap, ownedfactory oreselection. Two full
eightfield digests and384 density/slot pairs pass;fresh GCC/Zig26/26.
Prestructure/prefluid experimental results, NOT finalblocks. Next basefactory/
registryidentities, structureadaptation and fluids, then finalblockselection.
Fullsupport incomplete; checkpointdetails atdocs/bedrock-resume.md.

**Newest ore factory/lattice, 2026-11-07:** establishedrootprovenance and
addedownedfactorywords toBedrockOreNoise;sampleBedrockOreGridModel generates
three1025cell lattices with native rawdensity>=-150gate/default1. Three full
independent griddigests+factorywords pass;fresh GCC/Zig26/26. Next integrated
blockore sampling and registrymapping;recordbounds0..50/-60..-8proven.
Full worldgeneration remains incomplete; all changes uncommitted.

**Newest ore-vein selector, 2026-11-07:** implemented346cd90 with explicit
factory/recordbounds/interpolatedfields/directgap.48000 independent cases,
allseven slotresults including rarevariants, pass; fresh GCC/Zig26/26.
Decoded factoryname minecraft:ore. Next factoryprovenance, ore latticegate/
defaults/interpolation+gap/selector integration and solidregistrymapping.
Full block/world support remains incomplete; resume/noise notes hold details.

**Newest seeded ore-noise fields, 2026-11-07:** implementedBedrockOreNoise,
namedconstructor346d220 and samplers346dd70/de30/def0 plus gap: octaves
-8/-7/-7/-5, amplitudes[1], coordinate scales1.5/4/4/1.42 independent
four-field cases pass; fresh GCC/Zig26/26. Next implement ore selector,
native three-field lattice gate/defaults/interpolation and directblock gap,
factory/registry mappings. No block generation completion claim.

**Newest base-stone selector, 2026-11-07:** implemented native33afae0 with
explicit positional factory words;1925 independent cases pass, fresh GCC/Zig
26/26. Factory construction and registry identities not established yet.
Next ore-vein selector346cd90/auxiliary samplers, then integrated solid-block
selection. Native branch/constants saved in docs/bedrock-noise.md; full
Bedrock support remains incomplete.

**Newest seeded block-density integration, 2026-11-07:** added
BedrockBlockDensityGrid and builder/sampler APIs: rawdensity pipeline plus
four seeded noodle grids -> native interpolation -> squeeze/noodlecut.
Two full five-field grid digests and192 block samples from independent Python
composition pass; fresh GCC and optimized Zig26/26. Still before structure
adaptation and aquifer/fluid/solid block selection. Next trace those3353fc0
callees and remaining auxiliary fields. Resume details in docs/bedrock-resume.md.

**Newest interpolation implementation, 2026-11-07:** added
`interpolateBedrockDensityGridModel`, verified Z->X->Y nativefloat order,
horizontal .25/vertical .125 rates and grid strides205/41/1. Independent
Python digest covers all81920 chunkblock positions on an asymmetric grid;
fresh GCC and optimized Zig26/26 pass. Next compose seeded raw/noodle grids
and block density sampling; interpolation is a standalone field model and
does not yet generate blocks. Details at top of resume/noise notes.

**Latest documentation handoff, 2026-11-07:** see
[resume checkpoint](docs/bedrock-resume.md) and the newest interpolation entry
in [native noise evidence](docs/bedrock-noise.md). Since the last tested noodle
density implementation, work was read-only interpolation research; there is
no new interpolation code or test result. Last green baseline is GCC 26/26
and optimized Zig 26/26. Next resolve corner bases/axes in `3355d90` and the
four constants at RVA `440be30`, then implement and independently validate
raw-density/noodle interpolation. Axis assignments remain hypotheses until
the caller's index setup is traced. Files are saved, uncommitted, and include
essential untracked sources/fixtures. Full support is still incomplete.

**Newest ACTIVE postinterpolation noodle density, 2026-11-07:** native
3353fc0 squeeze/33afeb0 cut implemented,540 independent cases pass, fresh
GCC/Zig26/26. Next corner/axis interpolation mapping and integrate grids,
then structure adaptation2c56d80/fluid33adeb0/solid33afae0+346cd90 paths.
No live processes; full generated blocks/world parity still incomplete.

**Newest ACTIVE noodle auxiliary sampling, 2026-11-07:**33b0100 fields
identified and implemented,126independent cases pass, fresh GCC/Zig26/26.
All4fresh arrays default1; skip when density<-150. Next interpolation
3356550..33566dc then3353fc0 called335675c, noodle bounds work+8 and other
auxiliaryarrays. No processes. Full support remains incomplete.

**Newest ACTIVE integrated rawdensity, 2026-11-07:** one seeded state/API
now composes all rawdensity stages with explicit blend/cache metadata.
Three full independent1025-cell fixtures pass, fresh GCC/Zig26/26; no processes.
State owns interior pointers and must stay at initialized address. Next auxiliary
noise fields/consumers, interpolation/aquifers/blocks/surface/population and
remaining provider/far-jagged/game-parity gaps. Full support still incomplete.

**Newest ACTIVE density slides/cache, 2026-11-07:** top/bottom slides and
optional cached-density grid composition implemented;1435 scalar and3fullgrid
independent fixtures pass, fresh GCC/Zig26/26. No processes remain. Next one
seeded rawdensity pipeline with independent end-to-end fixtures, then auxiliary
noise/interpolation/aquifers/blocks/surface and outstanding parity requirements.

**Newest ACTIVE seeded cave composition, 2026-11-07:** full branch-specific
33aecf0 point and1025-cell grid models implemented;432independent points and
twofull patterned cave grids pass, fresh GCC/Zig26/26. No processes remain.
Next slides/cached-density then end-to-end rawdensity. Corrected dependency:
33b0100 writes auxiliary arrays and does not transform stored density; caller
3355c97 stores callee-preserved xmm6. Auxiliary fields still required for blocks.

**Newest ACTIVE seeded pillars, 2026-11-07:**33af0a0 implemented,42seeded
samples+57arithmetic cases pass, fresh GCC/Zig26/26. All primitive cave terms
now exist. Confirmed baseElevation=float(dimensionSignedShort)*.125 (no floor).
Next aggregate seeded cave state and branch-specific33aecf0 sampling, then
complete cave grids/slides/cached-density/final output. No live processes.

**Newest ACTIVE cave-body fields, 2026-11-07:** seeded entrance/layer/cheese
initialization and sampling now implemented;234 independent sample vectors
pass, fresh GCC/Zig26/26. Cheese preserves9slot weighting with2disabled slots
and8octave active span. Next pillars33af0a0/config audit, seeded cave branch/grid
composition then later density stages. No processes remain; details in handoff.

**Newest ACTIVE seeded spaghetti2D, 2026-11-07:** implemented33af6b0,
four named[1] fields(-7/-8/-11/-11), baseElevation parameter and native
elevation bypass.84 seeded+648 scalar fixtures pass, fresh GCC/Zig26/26.
Corrected earlier swapped helper labels:33aef80=entrance,33af6b0=2D; cave
branch arithmetic unchanged. Next entrance config/vector audit, cheese,
pillars, layer then full seeded cave-grid composition/later density stages.
No processes remain; details in current handoff/noise notes.

**Newest ACTIVE seeded spaghetti3D, 2026-11-07:** implemented33af3c0
with4 named single-octave fields(-7/-7/-11/-8), reciprocal coordinate
scaling, native rarity buckets and thickness/max/clamp.42 seeded+275scalar
independent cases pass, fresh GCC/Zig26/26. Roughness shares internal helpers
and remains green. Next spaghetti2D33aef80 and amplitude audit; then remaining
cave helpers, seeded cave grid and later stages. No processes remain.

**Newest ACTIVE seeded cave roughness, 2026-11-07:** named -5/-8 single
octave fields now implement33af280;42 independent sample vectors pass, fresh
GCC/Zig26/26. Resolved full cave constructor3351230, temporary+3c0 in factory,
move33581d0 to generator+1d0. All16 named field offsets mapped; next amplitude
vector audit then seeded spaghetti3D helper33af3c0 (188/1c0/1f8/230), remaining
caves/slides/output. No processes remain; details in noise notes/resume handoff.

**Newest ACTIVE cave composition, 2026-11-07:**33aecf0 branch math now
implemented from explicit helper outputs;180 independent threshold/arithmetic
vectors pass, fresh GCC/Zig26/26. Constructor confirms scale128 and cave
bundle pointer generator+1d0. Next named noise init in33578d0, roughness
33af280 (+268/+2a0), then spaghetti/entrance/pillar/cheese helpers and layer.
No live processes; full seeded caves are not implemented yet.

**Newest ACTIVE grid composition, 2026-11-07:** implemented8x8 seeded
column grid plus explicit four-path dispatcher blending and1025-cell
pre-cave density assembly. Independent fixtures compare three full column
grids and three full density volumes; mixed cached/legacy paths and atomic
late errors pass. Fresh GCC/Zig26/26; no processes remain. Next cave shaper
33aecf0 and noise initialization/helper dependencies, then slides/cached density/
final33b0100. Provider inference and modern far-coordinate guards remain open.

**Newest ACTIVE seeded column implementation, 2026-11-07:**
sampleBedrockTerrainColumnModel produces native unblended ten-field record
from seeded climate/offset/factor plus jagged state/graph.72 independent full
records over6seeds pass, including3 nonzero jagged cases; fresh GCC/Zig26/26.
Next8x8 column grid and33547b0 blend composition, then raw-grid combination,
cave/slides/output. Modern point-noise guard still limits far jagged sampling.
No live processes; resume details in docs/bedrock-resume.md.

**Newest ACTIVE jagged spline implementation, 2026-11-07:** decoded nested
default graph and addedcreateBedrockJaggednessSplineModel.2241 independent
Hermite vectors including adjacentfloat knot cases pass; fresh GCC/Zig26/26.
Next seeded climate+offset/factor/jagged column composition, dispatcher33547b0
blending, then density/cave stages. Modern point-Perlin world-border guards
still open for jagged. No live processes. Full support remains incomplete.

**Newest ACTIVE seeded jagged implementation, 2026-11-07:** separate owned
32-Perlin jagged state plus explicit-coefficient native contribution now pass
216 independent vectors; fresh GCC/Zig26/26. Jagged outer spline nodes decoded
at C=-.11/.03/.65 with values0/helper32178a0(.5,0)/helper32178a0(1,1).
Next decode32178a0 and3217d70 nested nodes, port spline then seeded columns.
Modern point-Perlin large-coordinate guard still limits jagged world-border
sampling; legacy-grid overflow behavior is not proof for modern sampler.
No processes remain; detailed handoff in docs/bedrock-resume.md.

**Newest ACTIVE column producer resolved, 2026-11-07:** concrete vtable
5241208+178 ->3354d20 builds8x8 quart columns at chunk*4-2, calls33ad300,
then33547b0 blending. Native field1c is noise-modulated jagged contribution,
not raw spline coefficient; blend dispatcher receives this contribution.
Next default jagged graph constructor3213280, then separate named jagged
noise(-16,16 amplitudes1), seeded column construction and density composition.
Detailed evidence in docs/bedrock-noise.md. Static research only; latest
runtime checks remain26/26 GCC/Zig. No processes remain.

**Newest ACTIVE overflow/column checkpoint, 2026-11-07:** finite legacy
grid coordinates now reproduce cvttss2si sentinel/floor behavior, including
world-border main scales. Independent grid cases128; density fixtures four
full triplets including world-border chunk(1875000,-1875000). GCC/Zig26/26.
Next column query3244ad0 invokes concrete generator virtual+178 then3470b60;
3355d90 receives the view from its caller. Resolve virtual target and trace
column+14/+18/+1c, then caves/slides/output. No live processes remain.

**Newest ACTIVE density-input implementation, 2026-11-07:** derives shared
origin `(chunkX*4,floor(dimensionShort/8),chunkZ*4)`, main scale float684.412,
selector scale `(8.55515,4.277575,8.55515)` and three 5x5x41 grids.
`combineBedrockTerrainDensityModel` reproduces pre-cave interpolation and
gradient using explicit column fields +14/+18/+1c. Independent fixtures cover
three full triplets and 378 scalar combinations; fresh GCC/Zig pass 26/26.
Next column producer `0x3355d90`/cache query `0x3244ad0`, caves and later
stages. Native cvttss2si overflow semantics remain open: current grid guards
reject some world-border coordinates after scale multiplication. No processes.

**Newest ACTIVE octave/seed implementation, 2026-11-07:** added native
octave-grid wrapper `sampleBedrockTerrainOctaveGridModel` and named full64
`initBedrockTerrainNoiseModel`, 16/16/8 records sharing one stream. Independent
Python validates six state hashes and 147 complete-output fixtures (including
three 5x5x41 grids). Fresh GCC/optimized Zig both pass 26/26; no processes.
Next trace `0x3355770` origins/scales, grid combination and gradient assembly,
then cave/slide/output dependencies. Public full world terrain remains incomplete.

**Newest ACTIVE grid-kernel implementation, 2026-11-07:** added
`addBedrockTerrainPerlinGridModel`, including native persistent vertical cache,
initial-Y substitution, quantization and distinct 2D arithmetic. Independent
Python oracle supplies 80 full-cell cases; C checks invalid/atomic/alias paths.
Fresh GCC and optimized Zig pass 26/26. Legacy float and modern int gradient
tables decode to identical numeric triples. Next: octave wrapper `0x30500d0`,
named terrain 16/16/8 initialization, then full density/cave dependencies.
No processes remain. Kernel is not yet integrated into seeded world terrain.

**Newest ACTIVE implementation checkpoint, 2026-11-07: terrain Perlin init.**
Decoded `0x304edf0`: direct 12-byte config copy into record +0x80c,
shrinking-bound shuffle including bound 1, finalized entries duplicated at
+256. Added `initBedrockTerrainPerlinModel` with native float offsets and
pointer-free explicit state. Independent eight-stream fixtures validate full
permutations, offsets, final RNG and all eight flag combinations. Fresh GCC
and optimized Zig both pass 26/26. Next decode 2D grid branch and implement
independent grid oracle/model. No live processes. See resume handoff.

**Newest saved constructor/gradient checkpoint, 2026-11-07:** constructor
`0x304ed20` consumes three virtual `nextFloat` draws (+0x28), multiplies by
256 and passes X/Y/Z offsets, RNG and copied config to **`0x304edf0`**.
Decode that initializer next; modern double-draw Perlin initialization is not
a substitute. Gradient helper `0x304f860` uses table **`0x427b560`** (compare
with modern `0x427b620`), Y+X+Z dot order and four X-interpolated outputs,
then caller blends Y and Z. No runtime changes since last 26/26 GCC/Zig
validation. Full resume instructions: [handoff](docs/bedrock-resume.md).

**Newest ACTIVE grid-sampler trace, 2026-11-07:** native `0x30500d0`
uses separate Perlin grid kernel `0x304f100`, octave stride 0x818 and an
initial skip index. Grid kernel has vertical quantization/cached interpolants
and a distinct 2D branch; existing point sampler is not a drop-in substitute.
Terrain triple constructor `0x304fb50` builds 16/16/8 octaves via
`0x304fe30` -> `0x304ed20`, configured bytes 1/1, Y float 0, final byte 1.
Detailed fields, branches and scratch files saved atop noise notes. Next
decode constructor `0x304ed20` and gradient helper `0x304f860`, implement
independent grid oracle including repeated-Y-cell cases before production
integration. No runtime changes/tests this continuation; latest 26/26
GCC/Zig and eight probe regressions remain current. No live processes.

**Newest ACTIVE density research checkpoint, 2026-11-07:** traced assembly
`0x3355770` into three grid calls `0x30500d0`, cave shaper `0x33aecf0`,
top slide `0x33556d0`, bottom slide, cached density `0x33549b0`, then output
stage `0x33b0100`. Cave shaper bypasses input below -150; otherwise several
native noise helpers/branches must be implemented. Public village fallback
scan is a separate path and does not validate full density generation.
Detailed callsites/gates in noise notes. Next trace octave-grid sampler
`0x30500d0` and cave helpers with seeded initialization, rather than treating
existing terrain parameter models as full density parity. No runtime changes
this continuation; last validation remains 26/26 GCC/Zig, eight probe tests.
No live processes. Full support remains unfinished, work uncommitted.

**Newest ACTIVE checkpoint, 2026-11-07: density blend discovered/implemented.**
Native +0xc40 context also blends vertical density via `0x33549b0`, called
from `0x3355770` at `0x3355c06`; parameter blending alone is insufficient.
Added `blendBedrockCachedDensityModel`, explicit valid-entry arithmetic,
with 140 independent NumPy bit fixtures in the existing blending exporter/
suite. Successful builds and **all 26 suites pass GCC/optimized Zig**.
No live processes remain. Native constructor initializes +0xc40 null, but
its later activation/setter is still untraced. Literal-offset candidates
examined so far did not prove the setter (some are stack slots). Next trace
`0x3355770` density assembly and context activation before changing public
height estimates. Full support remains unfinished; all work uncommitted.

**Newest ACTIVE implementation checkpoint, 2026-11-07: seeded patch composition.**
Added `applyBedrockLegacyTerrainPatchModel`: composes native outer offset
shift, quart/local coordinate mapping, seeded blending simplex normalization,
patch interpolation, short conversion and outer shift removal. NULL patch
uses absent legacy branch with add/sub float rounding; it does not silently
copy offset unchanged. Explicit noise/provider patch inputs; no production
world-state discovery or alternative +0xc40 blend context. Independent NumPy
composition exporter/header covers 144 cases across six seeds, negative/
world-edge coordinates, present/absent and alias/error behavior. Successful
builds; **all 26 suites pass on GCC and optimized Zig**. No live processes.
Next connect this composition to seeded climate/terrain parameter queries
and explicit patch contexts; establish how native +0xc40 branch is selected
before changing public fallback estimates. Full registry/storage mappings
remain unresolved. Work is uncommitted; full support remains unfinished.

**Newest ACTIVE implementation checkpoint, 2026-11-07: patch height conversion.**
Added `convertBedrockTerrainPatchModel` in `bedrock_noise.c/.h`: native
post-interpolation path of `0x308e140`, signed-short wraps/truncation,
piecewise offset scale, factor blend toward 600, jaggedness copy. Explicit
shifted parameter triplet, sampled height/weight and raw dimension +0xc8
short; no assumptions about that short's semantic name. New independent
NumPy exporter/header `tests/bedrock_patch_convert_export.py` /
`bedrock_patch_convert_fixtures.h`: 560 exact-bit fixtures plus alias/error
checks in blending suite. Successful builds; **all 26 suites pass on GCC and
optimized Zig**. No live processes remain; all work remains uncommitted.
Next compose seeded simplex, interpolation and conversion with correct
quart/world/local coordinate handling and outer +0.51875/-0.51875 shifts.
Keep absent/cache/new blending branches distinct. Provider world-state and
final registry mappings remain open; full support is not complete.

**Newest ACTIVE implementation checkpoint, 2026-11-07: terrain patch builder.**
Added `buildBedrockTerrainPatchModel` in `bedrock_noise.c/.h`, explicit 11x11
optional-height grid -> four distance/weighted-height corners plus presence.
Models `0x308dd60`/`0x308dae0`: radius squared <=36, neighbor order X then Z,
four sample corners per neighbor, native sqrt/float weight and sum order.
Independent NumPy exporter/header `tests/bedrock_patch_build_export.py` /
`bedrock_patch_build_fixtures.h` covers empty, center-only, distant-only,
sparse and dense grids. Distant-only present/zero-weight case is intentional.
Atomic errors tested in existing blending suite. Successful builds and
**all 26 suites pass on GCC and optimized Zig**. No live processes remain.
No production provider integration yet. Next implement/validate native
height-parameter conversion `0x308e140` using the now available patch builder,
interpolator and seeded blending simplex; keep registry/storage facts and
presence explicit until their final mappings are established. Full support
remains unfinished and all work remains uncommitted.

**Newest ACTIVE implementation checkpoint, 2026-11-07: stored height arithmetic.**
Added `getBedrockStoredHeightModel` in `bedrock_noise.c/.h`: accepts 256
decoded biome bytes and explicit registry property/presence arrays, skips
out-of-range/null entries, sums sequential binary32 and multiplies by 1/256.
No storage parsing, native ID table or production integration implied.
Meaningful cancellation-order, fixed-denominator, missing-entry and atomic
error checks are in `tests/bedrock_blending.c`. Successful GCC and optimized
Zig builds; **all 26 suites pass on both**. No live processes remain.
Legacy property trace still unresolved; vtable `0x51d5a30` inspected, nearby
virtuals and load candidate `0x2f9faa0` did not establish terrain field writes.
Next trace actual registry values/IDs and patch construction, preserving
the distinction between legacy fields and ECS height attributes. All changes
remain uncommitted; full Bedrock support remains unfinished.

**Newest ACTIVE consumer audit, 2026-11-07:** traced descriptor getter
`0x3277610` to storage constructor `0x32738d0`, storage vtable `0x522b660`,
and generic ECS creation/query helpers. This is storage infrastructure, not
the missing legacy biome-field application. Several candidate +0x58 stores
were decoded and rejected as unrelated; details are in noise notes. Next
trace storage consumers via type descriptor/storage vtable and also inspect
legacy biome property initialization independently. Do not assume a copy
from OverworldHeightAttributes to +0x58 exists merely because values resemble
legacy presets. No runtime edits/new tests; last 26-suite/eight-probe results
remain current. No live commands or handles remain.

**Newest ACTIVE component trace, 2026-11-07:** registration `0x325c850`
passes accessor `0x3268650` to schema builder `0x2face00`; accessor returns
an eight-byte ECS component via `0x326e870`, component hash `0xb36e0ad7`.
This is not a direct write of biome +0x58/+0x5c. Name metadata initializer
`0x3277690` and related thunks are recorded atop the noise notes. Next
follow the component's actual consumer/apply path (including generic ECS
views), rather than treating schema construction as field application.
No runtime changes/tests; latest 26/26 GCC/Zig and eight probe/parser tests.

**Newest ACTIVE checkpoint, 2026-11-07: 15 native height presets decoded.**
Decoded parser static map at `0x2fad3af..0x2fad830` (15 entries, stride 40,
string plus two floats). Full numeric table is now atop noise notes, and
asset probe reports the binary32 pair for named components. This is manual
native numeric evidence; application to biome fields and explicit/named
precedence remain unresolved. `0x2fad8a0` builds schema structures rather
than directly applying values. Next trace component registration
`0x321d530`/`0x325c850` into actual serializer/apply methods, then native
numeric ID maps. No runtime edits; preserve the existing uncommitted WIP.

**Newest ACTIVE checkpoint, 2026-11-07: biome height asset evidence.**
Found installed `data/definitions/biomes` and native `minecraft:overworld_height`
parser `0x2face00` (noise_type/noise_params). New read-only exporter
`tests/bedrock_biome_height_assets_probe.py` handles JSON comments/trailing
commas and reports decoded height fields plus source hashes. Installed set:
84 files, 72 height components, 15 named noise types, nine explicit numeric
pairs; aggregate SHA256 and exact pairs are saved in the noise notes.
Eight synthetic probe/parser regressions pass. Runtime code is unchanged;
last C validation remains 26/26 GCC/Zig. Next trace native parser's named
noise-type map and application to actual biome fields; then resolve numeric
registry IDs before producing the saved-height fallback table. No live handles.

**Newest ACTIVE registry trace, 2026-11-07:** fallback's registry vector is
the same `+0x3f0` used by registration `0x2fb0740`; it indexes by biome object
`+0x78`, assigned through name-based ID lookup `0x2fa2080` (two global name
maps, then counter fallback). Constructor `0x2fa0b90` sets `+0x58` to float
0.1 and `+0x5c` to float 0.2. These are constructor defaults only, not yet
the final per-biome values. Next trace subsequent writes, including packed
two-float/integer stores and data-component application; do not construct a
vanilla table by assuming every biome keeps 0.1 or uses project BiomeID.
Details and disassembly scratch paths are at the top of the noise notes.
No runtime edits/tests; latest validation remains 26/26 GCC/Zig and six
probe regressions. No live processes; work remains uncommitted.

**Newest ACTIVE research checkpoint, 2026-11-07: saved height fallback.**
Decoded `0x2a975a0` after missing 0x3e data: it reads 0x2d, consumes 512
bytes (256 shorts) and then up to 256 biome bytes, sums each valid registry
biome object's +0x58 float in byte order, and multiplies by 1/256. Missing
0x2d explicitly clears sample presence (correcting any assumption that the
earlier eligibility flag alone determines presence). It serializes a float
and writes the 0x3e key afterward. Reader slot +0x48 is `0x1c7bac0`, which
can copy fewer bytes than requested; malformed/truncated record behavior
must not be assumed to be a clean 256-byte biome array. Next establish the
default registry's numeric IDs/+0x58 property provenance, storage write
semantics, and patch accumulation order, then integrate the correct fresh
and stored-world paths. Details saved in `docs/bedrock-noise.md`.
No runtime edits/new tests; latest validation remains 26/26 GCC/Zig and
six probe regressions. No live processes. All work remains uncommitted.

**ACTIVE resume checkpoint, 2026-11-07: patch eligibility gates decoded.**
User resumed the goal; prior paused entries below are historical. Static
inspection shows `0x2a98990` is a tri-state cached existence wrapper around
`0x2a985a0`, which checks stored chunk keys with suffix 0x2c, then 0x76,
then 0x30. No such records means false, so `0x2a98100` returns false and
that neighbor supplies no terrain-patch sample. Existing records proceed
through 0x3d flag/0x2c version eligibility. Detailed raw return semantics
(including a possible return value 2) are saved atop `docs/bedrock-noise.md`.
This establishes the empty-storage absence path, not universal absence for
every chunk generated during a fresh world's lifetime. Next decode existing
record metadata and the 0x2a975a0 fallback height path; distinguish pristine
queries from previously generated/saved chunks before seeded integration.
No runtime changes/tests in this continuation; latest 26-suite GCC/Zig and
six probe regressions remain the validation checkpoint. No live processes.

**PAUSED handoff, 2026-11-07 (read first).** User explicitly paused the goal
and requested documentation. Full Bedrock 1.18.30 support is unfinished.
Latest continuation performed static read-only provider research only; no
runtime edits or tests after the seeded-simplex checkpoint below. All work
is saved but uncommitted, with important untracked implementation/exporter/
fixture files. Preserve the working tree and unrelated user files. No live
tool/build/test handles remain from this continuation; all commands returned.

**Exact resume point:** terrain-patch provider virtual `+0xd8` is now linked
to `0x2a97280` through vtable `0x5179820` (entry `0x51798f8`). It memoizes
44-byte patch results and calls builder `0x308dd60`. That builder queries
optional neighbor height samples through callback vtable `0x5179068`, slot
`+0x10` -> `0x2ac0820` -> `0x2a975a0`. Samples are gated by `0x2a98100`,
which checks stored chunk metadata. Next inspect `0x2a98990`, the full
`0x2a98100` metadata branches and `0x2a975a0` fallback-height branch before
deciding when fresh worlds have absent patches. Detailed callsites, storage
keys and patch accumulation findings are saved at the top of
`docs/bedrock-noise.md`. Do not assume provider state is seed-derived.

Latest validated implementation remains seeded blending simplex with six
state hashes/72 sample vectors; all 26 C suites passed GCC and optimized Zig,
and six probe regressions passed. Terrain patch/provider integration, native
height conversion, exact surface/structure terrain, broader structure/loot
population and full game parity remain open. The earlier checkpoint entries
below are chronological history; this paused handoff is authoritative.

**Newest implementation checkpoint, 2026-11-07: seeded blending simplex.**
Added pointer-free `BedrockBlendingNoise`, `initBedrockBlendingNoiseModel`
and `sampleBedrockBlendingNoiseModel` in `bedrock_noise.c/.h`. Implements
full64 named `minecraft:blending` derivation, eight sequential permutations,
three consumed float draws per octave, native float 2D simplex arithmetic,
<=0 truncation adjustment and native contribution/accumulation order.
The sample returns the raw native sum; patch caller must apply 1/255 then
0.15. No production caller/provider integration yet. New independent NumPy
exporter `tests/bedrock_blending_noise_export.py` and fixture header cover
six state hashes and 72 sample bit patterns, including world edges, negatives
and simplex boundaries. Invalid arguments preserve outputs. **All 26 suites
pass on GCC and optimized Zig after successful builds.** No live processes.
Next resolve terrain-patch provider presence and wire seeded perturbation/
height parameter conversion into the appropriate world height path. Preserve
all uncommitted and untracked work; full support remains incomplete.

**Newest research checkpoint, 2026-11-07: seeded perturbation identified.**
Generator `+0x820` is the eight-octave `minecraft:blending` named RNG stream:
factory `0x33578d0` initializes it at `0x33579be`, stores it at noise bundle
`+0x6c8`, and the constructor places that bundle at generator `+0x158`.
Traced octave initializer `0x3050390` and constructor `0x2c55210`: three
float draws per octave, then 256 shrinking-bound permutation swaps; eight
octaves normalize by 255. Full addresses, offset-order flags, record layout
and separate terrain/surface streams are saved atop `docs/bedrock-noise.md`.
Next verify RNG virtual float/bounded linkage, implement native float simplex
with this named seeded stream and independent fixtures, then integrate only
after resolving terrain-patch provider presence. This was static read-only
research, with no client execution or runtime changes. Latest validation:
26/26 C suites GCC/Zig and 6/6 probe regressions. No live processes remain.

**Newest research/tool checkpoint, 2026-11-07:** fixed overlapping-candidate
loss in `tests/bedrock_native_probe.py` call/LEA xref scanning. Six synthetic
tests pass, including new call/LEA overlap regressions. Negative searches
from the old scanner are not proof of absence; rerun them when relevant.
The fix reveals simplex gradient initializer `0x6fac30`, call `0x6fac9a` to
`0x2c5d460`, and all twelve float3 gradients plus exact skew/unskew/scale
constants; provenance is saved at the top of `docs/bedrock-noise.md`.
Next trace octave construction/permutation initialization and terrain-patch
provider data. Runtime source did not change in this checkpoint; latest full
C validation remains 26/26 on GCC/Zig. No live processes remain.

**Newest implementation checkpoint, 2026-11-07: terrain-patch interpolation.**
Added `sampleBedrockTerrainPatchModel` in `bedrock_noise.c/.h`, the explicit
four-corner helper from RVA `0x308e020`. Preserves float operation order,
height interpolation, clamped/smoothed weight, aliasing and atomic errors.
New independent `tests/bedrock_terrain_patch_export.py` produces 448 vectors
in `tests/bedrock_terrain_patch_fixtures.h`, checked by the existing blending
suite alongside its 264 blend vectors. **All 26 suites pass on GCC and
optimized Zig after successful builds.** No live processes remain.
Static inspection identifies perturbation `0x30504a0` as float multi-octave
2D simplex sampling, not the existing double sampler. Next establish its
initialization and the patch's provider construction/presence before seeded
height integration. This helper has explicit inputs and no seeded caller yet.
All changes, including important untracked files, remain uncommitted.

**Newest research continuation, 2026-11-07:** traced the cache source and
separate terrain-patch helper; details are at the top of the noise notes.
`0x3508f10` memoizes optional provider-backed contexts; `0x3509090` constructs
them from nearby provider data. Absent contexts copy source parameters.
`0x308e140` has a different optional four-corner patch path, using bilinear
helper `0x308e020` and perturbation `0x30504a0`; it blends factor toward 600,
unlike the implemented valid-record blend toward 1280. Next trace patch
construction/presence and the perturbation sampler. Do not treat either
provider's world state as seed-derived without evidence. No source behavior
changed in this research continuation; latest tests remain 26/26 GCC and Zig.

**Newest checkpoint, 2026-11-07: native terrain blending primitive.**
`blendBedrockTerrainParametersModel` in `bedrock_noise.c/.h` models the
valid-cache-entry arithmetic at native RVA `0x350a9e0`, including float
rounding, clamped weight, signed-short height conversion and `fmodf` phase.
It takes explicit offset/factor/jaggedness, cache weight and cache height.
It does not discover or populate world caches and has no production caller yet.
New `tests/bedrock_blending_export.py` independently transcribes the native
SSE arithmetic in NumPy float32; `tests/bedrock_blending_fixtures.h` contains
264 bit-exact vectors. `tests/bedrock_blending.c` also checks aliasing and
atomic invalid-input behavior. **All 26 suites pass on GCC and optimized Zig**
after successful builds. All work remains saved but uncommitted, including
important untracked files. No live build/test processes remain.

Resume at native height parameter function `0x33547b0`: trace cache context
builder `0x3508f10` and terrain helper `0x308e140`, then establish when the
world uses blending/cached/fallback paths before integrating the primitive.
Detailed addresses, arithmetic and regeneration command are in
[noise notes](docs/bedrock-noise.md). Reference surface/structure terrain
estimates, full height/cache integration and broader worldgen/population
parity remain unfinished. Passing model tests does not establish full support.

**LATEST GREEN viability checkpoint, 2026-11-07:** both previous failing suites
now pass with independently generated native-climate expectations. New untracked
`tests/bedrock_native_village_search_export.py` models NumPy placement/climate,
Python reference-geometry search/areas and independent tree traversal (no C
generator/client execution). New native linked fixture header covers 136 seeds
and eight village grids; native shipwreck viability header covers eight 81-region
grids with footprint/monument exclusion. Seed 22's independent linked budget is
40, and seed 1's shipwreck grid independently gives 18/hash5e5102be33f753bd.
Original historical headers preserved; assertions remain. **25/25 full suites
pass on GCC and optimized Zig** after successful builds. Commands/details in
latest `docs/bedrock-noise.md`. No live tool handles.
Next remaining reference surface/terrain estimates, native height caches/blending
and broader support gaps. Native classifier is integrated, but area/search rules
remain explicitly approximate. Full Bedrock support is not complete.

**LATEST WIP / failing legacy expectations, 2026-11-07:** general viability
point and approximate area biome checks now use native classification. The
reference linked-village search inherits that change; approximation flags remain.
GCC build succeeds, **23/25 suites pass**. `bedrock_viability` fails type 7 seed 1
(18 possible vs legacy 19); `bedrock_strongholds` fails linked fixture 22 seed 22
(legacy budget 33 now SEARCH_LIMIT). Added diagnostic; no assertions weakened.
No Zig validation for this newest change. Prior 25/25 checkpoint predates it.
Next independently model native-climate viability/linked-search fixture cases
with Python climate/tree plus independent placement/search logic; do not simply
resnapshot C output. Details/hashes/statuses in latest `docs/bedrock-noise.md`.
Only remaining reference `sampleBiomeNoise` call is the surface-height estimate.
No live tool handles. Full support remains unfinished; preserve all WIP files.

**Newest public integration checkpoint, 2026-11-07:** public Overworld point
and volume APIs now use native climate/default tree. Scale-1 forwards native
block coordinates (no Java Voronoi); non-block Y remains quart units; mapped
X/Z limited to +/-30M. Volumes are direct y/z/x sampling with no workspace.
Native village footprint uses actual block Y/depth. Added independent oracle
outputs for 36 volumes and 14 village cases; native headers are untracked.
Updated tests preserve historical reference fixtures and keep Nether/End checks.
**25/25 full suites pass on GCC and optimized Zig**, including stronghold tests.
Next remaining internal reference biome calls in general viability/area/search
and reference climate terrain estimates. See latest `docs/bedrock-noise.md` for
details and commands. Full support remains incomplete; preserve all WIP files.

**Newest selection/metadata audit, 2026-11-07:** added
`tests/bedrock_biome_selection_audit.py`. All **7578 biome tokens and remaining
metadata fields** agree with a second native-derived transcription using
constructor fields extracted from objdump. Initial/cave C/E checked here;
surface-slice C/E checked by the companion static call-argument audit. All
fields/choices now have independent audit implementations, but no captured
native execution/parity claim. Next public Overworld biome/volume and village
integration of `getBedrockNativeBiomeModel`, with appropriate test updates and
full suites. No production changes this turn; latest full suites 25/25 GCC/Zig.
Commands, evidence and limits are at the top of `docs/bedrock-noise.md`.

**Newest emission-range audit, 2026-11-07:** added read-only
`tests/bedrock_biome_emission_audit.py`. **3777 surface pairs / 7554 entries**
match independently extracted static native continentalness/erosion call
arguments across all thirteen slices. Includes cold-only tails and separate
negative/positive middle-helper predecessor values. Does not yet audit biome
selection branches or other fields; no full emission-parity claim. Commands,
addresses and limitations are saved at the top of `docs/bedrock-noise.md`.
Next independent biome-selection/remaining-field audit, then public integration.
No production changes; last full suites remain 25/25 GCC and optimized Zig.

**Newest seeded-model checkpoint, 2026-11-07:** added
`getBedrockNativeBiomeModel` (noise header / biome-table C module), combining
seeded native climate/offset/depth with immutable default tree. New **untracked**
`tables/bedrock_climate_tree_1_18_30.h` is generated by the oracle exporter's
`--tree-output` option. 84 independent seeded climate/tree fixtures now pass,
plus full-tree hash and 612 explicit lookups. **25/25 full suites pass on GCC
and optimized Zig** after successful builds. Public biome queries are unchanged.
Next independently audit native entry emissions/branches, then evaluate public
biome/village integration. Shared entry transcription remains a parity limit.
Commands/details/limits are at the top of `docs/bedrock-noise.md`. Preserve all
untracked generated tables, model files and fixtures. Full support is unfinished.

**Newest independent tree checkpoint, 2026-11-07:** added
`tests/bedrock_biome_tree_export.py` and `tests/bedrock_biome_tree_fixtures.h`.
Independent Python construction/traversal plus pinned MSVC sorting produce
8528 nodes and 612 classifier cases for the full 7578-entry input. C full-tree
hash and exact node/source/biome selection match under GCC and optimized Zig.
Affected table suite passes on both; no production code changed this turn.
Entry transcription is shared, so native emission parity is still unproven.
Next independently audit emissions, combine seeded native climate/classifier
as a C model, then switch public queries after validation. Detailed hashes,
commands and limits are at the top of `docs/bedrock-noise.md`.

**Newest C-model checkpoint, 2026-11-07:** added `bedrock_biome_table.c`,
`getBedrockClimateLeavesModel` in `bedrock_noise.h`, generated
`tables/bedrock_biomes_1_18_30.h`, exporter `tests/bedrock_biome_table_export.py`
and `tests/bedrock_biome_table.c`. The model exposes all 7578 ordered mapped
leaves and builds their complete climate tree with exact source coverage.
Generated table reproduces byte-for-byte. **25/25 full suites pass on GCC and
optimized Zig** after successful builds. Important new files are untracked.
Public biome generation still uses the reference path. Next independent
full-tree/classifier oracle with the pinned MSVC sort templates, independent
emission-branch audit and seeded climate/classifier checks before integration.
Detailed limits and validation are at the top of `docs/bedrock-noise.md`.

**Latest full mapping checkpoint, 2026-11-07:** **50/50 used biome slots named**.
All pinned name-byte, creation-call and slot-store checks pass. All 7578 entries
now include native default names and `public_biome_symbol`, with all 50 symbols
checked against `biomes.h`. This maps project symbols, not Bedrock numeric IDs.
Provenance is in parameter probe `additional_registry`; detailed caveats and
inline `mesa` string construction are recorded in `docs/bedrock-noise.md`.
Next independent emission/branch audit, full classifier validation, then native
production integration. Production biome queries still use the reference path.

**Latest registry checkpoint, 2026-11-07:** **28/50 used slots named**, 22 remain.
`additional_registry` in the parameter probe preserves creation/save/store RVAs;
both registry groups now check native strings, direct registration-call targets
and RIP-relative slot-store destinations. All 28 pinned-client checks passed.
Factory entries annotate known default names. Native ranges/order unchanged;
older full-JSON hashes predate these annotations. Remaining slot list and native
mountain distinctions are saved at the top of `docs/bedrock-noise.md`.
Next remaining 22 names, public ID mapping, independent emission/classifier
validation and production integration. Full support remains incomplete.

**Newest audit checkpoint, 2026-11-07:** added read-only static constructor
audit `tests/bedrock_biome_constructor_audit.py`. All **135 table cells** match
pinned-client MOV assignments after correcting five shattered cells from slot
0x53d1598 to 0x53d1510 (RCX overwritten at 0x346e281). The list is still 7578
entries but now **50 slots / 38 unresolved names**. Updated checksum and audit
command are saved at the top of `docs/bedrock-noise.md`; older 49-slot numbers
are superseded. Next independently audit emission/branch choices, finish
registry/ID mapping and full classifier validation before production integration.
No production generation change; full Bedrock support remains incomplete.

**Latest complete-list checkpoint, 2026-11-07:** parameter probe now has
`factory_entries(pe)`, assembling all **7,578 transcribed entries / 49 symbolic
biome slots** in native factory order. Last four middle slices from 0x346e8f0
have counts 714,714,664,664. Full count, valid intervals and final cave order
checks passed against the pinned-client transcription. SHA256 and exact limits
are recorded at the top of `docs/bedrock-noise.md`. This is not independent
native-output validation, and production queries remain unchanged.
Next: independently audit tables/emissions, resolve remaining 37 slot names
and output-ID mapping, validate full tree/classifier, then integrate. Older
"remaining surface passes" notes below are historical and superseded.

**Latest high-slice checkpoint, 2026-11-07:** parameter probe transcribes four
650-entry passes from helper 0x346f030 through
`peak_entries(..., high_slice=True)`. Structural checks passed for all four,
plus the existing peak path after sharing table/selection code. No production
change or independent parity claim. TEMP `cubiomes-native-biome-high.asm` and
`docs/bedrock-noise.md` preserve addresses and behavioral distinctions.
Next **four remaining surface passes** from 0x346e8f0, then assemble the complete
factory order, resolve remaining biome slots/IDs and independently validate
before public integration. Full Bedrock support remains incomplete.

**Newest low-slice checkpoint, 2026-11-07:** `low_entries` in the parameter
probe transcribes both 514-entry low passes from 0x346fb60. Count is four fixed
entries plus 25*20 loop entries plus ten cold-only tail entries. Pinned-client
structural checks passed (count, intervals, depth alternation and cold-tail
selection); these are not independent native outputs. Latest details are in
`docs/bedrock-noise.md`; TEMP disassembly `cubiomes-native-biome-low.asm`.
Next **eight remaining surface passes**, four calls each to 0x346e8f0 and
0x346f030, remaining registry/numeric mapping, independent full-list validation
and public integration. Production code unchanged; full support is unfinished.

**Newest peak checkpoint, 2026-11-07:** parameter probe now transcribes both
peak passes from helper 0x346f620, 550 entries each. Shared middle tables were
factored into `middle_tables`; peak plateau/optional/shattered selections retain
native object offsets and symbolic biome slots. Structural checks pass for both
passes and the existing 70-entry valley pass after refactoring. No independent
native-output parity claim yet. Next ten remaining surface passes (helpers
0x346e8f0,0x346f030,0x346fb60), then remaining registry mapping, independent
full-list validation and public integration. Addresses and details are recorded
in `docs/bedrock-noise.md`; TEMP disassembly is `cubiomes-native-biome-peaks.asm`.
No production changes; last full suites remain 24/24 GCC and optimized Zig.

**Latest cave checkpoint, 2026-11-07:** probe now also emits the two final
unconditional cave entries: dripstone_caves then lush_caves, both depth
[2000,8999]. Dripstone continentalness is [8000,10000]; lush humidity is
[6999,10000]. Native helper 0x34708a0 appends one entry per call. A later
deep_dark entry is conditional on an experimental registry slot and is excluded.
Exact addresses, registration evidence and limits are in `docs/bedrock-noise.md`.
Pinned-client string/order/depth checks passed. Next remaining work is twelve
surface passes plus registry/numeric mapping and independent validation before
public integration. Full support remains incomplete; the goal is active.

**Newest checkpoint, 2026-11-07:** parameter probe now resolves all ten vanilla
default names for the first 22 entries, preserving native registration/save/
slot-store evidence. Both hottest ocean bands select warm_ocean. Added static
transcription of the central valley helper 0x3470110: 70 ordered entries with
symbolic slots (ten fixed pairs plus 25 temperature/humidity pairs). Pinned-client
structural checks passed; these are not independent native tree observations.
See the latest section in `docs/bedrock-noise.md` for addresses and limits.
Next: remaining twelve weirdness passes, cave emissions, remaining registry
identities/numeric mapping, then independent validation and public integration.
No production generation code changed; last full GCC/Zig suites remain 24/24.

**Latest entry reconstruction, 2026-11-07:** the parameter probe now emits all
22 initial entries from helper 0x346e5c0 in native order, with seven intervals
and symbolic biome slot RVAs. Pinned-client checks confirm count and alternating
depth pairs. Continue with the thirteen weirdness passes and registry identities.
Corrected the prior registry note: slot 0x53d1550's default object is created
from `mushroom_island`, not extreme_hills. Stack [rsp+0x48] was overwritten at
0x321b2e7 before the slot fill at 0x321b630; follow latest stores when resolving
other slots. Function 0x2fb0740 creates/registers objects rather than looking
them up; 0x2fb2c50 allocates IDs. Detailed evidence is in `docs/bedrock-noise.md`.

**Newest evidence checkpoint, 2026-11-07:** added read-only
`tests/bedrock_biome_parameters_probe.py`, successfully run on the hash-pinned
installed client. It reports exact stored climate intervals and all 13 ordered
weirdness passes from factory 0x3356b20. Details, addresses, interval values and
registry pitfalls are saved near the top of `docs/bedrock-noise.md`. Preserve
native truncation artifacts such as -4499/-3499/-2224. Surface entry append
stride is 0xe0; helper 0x3470540 appends depth 0 then 10000. Next reconstruct
the per-pass entry emissions and actual runtime registry mapping. A null-slot
fallback in 0x321a8d0 is not evidence of a slot's normal biome identity;
0x3223070 clears slots rather than initializing them. No production algorithm
changed since the passing full 24-suite GCC/Zig checkpoint below.

**Latest active checkpoint, 2026-11-07:** resumed the builder work below.
Added independent full-tree FNV-1a checksums for 6,561, 6,562 and 8,192 leaves.
Serialization explicitly includes all fourteen range endpoints as little-endian
64-bit words, firstChild/childCount as 32-bit words, isLeaf as one byte and source
as a 32-bit word, excluding C padding. Inputs repeat the same 125-leaf synthetic
period as the smaller fixtures. The exporter uses checksum-verified Microsoft
templates, not repository C code. Insufficient-capacity tests now check the
entire output arrays. All **24 CTest suites pass under GCC and optimized Zig**;
both builds succeeded. This supersedes pending validation in the historical
paused checkpoint below. No game code was executed or world modified.

**Next:** reconstruct the actual native ordered biome entries and biome-token
registry mapping, starting with factory 0x3356b20 and constructor 0x346dfb0
(helper addresses in `docs/bedrock-noise.md`), then validate and integrate native
classification into public biome/village queries. Public biome queries still
use the reference path; generic tree tests do not prove actual biome parity.
Height caches/blending and broader support gaps remain. Work is uncommitted
with important untracked files; preserve them.

**PAUSED handoff — native nine-way builder WIP, 2026-11-07:** user paused the
goal and requested documentation. `buildBedrockClimateTreeModel` is now saved
in new **untracked** `bedrock_climate_tree.c`, declared in `bedrock_noise.h`
and registered in CMake. It constructs a tree from explicit ordered leaves,
using the verified native sorter, seven-axis candidate scores, snapshots of
winning buckets, absolute-midpoint bucket ordering and recursive construction.
It flattens the result with contiguous siblings and returns each leaf's source
index; it still does not supply the actual game's biome entries or registry.

New **untracked** files: `tests/bedrock_climate_tree_build.c`,
`tests/bedrock_climate_tree_build_export.py`,
`tests/bedrock_climate_tree_build_fixtures.h`. The independent Python builder
uses a persistent C++ oracle made from the pinned Microsoft STL templates,
not repository C sorting/building code or executed client code. Its 16 full
tree fixtures cover leaf counts 1,2,9,10,32,33,81,82,129,243,729,730 and four
reversed inputs. Every output range, child slice, leaf flag and source index
matches the GCC implementation. Count-only, insufficient-capacity and invalid
input behavior are also exercised.

**Validation boundary:** GCC configure/build and the new
`bedrock_climate_tree_build` CTest passed. The prior full 23-suite GCC/Zig
checkpoint below predates this new builder. CMake now registers 24 suites;
**a full 24-suite run and optimized Zig validation have NOT been done yet**.
No live build/test handle was left by this continuation. The initial attempt
to build the new target failed because Make needed reconfiguration; running
`cmake -S . -B build` resolved that, and the actual new test then passed.

**Immediate next work after resume:** larger synthetic trees near 6,561 leaves
and at 8,192 leaves were announced but **NOT implemented or run** before pause.
Add independent large-tree checks (full small-tree fixtures plus checksums for
large trees can keep fixture size reasonable), especially at 6,561/6,562 where
float log/pow bucket sizing matters. Review allocation/error atomicity and
capacity handling, run the affected suite under optimized Zig, then full 24
suites under both compilers. Current code returns UNSUPPORTED if native float
bucket sizing fails to reduce the list; do not silently replace that math.
After the builder is verified, reconstruct the actual native biome entries
and registry mapping, then integrate native climate/classification into public
biome/village queries. Height cache/blending and broader support gaps remain.

Reproduce fixtures with:
`python -B tests/bedrock_climate_tree_build_export.py --algorithm
<path-to-MSVC-STL-17.1-algorithm-header>` (one command line). The pinned local
header is currently `$env:TEMP/cubiomes-msvc-algorithm-17.1.h`; its source URL,
raw and LF-normalized checksums and native disassembly addresses are in
`docs/bedrock-noise.md`. Existing installed client inspection remains static
and read-only. Do not launch the game or modify worlds as part of resuming.
Preserve all WIP/untracked files and unrelated user files; do not reset/clean.

**Latest portable native ordering implementation, 2026-11-07:** added
`bedrock_climate_sort.c` / `sortBedrockClimateTreeIndicesModel`, including
native midpoint/center arithmetic, cyclic keys, partition rotations, insertion
and heap fallback tie behavior. It reorders explicit indices and validates all
referenced ranges before mutation. The versioned Microsoft STL templates,
compiled as an independent C++ oracle with Python-computed native keys, produce
630 normal and 630 heap permutations. Public linked-library ordering and
forced private fallback both pass. All 23 CTest suites pass GCC and optimized
Zig; exact fixture regeneration and diff checks pass. Microsoft attribution
and full license are in the C source and `LICENSES/Microsoft-STL.txt`.
Repro instructions/checksums are in `docs/bedrock-noise.md`. Next: implement
the nine-way tree builder using this order, then native entry construction and
biome registry mapping before public biome integration. Full support remains
incomplete; explicit ordering/tree APIs do not replace that remaining work.

**Latest native tree-order audit, 2026-11-07:** resolved cyclic seven-axis
lexicographic comparators. Candidate-axis sorts use signed interval midpoints;
selected bucket reordering uses absolute midpoints. Small-list center-key and
axis insertion passes retain equal keys, but full native sorting is unstable
introsort with insertion cutoff 32, median-of-three/ninther partitioning and
heap fallback. Native addresses, getter arithmetic and the versioned Microsoft
STL primary-source cross-check are saved under "Comparator and sorting audit"
in `docs/bedrock-noise.md`. No library behavior changed in this audit. Next:
transcribe exact partition/heap tie paths and build ordering/tree construction;
actual entry construction and registry mapping remain required before public
biome integration. Existing explicit-tree lookup remains only a component.

**Latest native classifier continuation, 2026-11-07:** added explicit-tree
`findBedrockClimateTreeLeafModel`, seven-axis interval distance with native
64-bit wrapping/signed comparison, strict ties, cached leaves and atomic
errors. 590 independent synthetic graph query/cache fixtures pass GCC and
optimized Zig; this does not supply native biome entries or map IDs. Located
the actual default tree factory `0x3356b20` and biome-builder helper chain.
Native recursive construction is nine-way, tries all seven sort axes, scores
bucket interval widths and retains first equal-cost axis. Bucket-size formula,
exact functions and pending comparator/sort/registry mapping are recorded in
`docs/bedrock-noise.md`. Next: complete actual tree/entry construction and
mapping, then connect native climate/classification to public biome queries.
Height caches/blending remain separate open work.

**Latest native point-climate continuation, 2026-11-07:** added
`sampleBedrockClimatePointModel`, native `0x33ad410` inputs T,H,C,E,depth,W:
floor block X/Z to quarts, float warp and seeded sampling, signed-short block
Y wrapping (without quart-Y quantization), native offset/depth and float*10000
truncation. 84 independent six-coordinate fixtures cover six seeds, negative
boundaries, non-quart Y, short wrapping and world edges. The affected noise
suite passes GCC and optimized Zig; full public biome behavior is unchanged.
Native biome wrappers/classifier are now located: `0x324b4f0` / `0x324fda0`
call `0x3212f70`, seven-axis distance `0x3211da0`, recursion `0x3212ee0`.
The native tree/order/biome pointer mapping remain the next dependency; details
and repro files are in `docs/bedrock-noise.md`. Height caches/blending remain.

**Latest seeded native climate implementation, 2026-11-07:** added
`BedrockClimateNoise` and `initBedrockClimateNoiseModel`: six default fields,
46 active Perlins, full seed mixing, MD5 named streams with zero fallbacks and
native float weights/normalization. `applyBedrockSeed` initializes a separate
terrain-climate object; the village-height estimate now uses it. General biome
queries still use the reference path pending native sampling/classification
audit. Six independent Python/hashlib/NumPy seed vectors cover 36 fields and
all 276 Perlin states, plus 144 raw-bit seeded samples. All 22 CTest suites
pass under GCC and optimized Zig; 24 height/four cold-search snapshots remain
unchanged. Details/reproduction are in `docs/bedrock-noise.md`. Full game/world
parity, general biome float sampling, height caches and blending remain open.

**Latest native climate audit, 2026-11-07:** resolved the TLS hash provider to
MD5 through initializer/vtables and the compression routine. Traced the modern
generator's full 64-bit seed argument to the inline `seed` property key;
adjacent 32-bit legacy paths are separate. All six default amplitude tables
match the reference, but the native octave weights and normalization use
different float operation boundaries. Temperature/ridge/offset normalization
is the float below 1.25, continentalness the float below 1.5. The complete
address trace and formulas are saved in `docs/bedrock-noise.md`. No production
behavior changed in this audit. Next: implement native climate initialization,
including named-stream zero fallbacks and independent vectors, then connect
the height estimate; general biome float sampling remains a separate audit.

**Latest noise-construction continuation, 2026-11-07:** added
`initBedrockPerlinFloatModel`, native-derived construction from explicit
xoroshiro state: three double draws rounded to float offsets and all 256
bounded permutation draws. Eight independent Python vectors check every
permutation byte, offsets and final stream; invalid inputs preserve state.
The affected noise suite passes GCC and optimized Zig. The climate constructor,
named stream factory, octave constructor and modern root seed mixing are now
located; the exact trace and remaining dependencies are saved in
`docs/bedrock-noise.md`. No world-seed climate API was changed yet. Next:
resolve the digest provider and seed argument, audit amplitude/normalization
tables, then implement and validate native climate initialization.

**Latest default offset implementation, 2026-11-07:** finished the native
flat/land audit and added `createBedrockTerrainOffsetSplineModel`, preserving
native float constants, simplified endpoints, calculated knots and operation
boundaries. The generator owns a separate 41-node/151-leaf graph; the village
height estimate now uses it. Java/shared offset construction is unchanged.
2,688 independent native-transcribed NumPy graph cases pass, alongside 1,485
factor and 144 evaluator cases. All 22 suites passed GCC and optimized Zig;
the 24 height/four cold-search snapshots remain unchanged. Native climate
initialization, height cache and blending remain open. These fixtures add no
game observations. Next accuracy dependency: native noise seed initialization.
Exact offset-fixture regeneration and `git diff --check` pass. After the final
pointer guard/storage-count assertion, the three affected suites passed again
under both compilers; no further production edits followed that verification.

**Latest offset audit, 2026-11-07:** the native outer graph matches, but
ridge/land construction has confirmed float constant and operation-order
differences from `biomenoise.c`. The f=.1 calculated knot differs by two float
bit-pattern steps. Exact functions, loads and formulas are recorded under
"Offset constructor mismatch found" in `docs/bedrock-strongholds.md`.
Next: finish native flat/land constructor audit, implement a separate Bedrock
offset builder and independent fixtures, then connect the height estimate.
Do not change the Java builder or claim the current offset graph is exact.

**Latest native factor-graph continuation, 2026-11-06:** audited the nested
factor builder `0x3214b30..0x32160fe` and resolved all four coordinate getters
from their native descriptor initializers. Both erosion branches match the
shared builder. `tests/bedrock_factor_export.py` independently transcribes the
native graph into 1,485 raw-bit fixtures, checked by `bedrock_float_spline`.
See the detailed address/branch table in `docs/bedrock-strongholds.md`.
This adds graph-construction evidence, not game observations or seeded-noise
parity. The offset graph, native noise initialization and cache/blending remain
open. Production code is unchanged in this continuation.
The affected spline suite passes with GCC and optimized Zig/Clang; exact
factor-fixture regeneration and `git diff --check` pass.

**Latest native spline-evaluator continuation, 2026-11-06:** added
`sampleBedrockSplineFloatModel` in the noise module. Native `0x3262aa0` uses
upper_bound at knots and float32 Hermite operation boundaries; these differ
from the shared evaluator's left-segment choice and promoted interpolation.
The experimental world-height estimate now uses native evaluation for offset
and factor. 144 independent NumPy raw-bit cases cover nested synthetic graphs,
all axes, exact/adjacent knots, extrapolation and cancellation; malformed/cyclic
graphs and non-finite inputs fail atomically. The 24 height/four cold-search
snapshots still pass. Native graph construction, seed initialization and cache/
blending parity remain open; tests do not establish game/world parity.
Full builds and all 22 CTest suites pass with GCC and optimized Zig/Clang;
exact NumPy spline-fixture regeneration and `git diff --check` pass. The
native evaluator disassembly is saved read-only at
`$env:TEMP/cubiomes-native-spline-eval.asm` for reproducible continuation.

**Latest native float-noise continuation, 2026-11-06:** added
`bedrock_noise.h/.c`, reproducing float32 Perlin/octave/double-Perlin sampling
from explicit initialized noise state. Native gradient dot order is Y+X+Z;
interpolation is X,Y,Z (register reuse can mislead this reading). Fade,
frequency products, accumulations and double-stream scale preserve individual
native float operations. The experimental world village-height estimate now
uses this path for warps and C/E/W samples. General biome and Nether APIs are
unchanged. 56 independent NumPy raw-bit vectors cover synthetic noise state,
negative/boundary/large coordinates, octave composition and atomic errors.
The existing 24 world-height/four cold-search snapshots pass unchanged.
Native seed initialization, nested spline parity, height cache/blending and
full world parity remain unproven. See the stronghold notes for native RVAs
and reproduction commands; these vectors are not native game observations.
Full builds and all 21 CTest tests pass with MinGW GCC and optimized Zig/Clang.
The NumPy noise fixture regenerates exactly and `git diff --check` passes.
Native float Perlin sampling/corners are cached read-only in
`$env:TEMP/cubiomes-native-float-perlin.asm` and
`$env:TEMP/cubiomes-native-float-perlin-corners.asm`. No game code was executed.

**Latest world-seeded cold-estimate continuation, 2026-11-06:** added
`estimateBedrockVillageHeight` and
`initializeBedrockStrongholdEligibilityEstimate`. These connect shifted backend
climate sampling, offset/factor splines, native units and scan, village 3D
biome volume and native cold search without caller acceptance decisions,
terrain pairs or RNG checkpoints. They are explicitly estimates: native float
noise/nested-spline parity, height caches and blending are still unverified.
The shared factor graph builder in `terrainnoise.c` is now exposed as
`createTerrainFactorSpline`; Bedrock owns a separate initialized graph in its
generator. No Java seeding or height routine is used. Native outer factor knots
and child parameters match the existing builder; nested helper `0x3214b30`
still needs a full independent audit. 24 world-height and four full cold-search
regression cases cover low/high seed-bit behavior and complete model RNG exits.
Seed 1 estimates (-158,85),(-228,-158),(46,-501); only the first already has
independent game evidence. No new game observation or full parity claim.
Full builds and all 20 CTest tests pass under MinGW GCC and Zig/Clang after
the generator/state integration; `git diff --check` passes. The shared graph
builder's existing math is unchanged; its factory is now reusable across the
edition-specific callers. Complete native noise/spline parity remains the
next accuracy dependency, not a test-suite completion claim.

**Latest fallback-height continuation, 2026-11-06:** added
`getBedrockVillageHeightFromTerrainModel`, the native forty-cell density/slide
scan from explicit final terrain offset/factor. This includes SSE-equivalent
float operation boundaries, strict >50 selection, signed-short wrapping and
the successful optional sentinel 32767 when no cell passes. Village-volume
sampling now handles that sentinel's native Y+/-2 wrap and empty interval.
Native constructor `0x3213130` proves offset bias -0.50375 and factor scale
128; unscaled Java spline factors and Java preliminary-surface scans cannot
be substituted. 120 independent NumPy cases cover realistic scaled pairs,
threshold neighbors, slides, no-hit and build-boundary behavior; error paths
are atomic. The API still requires the final terrain pair: native spline graph,
float climate-coordinate, cache/blending and world-derived parity remain open.
Detailed formulas/provenance are in `docs/bedrock-strongholds.md`.
Full builds and all 20 CTest tests pass with MinGW GCC and Zig/Clang. Exact
NumPy fixture regeneration and `git diff --check` pass. Native terrain-shaper
construction is cached at `$env:TEMP/cubiomes-native-terrain-shaper.asm`;
the final scan and pair routing are cached in `cubiomes-native-village-height.asm`
and `cubiomes-native-height-splines.asm`. These contain read-only disassembly
of the pinned client, not executable probes. No game/world data was modified.

**Latest village-volume continuation, 2026-11-05:** added
`checkBedrockVillageBiomeVolumeModel`, implementing native modern-source
village sampling at chunk center +8, radius 2, X/Z/Y order and four-block
steps across BOTH Y planes, with native clipping/empty-range behavior.
The prior reference-based viability API is preserved. Caller supplies the
height-provider result and biome-source bounds; biome values still come from
the backend's climate model. Regression cases demonstrate lower/upper-plane
disagreement and check clipping, signed coordinates and atomic invalid inputs.
Native modern-source methods are `0x3250900`/`0x324ff70`, distinct from the
older layered source's `0x323f3a0`. Height query adapter `0x30956f0` uses cached
short heights then delegates outside its rectangle to modern `0x3355270`.
That native climate/noise height calculation is the next concrete dependency;
it must not be replaced silently by the spline-only reference estimate.
The exact provider/vtable chain and ten native village biome pointers are
recorded in `docs/bedrock-strongholds.md`. Full support remains incomplete.
After this addition, full GCC and Zig/Clang builds and all 19 CTest tests pass;
`git diff --check` passes. Native height disassembly is cached read-only as
`$env:TEMP/cubiomes-native-village-height.asm` for the next audit.

**Latest cold-eligibility continuation, 2026-11-05:** added
`initializeBedrockStrongholdEligibilityModel`. Native first-use search uses
float angle updates and a float-input sine table, not the existing reference
finder's double trigonometry. Village eligibility resets the shared RNG on
EVERY scanned chunk, then draws four bounded-26 values; this includes rejected
non-candidates. The model derives the scan schedule, candidate order, three or
fewer cached chunks and final four-draw MT exit, using an explicit callback
for still-unresolved native village biome/height acceptance. It does not change
the selected-start builder's initialized-cache contract. Thirty independent
NumPy fixtures cover all/rejected/delayed/coordinate-based acceptance, the
1000-attempt cap with 0/1/2 entries, low32 equivalence, callback traces and RNG
exits. See `docs/bedrock-strongholds.md` for native addresses and limitations.
Full builds and all 19 CTest tests pass with both MinGW GCC and Zig/Clang;
`git diff --check` passes. The population overlap replay checks 643 retained
saved stones with zero unresolved mismatches. Neither synthetic eligibility
vectors nor native-derived population vectors add new in-game observations.

**Latest complete piece-RNG continuation, 2026-11-05:** added
`rollBedrockStrongholdPieceRngModel` for ALL thirteen stronghold piece types.
Native audits now cover portal post-eye/spawner handling (no further external
draws), 520 library web floats, four corridor torch floats, four prison stone
columns and six five-way stone boxes. Details/addresses are recorded in
`docs/bedrock-strongholds.md`. Twenty-eight independent NumPy fixtures check
all output masks, dense-shell/detail hashes, chest seeds and full MT exits in
all four orientations; synthetic MT fixtures test float-rounding thresholds.

The supply-wreck C regression now derives the stronghold's 2949-word population
exit by executing the ten intersecting pieces from the local 122-piece layout,
then executes the mineshaft corridor's 112 words. Neither 2949 nor 3061 is a
supplied skip. The independently saved stronghold chest seed 554390494 and
shipwreck supply seed 1152557260 both match. The local C export also derives
per-piece entries, and the independent Python replay checks all phase outputs
and all 643 retained saved stones. Conditions remain: selected starts and
initialized eligibility, no earlier RNG consumption before the first sampled
piece, successful chest creation, mineshaft environment and shipwreck state.
This is not universal world-to-chest prediction.

`.gitignore` now exempts `tests/bedrock_*.py`, making existing native/asset/
observation tools and the new population-vector exporter visible for review
and inclusion in a future commit. The prior global `*.py` rule hid these
required reproduction sources. No existing scripts or user data were removed.
Full support remains incomplete; cold eligibility, construction parity and
general placement-time block/structure state are still required.

**Latest seeding/population continuation, 2026-11-04:** native base constructor
`0x2e1a8b0` and dispatch `0x2e1ab00 -> 0x2e1a720` prove the stronghold start's
odd nextInt31 coefficients, additive chunk products XOR seed, and one discarded
word before eligibility. `buildBedrockSelectedStrongholdLayoutModel` now derives
setup from world seed for an already selected chunk with INITIALIZED eligibility.
The cold eligibility path is different: `0x33de6d0` reseeds/advances the passed
RNG while initializing the linked-village list. That case remains unsupported.
Five independent seed/direction vectors and the 122-piece saved overlap check
the new entry point; no arbitrary supplied intermediate seed/skip is used there.

`rollBedrockStrongholdStoneShellModel` now implements native boundary stone
selection in Y/X/Z order, including interior/no-draw and float32 rounding.
Six NumPy dense-shell hashes plus eight threshold fixtures check RNG/output.
The local C export includes shell variants; the independent Python replay
matches every generated boundary variant and all 643 retained saved stones.
Population entry words remain supplied from the prior audit. Native small
library web-loop dimensions (X=2..11,Y=1..4,Z=1..13) explain its 520 later draws;
portal's initial shell is 652 draws. Ten later native randomized boxes sum to
108 draws before the 12 eye floats. The final three are at `0x33e62f4` via
`[rbx+8]` rather than the nine earlier `[rax+8]` call sites. Exact local boxes
and native call addresses are now recorded in the stronghold document. Those
remaining phases are not yet implemented.
Full support remains incomplete.
Details, native addresses and reproduction are in `docs/bedrock-strongholds.md`.
Validation after these additions: all 17 tests pass under GCC and Zig/Clang;
the C-generated layout/shell export matches all 643 retained saved stones.
No new client observations were captured. Next concrete population work is
the ten portal detail boxes/eye loop and library web loop. The portal post-eye
spawner/helper path still needs its RNG audit before claiming a full piece stage.

**Latest stronghold continuation, 2026-11-04:** added
`buildBedrockStrongholdLayoutModel` in `bedrock_stronghold.h/.c`, an explicit-RNG
construction attempt with local piece geometry, pending traversal, branch/room
variants, raw doorway choices and corrected native height. Native selector
`0x33dfe20` copies the full MT via leaf `0x33bddd0`; child draws do not advance
the outer stream. Ten pinned-reference fixtures compare all 1,810 pieces and
RNG checkpoints. Exact-capacity success and atomic exhaustion are checked.
`tests/bedrock_stronghold_overlap_probe.py --model-layout` now replays local
C-exported geometry and doorway choices against all 643 retained saved stones,
with zero unresolved mismatches. Population entries still use the prior audit.
The saved overlap produces 122 pieces, a wooden doorway at the observed door,
and piece 89's chest attempt at the independently saved (-2513,-5,1436).
`getBedrockStrongholdChestPositionsModel` uses audited native offsets for
corridor, crossing and both library chests; the reference's Y shortcuts are
incorrect. Full native construction parity, native start setup/retry policy
and placement-time population remain open. Details and reproduction are in
`docs/bedrock-strongholds.md`. This supersedes older statements that no local
stronghold layout builder exists; world-to-chest prediction is still incomplete.

Validation at this checkpoint: all 17 CTest checks pass with GCC (`build`) and
Zig/Clang (`build-zig`); the local-layout Python replay matches all 643 stones.
No additional game observations were captured. Native continuation pointers:
linked-stronghold vtable `0x5248f58` has eligibility `0x33de4b0` at +0x28,
factory `0x33de640` at +0x30; root/pending construction is `0x33df460` and
`0x33df820`. Trace the shared start caller's seeding/discard before promoting
explicit construction seed 1870958366/skip one to a world-to-layout API.

**Latest continuation, 2026-11-04:** added native-derived
`getBedrockMineshaftStartModel`, deriving the construction seed and eligibility
from world seed and chunk coordinates. Native `0x337f110` uses two nextInt31
coefficients, XOR coordinate products, then ALWAYS consumes three words
(discard, float, modulo 80), even when probability fails. Eight independent
NumPy vectors and the existing 113-piece overlap fixture check seed, outcome,
full MT state, next word and world-to-normal-layout composition. Shipwreck
integration now derives this state instead of supplying seed 2789127941 and
skipping three words. Normal/mesa classification and placement-time state
remain open; full support is not complete. See `docs/bedrock-mineshafts.md`.
This supersedes the older statement that construction seeding/start RNG
eligibility are merely reference-guided supplied inputs.

**Latest layout continuation, 2026-11-03:** added
`buildBedrockMineshaftLayoutModel` in `bedrock_mineshaft_layout.c`. From an
explicit construction RNG/root anchor it constructs normal room/corridor/
crossing/stair layouts, collision checks, depth-first piece order, corridor
rail/spider flags and corrected native height. Child rules are adapted with
MIT attribution from the pinned reference; native selector/constructor/limit/
traversal audits are recorded in `docs/bedrock-mineshafts.md`. Ten clean-reference
fixtures compare every field in 1,120 pieces and final RNG checkpoints.
Capacity errors are atomic; no silently truncated layouts are returned.

For the overlap input (construction seed 2789127941, after three start-check
words, anchor -2494,1474), the local builder now yields all 113 pieces and
derives piece 96's four-section rail corridor at Y=-8 and piece 98's crossing.
The shipwreck C integration selects intersecting pieces from this local list
and uses the derived section/rail flags before executing population draws.
Construction seeding/start eligibility remain reference-guided inputs, not
a new world-to-layout API. Native construction parity beyond audited paths,
stronghold layout/exit prediction and placement-time environment remain open.
The population region constructor `0x2cc4c30` copies an existing chunk view;
it does not itself prove that all neighboring chunks are available at checks.
This supersedes older notes claiming that no mineshaft layout builder exists.

**Latest continuation, 2026-11-03:** `bedrock_mineshaft.h/.c` now includes
`rollBedrockMineshaftRailCorridorRngModel` and the native height-rejection
predicate. The supply-wreck C regression executes the corridor's 112 draws
from stronghold exit 2949 rather than skipping straight to wreck entry 3061.
The adjacent saved chunk supplies the formerly missing first roof (one air
cell rejects it). Both chunks' saved height maps are uniformly 127; native
tag-0x2b loader dispatch proves the first 512 bytes map directly to +0xab0.
The Python replay derives all four roof results and checks all 32 web height
queries against those maps. Rail-floor reads outside the population bounds
return air before querying terrain, traced at `0x2e22d7b..0x2e22da8`.
Remaining limits: placement-time chunk availability/map stability and native
layout construction/order. The block source requires loaded chunk state >=2;
saved neighboring blocks do not alone establish that runtime state. See
`docs/bedrock-mineshafts.md` for API contracts, provenance and tests. This
supersedes the missing-first-roof and unknown-out-of-bounds-read assumptions
in earlier notes below. World-to-chest prediction is still not general.

**Latest follow-up, 2026-11-03:** the reference height mismatch is now explained
for both saved layouts. Native constructors use buildMinY+5 rather than the
reference's +1; strongholds additionally use seaLevel-5 rather than -10.
Reference construction words 726197789 (stronghold, height 35) and 4018020027
(mineshaft, height 19) derive exactly -12 and -42 corrections. The external
wrapper now has `--height-audit`; durable fields and checks are in both overlap
fixtures/probes. Full native construction/order remains unverified.

`python -B tests/bedrock_mineshaft_overlap_probe.py` now gives a **conditional**
112-word accounting: 60 ceiling, 6 support/torch, 32 web, 14 rail draws. All 14
saved rail/air cells match (7 each), as do the two observed webs. One additional
successful web roll is blocked by native protection of support planks, traced
through vtable +0x50 to `0x337fef0`. Saved roof rows support two present roofs
and one missing roof inside the chunk. Outside-chunk first-roof/read behavior,
all web height eligibility and native layout construction/order remain open;
do not promote this conditional replay to universal world-to-chest prediction.
Details: `docs/bedrock-mineshafts.md`. This supersedes older statements below
that the two vertical shifts have no derived explanation and the 112 words
have no concrete piece accounting.

**Continuation, 2026-11-03:** `bedrock_mineshaft.h/.c` now implements two
native-derived explicit stages: normal-mineshaft aggregate height adjustment
from construction RNG, and corridor support/torch draws from population RNG
with a caller-supplied roof test. See `docs/bedrock-mineshafts.md` for exact
branches, provenance and reproduction. All 16 CTest checks pass. No new game
observations were added. The 112-word gap below remains unresolved, as does
the reference corridor's -42 vertical discrepancy. Native roof eligibility
scans a transformed three-block row at local Y=3 and is not clipped simply by
the population bounds; do not count only supports visible inside the chunk.

The latest investigation audits the five user-supplied repositories in
`docs/bedrock-research-followup.md`. The external cubiomes-bedrock stronghold
layout gives a concrete piece-order explanation for the initial 2818 draws,
after adding 12 native portal-eye draws missing from its count. A separate
saved-block replay matches all 643 checked stones across ten pieces, including
four ordinary stone-brick door-frame overwrites traced natively. Run
`python -B tests/bedrock_stronghold_overlap_probe.py` (NumPy required).
This is reference-guided sample accounting, not a complete native layout API:
stronghold height still needs an inferred -12 shift; construction/order and
conditional phases need broader validation. A four-section mineshaft candidate
fits saved horizontal rails/supports, but its modeled height is 42 too high.
Words 2949..3060 (112 draws) remain unaccounted. The support helper also has
two optional floats after `nextInt(4)`; include them in further accounting.
New source/observation/replay files start with `bedrock_stronghold_layout_`,
`bedrock_stronghold_overlap_`, and `bedrock_mineshaft_overlap_` in `tests/`.

The preceding investigation adds an independent earlier-stream checkpoint from
the same saved supply chunk: unopened stronghold corridor chest
`(-2513,-5,1436)`, Int seed `554390494`, occurs at population word 2948 in
stream `1846776050`. The compatible shipwreck entry is 3061, leaving 112
intervening words. See the newer sample accounting above for the initial segment;
the following notes describe the earlier checkpoint.
The SHCH segment immediately before that chest is now independently checked:
entry word 2818, 130 boundary-cell draws, inferred origin `(-2516,-7,1433)`
matches all 59 surviving saved stone variants with zero mismatches. The following
112 remain unexplained. Saved observations are in
`tests/bedrock_stronghold_shell_observation.json`; reproduce without game/TEMP
files using `python -B tests/bedrock_stronghold_shell_probe.py` (NumPy required).
Origin and entry are inferred inputs, not a world-to-piece prediction.
`tests/bedrock_population_overlap_observation.json` retains both chests, saved
subchunk checksums, and decoded final block counts confirming stronghold and
mineshaft materials in the chunk. Final block counts are not draw counts.

Native structure-list order places village/linked stronghold and mineshaft
before shipwreck. Stronghold SHSD stone selection draws for all 194 boundary
cells of its 5x11x5 box before per-block write bounds are checked; therefore
counting only blocks saved inside the chunk cannot recover its RNG cost.
The SHCH chest helper is now traced: successful chest creation draws once at
`0x2e1c77a`; its setter and the remainder of SHCH placement draw nothing.
Thus the 112-word gap begins after this piece's last RNG draw, conditional on
the observed match. MSCO tracing establishes ceiling `15*S` floats, optional
spider-interior `30*S` floats, and environment-dependent support/web/rail draws.
Eight web attempts per section do not imply eight draws: environment rejection
can occur first. Actual piece lists, flags and placement-time environment still
need reconstruction; the gap is not yet assigned to a particular structure.
Generic traversal visits intersecting pieces in forward vector order. SHLT
and SHRT each have 98-draw shells, whereas SHFI performs no RNG draws; later
stronghold pieces cannot be excluded or counted using one universal piece cost.
See the 2026-11-02 chest/mineshaft audit and overlap sections in
`docs/bedrock-shipwreck-loot.md` for call paths and reproducible inspection.

`tests/bedrock_native_probe.py` now follows chained x64 unwind metadata: the
old tool truncated the stronghold selector before its RNG draw. Four synthetic
regressions in `tests/bedrock_native_probe_tests.py` pass. Contiguous fragments
are merged only for a common explicit chain owner; cold ranges stay separate.
Run these tooling tests with `python -B tests/bedrock_native_probe_tests.py`.

The preceding implementation adds the native-derived shared population-seed API and
traces its Level seed getter/high-bit handling and default-world generator path.
It also connects the fourth saved chest to selection at observed word 3061,
with matching selection, horizontal geometry and final seed; the preceding
3061 draws remain unresolved. A durable native-inspection tool is now in
`tests/bedrock_native_probe.py` (pinned external executable, read-only).

Both saved seeds from world 4294967297 can be reproduced
from an **explicit intermediate MT state**: seed `1609374607`, skip five words,
draw map nextInt31 => `665211772`, draw treasure nextInt(10) => pass, draw
nextInt31 => `1545921123`. The same stream's first two words select rotation 1
and the right-side-up back template, compatible with observed chest positions.

**Updated continuation evidence (2026-11-01):** native RNG setup at RVAs
`0x3249260..0x32492c7` seeds MT from a 32-bit getter, derives odd coefficients
as `(raw >> 1) | 1`, and reseeds with **the sum of coordinate products XOR the
getter value**, not addition of the final seed or XOR of both products.
The getter is now resolved as a 64-bit RandomSeed property read at `0x2b781b0`;
the caller uses EAX, explicitly truncating to low32(worldSeed). This gives stream `45253374` at
`(-12,-9)` and the first world's map seed `1031213336` at zero-based word 7.
The second world's stream/matches remain `1609374607`, words 5 and 7.
`tests/bedrock_shipwreck_seed_probe.py` durably reproduces both with NumPy;
the C marker regression now also retains the first-world explicit state.
The dispatch from `0x32492fa -> 0x2e1b080 -> 0x2e1af80` now reaches the
shipwreck piece through `0x2e38770 -> 0x2e23a40 -> 0x33dcd20`, forwarding RNG
without draws. The prior offsets have a conditional native explanation:
selection (2), wood settings (1), provisional seeds (one per placed seedless
chest), then marker gates/final seeds. The second sample has two provisional
seeds; the first has three plus one rejected non-map marker before the map.
The C regression reproduces the three original captured seeds with those named stages,
without arbitrary skips. The first rejected marker's identity remains unknown.
Template code `0x2e125e0`, external draw `0x2e131aa`, inserts a missing
`LootTableSeed` before markers later overwrite it. All 20 installed templates
have seedless chest NBT (checked by the asset exporter). Marker extraction uses
an unordered container (`0x2e37430`, hash `0xf1bb40`); asset/catalog order is
not a verified native insertion order. The native eight-bucket traversal is
now implemented for explicit insertion lists and checked with 708 independent
model fixtures (all 512 triple bucket patterns, signed/boundary positions).
Both original layouts have distinct buckets, so traversal preserves the input
order in those cases. Trace loader insertion order, actual placement filtering, and
earlier consumers next. Do not hardcode offsets 5 or 7. The previous RNG setup
was in another generator class; the default-world path is now traced through
Generator=1 selector `0x31c92f0`, constructor `0x335b2e0`, vtable `0x5241e10`,
population method `0x3245df0`. Its initial structure reseed is at
`0x3246961..0x32469d4`; the loop at `0x3246a14` uses the same RNG across
structure entries with no intervening reseed. This explains why entry state
depends on other intersecting structures, but their draws are not implemented.

**Additional saved-supply evidence:** scanning all block-entity keys in the
existing seed-1 TEMP snapshot found unopened supply `(-2521,48,1429)`, seed
`1152557260`, empty Items. Exact NBT checksum/provenance is retained in the
observation header and shipwreck notes. Candidate chunk `(-158,89)` matches.
The native-derived population seed is `1846776050`, with the saved seed at
word 3066 and a passing gate at 3065. At observed entry word 3061, selection
chooses rotation 1 / degraded sideways front, followed by wood index 1 and one
provisional seed. Native sunken X/Z offsets `(0,0),(15,0),(15,15),(0,15)` for
rotations 0..3 give origin `(-2513,1424)` here. With supplied/inferred Y=45,
the template chest matches the saved supply position exactly. This is not an
independent template/terrain-height observation. Earlier 3061-word consumption
is unresolved: do not assume
selection always starts at population word zero or generalize the two short
traces. The durable probe retains this third shipwreck as an unresolved match.

**World-to-chest prediction remains unresolved.** Initial population seeding is
now native-derived and exposed separately; shipwreck entry consumption is not.
The earlier hypothesis based on odd
coefficients derived from the world's first two MT 31-bit outputs found this
stream at chunk `(-46,24)`, but did not reproduce the first world's map seed.
For low world seed 1 the coefficients were `895547923` and `2141438069`;
`chunkX*a + chunkZ*b + 1` modulo 2^32 gives the matching stream in that sample.
The new first-world match distinguishes final addition from final XOR for
this sample. Subsequent native tracing resolved the low-word handling and
default-world population path. Do not hardcode entry offsets or five prior
draws as a universal rule. Native template placement intervenes between
selection and markers; immediately chaining the two APIs skips real work.

Resume in this order:

1. **Finish world-to-placement RNG tracing.** Trace the shared structure-list
   entries and their RNG consumption before shipwreck placement; the getter and
   low-word population rule are now resolved. Trace loader marker insertion order
   and actual placed-chest filtering. Use the independent stronghold seed at
   word 2948 to audit the 112 words before supply-wreck selection, then explain
   the initial 2948 words. Explain the supply sample's 3061 draws
   before selection before generalizing the two short traces. Named explicit stages reproduce both
   worlds' pre-opening seeds conditionally; establish those conditions in game.
   Check more chunks, high-bit seed pairs and negative coordinates before
   claiming world-seed-to-chest prediction.
2. **Connect shipwreck placement.** Determine beach classification, origin/pivot,
   terrain height/fitting, palette selection and actual template/block behavior.
   Existing geometry and selection are separate stages, not full structure gen.
3. **Complete loot functions.** Trace the additional thread-local enchantment RNG
   reached by armor, implement enchantment metadata/results, treasure-map target
   search and map NBT. Do not substitute Java rules or unenchanted armor.
4. **Broaden game checks.** Verify a supply chest, more treasure/map seeds,
   overfull/drop behavior, plain extra maps, removed chests, all relevant shapes,
   rotations and beach/sunken cases. The first-world unopened map chest is an
   available next sample; predicted totals are one treasure map, one book and
   five paper, still unverified.
5. **Complete the wider backend separately.** Exact terrain/carvers, exact
   terrain-dependent viability, full structure layouts/interiors beyond these
   shipwreck stages, ores/features, other structures' loot/seeds, broader
   per-release support, and Java search/seed-cracking integration still need
   stage-specific work and fixtures. Bedrock 1.18.30 is the current target;
   do not imply complete 1.18.x or later-release support.

### Native reference and local data locations

- Installed game root:
  `%APPDATA%/.minecraft_bedrock/versions/1.18.30.4/`.
  Executable `Minecraft.Windows.exe` SHA256:
  `de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.
- Assets: `data/structures/shipwreck/*.nbt`, base vanilla map/treasure tables,
  and `data/behavior_packs/vanilla_1.17.0/loot_tables/chests/shipwrecksupply.json`.
- Worlds under `%LOCALAPPDATA%/Packages/Microsoft.MinecraftUWP_8wekyb3d8bbwe/LocalState/games/com.mojang/minecraftWorlds/`:
  `pNDlasS2AgA=` is seed 1; `XSznan5cPwA=` is seed 4294967297.
- **Never write to original worlds.** Inspect only fresh copies after the user
  saves/closes the world. Previous probes confirmed the game process closed.
  The current latest action was inspection after the map chest was opened.
- Useful native RVAs: resource-order initializer `0xac80b0..0xac84e4`;
  shipwreck placement/markers `0x33dcd20..0x33dda7b`; selection draws
  `0x33dceb1..0x33dcef8`; map seed `0x33dd51a`; supply gate/seed
  `0x33dd63d/0x33dd699`; treasure gate/seed `0x33dd7b5/0x33dd811`;
  removal `0x33dd8fa`. Loot, enchantment and map-function RVAs are documented
  in `docs/bedrock-shipwreck-loot.md`. These are build-specific evidence,
  not runtime entry points. No game binary/asset blocks are bundled.
- Reference fork: MIT Cubitect/FragrantResult186 cubiomes-bedrock commit
  `294c72ab0392dd818a91d293dbd5774d4874d64b`. Historical assets:
  bedrock-dot-dev/packs commit `2dcffd9933c803c6be5da6aa0ebbb04c362ab9cd`.
  Do not import code with unresolved Chunkbase/Chunkbiomes provenance.
- Diagnostic clones, closed-world snapshots, Python forensic/PE probes and
  objdump output are in `%TEMP%/cubiomes-*`. They are conveniences, **not durable
  project dependencies**; cleanup may remove them. Essential results and
  independent fixtures are retained in this repository's docs/tests. Useful
  temporary probes include `cubiomes-read-snapshot-chests.py`,
  `cubiomes-pe-loot-xrefs.py`, `cubiomes-wreck-seed-hypotheses.py` and
  `cubiomes-wreck-seed-trace.py`. Reconstruct them from the documented formats
  and installed assets if absent; do not require old TEMP files to build.
- `nbtlib` and NumPy are available in local Python for diagnostics/regeneration.
  Neither is a runtime or C-test dependency. Native disassembly used
  `C:\msys64\mingw64\bin\objdump.exe` read-only; no injection or binary changes.

### Validation and restart commands

Latest code validation: **15/15 suites passed on Windows GCC and Zig/Clang**,
including the Java version/API checks. `git diff --check` passed. The shipwreck
suite covers 240 explicit geometry cases, all twenty sunken/fourteen beach
choices, four rotations, marker gates/RNG state/error contracts, raw loot asset
fixtures, 4,096 supply seeds, map/treasure model cases, and both exact saved
game inventories. Generated/model/reference cases are not additional game data.

```powershell
Set-Location C:\Users\noten\Documents\GitHub\cubiomes
git status --short
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure

$env:ZIG_GLOBAL_CACHE_DIR = Join-Path $env:TEMP 'cubiomes-zig-global-cache'
$env:ZIG_LOCAL_CACHE_DIR = Join-Path $env:TEMP 'cubiomes-zig-local-cache'
cmake --build build-zig --parallel 4
ctest --test-dir build-zig --output-on-failure
git diff --check
```

Build directories are local conveniences; CMake/project sources and fixtures
are the durable inputs. Asset-regeneration commands are in the shipwreck notes.
No code work or test rerun is required merely because the laptop restarted.

Suggested resume message:

> Read the current restart handoff in BEDROCK_SUPPORT_PLAN.md and the shipwreck
> implementation notes. Preserve all uncommitted changes. Continue proving the
> world-to-placement RNG path and its intervening draws; do not treat the
> matching intermediate stream as a verified world-seed formula.

## Historical progress notes

The paragraphs below record earlier milestones chronologically. Older suite
counts and statements that a subsequently completed stage is pending are
historical; use the current checkpoint above for present status.

Shipwreck generation milestone: actual installed 1.18.30 assets now supply all
20 templates' dimensions and chest geometry, all three loot tables, and 240
explicit geometry fixtures. An experimental explicit-MT treasure model is
implemented, with saved unopened chest seeds captured from read-only world
snapshots. Native variant/placement seeding, map target/NBT generation and armor enchantments
remain unimplemented. Supply raw loot and slots now work for rolls without
enchanted armor, including stew data values; armor rolls fail atomically.
Map item counts/data and inventory slots are modeled, explicitly marking
unresolved exploration-map destinations. One opened map chest now matches all
27 slots, including sixteen empty slots; supply needs independent game
verification. The first opened treasure chest exposed missing bonus and
fixed-data RNG draws; native inspection resolved them. The corrected explicit
seed generator now matches all 27 saved inventory slots, including splitting
and independent shuffle streams. Broader independent loot checks are pending. All fifteen
suites pass on Windows GCC and Zig/Clang. See docs/bedrock-shipwreck-loot.md.

Native shipwreck selection and chest-marker stages are now implemented from
explicit placement RNG states: native resource order, extra beach-choice draw,
exclusion of upside-down beach templates, and 50% supply/treasure chest removal
before saved-seed draws. World-to-placement seeding and intervening template
placement RNG consumption remain unresolved; a matching intermediate stream is
recorded as evidence, not exposed as a speculative world-seed predictor.

Latest increment: End-city candidates include central-radius exclusion; estimate
mode filters through a separately exposed reference terrain-region model.
Actual End biome queries return only `the_end`. An independent opt-in height
mode now checks the reference's rotated four-corner surface estimate, covering
296 footprints and 1,184 corner heights. All nine suites pass on Windows GCC
and Zig/Clang. Exact End-city terrain and game verification remain pending.

The separate static regional stronghold candidate API is now implemented and
matches 11,560 reference queries across eight seed patterns and five region
windows. A bounded first-three village-linked search now matches 408 positions
and cumulative attempt counts across 136 seeds, preserving output on budget
exhaustion. A combined area query now unions both paths with source flags,
chunk deduplication, independent budgets and count/capacity reporting. It matches
126 reference unions, including an actual overlap at seed 26377. A bounded
nearest query now ranks both paths by exact horizontal chunk-origin distance;
180 reference cases cover circular bounds, ties and merged provenance. All
twelve suites pass on Windows GCC and Zig/Clang. Stronghold terrain/layout,
game verification and exact /locate behavior remain pending.

Client round 2 visually confirmed seed-1 static and first village-linked
strongholds, plus the linked village and the previously checked origin village.
Both stronghold chunks and the two nearest comparisons match. Their observed
locate offsets are +2,+2, unlike the fork's +4,+4 anchors. Game regressions pass
on GCC and Zig/Clang; broader dimension/viability verification is still needed.

Client round 3 visually confirmed the seed-1 Nether fortress at (-336,80) and
bastion locate (-664,744), matching candidate origins (-336,80) and (-672,736).
Both pass the implemented selection/biome rules. Observed offsets differ by
type in these samples: fortress +0,+0, bastion +8,+8. Exact Nether biome and
terrain verification remains pending; End-city game checks are next.

Client round 4 visually confirmed End city (1336,-1192), matching candidate
(1328,-1200). All optional filters retain it. This adds an End presence check,
not a measured-height validation; the next contrast case targets a modeled
region pass with a modeled height rejection.

Client round 5 found no city near that rejected End candidate; locate instead
returned (-600,-1816), whose candidate passes all model filters. This supports
the rejection heuristic in one case without establishing exhaustive absence or
numerical height accuracy. The user subsequently visually confirmed the
returned city at (-600,-1816); both observed End cities pass all filter modes.

Coarse biome maps at scales 16/64/256 now use exact mapped quart points, retaining
the Overworld biome shift and point/volume parity. All 340,272 samples in 192
reference volumes agree; Y remains quart-scaled. All thirteen suites pass on
Windows GCC and Zig/Clang. Coarse map cells are samples, not majority biomes.

Client round 6 confirms seed-4294967297 village (216,200) and shipwreck
(-728,392), both predicted chunks and viable. No structures were found at the
two old seed-1 sites, matching model biome rejections despite unchanged regional
candidates. Initial manual smoke-test packets now cover two seeds and all three
dimensions; they are not comprehensive terrain/layout or viability validation.

## Original research baseline — 2026-10-31

Scope: this fork's biome, terrain, structure, ore, carver, and loot prediction.
The original research preceded the implementation and game validation recorded
above. Its implementation sequence is a roadmap, not the current completion status.

**Recommendation:** build a separately versioned Bedrock backend, starting with modern Overworld biome queries, slime chunks, and selected structure candidates. Reuse existing algorithms only where comparisons establish equivalence. Full support for this fork's terrain, interiors, ores, and loot is a substantially larger project than adding a Bedrock seed map.

## Follow-up: Seeder and the initial version target

**Start with Bedrock 1.18.30 specifically.** The 1.18 generation family is a useful foundation, but 1.18.0 and 1.18.30 have different seed-input capabilities. Choosing 1.18.30 starts on the signed-64-bit seed boundary documented by Mojang and avoids implementing the earlier input rules in the first milestone. This is a scope recommendation, not a claim that all 1.18 patches generate identically. [Mojang release notes](https://feedback.minecraft.net/hc/en-us/articles/5520890863245-Minecraft-1-18-30-Bedrock)

This target uses the modern noise-biome architecture already present here while excluding later additions such as ancient cities, cherry groves, trail ruins, and trial chambers from the first implementation. Existing Nether structures and Bedrock strongholds still require their own work. If obtaining a reproducible 1.18.30 executable becomes a practical obstacle, choose an available exact modern release instead: a reliable game oracle matters more than starting with the oldest modern biome version.

### What Seeder actually makes available

The current [TrinTragula/seeder repository](https://github.com/TrinTragula/seeder) contains only a README. The author says the application became closed source at 1.5.0; earlier versions through 1.4.2 were MIT. Consequently, its current Bedrock implementation cannot be reviewed from this repository. The README claims Bedrock support from 1.18, with its own biome, structure, Nether, stronghold, and slime rules checked against Bedrock Dedicated Server; spawn and End predictions are described as approximate. These are author-reported capabilities, not independently reproduced results.

Its credits identify a more useful implementation reference than the limited Chunkbiomes port discussed below: [FragrantResult186/cubiomes-bedrock](https://github.com/FragrantResult186/cubiomes-bedrock), which carries an [MIT license](https://github.com/FragrantResult186/cubiomes-bedrock/blob/master/LICENSE).

Inspected code in that fork establishes several concrete leads:

- Modern Overworld `setBiomeSeed` retains xoroshiro-based climate initialization, and block queries retain Voronoi access. This strengthens the case for sharing the existing pipeline, subject to exact parameter and game comparisons. [Biome implementation](https://github.com/FragrantResult186/cubiomes-bedrock/blob/master/biomenoise.c)
- Structure configuration records a Java-versus-Bedrock RNG family, including Java RNG for trail ruins and trial chambers. It also contains Bedrock stronghold placement and layout code, making it a better stronghold research starting point than the unfinished earlier port. [Structure implementation](https://github.com/FragrantResult186/cubiomes-bedrock/blob/master/finders.c)
- Its MT interface uses thread-local state and replaces familiar `setSeed`/`nextInt` signatures. Port the algorithms into explicit state objects or this fork's `RandomSource` boundary instead of replacing Java's RNG interface. [MT interface](https://github.com/FragrantResult186/cubiomes-bedrock/blob/master/mt.h)
- Its version enum aliases `MC_1_18` to `MC_1_18_0` and has no explicit 1.18.30 identifier. It therefore does not by itself establish exact patch support or seed-input behavior. [Version definitions](https://github.com/FragrantResult186/cubiomes-bedrock/blob/master/biomes.h)

Seeder also credits [Earthcomputer/bedrockified](https://github.com/Earthcomputer/bedrockified) and [bedrock-dev/MCBEStructureFinder](https://github.com/bedrock-dev/MCBEStructureFinder). Bedrockified's README targets Java 1.13.1, so use it for historical algorithm research. MCBEStructureFinder's README warns that its current refactor is unusable. Neither replaces release-specific fixtures.

**Revised first implementation step:** pin the Cubiomes Bedrock fork to a commit, compare its biome/RNG/structure changes against their common Cubiomes ancestry, and adapt only the 1.18.30-relevant parts behind additive edition APIs. Validate Overworld biome samples, slime chunks, and a few structure types against a pinned 1.18.30 game before expanding coverage. Keep Java 1.18.2 and Bedrock 1.18.30 as separate public release identifiers.

## Evidence and scope

Implementation progress: the initial edition/release API boundary is in place.
`WorldgenVersion` distinguishes Java `MCVersion` from Bedrock `BedrockVersion`;
`setupGeneratorForVersion` validates selections; its Java `Generator` argument
continues to reject Bedrock, which uses a separate `BedrockGenerator`. Existing Java APIs and the
`Generator` layout are unchanged. Automated API tests cover rejection without
mutation and Java biome equivalence across all existing releases, with modern
dimensions and large-biome worlds included.

Next milestone implemented: explicit-state Bedrock MT primitives, a slime-chunk
helper, and 16 structure candidate types for the 1.18.30 target. These are checked
against standard MT and a pinned Bedrock fork, with no runtime dependency on
that fork. Candidate viability and full game
verification remain incomplete. Six seed-1 client observations from two search
origins match the village, shipwreck, and temple candidate chunks. Only the first
village and shipwreck were visually confirmed. See [backend progress and client test packet](docs/bedrock-reference.md).

The default Overworld biome backend is now implemented through the dedicated
`BedrockGenerator` API, sharing the compared modern climate/table/Voronoi path.
Block and quart queries match 382,624 reference cells in 80 volumes; they retain
full 64-bit seeds and reject unsupported flags/dimensions. Direct game biome
checks and exact structure viability
remain outstanding.

Structure filtering now validates candidate chunks, allowed biomes, surrounding
biome areas, and monument exclusions for the implemented Overworld rules.
The API reports checked, failed, approximate, and pending stages. It matches
7,128 reference decisions; all six client locate positions survive the filters.
Horizontal-plane area shortcuts and their monument exclusions are explicitly
marked approximate. Exact terrain acceptance remains pending. The default mode
leaves mansion sampling height and biome area checks pending; an opt-in estimate
mode now evaluates the reference's mansion height/area and pyramid footprint
heuristics. These match 96 height samples, 32 footprint samples, and 1,944 combined
reference decisions. Estimated checks are marked approximate and exact terrain
remains pending. This is not a block-level guarantee of generation.

Nether biome and selected-candidate structure checks are now implemented with
explicit-state MT Perlin initialization, direct block/quart sampling, and
rotated bastion-piece biome checks. They match 255,904 reference point samples
and 1,944 selected-candidate decisions. The reference's optimized batch fill
has 2,921 disagreements with its own point queries in those volumes, so the
new backend uses the individual-query path as its oracle. Nether terrain and
client verification remain pending; fallback-only fortress behavior is not
claimed beyond the existing exclusive candidate-selection contract.

The distinctions below use three levels:

- **Documented:** Mojang/Microsoft documentation or release notes.
- **Implementation evidence:** an inspected external implementation; useful for hypotheses, not proof of game accuracy.
- **Open:** the research did not establish an exact, version-specific algorithm. These require game fixtures or further investigation.

Target one exact Bedrock release first, using freshly generated, default worlds with no experiments or add-ons. Do not interpret Java release constants as Bedrock versions. Add historical releases after the first backend is validated.

### What is already reusable in this repository

| Area | Existing files and useful boundaries |
| --- | --- |
| Generator and coordinates | `generator.h/.c`: `Generator`, `Range`, cache allocation, `setupGenerator`, `applySeed`, `getBiomeAt`, `genBiomes` |
| Modern Overworld biomes | `biomenoise.h/.c`, `noise.h/.c`, biome parameter tables |
| Historical Java biomes | `layers.h/.c`; separate from the modern noise pipeline |
| Randomness | `rng.h`: Java LCG, xoroshiro, and an existing `RandomSource` function table |
| Structure candidates and checks | `finders.h/.c`: `StructureConfig`, `getStructurePos`, `isViableStructurePos`, population seeds, spawn, strongholds |
| Terrain and carvers | `terrainnoise.h/.c`, `carver.h/.c` |
| Features and interiors | `features/ore.*`, `features/stronghold.*`, other `features/` implementations, `jigsaw/` |
| Loot | `loot/` parser, table contexts, functions, and versioned generated tables; structure-to-chest seed derivation also lives in `finders.c` |
| Java seed-search optimizations | `quadbase.*`, `moveStructure`, lower-48-bit workflows; require a separate validity audit for Bedrock |

The README's upstream statement about lacking block-level world generation does not describe the full extent of this fork's additions. Treat each implemented stage separately when deciding what Bedrock support means.

## Differences that affect implementation

### 1. Seed compatibility has a specific historical boundary

**Documented:** Bedrock 1.18.30 introduced creation with signed 64-bit seeds and aligned nonnumeric seed inputs with Java. Earlier Bedrock releases need their own seed rules. Preserve all 64 bits at the public API boundary, including negative seeds. [Mojang release notes](https://feedback.minecraft.net/hc/en-us/articles/5520890863245-Minecraft-1-18-30-Bedrock)

That release note's broad world-parity statement is not an exact specification for every generation stage. In particular, a 64-bit world seed does not imply that every structure uses every bit.

### 2. Modern Overworld biomes are the best reuse candidate

The 1.18-era parity work makes the modern Java pipeline a reasonable starting hypothesis. Microsoft describes Bedrock biome generation using temperature, humidity, erosion, weirdness, elevation, and underground biomes. This resembles the responsibilities of `BiomeNoise`, but does not establish identical constants, interpolation, or block lookup. [Microsoft generation overview](https://github.com/MicrosoftDocs/minecraft-creator/blob/main/creator/Documents/world-generation.md)

**Open:** exact equivalence of climate samples, biome parameter tables, cave-biome boundaries, and block-resolution access for the chosen release. Compare quart-scale biomes and block-scale biomes independently. Java's `getVoronoiSHA`/`voronoiAccess3D` must not be assumed to describe Bedrock access just because large biome regions look alike.

Do not extend this reuse claim to pre-1.18 layered generation, Nether generation, or End generation without separate evidence.

### 3. Bedrock needs additional RNG behavior, with dispatch per subsystem

**Implementation evidence:** rbedrock exposes Bedrock-compatible MT19937 primitives and explicitly warns that R's MT19937 interface is incompatible. The generator name alone is insufficient: initialization, integer bounds, floating-point conversion, and draw order all matter. [rbedrock RNG documentation](https://reedacartwright.github.io/rbedrock/reference/bedrock_random.html)

The inspected Chunkbiomes RNG uses an unsigned MT output modulo the bound; this differs from Java's bounded integer handling. Its float/double helpers also need independent verification. [Chunkbiomes RNG source](https://github.com/Nel-S/Chunkbiomes/blob/main/Brng.h)

Add Bedrock primitives beside Java's primitives. Do not replace Java RNG globally: the external structure implementation delegates trail ruins and trial chambers to Java placement. That is evidence for potentially shared placement, not proof that their interiors or loot match. [Structure dispatch source](https://github.com/Nel-S/Chunkbiomes/blob/main/Bfinders.c)

Use explicit `uint32_t` for MT state and defined wraparound. The reference uses `uint_fast32_t`, whose width is platform dependent. Validate a complete generator before adding partial initialization or first-output optimizations. The existing Java `RandomSource` can be extended where its method contracts fit; it should not force Bedrock operations into Java semantics.

### 4. Structure placement changes more than configuration values

Your Java `getFeatureChunkInRegion` embeds the Java LCG. `setStructureConfigProvider` can change constants, but cannot select a different RNG, distribution, or biome sampling policy.

**Implementation evidence:** the Bedrock port uses region seed mixing with the familiar coordinate multipliers, then MT-based placement. It also changes distributions and constants. The following are examples from that implementation compared with this checkout, **not a validated Bedrock constants table**:

| Structure | Java implementation here | Bedrock reference implementation |
| --- | --- | --- |
| Village | 34-chunk regions; uniform offsets | 34-chunk regions; triangular offsets |
| Pillager outpost | 32-chunk regions | 80-chunk regions; triangular offsets |
| Igloo/jungle temple/witch hut | Distinct modern Java salts | Shared salt `14357617` |
| Ruined portal | Salt `34222645` | Salt `40552231` |
| Buried treasure | Per-chunk candidate/probability path | 4-chunk regions, range 2, salt `16842397` |
| Fortress/bastion | 27-chunk regions | 30-chunk regions |

[Bedrock reference configuration and dispatch](https://github.com/Nel-S/Chunkbiomes/blob/main/Bfinders.c)

Represent spacing, separation/range, salt, distribution, RNG family, seed mixing, and extra exclusion rules explicitly. Microsoft also documents spacing, separation, salt, and spread type for its data-driven jigsaw placement API; this schema does not specify all legacy vanilla structure algorithms. [Microsoft random-spread documentation](https://learn.microsoft.com/en-us/minecraft/creator/reference/content/jigsawreference/examples/jigsawcomponents/jigsawstructureset_randomspreadplacement?view=minecraft-bedrock-stable)

Normalize output coordinates. Your Java feature helper returns a chunk origin; the inspected Bedrock helper returns chunk center (`+8`). Comparing those directly creates false discrepancies. [Bedrock position helpers](https://github.com/zebedelu/SeedFinder/blob/main/ChunkBiomesGUI/Bfinders.h)

### 5. Candidate positions and actual structures need separate support claims

The original port's `isViableBedrockStructurePos` simply calls Java viability. A derivative adds an own-cell biome check to address false positives. Neither establishes a complete Bedrock viability specification. The original also marks End-city checks unverified and omits fortress/bastion selection. [Original implementation](https://github.com/Nel-S/Chunkbiomes/blob/main/Bfinders.c), [derivative viability checks](https://github.com/zebedelu/SeedFinder/blob/main/core/seedfinder_wrapper.c)

Research allowed biomes, sample coordinates/Y, terrain-height tests, nearby-structure exclusions, and structure selection for each type. A correct region offset does not prove that a structure exists.

### 6. Strongholds and spawn need dedicated investigation

Java's `StrongholdIter`, biome relocation, and spawn search are explicit algorithms in this project. Bedrock has a different stronghold history: Mojang's lead developer described its village-associated placement. The inspected port leaves Bedrock strongholds unfinished. [Developer interview](https://time.com/4568843/minecraft-exploration-update-jens-bergensten-interview/), [unfinished implementation](https://github.com/Nel-S/Chunkbiomes/blob/main/Bfinders.c)

**Open:** current stronghold distribution, village association, portal-room guarantees, layout retries, and exact spawn selection for the target release. Do not transplant Java's ring iterator or its layout retry conditions. Use an area/nearest-structure query abstraction that can accommodate a separately established Bedrock distribution.

### 7. Slime chunks are an early independent feature

The reverse-engineered Bedrock-family slime algorithm depends on chunk coordinates, not the world seed. It initializes MT from a coordinate mix involving `0x1f1f1f1f` and tests divisibility by 10. This is different from this project's seed-dependent Java `isSlimeChunk`. The original research is historical, so confirm it against the selected modern release. [Original attributed reverse engineering](https://gist.github.com/quinnlovespooh/3ff7acb6d8b029518f83d8bac1dc35ac), [modern implementation](https://docs.rs/crate/bedrock-world/latest/source/src/query.rs)

Expose a separate Bedrock helper. Test negative coordinates and 32-bit wrapping explicitly.

### 8. Terrain, carvers, and ores require separate accuracy work

Shared landscape appearance does not establish identical density values, surface blocks, aquifers, carving, or ore positions. Keep large-scale terrain, noise caves, legacy carvers, surface rules, and feature placement as separate comparison stages.

**Documented:** Bedrock features form chains with conditional, sequential, and random distribution operations. Feature rules select placement passes and biomes. Ore features specify replacement rules and air-exposure rejection. Java's decorator indices and population-seed formulas do not specify these Bedrock operations. [Feature introduction](https://github.com/MicrosoftDocs/minecraft-creator/blob/main/creator/Reference/Content/FeaturesReference/Examples/FeaturesIntroduction.md), [ore feature documentation](https://github.com/MicrosoftDocs/minecraft-creator/blob/main/creator/Reference/Content/FeaturesReference/Examples/Features/minecraftOre_feature.md)

**Open:** exact Bedrock density/cave parity, ore seeding, traversal order, noise-based large veins, and feature RNG consumption. Export stage-specific fixtures before adapting `terrainnoise.c`, `carver.c`, or `features/ore.c`. For exact ore output, test replacement against actual surrounding blocks, not just candidate ellipsoids or height distributions.

### 9. Structure interiors and loot have independent data and RNG contracts

Do not infer interior parity from matching structure starts. Piece pools, rotations, collision checks, terrain adaptation, chest positions, and RNG consumption must be checked independently in `features/` and `jigsaw/`.

Mojang publishes Bedrock assets and loot definitions, including a Bedrock buried-treasure table. Use a release-pinned asset snapshot instead of importing the Java tables by name. [Official sample assets](https://github.com/Mojang/bedrock-samples), [buried-treasure example](https://github.com/Mojang/bedrock-samples/blob/main/behavior_pack/loot_tables/chests/buriedtreasure.json)

There are three milestones: evaluate a table with a supplied loot seed; derive the correct chest seed from the world and structure; reproduce inventory slots and enchantments. Parser reuse is possible, but exact draw order, functions, and seeding remain open until tested.

## Proposed architecture

Keep existing APIs as Java-compatible entry points. Introduce an explicit edition/version description for new entry points, conceptually:

```c
WorldgenSpec { edition, release, dimension, world_type, flags }
```

Use edition-specific release identifiers, then map to internal algorithm revisions per subsystem. Avoid overloading `MCVersion` ordering: `mc >= MC_1_18` currently selects Java behavior throughout the library. Reject unsupported Bedrock world types/flags, including a request to silently apply Java `LARGE_BIOMES` behavior.

Start with `bedrock/rng.*`, `bedrock/finders.*`, versioned configuration data, and explicit biome adapters. Share pure noise, geometry, and cache code as evidence permits. Prefer per-generator/per-call dispatch over a mutable global configuration provider so Java and Bedrock worlds can coexist safely.

Expose capability status by edition, release, dimension, and feature: unsupported, approximate, or validated for a specified stage. Distinguish candidate chunk, viable structure, layout, and loot. Unsupported behavior must not silently fall back to Java.

Keep internal semantic biome identifiers separate from external edition-specific numeric IDs. Normalize imported biome names, block states, dimensions, and coordinates before comparing fixtures.

## Implementation sequence and acceptance criteria

| Phase | Deliverable | Acceptance criterion |
| --- | --- | --- |
| 0. Reference fixtures | One pinned Bedrock executable/release, default-world recipe, export tools, normalized fixture format | Repeated fresh worlds reproduce the recorded observations; existing Java results captured unchanged |
| 1. Edition boundary | Version model, additive APIs, explicit unsupported results, build/bindings integration | Java regression suite passes; mixed Java/Bedrock instances do not share mutable selection state |
| 2. RNG and slime | Full MT implementation, primitive vectors, Bedrock slime helper | Exact integer/float vectors through multiple MT twists; boundary/negative coordinate slime fixtures |
| 3. Overworld biomes | Adapt or share climate/biome pipeline for the selected release | Exact normalized biome matches at quart and block scales, including underground and biome edges; remaining mismatches localized |
| 4. Selected structures | Pyramids, igloos, huts, villages, shipwrecks; separate candidate and viability paths | Candidate math verified independently; actual generated-world checks establish both missed and false-positive rates |
| 5. Remaining location support | Treasure, monuments, mansions, cities, newer structures, Nether/End, spawn, strongholds | Separate validated capability for each type/dimension; all special-case selection/exclusion rules covered |
| 6. Fork-specific depth | Terrain/carvers, interiors, ores/veins, chest seeds and loot, one subsystem at a time | Stage-specific exact comparisons; approximations explicitly reported |
| 7. Historical support | Additional Bedrock releases and eventually pre-1.18 generation | A fixture set and algorithm-revision mapping for each claimed release interval |

Phases 3 and 4 may proceed independently once the required primitives and fixtures exist. Exact structure viability can depend on terrain work from phase 6; publish candidate support earlier if necessary. Historical layered generation is a separate project.

For the first useful release, aim for validated modern Overworld biomes, slime chunks, and a small set of structure locations. Leave advanced capabilities explicitly unsupported until verified.

## Validation design

Use the actual game as the oracle. Existing seed tools are valuable cross-checks but can share algorithms and bugs. `locate` identifies a nearby result and may report an anchor different from your API; it is not an exhaustive list of structures in an area. Combine command observations with generated chunk/structure/block exports. A Bedrock save reader is test tooling, not necessarily a runtime library dependency.

Record executable version, world creation settings, experiments, seed bit pattern, dimension, generated area, coordinate convention, export method, and fixture checksum. Preserve fresh-world generation separately from upgraded worlds with blending or retrogen.

Cover zero, negative seeds, signed extremes, and paired seeds differing only above bits 31 and 47. This determines which seed bits affect each subsystem instead of assuming Java's lower-48-bit search model.

Include all coordinate quadrants, chunk/region boundaries, multiple elevations, biome boundaries, oceans, cave biomes, and distant coordinates. Compare climate values where obtainable, quart biomes, block biomes, structure chunks, viability, layouts, and blocks separately. For structures, inspect empty regions as well as known positives.

Test MT integer bounds, power-of-two bounds, inclusive ranges, floating-point rounding, skip behavior, and more than 624 outputs. Run meaningful fixtures on Windows and Linux, ideally GCC and Clang, to expose width and signed-arithmetic assumptions. Optimize short MT streams only after these checks pass.

Audit `quadbase`, seed translation, and 48-bit searches after the Bedrock algorithms are established. A region-mixing similarity alone does not validate Java's LCG-specific search reductions.

## Existing projects: useful leads and limits

- [Chunkbiomes](https://github.com/Nel-S/Chunkbiomes) is the closest architectural reference: C functions designed around Cubiomes, Bedrock MT, structure tables, and dispatch. Its README and source identify missing behavior. Its [license text](https://github.com/Nel-S/Chunkbiomes/blob/main/LICENSE) reserves rights in Chunkbase-derived code; it does not provide a straightforward blanket reuse grant. Resolve provenance before importing code; independently derived algorithms and fixtures are a practical route.
- [SeedFinder](https://github.com/zebedelu/SeedFinder) packages a derivative implementation and adds viability work. Its source is useful for investigating reported false positives, but wrapper behavior and API responses do not establish game correctness. Its README also contains inconsistent seed-space statements; use Mojang's signed-64-bit specification.
- [rbedrock](https://github.com/reedacartwright/rbedrock) provides RNG and Bedrock save-analysis references. Check applicable file licenses before reuse.
- [Mojang's Bedrock samples](https://github.com/Mojang/bedrock-samples) and [Microsoft creator documentation](https://github.com/MicrosoftDocs/minecraft-creator) provide official schemas/assets, not a complete vanilla engine implementation. Pin release tags or commits and record checksums when implementation starts; the research links above generally follow moving branches.

The largest remaining uncertainty is exact per-release behavior beyond region candidates: biome access, viability, all three dimensions' terrain details, feature seeding, strongholds, and chest RNG. The first implementation milestone should establish the fixture pipeline that can resolve those questions.
