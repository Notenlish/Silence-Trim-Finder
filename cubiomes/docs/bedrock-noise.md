# Bedrock 1.18.30 noise construction

> **Active 2026-11-21:** mixed ordinary/capped Nether chunk dispatch is implemented. Fresh GCC and optimized Zig builds pass all 26 tests. Read the first ACTIVE handoff in docs/bedrock-resume.md for the exact state and next work. Full support remains incomplete.

## Active checkpoint: nine-way builder validation

### Native biome-entry evidence, 2026-11-07

**Latest checkpoint, 2026-11-21:** `applyBedrockSurfaceChunkModel` now combines
explicit DEFAULT/SWAMP columns in native X-outer/Z-inner order, with metadata
Z*16+X and blocks (X*16+Z)*height+Y. Local MT and temporary output/results make
all 256 columns atomic. Unsupported known builders (including NONE) are rejected;
this does not yet discover provider contexts or the initial shared MT position.
Mixed-column layout/full-MT and late invalid/unsupported rollback fixtures pass.
Fresh GCC and optimized Zig builds each pass all 26 tests.

Frozen-ocean research has started only: vtable522ce78, setup32255c0,
column3225220. Setup constructs four then one octave using a single advanced
MT stream seeded by incoming r8d; exact seed provenance is pending. Column
temperature uses seaLevel as Y. Shape math is partly traced and unconditional
bounded(4), bounded(10) draws identified; scan/material/snow logic is pending.
See [the active handoff](bedrock-resume.md) for exact addresses, unknown
constants, scratch captures and continuation instructions. Older next-task
notes below are historical and may be superseded.

Further frozen trace: `tests/bedrock_frozen_surface_audit.py` preserves decoded
column/setup anchors, ten exact float constants and vtable slots. Ice-shape
scale is bits3f79ffff (just below .9765625). The descending pass exits at
bedrock, conditionally draws floats for material kinds0/5, draws bounded5 at
every other visited layer, and uses an inclusive snowCount<=bounded4+2 gate.
The complete decoded predicates, shape arithmetic and unresolved block globals
are recorded in the active handoff. These are static instruction observations;
no frozen implementation/game-parity claim follows from this audit.

Seeded frozen noise is now implemented separately as `BedrockFrozenSurfaceNoise`
and init/sample APIs (groups four/one octaves on a shared initialization stream).
Shared private initialization/kernel code preserves existing temperature fixtures.
Six independently generated NumPy state hashes and84 float samples pass in
`bedrock_native_blending`; fresh GCC/Zig both26/26 pass. Column/prepass and
world-seed-to-setup-seed integration remain pending. Block identity provenance
now traces packed_ice handle53fdf40/state53cfe08 and snow handle53fdc08/
state53d10c0; exact addresses and next work are in the active handoff.

Frozen explicit-input prepass is now implemented by
`applyBedrockFrozenSurfacePrepassModel`: shape, strict truncated bounds,
conditional float draws, every-layer bounded5, bedrock early exit and inclusive
snow count. Forty independent NumPy block/next-MT fixtures plus focused floor/
early-exit/full-MT/atomicity cases pass. Fresh GCC/Zig26/26 pass. Outer floor,
sampled temperature/noise and default tail composition remain the next work;
the API intentionally takes already-positioned builder-entry RNG.

Seeded frozen composition is now implemented by
`applyBedrockSeededFrozenSurfaceColumnModel`: outer floor draw/placement,
frozen prepass, then shared default thickness/material/sand path, all atomic.
Forty additional independent NumPy fixtures verify blocks/floor/thickness/nextMT
with an empty default scan to isolate stage ordering. NaN rollback preserves
blocks/RNG/result. Fresh GCC/Zig26/26 pass. Sampled wrapper and chunkdispatch
remain next; frozen shape temperature-at-sea must not replace default cold
metadata from its distinct position contract.

Sampled frozen composition is now implemented by
`applyBedrockSampledFrozenSurfaceColumnModel`, with explicit temperature
parameters, initialized fixed/frozen states and worldXZ. It evaluates shape
temperature at sea, uses exact native scales and samples second noise only when
needed. Thirty-six independent scaled-noise composition checks compare blocks,
fullMT/results; out-of-border rollback and retained default cold metadata pass.
Fresh GCC/Zig suites pass. Mixed frozen chunkdispatch and named block material
facts remain next; setup seed provenance and fullgameparity remain unresolved.

Mixed DEFAULT/SWAMP/FROZEN_OCEAN chunk composition is now available through
additive `applyBedrockSurfaceChunkWithFrozenModel` and explicit
`BedrockFrozenSurfaceChunkInput`. Existing APIs retain their prior scope.
Whole-chunk temporary output/results and localMT preserve atomicity; native
iteration/layouts retained. Controlled three-kind fixture checks hand-built
floor/block/fullMT expectations and final-column default/frozen errors, missing
frozen inputs and unsupported Mesa rollback. Fresh GCC/Zig26/26 pass.
Next audit packed_ice/snow material facts and setup seed provenance; no
independent fullgameparity or automatic provider integration claim.

Packed-ice named registry facts now supported: handle53fdf40, material20,
variant0/aboveGapFlag0. True constructor flag selects materialslot19+1 in
2e07080; expanded native material audit190checks passes. Snow22 was already
supported. Dense binder extension/property rollback tests pass; GCC/Zig26/26.
Setup seed chain now reaches `seed` map accessor2a4efe0:64-bit varianttag7
payload (elsezero), caller2b6b648 takeslow32 and forwards through309f110 to
builder setup. Caller context/map provenance and overrides remain unverified;
full trace and next addresses saved in resume notes.

Further seed provenance: caller configuration holder is setup object+250,
using an explicit supplied pointer, loaded config, or settings-constructed
fallback. Constructor2a48b70 stores incoming settings first64-bit field using
base-map seed setter2a4f150/tag7. Accessor overrides map+590 overbase+550;
existingwrongtyped override returnszero without basefallback. Added audit anchors
for these paths; loadedworld and ultimate settings seed source still pending.
No production seed derivation changed; frozen initializer still takes explicit
native setup seed. Detailed evidence and scratch captures are in resume notes.

Both mixed chunk APIs now implement NONE as floor-only absence of a component:
one raw floor draw, no builder/default draws; thickness/sandDraws0. Native
NULLcomponent branch324530b verified. Four-kind controlled chunk/fullMT fixture
passes with NULL facts for NONE, preserving fullchunk error atomicity. GCC/Zig
26/26 pass. This is distinct from biomelegacy flag32452e5.
Persisted seed evidence now traces2a4d120 RandomSeed NBTLong/tag4 tobase-map
seed setter. StorageVersion<9 signextendslow32; >=9 preserves64-bit. Missing/
wrongtyped seed becomeszero. Configuration assignment transfers both maps;
actual loadedworld storage virtual wiring and overrides still need proof.
Frozen audit132anchors passes; full details/next candidates in resume notes.

Endsurfacecolumn andseeded APIs now implement32259d0's fullheight two-stone
replacement perkind0reset, preservingcounter overothermaterials. No defaulttail
orbuilderRNG; seededouterfloorconsumesonerawdraw. Handfixtures/20seededfullMT/
rollback cases pass; freshGCC/Zig26/26. Replacementglobal53cfeb8 identitytraces
toend_stone/handle53fdd40. Namedmaterialfacts andchunkdispatch pending; see
activehandoff andnewbedrock_end_surface_audit.py forprovenanceandlimits.

End registry/chunk follow-up: named end_stone facts now bind handle53fdd40,
material3/variant0/flag0 from audited caller material-slot3 chain. Dense binder
test includes end_stone. `applyBedrockEndSurfaceChunkModel` runs all256 End
columns via shared chunk transaction/layout/order code; controlled hand-built
blocks/fullMT/results, in-place output and final-column rollback pass. Fresh
GCC/Zig26/26 pass; End native audit38anchors/twovtables passes. Existing mixed
APIs still reject End. Next Nether setup3224a60/column3224cc0/vtable522ce90.

Explicit Nether builder column now implemented by
`applyBedrockNetherSurfaceColumnModel` with five explicit state tokens and
already sampled legacy noises. Three unconditional float draws select soul/
gravel flags and thickness; air-type resets, netherrack-only replacement,
persistent top/filler choices and lava fallback match decoded native flow.
Independent NumPy180 block/nextMT fixtures plus alias/error checks pass; fresh
GCC/Zig26/26. Native audit41anchors/5constants/twovtables passes. Legacy
MT-Perlin initialization/sampling, soul-sand facts and Nether driver floor/
ceiling/seeded/chunk composition remain open; active handoff records captures
and exact next addresses. No fullgameparity claim.

Legacy Nether surface noise initialization is now implemented separately as
`BedrockNetherSurfaceNoise`/init API: oneMT stream discards40 Perlinrecords,
then constructs4 with orderedXYZ offsets and shrinking-bound permutations.
Six independent NumPy state hashes pass (oracle constructsall44); existing
fixedtemperature/frozen state fixtures unchanged. Fresh GCC/Zig26/26 pass;
expandednativeaudit72anchors/8constants/twovtables passes. Sampler pending:
304eeb0/304f860 andoctave304ff60; legacy floor and floatinterpolation ordering
mustbe preserved. Captures and exactnextwork areinactivehandoff.

Legacy four-octave sampler now implemented by
`sampleBedrockNetherSurfaceNoiseModel`: standardfloor, orderedfloatfade/dots,
X/Y/Z interpolation, point/frequency sum withhalvingfrequency andnonormalization.
Shared scalarhelpers reusedonlyafter confirmingnativefloatgradients. Independent
NumPy354 exact-bit fixtures coverseededges/latticeboundaries/largecoordinates;
fresh GCC/Zig26/26 pass. Nativeaudit93anchors plus16gradienttriples passes.
Sampled Nether column wrapper anddriverintegration remainnext; fullparityunproven.

Sampled Nether column wrapper now connects (X,Z,0)/(X,109,Z) legacy samples to
the positioned explicit pass. Thirty-six independent sample-pair composition
checks compare blocks/fullMT/thickness; integer-border rollback passes. Named
soul_sand facts material15/flag0 now verified through constructor2ce2450 and
dense binding tested. Fresh GCC/Zig26/26 pass; native audit101anchors passes.
Next actual Nether driver floor/ceiling/order/sharedMT tracing before chunk
composition; Overworld driver assumptions are not established for Nether.

Driver correction: End3248a40 placesno outerfloor and consumesno per-column
RNG withEndbuilder. EndchunkAPI corrected (floorStateargumentremoved, allresult
fields0/RNGunchanged). FloorthenEndutility renamed explicitly; oldernativeEnd
floorclaims superseded. Nether3240800 hasrawfloor2..5, bounded5roof1..5, then
builder3floats; Xouter/Zinner. Nativeaudits49End/116Nether anchors pass, fresh
GCC/Zig26/26. Netherinitialseed X*0x9939f508-Z*0x0ea9a42b precedes terrain
callback, so entryMTposition stillunproven. Exactdriveraddresses/captures and
nextcompositiontask savedinresume. Fullsupport/gameparityremainincomplete.

Positioned ordinary Nether pipeline now available: explicit/sample-seeded
column APIs place floor2..5, roof1..5, then consume builder3floats. Distinct
result records both bedrock depths/thickness. All256-column Nether chunk API
retains native order/layout and wholechunk atomicity. Requires explicit grid/
metadata/entryMT; capped biome dispatch and seed-to-entryMT remain separate.
Independent NumPy180 seeded block/RNG fixtures,36 sampled composition checks,
overlap/fullMT and controlled chunk alias/lateerror cases pass; GCC/Zig26/26.
Current contracts, unresolved terrain callback/grid provenance and capped
constructor candidates are recorded in the active handoff.

Capped transition/material pass implemented with explicit selected state tokens:
two MTfloatdepths, bottom-up solid transitions, direction/clipped range painting,
sea-band patches and exactdefaultstone/water replacement. Solid predicate excludes
only defaultair/water/lava tokens; materialKind is irrelevant. NumPy80fixtures
includingnegative depths plus alias/errorrollback pass; freshGCC/Zig26/26.
Finalcappedvtable520ba60/setup309b4f0/column309b680 confirmed; newnativeaudit
50anchors/fourvtableslots passes. Candidate material-noise init/selection,
sampled wrapper andmixedNetherdispatch remainpending; addressesinactivehandoff.

Capped one-octave init/sample andmaterial selector now implemented. Each
candidate has independent MT seed (floorlistseed++, thenceilinglist); patch
usesoriginalseed. Empty/singleton/baseline-1firststrictmax semantics preserved.
Sampled capped wrapper resolvesexplicitmaterialsets withnative coordinate
scales andpatchflag, thenrunstransitionpass atomically. Sixindependentstate
hashes/42pointbits/12selection+composition cases pass; oldNetherfixturesremain.
FreshGCC/Zig26/26 andcappednativeaudit75anchors pass. Nextdrivercomposition,
mixeddispatch andinstalledassetcandidate-order/bindingprovenance; fullparityopen.

2026-11-20 waterlily registry facts added: handle53fdd10/materialkind9/flag0.
Constructor chain2c84e35 ->2ce82e0 ->2ea5f20 uses material slot9 at2ea5f5a,
passedr9 toparent2d75f60. Nativeaudit86anchors passes; strictdefault{} state
facts tested plus unknownpropertyatomicity. Fresh GCC/Zig26/26. Next mixed
default/swamp chunkdispatch; explicit upperstatebinding still caller-owned.

2026-11-20 sampled swamp: sampleBedrockSwampSurfaceNoiseModel uses fixedrecord4
XZ*.25, sampled column wrapper feeds seeded composition. Upperglobal53d0520
proved minecraft:waterlily via hash714ab5 ->constructor2c84e2e ->handle53fdd10
->defaultstate2c6e202. Nativeaudit82anchors passes. Six independent floatbits
and sampled composition/RNG cases pass; fresh GCC/Zig26/26. Named registry
facts/binding and chunkdispatch still open; upperstate explicit until supported.

2026-11-20 seeded swamp composition: applyBedrockSeededSwampSurfaceColumnModel
joins floor placement -> explicit-noise pre-pass -> default float/sand draws
and replacement using shared private implementation with default wrapper.
Atomic output/RNG/result. Tests verify floor-before-scan and exact MTstate;
GCC/Zig26/26 pass. Upper named binding/noise wrapper/chunkdispatch still open.

2026-11-20 swamp pre-pass implemented as applyBedrockSwampSurfacePrepassModel:
exactkind0 scan/noise>0/sea-1/nonwater branch, water and optionalupperstate
whennoise<.12, no RNG, atomic output and alias support. Upper token explicit;
name provenance remains open. Nativehandle53fdd10 assigned2c84f2f/36 after
2d57cf0 constructor. Fresh GCC/Zig26/26. Next seeded swamp composition with
driverfloor before pre-pass/default draws; pre-pass alone is not fullbuilder.

2026-11-20 swamp transcription: vtable522cec0 setup32257f0 builds fixed
seed2345/oneoctave3050290, column32258c0 samples30504a0 atXZ*.25. Noise>0
enables downward scan that native explicitly terminates on materialkind0;
do not substitute Java first-nonair behavior. Hitsea-1/nonwater=>water, and
noise<.12 adds state53d0520 above. Always tailsdefault309bd50; no pre-pass RNG.
Upperstate identity and kind0/context interpretation still need verification.
Driverfloor precedes this pre-pass, default floatdraw follows. Full decoded
sites/next implementation steps saved in active resume. Builderaudit75passes.

2026-11-20 asset masks: getBedrockSurfaceAssetComponentsModel nowlooks up84
installed definitions' proved schema contributions. Exporter/manifests support
--check; all84rows/hashes verify. Counts70ordinary/2capped/2frozen/6Mesa/
2swamp/1End/1none. Controlledfixture resolvesplainsDEFAULT before applying.
Fresh GCC/Zig26/26 pass. Later registry/custom changes remain separate; immediate
key candidate scan is not exhaustive writer proof. Next specializedbuilders.

2026-11-20 all surface asset hooks: ordinary3273520 creates DataDrivenBiomeSurface
via326ed30; Mesa3273040 creates data/commonflag/Mesa attributes; Nether325d860
and End325da80 insert their selection flags; capped3272c80 gets/emplaces
CappedSurfaceAttributes via326f940. Data326ed30 absent branch326ed61/ed72
proves actual creation, while existing state is retained. Native builder audit
62anchors passes. Asset contributions now mapped; final registry after native
setup/overrides still needs audit. Full callback table saved in active resume.

2026-11-20 asset initialization: swamp schema325d0b0 installs pre-parse hook
522aa80 ->32732e0 ->325d250; frozen schema325d300 installs522ab10 ->3273190
->325d4a0. Hooks prepare shared data via326ed30/3268720 then insert missing
flagaf74f6ba/2bd0e1ea via d68eb0. Post hooks only check/look up state. Remaining
shared-data creation internals and other asset hooks still need inspection.
Active resume table maps all seven asset names to schema registrations.
Builder audit50anchors/6names/2asset slots passes; no C changes this step.

2026-11-20 builder resolution implemented from explicit component mask:
default1, swamp/frozen/Mesa2 withdata prerequisite, Nether/capped/End1,
native registration order preserved. Mesa gate direct version comparison
accepts>=1.18.0/wildcard, rejectsflag70, ignoresinputflag68 (no context fallback).
1.18.30 selects32530d0/vtable522cd48; older3253210/522cc70. APIs
resolveBedrockSurfaceBuilderModel/getBedrockMesaBuilderVersionModel tested;
fresh GCC/Zig26/26 pass, builderaudit38anchors/6names. Asset-to-ECS mapping
and specialized column implementations still missing. See active resume table.

2026-11-20 builder inventory: keyba1c1080 is MesaSurfaceAttributes (descriptor
3262f80/name43db7b0). Registration321e0f0 appends32529c0,3252ae0,3252c00,
3252d20,3252e40,3252fb0 in order, then version-gates32530d0 vs3253210 for
Mesa variants. Exact gate interpretation still needs verification. Ordered
callbacks/predicates/vtables saved as a table in the active resume checkpoint.
Builder audit27 instruction anchors plus Mesa type name passes. No C changes.

2026-11-20 builder selection: selectBedrockSurfaceBuilderModel nowmodels
2fb5bc0 firsthighestpositiveuint32score anddifferentidentitytiediagnostics,
withcaller-resolvedstablepriorities. TestsGCC/Zig26/26. New surface_builder_audit
passes18anchors. Specialcandidate325f1f0 score2 requires BOTH data-driven
surfacekeycc1bb777 AND unknownkeyba1c1080 via3271e20; defaultscore1 needs
onlycc1bb777. Nextidentifysecondcomponentandallregistrationorder/candidates.
No automaticbuilderselectionor specializedbuilderparity claimed yet.

2026-11-20 surface context integration/correction: default driver temperature
XYZ.Y = fullint32chunk+64 minusdimensionminY (3245114/5125/5132), independent
of height-map scan cap. Fresh chunk ctor stores minY at+64, so normallyY0.
Sea uses signed16(worldsea-minY). New configureBedrockSurfaceColumnTemperatureModel
setscold/sea atomically from named sampling; terrain->surface fixture uses it
for256plainscolumns with unchanged hashes. GCC/Zig26/26 and nativeaudit63
anchors pass. General biome-temperature altitude queries remain supported.

2026-11-20 named vanilla temperature: getBedrockBiomeTemperatureParametersModel
combines84 asset temperatures and decoded two-ocean modifier setup;
sampleBedrockVanillaBiomeTemperatureModel connects names to fixed noise and
temperature/cold arithmetic. Scope excludes custom/persisted registry overrides.
Setup callers313415c/31d5f28 confirmed; different surrounding setup orders.
Tests cover named metadata and30 integration cases. GCC/Zig26/26; audit53
anchors/3names/5slots passes. Next surface context cold integration (native
relative Y/sea basis), preserve specialized builder distinction. See resume.

2026-11-20 base temperature lookup implemented: getBedrockBiomeBaseTemperatureModel
uses84 explicit installed asset floatbits (generated table and per-file manifest).
No custom-pack/persisted override/default fallback claims. Capture linkage now
proved: float ctor2fd34fb setsrdi=schema+1f0;2fd351a clones supplied callable;
2fd351c stores to[rdi+38]=schema+228.10207a0 uses it for float setter dispatch.
Metadata audit51anchors/3names/5slots passes. Fresh GCC/Zig26/26 both pass.
Next frozen modifier lifecycle and surface-context integration; see resume.

2026-11-20 concrete schema: climate constructor3279c90 installs522a118;
virtual30=1021b10. Matches JSON members then applies registered handler
virtual18 in schema field order. Float field wrapper51d3998 virtual18=1020640
delegates to typed float schema51d31b8 virtual18=1020a80 ->virtual30=10207a0.
Float apply converts JSON then invokes optional schema+228 setter virtual10.
Next prove setter capture installation at+228 and missing-value handler semantics.
Metadata audit44 anchors/3 names/5 slots passes; full handoff in resume doc.

2026-11-20 loader dispatch: dependency queue2fb5f40 ->virtual10 at2fb6145,
vtable51d4510/slot51d4520 ->leaf2fc7d30 ->2fb3190. Resolves biome, prepares
definition, obtains schema via owner virtual68; gate2fb6460 precedes apply
2fb62d0. Apply invokes schema virtual30 at2fb63c7, then1024e20 missing-field
pass. That pass skips callbacks for set presence bits; invokes virtual28
callbacks for unset fields. Exact defaults/overrides still unproven. Metadata
audit now37 anchors and2 virtual slots; active resume retains next steps.

2026-11-20 temperature setter located: schema2fa5020 constructs callback via
2fbb530 at2fa5082. Constructor installs vtable51d5310; slot10 at51d5320 is
leaf thunk2fc94f0 (addrcx,8; tailjmp2fa5650). Setter2fa5650 writes incoming
float to registered field2fa56a2 AND biome+30 at2fa56c8. It reloads input after
the callback, preserving native ordering. Metadata audit now passes26 anchors,
3 names and setter slot. Actual loader dispatch/default/override precedence
still needs tracing (candidate2fb09d0 ->2fb5f40); this callback chain alone
does not prove all initialization lifecycle behavior.

2026-11-20 metadata audit: tests/bedrock_temperature_metadata_audit.py passes
17 decoded instruction anchors and3 names on pinned PE. Inspection325c3f0
shows schema/component field registration through2fa5020 with getter3268290,
not a proved setter of biome+30. Actual climate application and precedence
remain unresolved. Narrow direct disp8+30 scalar store searches in nearby
code are insufficient to rule out SIMD copies, adjusted pointers or inlining.

2026-11-20 native modifier wiring: 2fb8c50's key42350ecf belongs to
NoiseBasedTemperatureAttributes (descriptor2fc6e10, name43c2db0). Setup
321ea50 resolves literal frozen_ocean/deep_frozen_ocean and writes DWORD0
to their components at321fafb/321fb66 through3260ee0. Temperature2fa1be6
enables frozen noise on component value0. This proves those assignments;
exhaustive absence of other assignments is not yet audited. Climate component
keyd773c25d is separate (32-byte records). 326e240 is a lookup, not an update;
next inspect callback registration325c3f0 using getter wrapper3268290.
Full sites and reproduction context saved in active resume checkpoint.

2026-11-20 climate metadata research: all 84 installed definition biome assets
explicitly carry minecraft:climate.temperature. Factual per-file hashes/float
bits/surface component inventory saved in tests/bedrock_temperature_assets_manifest.json,
reproduced by bedrock_temperature_assets_probe.py. Native climate parser
2fa6100 writes temperature to component+0, called325c7f9 after registry lookup
326e4c0. Application to biome+30 and frozen-modifier wiring remain unproven;
do not infer them from asset surface names. Active resume checkpoint retains
native sites and the next tracing step.

2026-11-20 integrated temperature: sampleBedrockBiomeTemperatureModel now uses
fixed state with integer X/Z -> float32 -> native scales .05/.2/.09/.125,
conditional third modifier sample and conditional altitude sample, then existing
temperature arithmetic. Base temperature/frozen-modifier still explicit inputs;
no automatic registry/biome lookup. Independent integrated oracle covers 1500
bit-exact temperature/cold cases. Fresh GCC and optimized Zig 26/26 pass.
See active resume handoff for native call sites and next metadata research.

2026-11-20: implemented 30504a0 float simplex model after verifying constants
and runtime gradient vector initializer 6fac30 -> 2c5d460. Public experimental
API `sampleBedrockBiomeTemperatureNoiseModel` selects fixed altitude/modifierA/
modifierB octave records. It deliberately ignores offsets and constructor
normalization, decrements nonpositive exact integers during fastfloor, and
preserves native float operation ordering. 1275 independent NumPy float-bit
fixtures pass on GCC; see the active resume checkpoint for build status and
remaining integration. New read-only temperature_simplex_audit checks constant
bits and reconstructs gradient data without executing the client.

Resume checkpoint (2026-11-17): user requested a pause. Partial float simplex
sampler research for RVA 30504a0..3050854, exact operation-order observations,
unverified constants, and the static disassembly reproduction command are saved
in `bedrock-resume.md` under "Active handoff: paused during float simplex
research". No sampler code has been added yet; the fixed temperature noise state
is the latest implemented step. Treat the partial sampler notes as hypotheses
until the complete function and an independent float32 oracle are checked.

**Fixed temperature noise state, 2026-11-17:** actualbiomebaseconstructor
2fa0b90 initializesaltitude1234x1, modifierA3456x3, modifierB2345x1 viaMT.
Added5recordstateinitializer withreverseX/Zfloatoffsetdrawsand256shuffle
draws. IndependentNumPyfullstatehashmatches; freshGCC/Zig26/26, surfaceaudit
92anchors passes. Native30504a0 float simplexkernel remainsnext; don'treuse
Java doublekernel. Newestresumehasinitializer/layoutdetails andremainingwork.

**Temperature arithmetic, 2026-11-17:** addedgetBedrockSurfaceTemperatureModel
for2fa1b90 type0modifier/altitudefloat32sequence anddefaultcold<.15.300NumPy
fixturespass; freshGCC/Zig26/26, surfaceaudit78anchors+6constantchecks pass.
Inputsremainexplicit; simplex2Dsampler30504a0 noiseinitialization andbiomebase
temperaturediscoverystillopen. Newestresumehasexactscales/coordinatebasis.

**Lower bound/empty scans, 2026-11-17:** addedgetBedrockSurfaceLowerBoundModel
foroptionalproviderheight: signed16(height-8)-minY, absent0. Fixedcolumnmodel
toacceptnativeemptyscans(start<=lower), includingnegativecaps, whileretaining
nonemptybufferboundschecks. Seededemptyscanfloor/twodrawsverified; terrainuses
fallback0withoutchanginghashes. FreshGCC/Zig26/26, surfaceaudit65anchorspass.
Provider/cold/steep discoveryandfullparity remainopen; newestresumehasdetails.

**Generated map implemented, 2026-11-17:** buildBedrockSurfaceHeightMapModel
models3355d90 zero-initializedsigned16max(worldY+1) fornonair. NegativeworldY
doesn'traisezerobaseline; fluidsqualify. Terrainfixture nowbuildsmapandderives
scancaps, unchangedhashes. FreshGCC/Zig26/26 andsurfaceaudit53anchorspass;
fullMTproofstillfalse. Newestresumehaswriteaddresses andnextmetadatawork.

**Heightmap producer path, 2026-11-17:** 3245390 allocates256entryuint16
vector andpassesitasgenerator198 arg8, then2b0dc70 installsatchunk+cb0 before
surfaces. Driver3244f90 passesmapwithchunk+64 minYorigin intocontext+38 view.
Surfaceaudit41anchors passes; nexttrace3355d90/3353fc0 entrywrites. Mapmeaning
andpre-surfaceMT remainunproven; newestresumehasownership/argumentdetails.

**Surface scan cap, 2026-11-17:** addedgetBedrockSurfaceScanStartModel for
309c880 heightmapview: min(height-1,signextend16(map[z*16+x]-origin)). Empty
viewusesheight-1; negativecapsvalid.1280independentmodulocases andfreshGCC/
Zig26/26 pass. SurfaceRNGaudit27anchorsincludescapdataflow; fullMTconsumption
stillunproven. Nexttracebuildercontext+38 viewproduction; newestresumehasdetails.

**Decoded height settings, 2026-11-17:** resolveBedrockOverworldHeightsModel
handlesparsedversion/template/prid fallbacks andeffective-modebounds. Valid
ordinaryparsepreservespriorwildcardflag; malformedparseclearsit. Freshparser
remainsdistinct. Terrainpipelineusesresolver; freshGCC/Zig26/26 andnative279
anchors pass. ActualNBT/preset/providerdiscovery remainsopen; newestresumehas
inputcontracts andremainingfullsupportscope.

**baseGameVersion parser implemented, 2026-11-17:** freshwrapper1c5b2f0
STRIPS prerelease/build metadata aftervalidatingtext. Addedparsermodel with
status0/1/2, optionalcomponents,wildcard andCRT-toWORDconversion.760regex/
CRTfixtures pass; acceptancecheckedagainststorednativepattern. Terrainpipeline
parses1.18.30; freshGCC/Zig26/26, nativeaudit274anchors pass. Context/template
selection remainsnext; firstresumeentryrecordsnormalizationevidence.

**Fullmatch/conversion, 2026-11-17:** befb43 requiresmatchlength=inputlength;
import408e0b0 isMicrosoftatoi, convertedAX storedforcomponents. Positiveoverflow
saturatesINT_MAX per [Microsoft CRT](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/atoi-atoi-l-wtoi-wtoi-l?view=msvc-170), thenWORDtruncation.
Suffixesrequiremajor.minor.patch; statusesfull0/partial1/invalid2. Audit267anchors
plusdata pass. Newestresumeentryspecifiesfreshparserimplementation/fixturework.

**Version grammar, 2026-11-17:** bef790 usesregex42bffa0 (234bytesource)
allowingoptionalminor/patch andspecialcasesonecharacter '*'. Flag68 success/
failurewritesverified. Don'tassumestrictthreecomponentgrammar orfullmatch/
overflowsemanticsbeforetracingconversion. Audit256anchors pluspointer/data
passes; exactevidence/nextwork innewestresumeentry.

**Persisted compound-load link, 2026-11-17:** 2ab2230->2aadfc0->2aad7e0->
2aad1e0 forwardssettingsdestination. Format1 calls2a4ba90; >=2 decoder1c67400
then2a4d120 at2aad66a. Thisconnects inspectedbackendcompoundbranch toversion
loader andmodecap. Audit245anchors pluspointer/data pass. Header/defaultformat
andotherbackendroutes remainunproven; newestresumehasexactchain.

**Move/backend correction, 2026-11-17:** 2a49990 clearsownedsourcefields,
so plaincopydescription isincorrect; contexthelper2a49f50 reconstructsversions
andpreservesflags. Backendvtable5179568 slot10=2ab2230 forwardssettingsr9
to2aadfc0. Nexttraceparsinglinkto2a4d120. Audit230anchors plusfivepointer/data
passes; firstresumeentryhasexactconstructionpath andownershiplimits.

**Record initialization, 2026-11-17:** 2a50cc0 installssettingscopy via
2a5f3e0->2a49990 andrecordmove2a52540 (+270pointer). Persisted2a52e50 passes
defaultstacksettings tobackingobjectvirtual10 thenheapcopiesresult. Backend
target/linkto2a4d120 notyetproven. Audit218anchors pluspointer/data passes;
newestresumehasexactaddresses andnextconstructor/backendwork.

**Concrete store source, 2026-11-17:** parent+40 vtable5007440 slot1b8
targetcf2d10 returnsfull+db8 pointer. Factoryd5f1c0->2a50a10 installsstore
vtable51764c8. Getter80=2a51c00 loadskeyoncachemiss thenreturnsrecord+270.
Audit204anchors plusfourpointer/data checks passes; newestresumehasconstruction
andnext2a50cc0/2a52e50 investigation. Earlieradjacenttableguess5003cb0 discarded.

**Version source chain, 2026-11-17:** d182a6 invokesreturnedinterface+80,
keyconfig+500, yieldingversioncontextobjectr15. Interfacecomesfromparent+40
slot1b8; earlierreturnedslot8 consumestemporarysettings. Concreteimplementation
andcopy/mutationsemantics unproven. Audit187anchors plusdata passes; exact
chainandparentconstructor nextstepsinnewestresumeentry.

**Config writeback, 2026-11-17:** d17fe0 writesselectedversion fromaccessor
2a5de10 (d18308) intoparent+2a8/nestedinput+290 (d18326/32d), usingwildcard
whenflag68/70bothzero. Sourcecontextobjectreturnedbyindirectcalld182a6;
targetstillunresolved. Audit176anchors plusdata passes. Newestresumehasdetails.

**Selected-version predicate, 2026-11-17:** implemented
getBedrockModernHeightPredicateModel with explicit BedrockHeightVersionModel.
Nativeflag70 rejects, uninitialized fallsbackwildcard, wildcard accepts;
ordinaryversion mustbe>=1.18.0 withthresholdprereleaseexcluded. Context and
stringparsing remainexplicit. Terrain/finalvolume integration nowusesselected
1.18.30 metadata. Fresh GCC/Zig26/26 pass; newestresume hasfulltestscope.

**Post-load callback boundary, 2026-11-17:** 2ab3e70 traversesindexed176byte
settingsrecords anddispatches typedsetters. Boolsetter2ab2990 maycallrecord+a8
virtualslot10, so scopeddataflowdoesnotprove absenceofindirectversionwrites.
Audit166anchors plusdata passes; newestresumeentryrecordsdetails andnextwork.

**Loader ordering, 2026-11-17:** 2a4d120 callscontextloader2a5dea0 at2a4e362
before modecap2a50870 at2a4e36a. ThusB updatefollowstemplate/baseGameVersion
loading inthispath. Nextcall2a50850 gates2ab3e70(settings+1a0) onpridpresence;
nested effectsnotaudited. Audit155anchors plusdata passes. See newestresume.

**Mode cap/template flag, 2026-11-17:** context+190 is isFromWorldTemplate
(key43ac5c0); absent key plus nonzero prid sets it true. Settingssetter2a50870
updates candidateB atsettings+120 to1.17.40 (global53dc1e0) for mode0,
wildcard fornonzero mode. Context startssettings+8; settings+190 isB+70,
notcontext+190. Audit145anchors plusdata pass. Next inspectcaller2a4e36a
ordering; latestresumeentry retains exactevidence andlimitations.

**Missing-version compatibility, 2026-11-17:** initializer2588b0 constructs
global53dc8c0 as1.13.0. Context+10 recordsnonzero16byteparsed 'prid'
(key43ac5b4, parse2a5df75, store2a5df9f). WithmissingbaseGameVersion and
+190true, nonzeroprid chooses1.13.0, zeroprid wildcard. +190false leavesA.
Audit129anchors plusdata checks pass; context+190/candidateB setters remain
unresolved. Do not inferordinaryworlddefault fromthesespecificpaths.

**baseGameVersion, 2026-11-17:** key43ac310 isreadby2a5dea0 intocontext+a0
throughparser1c5b2f0. Missingkeybranch2a5e317 usescontext+190/+10 tochoose
global53dc8c0 orwildcard4c5d060. Settingsmove2a4a010->2a4a420 preservesboth
versioncandidates. Audit114anchors pluskey/sentineldata passes; next resolve
53dc8c0 initialization andflagsemantics. Exactdetailsinnewestresumeentry.

**Context constructor paths, 2026-11-17:** default2a5dd00 suppliesemptyversion
andboolean0/0 to2a5dd60; contextselectswildcardB. Suppliedconstructor2a48b70
takesversioninput+290, booleans+84/+85, initializescontextoutput+8. Inputtype
andserializationname unresolved. Audit100anchors pluswildcarddata pass; next
trace2a4a010 andinputsetters. Newestresumeentry hascaller/branchaddresses.

**Wildcard fallback, 2026-11-17:** storedversion4c5d060 displays '*', has
components0/0/0 andflags+68/+69/+70=1/1/0. Treat it as a sentinel, not ordinary
version0.0.0. Predicate2b80b23/27 brancheswildcard totrue2b80b4f, subject to
earlier rejection checks. Audit nowpasses88anchors plus storeddata checks.
Worldcontext selection/runtimewrite audit remainsopen; latestresume hasdetails.

**Version-context evidence, 2026-11-17:** accessor2a5de10 selects candidates
context+a0/+118 via+68/+69/+70 flags, equalitybf07b0 andless-thanbf03e0.
Constructor2a5dd60 copies suppliedversion into+a0 andglobal4c5d060 into+118.
bf0900 formats the version string at+48; it is NOT a flag updater. Audit now
passes81anchors. Fallback initialization/flag semantics remain unresolved;
see first resume entry. No production code changed after GCC/Zig26/26.

**Final-volume/version-threshold checkpoint, 2026-11-14:** controlled full
terrain/surface fixture transfers into explicit -64..320 bounds, retaining
upper64air; independent final hash48e5f28be18c0934. Fresh GCC/Zig26/26 each.
Threshold53dc270 is initialized to (1,18,0):258530 calls1c5afb0 withr8d18,
r9d0; constructor hardcodesmajor1, writesminor/patch+2/+4. Audit64anchors
passes. Versioncontext/flag semantics and ordinarydefault selection remain
unresolved; see newest resume entry for exact addresses and next inspections.

**Transfer validation update, 2026-11-14:** testVolumeTransfer now verifies
384-height initialized-volume preservation, 16-block boundary counts, in-place
initial/output aliasing and atomic invalid-input handling. Fresh GCC/Zig builds
and 26/26 suites each pass. The older unbuilt status below is superseded.

**Latest stopping point, 2026-11-14:** paused for later continuation at the
user's request. See the first active handoff in bedrock-resume.md. Newly saved
transferBedrockGeneratedVolumeModel copies the counted generated bottom slices
into explicit initialized dimension contents, preserving remaining slices.
It is UNBUILT/UNTESTED; previous GCC/Zig 26/26 runs apply to the preceding
height-selection checkpoint. Resume with transfer tests and fresh builds.
Height selection and initial contents remain caller inputs; no automatic
modern-default or full-world parity claim follows from this helper.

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
later. The authoritative handoff is [docs/bedrock-resume.md](bedrock-resume.md),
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


**Material-state binding, 2026-11-14.** bindBedrockSurfaceMaterialsModel
joins explicit asset parameters with caller state registry by exact name and
canonical JSON properties; returns five state tokens/depth atomically.
Missing/conflicting mappings fail explicitly; token0 is valid. Plains/beach
and variant/duplicate/error tests pass; fresh GCC/Zig26/26. Automatic native
registry facts and material slot proof remain open; RNG/provider audit still
scoped as documented, with no new zero-consumption claim.

**Pre-surface RNG audit, 2026-11-14.**17decodedanchors pass in new
bedrock_surface_rng_audit.py.3355d90's surfaceMTarg5 isonlyforwarded as
3353fc0arg6(currentrsp88),neverreadbythatcallee. Aquifer modernslot170
=3354b10. Biomegetter3356b10 returnsgen+c20; defaultproviderwrap3359630
vtable5241188 virtual8=324f6c0. Nestedprovider/helperdrawconsumption remains
unproven, explicit auditoutputfalse. Full surface-entry parity notclaimed.

**Surface MT stream, 2026-11-14.**32454d4/4dc/4e3 seedinnerMT at+a1830
withwrapped chunkX*341872712+chunkZ*132899541. Wrapper+a1810 ownsinner+20,
vtable501ce60:virtual28 ef79f0 rawword*2^-32double->float;virtual8 ef7aa0
rawword%bound. Added seedinitializer and positioned-stream floor/thickness/
columnwrapper;256NumPyfixtures+next4words match, freshGCC/Zig26/26.
Earlierchunkcallbacks32455d7/55ea/56b8 may consume sharedstream; initialseed
isNOTyetprovenfirstsurfaceentry. Next auditvirtual198 modern3355d90 and
registry/providerintegration. Fullsurface/worldgenparity remainsopen.

**Surface material assets, 2026-11-14.** Installed data/definitions/biomes
contains84JSONs;70explicit surface_parameters records exported to immutable
table and getBedrockSurfaceParametersModel. Material order top/mid/sea_floor/
foundation/sea, all default states,13names. Exporter --check verifies table
and84SHA256manifest;freshGCC/Zig26/26. Native2fc0cd0 initializesemptyrecords,
notgrass/dirtdefaults. top_material43c2560 usesMOVSDrefs2fa6be2/2fa8396;
schemawrapper/adapterpathsstillneed field-offsetproof. No complete surface
generation claim; facts/RNG/providerintegration andotherbuilders remainopen.

**Surface column implementation, 2026-11-14.** Added
applyBedrockSurfaceColumnModel for309c880, taking registry facts, five material
states/depth, ordered interval adjustments, provider-capped scan bounds and
explicit bounded4 draws. Includes steep overrides, freezing, sand continuation,
above-gap updates, air/reference tracking and native signed32 wrapping.
Independent256full-column fixtures exercise branches and draw counts; aliasing,
atomic errors andY999/INT32_MAX+1 continuation tested. Fresh GCC/Zig26/26.
Vanilla material/fact discovery, seeded RNG/provider and other builders/floor
remain open; this explicit model does not establish full surface parity.

**Surface loop transcription,2026-11-14:**309c880 branch/stackmap savedin
newestresumeentry. Materialpack2fa6340=5pointers+intdepth(+28), not6pointers.
Onlystoneobject53fd928 getsreplacement;airresetslayerstate;waterhandle
53fd9a8 replacedwithfluid;materialkinds5/19/20 trackreference. Ordered
inclusiveadjustments override nonnullfields. Optionalabove-gapupdates and
sandbounded4/sandstonecontinuation mustbeimplemented. ExplicitproviderY/
registryfactsstillneeded. Researchonly;fullsurfaceimplementationopen.

**Default surface method found,2026-11-14:**32529c0 registers8bytebuilder
vtable522cea8 withpriority325ef10(component3271400present=>1). Setup309ba70
getsDataDrivenBiomeSurface via3051680(hashcc1bb777),jumps309cdb0.
Column309bab0 isleafthunk->309bd50. Params5x70materialrecords+field230,
fallback2fc0cd0. Actualblockloop309c880 called309c250; thicknessnative
309c1cd..309c1f8=trunc(noise*float1/3+randomFloat*.25+3). Specialized
vtable522cc70/column3469af0 separatelyregistered3253210,priority325f1f0.
Nexttranscribedefaultreplacementloop/context. Fullsurfaceparitystillopen.

**Surface component priority,2026-11-14:** type-name43c2f20 identifies
SurfaceBuilderComponent(hash98c39699). Biome2b6a240->309f110->30aa6d0
calls2fb5bc0 overbiome+26a0vector16byte{candidate,priorityCallback}.
Firsthighestpositiveuint32scorewins;tiesotherpointerslogwarning43c20f0.
Virtual8 setup30aa813;virtual10 column3245318. Notacompositerulelist.
Actualselectedbuildervtableunresolved;nextJSONsurface_parameters43d4cd8
ref321d8aa/321d530 andrelatedsurfacecomponentregistrations. No codechanges
thisturn;fullsurfaceimplementationstillopen. DetailedhandoffinresumeMD.

**Surface grid implemented,2026-11-14:**4octaves minecraft:surface,
forwardXYZoffsets,3050970/2c55b90 usesX/Yoffsets,frequency1/2^octave,
scale.125*f, amplitude.55/f, no normalization, z*16+x output.7680bits
matchindependent6seed/5chunkfixtures inclworldborder;freshGCC/Zig26/26.
BedrockTerrainState nowowns surface noise. Driver3244f90 virtual188
getsgen848 via3355250;calls3050970 at32450bf. Actualrules dispatch
via biomeECScomponenthash98c39699(30a6c10),virtual+10 at3245318.
Nexttracethatcomponent'sconstruction/vtable. Noisegridaloneisnotsurface
placement;bottomfloor/RNG/provider state andfullrules remainunimplemented.

**Owned seeded composition,2026-11-14:** BedrockTerrainState owns allnoise
states andbaseFactory underoneseed, finaladdressonly. Addedinit/grid/block
wrappers joiningexistingvalidated stages, withstructure/blendingmetadata
explicit. Newterrain_block_export independentfullseeded128casesmatchall
fields;coversstone/deepslate/air/water/flowingwater, noore/lavahits. Existing
selectorfixtures coverthose separately. FreshGCC/Zig26/26. Grid/state must
shareseed/top/bottom bycallercontract. No surfaces/population/gameparityclaim.

**Air/granite resolution,2026-11-14:**2c6c220 constructs air ID0 using
string4364c98,2c6c2f7 storeshandle53fd8b8;31dd0ce storesdefault53cfdc8.
Property53ffd60 initializedvia7ca290/2eae370,name43b5810=`stone_type`.
Vtable51ae170 serializer2eae2e0 calls2e93e80;enum1 at2e94054 uses
43b5820=`granite`. Positive ore filler thusstone[stone_type=granite],
withnativeplainstonefallback ifvariantlookupnull. Added defaultvanilla
symbolicblockresolver,19valid mappingcases/atomicinvalids; freshGCC/Zig26/26.
Staticregistryaudit91checks passes. No runtimepalette orcustomregistryclaim.

**Ore identity trace,2026-11-14:** static audit75checks passes. Positive
record+0/+8 copper_ore/raw_copper_block (53d0dc0/53d0ea0); negative
+0/+8/+10 deepslate_iron_ore/raw_iron_block/tuff(53d0ef8/53d0e38/53d0e98).
Positive filler remains unresolved variant:346cb26 loadsstone,346cb50 sets
value1,346cb54 property53ffd60,346cb5b calls18b9de0;fallbackdefault only
iflookupnull. Do not map choice3 toplainstone. Air53cfdc8 comes from
handle53fd8b8/defaultstate+2b8 at31dd0ab..31dd0ce;name stillopen.

**Stone/fluid identities,2026-11-14:**45instruction registry audit passes.
53cfdc0=stone via53fd928/name4e2c190;53d1128=flowing_water via53fd9a0/
4e26970;53d1070=water via53fd9a8/4e2d330;53d1120=flowing_lava via
53fd9b0/4e26940;53d10f8=lava via53fd9b8/4e28050. All names prefixed
minecraft:. Defaultstate loaded object+2b8 in2c6cf30. Final3353fc0
updatebranch selectsflowing variants. API enumcomments updated; no runtime
palette mapping inferred. Air/ore identities next; full goal incomplete.

**Base alternate registry identity,2026-11-14:** global53cfe60 is
`minecraft:deepslate` default state. String42c7618 -> name4e255c0 via702140;
2cb1141 calls2d24e00 with ID279, result tohandle53feca0 via2cb12c1;
2c73336..2c73359 resolveshandle/defaultstate andstores53cfe60. Factory
3357c6a ->r13 ->3357f8f output+ab8 ->generator+c10. Read-only
bedrock_block_registry_audit.py passes15instruction/name/hashchecks.
Legacy ID633 is distinct from unresolved runtime palette IDs. Other block
identities remain open; this supersedes the unresolved alternate below.

**Seeded base factory resolved, 2026-11-14:**33578d0 uses name
`minecraft:depth_based_layer` at RVA43ded98 (length27), calls32198d0 at
3357bba, then draws two xoroshiro words3357bc2..3357c21 into r12/[rsp+48].
MD5 big-endian halves17846409543766909324/12885891150208185640.
Alternate block r13 comes from global53cfe60 at3357c6a, identity unresolved.
Added initBedrockBaseStoneFactoryModel and six independent Python seed
vectors; fresh GCC/optimized Zig26/26. This supersedes the unresolved seed
derivation in the historical note below. Composed context still takes
explicit factory words; owned seeded integration and block IDs remain open.

**Latest static finding, paused 2026-11-14:** factory `0x33578d0` initializes
the base-stone selector at output `+aa0`: vtable `0x522d298` at `3357f75`,
word zero from `r12` at `3357f7c`, word one from `[rsp+48]` loaded at
`3357f83` and stored at `3357f88`, alternate block from `r13` at `3357f8f`.
Output moves into generator `+158`, placing the object at `+bf8` and its
data at `+c00/+c08/+c10`. Next trace those sources earlier in this factory.
This has not yet resolved world-seed derivation or block identity, and no new
implementation or tests followed the composed model below. Full pause context
and reproducible probe command: [resume checkpoint](bedrock-resume.md).

**Composed3353fc0 model,2026-11-14:** sampleBedrockTerrainSelectionModel takes
ownedsolid-densitygrid andcontext(generator,ore,aquifer,blending,pieces/
count/kernel,baseFactory,heightBlendrows,top/sea/updateflag). Computescut,
pieceadaptationdelta,onlyifcut+delta<=0 seededterrain/aquiferpressure,then
selectBedrockDensityFluidModel;finalsolidselectsbase33afae0thenore346cd90.
Allowsaquiferpressure orstructures toflipdensitybeforeoreselection,unlike
olderprestructureSolidDensityModel. Abstractslots/flags/choicesonly;registry
identities/basefactoryconstruction stillopen. Outputsatomic;contextmetadata
explicit,notactualworldprovider/structureinference.

192independentPythoncomposedcasesusepatterned8fieldlattices,seededaquifer
andorefields,two seeds48positionswith/without4pieces/realgeneratedkernel.
Comparefinaldensitybits,selection/update/basealternate/orechoice. Seededraw
gridbuilder separatelyvalidatedandcompatiblewithsampler;newfixturesdeliberately
patternedtoexercisesignbranches. Fresh GCC/Zig26/26. Nextworldseedbasefactory,
blockregistryidentitiesandlayout/cachemetadata;surfaces/population/gameparity
stillrequiredforfullsupport. No completeworldgenclaim.

**Piece adaptation dispatch/composition implemented,2026-11-14:**
BedrockDensityPiece/sampleBedrockPieceAdaptationModel takesorderedexplicit
boxes,groundDelta,rawmode.2e0ef30at2e0f0fd testsvirtualpiece+28()==0,
thenvirtual+80 rawmode:0->2c56280(kernel),1->2c56510(radial),2->2c567d0
(bury),othernone. Otherentries2e0f890/2e10610/2e10e20 callsamecollectors.
2c56510setscontextlower1(float440914c),upper5(float4409884);callback
2c56660 calls3095420, writes0x48radialrecord,lower+30/upper+34.2c567d0
callback2c568e0 copiesunalteredpiecebox to0x28buryrecord(group+30).
Kernel0x40recordcallback2c563d0 previouslyresolved. Newmodelpreserves
pergroupinputorder,radialthenkernel,conditionalbury. Nativekernelpassed
explicitly;no collectiondedup/traversal/layoutgeneration.300independent
mixedpiececaseswithrealgeneratedkernel pass;GCC/Zig26/26. Atomicerrors.

Generic2c56e50 usescachekey/chunklist thencallbackvirtual+10 topopulate
cachedrecordgroups;notmodechoice.2c569c0 is cacheeviction, notmodedispatch
(priorcandidatefilename%TEMP%/cubiomes-structure-mode-dispatch.asm misleading).
Actualdispatchscratch%TEMP%/cubiomes-structure-mode-entry.asm regen2e0ef30;
radialcollectorscratch%TEMP%/cubiomes-structure-collector-radial.asm regen
2c56510;generic%TEMP%/cubiomes-structure-collect-generic.asm regen2c56e50.
Nextactualmode/grounddelta provenance,cachegrouporder/dedup andfinaldensity
integration. Stillnotworldseedstructureadaptation orfullblockgeneration.

**Piecegeometry3095420 implemented,2026-11-14:**
initBedrockStructureGeometryModel takesbox+explicitgroundDelta, expandsX/Z
minimum-2/maximum+2,Yunchanged. Anchor=originalminY+delta. Inclusivewidth=
expandedmax-expandedmin+1; pivot=expandedmin+floor(width/2), similarlyZ.
Nativecdq/sub/sar sequence isfloorforpositivewidth,notceil. Radius=max(width,
depth)*float.5. Returnrecordlower/upperradiusadditions0,kernelassociated,
notadaptationmode/discovery. Publicmodelrequiresexpandedcoords/anchorwithin
existingmodelbounds;invalidanchoratomicity.256independentodd/even/negative
geometrycases pass;fresh GCC/Zig26/26.

Kernelowner335b2e0 ctor setsRDX=owner+198 at335b3ac andcalls2c55dd0at335b3b3.
Validated13824floattableoccupiesowner+198..d998. Scratchfullownerctor
%TEMP%/cubiomes-structure-kernel-owner.asm regenerates335b2e0.
Collection2c56280 calls2c560f0 onpieceboxmin/max, expandsXZby12 thenfloor/16,
enumerateschunkXfastest/Znext, buildslist. Generic2c56e50 invokedwithcallback
vtable518a178. Callback2c563d0 readscontextpiecebox,grounddelta,kernelptr;
calls3095420 thenappends0x40record:box+0..14,anchor+18,pivotX/Z+1c/+20,
radius+24,kernel+28,ownership+30/+38. Thisrecordfeeds3095380,whichignores
pivots/radius. Nativecollectorretainsownership separatelyfrommodel.
Needradial0x48recordcollector/radiusadditions,bury0x28collector,structuremode
selection andlayout/worldseed provenance. Neighbor2c56510/56660/567d0/
568e0/569c0 notyetmapped;nexttracecandidates. No fulladaptation/worldclaim.

**Resumed/validated kernel,2026-11-14:** tests/bedrock_structure_kernel_export.py
independently transcribes2c55dd0 with NumPyfloat32 and systemucrtbase.powf.
All13824 expectedvalues match C bit-for-bit on fresh GCC and optimized Zig;
26/26 suitespass, includingconstructorargument/capacity/trailingcanarychecks.
Constructor arithmeticaddedbeforepause requirednochanges. No clientcode
executed. Cross-platformpowfparity remainsunverified, not silentlytolerated.
NativeIAT408e218 lies within api-ms-win-crt-math-l1-1-0.dll descriptor's
boundedthunkrange; hint/name4b4c6a2=powf. Initialdiagnostic lackedupperthunk
range and misattributedmultipleDLLs; correctedboundscan establishesCRT.
Nextkernelcallers/recordconstructors/collection andfinalpipelineintegration.
Historicalpaused/unvalidatednotes below are superseded.

**PAUSED: native kernel constructor located, C added but UNVALIDATED.**
See latest paused handoff inbedrock-resume.md for exact formulas/constants,
import evidence and next validation steps. Actualconstructor2c55dd0 loops
24^3 Z/X/Y offsets-12..11, vertical=Y+.5, horizontal=X²+Z², total=
horizontal+vertical². Inverse approximation starts from floatBits(total*.5),
magic0x5f3759df andoneNewton-style correction usingtotal*.25. Exponential
is importedpowf(float e,-horizontal/16-vertical²/16), then multiplied by
correctedinverse*vertical*-.5 in nativefloatorder. Added
initBedrockStructureKernelModel tobedrock_noise.c/.h; no constructor tests
or build have run. Last26/26 GCC/Zig belongs to previous code state.
Fullnative disassembly%TEMP%/cubiomes-structure-kernel-init.asm regenerates
probe --function0x2c55dd0. Thunk3bfdc4e->IAT408e218->hint/name4b4c6a2
identifiespowf. Need independent fulltable oracle and assess hostCRT rounding.
User requestedpause; no further implementation until resumed.

**Radialhelper/groupcomposition implemented:** addedtypedradial/kernel
records,sampleBedrockStructureRadialModel andsampleBedrockStructureAdaptationModel.
Native2c55cb0 verticalreferenceY>maxY?maxY:max(Y,anchorY);dy=Y-reference.
distance=sqrt((floatdy*floatdy+float(X-pivotX)²)+float(Z-pivotZ)²),radius=
base+(Y>anchor?upper:lower),weight=1.5-distance/radiusiffdistance<=radius
andradius>0,else0. Kernelindexsame24³as3095380withdyrelativeverticalreference,
butno.8scale. Consumeskernel evenwhenweightzero ifinsidekernelrange.
Groupcomposition2c56d80 preservesindividualfloatadds:radialthenkernel,
onlyifsum+inputdensity<=0 burygroup. Returndelta. Publicmodelvalidates
recordanchor<=boxmaxY,finiteconsumedradius/tabledata,worldcoordinatebounds.
Bypassedburygroupignored(emptyNULLgrouppermitted);atomicerrors.

1000independentPythonfixtures verifyradialandcompositedelta againstasymmetric
synthetickernel,twoentriespergroup,variedpositions/inputdensity. Explicit
burygatepositivebypass/zeroenter/lateNaNatomicity checks;GCC/Zig26/26.
Nativekernelconstruction/recordcollectorsstilluntraced. Needactual24³kernel
andlayoutderivedrecords beforeworldseedadaptationclaim. Nexttraceconstructors
near3095380 and2c55cb0/2c56030 callers;thenintegratefinal3353fc0sequence.

**Structurehelpers3095380/2c56030 implemented:** publicBedrockDensityBox
min/maxXYZ; kernelhelperexplicitanchorY/table24^3. dx=max(minX-X,X-maxX,0),
dzanalogous,dy=Y-anchor. Ifdx/dz<12anddy[-12,11], readtableindex
((dz+12)*24+dx+12)*24+dy+12, multiplyfloat.8(440904c);else+0. Native
recordstride0x40,bounds+0..14,anchor+18,kernelptr+28. Noactualtableconstructor
orstructurecollector yet. Buryrecordstride0x28 usesbounds+0..14 only:
clampedY=min(max(Y,minY),maxY);dy=truncate(float(Y-clampedY)*.5);
sum=(dx²+dz²+dy²)mod2^32 asSIGNED; sqrtf then*float1/6(4408cb4),MAXSS0,
MINSS1,1-minus. Negativewrappedsum sqrtNaN replacedby0 =>result1. Public
modelretainsnativeoverflow forvalidworldpositions.1004independentfixtures
verifybothhelpers using asymmetric synthetic kernel, rangeboundaries and
overflow;GCC/Zig26/26. KernelNULLallowedonlyoutsideconsumedrange.

**2c55cb0 radialweightedkernel nextimplementation:** native0x48record:
box+0..14,anchorY+18,pivotX+1c,pivotZ+20,baseRadiusfloat+24,kernelptr+28,
lowerRadiusfloat+30,upperRadiusfloat+34. Verticalreference is Y>maxY?maxY:
max(Y,anchorY),dy=Y-reference;dx/dzoutsidebox asabove. Radialdistance uses
sqrt(floatdy² + float(X-pivotX)² + float(Z-pivotZ)²) inthatfloatorder.
Radius=baseRadius+(Y>anchorY?upperRadius:lowerRadius). Ifdistance<=radius
AND radius>0 =>weight=float1.5-distance/radius;else0. Kernelindexsameas
above withdyrelativeclampedreference;outsidekernel->0;returnkernel*weight.
Nativeinstructions2c55d75/7d/81 establish1.5-minusratio, do NOTassumelinear
falloff1-minusratio. Scratch%TEMP%/cubiomes-structure-density-a.asmregen
probe2c55cb0;thirdscratch-c.asmregen2c56030. Nextkernelconstructor/record
collection/orderedgroupcomposition2c56d80,thenfulladaptationintegration.

**3353fc0 finaldensity/fluid scalarboundary implemented:**
selectBedrockDensityFluidModel takespostnoodlecutdensity, explicitstructure
delta,aquiferresult andcallerupdateflag. Addstructureat3354051;positive
skipsaquifer,else33adeb0 thenaddpressure3354070 andtest>0. Nonpositive:
Y>=fluidlevel =>global53cfdc8/flag0;Ybelowlevel andbothupdateflags =>
lava?53d1120:53d1128/flag1;otherwise lava?53d10f8:53d1070/flag0.
Positivepassesbase53cfdc0 to33afae0 then346cd90oreselector. Publicenum
usesexplicitregistry-slot labels;actualregistryidentities stillnotmapped.
648independentPythoncases coverthresholds/updatecombinations/pressurecrossing
andNULLaquiferpositivebypass;fresh GCC/Zig26/26. Notfinalblockgeneration.
Scratch%TEMP%/cubiomes-final-density.asm regenerates3353fc0.

**Structureadaptation2c56d80 nexttrace:** RCXlistsobject,RDXintposition,
xmm2=inputpostnoodledensity. floataccumulatorstarts0;groupobject+18..+20
0x48-byte records calls2c55cb0 inlistorder;group+0..+8 0x40-byte records calls3095380.
Ifaccumulator+inputdensity>0 returnaccumulator;elsegroup+30..+38 0x28-byte
records calls2c56030,addinginorder. Returndelta then3353fc0 addsit. These
recordshapes/constructors notyetmodeled;scalarAPI requiresalreadycomputed
delta. Nextderivehelpers andrecordprovenance;connectseededblockdensity/
aquifer/finalboundary andpositivebase/oreselection. Surface/population,
registrymappingandindependentgameparity stillopen.

**Terrain-derived seeded aquifer implemented:**
sampleBedrockTerrainAquiferModel findsnearestsites, derives13quartqueries
per site usingfloor((site+16*offset)/4), seededpreliminaryheight, thenexisting
seededaquiferstatus/pressure. Explicitoptionalblend[3][13] perquery;NULL=
contextabsent. Nativeheightearlyreturnconditions stopfurtherqueries;weight01
<=-1 skipsotherstatuses/heights. BelowY-54NULLstatesbypass;atomicoutputs.
No heightrows fromcaller required. Stillnoactualproviderblend/cacheinference.

Native3355270/33ada20 receivequartints withoutworldborderclamp. Derivedsite
coordinatesstaywithinabout26blocks ofquery;offsetrange[-3,1]*16 adds48;
32quart(128block)margin conservativelycoversneighbors fromvalidworldblocks.
Preliminary-onlyquartguard +/-7500032;fullcolumn guardstill7500000. Legacy
blendhelper accepts7500032 too;noiseperturbationcoords below30million.
Existinginvalidlegacytest adjustedto7500033(firstoutside newbound).

Independenttests/bedrock_terrain_aquifer_export.py54cases cover3seeds,
6positions/bothworldborderdirections,3metadata modes(contextabsent,cached,
legacyabsent), levels/pressurebits/lava/update. Initialtestfailure wasold
guardexpectation;afterboundtestupdate GCC/Zig26/26. Queryerroratomicity
covered. Nextactual3353fc0 sequence:structureadaptation thennonpositive
aquifercorrection thenfinalsolid/fluid branching. Basefactory/registry,
surfaces/population/fullgameparity stillopen.

**Seeded preliminaryheight implemented:** sampleBedrockPreliminaryHeightModel
usesclimate+offset/factorgraphs, explicitcolumnblend then3355270scan.
33ada20 ends32183d0(offset stored+14),32184d0(factorstored+18), returned
values loaded335534c/356/360 then33547b0 blending.32183d0 addsgraph+1f8
offsetnormalization;32184d0 multipliesgraph+1fc factornormalization, matching
alreadyimplemented -.50375/*128 conventions. Refactored existingcolumn
sampler internalpreliminarymode toskipjaggedgraph/noise. Heightpathnever
needs jaggedinput,no farjaggedguard. Publicquartdomain still +/-7500000.
126 independentPython fixtures cover6seeds/7positions,contextabsent/cached/
legacyabsent blends,nonaligneddimensionbounds;existingfullcolumnfixtures
stillgreen;GCC/Zig26/26. Legacy patch branch reusesexistingvalidatedpatchmodel,
notnewlycovered inseededheightfixtures.

Next3x13sitequartqueryintegration, perqueryblend metadata and native
neighborqueries beyondworldborder. Nativeheightprovider acceptsquartint
coordinates; currentpublicguard mayrejectderivedneighbors. Resolveinternal
boundedextensionbeforeclaimingcomposedworldborderaquifer parity.

**Aquifer heightprovider resolved andscan implemented:**
33add30called3354b99 in3354b10 factory(generatorvtable+170,ptr5241378).
3244bf0caller:virtual+180->3244ad0 buildscompositeprovideratstack+a0;
passes+28subobject(stack+c8) tovirtual+170 at3244caa.3244ad0 calls3095530
for4x4quartheightcache usingdelegategenerator+38;thenvirtual+178terrain
columns3354d20;3470b60constructscombinedownershipview,setsheightvtable
5207e18at+28. Vtableslot8->30956f0:cachedshortifinbounds/available,
otherwise delegatesprovider+18 virtual8. Derivedgenerator3354170 assigns
vtable52411f8 togenerator+38 at3354204;slot8ptr5241200->3355270.
Thus aquiferheightdelegate is native3355270,NOT surfaceorfullrawdensity.

3355270:RCXgenerator+38;33ada20 onRCX+838(=generator+870) buildscolumn,
loads3params rbp-5c/-58/-54;33547b0onactualgenerator appliesblending.
Only blendedoffset rsp+28/factor+2c used. Scanindex39..0:
Y=(floor(bottomshort/8)+index)*8;
g=((1-float(Y)*.0078125)+offset)*factor;
density=g*(g>0?4:1)-90;
native top/bottomslides;firstdensity>50 returns signedshortY.
No hit returns32767sentinel,butoptionalpresentflag still1(335556a/571).
No jaggedness,caves,terrainnoise sampled. AddedgetBedrockPreliminaryHeightModel,
420independentPythonfixtures+NaNatomicity pass;fresh GCC/Zig26/26.
Constants44089b0=1/128,4409afc=90,4409984=15,4409a80=50.

Nextcompare33ada20 columnunits/defaultfields with existingcolumnmodel and
explicit33547b0blends;then seededquartpreliminaryheight APIand3x13site
heightqueries. Cache3095530 preloads4x4shorts,stopsatfirstmissingoptional;
30956f0fallsback foroutofboundsorunfilledentries. Currentexplicitheights
models requirepresentqueries;actualmissingthrows33aecdf. Scratchheight
%TEMP%/cubiomes-aquifer-height.asm regenerates3355270,callerscratch
%TEMP%/cubiomes-aquifer-provider-caller.asm regenerates3244bf0.

**Composed seeded aquifer implemented:** sampleBedrockAquiferModel uses
ownedfactory findnearestsites, explicitheightrows for3statuses, namedseeded
noises, pressure anddirectbarrier. Followsnative firststatus thenconditional
remainingstatuses (weight01<=-1 bypass). Below-54NULLnoise/heights permitted.
Barrier onlysampled whenexplicitpressuremodel requiresit. Internalfield
sampler supports nearbygeneratedsites just outsideworldborder without
changingpublicpointguards;siteYsignedshortstatusdomain stillapplies.
180 independentPythoncases (6seeds,10positions,3heightpatterns) compare
fluidlevel,floatcorrectionbits,lava/update flags;GCC/Zig26/26. APIstill
explicit3x13heightrows, NOTworldseed-onlyaquifer parity. Atomicoutputs.

Nextheightprovidertrace:33add30 ctor stores R8noise atwork+0,R9provider+8,
stackargseaLevel+10.33ae820 loadsprovider+8,virtualslot8 toquery optional
quartheight;missingthrows. Identifycaller/finaltype through33add30 xrefs,
then deriveheightvaluealgorithm. Theknown3355d90 scratch hasno directcall
33add30 (possiblyconstructedbycaller). Actual3353fc0 finaldensity order
stillrequires structureadaptation beforefluidpressure/solidchoice. Base
factory/registryidentities andsurface/population remainunimplemented.

**Seeded aquifer bundle implemented:** initBedrockAquiferNoiseModel and
sampleBedrockAquiferNoiseModel,owned8Perlins+factory2words. Constructor33504b0
called3357b38 withsameRDIrootfactory asothernoises. Namesandconfigs:
3350510 RVA43debc0=minecraft:aquifer_barrier,octave-3 at33505f6/61d;
335074c RVA43debe0=minecraft:aquifer_fluid_level_floodedness,octave-7;
3350966 RVA43dec10=minecraft:aquifer_fluid_level_spread,octave-5;
3350b79 RVA43dec38=minecraft:aquifer_lava,octave-1. Allamplitudes[1].
Factory3350d7f RVA43dec50=minecraft:aquifer,namestreamthenfork2nextLong.
Publicstatefieldorderbarrier/flood/spread/lava;native lasttwo reversed.
3053f60verified rawnormalizedDoublePerlin, noclamp. Coordinate transforms
inpreviousstatusnotes useddirectly.42independentfourfieldcases+factorychecks
pass acrosssixseeds,negativefloordivisions,worldborder/signedshortYlimits;
fresh GCC/Zig26/26. No seededfullaquifer orblockparityclaim.

MD5bigendian64words(decimal):barrier16244762748638791999/1391399305011792652;
flood1971819648764795038/2506222294934710214;
spread644356645385251490/3919847117419490415;
lava1031642243090684786/2820617609049802170;
factory8913007134489619686/854934872360429201.
Scratch%TEMP%/cubiomes-aquifer-noise-init.asm regeneratesprobe33504b0.
Next compose ownedfactorynearestsites->seededstatus(with13explicitheights per
site)->barrierpressure. Actualheightprovider remainsuntraced;finalfluid/
solidselection,structureadaptation andotherworldstages stillincomplete.

**Aquifer fluidstatus33ae820 explicitmodel implemented:**
getBedrockAquiferStatusModel takesY,seaLevel,13heightshorts andnoises3.
OffsettableRVA43df5f0..43df658 decoded13pairs in16blockunits:
(-2,-1),(-1,-1),(0,-1),(1,-1),(-3,0),(-2,0),(-1,0),(0,0),(1,0),
(-2,1),(-1,1),(0,1),(1,1). Heightprovider lookup onfloor((siteX+16dx)/4,
(siteZ+16dz)/4), vtableslot8. Missingresultflag+2 throws33aecdf.
For eachh:above=h+8;centerindex7. Ifcenter andY-12>above returnsea/water.
If(Y+12>above ORcenter) ANDabove<sea:markcenterwaterifcenter; ifY+12>above
returnsea/water. Maintainminimum signedshortheight;afterloop centerwater
influence=1-clamp((signedshortwrap(minHeight+8)-Y)*float1/64,0,1),else0.
Floodnoiseclamp[-1,1];w=1-influence. Flood>w*float1.1-float.3 =>sea/water;
flood<=w*float1.2-float.8 =>level-4096/water. Otherwise candidatelevel=
floor(Y/40)*40+20+3*floor(spreadNoise*float3.3333334922790527).
Finallevel=min(minHeight,candidate);lava=candidate<=-10 ANDabs(lavaNoise)>.3.
Notecondition uses uncappedcandidate, not finallevel. Allfloatboundaries native.
1200Pythonfixtures+NULLnoiseearlybypass/atomicerrorspass;GCC/Zig26/26.

Noisebundle atfluidwork+0: barrier+0 (3053f60), floodedness+38(pair+38/+50,
normalization+68),lava+70/+88(norm+a0),spread+a8/+c0(norm+d8),factory+e8/f0.
Floodcoords(siteX,siteY*float.6700000166893005,siteZ). Spreadcoords
(floor(siteX/16),float(floor(siteY/40))*float.7142857313156128,floor(siteZ/16)).
Lava(floor(siteX/64),floor(siteY/40),floor(siteZ/64)). Bank2coords*337/331.
Onlyfloodclamped inthisstatus path;spread/lavaare rawnormalizedDoublePerlin.
Constants4408a38=1/64,4408fc4=.67,4409190=1.1,4409200=1.2,
440904c=.8,4409004=.7142857313156128,44097c0=3.3333334922790527.
Scratch%TEMP%/cubiomes-aquifer-status-generate.asm regeneratesprobe33ae820.
Nextfindaquifernoiseconstructor/namedconfigs and heightprovider implementation,
compose actualseededfluidstatus/pressure/finalblocks. No fullaquiferparityclaim.

**Aquifer nearest-site geometry implemented:** findBedrockAquiferSitesModel,
explicitfactory0/1, returns3points and squareddistances. Native33adeb0 cell
origin floor((X-5)/16,(Y+1)/12,(Z-5)/16);Xoffset0..1,Y-1..1,Z0..1.
33ae0b3..11a hashes cellcoords using same32bitXmult/signextension,64bit
positionhash,zero fallback.33ae130 drawsnextInt10X;33ae145nextInt9Y;
33ae15bnextInt10Z. SitesX=cellX*16+draw,Y=cellY*12+draw,Z=cellZ*16+draw.
3219460disassembly confirmslow32xoroshiro++ boundedmultiply/rejection,
matchingexistingxNextInt. Nearest insertion33ae1e4/232/263 rejects only
strictlylargerdistances, hence latertraversalsort beforeequaldistance.
512 independentPython cases/fourfactories pass;GCC/Zig26/26. No cachedworld
or fluidstatus input;geometryonly. Ysignedshort,X/Z30milliondomain.

Furtherstatus evidence:33ae700 is20byteentry cachewrapper, usesfloor of
siteX/16,Y/12,Z/16. Entry+0c levelINT_MAX meansabsent;calls33ae820 at33ae7c5,
then storesstatus. Entry+10fluidflag. Actualgeneration nexttrace33ae820.
Scratchwrapper:%TEMP%/cubiomes-aquifer-status.asm,regenerateprobe33ae700.
Stillneed rootfactory/noise initialization,barrier3053f60,statusgeneration,
and compositioninto finalfluid/solidselection. No seededfullaquiferclaim.

**Aquifer explicit pressure composition implemented:** combineBedrockAquiferModel
from33adeb0, with explicit sorted3sites(distanceSquared,fluidLevel,lava),
barriernoise input and resultlevel/correction/lava/needsUpdate. Y<-54 native
33adedf..33adef7 bypass returnslevel-54,lava1,correction+0,update(Y==-55).
Otherwise nearestsite level/flag assigned33ae320/327; weights pair01/02/12
=1-float(abs(distanceDelta))*.04. Update=weight01>-.4;weight01<=-1 skips
pressure. Pairpressure=1 ifYbelowbothlevels and flagsdiffer,0 ifequallevels;
otherwise helper33adcb0. Add sharedbarrier iff helperresult in[-2,2].
Final33ae62e..660: w=max(weight01,0), pressure=max(max(weight12,0)*P12,
max(weight02,0)*P02,P01); correction=max(pressure*(w+w),0). Outputzero ties
must be+0(nativeMAXSS secondoperand). Three explicit sitelevels restricted
signedshort; distances0..INT32_MAX; not a provider/worldstate emulation yet.

Leaf33adcb0 (no unwind;rawVA1433adcb0..1433add2a):
dy=(float(Y)+.5)-midpoint, t=float(abs(levelDelta))*.5-abs(dy).
dy>0 =>t*(t>0?float2/3:.4);else t=t+3; t*(t>0?float1/3:.1).
Midpoint=float(level0+level1)*.5. Constants4408ee0=.5,4408fbc=float2/3,
4408e78=.4,4409798=3,4408dd0=float1/3,4408bf0=.1.
33ae487/48d (andrepeatpairs) barrierwindow[-2,2] from440a02c/44095e8.
Nativebarrier cache sentinel4408800 isFLT_MIN, notzero. Resampling a
deterministicbarrier atsentinel has same value; explicitmodel simply reuses.

1200 independentPython fixtures plus consumedNaN atomicity andNULLbelow-54
bypass pass;GCC/Zig26/26. Initialfixturefailure was Pythonmax preserving-0;
fixedoracle to explicit+0 onfinal<=0 after checkingMAXSS instruction.
Scratchfull33adeb0 at%TEMP%/cubiomes-fluid-density.asm. Nexttrace site search
(X-5)/16,(Y+1)/12,(Z-5)/16 floor starts; offsetsX0..1,Y-1..1,Z0..1,
cached seededrandomsitecoords,nearest3tieorder;fluidstatus33ae700 and
barriersampler3053f60 at(X,Y*.5,Z). ctor33add30 initializes caches. These
stages are unimplemented; do not claimseeded aquifer/fullblocks yet.

**Integrated prestructure density/ore model:** addedBedrockSolidDensityGrid,
sampleBedrockSolidDensityGridModel andsampleBedrockSolidDensityModel. Builder
composes seeded raw/noodle grids with three gatedore lattices. Blocksampler
applies existingdensity interpolation/cut, onpositivepath interpolatesore,
samplesgap directly at integerblockcoords convertedfloat and selects record
slot usingownedfactory/defaultbounds. Nonpositivepath slot0, NULLoreallowed.
Two full eightfield grid hashes and384 pairedsamples independently exported
bytests/bedrock_solid_density_export.py;seed1originbottom-64/top320,
seed4294967297(-17,31)bottom-65/top319.16400floatgridvalues covered;GCC/Zig
26/26 pass. Existing48000selectorfixtures cover allsevenoutputs/rarevariants.
Still omits structureadaptation andfluiddensity correction before native
positive-test, so no actualblockparity claim. Eagerdirectgap onpositivepath
can consume fields native wouldbypass, validinitializedstate required.
Next tracebasefactory/registryidentities,2c56d80structure and33adeb0fluids.

**Seeded ore factory/lattice now implemented:**33578d0 RDXrootfactory is
savedRDI at3357900;3357b4e passesRDI to346d220, samefactory as caves/noodles.
This establishes sameworldseed namedstream provenance. BedrockOreNoise now
owns factory[2]=nextLong,nextLong from namedminecraft:ore on rootforkwords.
IndependentPython factoryword comparisons pass for three seeds.

346ca20 workconstructor fills three1025float arrays at+0/+1004/+2008 with1:
346cbe5 setsstack20float1;346cbfb callsfill141006490;repeat346cc07/19 and
346cc25/37. Native3355c0e compares finalcached density with-150;below skips
allthreeauxsamples. AddedsampleBedrockOreGridModel with originalblockcoords
and samegate/defaults, X/Z/Yorder, floorbias/8, atomicerrors;NULLstate valid
only allbypassed. Does not sample gap. Three independent3075float grid hashes
including worldborder/negativefractionalbias pass;GCC/Zig26/26.

Nativeworkregistryrecords at346ca20:positivebounds0..50 written346cb80/90;
negativebounds-60..-8 at346cba0/a8. Positive recordslots read from globals
RVA53d0dc0 (+0),53d0ea0 (+8),and53cfdc0 registry variant lookup(+10).
Negative recordslots53d0ef8(+0),53d0e38(+8),53d0e98(+10). Globals' runtime
blockidentities notyet mapped;do not assign IDs based on expectedJava behavior.
Next compose raw/noodle and ore lattices, directgap, ownedfactoryselector;
then map registry identities/basefactory and integrate solidselection.

**Ore selector346cd90 implemented:** selectBedrockOreVeinModel takes explicit
factorywords,bounds[positive/nonpositive][min/max],threeinterpolatedfields
and directblock gap. Returns0default,1/2/3positive recordslots+0/+8/+10,
4/5/6nonpositive slots. Nativefloat branch formulas below retained including
unusual richness middlebranch t+.1. Independent48000cases cover allseven
outputs, bothrarevariants, strict gapthresholdneighbors, skippedNaNfields,
and atomicinvalidinput. Fresh GCC26/26 and optimized Zig26/26 pass.
Importantcoord distinction: oreconsumer receivesfloat positions then floors
forhash, so APIint blockcoords castfloat before hashing (rejectfloatrounding
outsideint32). Basestone33afae0 receives integerpositions. Common wrapping
hash/zero fallback extractedstonePositionStream; existing1925basecasespass.

Inlinefactorystring43ea098..a4 decodes minecraft:ore. MD5bigendian64
11207227798492025197/3091299299654006625.346d220 ctor callsnamedstream
32198d0 then forks two nextLong outputwords; rootfactory provenance and
finalbundle ownership still need proof before worldseedfactoryintegration.
Oreselector still explicitinputs, no registryidentities or full lattice
gate/defaults/interpolation integration. Those are next, then fluids/structures.

**Seeded ore fields implemented:** native346d220 ctor has namedMD5
ore_veininess at346d27c->octave-8 at346d35e/385;
ore_vein_a346d4aa->-7 at346d58b/5b2;
ore_vein_b346d6bb->-7 at346d79c/7c3;
ore_gap346d8d4->-5 at346d9b2/9d6. Allamplitudes[1], two bankPerlins.
OwnedBedrockOreNoise and init/sample APIs added.346dd70 scale uses
RVA4409320=float1.5;346de30/346def0 use4409838=float4. Gap in346cd90
uses originalblockcoords. Allfourclamp[-1,1].42 independent seed/coord
fixtures (168floats) plus NaN atomicity pass; fresh GCC/Zig26/26.

MD5 bigendian64 pairs decimal (Cconstants) veininess
7748099570268139889/15600382243457734180;
veinA5537411705652647497/14832111794027820525;
veinB7720896042651600585/12540131182595714753;
gap11262595240165106875/13644046979728391006.
Scratch %TEMP%/cubiomes-ore-init.asm is full346d220 and regenerable.
At346dab8..346dad0 ctor constructs13byte inline string at43ea098..a4,
passes to namedstream32198d0, takes two nextLong results at346daf5..db2b,
stores positional factory words at346dbb2/dbb7. Decode string next, establish
rootfactory provenance and finalbundle ownership before claiming seeded
positional factory. Current samplers do NOT implement densitygate/default
auxiliary lattice values or346cd90 ore decisions; those remain next.

**Native base-stone selector33afae0 implemented:** explicit object+8/+10
positional factory words; object+18 alternate versus caller R8 default.
Y<0 alternate,Y>8 default. Hash: sx=signextend32(X*3129871),
h=(Z*116129781)^sx^Y using signed64 operands; h=(h*42317861+11)*h mod2^64;
arithmeticshift16; RNG=(factory0^h,factory1), standard zero fallback.
At0<=Y<=8, alternate iff float(1-float(Y*.125))>firstRngFloat.
Vtable522d268 points to32195b0 (leaf, no unwind); rawobjdump
VA1432195b0..143219601 confirms xoroshiro++ draw upper24bits*2^-24.
AddedselectBedrockBaseStoneModel;1925 Python cases pass;GCC/Zig26/26.
Registry identities/factory worldseed constructor still unresolved.

**Next ore-vein consumer346cd90 trace (not implemented):** interpolated
toggle atobject+3058 chooses positive record+3120 or nonpositive+3140.
Each record three blockptrs +0/+8/+10 and signedmin/maxY +18/+1c.
If Y outside bounds return caller default. edge=min(Y-min,max-Y)*float.05;
edge<0 =>-.2,edge>1 =>0,otherwiseedge*.2-.2. If abs(toggle)+edge<.4
return default. Positionfloor hash sameas above;factoryfromnoiseptr
object+3118,words+e8/+f0;zero fallback. Firstdraw>.7 =>default.
Require max(abs(interpolated+3108)-.08,abs(interpolated+30b0)-.08)<0;
else default. Second RNGdraw compared to richness:
t=(abs(toggle)-.4)*float4.999999523162842;
t<0 =>.1,t>1 =>.3,otherwise t+.1 (native instructions; verify against
expected mapping rather than assuming .2 multiplier). A gap noise from
noisebundle+a8/+c0 DoublePerlin at original blockcoords (bank2*337/331)
normalized by bundle+d8 and clamped[-1,1] is sampled before second-draw
branch. If secondDraw<richness AND gap>-.3, choose record+0 except third
draw<.02 chooses record+8. Otherwise record+10. Then return chosen pointer.
Keep strict threshold comparisons and native float constants. This is an
ore-vein replacement AFTER base-stone selector, not an aquifer.

Decoded constants:4408b34=.05000000074505806,4409e84=-.20000000298023224,
4408d04=.20000000298023224,4408e78=.4000000059604645,
4408ff0=.699999988079071,4408bb8=.07999999821186066,
4409880=4.999999523162842,4408bf0=.10000000149011612,
4408d8c=.30000001192092896,4409ea8=-.30000001192092896,
4408a7c=.019999999552965164. Regenerate disassembly using native probe
function346cd90. Need trace ctor records/namedfields/threeauxsamplers next.

**Seeded block-density integration implemented:**
`sampleBedrockBlockDensityGridModel` composes existing rawdensity API with
four noodle field grids; coordinate vector matches3355b69/77/7c stores of
xmm11(X),xmm7(Y),xmm8(Z) passed by pointer to33b0100 at3355c80.
The cached rawdensity in xmm6 is the threshold input, matching existing
scalar noodle model. `sampleBedrockBlockDensityModel` interpolates five
fields Z/X/Y then applies3353fc0 squeeze and33afeb0 noodlecut. Signedbias
and localY map through floor(bias/8)*8; bottom7 fixture exercises this.
Independent tests/bedrock_block_density_export.py combines Python raw,
noodle, interpolation and cut transcriptions: two complete five-field grid
digests (10250 floats total),192 block samples. GCC and optimized Zig26/26
pass. No game code executed. This does not implement structure adaptation,
fluid/solid block selection or remaining auxiliary fields; those are next.

**Interpolation implemented and axis/rates resolved:** `335633f` computes
r9=5*r12, r10=r9+5; `335638b..33563a9` yields firstbase41*(r15+5*r12),
nextXbase=firstbase+205,nextZ=+41. Thus the previously hypothesized axis
assignment is established: Z then X then Y. Decoding RVA440be30 yields
floatquad(0,0,0,.25); constructor+50 is .125. Added
`interpolateBedrockDensityGridModel` preserving every sub/mul/add float
rounding. Independent `bedrock_interpolation_export.py` produces a digest
over81920 positions of an asymmetric signed irregular-mantissa grid. Tests
include late-corner invalid input atomicity and unconsumed NaN acceptance.
Fresh GCC26/26 and optimized Zig26/26 pass. Still a field sampler; next
integrate seeded rawdensity+noodle grids and the scalar noodle consumer.
Earlier pending-axis/constant notes below are superseded.

**Latest interpolation investigation (read-only; implementation pending):**
caller `3355d90` invokes eight-corner loader `33afc00` at `33564e1`.
With four arguments named `a=edx`, `b=r9d`, `c=r8d`, `d=stack fifth`, the
loader stores grid values at interpolator offsets:

| Offset | Grid index |
| --- | --- |
| `+10`, `+14`, `+18`, `+1c` | `a`, `b`, `c`, `d` |
| `+20`, `+24`, `+28`, `+2c` | `a+1`, `b+1`, `c+1`, `d+1` |

At `3356490`, vertical index is zero-extended from `r14b`; `a=edi+index`,
`c=edi+0x29+index`, `b=[rbp-40]+index`, `d=[rbp-44]+index`.
Known grid strides are X=205, Z=41, Y=1. **Still verify assignments to the
two rbp locals and loop-variable axes.** The likely first interpolation axis
is Z, followed by X, then Y, but that remains a hypothesis.

Observed float operation stages (each lerp is low+(high-low)*fraction):

- `3356550`: fraction `float(sil)*object[+4c]`; writes `+30/+34/+38/+3c`
  from pairs `(+10,+18)`, `(+14,+1c)`, `(+20,+28)`, `(+24,+2c)`.
- `3356620`: fraction `float(dil)*object[+4c]`; writes `+40/+44` from
  `(+30,+34)` and `(+38,+3c)`.
- `33566b0`: fraction `float(signed16(bx))*object[+50]`; writes scalar `+48`
  from `(+40,+44)`.
- Constructor helper `33aff70` initializes this 0x58-byte object, copies a
  four-float constant at RVA `440be30` to `+40`, and sets `+50` to float .125.
  **Decode that quad before asserting the horizontal reciprocal at +4c.**
- Final raw density is loaded from `[rbp+11a8]` into xmm2 before the call
  to `3353fc0` at `335675c`. The scalar consumer already exists as
  `applyBedrockNoodleDensityModel`; generating/interpolating its four noodle
  inputs with the raw-density grid remains unfinished.

Reproduction: `NativePE` from `tests/bedrock_native_probe.py` exposes `.data`
and `.offset(rva)`; decode via
`struct.unpack_from('<4f', pe.data, pe.offset(0x440be30))`.
Full caller scratch: `%TEMP%/cubiomes-density-column-caller.asm` (regenerable).
No new code/tests were added during this investigation; last validation is
GCC and optimized Zig 26/26 after the 540-case noodle-density fixtures.

**Newest implementation: postinterpolation squeeze/noodle density.**
3353fc0 receives interpolated rawdensity inxmm2; multiplyfloat.005 (4408984),
clamp[-1,1] toX. Squeeze=float(X*.5)-float(float(X*X)*float(X*float1/24)),
constant4408b14=.0416666679084301. Then calls leaf**33afeb0**, no PE unwind
entry; inspect explicit VA1433afeb0..1433aff61 with objdump.

Noodlecut bypasses when blockY<signed16wrap(heightBias+4), squeezedDensity<=0,
or interpolatedtoggle<0. Otherwise T=(thickness-(-1))*.5, width=.05 ifT<0,
.1 ifT>1,else(T+1)*.05. Cut=max(abs(ridgeB*1.5)-width,
abs(ridgeA*1.5)-width); output=min(cut,squeezedDensity). Nativeworkinterpolated
toggle+58,thickness+b0,ridgeA+108,ridgeB+160; work+8 lowerbound. Added
applyBedrockNoodleDensityModel with exactfloat boundaries, consumedfield
validation/branch bypass and atomic errors. This accepts interpolated fields,
not freshpoint-noise samples as a replacement for interpolation.

Independentbedrock_noodle_density_export.py validates540cases over density
clamp/zero/sign, threebiases including32767 wrap, Ycutoffneighbors andsix
fieldsets. C checks malformedconsumedfield preservation and ignoredNULL/NaN
fields onbypass. Fresh GCC/optimized Zig pass26/26; no live processes remain.

**Next blockconsumer dependencies:**3353fc0 conditionally calls2c56d80 to add
structure-adaptation density. If resultnonpositive, calls33adeb0 onfluidstate
then addsfield+18 beforechecking signagain. Positivepath calls33afae0 on
generator+bf8 (solidtype selection) then346cd90. Negativepath uses Ythreshold
fluidstate+14 andflags+1c/+1d pluscallerflag toselectfluid/air registry blocks.
Do not infer aquifer/solid behavior from this outline; tracecallee functions.
Interpolationcorners via33afc00 andcaller3356550..33566dc still need full
axis/indexaudit before blockgrid composition. Existingrawdensity/noodle APIs
are stage models; no blocks generated yet.

**Newest implementation: noodle auxiliary fields33b0100.** Constructor346c070
names noodle(first-8),noodle_thickness(-8),noodle_ridge_a(-7),noodle_ridge_b(-7).
Each vector[1], verified singlefloat1 at346c168/346c38b and analogous ridge
constructors. Added pointer-freeBedrockNoodleNoise, named init and seeded
sampleBedrockNoodleNoiseModel. Firsttwo fields use originalcoords; lasttwo use
coords*float2.6666667461395264 (4409740) before bank2*float337/331.
Each normalizedfield clamps[-1,1]. Density<-150 bypasses allsampling.

**Default values established:** workctor33afca0 zeroes arrays then callsfill
withfloat1 fourtimes at33afe33/33afe51/33afe6f/33afe8d for1025cells. Thus
fresh skippedcells have(1,1,1,1), notzero. Constructoralso stores signed16wrap
(heightBias+4) atwork+8, exactbounds use still needs consumertrace. Modelpoint
returnsfreshdefaults for skippeddensity; it does not emulate arbitrary prior
mutablework contents. Independentbedrock_noodle_export.py validates126cases
over6seeds/7points/3densities including adjacentfloat below-150 andworldborder.
C additionally tests late malformedridge preservation andNULL-state bypass.
Fresh GCC/optimized Zig26/26; no live processes remain.

**Next interpolation path evidence:**3355d90 loads corners via33afc00
(call33564e1), writing8values atinterpolator+10..2c in native selected order.
3356550 firststage produces4values at+30/+34/+38/+3c with fractions localindex
*interpolator[+4c];3356620 nextstage produces2values at+40/+44;3356690 third
stage fills scalar+48. Callerthen calls**3353fc0 at335675c**. Need decode
axis/rateassignment and3353fc0 noodle/auxiliary/density/fluid/block handling
before implementingblockinterpolation. Existingraw-densityAPI does not yet
own/generate noodlegrids. Otherauxiliary346dd70/346de30/346def0 fields and
aquifers/surface/population remain required for completeworldgeneration.

**Newest implementation: integrated seeded rawdensity.** AddedBedrockDensityNoise
with seededOverworld generator, jagged state/spline storage, terrain16/16/8,
complete cave state and blending simplex. Initialization occurs at final address
because generator/spline members contain interior pointers; do not copy/move.
sampleBedrockRawDensityGridModel composes seeded8x8column grid and explicit
dispatch blending, native-scaled rawterrain grids, selected5x5pre-cave density,
seeded cave grid, top/bottom slides and explicit cached-density entries.
Result1025float X/Z/Y cells is rawdensity, not generated blocks. All-stage
errors preserve calleroutput, including late finalcache failure. No provider
state inference and no promotion of existing public terrain estimates.

Independentbedrock_raw_density_export.py composes separate Python stage oracles
to compare all3075float values of three complete seeded grids: seed1 origin
bottom-64/top320 absentcontexts;seed42(-13,19),bottom-65/top319 mixed all4
columnblend branches+cached-density entries;seed4294967297(17,-31),bottom7/
top327 same mixedmetadata. C checks complete outputs, capacity and latecache
error preservation. Fresh GCC/optimized Zig pass26/26; no live processes remain.
These fixtures validate model composition, not independent executed-game parity.
Modern far-jagged point-noise guards can still reject somecoordinates.

Next trace33b0100 auxiliary fields and their consumer,346dd70/346de30/346def0
arrays, native interpolation and postinterpolation cave/auxiliary combination,
aquifers/fluid/block selection, surface/population. Full Bedrock support remains
incomplete; rawdensity does not supply actual provider metadata or final world.

**Newest implementation: final rawdensity slides/cache.** Added
applyBedrockDensitySlidesModel: floor-div8 signedshort bottom/top separately;
top factor=(high-low-index-8)*.5. Below0 return-10;0..1 compute
(density-(-10))*factor-10;above1 unchanged. Bottom factor=index*float1/3;
0..1 compute(density-15)*factor+15;above1 unchanged. Index domain0..255
mirrors native unsignedbyte input, finite density/result required.

finishBedrockDensityGridModel applies these slides to1025 X/Z/Y cells then
existing33549b0 cached-density arithmetic from explicit per-cell metadata.
NULL cachearray selects no entries, without inferring world/provider state.
Absent-entry floats are ignored; presence must0/1. Temporary output supports
aliasing and preserves output on late errors. Independent
bedrock_density_slides_export.py supplies1435 scalar cases over5dimension
ranges/all41verticalcells/7densities plus3full mixed-cache finish grids.
C checks absentNaNs,in-place operation and invalid final-entry preservation.
Fresh GCC/optimized Zig pass26/26; no live processes remain.
Next compose seeded end-to-end rawdensity API/fixtures from existing column,
terrain grids, pre-cave,caves,slides/cache components. Full world/block/support
still requires auxiliary noise, interpolation/aquifers/surface/population and
outstanding provider/coordinate/parity work; these tests establish stage models.

**Newest implementation: composite seeded cave shaper and grid.** Added
ownedBedrockCaveNoise containing all16named fields through component states.
sampleBedrockCaveDensityModel implements33aecf0 sampling branches: density<-150
returns input without state/coords; otherwise roughness->spaghetti3D->entrance;
>=200 additionally cheese->layer->spaghetti2D->pillars. Then audited arithmetic
shapeBedrockCaveDensityModel(scale128). 2Dbase=float(signedheightBias)*.125.
shapeBedrockCaveGridModel derivesX/Z=(float(localquart)+float(chunk*4))*4,
Y=(float(floor(heightBias/8))+float(index))*8,5x5x41 X/Z/Y order. It uses
temporary output, supports aliasing and preserves output on late failures.

Independentbedrock_seeded_caves_export.py composes separate seeded primitive
oracles and shaper arithmetic:432points over6seeds/4positions/3dimension
biases/6densities;two1025-cell grids use patterned densities for allbranches,
one at world border. These are not yet complete pre-cave-to-final world terrain
fixtures. C tests compare allfloatbits, in-place grids, late-cell atomicity,
dense malformed pillar ignored on sparse path and NULL-state bypass. Fresh
GCC/optimized Zig pass26/26; no live processes remain.

**Corrected final-density dependency:** review3355c80..3355c97 proves33b0100
does not modify returned density. Caller places density in xmm6 before calling,
33b0100 saves/restores xmm6 (restore33b036d), writes four normalized/clamped
noise arrays at object+170/+1174/+2178/+317c, and caller ignores returnregisters.
3355c97 stores its original preserved xmm6. 346dd70/346de30/346def0 similarly
write separate auxiliary buffers in caller. These are required later for
block/world stages, but are not transformations of the rawdensity buffer.
Previous references to33b0100 as final density shaping were inaccurate.

**Next:** top slide33556d0 consumes signed dimension shorts+c8/+ca; floor-div8
both, factor=(floor(top/8)-floor(bottom/8)-index-8)*.5. Below0 return-10,
0..1 gives(density+10)*factor-10,above1 unchanged. Caller bottomslide uses
factor=float(index)*float(1/3),factor0..1 gives(density-15)*factor+15,
above1 unchanged (negativeindex branch15). Then33549b0 cached-density blend.
Implement these stages, explicit cachegrid metadata and seeded end-to-end
rawdensity validation. Provider inference/fullblocks/modern far-jagged still open.

**Newest implementation: pillars33af0a0.** Named pillar first-7 amplitudes
[1,1] verified3351329..3351397; pillar_rareness first-8,[1] at335154b..
33515ad; pillar_thickness first-8,[1] at3351745..33517a7. Added owned8Perlin
state and sampler. Rareness/thickness sample originalcoordinates. Pillar
samples(25X,float.3Y,25Z). R=(rareness+1)*.5, thenR=R+R (preserve rounding).
Width=(thickness+1)*float.55; result=((width*width)*width)*((pillar+pillar)-R).
If result>float.03 returnresult; otherwise **-FLT_MAX**, finite bitpattern
ff7fffff (rdata440a1ec). Not negative infinity. Constants44099c4=25,
4408f2c=float.55,4408ac0=float.03. Native result remains finite for ordinary
seeded data; explicit nonfinite intermediates fail without modifying output.

Independentbedrock_pillar_export.py checks42seeded samples across6seeds,
including1active pillar andworld-border coords, plus57scalar cases including
adjacentfloat cutoff values. C checks bad constructor and lastpillar octave
preservation. Python cave-body initializer generalized for explicit config
lists; existing entrance/layer/cheese fixtures unchanged. Fresh GCC/optimized
Zig pass26/26; no processes remain.

**Dimension base now resolved:** constructor335443f loads dimensionpointer,
3354443 signextends WORD+0xc8,335444a converts tofloat,3354451 multiplies
float.125, then3354483 storeswork+8. Thus baseElevation=raw signedbias/8,
including fractional values for nonmultiples; do not use floor gridY origin.
Work+c remains128. Every primitive cave field has seeded support now; next
compose aggregate state/branch-specific33aecf0 and independent point/grid
fixtures. Then top/bottom slides, cached density and33b0100 final processing;
full world/provider/far-coordinate parity remains incomplete.

**Newest implementation: entrance/layer/cheese.** AddedBedrockCaveBodyNoise
with owned entrance6/layer2/cheese14 Perlins, named constructor and selectable
sampling.3351230 config evidence: entrance33524e0..335253f first-7 amplitudes
[float.4,.5,1]; layer33525b6..33525f8 first-8,[1]; cheese335266f..33526c6
first-8,9slots `[.5,1,2,1,2,1,0,2,0]` (floatquads440c7b0/440c870 pluszero).
Cheese skips inactive slots but retains9slot octave weights; active span0..7
sets normalization using8, not7active entries or9total slots. Generic internal
cave-octave initializer uses native named bank/octet streams and float weights.

Entrance33aef80: sample at(.75X,.5Y,.75Z); t=(Y-(-10))*float.025;
fade=.3 ift<0,.3-t*.3 if0<=t<=1,else0; output=(noise+fade)+float.37.
Layer call inside33aecf0 samples(X,Y*8,Z), returns rawnormalized noise (square
and*4 remain in cave-shaper composition). Cheese33afa10 samples(X,Y*float
.6666666865348816,Z), addsfloat.27000001072883606, clamps[-1,1]. Sampling
preserves native operation order and output on invalid/nonfinite consumed data.

Independentbedrock_cave_body_export.py provides234 vectors across6seeds,
all3fields/13positions including +/-30M and adjacententrance fade Y=-10/30.
C also checks constructor preservation, malformed last cheese octave and
invalid field selection. Fresh GCC/optimized Zig pass26/26; no processes.
Next pillar33af0a0 and named config/vector audit for bundle0/38/70, then seeded
branch-specific cave composition and grids. Remaining full terrain steps include
slides, cached-density/final33b0100, provider inference and modern far-coordinate
semantics. Existing primitive tests do not prove full native world parity.

**Newest implementation / helper-label correction:**33af6b0 is spaghetti2D;
33aef80 is cave entrance. Earlier notes and BedrockCaveTerms labels had these
swapped. Corrected struct names in the SAME positional order and corresponding
shaper references; arithmetic/180shaper fixture outputs are unchanged.
Correct sparse shaper initial=min(spaghetti3D+roughness,entrance); dense path
additionally min(spaghetti2D+roughness,...). OldTEMP/cubiomes-cave-2d.asm
contains entrance; newcubiomes-spaghetti-2d.asm contains actual2D helper.

AddedBedrockSpaghetti2DNoise, constructor, seeded sampler and explicit
combineBedrockSpaghetti2DModel. Constructor vectors all[1]: shape-7,
elevation-8,modulator-11,thickness-11 (3351981/3351b81/3351d81/3351f3c).
Four ownedtwo-Perlin banks use shared internal initialization/sample helpers.
Modulator and thickness sample(X+X,Y,Z+Z). Rarity buckets .5 below-.75,
.75 below-.5,1 below.5,2 below.75,otherwise3. Shape samples originalcoords
multiplied by separately rounded1/rarity. Width=thicknessNoise*
float.34999996423721313+float.949999988079071.
Horizontal=abs(shapeNoise*rarity)-width*float.08299999684095383.

Base elevation is workobject+8. If abs(base-8)>floatFLT_EPSILON, sample
elevation at(X,0,Z), then target=((elevation+1)*.5)*(8-base)+base; otherwise
target=base and skip elevation noise. Vertical=abs(target-Y*.125)-width;
result=clamp(max((vertical*vertical)*vertical,horizontal),-1,1).
All nativefloat boundaries retained; consumed inputs guarded/atomic errors.
Independentbedrock_spaghetti2d_export.py provides648 explicit arithmetic
cases, adjacentfloat rarity boundaries and84seeded samples across6seeds,
includingworld-border inputs and base-8/8. C checks bad late elevation
sample preservation and bypass with malformed elevation state. Fresh GCC and
optimized Zig pass26/26 suites; no live processes remain.

Next entrance33aef80: samples cave_entrance at(X*.75,Y*.5,Z*.75), returns
noise + verticalFade +float.37, with t=(Y-(-10))*float.025,
verticalFade=.3 for t<0,.3-t*.3 for0<=t<=1,otherwise0. Confirm constructor
amplitude vector at335248c..335253f before porting. Then cheese/pillar/layer,
seeded shaper/grid and slides/cached density/final output. Work+8 dimension
derivation still needed for automatic seeded composition; modern far-coordinate
point-noise semantics/provider inference remain open requirements.

**Newest implementation: seeded spaghetti3D.** AddedBedrockSpaghetti3DNoise
(4x2 ownedPerlins), initBedrockSpaghetti3DNoiseModel, seeded sampler and
explicitcombineBedrockSpaghetti3DModel. Constructor3351230 verifies all4
amplitude vectors[1]: shape1/shape2 first-7 at3352026/3352110,
rarity first-11 at33521fa,thickness first-8 at33522c3, each calls3053e70
after constructing a singlefloat1 range. MD5 named suffixes spaghetti_3d_1,
spaghetti_3d_2,spaghetti_3d_rarity,spaghetti_3d_thickness.

Sampling33af3c0: rarity at(X+X,Y,Z+Z), buckets .75 fornoise<-.5,1 for<0,
1.5 for<.5,otherwise2 (ties upper). Thickness at originalcoordinates:
noise*float.011500000953674316+float.07649999856948853. Compute reciprocal
float1/rarity, multiply coordinates individually; sample shape2 then shape1.
Return clamp(max(abs(shape2*rarity)-thickness,abs(shape1*rarity)-thickness),
-1,1). Primitivefloat order and guard/error atomicity preserved.

Independentbedrock_spaghetti3d_export.py generates275 scalar threshold/
thickness/clamp fixtures (adjacentfloats at-.5/0/.5) and42 seeded samples
across6seeds including +/-30M coordinates. C additionally tests constructor
preservation, malformed last shape octave and invalid scalar fields. Shared
internalsingle-octave pair initializer/sampler now also used by roughness;
its prior42 fixtures remain green. Fresh GCC/optimized Zig pass26/26 suites;
no live processes remain. Next full decode33aef80 and amplitude audit of
spaghetti2D fields+a8/+e0/+118/+150, then entrance/pillars/layer/cheese and
seeded cave-grid composition. Full terrain remains incomplete.

**Newest implementation: seeded roughness.** AddedBedrockCaveRoughnessNoise,
initBedrockCaveRoughnessNoiseModel andsampleBedrockCaveRoughnessModel. Four owned
Perlins, two named single-active-octave DoublePerlins: spaghetti_roughness
first-5 and spaghetti_roughness_modulator first-8, amplitude vectors[1].
Native constructor sites335238c/3352455 and singlefloat initializer335235e/
3352427 establish those configs. Each uses full64 rootfactory pair, named
field stream, two bankfactory pairs then octave_-5/-8 named streams. Existing
modern float Perlin constructor/sample math; normalization float((1/6)/
double(float(.1*2))). Sample modulator first, roughness second; result
(.4-abs(roughness))*((modulator+1)*.05). Errors preserve output/state.
Independentbedrock_cave_roughness_export.py validates42 samples across6seeds,
including +/-30M coordinates. C additionally checks init error preservation
and a late malformed octave. Fresh GCC/optimized Zig pass26/26; no processes.

**Cave constructor resolved:** factory33578d0 at3357b48 calls**3351230** with
root factory and temporaryrbp+3c0. Later3357ce9 invokes33581d0 to move this
into factoryoutput+78 = generator+1d0.3358620 handles climate, not caves.
3351230 finally calls3352de0 to gather16 temporary DoublePerlins in order;
3352de0 confirms contiguous56byte (0x38) field stride. SavedTEMP
cubiomes-cave-noise-init.asm, cubiomes-cave-noise-move.asm,
cubiomes-noise-factory.asm. Static read-only only; no binary execution.

| Cave bundle offset | Native named stream suffix | First octave |
| --- | --- | --- |
| 000 | pillar | -7 |
| 038 | pillar_rareness | -8 |
| 070 | pillar_thickness | -8 |
| 0a8 | spaghetti_2d | -7 |
| 0e0 | spaghetti_2d_elevation | -8 |
| 118 | spaghetti_2d_modulator | -11 |
| 150 | spaghetti_2d_thickness | -11 |
| 188 | spaghetti_3d_1 | -7 |
| 1c0 | spaghetti_3d_2 | -7 |
| 1f8 | spaghetti_3d_rarity | -11 |
| 230 | spaghetti_3d_thickness | -8 |
| 268 | spaghetti_roughness | -5 |
| 2a0 | spaghetti_roughness_modulator | -8 |
| 2d8 | cave_entrance | -7 |
| 310 | cave_layer | -8 |
| 348 | cave_cheese | -8 |

All names have minecraft: prefix. Roughness amplitude vectors decoded[1];
other vectors still need length/value audit before porting initialization.
First6 fields use inlined two-bank initialization; remaining10 call3053e70.
Next prioritize seeded spaghetti3D and validate its rarity/thickness/shape
samples before assembling seeded cave terms and shaper. Full caves, later
density stages, provider inference and modern far-coordinate behavior remain
unfinished requirements.

**Newest cave-shaper implementation/evidence.** AddedshapeBedrockCaveDensityModel
for33aecf0 from explicit consumed helper outputs. Density<-150 returns input
without consuming terms/scale. Else initial=min(spaghetti3D+roughness,
spaghetti2D). Density<200 returns min((initial*scale)*5,density). Dense path:
t=(density-200)*float1.28; fade=.5 for t<0, .5-t*.5 for0<=t<=1, otherwise0.
layer=(layerNoise*layerNoise)*4+(fade+cheese).
result=max(min(entrances+roughness,initial,layer),pillars)*scale.
Native float operation boundaries preserved; finite consumed data/result
required, unused branch fields ignored, errors atomic.180 independent Python
vectors (12density values including adjacentthreshold floats,3scales,5term
sets) and branch/error tests pass. Fresh GCC/optimized Zig26/26; no processes.

Native generator constructor3354170 creates16byte cave work object at
3354479..3354488: +0 points to generator+1d0 noise bundle; +8 stores dimension
derived xmm6; +c isfloat128. Density shaper uses this +c scale. Work object's
noise bundle offsets below are relative to generator+1d0, not to full generator.
Shaper scratchTEMP/cubiomes-cave-shaper.asm; constructor scratch
cubiomes-modern-generator-init.asm. Constants440a164=-150,4409b98=200,
4409884=5,4409230=float1.28.

**Roughness helper33af280:** sample normalized DoublePerlin at bundle+2a0
(banks2a0/2b8, amplitude2d0), original coordinate triplet. Compute
modulation=(noise+1)*float.05. Sample DoublePerlin+268 (banks268/280,
amplitude298) at original coords. Return `(float.4-abs(noise))*modulation`.
These use modern two-bank sampling, not legacy grid Perlin. Resolve named
parameters in33578d0 next; no seeded roughness implementation yet.

**Spaghetti3D helper33af3c0 partial decode:** rarity DoublePerlin+1f8 at
(X+X,Y,Z+Z) selects rarity .75 below-.5,1 below0,1.5 below.5,otherwise2.
Thickness DoublePerlin+230 at original coords gives
noise*float.011500000953674316+float.07649999856948853. Two shape fields
DoublePerlin+1c0 and+188 sample coords*(1/rarity), each abs(noise*rarity)
minus thickness; take max and clamp[-1,1]. Original helper performs reciprocal
then multiplication, not direct coordinate division. Native assembly inspected;
seed configuration and code implementation still pending.
Other helper assemblies savedTEMP/cubiomes-cave-2d.asm (33aef80) and
cubiomes-cave-cheese.asm (33afa10), not fully decoded yet. Next trace factory
33578d0 named configurations, implement roughness then remaining helpers,
then seeded cave-grid composition/slides/cached-density/final-output stages.

**Newest implementation: column-grid blending and pre-cave density.**
sampleBedrockTerrainColumnGridModel builds native8x8 quart columns at
(chunkX*4-2,chunkZ*4-2), X outer/Z inner. Explicit64-entry blend metadata
selects absent context(copy), cached context(existing350a9e0 model), absent
legacy patch(outeroffset add/sub rounding), or present legacy patch(seeded
blending simplex/patch interpolation/conversion). Only offset/factor/jagged
fields are overwritten. No storage/provider inference; NULL metadata explicitly
selects context-absent behavior, not assumed actual-world state.

combineBedrockTerrainDensityGridModel accepts raw first/second/selector grids
and a containing8x8 column grid. Native5x5 density columns start at chunk*4
(typically local2,2), Ycells floor(dimensionShort/8)..+40. Each selected column
supplies offset/factor/noise-modulated jagged to exact pre-cave combination.
Output is1025float cells, X/Z/Y order; no cave, slides or final density step.
Both APIs use temporary storage and preserve outputs on late failures.

Independentbedrock_density_grid_export.py composes separate Python climate,
splines, jagged, dispatcher branches, terrain grids and combination. Three
seeded fixtures (seed1 absent context;42 and4294967297 mixed branches) compare
all1920column floats and3075density floats. Tests also inject invalid final
column dispatch and final density cell to check atomicity. Fresh GCC and
optimized Zig pass26/26; no live processes remain. Public full world terrain
is not integrated yet. Next cave33aecf0 with constructor/noise dependencies,
then slides/cached-density/final33b0100. Modern point-noise large-coordinate
conversion and storage/provider state remain separate open requirements.

**Newest implementation: seeded unblended column.**
sampleBedrockTerrainColumnModel takes seeded Overworld generator, same-seed
BedrockJaggedNoise and default jagged spline, and original integer quartX/Z.
Composes existing named climate shift (X=quartX+shift(qX,0,qZ)*4;
Z=quartZ+shift(qZ,qX,0)*4), climate C/E/W/T/H at warpedX/Z, folded ridge,
native offset spline minusfloat.50375, factor spline*128, jagged spline and
33ad920 contribution at ORIGINAL quartcoords. Returns named ten-float record
in native order warpedX,warpedZ,C,W,E,offset,factor,jagged,T,H. Atomic on errors;
explicit unblended state, no provider/cache dispatch. Existing public biome
and estimate paths remain as before.

Independentbedrock_terrain_column_export.py composes separate Python named
climate, offset/factor/jagged graph and jagged noise oracles.72 ten-field
fixture records across6seeds and12coordinates include3 nonzero jagged outputs.
C compares all720floatbits, plus invalid quart/domain preservation. Fresh GCC
and optimized Zig pass26/26. No live processes remain. Next native8x8 grid
at chunkquartorigin-2, blending dispatcher33547b0 and selected5x5 columns
for pre-cave density. Modern point-Perlin conversion guard still limits far
jagged coordinates; caves/slides/finaloutput remain unfinished.

**Newest implementation: native default jaggedness spline.** Added
createBedrockJaggednessSplineModel using shared nativefloat Hermite evaluator.
Decoded graph outer continentalness(-.11->0,.03->erosion(.5,0),
.65->erosion(1,1)), all derivatives0. Erosion helper32178a0(lowHigh,highMid)
has knots-1->ridge(1,highMid),-.78->ridge(lowHigh,0),-.5775->same latter ridge,
-.375->0. Ridge3217d70(high,mid) uses global526bbe0 float
**.19999998807907104**, midpoint=(that+526bbe4 float
**.6999999284744263**)*.5, final knot1. Values0,weird(mid),weird(high), with
nonpositive magnitude represented as fixed0. Midpoint initialization at321819f
adds the two decoded floats then multiplies.5. Weird helper32181d0(magnitude)
has knots-.01/.01, values magnitude*float.63 and magnitude*float.3, derivative0.
Erosion/ridge/weirdness axis selectors match C/E/ridges/W coordinate order.

Constants decoded:4409f88=-1,4409f50=-.78,4409f14=-.5775,4409ec8=-.375,
4408f94=.63,4408d8c=.3,4409df4=-.01,44089f0=.01. Scratch native functions
TEMP/cubiomes-jagged-erosion.asm and cubiomes-jagged-ridge.asm. All binary
inspection static/read-only. Independentbedrock_jagged_spline_export.py defines
the decoded graph separately and generates2241 floatbit fixtures (2205cartesian
points plus36 adjacentfloat knot cases), tested inbedrock_float_spline.
Fresh GCC and optimized Zig pass26/26. No live processes remain.
Next compose seeded40byte climate columns, apply existing dispatcher blending,
then8x8 grid/cave/density stages. Modern point-noise conversion-domain guard
still prevents claiming complete jagged world-border parity.

**Newest seeded jagged noise implementation.** Added pointer-free32-Perlin
`BedrockJaggedNoise` independent of existing46-Perlin climate storage.
Named minecraft:jagged MD5 halves f902c0a7c9daa994/71ecd96a8da5e503; full64
root factory pair, then two bank factory pairs, each16 octave named streams
octave_-16..octave_-1. Float weights2^(15-i)/65535, frequencies2^(i-16),
normalization float((1/6)/double(float(.1*(1+1/16)))). Seeded contribution
uses original integer quart coordinates*6000, existing nativefloat DoublePerlin
sampling, coefficient<=0 short-circuit, otherwise coefficient*.5 when noise<=0,
then coefficient*noise. Output/errors atomic. Existing climate state unchanged.

Independent `bedrock_jagged_export.py` validates216 cases over6seeds,6points
and6coefficients, including signedzero/disabled, tinypositive coefficients,
positive/negative noise and large coordinates within conversion domain. C
also verifies init errors, late invalid octave preservation and disabled-noise
short-circuit. Fresh GCC/optimized Zig pass26/26. No live processes remain.
**Not complete world-border support:** modern sampleBedrockPerlinFloatModel
still rejects out-of-int32 floor inputs, reachable at quart*6000 then upper
octave frequencies. Must inspect modern conversion separately before removing
that guard; prior legacy-grid branch evidence does not suffice.

**Jagged graph constructor trace:** full3213280 saved TEMP
`cubiomes-default-terrain-graphs.asm`. Final graph outer node array built around
321406b..321412a: C=-.11 ->fixed0; C=.03 ->32178a0(.5,0);
C=.65 ->32178a0(1,1); zero derivatives. Helper32178a0 accepts magnitudes in
xmm2/xmm3, calls3217d70(1,second) and3217d70(first,0), then constructs nested
nodes. Need decode its remaining locations and3217d70 before claiming graph
equivalence with Java createJaggednessSpline. Then seeded column triplet
construction/blending and cave/density pipeline remain next.

**Newest column producer resolution.** Concrete generator constructor3354170
installs main vtable **5241208** (write33541fa); pointer at+178 resolves to
**3354d20**. It converts chunk coords to quarts, subtracts2 on each axis,
allocates8x8 records of40bytes, loops X outer/Z inner. Per column calls
**33ad300** on generator+870 (climate object), then **33547b0** with the three
fields at output+14/+18/+1c; copies the returned triplet back before storing
the record. Thus existing terrain blend arithmetic composes with column data,
but its third input here is already the jagged noise contribution.

33ad300 calls **33ada20** to fill the40byte record. Layout:
0/4 warped quart X/Z;8 continentalness;0c weirdness;10 erosion;14 offset;
18 factor;1c jagged contribution;20 temperature;24 humidity. Native shifted
noise warp and C/E/W sampling match the already implemented climate path.
33ada20 computes raw offset through32183d0, factor through32184d0.
33ad300 evaluates jagged spline through**32185e0** using C,E,W, passes its
coefficient and original integer quart coords to**33ad920**, stores result1c.
Finally samples temperature/humidity using warped coordinates.

**33ad920 exact jagged contribution:** coefficient<=0 returns positive0
without noise sampling. Otherwise converts original integer quartX/Z tofloat,
multiplies each by **6000** (rdata4409c90), samples second Perlin octave bank
at `(x*float1.0181268453598022,0,z*same)`, then first at `(x,0,z)`, adds
second+first, multiplies DoublePerlin amplitude. If result<=0, coefficient
multiplies by.5 first; output=adjustedCoefficient*noise. Do not multiply noise
by.5 before coefficient: native rounding boundaries distinguish them.

**Jagged initialization evidence:** constructor33abd10 uses string
`minecraft:jagged` at43df340, named stream call33acac1->32198d0. Creates
64byte amplitude vector by four copies of float quad440c790=(1,1,1,1), then
calls3053e70 at33acbbe with first octave **-16**. 33acf00 moves the two banks
and amplitude into climate+150/+168/+180. Default terrain graph constructor
**3213280** is called on climate+188 at33ad249; its jagged evaluator32185e0
selects variant at graph+1d0 and spline object near graph+170. Need decode
the default graph construction before claiming existing Java jagged graph
matches. Existing Bedrock climate only owns46 Perlins; jagged adds32.

3470b60 is ownership/view composition, not numeric column transformation:
moves8x8 grid origin/stride/storage and associated helper state into output.
3355d90 receives its column view rather than producing it. Next decode3213280
and add native seeded jagged/column model, then cave dependencies. Static
read-only research; no client execution or runtime changes this turn. Latest
validation remains26/26 GCC/optimized Zig; no live processes remain.

**Newest finite coordinate-overflow implementation.** Native legacy-grid floor
first cvttss2si converts to int32; when the result equals INT32_MIN it retains
the original float instead of applying mathematical floor. A later conversion
therefore masks to lattice0, and subtracting the retained float gives frac0.
This includes positive >=2^31, negative <-2^31, and exact -2^31. Added portable
`terrainTruncate`/`terrainFloor`, avoiding undefined C casts. Reference-Y uses
sentinel truncation directly; quantization uses native floor. Nonfinite
coordinates/quotients remain explicit model errors. Modern point sampling is
unchanged; this fix applies to the legacy terrain grid machinery.

Independent Python now transcribes these branches; fixtures expand80->128
with conversion-boundary and world-border scales, 2D/general and all flags.
Density fixtures expand3->4 full triplets, adding seed1 world-border chunks
(1875000,-1875000), bias-64. Fresh GCC and optimized Zig pass26/26 suites.
Previous finite legacy-grid world-border conversion limitation is superseded.

**Column producer refinement.** Inspected3355d90: its R9 already contains
the column view passed onward to3355770; it is not the producer. Saved TEMP
`cubiomes-density-column-caller.asm`. Query3244ad0 converts packed chunk X/Z
to quart origins (shift16-block then floor-divide4), obtains helper view via
3095530 with generator+38, invokes generator virtual+178, then3470b60 combines
the returned object/view into the result. Next resolve concrete virtual+178
and trace actual column fields14/18/1c. Caves/full pipeline remain unfinished.
No live processes remain.

**Newest implementation: density input grids and pre-cave combination.**
Caller `0x3355770` takes signed dimension short +0xc8, computes floor(short/8),
and uses `(chunkX*4, floor(short/8), chunkZ*4)` as shared float origin. Selector
object generator+0x1a8 samples first (call33558ef), with steps float bits
`4108e1e5,4088e1e5,4108e1e5` = 8.555150032043457,4.2775750160217285,
8.555150032043457. First and second objects generator+0x158/+0x180 use
`442b1a5e` = 684.4119873046875 on all axes, calls335593f/3355977.
All are 5x5x41, X/Z/Y order. Implemented in
`sampleBedrockTerrainDensityInputsModel`, with temporary output for atomicity.

At3355aad..3355bb9, scale first/second by1/512, alpha=selector*float.05+.5;
below0 choose first, above1 choose second, otherwise native lerp. Absolute
cellY=floor(short/8)+verticalIndex. Column record stride40 has floats +0x14,
+0x18,+0x1c; gradient=`((1-float(cellY*8)/128)+field14+field1c)*field18`.
Multiply positive gradient by4 (otherwise1), add mixed grid, pass to cave
shaper33aecf0. Implemented in `combineBedrockTerrainDensityModel` with explicit
fields; **their producer/semantic transformation is not established here**.
Do not assume field1c is an unmodified spline jaggedness coefficient.

Independent `bedrock_density_inputs_export.py` provides 378 scalar cases and
three complete 3x1025-cell triplets (seeds1,4294967297,0; dimension biases
-64,-65,7), including negative floor division and asymmetric selector scales.
C tests cover invalid fields/domains and atomic failure in the final octave
of the second main grid. Fresh GCC and optimized Zig pass26/26 suites.

**Known domain gap:** grid kernel currently guards signed-int32 floor inputs.
Native cvttss2si has explicit sentinel branches outside that range; scaled
coordinates can reach those branches before the world border. This model
rejects them, so world-border terrain parity remains unfinished. Decode and
implement finite overflow conversion behavior with independent fixtures.

Density caller xrefs:33551cb in33550b0,3355f3e in3355d90. First caller obtains
column view via3244ad0 into a temporary, constructs cave work state33afca0 from
generator+648 and auxiliary state346ca20 from+728, then calls density3355770.
Next inspect3355d90 and column producer/cache query3244ad0; caves/slides/final
output remain unimplemented. No live processes remain.

**Newest implementation: named terrain and octave grids.**
`initBedrockTerrainNoiseModel` initializes the full64 root xoroshiro, takes its
first two words, XORs MD5 big-endian halves for `minecraft:terrain`
(`1ee555222ef96f14/e2bedfdbebe43d33`) with the usual zero-state fallback,
then sequentially initializes 16 first, 16 second and 8 selector records from
that one stream. Each has flags 1/1/1 and referenceY zero (`0x304fb50`).
Portable state owns no interior pointers.

`sampleBedrockTerrainOctaveGridModel` implements `0x30500d0`: clears a temporary
volume, starts frequency 2^-skip, visits records skip..count-1 in order, scales
the supplied steps by frequency, invokes the additive grid kernel, then halves
frequency. Native grouped skip arithmetic is equivalent for this model's
0..64 count range. Fully skipped/empty sampling produces positive zeroes.
Input guards and temporary output provide atomic errors/alias support; invalid
skipped records are not inspected. Explicit models do not infer world state.

Independent `bedrock_terrain_octave_export.py` transcribes named seed construction
and accumulation, providing six portable-state hashes and 147 complete-cell
fixture volumes: all three groups, skip0/3/8/count, 2D/3D, and three full
5x5x41 volumes. Those full volumes use explicit scales, not yet all scales
derived from the density caller. C tests additionally check skipped invalid
records, empty output, late-octave failure preservation and aliasing. Fresh
GCC and optimized Zig both passed all 26 suites. No processes remain.
Next derive exact caller `0x3355770` origins/scales, grid combination and base
gradient before implementing cave/slides/cached-density/final-output stages.

**Newest grid kernel implementation.** `addBedrockTerrainPerlinGridModel`
implements native `0x304f100` for explicit legacy records, origin, shape,
steps, frequency and additive output. General branch preserves cache across
columns and original fadeY independently of substituted gradientY. Separate
2D branch (`use2D && sizeY==1`) ignores Y and hashes `p[p[p[ix]]+iz]`.
Its dot is Z*gz+X*gx. X interpolates normally, but Z interpolation computes
`delta * ((6*z-15)*z+10)` first, then multiplies by `(z*z)*z`, then adds
the low row. This differs in rounding from precomputing the complete fade.

Portable model validates a duplicated permutation bijection, finite inputs,
int32 floor domain, positive frequency and positive stepY when general-path
quantization is enabled. A temporary buffer preserves output on late failures
and allows aliasing inputs. These are explicit model guards, not claims about
all malformed native inputs. No octave wrapper or seeded density integration
yet. Independent `bedrock_terrain_grid_export.py` generates 80 cases over two
streams/all flag combinations/five geometries, including negative truncation,
repeated-cell/column-cache behavior, 2D/general and world-edge coordinates.
Tests check full output bits plus invalid inputs, aliasing and atomic errors.
Fresh GCC and optimized Zig pass 26/26; no live processes remain.

**Gradient representation resolved:** `0x427b560` is 48 float32 values and
`0x427b620` is 48 int32 values. Correctly decoded vectors compare numerically
equal. Existing C gradient vectors can be reused for the general grid helper.
Next implement octave wrapper `0x30500d0`, named terrain 16/16/8 construction
and independent grid-accumulation fixtures before composing full density.

**Newest implementation: legacy terrain Perlin initialization.** `0x304edf0`
copies the 12 config bytes to +0x80c, then initializes 0..255 and performs
256 swaps j=i+RNG.virtual[+8](256-i). Immediately copies the finalized p[i]
to p[i+256]. Added `BedrockTerrainPerlin` / `initBedrockTerrainPerlinModel`
(compact portable representation, not ABI layout). Independent exporter
`bedrock_terrain_perlin_init_export.py` and C tests validate eight input
streams, full permutations and duplicates, top-24-bit float offset arithmetic,
final RNG states, all flag combinations and atomic invalid-input handling.
Fresh GCC and optimized Zig builds both passed all 26 suites.

Decoded legacy gradient triples at `0x427b560` are:
`(1,1,0),(-1,1,0),(1,-1,0),(-1,-1,0),(1,0,1),(-1,0,1),`
`(1,0,-1),(-1,0,-1),(0,1,1),(0,-1,1),(0,1,-1),(0,-1,-1),`
`(1,1,0),(0,-1,1),(-1,1,0),(0,-1,-1)`.
This matches the existing C gradient vectors. Reading modern address
`0x427b620` as 48 floats did not compare equal; its representation must be
established before treating that raw comparison as a semantic difference.
Next: separate 2D kernel branch, then independent float32 grid oracle and C
sampler preserving vertical cache/quantization. No client code was executed.

**Newest constructor/gradient checkpoint.** Record constructor `0x304ed20`
consumes three virtual RNG +0x28 nextFloat draws, multiplies by float 256,
and forwards X/Y/Z offsets plus RNG/config to **`0x304edf0`**. That helper's
shuffle and config mapping remain the next decode target. Modern Perlin's
three-double initializer must not be reused without establishing equivalence.
Gradient helper `0x304f860` loads triples from **`0x427b560`**, indexes
`(hash & 15)*12`, dots Y then X then Z, and produces X-interpolated values
in Y-low/Z-low, Y-high/Z-low, Y-low/Z-high, Y-high/Z-high order. Caller
interpolates Y then Z. Compare table values with modern table `0x427b620`;
different addresses do not yet establish different contents. See
[resume handoff](bedrock-resume.md) for the consolidated state and next steps.

**Newest octave-grid trace.** Wrapper `0x30500d0` clears the output volume,
reads total count at object +0 and initial skip index at +4. Frequency starts
1, halves for each skipped octave (optimized groups of eight multiply by
1/256), then visits records from skip to count at stride **0x818**. Each
iteration multiplies the three supplied scale floats by frequency, calls
grid kernel **0x304f100**, then halves frequency. Kernel multiplies its
result by `1/frequency` before adding to the shared output. Do not assume
the modern DoublePerlin amplitude/frequency representation matches this.

Kernel `0x304f100` record layout starts three float offsets +0/+4/+8 and
512 int32 permutation entries +0x0c. Extra fields: +0x80c byte gates vertical
quantization/cache branch, +0x80d byte selects special initial-Y behavior,
+0x810 float determines reference Y calculation, +0x814 byte enables a
separate 2D fast path when Y size equals one. Main volume order is X outer,
Z middle, Y inner. X/Z positions compute float `(index+origin)*scaledStep`
then add offset before floor/frac. General Y does the same, but gradient
arguments can be modified separately from the Y fade fraction.

When +0x80c false, kernel recomputes gradient intermediates using unmodified
fractions each cell. When true and +0x80d true with trunc(Y) matching the
reference integer, it substitutes reference-Y fraction (computed initially
from scaledStepY*record[+0x810]+offsetY). Otherwise it recomputes only when
masked Y integer differs from a retained prior value, quantizing gradient Y
as `fracY-floor(fracY/scaledStepY)*scaledStepY`. Cached intermediate values
then combine with the current Y fade. The retained Y index is initialized
once before X/Z loops; inspect carefully before assuming reset per column.
Helper **0x304f860** produces the cached X-interpolated gradient values.
Pointwise calls to existing `sampleBedrockPerlinFloatModel` would omit this
behavior and are not validated substitutes. Distinct 2D branch begins
`0x304f191`; general branch begins `0x304f41b`.

Terrain triple constructor **0x304fb50** creates 16,16,8 octave objects at
offsets 0,+0x28,+0x50 on one supplied RNG. Each configuration is initialized
with first two bytes 1/1, Y float 0 at +4, and last byte 1 at +8. It calls
**0x304fe30**, which constructs records sequentially through **0x304ed20**.
Need confirm exact config-to-field and RNG draw correspondence there. This
triple is built from named `minecraft:terrain` in the previously traced
factory, distinct from eight-octave `minecraft:blending` simplex.

Scratch files in TEMP: `cubiomes-octave-grid.asm`, `cubiomes-perlin-grid.asm`,
`cubiomes-octave-grid-init.asm`, `cubiomes-octave-grid-config.asm`. Next decode
`0x304ed20` and `0x304f860`, write independent grid oracle with repeated-Y
and negative-coordinate cases, then port the full grid behavior. No runtime
changes/tests in this research continuation; latest validated state remains
26/26 GCC/Zig and eight probe/parser regressions. No live processes remain.

**Newest full-density dependency trace.** Static assembly `0x3355770` saved
to `$env:TEMP/cubiomes-density-assembly.asm`. It calls octave-grid sampler
**0x30500d0** three times (`0x33558ef`, `0x335593f`, `0x3355977`), generating
5x5x41 grids. Main cell loop combines first two grids with a clamped alpha
from third (`grid*0.05+0.5`), multiplies by the native scale, adds a base
terrain-gradient contribution (positive gradient multiplied by 4), then calls
cave shaper **0x33aecf0** at `0x3355bbd` through generator +0xc28.
Native top slide **0x33556d0** runs next (`0x3355bcd`), followed by bottom
slide; cached-density blending follows at `0x3355c06`. Three optional
auxiliary noise calls at `0x3355c2d/4a/67` target `0x346dd70/de30/def0`
when density meets a threshold; final output stage **0x33b0100** runs at
`0x3355c80`. The final stage itself samples additional noise (scratch
`cubiomes-density-output.asm`); do not assume it merely stores density.

Cave shaper `0x33aecf0` returns input immediately when input < **-150**
(constant RVA `0x440a164`). Otherwise it calls `0x33af280`, `0x33af3c0`,
`0x33aef80`; sums first two and takes min with third. Input < **200**
(`0x4409b98`) uses a shorter path multiplying by instance +0x0c and **5**
(`0x4409884`) then min with input. Higher input calls `0x33afa10`, builds
a clamped fade from `(input-200)*float(1.28)` (`0x4409230`), adds sampled
noise from bundle +0x310/+0x328 with factor +0x340, and calls `0x33af6b0`
and `0x33af0a0` for further min/max shaping. Exact helper semantics and
seeded construction remain to trace; addresses are evidence, not complete
cave parity. Prior village fallback tests cover their separate analytic scan,
not this full octave/cave/output chain.

Top slide `0x33556d0` independently confirms the existing village model's
native operation order: raw build bound shorts -> floor division by 8,
slide `(top-bottom-index-8)*0.5`; negative returns -10; [0,1] computes
`(density-(-10))*slide-10`; >1 returns density. No implementation change
needed from this trace. Next implement the grid sampler and seeded cave/output
noise chain before claiming full terrain heights. No runtime/tests changed
here; latest 26/26 GCC/Zig plus eight probe/parser tests remain green evidence.

**Newest density-path checkpoint.** Native `0x33549b0`, called at
`0x3355c06` in `0x3355770`, queries the +0xc40 blend context for each quart
column. Valid context maps column by `dx*0x850 + dz*0x214`. Vertical index
is requested cell minus floor(context short at +0x28 / 8); only indices
0..40 are used. Each vertical record at column +0x0c+index*8 holds float
density and a presence byte at +4. Absent context, invalid index or absent
record leaves source density unchanged. Present records use raw column
distance at +0 scaled by float **1/3** (RVA `0x4408dd0`), clamped [0,1].
Cached density scales by **64** (RVA `0x4409ab8`); native output order is
`(source-cached*64)*weight + cached*64`, each operation binary32.

Implemented that valid-entry arithmetic as `blendBedrockCachedDensityModel`.
Finite inputs, atomic errors; caller supplies valid record inputs and handles
presence/index. No cache discovery or seeded density assembly implied.
Extended independent `tests/bedrock_blending_export.py` with 140 vectors:
five densities, seven raw distances (negative/clamp/nextafter boundary),
four cache values. Existing blend fixture header now includes density
expectations; C suite checks exact bits and invalid arguments. Both builds
succeeded; **all 26 suites pass GCC and optimized Zig**. No live handles.

Branch-selection research: constructor `0x3354170` initially zeroes +0xc38
and +0xc40; destructor `0x33546d0` cleans their separate types. Factory
`0x3356b20` reads +0xc40 at `0x3357682`, but does not establish activation.
Literal +0xc40 store candidate `0x33c8df2` is an RBP-relative stack write,
not a generator member setter. Vtable helpers `0x3354b10`, `0x3354bc0`,
`0x3354d20` examined but did not establish the setter. Do not infer that
context never activates from the initial null value or incomplete scans.
Scratch `cubiomes-generator-context-selector.asm`, `cubiomes-generator-setup.asm`,
`cubiomes-generator-height-query.asm`, `cubiomes-blend-context-setup.asm` are
investigation labels only. Next trace density assembly `0x3355770` and
actual context activation before replacing public height-estimate paths.

**Newest implementation: composed seeded legacy patch path.**
`applyBedrockLegacyTerrainPatchModel` accepts unshifted parameters, initialized
blending noise, optional explicit corner array, quart position and patch
quart origin, raw dimension short. Quart X/Z limited to +/-7.5M; present
patch requires local X/Z=position-origin in [0,3]. Perturbation samples at
float `(quart+local)*3+1.5` per axis (native adds local to absolute quart
before scaling), then multiplies raw simplex by float 1/255 and float 0.15
separately. It interpolates and converts the patch using the implemented
native helpers. Source offset first adds float 0.518750011920929; result
offset finally adds its negative. With NULL patch, those outer operations
still execute; tiny source offsets can change through cancellation. This
differs from the alternative +0xc40 context's absent behavior, which copies
unshifted input directly. The API explicitly models only the legacy branch.
Noise is unnecessary for absent patches. Atomic errors and aliasing supported.

Independent NumPy composition exporter `tests/bedrock_patch_apply_export.py`
emits `tests/bedrock_patch_apply_fixtures.h`: 144 cases (six seeds, six
coordinate pairs, two source parameter sets, present/absent). Includes
negative modulo-four positions, +/-7.5M edges and tiny offsets. Each model
stage uses independently transcribed Python arithmetic; no C/game execution
supplies expectations. Regenerate with `python -B
tests/bedrock_patch_apply_export.py | Set-Content -Encoding ascii
tests/bedrock_patch_apply_fixtures.h` (one command line). Successful GCC and
optimized Zig builds; **all 26 suites pass on both**. No live handles remain.
No production provider integration yet. Next connect seeded terrain triplet
construction to explicit patch contexts, and establish native branch selection
before replacing public estimates. Registry/storage completion remains open.

**Newest implementation: native post-sample terrain conversion.**
`convertBedrockTerrainPatchModel` models `0x308e140` after patch interpolation.
Inputs: already-shifted source offset/factor/jaggedness, sampled height and
smoothed weight [0,1], raw signed-short dimension value from +0xc8. Do not
name that value minimum Y without further evidence. Let B be the low16 of
trunc((offset+1)*128) for negative offset, otherwise low16 of
128-trunc(offset*-126). Let H=trunc((sampleHeight*4)*4.25+63.75),
D=signed16(heightBias+low16(B-H)), C=trunc(float(D)*(weight-1)),
Y=signed16(B+C). Output offset is float(Y-128) times float 1/128 if Y<128,
otherwise times float 1/126. Factor is weight*sourceFactor+(1-weight)*600;
jaggedness is copied. Each arithmetic operation retains native float order;
all short operations explicitly wrap. Invalid/nonfinite inputs and out-of-
int32 truncations return atomically; source/output aliasing is supported.
No absent-patch branch or outer offset shift is implied by this primitive.

Independent NumPy/integer oracle `tests/bedrock_patch_convert_export.py`
generates **560** fixtures from five parameter triples, seven heights, four
weights and four dimension shorts, including wrap boundaries and both
piecewise scale branches. Regenerate with `python -B
tests/bedrock_patch_convert_export.py | Set-Content -Encoding ascii
tests/bedrock_patch_convert_fixtures.h` (one command line). C checks exact
bits, input/output aliasing and atomic errors. Successful GCC and optimized
Zig builds; **all 26 suites pass on both**. No live process handles remain.
Next compose seeded perturbation, quart coordinate mapping, interpolation,
conversion and the outer +/-0.518750011920929 shift at `0x33547b0`.
World-state discovery/final registry facts remain open; no game parity claim.

**Newest implementation checkpoint: explicit terrain patch construction.**
`buildBedrockTerrainPatchModel` consumes 121 heights/presence bytes indexed
`(dx+5)*11+dz+5`, dx/dz [-5,5], retaining squared radius <=36. Source order
is X outer/Z inner. It models constructor `0x308dd60` and accumulation helper
`0x308dae0`: for each of four target chunk corners (00,01,10,11), visit the
four sample chunk corners in that same order. Compute float sqrt of
`dz*dz+dx*dx`, clamp `(4-distance)*0.25`, accumulate `weight*height` and weight
separately in native order. Minimum distance tracks all source corners;
height divides only when final weight >0. Height remains zero otherwise.
Any participating optional height makes patch present, even if all weights
are zero. Canonical absent model result zeroes corners (native provider
wrapper also emits zero absent results; raw builder absence need not do so).
Relative geometry matches integer absolute chunk coordinates within native
world bounds. Present participating heights must be finite; errors are atomic.
The helper performs no provider/storage discovery and has no production caller.

Independent `tests/bedrock_patch_build_export.py` uses NumPy float32 to emit
five complete-grid fixtures: empty, center-only, radius-valid distant-only,
sparse and dense. Regenerate with `python -B tests/bedrock_patch_build_export.py
| Set-Content -Encoding ascii tests/bedrock_patch_build_fixtures.h` (one line).
Existing blending suite checks exact eight corner bits, presence and atomic
argument errors. Both builds succeeded and **26/26 suites pass GCC and
optimized Zig**. Accumulation disassembly scratch:
`$env:TEMP/cubiomes-patch-accumulate.asm`. No live processes remain.
Next native height conversion at `0x308e140`, composing interpolation and
seeded perturbation with explicit provider inputs before world integration.

**Newest implementation: explicit stored-height arithmetic.**
`getBedrockStoredHeightModel` implements the verified arithmetic in
`0x2a975a0`: 256 decoded byte IDs, explicit registry +0x58 properties and
presence mask; skip absent/out-of-range entries, sequential binary32 sum,
then multiply by 1/256. Registry count is explicitly limited to 0..256;
zero count accepts null arrays. Present properties must be finite; errors
preserve output. This is not an asset-derived registry or storage decoder,
and it has no production caller yet. Native malformed-record behavior is
not modeled. Explicit API avoids assuming unresolved final property values.

Tests in existing blending suite use [16777216,1,-16777216] versus
[16777216,-16777216,1] to distinguish native float accumulation from double
accumulation/reordering; check null/out-of-range contribution and unchanged
denominator, absent nonfinite properties and atomic errors. After successful
builds, **all 26 suites pass on GCC and optimized Zig**. No live handles.

Further rejected legacy candidates: base biome vtable is `0x51d5a30`;
nearby virtuals `0x2f9db10..0x2f9df80` concern adapters/providers rather than
terrain-property assignment. Candidate `0x2f9faa0` also did not establish a
write. Scratch files `cubiomes-biome-virtuals.asm` and
`cubiomes-biome-load-candidate.asm` retain these investigations in TEMP.
Whole-text direct scalar +0x58 candidates `0x32e0b0b`, `0x347b490`,
`0x34a6059` decode as unrelated allocation/structure fields; avoid treating
offset coincidences as biome identity. Need actual final registry facts/IDs
and patch accumulation before world integration; full support remains open.

**Newest consumer audit: storage construction distinguished from application.**
Descriptor getter `0x3277610` is called by storage constructor `0x32738d0`
at `0x32738d9`. That constructor installs vtable **0x522b660**, puts the
type descriptor at +0x38, initializes sparse/dense storage vectors and an
entity sentinel. It is called from component registry ensure/query helpers
`0x326e720` and `0x326e910`. This establishes storage infrastructure only;
it does not establish a consumer copying component fields into biome +0x58.
There is no basis yet to assume that such a copy exists. Trace the actual
legacy field initialization independently as well as ECS view consumers.

Rejected candidates worth avoiding on resume: `0x2fb4a00` is a large
string/component descriptor setup (scratch `cubiomes-biome-apply.asm`); its
`[rbx+0x58]` store is a pointer, not terrain floats. `0x2fb3900` and
`0x2fb4020` destroy strings at +0x58; `0x2fb3940` manipulates unrelated
configuration strings. Global packed `movq [reg+0x58]` candidate `0x2ba0c00`
belongs to a sorting/swap routine `0x2ba0a20`, not a biome apply method.
Scratch `cubiomes-biome-attribute-apply.asm` contains that rejected routine.
Names of scratch files are investigation labels, not semantic proof.

Raw byte candidate searches can match instruction interiors and stack slots;
decode candidates before attributing object identity. Searches performed so
far are not exhaustive proof of no writes (alternate base offsets, packed
stores and generic callbacks remain possible). Next inspect type storage
vtable and generic view consumers plus independent legacy defaults/property
setters. This audit changes documentation only; no runtime or test changes.
Latest validated state is 26/26 GCC/Zig and 8/8 probe/parser regressions.

**Newest component-access trace.** `0x325c850`, called for
`minecraft:overworld_height` in `0x321d530`, constructs schema object using
vtable `0x522adb0`, installs an accessor callback at `0x325c925` pointing to
**0x3268650**, and passes it to parser/schema builder `0x2face00` at
`0x325c943`. Accessor dereferences its supplied biome pointer, requires byte
biome `+0x118`, obtains ECS registry via biome `+0x108` and entity handle
`+0x110`, and calls **0x326e870**. That function looks up component hash
**0xb36e0ad7** through registry helper `0x326e910` and returns an eight-byte
component element (128 entries/page). Hence parsing targets a separate ECS
pair, not the legacy +0x58/+0x5c fields directly.

Callable vtable `0x522aea0` uses thunk `0x3273800` at +0x10, another path
to the same component accessor. Ensure/create thunk `0x3273870` calls
`0x326e610` instead. Hash metadata initializer `0x3277690` stores this hash
at global `0x54bd414`, name pointer to string RVA `0x43dbaf0`, length 31;
global descriptor base `0x54bd410` is returned by `0x3277610`.
Direct hash immediates found only in ensure/get helpers and metadata init;
other users may access the type through generic ECS views or descriptor.
Do not interpret absence of direct calls as absence of consumers.

Next trace component consumption/application and pair member ordering before
assigning native final biome +0x58 values. This continuation did not modify
runtime or probe code; latest C tests remain 26/26 GCC/Zig and parser/probe
tests 8/8. Saved facts narrow the remaining work; full support stays open.

**Newest native preset checkpoint.** Parser `0x2face00` constructs a 15-entry
map in static initialization `0x2fad3af..0x2fad830`: each entry is a 32-byte
string followed by two floats, stride 40. Default entry starts at RBP-0x60;
end is RBP+0x1f8. It dispatches names through the resulting map at
`0x2fad2ae`. Decoded pairs (first/second field, application not yet proven):

| Name | First | Second |
| --- | ---: | ---: |
| default | 0.1 | 0.2 |
| default_mutated | 0.2 | 0.4 |
| river | -0.5 | 0 |
| ocean | -1 | 0.1 |
| deep_ocean | -1.8 | 0.1 |
| lowlands | 0.125 | 0.05 |
| taiga | 0.2 | 0.2 |
| mountains | 0.45 | 0.3 |
| highlands | 1.5 | 0.025 |
| extreme | 1 | 0.5 |
| less_extreme | 0.8 | 0.4 |
| beach | 0 | 0.025 |
| stone_beach | 0.1 | 0.8 |
| mushroom | 0.2 | 0.3 |
| swamp | -0.2 | 0.1 |

All constants are native binary32; displayed decimals are shorthand. The
asset probe now reports each named component's native preset pair rounded
to binary32. Values are manual native numeric facts, not game executions.
Nine assets also carry explicit noise_params; do not assume precedence when
both fields appear. Native helper `0x2fad8a0` builds parser schema structures,
so previous wording that it directly applies numeric values was too strong.
Actual JSON-to-biome-field application remains to trace. Component name is
registered at `0x321d652` in `0x321d530` via `0x325c850`; trace that path and
the actual height component's serializer/apply functions next. No runtime
generator changes in this checkpoint; latest full C tests remain 26/26.

**Newest asset/parser checkpoint.** Installed release contains 84 files under
`$env:APPDATA/.minecraft_bedrock/versions/1.18.30.4/data/definitions/biomes`.
72 specify `minecraft:overworld_height`. New read-only
`tests/bedrock_biome_height_assets_probe.py --root <that-directory>` exports
decoded components and per-file SHA256s, not copied complete assets. Aggregate
SHA256 over sorted filename UTF-8 + NUL + raw bytes for all 84 files:
**c8dd2bc41e25de03c5a355100bb2be4587e0ae013678773d724cddb2aa3d6cb7**.
Assets have JSON comments/trailing commas; the probe preserves quoted strings
while stripping those extensions. Eight probe/parser regressions pass,
including escaped quote/comment-like string/BOM checks. Runtime is unchanged.

Named types (file counts): beach 3, deep_ocean 5, default 12,
default_mutated 5, extreme 4, highlands 3, less_extreme 1, lowlands 5,
mountains 11, mushroom 1, ocean 6, river 2, stone_beach 1, swamp 1, taiga 3.
Explicit `noise_params` facts, in asset order (pair semantics not yet proven):
birch_forest_hills_mutated [0.55,0.5]; cold_taiga_mutated [0.3,0.4];
desert_mutated [0.225,0.25]; flower_forest [0.1,0.4];
ice_plains_spikes [0.425,0.45]; redwood_taiga_hills_mutated [0.55,0.5];
savanna_mutated [0.3625,1.225]; savanna_plateau_mutated [1.05,1.2125];
swampland_mutated [-0.1,0.3].

Native string `minecraft:overworld_height` RVA `0x43d4d68` is referenced at
`0x321d652` in component registration function `0x321d530`.
`noise_params` RVA `0x43c1e68` and `noise_type` RVA `0x43c1e58` both lead
to parser **0x2face00**, disassembly saved as
`$env:TEMP/cubiomes-overworld-height-parser.asm`. It builds a static name map
and uses it for noise type dispatch near `0x2fad2ae`; explicit params are
parsed through `0x2fad8a0`. Next trace the map's values and component application
to biome +0x58/+0x5c. Do not infer pair order from conventional naming alone.
Final numeric registry IDs remain open. No live processes; full worldgen
support remains incomplete. Last full C tests: 26/26 GCC and optimized Zig.

**Newest registry provenance trace.** Registration `0x2fb0740` obtains a
numeric ID from `0x2fb2c50`, constructs biome object `0x2fa0b90` with that ID,
then reads object **+0x78** and stores its pointer into registry vector
**+0x3f0** at that index (resize as needed). This is the same vector consumed
by the saved-height fallback, so numeric IDs are registry indices rather than
the public symbolic climate-tree mapping. `0x2fb2c50` invokes `0x2fa2080`
with name and registry counter `+0x418`; it stores returned ID+1 back into
that counter. `0x2fa2080` FNV-hashes the name and searches two global maps
(heads near RVAs `0x5401338` and `0x5401378`), returning matched entry +0x30.
Absent names use a counter/range fallback. Do not infer registration order
alone determines vanilla IDs; static name-map initialization remains to trace.

Base biome constructor `0x2fa0b90` writes incoming ID to **+0x78** at
`0x2fa0bfc`, then sets **+0x58 = 0x3dcccccd (float 0.1)** and
**+0x5c = 0x3e4ccccd (float 0.2)** at `0x2fa0c73/0x2fa0c7a`.
These are defaults, not evidence all registered biomes retain them after
data/component application. Need trace later writes before exporting final
height-property values. A candidate scan for scalar `movss [reg+0x58]`
in the nearby code mostly finds unrelated object/stack writes; it cannot
exclude packed two-float or integer stores. In particular `0x321a578` is a
stack-field move in `0x3219be0`, and `0x3211cfd` writes a different object's
position. Neither establishes an override of the biome property.

Scratch files: `$env:TEMP/cubiomes-biome-register.asm` (`0x2fb0740`),
`cubiomes-biome-methods.asm` (raw range `0x2fa0c90..0x2fa2090`),
`cubiomes-biome-properties.asm` (`0x3219be0`, unrelated stack candidate).
Next trace biome field writes/data-component application and default name-ID
map initialization, then build independently validated registry facts for the
fallback. No runtime changes/tests here; last green state remains 26 suites
on GCC/Zig plus six probe regressions. Full worldgen integration remains open.

**Newest saved-height fallback trace, 2026-11-07.** Full disassembly of
`0x2a975a0` saved to `$env:TEMP/cubiomes-provider-height.asm` (regenerate with
the pinned probe if needed). After eligibility, a successful suffix-0x3e
read obtains four bytes interpreted as float at `0x2a97853`. On failure it
reads suffix **0x2d** (`0x2a9791a`). Failure there executes
`mov byte ptr [rsp+0x20],0` at `0x2a97a9e`: **sample presence is cleared**,
even when metadata had previously passed eligibility.

Successful 0x2d read wraps the bytes in reader vtable `0x50af420`, reads
**0x200 bytes** into an initialized 256-short temporary at `0x2a979c3`,
then calls reader virtual `+0x48` requesting **0x100 bytes** at `0x2a979dd`.
Those bytes are copied into a 256-byte array and interpreted as unsigned
biome registry indices. Registry pointer vector is obtained from dimension
object `+0xc0`, object `+0x2690`, vector range `+0x3f0/+0x3f8`.
For each byte in original array order, if index is below vector length and
the corresponding biome pointer is nonnull, float at biome object **+0x58**
is added with `addss`. Invalid/null entries contribute zero. Finally the
float sum multiplies by **0.00390625 (1/256)** from RVA `0x4408964` at
`0x2a97a94`. No division by count of valid entries. The result is serialized
as four bytes through writer `0x50af478` and stored to the original 0x3e
key through captured storage virtual `+0x18` at `0x2a97b1f`, then the
optional float is cached. Successful write semantics still need verification.
The biome +0x58 property's default values/numeric registry mapping remain
untraced; do not substitute the climate tree's symbolic public biome IDs.

Reader `0x50af420+0x48` resolves to **0x1c7bac0**. It returns false if cursor
equals length, otherwise copies min(requested,remaining), advances by the
actual count and returns true even for a short copy. Fallback ignores its
return. Thus the normal 256-biome-byte interpretation depends on sufficient
stored data; do not claim native malformed/truncated-record parity or invent
zero padding (the byte destination is not initialized here). These observations
are static evidence only; no game/client execution or world mutation occurred.

Next trace default numeric registry entries and +0x58 initialization, then
patch accumulation ordering and complete height-parameter conversion. This
continuation changes documentation only; current green tests remain 26/26
GCC/Zig, with 6/6 probe regressions. Full support remains unfinished.

**Active resumed checkpoint: empty-storage eligibility established.**
`0x2a98990` is not the raw storage predicate: it memoizes a tri-state entry
at provider `+0x38`, guarded by lock `+0x78`. Cached value 1 returns true,
0 returns false, other values re-query `0x2a985a0`. Missing keys also query,
then cache a normalized 0/1; this map clears at 30,000 entries.

Raw existence helper `0x2a985a0` checks dimension-aware chunk key suffix
**0x2c**, then **0x76**, then **0x30**, through storage virtual slot `+0x18`.
It returns true at the first positive check, false when all three fail.
This is a direct empty-storage absence path: `0x2a98100` calls that wrapper
at `0x2a9823c` and immediately returns zero if it is false. Consequently
`0x2a975a0` does not read or compute a height sample for a chunk with none of
those records. A patch whose entire queried neighborhood lacks those records
is absent, so `0x308e140` copies source parameters. This does not prove absence
for already generated/saved chunks in a world originally created in 1.18.30.

For existing chunks, `0x2a98100` first reads suffix **0x3d** through storage
virtual `+0x98`. Successful read obtains one byte, then `neg al; sbb bl,bl;
and bl,2` returns **2 for any nonzero byte, 0 for zero**. This is a nonzero
predicate, not a normalized boolean; do not lose that distinction in explicit
transcriptions. If the 0x3d read fails, it reads suffix **0x2c**. Failure to
read 0x2c returns **1**; success reads one byte and returns the result of a
**signed-byte comparison <=25**. Semantic names and guarantees about which
versions produce these records still need independent evidence. The later
height sampler normalizes predicate nonzero with `setne`.

Complete disassembly scratch files saved in TEMP:
`cubiomes-provider-exists.asm` (`0x2a985a0`) and
`cubiomes-provider-predicate.asm` (`0x2a98100`). Reproduce with the pinned
probe's `--function <RVA> --objdump C:/msys64/mingw64/bin/objdump.exe`.
The former still needs verification of the storage slot's exact semantic
contract, but observed native control flow already establishes the all-false
path above. Next inspect the `0x2a975a0` height fallback after `0x2a97862`
and metadata write sites, then decide the explicit fresh-query integration.
No runtime changes or tests in this research checkpoint; previous green
26-suite GCC/Zig and six probe regressions remain current. No live handles.

**Paused provider-research checkpoint, 2026-11-07.** User paused goal after
this static trace and requested a complete handoff. No runtime changes or
new tests were made in this continuation. Latest execution evidence remains
26/26 C suites on GCC/optimized Zig and 6/6 synthetic probe regressions.
All commands completed, with no live process handles. Work remains uncommitted.

Provider identity is now established: patch getter `0x2a97280` is referenced
at vtable entry RVA `0x51798f8`, i.e. `+0xd8` in vtable `0x5179820`, the
slot called by native height-parameter function `0x33547b0`. Vtable references
are installed at `0x2a96912` (constructor `0x2a968b0`) and `0x2a96cad`
(function `0x2a96ca0`). Adjacent `+0xd0` entry is `0x2a97fd0`, which constructs
an interface through a callback; it is not itself a patch getter.

`0x2a97280` memoizes 44-byte patches in provider map `+0x130`, locked via
`+0x170`, clearing at 10,000 entries. Cache hits copy 44 bytes. Cache miss
obtains TLS context, builds callback object with vtable `0x5179068`, captures
provider/TLS references and calls `0x308dd60` at `0x2a973c5`. Builder absence
produces a zeroed 44-byte result, which is also cached. Present results copy
eight corner floats, set presence byte `+0x20`, and store chunk quart origin
at `+0x24/+0x28` (chunk coordinates times four). This matches the fields
consumed by `0x308e140`.

Builder `0x308dd60` initializes four (distance,height) pairs to (FLT_MAX,0)
and accumulation pairs to zero. It queries neighbor offsets [-5,5] in each
axis, retaining squared distance <=36. It invokes callback virtual `+0x10`
on each neighbor and only accumulates when returned optional-float presence
byte `+4` is true. If none is present, patch byte `+0x20` is false. Otherwise
helper `0x308dae0` updates minimum distances and weighted sums, then the
builder divides weighted height by total weight where positive and emits a
present patch. The helper computes float Euclidean distances (`sqrtss`) from
corner points, clamps `(4-distance)*0.25` to [0,1], and accumulates weighted
sample heights; its unrolled corner/point order still needs transcription
before implementing this builder. All presence and accumulation ordering
must be preserved, including possible present records with zero corner weight.

Callback vtable `0x5179068` has `+0x10` -> `0x2ac0820`; the thunk advances
its captured-object pointer by eight and calls `0x2a975a0`. That function
dereferences the captured provider and checks an optional-float cache at
provider `+0xd0`, locked with `+0x110`, also clearing at 10,000 entries.
On a cache miss it forms chunk X/Z plus dimension ID from provider `+0x18`
object `+0x160`, then calls presence predicate `0x2a98100`. False skips the
height read and caches an absent result. True first constructs a storage key
using `0x2a96f20` with suffix byte **0x3e**, reads storage through provider
`+0x198` virtual `+0x98`, and interprets four returned bytes as float. If
that read fails, it constructs a second key with suffix **0x2d** and follows
a larger fallback path (not yet fully inspected). It later writes/caches a
float and the predicate's presence flag. Do not equate missing cached 0x3e
data with absence: the fallback can compute a value.

Predicate `0x2a98100` constructs dimension-aware chunk keys (8 bytes for the
special dimension ID global at `0x53e0694`, otherwise 12) plus suffixes
**0x2c** and **0x3d**. It first calls `0x2a98990`; false returns false.
If true, storage queries and version-byte branches decide presence. One
observed branch reads one byte and performs a signed comparison <= **0x19**
at `0x2a9840f`; another reaches unconditional true at `0x2a98418`.
The complete branch semantics have **not** yet been decoded; do not claim
all new chunks are absent or assign semantic names to these tags without
further evidence. The large `0x2a975a0` and `0x2a98100` disassemblies were
truncated in tool display; regenerate complete files or inspect focused
ranges before implementing their logic.

Resume: inspect `0x2a98990`, decode all metadata branches in `0x2a98100`,
then inspect `0x2a975a0` fallback after `0x2a97862`. Establish when the
provider returns a present sample for fresh versus upgraded worlds. Only
then integrate patch construction/seeded perturbation/native height conversion.
Use pinned client and static probe commands documented below; no client code
was executed, no worlds changed. General worldgen support remains unfinished.

**Newest implementation checkpoint: seeded float simplex.**
`BedrockBlendingNoise` stores eight 256-byte permutations without pointers.
Initializer derives `minecraft:blending` from the existing full64 root pair,
using MD5 halves `aad48cc8cd3e8fa7/da8adc34c4bc5743`, consumes three float
draws per octave then shuffles with shrinking bounds. The sampler reproduces
native skew/unskew, the <=0 truncation adjustment, gradient ordering and
float contribution/accumulation operations. It returns the raw sum; native
patch use multiplies by float 1/255 then float 0.15, separately. It accepts
finite coordinates within +/-30M and preserves output on invalid arguments.
State must come from its initializer. No production caller yet.

Verified RNG vtable `0x522d240`: +0x08 selects bounded `0x3219450`
(previously audited low32 multiply/rejection), +0x28 selects leaf
`0x32195b0`. Raw disassembly of that leaf confirms xoroshiro128++ state update,
top 24 output bits masked after shifting by 40, converted and multiplied by
the float scale at `0x440883c`; this matches `xNextFloat`. Leaf lacks unwind
metadata, so use objdump range VA `0x1432195b0..0x143219610`.

`tests/bedrock_blending_noise_export.py` independently uses Python integer
streams/hashlib and NumPy float32 to emit six full-state FNV hashes and 72
sample vectors for six seeds, signed zero, negative/simplex-boundary points
and +/-30M edges. Regenerate with `python -B
tests/bedrock_blending_noise_export.py | Set-Content -Encoding ascii
tests/bedrock_blending_noise_fixtures.h` (one command line). Existing blending
suite checks state hashes, exact sample bits and atomic invalid arguments.
Full GCC and optimized Zig builds succeed and **all 26 suites pass**. These
are independent model checks, not captured game executions. Next resolve
patch-provider presence and native height conversion before seeded integration.

**Newest seeded-simplex provenance checkpoint.** The patch perturbation object
at generator `+0x820` is the **eight-octave `minecraft:blending` stream**.
Modern constructor `0x3354170` stores its noise bundle at generator `+0x158`
(`0x3354208`). Factory `0x33578d0` requests `minecraft:blending` (string
RVA `0x43ded50`) through named-stream factory `0x32198d0` at `0x3357949`,
sets count 8 at `0x33579a0`, and initializes with `0x3050390` at `0x33579be`
using the false/reversed-offset flag. It copies that object to bundle `+0x6c8`
at `0x3357d2b..0x3357e54`; move helper `0x3359880` preserves count/vector/
normalization at the same offsets. `0x158+0x6c8=0x820`, directly connecting
this seeded stream to the pointer passed into `0x308e140`.

Separate factory streams are `minecraft:terrain` at RVA `0x43ded68` and
`minecraft:surface` at `0x43ded80`; the latter initializes four octaves with
the true/forward-offset flag at `0x3357b28` and lands at bundle `+0x6f0`.
Do not substitute either for the eight-octave blending stream.

Octave-vector initializer `0x3050390` calls octave constructor `0x2c55210`
for each record, sequentially on the same named RNG. It computes normalization
as `1 / sum(1/f)` with f initially 1 and halved each octave, rounding each
operation to float; for eight octaves the sum is 255. Octave constructor:
three RNG virtual `+0x28` float draws, each scaled by 256 (constant
`0x4409bc8`); true flag stores draws in X/Y/Z order, false stores Z/Y/X.
Permutation starts 0..255, then for i=0..255 swaps i with
`i + RNG.virtual(+0x08)(256-i)` and immediately copies finalized element i
to the second 256-element half. Record stride is `0x80c`: three float
offsets then 512 int32 permutation entries. The 2D sampler `0x30504a0`
does not read the offsets, but their draws still advance the seed stream.

Next implement this float sampler and initialization using the existing
full64 named Xoroshiro derivation, with independent seeded fixtures and RNG
consumption checks. Native RNG virtual float/bounded implementations still
need explicit linkage verification before reusing helpers. Patch-provider
presence/world-state integration remains separate and unresolved. This
checkpoint changes documentation only; latest C tests remain 26/26 GCC/Zig
and probe regressions 6/6. No live processes remain.

**Newest research/tool checkpoint: gradient provenance and xref correction.**
Fixed `NativePE.xrefs` to inspect overlapping call/LEA byte-pattern candidates.
Previously a false candidate beginning inside another instruction could consume
the bytes containing a real later call, silently hiding it. Lookahead iteration
now retains every candidate; disassembly is still required to confirm an
instruction. Added synthetic call and LEA overlap regressions to
`tests/bedrock_native_probe_tests.py`; **all six tests pass** without a client.
Earlier negative call/LEA-search results should be rerun before being used as
evidence of absence. This is a research-tool correction, not a runtime change.

The corrected scan finds call `0x6fac9a` to gradient-vector constructor
`0x2c5d460`. Static initializer `0x6fac30` builds twelve float3 entries on its
stack, passes [begin,end) to that constructor and registers destructor
`0x3fc7170`. In store order, the nine float4 constant chunks come from
`0x440cf90`, `0x440cfb0`, `0x440ac80`, `0x440cfb0`, `0x440ac20`,
`0x440cfa0`, `0x440ac20`, `0x440c1d0`, `0x440cfc0`. Reconstructing them gives:
`(1,1,0),(-1,1,0),(1,-1,0),(-1,-1,0),(1,0,1),(-1,0,1),`
`(1,0,-1),(-1,0,-1),(0,1,1),(0,-1,1),(0,1,-1),(0,-1,-1)`.
Constructor stores allocated begin/end/capacity at global RVAs
`0x53effb0/+8/+16`. Those globals lie in zero-initialized virtual storage,
so there is no on-disk pointer table to read directly.

Decoded sampler constants: skew `0x42b9364` = 0.3660253882408142,
unskew `0x42b9854` = 0.21132487058639526, its doubled value is computed
at runtime using 2 from `0x44095e8`; output scale `0x4409ac8` = 70.
Gradient ordering and constant provenance are now established. Next trace
the octave constructor/permutation initialization and patch provider before
connecting native float simplex sampling to seeded terrain. Runtime source
and fixtures are unchanged here; last full C validation remains 26/26 GCC/Zig.

**Newest implementation checkpoint: native patch interpolation.**
`sampleBedrockTerrainPatchModel` implements `0x308e020` for explicit eight-float
corner data, local quart X/Z in [0,3], and explicit perturbation. Output is
height then smoothed weight; input/output may overlap and errors are atomic.
The SSE order computes the Z-high weighted row then adds the Z-low weighted
row. The weight's X-low row uses high-X contribution first; preserve this
order even where the bilinear formula appears commutative.
`tests/bedrock_terrain_patch_export.py` independently reproduces those float
operations with NumPy, four asymmetric/constant corner sets, all 16 local
positions and seven perturbations: **448 bit-exact vectors**. Regenerate:
`python -B tests/bedrock_terrain_patch_export.py | Set-Content -Encoding ascii
tests/bedrock_terrain_patch_fixtures.h` (one command line). The blending test
checks both outputs, aliasing and invalid-input preservation. Full GCC and
optimized Zig builds succeeded; **all 26 suites pass**. No live processes.

Perturbation RVA `0x30504a0` is float multi-octave 2D simplex sampling:
octave count at object +0, octave pointer +8, stride `0x80c`; lattice
permutation accesses begin at octave +0x0c, reduced modulo 12 for gradients.
Frequency starts at 1 and halves each octave, while contribution divides by
that frequency. Three simplex-corner contributions use float fourth-power
attenuation. The native floor-like conversion decrements truncation when the
input is <=0, including zero; do not silently replace it with floorf.
The sampler uses a global gradient pointer at RVA `0x53effb0`; initialization
and exact constant/gradient provenance remain to trace. Existing double
`sampleSimplex2D` is not evidence of float parity. `0x308e140` scales sampler
output by its object's +0x20 float and float 0.15 before patch interpolation.
No seeded terrain integration is claimed by either explicit helper.

**Cache-source trace checkpoint (after the green 26-suite checkpoint below).**
Static inspection of `0x3508f10`, `0x3509090`, `0x350a910`, `0x308e140`
and `0x308e020` narrows the remaining height work:

- `0x3508f10` is a synchronized chunk-keyed memoization wrapper. It looks up
  a context, builds a missing one through `0x3509090`, and inserts the result;
  the map clears at 10,000 entries. It caches absent results too.
- `0x3509090` first queries a provider through the object at
  `*(manager+0x48)+0x190`, virtual slot `+0xd0`. A null result immediately
  constructs an absent context. A nonnull result builds neighbor requests
  over offsets [-7,7] in each axis with squared distance <=64, marking the
  central [-1,1] square. It queries the returned object's `+0x80` interface,
  virtual slot `+0x10`, and accumulates available data via `0x35096e0`.
  If any data was available, `0x3509b40` constructs the table; otherwise the
  context is absent. These are provider-dependent inputs, not yet proven
  derivable from seed alone or proven absent for every newly generated chunk.
- Context constructor `0x350a910` copies the optional table and writes the
  chunk's quart-coordinate origin at `+0x20/+0x24`, plus a short at `+0x28`.
  An absent context therefore causes the existing blend function to copy its
  input, independently of the separate cached-terrain branch.
- `0x308e140` checks terrain-patch byte `+0x20`. False copies all three source
  parameters. True samples the four-corner patch through `0x308e020`, with
  an extra perturbation from `0x30504a0`, then converts a signed-short height
  and blends factor toward 600; jaggedness is copied. This is distinct from
  the previously implemented blend toward factor 1280.
- `0x308e020` uses local coordinates `u=x*0.25+0.125`,
  `v=z*0.25+0.125`. The first eight patch floats are four interleaved pairs,
  ordered (00,01,10,11). It bilinearly interpolates the even channel, scales
  it by float 0.2, adds the supplied perturbation, clamps to [0,1], and applies
  `3*w*w-2*w*w*w`. It independently bilinearly interpolates the odd channel.
  Native multiplication/addition order must be retained.

Additional decoded constants used by `0x308e140`: RVA `0x440a154` = -126,
`0x4409320` = 1.5, `0x4408c88` = float 0.15, `0x4409838` = 4,
`0x4409844` = 4.25, `0x4409ab4` = 63.75, `0x44089c0` = float 1/126,
`0x4409c0c` = 600. Next trace patch construction/presence and `0x30504a0`
before attempting seeded integration. No source behavior changed in this
trace checkpoint; the latest execution evidence remains the green 26 suites.

**Newest checkpoint: explicit native terrain blending; 26/26 suites pass on
GCC and optimized Zig.** `blendBedrockTerrainParametersModel` implements the
valid-cache-entry path of RVA `0x350a9e0`. Inputs are native-unit
offset/factor/jaggedness, raw cached weight and cached height. It validates
finite inputs and int32-representable height truncation, preserves output on
errors, and permits input/output aliasing. It is not yet called by seeded
height estimation; world cache discovery/population remains open.

The native context's `+0x18` byte gates blending; false copies the input.
Otherwise, relative quart coordinates index `*(void**)context` with stride
`0x214` and index `dz + dx*4`; origin X/Z are at context `+0x20/+0x24`.
Record `+0x08` presence false also copies input. Present records hold float
weight at `+0` and float height at `+4`. Native weight is clamped after
multiplication by float `1/28`. Height truncates to int32 then wraps through
signed short before adding 0.5. Define `w` as clamped weight, `h` as that
converted height, `p=fmodf(fmodf(h,8)+8,8)`, and `s=3*w*w-2*w*w*w`.
The old offset is
`((h-128)*32-(h-120)*3*p+3*p*p) * (0.0078125/(32-3*p))`.
Output is `oldOffset+s*(offset-oldOffset)`, `1280+s*(factor-1280)`,
and `s*jaggedness`. Production preserves native SSE operation order through
explicit float operations; algebraic reassociation can change bits.
The remainder thunk `0x3bfdc3c` uses IAT `0x408e2f0`, verified as `fmodf`.

`tests/bedrock_blending_export.py` is an independent NumPy float32 oracle,
covering 3 parameter triples, 8 weights and 11 heights (264 vectors), including
clamp boundaries and signed-short wrap. Regenerate with PowerShell:
`python -B tests/bedrock_blending_export.py | Set-Content -Encoding ascii
tests/bedrock_blending_fixtures.h` (one command line). C tests compare all
three output bit patterns, aliasing and atomic invalid-input behavior.

Next trace RVA `0x33547b0`, called by height scan `0x3355270` after seeded
climate/terrain query `0x33ada20`. Generator `+0xc40` nonnull selects context
builder `0x3508f10` then blend `0x350a9e0` (cleanup `0x3359440` when needed).
The other branch copies the input and adds float `0.518750011920929` to
offset, uses generator `+0xc38` cached terrain or provider virtual `+0xd8`,
calls `0x308e140`, then subtracts the same constant from output offset.
Cached indices normalize quart coordinates modulo four. Chunk coordinates
are derived from quart coordinates times four, shifted right four.
Do not assume the fallback-only seeded estimate handles these cache paths.
Static disassembly scratch file was saved as
`$env:TEMP/cubiomes-native-terrain-parameters.asm`; regenerate from the pinned
client with `tests/bedrock_native_probe.py` if TEMP is lost. No client code
was executed. No live build/test processes remain at this checkpoint.

**Latest green viability checkpoint:** the previous two failures have now been
resolved with independent expectations. New untracked
`tests/bedrock_native_village_search_export.py` uses NumPy MT placement and
native climate, Python search/area logic and the independent MSVC/Python tree
oracle. It never calls repository C generation or client code. The retained
reference search trig/area geometry is modeled explicitly, so these remain
model checks rather than captured game observations.

New `tests/bedrock_native_village_search_fixtures.h` covers **136 linked-search
seeds**, plus eight village viability region grids. The original reference
header is preserved. Seed 22 independently yields [(256,704,1),
(-2048,-2112,35),(-3136,1440,40)], confirming why the old 33-attempt budget
fails. Every C result and exact budget agrees with the new oracle.

New `tests/bedrock_native_shipwreck_viability_fixtures.h` covers eight full
[-4,4]x[-4,4] shipwreck region grids, including same-biome footprint checks
and nearby monument exclusion. Seed 1 independently yields 18 / hash
5e5102be33f753bd, confirming the original mismatch. Village and Shipwreck
viability tests now use these independent expectations; other historical
policy/grid checks remain active. No assertions weakened or C resnapshot used.
Successful builds and **all 25 suites pass on GCC and optimized Zig**.

Reproduce linked fixtures with `python -B
tests/bedrock_native_village_search_export.py --exe <pinned-exe> --algorithm
<MSVC-header> --linked-seeds-from tests/bedrock_village_stronghold_fixtures.h
--output tests/bedrock_native_village_search_fixtures.h` (one command line).
For shipwreck grids use the same command with `--linked-seeds 22 --output
<temporary-linked-header> --shipwreck-output
tests/bedrock_native_shipwreck_viability_fixtures.h`; this can take a few minutes.
No live processes left. Next: reference surface/terrain estimates and native
height caches/blending, plus the broader unfinished support plan. General
viability now classifies biomes natively but retains explicit approximate area
and exclusion/search rules; full game parity remains unproven.

**Latest WIP viability integration — tests are not all green:** general
Overworld viability point checks (including mansion/monument) now call the
native classifier and propagate errors. Approximate area checks retain their
inclusive quart footprint/lowest plane but sample native climate at those block
lattice points; reference traversal caches were removed. Approximation flags
remain. Reference village-linked searches call this viability path and therefore
inherit the classifier change. The only remaining `sampleBiomeNoise` call in
`bedrock.c` is the explicit reference surface-height estimate (around line 743).

Latest GCC build succeeds; **23/25 suites pass**, with two historical-reference
expectation failures requiring independent investigation:

- `bedrock_viability`: type 7, seed 1, expected possible count 19 / hash
  ab2befea36ca2c66, actual 18 / 5e5102be33f753bd. The test currently stops at
  this mismatch, so later checks in that suite have not run in this checkpoint.
- `bedrock_strongholds`: linked fixture 22, seed 22, legacy exact budget 33
  returns status 5 (SEARCH_LIMIT). Earlier fixture iterations pass. Added an
  explicit diagnostic to `tests/bedrock_strongholds.c`; assertions remain.

Do **not** replace these expected values with current C results. Next generate
independent native-climate viability/linked-search expectations using the Python
climate/tree oracle plus independently modeled placement/search rules. Historical
headers remain intact. No optimized Zig validation has been run for this newest
WIP; its preceding full 25/25 pass applies to public biome/village integration,
before the general viability switch. No build/test process is left running.

Latest public integration checkpoint: `getBedrockBiomeAt` and
`genBedrockBiomes` now use the native-derived float climate and immutable
default classifier for **Overworld** queries. Scale 1 forwards native block
coordinates directly, as wrapper 0x324b4f0 does (calls 0x33ad410 at 0x324b52a,
classifier at 0x324b548); no Java Voronoi zoom. Scale 4 converts quart XYZ to
blocks; larger horizontal scales retain cell-center sampling, with Y in quarts.
Mapped X/Z must remain in +/-30M blocks, validated for the whole volume before
writing output. Volumes retain y/z/x order and use no workspace allocation.
Nether/End behavior is unchanged. `bedrock.h` documents the updated contract.

`checkBedrockVillageBiomeVolumeModel` now passes its actual native block lattice
coordinates/Y to the same classifier, replacing reference quart-Y sampling.
The oracle exporter adds `--volume-output` (36 independent seeded volumes,
all scales/world edge) and `--village-output` (14 seed-1 footprint/clipping/
short-overflow cases). New untracked headers are
`tests/bedrock_native_volume_fixtures.h` and
`tests/bedrock_native_village_fixtures.h`. Historical reference-volume hashes
remain preserved in their original headers but no longer assert the new
Overworld behavior. Nether/End reference checks remain active. Public point
queries also match the independent seeded fixtures wherever the API's existing
Y domain permits them. All **25 full suites pass on GCC and optimized Zig**
after successful builds, including stronghold eligibility/layout observations.

Next: remaining direct `sampleBiomeNoise(&g->biomeNoise,...)` calls in general
structure viability, area checks and reference village-linked search, and
reference climate terrain estimates. Those paths have not switched yet;
preserve their explicit approximation/validation limits while integrating.
Broad worldgen/game parity remains unproven; caches/blending and other support
gaps remain. Older "public queries unchanged" notes below are historical.

Latest selection/metadata audit: new **untracked**
`tests/bedrock_biome_selection_audit.py` supplies a second slot-only branch
transcription, reading all five constructor tables independently from static
MOV assignments rather than importing the entry exporter's handwritten tables.
It checks the full native factory schedule: every one of **7578 biome tokens
matches**. It separately builds T/H/depth/W/offset metadata from pinned raw
intervals, including fixed pairs, cold-only tails, negative middle splitting,
the initial 22 ocean entries and final two cave entries. All metadata checks
pass. Initial/cave C/E fields are also checked here; the companion static
emission-range audit covers C/E for the other 7554 entries.

Together with the 135-cell constructor audit and 50-slot registration evidence,
this triangulates all entry fields and biome choices with independent audit
implementations. The selection audit is still a handwritten native-derived
algorithm, **not a captured execution of the game**. No client code is executed.
Command: `python -B tests/bedrock_biome_selection_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe` on one line. Latest run passes.
Next evaluate and integrate the seeded native model into public Overworld
biome/volume and village queries, updating tests around the changed semantics
with this evidence. Broad worldgen parity and the main plan's other gaps remain.
No production code changed in this audit continuation; latest full suites are
25/25 on GCC and optimized Zig from the seeded-model checkpoint.

Latest emission-range audit: new **untracked**
`tests/bedrock_biome_emission_audit.py` independently annotates static MOV/LEA
constant/pointer assignments at surface emission calls in helpers 0x346f620,
0x346f030,0x346fb60,0x3470110,0x346e8f0. It invokes objdump only, not client
code. All **3,777 emitted pairs / 7,554 surface-slice entries** match native
continentalness and erosion arguments across all thirteen slices and every
T/H cell. It checks 11 peak, 13 high, 13 low, 11 valley and 17 middle call
sites, with the cold-only tail schedule and separate branch predecessor for
the middle helper's negative erosion-4 path (0x346ee4e -> 0x346ee84).

The four main helpers use RBP=final RSP+0x100 for these stack arguments; the
auditor normalizes aliases and invalidates volatile registers across calls.
For the shared middle call 0x346ee8d, negative W supplies inland [-1099,10000]
from the jump predecessor; positive W supplies coast+inland [-1899,10000].
This verifies range geometry independently of the entry construction code.
It does **not** execute loop/branch code: schedules come from inspected branch
conditions. Biome-selection branch values, T/H/W/depth fields and the initial
22/cave 2 entries are outside this particular check. Do not turn this into a
claim of complete native emission parity.

Reproduce: `python -B tests/bedrock_biome_emission_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe` on one line. Latest run passes.
No production code changed; the preceding full 25-suite GCC/Zig checkpoint
remains the production validation boundary. Next independent biome-selection
and remaining-field audit, then evaluate public biome/village integration.

Latest seeded C-model checkpoint: `getBedrockNativeBiomeModel` in
`bedrock_biome_table.c`/`bedrock_noise.h` combines seeded native float climate,
native offset/depth quantization, seventh coordinate zero and the immutable
8528-node default tree. It returns project BiomeID, uses no cache or mutable
global state, and preserves output on invalid/unsupported input. Generator
setup/applySeed must occur at its final address. Public biome APIs remain on
the reference classifier pending the entry-emission audit.

Generated **untracked** `tables/bedrock_climate_tree_1_18_30.h` contains the
immutable nodes and per-node biome mapping, emitted by the independent oracle
exporter using `--tree-output <path>`. The exporter now also emits **84 seeded
biome fixtures** using the independent NumPy climate/point model and Python
tree traversal. Six full-width seeds and fourteen positions cover negatives,
world edges, signed-short Y wrapping and INT_MIN Y. C results match all 84,
along with the previous full-tree hash and 612 explicit lookup cases. Invalid
coordinates/null generator and unsupported Nether preserve the output.

Successful builds and **all 25 CTest suites pass under GCC and optimized Zig**
for this production-model addition. No client code was executed or worlds
modified. Remaining critical validation: independently audit native entry
emissions/selection branches (the entry transcription remains shared), then
evaluate/switch public biome and village queries. Broader terrain/structure
support gaps in the main plan remain open.

Latest full-tree oracle checkpoint: `tests/bedrock_biome_tree_export.py` builds
the 7578-entry tree independently in Python, with original checksum-verified
MSVC sorting templates in a temporary C++ process. It does not invoke repository
C tree/sort/lookup code or client code. The resulting **8528 nodes** hash to
FNV-1a64 **9267237180816695684**, using the same explicit little-endian field
serialization as the earlier independent tree tests, including original leaf
source indices. `tests/bedrock_biome_tree_fixtures.h` preserves the hash and
**612 lookup fixtures**. Cases include one cached zero-distance selection for
every named biome, uncached counterparts, deterministic random points and points
on/adjacent to actual leaf interval endpoints, with previous-leaf cache reuse.

The C table/tree integration test now checks that full hash plus exact selected
node, original source index and mapped biome for every fixture. The affected
`bedrock_native_biome_table` suite passes on **GCC and optimized Zig** after
successful builds. Last full 25-suite runs were the previous C-table checkpoint;
this continuation changed the test/oracle only, not production generation.

Validation boundary: entry transcription is shared by C-table export and this
oracle. It independently validates construction, sorting and traversal on that
input, **not the native emission branches themselves**. Next audit those
branches independently, then combine seeded native climate and this classifier
in a C model before switching public biome/village queries. Reproduce fixtures:
`python -B tests/bedrock_biome_tree_export.py --exe <pinned-exe> --algorithm
<MSVC-17.1-algorithm-header>` on one command line; compiler defaults to local G++.

Latest C-model checkpoint: new `bedrock_biome_table.c` exposes
`getBedrockClimateLeavesModel` in `bedrock_noise.h`. Generated table
`tables/bedrock_biomes_1_18_30.h` stores all 7578 decoded seven-axis ranges
compactly as int16 endpoints plus project BiomeID symbols. The accessor expands
them to the existing tree-node format, retaining factory order. Count-only and
insufficient-capacity calls follow the existing atomic array/count contract.
The generated file reproduces byte-for-byte with
`tests/bedrock_biome_table_export.py --exe <pinned-exe>` (Python -B).

New `bedrock_native_biome_table` suite loads the full mapped table, checks
capacity preservation and representative native selections, builds its complete
tree, then verifies all 7578 leaf sources occur exactly once with intact ranges.
**All 25 CTest suites pass under GCC and optimized Zig**, following successful
builds. Zig required approved compiler-cache access outside the workspace after
the sandbox attempt failed; the subsequent actual build/tests passed.

This makes the transcribed list usable by C models; it does not establish
independent emission parity or switch public biome queries. Next: produce an
independent full-tree/classifier oracle using the versioned MSVC sort source,
audit emission branches independently and compare seeded native-model climate
classification before public integration. Preserve these new untracked files,
including the generated table, exporter, C module and test.

Latest mapping checkpoint: **all 50 used slots now have traced vanilla default
names**, with pinned name-byte, registration-call and slot-store checks passing.
`factory_entries` annotates all 7578 entries with `default_biome_name` and
`public_biome_symbol`. All 50 output symbols exist in `biomes.h`; aliases map
native legacy names to the project's established biome identifiers. This is a
public symbol mapping, not a claim about Bedrock's runtime numeric registry.
The native `mesa` name is built with an inline DWORD immediate at 0x321bef4;
its name-byte RVA is 0x321befa, unlike the other static string addresses.

Newly resolved groups include jungle/jungle_edge, stone/cold beach, birch and
roofed forests, cold/mega taiga, savannas/badlands, bamboo_jungle and mutated
variants. Provenance for each creation call, latest save and slot store is in
`additional_registry`. For example slot 0x53d1400 is mesa_plateau_stone, while
0x53d13f8 is mesa; slot 0x53d1510 is extreme_hills, distinct from meadow
0x53d1598. These are native assignments, not guessed temperature-band names.
Full list count remains 7578; old JSON hashes predate name/symbol annotations.
Next independent emission/branch audit and full classifier validation, followed
by production integration. All registry work remains a probe/model at present.

Latest registry checkpoint: **28 of 50 used slots now have traced default
names**, attached to entries returned by `factory_entries`. New provenance is
in `additional_registry`; both registry groups check pinned-client name bytes,
the direct creation call target 0x2fb0740 and the RIP-relative store destination.
All 28 checks passed. Object save/conditional assignment dataflow was inspected
in 0x321a8d0, tracking latest assignments before storage reuse.

Resolved additions include plains 0x53d1628, desert 0x53d1508, extreme_hills
0x53d1510, forest 0x53d1518, taiga 0x53d14e8, swampland 0x53d14f0,
river 0x53d14f8, frozen_river 0x53d1500, ice_plains 0x53d1540 and beach
0x53d1520. Mountain defaults: jagged_peaks 0x53d15f8, frozen_peaks 0x53d1580,
snowy_slopes 0x53d1588, grove 0x53d1590, meadow 0x53d1598, stony_peaks
0x53d1560. This distinguishes the negative/positive peak selection natively.
The two cave registrations now also have creation/save/store provenance.
No numeric runtime ID or custom registry override claim yet.

Remaining 22 slots: 0x53d13e8,13f0,13f8,1400,1408,1410,1418,1420,1450,
1468,1478,1480,1490,14a0,14b0,14c0,14c8,14d8,14e0,15a0,15b0,1600
(all suffixes share prefix 0x53d). Native ranges/order are unchanged, but old
full-JSON checksums below predate the additional name annotations. Next resolve
these slots, map public output IDs and independently audit full emission logic
and classifier behavior before production integration.

Latest constructor audit **corrects the earlier transcription**. Added
`tests/bedrock_biome_constructor_audit.py`: it invokes objdump on the pinned
constructor and annotates its static MOV register/field assignments. It does
not execute client code. All **135 cells** now match: 125 shared middle,
optional, plateau and shattered cells plus the ten initial ocean cells.
The audit found five shattered cells referencing **0x53d1510**, not 0x53d1598:
constructor offsets 0x3a0,0x3c8,0x3e0,0x3e8,0x3f0. RCX was reassigned at
0x346e281 before those stores; the previous manual table missed that change.
Corrected `terrain_tables()` and shared it across the transcribed helpers.

The complete list remains 7,578 entries but now uses **50 slots**, leaving 38
identities beyond the twelve resolved initial/cave slots. Updated compact
sorted-key ASCII JSON SHA256 of `factory_entries(pe)`:
`5b72b6894672119f802a39a6b621aae30cc6fd946fcb62d6572a987ee4e02067`.
Earlier 49-slot counts and list checksums below are superseded. This static
table audit is stronger than structural counts, but emission/branch selection
and full classifier parity still require independent validation. Reproduce:
`python -B tests/bedrock_biome_constructor_audit.py --exe <pinned-exe>
--objdump C:/msys64/mingw64/bin/objdump.exe` on one line.

Latest complete-order checkpoint: `factory_entries` now assembles **7,578
transcribed entries across 49 symbolic biome slots**, in exact factory pass
order: 22 initial entries, thirteen weirdness slices, two cave entries. The
last missing helper 0x346e8f0 emits 714 entries for each negative slice and
664 for each positive slice. Its negative branch splits erosion band 4 into
coast/beach and inland/middle entries; positive W combines those into one
selected-middle entry. Both retain the cold-only final pair. Calls/branches
are in TEMP `cubiomes-native-biome-entries-ocean.asm` (provisional filename).
The transcription uses `peak_entries(..., middle_slice=True)` and shared
constructor tables, preserving helper-specific emissions and selection rules.

Structural checks passed for all four middle slices (714,714,664,664), full
count 7578, valid seven-dimensional intervals and final cave order. Compact
sorted-key ASCII JSON SHA256 of `factory_entries(pe)` is
`7c5fa0640d0774db6b19df06f03d756ef5dc6685e527f84af672c180687ebbf6`.
This checksum is a transcription checkpoint, **not independent game evidence**.
No full native parity or public integration is claimed. Next: independently
audit constructor tables and emission selections, resolve the remaining 37
slot identities beyond ten initial and two cave names, map output IDs, validate
the full constructed classifier, then integrate production queries.

Latest high-slice transcription: `high_ordered_entries` adds four 650-entry
passes from 0x346f030, W=[-9333,-7666],[-5666,-4000],[4000,5666],
[7666,9333]. The helper loops temperature-major/humidity-major and emits
thirteen surface pairs per combination, at 0x346f285,0x346f2be,0x346f30a,
0x346f343,0x346f38e,0x346f3f0,0x346f43f,0x346f476,0x346f4ac,0x346f4f0,
0x346f539,0x346f582,0x346f5c6. It shares constructor tables with peak slices
but selects cold slopes for the near-peak region in all three coldest rows;
the other two rows use plateau selection. Its windswept near region falls
back to the selected middle biome, rather than the shattered-table result.
These distinctions are explicit in `peak_entries(..., high_slice=True)`.

Pinned-client structural checks pass for all four 650-entry high slices and
the 550-entry peak path after sharing code: valid intervals and alternating
depths. This is static transcription, not independent native-output validation.
TEMP disassembly: `cubiomes-native-biome-high.asm`. **Four remaining surface
passes** all call 0x346e8f0, W=[-10000,-9333],[-4000,-2666],[2666,4000],
[9333,10000]. After those: assemble the complete native factory order, finish
registry identity/numeric mapping, independently validate, then integrate.

Latest low-slice transcription: `low_ordered_entries` adds both **514-entry**
passes from helper 0x346fb60, W=[-2666,-500] and [500,2666]. Each starts with
two fixed surface pairs (calls 0x346fbd8/0x346fc2a), then loops 5x5 T/H with
ten surface-pair calls per combination. The coldest temperature alone emits
an eleventh pair at 0x34700b7; the branch is 0x3470073..0x3470076.
This gives 4+25*20+5*2=514 entries per pass. The code retains separate middle,
slope, beach, windswept-middle and windswept-beach selections. In particular,
positive weirdness can select the middle slot for the windswept beach region,
while negative weirdness retains the beach slot. The t>1,h<4 positive override
uses slot 0x53d1600. Slots remain symbolic pending registry resolution.

Pinned-client structural checks passed for count, valid seven-axis intervals,
alternating depths and representative cold-tail slot selection. These remain
manual transcriptions, not independent native outputs. Disassembly is TEMP
`cubiomes-native-biome-low.asm`. Remaining **eight** surface passes use helpers
0x346e8f0 (four calls) and 0x346f030 (four calls). Resolve those, the remaining
registry mapping and full-list validation before public integration.

Latest surface transcription: `peak_ordered_entries` adds both 550-entry peak
passes from 0x346f620, weirdness [-7666,-5666] and [5666,7666]. The helper
loops temperature-major then humidity-major (5x5), calling the surface-pair
helper at eleven sites 0x346f839,0x346f885,0x346f8d0,0x346f932,0x346f97c,
0x346f9b3,0x346f9e9,0x346fa2d,0x346fa76,0x346faba,0x346fafe.
Each call appends depth 0 then 10000. The transcription preserves overlaps.
It uses the middle tables +0x70/+0x138, plateau tables +0x200/+0x2c8 and
shattered table +0x390 from constructor 0x346dfb0. Nonnegative weirdness
selects non-null optional values, with separate cold slope, hot badlands,
temperature-based peak and windswept overrides. Slots remain symbolic.

Pinned-client structural checks passed for 550 entries per pass, seven valid
intervals per entry, depth alternation and representative negative/positive
biome slots. These remain manual static transcriptions, not independent native
outputs. The helper disassembly is TEMP `cubiomes-native-biome-peaks.asm`.
Next reconstruct the other ten surface passes (helpers 0x346e8f0,0x346f030,
0x346fb60), resolve remaining registry names/IDs and independently validate
the complete emitted list before public integration. Production code unchanged.

Latest cave transcription: `final_cave_ordered_entries` reports two
unconditional final entries, in order dripstone_caves then lush_caves.
Both use depth [2000,8999] (0x440a970), full temperature/erosion/weirdness
and offset zero. Dripstone uses full humidity and continentalness [8000,10000]
(0x526bbc0), slot 0x53d1568. Lush uses humidity [6999,10000] (0x526bbd0)
and full continentalness, slot 0x53d1570. These follow all thirteen weirdness
passes, at factory calls 0x3356dfd and 0x3356e21. Helper 0x34708a0 appends
one record, not a surface pair. The names come from registration strings
0x432b760 and 0x432b788 and conditional slot stores 0x321d397/0x321d33c.
Pinned-client checks verified the strings, order and stored depth interval.

Factory 0x3356e2d tests slot 0x53d1578 and skips the subsequent 0x3470a00
call when null. That slot's deep_dark registration is guarded by feature test
0x1c4e340 at 0x321d400. Its helper uses depth [11000,11000] (0x440a9c0).
The two unconditional cave entries in the probe exclude that experimental
entry. Do not count every disassembled branch as vanilla 1.18.30 generation.
Remaining: the other twelve surface weirdness passes, full registry identities
and numeric mapping, independent validation, then public integration.

Latest transcription: the probe resolves the ten default biome identities used
by the initial 22 entries. The cold-to-hot pairs are deep_frozen_ocean /
frozen_ocean, deep_cold_ocean / cold_ocean, deep_ocean / ocean,
deep_lukewarm_ocean / lukewarm_ocean, and warm_ocean / warm_ocean, preceded
by mushroom_island. The hottest deep band selects warm_ocean even though
deep_warm_ocean is separately registered. `initial_default_registry` records
each name's string RVA, creation call, latest object save and conditional slot
store. Names were checked against bytes of the pinned executable; numeric
runtime IDs and custom overrides remain unmodeled.

Also transcribed the **70 ordered entries** of the central valley helper
0x3470110, called at 0x3356ceb with weirdness [-500,500]. The first ten surface
pairs are emitted at calls 0x3470188..0x3470427. Then the nested 5x5
temperature/humidity loop emits 25 more pairs, using constructor tables at
object +0x70 and +0x138. A non-null optional slot replaces the base slot because
this pass's weirdness upper endpoint is nonnegative. The hottest row uses a
separate slot selection: 0x53d13f8 for humidities 0..2, 0x53d1400 for 3..4.
Output is in `central_valley_ordered_entries`, still with symbolic biome slots.
Count, valid seven-axis intervals, alternating depths and selected boundary
rows were checked. These are static transcriptions with structural checks,
**not independently observed native tree outputs**. Other twelve weirdness
passes, cave emissions, remaining slot identities and public integration remain.
The native valley disassembly is TEMP `cubiomes-native-biome-valleys.asm`.

New read-only `tests/bedrock_biome_parameters_probe.py` decodes the pinned
client's static int64 intervals and the factory's ordered weirdness passes.
Run it with `--exe <installed-1.18.30.4-exe>`. It validates the executable hash
through `NativePE`; it neither executes client code nor copies binary assets.
Actual ordered biome leaves and biome IDs remain unfinished.

The native intervals must retain their stored integers, including truncation
artifacts. Temperature knots are -10000,-4499,-1500,2000,5500,10000 (table
0x526ba30); humidity knots -10000,-3499,-1000,1000,3000,10000 (0x526ba80);
erosion knots -10000,-7799,-3750,-2224,500,4499,5500,10000 (0x526bad0).
Continental ranges at 0x526bb40 are [-12000,-10499],[-10499,-4550],
[-4550,-1899],[-1899,-1099],[-1099,5500]. Do not regenerate these by rounding
decimal thresholds or silently substitute Java's ranges.

Factory 0x3356b20 first constructs the table object with 0x346dfb0 and calls
0x346e5c0 once. It then invokes these helpers with successive weirdness ranges:

| Range | Helper RVA |
| --- | --- |
| -10000..-9333 | 0x346e8f0 |
| -9333..-7666 | 0x346f030 |
| -7666..-5666 | 0x346f620 |
| -5666..-4000 | 0x346f030 |
| -4000..-2666 | 0x346e8f0 |
| -2666..-500 | 0x346fb60 |
| -500..500 | 0x3470110 |
| 500..2666 | 0x346fb60 |
| 2666..4000 | 0x346e8f0 |
| 4000..5666 | 0x346f030 |
| 5666..7666 | 0x346f620 |
| 7666..9333 | 0x346f030 |
| 9333..10000 | 0x346e8f0 |

It then calls 0x34708a0 twice and conditionally 0x3470a00 if slot 0x53d1578
is non-null. Surface-pair helper 0x3470540 appends depth [0,0] then
[10000,10000] via 0x34707f0. The latter has no unwind record; explicit objdump
0x1434707f0..0x14347089b shows a 0xe0-byte record copy and end-pointer advance.
It jumps to 0x3472e10 when capacity is exhausted.

The probe now reconstructs all **22 initial ordered entries** from 0x346e5c0,
retaining biome slot RVAs. First comes a pair with full temperature and
continentalness [-12000,-10499]. For each of five temperatures, the next entries
are a pair at [-10499,-4550] and a pair at [-4550,-1899]. Humidity, erosion and
weirdness use the full interval; depth is 0 then 10000; offset is zero. Constructor
offsets 0x20..0x40 select the first pair's slots, 0x48..0x68 the second pair's.
The report was run against the pinned executable and checked for count, seven
ranges and alternating surface depths. The remaining thirteen passes are open.

Registry correction: slot 0x53d1550, used by the initial helper, is a runtime
pointer. 0x321b620..0x321b630 fills it only if null, from [rsp+0x48]. That stack
slot is **reused**: its latest store before the fill is 0x321b2e7, following the
`mushroom_island` construction at 0x321b2c7 with string 0x42f0458, length 15.
The earlier claim here that the fallback was extreme_hills was incorrect: it
followed the older store at 0x321aab4 and missed the overwrite. Track the latest
store for every reused stack slot when resolving the rest of the registry.
0x2fb0740 creates/registers a biome object, assigns an ID via 0x2fb2c50 and
places it in the registry vector; it is not merely a lookup. The ID allocator
uses 0x2fa2080 and the registry's next counter at +0x418. Actual remaining slot
identities/IDs still need tracing. 0x3223070 clears these slots; it is not their
initializer. RIP-relative MOV references are not found by the existing
probe's `--rip` LEA-only scan. Temporary `cubiomes-native-biome-entries-ocean.asm`
contains helper 0x346e8f0; its filename was provisional and does not identify
the helper's semantic role. Full factory/registry disassemblies are in TEMP as
`cubiomes-native-biome-tree-factory.asm` and `cubiomes-biome-registry.asm`.

Resumed 2026-11-07: all **24 suites pass under GCC and optimized Zig** after
successful builds. The independent exporter now also covers 6,561, 6,562 and
8,192 leaves using full-tree FNV-1a checksums (explicit little-endian fields,
no structure padding). These complement the 16 complete small-tree fixtures.
Insufficient-capacity tests check preservation of both entire output arrays.
This supersedes the pending-validation statements in the historical pause
notes below. Actual ordered biome entries, registry mapping and public biome
integration remain the next work; no new game observations were collected.

## Historical paused WIP checkpoint: nine-way builder

User paused work on 2026-11-07. The latest implementation is new, untracked
`bedrock_climate_tree.c`, exposing `buildBedrockClimateTreeModel` through
`bedrock_noise.h`; CMake includes it and a new `bedrock_climate_tree_build`
test target. This supersedes the older "implement nine-way construction"
next-step notes later in this file.

The builder accepts explicit ordered leaf ranges, not actual biome IDs.
For each larger list it sorts the current input again for each of seven axes,
groups by native float log/pow bucket size, scores wrapped absolute interval
widths, and snapshots the first strictly better candidate. It sorts the winning
bucket bounds by absolute midpoint, recursively builds the snapshot's children,
and flattens the result breadth-first so sibling nodes occupy contiguous slices.
Small lists use the native center-sum sort. Leaf source indices are retained;
internal nodes use UINT32_MAX. Temporary arenas/snapshots are freed.

Count-only calls use two NULL output arrays and capacity zero. Insufficient
capacity reports the required node count while preserving arrays; other errors
preserve all outputs. The builder validates leaf flags/ranges and allocation
size limits. It returns UNSUPPORTED when float bucket sizing does not reduce
the list or violates the expected nine-way grouping, rather than substituting
another construction rule. Depth/arena limits guard recursive construction.

`tests/bedrock_climate_tree_build_export.py` independently transcribes construction
in Python and sends sort requests to a persistent C++ process containing the
original, checksum-verified Microsoft STL templates. It does not invoke the
new repository C code or any installed game code. The generated header and
`tests/bedrock_climate_tree_build.c` check 16 complete synthetic trees through
730 leaves, including bucket boundaries and reversed inputs. All ranges,
child slices, flags and leaf-source mappings match in the GCC test.

At pause: **only GCC configure/build plus the new builder suite have passed**
for this change. Full 24-suite GCC/Zig runs and optimized builder validation
remain pending. Larger fixtures near 6,561 leaves and at 8,192 leaves were
planned but not written or run. Add those numerical/recursion checks next,
review output atomicity, then perform the pending compiler/suite validation.
Actual native entry construction, registry mapping and public biome integration
remain unfinished after this builder component. No new game observations were
collected. Detailed restart commands/status are in `BEDROCK_SUPPORT_PLAN.md`.

## Perlin constructor

`initBedrockPerlinFloatModel` implements `0x3052c90` from an explicit, nonzero
xoroshiro state. Three nextDouble draws are multiplied by double 256.0, then
rounded to float offsets (instructions `0x3052ccc..0x3052d1c`). It initializes
the identity permutation and runs forward Fisher-Yates for all 256 indices,
calling nextInt(256-i) even for i=255 (`0x3052d30..0x3052d60`).

Native xoroshiro vtable `0x522d240` selects bounded draws `0x3219450`, a jump
to `0x3219460`, and nextDouble `0x3219610`. The bounded path multiplies the
low 32 bits of nextLong by the bound, rejects products below (-bound)%bound,
and returns the high 32 bits. nextDouble uses the top 53 bits times 2^-53
(constant `0x4408a70`). Both match existing `rng.h` helpers. The shared
`xPerlinInit` therefore supplies exact draw/permutation math; the new wrapper
rounds offsets and refreshes the shared representation's auxiliary Y cache.
Native sampling uses offsets/permutation directly and ignores that cache.

Invalid release, null inputs and the forbidden all-zero xoroshiro state fail
without modifying noise or RNG. `tests/bedrock_perlin_init_export.py` is an
independent Python transcription, generating eight explicit-stream vectors
with complete 256-byte permutations, raw float offsets and both final RNG
words. They are tested in `bedrock_float_noise` alongside its 56 synthetic
sampling vectors. These are constructor tests, not seed-to-world observations.

## Climate initialization trace

Modern generator constructor `0x3354170` preserves its full 64-bit third
argument in RBX (`0x33541ad`). At `0x3354255..0x3354326` it applies the same
seed mixing as `xSetSeed` (xor 0x6a09e667f3bcc909, add golden-ratio constant,
two Stafford mixes), then takes two xoroshiro128++ words to create a positional
factory with vtable `0x522d298`. This is passed into `0x33578d0`, which calls
the climate constructor `0x33abd10` at `0x3357b78`. Its caller's seed source
is resolved below.

The climate constructor requests these names through `0x32198d0`:

| Name | String RVA | Named-stream call | First octave |
| --- | --- | --- | --- |
| minecraft:temperature | `0x43df388` | `0x33abd9a` | -10 |
| minecraft:vegetation | `0x43df3a0` | `0x33abfe0` | -8 |
| minecraft:continentalness | `0x43df3b8` | `0x33ac20a` | -9 |
| minecraft:erosion | `0x43df3d8` | `0x33ac44a` | -9 |
| minecraft:ridge | `0x43df3f0` | `0x33ac681` | -7 |
| minecraft:offset | `0x43df328` | `0x33ac8aa` | -3 |

`0x32198d0` hashes the name using a thread-local provider's virtual methods,
reverses bytes within each 64-bit digest half, and xors the halves with factory
state at +8/+16. It installs xoroshiro vtable `0x522d240`, replacing an all-zero
result with [0x9e3779b97f4a7c15,0x6a09e667f3bcc909]. The MD5 provider is now
independently resolved as described below.

For each double-Perlin field the constructor calls `0x30532f0` twice with the
same named stream. Its mode-1 path calls virtual +0x50, `0x3219b00`, which
consumes two xoroshiro words for another positional factory. Nonzero octave
amplitudes request an `octave_` name plus the signed octave number, then call
the Perlin constructor. Zero amplitudes do not instantiate that octave. The
coefficient path `0x305363d..0x305369b` stores frequency and weighted amplitude
as floats. The precise coefficient formulas are recorded below; they differ
from rounding the reference's final double coefficients.

## Resolved stream hashing and seed source

TLS initializer leaf `0x45d360` installs callable vtable `0x512f3d0` into the
TLS block at offset 0x218 and points the provider at itself at 0x250. Its
virtual +0x10 function is leaf `0x26fa270`, which installs digest vtable
`0x42c1248` into the newly allocated 0xa0-byte object. It sets four MD5 initial
words 67452301, efcdab89, 98badcfe, 10325476. The digest update at `0xc50720`
and finalizer at `0xc507f0` call compression routine `0xc4fbc0`. This routine
starts with MD5's little-endian word load, F boolean function, round constant
d76aa478 and rotate 7 (`0xc4fc1f..0xc4fc62`). The complete provider chain,
not just hash agreement with reference constants, establishes MD5 here.

The octave positional factory vtable `0x522d298` uses `0x3219a90` for named
streams; that wrapper calls the same `0x32198d0`, including its zero-state
fallback, and copies the result into the owned octave RNG.

The modern constructor's only direct caller is `0x31c92f0`. Its modern branch
at `0x31c9639..0x31c96a9` looks up property key `0x4de6d70`, trying the map
at +0x590 and then +0x550. The key is initialized in the PE data section with
inline ASCII `seed` (length 4, capacity 15). After checking stored value type 7
at +0x20, it loads the full QWORD value at `0x31c96a1` into R14. Missing/wrong
type falls back to zero. The QWORD is passed through R8 at `0x31c96f4` into
`0x3354170`. Adjacent legacy branches use a different virtual call and truncate
to 32 bits; those branches do not supply this modern constructor.

## Native amplitude and coefficient construction

The six default tables match the reference values. SIMD loads supply the
first four/eight entries, with explicit local stores providing the tails;
adjacent bytes in rdata are not part of a table unless actually loaded.

| Field | Amplitudes | Source loads/stores | Normalization float bits |
| --- | --- | --- | --- |
| temperature | [1.5,0,1,0,0,0] | `0x33abe14..0x33abe22` | `0x3f9fffff` |
| vegetation | [1,1,0,0,0,0] | `0x33ac05a` and zero tail | `0x3f8e38e3` |
| continentalness | [1,1,2,2,2,1,1,1,1] | `0x33ac284..0x33ac29a` | `0x3fbfffff` |
| erosion | [1,1,0,1,1] | `0x33ac4c4..0x33ac4d0` | `0x3fb1c71c` |
| ridge | [1,2,1,0,0,0] | `0x33ac6fb` and zero tail | `0x3f9fffff` |
| offset | [1,1,1,0] | `0x33ac924` | `0x3f9fffff` |

For array length L and index i, `0x3053662..0x305369b` calculates
`weight = float(float(1 << (L-1-i)) / float((1 << L)-1))`, then separately
multiplies by the float amplitude. Frequency is float(pow(2.0, firstOctave+i))
at `0x305363d..0x3053655`. For example the first temperature weight has bits
`0x3f430c32`; rounding the reference's final double product gives a different
result. The table length includes trailing zero amplitudes.

Normalization scans the first and last nonzero amplitude indices and uses
span=last-first. Helper `0x304fc50` calculates float32
`denominator = .1f * (1.f + 1.f / float(span+1))`, rounding each operation.
The caller promotes that float to double, divides the double constant 1/6
(`0x4409360`) by it, then rounds to float. Thus temperature, ridge and offset
normalize to the float immediately below 1.25; continentalness normalizes to
the float immediately below 1.5. The reference's rational constants cannot
be reused unchanged.

## Seeded climate constructor implemented

`initBedrockClimateNoiseModel` now implements these default tables, native
normalization/weights, MD5 named streams and their zero-state fallbacks. It
initializes a caller-owned `BedrockClimateNoise` with six double-Perlin fields
and 46 active Perlin instances. The object owns interior pointers and must
stay at its initialized address. No heap allocation is needed; invalid release
and null output leave state unchanged. The octave MD5 constants are fixed for
the supported default tables (-10 through 0); no runtime digest dependency is
introduced.

`applyBedrockSeed` initializes the generator's separate `terrainClimate` for
Overworld seeds, and `estimateBedrockVillageHeight` uses this native-derived
state. General biome queries retain their reference climate path pending
their own native sampling/classification audit. Java generation is unchanged.

`tests/bedrock_climate_export.py` independently transcribes the full seeded
constructor using Python integers, hashlib MD5 and NumPy float32 operations.
Six seeds (including 1 versus 4294967297, unsigned maximum and the high-bit-only
seed) produce 36 field fixtures, covering all 276 active Perlin instances:
complete permutation bytes, offsets, frequencies, weights and normalization.
It also generates 144 raw-bit seeded samples at fractional, negative and
world-boundary-scale coordinates. These use the independent NumPy sampler
factored from `bedrock_noise_export.py`; all 56 preexisting synthetic fixtures
remain identical after that refactor. The existing `bedrock_float_noise`
CTest suite checks both fixture sets, eight explicit-stream Perlin fixtures
and atomic invalid arguments. Regenerate the new header with
`python -B tests/bedrock_climate_export.py`.

All 22 CTest suites pass under GCC and optimized Zig/Clang. The existing 24
world-height and four cold-search snapshots remain unchanged. These checks
validate the transcription and integration, without adding actual game samples
or claiming complete world parity.

## Native point climate inputs implemented

`sampleBedrockClimatePointModel` transcribes `0x33ad410` using the seeded
generator's native climate and offset graph. It accepts block coordinates,
floors X/Z to quarts, and narrows Y to a signed short with explicit wrapping.
The native Y read is `movsx eax,WORD PTR [r14+4]` at `0x33ad69d`: this path
uses the actual block Y, not floor(Y/4)*4.

Both shift samples and their four-times/add warp use separate float operations.
The five climate fields use warped coordinates with noise Y=0. Native offset
wrapper `0x32183d0` constructs folded ridges as
`(abs(abs(w)-.6666667f)-.33333334f)*-3.f`, evaluates the offset graph and adds
its -.50375f bias. Depth is `(1.f - float(shortY)*.0078125f) + offset`, with
separate float rounding. Finally all six [T,H,C,E,depth,weirdness] values are
multiplied by float 10000 and truncated to signed 64-bit integers. The native
point structure duplicates these six coordinates as degenerate ranges and
sets its seventh offset coordinate to zero; the API returns the six values.

The model restricts X/Z to +/-30,000,000 blocks, requires a seeded Overworld
generator and preserves output on errors, including non-finite intermediate
noise. It does not classify a biome or consult a column cache/blending state.
`tests/bedrock_climate_point_export.py` independently generates 84 six-coordinate
fixtures over six seeds. Cases include negative quart boundaries, non-quart
Y values, signed-short wrapping, INT_MIN Y and world-edge coordinates. The
affected `bedrock_float_noise` suite passes GCC and optimized Zig; exact fixture
regeneration and diff checks pass. This adds no game observations.

## Classifier dependency located

Modern biome wrapper `0x324b4f0` calls `0x33ad410` at `0x324b52a`, then the
classifier `0x3212f70` at `0x324b548` with no cached leaf. Volume wrapper
`0x324fda0` does the same at `0x324feb4` / `0x324fed2`. The cached-column path
can instead call `0x33ad790`, which uses an existing horizontal sample and the
same block-Y depth/float quantization. The native source sampler must not be
replaced by the reference quart-Y path when exact block sampling matters.

The classifier iterates 0xa0-byte child nodes; distance function `0x3211da0`
adds squared interval distances for seven coordinates. Recursive traversal is
`0x3212ee0`. Updates require a strictly smaller signed distance, preserving
earlier/cached results on ties. Selected leaves return the pointer at +0x88.
The actual native tree construction, entry order and biome pointer mapping
still need audit before public biome IDs can use this path. Calling the shared
Java classifier with native coordinates alone would not establish that parity.

## Classifier traversal implemented; construction audit in progress

`findBedrockClimateTreeLeafModel` now implements native lookup over a caller's
explicit ordered tree. `BedrockClimateTreeNode` stores seven inclusive signed
ranges, a contiguous child slice and a leaf flag. Results are node indices,
not biome IDs. Optional cached leaves retain ties. The implementation uses
unsigned arithmetic for native modulo-2^64 subtraction, squaring and addition,
then compares distances as signed bit patterns. This avoids C signed-overflow
undefined behavior while preserving the native instructions. Native initial
candidate/distance data at `0x440cdf0` is [NULL,INT64_MAX].

Visited nodes receive range/child-slice checks. Depth/visit limits reject
cycles and excessive traversal; unvisited branches are not validated. An empty
internal tree returns NO_CANDIDATE. Errors preserve output, including when a
valid leaf was tentatively selected before encountering malformed metadata.
The model assumes parent ranges enclose descendants, as native construction
does. It does not build the native game's tree or map its biome pointers.

`tests/bedrock_climate_tree_export.py` independently transcribes lookup over
a synthetic 13-node graph, producing 590 query/cache cases. They cover all
seven axes, cached and traversal ties, signed-distance overflow and INT64_MIN
coordinates. The affected `bedrock_float_noise` suite passes GCC and optimized
Zig; malformed/cyclic graph and atomic-error checks also pass. These tests
establish explicit-tree traversal, not the actual biome entry list or ordering.

The modern tree factory is `0x3356b20`. Its default entry construction calls
`0x346dfb0` then the helpers `0x346e5c0`, `0x346e8f0`, `0x346f030`,
`0x346f620`, `0x346fb60`, `0x3470110`, `0x34708a0`, `0x3470a00`.
At `0x335703e`, leaf constructor `0x32120e0` receives the biome token from
the entry's +0 field and copies seven range pairs from the entry's +0x70
(the caller passes entry+8, and the leaf helper reads +0x68). Its center key
at node+0x98 sums the seven integer midpoints, truncating each signed midpoint
toward zero. Actual leaf-token mapping remains under audit.

Native tree construction uses **nine-way** grouping, not the shared Java
tree layout. Recursive builder `0x3212bb0` handles one entry directly, and
up to nine entries with sorter `0x325b3d0` followed by aggregate constructor
`0x32121f0`. For larger lists it tries all seven sort axes (`0x32123a0`),
buckets using `0x3212780`, and scores the sum of absolute interval widths
over all seven axes of all buckets. Only strictly smaller scores replace
the selected axis; equal scores retain the first axis. The original list is
sorted again for each candidate axis, so sort tie behavior remains important.
The selected buckets are then sorted with the chosen axis/alternate comparator
and their child lists recursively built.

Bucket size at `0x3212824..0x3212877` is
`int(pow(9.0, double(floorf(logf(float(n)-.01f)*.45511960983276367f))))`.
The logf thunk `0x3bfdc48` resolves through IAT `0x408e210` to import `logf`;
the double base at `0x4409700` is 9.0. Comparator selection and the underlying
sorter's tie behavior need further audit before constructing the final tree.

### Comparator and sorting audit, 2026-11-07

Axis comparator `0x32124f0` starts at the selected axis and compares all seven
keys cyclically, stopping on the first unequal key and using signed less-than.
If all seven match it returns false. The callable chosen by `0x32123a0` is:

| Mode passed in R8b | Callable vtable | Key getter | Key |
| --- | --- | --- | --- |
| false (candidate-axis sort) | `0x522cd60` | `0x3263a40` | signed midpoint |
| true (selected bucket reordering) | `0x522cd18` | `0x3263a00` | absolute midpoint |

The midpoint getter adds low+high using 64-bit wrap, then truncates the signed
sum divided by two toward zero. The absolute getter subsequently uses the
native xor/sub sign-mask operation; INT64_MIN remains its wrapped negative bit
pattern. Thus [-3,-2] has midpoint -2, and its absolute key ties [2,3] at 2.
Different interval widths with the same midpoint are also equal keys. Neither
comparator uses biome tokens as a final tie-breaker.

The small-list sorter `0x325b3d0` uses the precomputed node+0x98 center sum.
Its insertion path `0x3266e00` compares the signed sum strictly, retaining
equal-key order within that insertion pass. Axis insertion sorter `0x32662e0`
calls `0x32124f0` with the same strict comparison. This does not make the full
sort stable: larger ranges undergo partition swaps before insertion sorting.

Axis sort dispatcher `0x325b2b0` and center-sum dispatcher `0x325b3d0` are
MSVC-style introsorts. Both compare the byte size against 0x14a0; with native
0xa0-byte records, lists of at most 32 use insertion sort. Larger lists call
partition helpers `0x3266ba0` (axis) or `0x3267780` (center sum), with the
recursion allowance reduced by `(allowance>>1)+(allowance>>2)`. The smaller
partition is recursively sorted and the other processed in a loop. Exhausted
allowance calls heap construction and heap sorting (`0x3266720`/`0x3266a00`
for axis keys; `0x32672d0`/`0x32675d0` for center sums).

Axis partition helper `0x3266ba0` picks the middle index and invokes median
helper `0x326d730`. That helper compares the inclusive endpoint distance to
40, hence uses a median of three for n<=41 and a Tukey ninther for n>=42.
The ninther step is n>>3, with four three-element median operations. Equal
pivot values grow an equality range before the remaining elements are scanned
and swapped. The pivot rotation and heap tie paths are now implemented and
checked as described below.

For comparison, the versioned primary
[Microsoft STL 17.1 algorithm header](https://github.com/microsoft/STL/blob/vs-2022-17.1/stl/inc/algorithm)
contains `_Med3_unchecked`, `_Guess_median_unchecked`,
`_Partition_by_median_guess_unchecked` and `_Sort_unchecked` with this structure.
The header was downloaded read-only into TEMP as
`cubiomes-msvc-algorithm-17.1.h`, SHA256
`cd9c00065b6607f021a34dfe4b34c772fff8022dacc316cbfbf5d1f25850fd47`.
It is a cross-check of source structure, not a replacement for pinned native
instruction evidence or proof that an arbitrary platform's std::sort matches.
The later portable implementation preserves the source attribution and license
as described below.

### Portable native ordering implemented

`bedrock_climate_sort.c` implements `sortBedrockClimateTreeIndicesModel`.
It orders an explicit list of node indices by signed cyclic midpoint,
absolute cyclic midpoint or center sum, preserving native record swaps without
moving the node storage. Native midpoint addition/absolute value and center
sum wrap use unsigned arithmetic and signed-bit comparisons; no signed C
overflow is invoked. Referenced intervals/indices and mode/axis are validated
before any index-list mutation. No heap allocation or platform qsort is used.

The partition equality expansion, two scan directions and pivot rotations
match `0x3266ba0`. The heap path `0x3266720` chooses the right child on equal
keys (`0x326688d..0x3266896`), moves the hole down, then raises the saved value
only on a strict parent comparison (`0x3275d0b..0x3275d12`). This behavior is
retained in both heap construction and fallback sorting. Native move-only
vector ownership bookkeeping is represented by index movement here.

The sort algorithm structure was adapted from the versioned Microsoft STL
source and cross-checked with the pinned native disassembly. Its Microsoft
copyright/SPDX notice is retained in the implementation, with the full Apache
2.0 plus LLVM exception text in `LICENSES/Microsoft-STL.txt`. The implementation
is a C/index-based adaptation; the rest of the library's source is unchanged.

`tests/bedrock_climate_sort_export.py` verifies the local Microsoft algorithm
header, extracts its original standard-library templates into a temporary
C++ oracle, and compiles them with G++. Python independently computes native
integer comparator keys. Neither the oracle nor generator includes the new
repository C sorting code. The oracle runs only synthetic index records;
it does not execute any installed game code. It emits 630 normal introsort
and 630 heap-sort permutations, covering all modes/axes, natural/reversed/
rotated input, ties, signed extremes and sizes 0,1,2,9,32,33,41,42,65,129.

Normal permutations and atomic API errors are checked in the linked library's
`bedrock_float_noise` test. New CTest `bedrock_climate_ordering` compiles the
actual ordering C source into an isolated binary to force its private heap
fallback, checking the separate 630 oracle permutations. This avoids relying
on ordinary inputs accidentally exhausting the recursion allowance.
All 23 suites pass under GCC and optimized Zig; exact fixture regeneration
and `git diff --check` pass. These tests establish ordering on explicit records,
not the native biome entries, their registry mapping or complete world parity.

Regenerate with `python -B tests/bedrock_climate_sort_export.py --algorithm
<path-to-versioned-header>` (the command is one line). The exporter checks
SHA256 after LF normalization:
`30c86c1609b68ac56c3e1add17402254c759c6b9bb92a531e97133a3f23e448e`.
The earlier `cd9c...` checksum is for the downloaded CRLF file.

Next: implement nine-way tree construction using this ordering, finish native
entry construction and biome registry mapping, then integrate native point
sampling/classification into public biome and village-volume queries. Height
cache lookup and blending remain separate.

Ordering disassemblies saved in TEMP: `cubiomes-native-tree-sort.asm`,
`cubiomes-native-tree-small-sort.asm`, `cubiomes-native-tree-insertion-sort.asm`,
`cubiomes-native-tree-small-insertion.asm`, `cubiomes-native-tree-partition.asm`,
`cubiomes-native-tree-median.asm`. Getter leaves at `0x3263a00` and `0x3263a40`
have no unwind entry and require explicit-address objdump inspection.
Heap evidence is saved as `cubiomes-native-heap-0x3266720.asm`,
`cubiomes-native-heap-0x3266a00.asm`, and
`cubiomes-native-tree-heap-sift.asm` (actual push helper `0x3275cb0`). The file
`cubiomes-native-tree-heap-push.asm` contains `0x326bd10`, a move helper;
do not mistake its filename for the actual comparison/sift routine.

Additional disassemblies saved in TEMP: `cubiomes-native-biome-tree-factory.asm`,
`cubiomes-native-biome-tree-build.asm`, `cubiomes-native-biome-tree-recursion.asm`,
and `cubiomes-native-tree-0x32121f0.asm`, `-0x32123a0.asm`, `-0x32125b0.asm`,
`-0x3212bb0.asm`. These are read-only source inspections, not executed client
code or game observations.

Disassemblies are reproducible with the pinned probe and saved in TEMP as
`cubiomes-native-modern-constructor.asm`, `cubiomes-native-modern-init-factory.asm`,
`cubiomes-native-climate-constructor.asm`, `cubiomes-native-named-random.asm`,
`cubiomes-native-octave-random-factory.asm`,
`cubiomes-native-octave-constructor.asm`, `cubiomes-native-perlin-constructor.asm`
and `cubiomes-native-climate-sample.asm`. The file named
`cubiomes-native-modern-noise-init.asm` contains `0x3354610`, a destructor;
do not mistake it for initialization.

Latest capped asset/parser research (2026-11-21): see first ACTIVE handoff in bedrock-resume.md. New hash-backed two-biome asset manifest and read-only audit88anchors/5vtables/3schema names pass; native floor callback appends16-byte records. Generic parser order and scalar mappings remain unverified, so no automatic runtime binding yet.

Capped schema mapping confirmed 2026-11-21: ceiling appends vector+18; sea->component+30 waterReplacement, foundation->+38 stoneReplacement, beach->+40 patchMaterial. Expanded pinned audit107anchors/9vtables/5schema names passes. First ACTIVE resume handoff records all addresses and the still-open generic array visitation proof.

Capped generic-parser trace correction (2026-11-21): interface+48 resolves the block-material element decoder2fd1780/vtable51d2988, virtual+18=1020a80->2fb6900. This is not JSON array traversal. Audit117anchors passes. First ACTIVE resume entry preserves the full call chain and next caller search.

Native capped asset array order confirmed (2026-11-21): property wrapper2fbdb20->2fc5c40->2fd19c0 installs arrayvtable51d29c0; +30=10211e0 visits numeric indices0..size-1, dispatching each before increment. Combined with appendcallbacks this proves asset floor/ceiling list order for seed assignment. Audit132anchors/10vtables passes. Latest resume handoff records exact instruction chain and destructor/visitor corrections.

Vanilla capped parameter/token lookup and binding implemented (2026-11-21), generated table checked against installed assets; both biome orders/scalar bindings and transactional errors tested. Fresh GCC26/26 and Zig26/26 pass. First ACTIVE resume entry records contracts and next owned-noise composition work.

Owned capped candidate noise setup and borrowed views implemented (2026-11-21). Eight independent combined hashes cover floor/ceiling seed order, fresh MT, patch original seed and uint32 wrap. Fresh GCC/Zig26/26 pass; first ACTIVE resume entry documents ownership/lifetime contracts and next mixed actual-painting coverage.

Independent mixed Nether painting validation added (2026-11-21): 256 columns with ordinary/basalt/soulsand builders, independent NumPy block/result hash and next MT words. Vanilla lookup/binding/owned noise/views compose through chunk dispatch and alias output. Fresh GCC26/26 (9.20s), Zig26/26 (5.67s) pass. First ACTIVE resume handoff records fixture inputs and remaining block-registry integration.

Capped block facts integrated (2026-11-21): basalt53fe878/kind3, blackstone53fe9c8/kind3, soul_soil53fe888/kind15, backed by expanded pinned surface-facts audit. Dense registry33-state test passes; fresh GCC26/26 (14.21s) and Zig26/26 (4.32s). First ACTIVE resume entry records name/hash/constructor/material provenance and default-state limits.

Named-registry mixed Nether integration now matches the independent painting oracle (2026-11-21), GCC26/26 and Zig26/26 pass. Remaining Mesa factories traced to vtables522cd48 (setup32244f0/column3223860) and522cc70 (setup346a4b0/column3469af0). Latest resume handoff records gate verification and implementation next steps.

Mesa gate/setup streams traced (2026-11-21): modern3223860 setup32244f0->3224270 builds Xoroshiro positional noise aggregate32575e0 and separate MT band helper32246f0. Legacy3469af0 setup346a4b0 uses MT octave constructors. New static audit27anchors/4vtables passes. First ACTIVE resume handoff records exact streams, addresses and remaining decoding.

Modern Mesa192-band generator implemented (2026-11-21), including native MT bit27 booleans and conditional draw order. Six independent full-table/next-MT fixtures pass; expanded static audit50anchors/4vtables passes. Fresh GCC26/26 (14.59s), Zig26/26 (4.30s). Latest resume entry records algorithm and remaining modern column/noise work.

Modern Mesa band lookup implemented (2026-11-21): native roundf(normalizedNoise*4), wrapping int32 Y sum and unsigned64 modulo192. Forty-five independent lookup fixtures pass; GCC26/26 and Zig26/26 pass. Audit63anchors passes. Actual named setup is3219be0;32575e0 only copies aggregate octave pairs. Latest resume handoff preserves full correction and next paint/noise trace.

All four modern Mesa noise configurations traced (2026-11-21): clay_bands_offset[-8;1], badlands_surface[-6;1,1,1], badlands_pillar[-2;1,1,1,1], badlands_pillar_roof[-8;1]. Expanded native audit86anchors/4vtables plus names/amplitudes passes. Latest resume entry records initializer/fork addresses and still-open exact paired octave initialization.

Mesa modern octave fork semantics confirmed (2026-11-21):30532f0 mode1 calls Xoroshiro virtual+50 ->3219b00, consumes two words per half then octave_N named forks. Existing initCaveOctaveField reusable after extending hashes through octave_1 for pillar. Audit101anchors/5vtables passes; latest resume entry records outstanding digest-provider check and implementation details.

Modern Mesa named noise implementation added (2026-11-21): four owned paired fields, sign-extended32bit setupseed, existing named/octave fork reuse extended through octave_1. All120independent NumPy samplebit fixtures match; fresh GCC26/26 (14.20s), Zig26/26 (4.46s). Latest resume handoff records API and next full-column painting work.

Modern Mesa pillar arithmetic implemented (2026-11-21),80independent scalar fixtures pass. Expanded audit110anchors/5vtables plus pillar constants passes. Fresh GCC26/26 (14.01s), Zig26/26 (4.46s). Latest resume handoff records pillar transforms and remaining paint kernel decoding.

Modern Mesa painting branch inventory audited (2026-11-21), native audit146anchors/5vtables passes. Identified pillar-fill-before15limit, exactbedrock stop, exactair reset, stone-only paint, flags/counters and property-preserving color resolver. First ACTIVE resume handoff records unresolved globals/schema and required operation order before fullcolumn implementation.

Mesa attribute slots and high-surface states resolved (2026-11-21): clay+0/resolved+60, hardclay+70/resolved+d0, bryce+e0, forest+e1; high globals53d10b0 grass and53d1370 dirt. Native audit162anchors/9vtables passes. First ACTIVE resume entry records exact provenance and outstanding color/dirt property and cosine identification.

Mesa property identities confirmed (2026-11-21): property59=color(count16),66=dirt_type(count2), plus exact cosf import. Native audit169anchors/9vtables passes. Latest resume handoff records constructor/name evidence and next full explicitpainting kernel with resolved state tokens.

Explicit modern Mesa painting kernel implemented (2026-11-21),72independent fullcolumn/nextMT fixtures plus alias/rollback/abort cases pass. Fresh GCC26/26 (9.23s), Zig26/26 (4.23s). First ACTIVE resume handoff records explicit-state contract, exact counters and remaining edge coverage/sampled/driver work.

Sampled modern Mesa column wrapper implemented (2026-11-21): native coordinate transforms, conditional roof noise, floor(height)-bufferMinY, delegation to explicitpainting. Thirty-two independent input fixtures drive64forest composition checks; GCC26/26 and Zig26/26 pass. Latest resume entry records driver/edgecase work still open.

Mesa edge contracts validated (2026-11-21): current-color fallback, lower scan bound and material0nondefault-air pillar fill excluded from15layerquota. Hand-derived fullcolumn cases pass; GCC26/26 (9.26s), Zig26/26 (5.53s). Latest resume entry identifies nativeOverworldfloor/Mesa driver composition as next step.

Seeded Overworld floor-to-modernMesa APIs implemented (2026-11-21), sharing NONE floor stage. All72independent seeded column/nextMT fixtures match; GCC26/26 (14.27s), Zig26/26 (4.32s). Latest resume entry records sampled/alias checks and mixedOverworld integration still needed.

Modern Mesa mixed Overworld chunk API added (2026-11-21), preserving oldAPI support sets and sharedstage ordering. New256column NONE/Mesa driverfixture checks layouts/fullMT/alias/finalcolumnrollback. Fresh GCC26/26 (14.27s), Zig26/26 (4.35s). Latest resume handoff records actualmixedpainting andvanillabinding work still needed.

Vanilla Mesa parameter/token bindings added (2026-11-21), sixasset rows withSHA256 provenance/generatedtable and--check. Flags preserveassetfacts (forestonlymesa_plateau_stone). Fresh GCC26/26 (14.69s), Zig26/26 (4.22s), assetcheck pass. Latest resume handoff records colors/blockfacts binding still needed.

Native Mesa enum maps confirmed (2026-11-24): color0..15 white/orange/magenta/light_blue/yellow/lime/pink/gray/silver/cyan/purple/blue/brown/green/red/black; dirt_type0normal,1coarse. Final property vtables51ae110/51ae158 serialize via2e8c790/2e8e5b0. Audit195anchors/9vtables plusenumstrings passes; latest resume entry records evidence and next registrybinding work.

Paused at user request (2026-11-24). The first ACTIVE entry in docs/bedrock-resume.md records the complete current stopping point. Hardened/stained clay native registration and kind-3 facts are audited successfully; new C color/dirt parsing and registry duplicate handling remain unbuilt and untested. Default empty-state equivalence to white/normal still needs proof. Prior GCC/Zig 26/26 passes predate these edits. Preserve all WIP; resume with alias evidence and tests before Mesa state assembly and remaining full-support work.

Resumed 2026-11-24: explicit clay colors/dirt variants and rejection/rollback tests added; header contract updated. Fresh GCC 26/26 (4.52s parallel) and optimized Zig 26/26 (3.33s parallel) pass. Default aliases remain unproven. Corrected native interpretation: leaf 2d56910 copies descriptor property identity to block+298; stained-clay vtable51bd0f0+508 dispatches through leaf2d567a0 to virtual+500 with descriptor+10. Latest ACTIVE resume entry records the next trace and full remaining scope.

Vanilla Mesa painting-state binder implemented (2026-11-24): bindBedrockMesaSurfaceStates118Model validates a dense named registry and resolves all required default states, coarse dirt and 16 clay colors, with missing/ambiguity rollback. Native table starts raw bits0 and selects entry0; dirt/stained-clay post-table vtables51edc38/51bd0f0 +4c8 both use friction-only leaf2d52b90, supporting default normal/white aliases. Expanded surface-facts audit246anchors plus hook pointers passes. Forty-five-state binder regression passes, fresh GCC26/26 (6.26s parallel), Zig26/26 (1.95s parallel). Latest ACTIVE resume entry records evidence and next actual mixed painting integration; full support remains incomplete.

Independent actual mixed Overworld painting integration added (2026-11-24): new NumPy exporter/fixture composes NONE/default/swamp/frozen/Mesa, full-column hashes, per-column results and next MT words. C test binds33namedstates, plains/beach and all6Mesa parameter rows, initialized noise/bands, validates aliasing/full-MT equality and final-column rollback. Branch counters require pillars/forest/swampwater/lilies/frozenice/sanddraws. Fixture regeneration deterministic. Fresh GCC26/26 (3.66s parallel), optimized Zig26/26 (3.01s parallel) pass. Latest ACTIVE handoff records exact synthetic inputs and next legacyMesa work; no game/world-seed parity claim.

Legacy Mesa64-band generator implemented (2026-11-24): generateBedrockLegacyMesaBandsModel follows346a9c0, fewer color runs and pre-advanced white indices, consumes offsets after table end. Sixteen independent NumPy table/nextMT fixtures include seed85 post-end draws. Mesa audit243anchors/9vtables passes; fresh GCC26/26 (5.73s parallel), Zig26/26 (1.82s parallel). Setup346a4b0 creates simplex4+1 on MT A and simplex1 then bands on fresh MT B with same32bitseed; latest ACTIVE resume records addresses and remaining noise/selector/paint work. No full-goal completion claim.

Legacy Mesa owned setup/raw noise/band selector implemented (2026-11-24): fiveMT-Arecords plus freshMT-Brecord then64bands;8fullstatehashes,168simplexsamplebits,50signedmod/half-tie lookups pass. Native346ac20 usesXZ/512 and nearbyintf(noise*2), verified exactIAT408e328; modernusesroundf. Model rejectsnegativeout-of-table indices transactionally. Mesa audit267anchors/9vtables plusimport/constant passes; fresh GCC26/26 (6.56s parallel), Zig26/26 (2.07s parallel). Latest ACTIVE resume records legacy pillar evidence (firstXZ*.25,minabs(surface),roofXZ/512,capceilabsroof*50+14) and remaining column/dispatch/fullscope.

Explicit legacy Mesa painting kernel implemented (2026-11-24): applyBedrockLegacyMesaSurfaceColumnModel preserves ordinary-order depth, exclusive scan floor, air/water fill below lower-35+trunc(height) beforequota, forestsea+23/highsea+3/bands64, updatedclayfallback and atomic errors. Independent216fullcolumn/depth/nextMT fixtures, alias/lookuprollback andhand-derivedfallback pass. Native Mesa audit307anchors/9vtables pluslegacyconstants passes; fresh GCC26/26 (4.36s parallel), Zig26/26 (2.42s parallel). Latest ACTIVE resume records allnativebranches and next sampledpillar/floor/chunkcomposition; fullgoal remainsincomplete.

Sampled legacy Mesa composition implemented (2026-11-24): combineBedrockLegacyMesaPillarModel andapplyBedrockSampledLegacyMesaSurfaceColumnModel preserve raw4octaveXZ*.25, roof/bandXZ/512, ceilabsroof*50+14 cap, directheight-to-legacyfloor threshold. Independent144scalarbitcases and120sampledinputrows drive240forestcompositionchecks; previous216independentfullcolumns retained. Audit333anchors/9vtables passes; final fresh GCC26/26 (3.79s parallel), Zig26/26 (2.87s parallel). Latest ACTIVE resume records no-floor-yet boundary and next driver/mixedchunkwork; fullgoal remainsincomplete.

Both Mesa versions integrated into mixed Overworld dispatch (2026-11-24). New seeded sampled legacy API composes raw floor draw/placement then legacy float/painting. Additive WithMesa chunk API accepts separate borrowed modern/legacy metadata while older APIs retain support sets. Independent second256-column NumPy fixture includes both Mesa versions and NONE/default/swamp/frozen, named registry/vanilla parameters, actual painting, shared-stream results and next words; aliasing/missing metadata/final-column rollback pass. Both mixed fixtures regenerate deterministically. Fresh GCC26/26 (6.34s parallel), Zig26/26 (2.23s parallel), native Mesa audit333anchors pass. Latest ACTIVE resume records exact contracts, inputs and remaining provider/climate/native-grid/seed/full-world work.

Native steep-material selection implemented (2026-11-24). selectBedrockSteepSurfaceOverrideModel scans CURRENT neighboring columns, clamps local edges, honors signed16 map caps, skips air TYPE and Y<=0, counts water, and applies strict directional height gap>3. Schema callbacks prove north70/south71/west72/east73. Independent32768 decisions, changed-neighbor gap4->3 and error rollback pass. New static audit67anchors/4callbacks/5strings passes; fresh GCC26/26 (7.22s parallel), Zig26/26 (2.24s parallel). Latest ACTIVE handoff records native evidence and next vanilla mountain binding/per-column integration; no full-world parity claim.

Vanilla steep mountain binding added (2026-11-24): hash-backed exporter/table/manifest resolves frozen_peaks packed_ice and jagged_peaks/snowy_slopes/stony_peaks stone, all north/east true. Native emplace32768e0 zeros temporary component+70..73 before32769f0 copies flags, proving omitted south/west false. Lookup and canonical token binder validate atomic errors. Steep audit82anchors/4callbacks/5strings and asset --check pass; fresh GCC26/26 (6.75s parallel), Zig26/26 (1.88s parallel). Latest ACTIVE resume records crucial next staging: current-column floor/prepass plus prior painted neighbors must exist in private full-chunk storage before slope lookup; no precomputed initial-terrain override grid.

Current-block steep overrides integrated (2026-11-24): additive WithSteep chunk API stages full input chunk privately, then current floor/prepass before selecting default/swamp/frozen overrides and drawing default thickness. Earlier painting remains visible; old APIs retain explicit behavior. Third independent mixed256column fixture asserts changed-neighbor decision (height90->89 makes later gap3->4), fullblocks/results/MT, alias and late rollback. All3mixedfixtures regenerate deterministically. Fresh GCC26/26 (6.66s parallel), Zig26/26 (2.36s parallel); steep audit85anchors/4callbacks/5strings passes. Latest ACTIVE handoff records contracts and next ordered material adjustment discovery.

Adjustment provenance and modern noise setup added (2026-11-24). Native2fa64a0 uses normalized3D3050860/2c55610 at scaledXYZ, lower-inclusive/upper-exclusive noise bounds, ordered rules and roundf/clamped height endpoints. Hash-backed inventory records17biomes/32rules, retaining omitted scale/heights; hell has two sea_level expressions. Modern33587f0 seeds MT32, skips20202words, builds3reverse-offset records/amplitude1/7; owned setup matches8independent state hashes. Audit55anchors/getter/import and inventory --check pass; fresh GCC26/26 (6.79s parallel), Zig26/26 (1.81s parallel). Latest ACTIVE handoff preserves exact addresses, initial top-of-buffer fold/extra record DWORD uncertainties, and next3Dsampler/default/expression/binding work.


Paused at user request (2026-11-24). Latest first ACTIVE handoff in bedrock-resume.md saves the complete native 3D simplex transcription (2c55610), arithmetic/rank/permutation anchors, verified G3/radius/scale constants and exact next implementation/fixture/audit steps. No sampler code or new tests were added in this research-only step. Last GCC/Zig 26/26 results belong to the prior adjustment initialization checkpoint. Full support remains incomplete; all WIP is saved locally and uncommitted.
