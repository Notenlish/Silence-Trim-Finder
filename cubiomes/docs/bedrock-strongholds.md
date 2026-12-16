# Bedrock 1.18.30 stronghold construction

Continuation checkpoint, 2026-11-05. `bedrock_stronghold.h/.c` adds an
explicit-input/selected-start construction, native chest-attempt geometry and
the shared randomized stone-shell phase and all thirteen piece RNG stages.
Candidate/nearest/area APIs remain in `bedrock.h`. Construction is experimental:
the child geometry and rules are adapted from the pinned MIT reference, with
native RNG, traversal, constructor and height audits. Broad independent native
layout parity has not been established. Actual block placement, frame-direction
mapping, loot, native village biome/height acceptance and general world population
remain incomplete. Cold eligibility's search schedule and RNG exit now have a
separate explicit-acceptance model.

## Construction at a selected chunk

`buildBedrockSelectedStrongholdLayoutModel` derives construction setup from
world seed and start chunk. It requires an **already selected chunk and an
already initialized linked-stronghold eligibility list**. It does not query
eligibility or silently model its first-use initialization. With those explicit
conditions, no caller-supplied intermediate seed or skip count is needed.

Native base constructor `0x2e1a8b0` derives two odd coefficients from
MT(low32(worldSeed)), using `(raw >> 1) & ~1` plus one, and stores them at
+0xbc/+0xc0. `0x2e1ab00`, at `0x2e1adf1..0x2e1ae08`, computes
`(chunkX*a + chunkZ*b) XOR low32(worldSeed)`, with wrapping 32-bit arithmetic,
then seeds MT at `0x2e1ae57`. This happens to match the already implemented
population-seed formula, so the two stages share that calculation; their
subsequent draw order and purpose are distinct.

The shared wrapper `0x2e1a720` burns one nextInt31 at
`0x2e1a761..0x2e1a767`, calls eligibility at `0x2e1a7cc`, then directly calls
the start factory at `0x2e1a826`. With initialized eligibility, type-5 method
`0x33de4b0` searches the cached village list and/or performs its own local static
candidate calculation; it does not change the passed RNG on that path.
The start factory `0x33de640` forwards that same state to `0x33df170`.

The first-use exception is concrete: when +0x168 is clear, eligibility calls
`0x33de6d0`, which reseeds the passed RNG from the world seed at `0x33de73f`
and uses it for linked-village search. It does not restore the earlier state.
This path must not be collapsed into the initialized-list path or claimed as
supported by the selected-start API. Locating/selecting a stronghold start and
constructing its pieces are still separate operations.

### First-use eligibility schedule

`initializeBedrockStrongholdEligibilityModel` models the cold initialization
schedule with a callback supplying village biome/height acceptance. It does
not replace `findBedrockVillageStrongholds`, whose reference-derived double
trigonometry differs from this native path, or broaden the selected-start
builder's initialized-list contract.

Native `0x33de6d0` seeds MT from low32(worldSeed), draws one float multiplied by
float32(2*pi), then one bounded-16 distance offset added to 40. Angle updates
remain **float32**, adding 1.8849557638168335 after a find or
0.7853981852531433 after a miss. Each attempt floors the float32 distance times
lookup cosine/sine and scans [center-8,center+7], X outer, Z inner. It accepts
at most one village per attempt and stops after three finds or 1000 attempts.
Reaching 1000 initializes the native cache even with zero, one or two entries;
it is not a search-limit error.

The sine table is not the Java double-input table. Initializer `0x5640` fills
65536 entries using `sinf(float32(index*0.0000958738019107841))`. Query indices
truncate float32(angle*10430.3779296875), with a float32 +16384 before truncation
for cosine, and mask to 16 bits. The model evaluates only needed entries with
the host `sinf`; cross-platform bit-identical native CRT results remain unproven.
Native constants are at 0x440889c, 0x44098cc, 0x4409cb4, 0x4409cbc,
0x4409560 and 0x4409040 in the pinned executable.

The type-7 village constructor `0x33e9a00` installs vtable `0x52490e0`.
Its eligibility slot +0x28 resolves to `0x33e9c90`. Every scanned chunk,
including non-candidates, reseeds the **passed shared RNG** at `0x33e9d27` with
the normal village regional seed, then draws four bounded-26 values at
0x33e9d46/63/7f/a1. Their pairwise averages select the village chunk. Only a
matching chunk reaches biome/height callbacks at 0x33e9e29/97; those calls do
not receive the shared RNG. A rejected chunk still leaves the four-draw state.
The model caches regional placement calculations for speed and reconstructs
that final reset/state at `lastQuery`, retaining native query counts/order.

The acceptance callback runs only for actual village placement candidates,
in native order. It supplies the still-unresolved game biome/height result;
synthetic acceptance is not game evidence. Returned chunks are in chunk units.
To construct a selected start immediately after cold initialization, pass the
returned RNG to `buildBedrockStrongholdLayoutModel` with chunk*16+2. Do not
discard another start word: the wrapper's discard preceded the cold reseed.
The caller still owns cache lifecycle, eligibility and start selection.

Thirty NumPy fixtures cover five seeds (including low32 equivalence), accept
all, reject all, delayed/coordinate-dependent acceptance and termination with
one or two cached villages. They check accepted chunks, the entire candidate
callback trace, attempt/query counts, final query and MT state/next word.
Callback errors and invalid results preserve output/RNG; callback-owned side
effects are outside that guarantee. Reproduce with
`python -B tests/bedrock_stronghold_eligibility_export.py`; CTest target is
`bedrock_stronghold_eligibility`.

### Native modern-source village biome volume

`checkBedrockVillageBiomeVolumeModel` now supplies the biome part of the
acceptance callback, given the height-provider result and inclusive biome-source
Y bounds. It uses the current backend's climate sampler; native biome/terrain
parity is not implied by this geometric audit. It does not replace the existing
reference viability API or silently choose an estimated height.

The modern generator constructor `0x3354170` installs vtable `0x5241208`.
Its +0x120 getter `0x3356b10` returns the biome source at +0xc20, created through
`0x3356b20` and `0x3358ff0`/`0x3359080`. Source vtables `0x52411b0` and
`0x5241188` dispatch area slot +0x18 to `0x3250900` and `0x324ff70`; these
implement the same block-space sample schedule. The older layered generator's
`0x323f3a0` area method is a different implementation and must not be substituted.

Village eligibility `0x33e9c90` passes block center (chunk*16+8), the selected
height, radius 2 and the village allowed-ID span. Native area traversal starts
at X/Z center-2, increments each by 4 through center+2, and visits Y innermost
from max(centerY-2,buildMinY) through min(centerY+2,buildMaxY), also by 4.
Clipping changes the first Y sample without realigning it. Normally this is
eight samples, including the upper plane; an empty clipped Y range passes.
The existing reference API instead uses the chunk origin and one lowest-Y
quart plane, so its output is deliberately unchanged.

Registry initialization `0x321a8d0` resolves the village constructor's ten
biome pointers to plains, sunflower_plains, savanna, ice_plains, taiga,
taiga_hills, cold_taiga, cold_taiga_hills, desert and meadow. The hill variants
are legacy IDs absent from the modern backend; the other eight normalize to
its existing village allowlist. The two planes matter in the backend itself:
seed 1, chunk (-100,-100), center Y=13 passes the lower plane but fails the
upper; chunk (30,35), center Y=9 does the reverse. Regression tests cover both,
clipping/empty intervals, signed coordinates and atomic invalid inputs. These
are backend regression cases, not new game observations.

The remaining height dependency is now identified. Shared generator
`0x3245390` builds the per-pass provider bundle with `0x3244ad0`, whose
`0x3470b60` installs height-adapter vtable `0x5207e18`. Query slot +8,
`0x30956f0`, first reads a cached signed-short height rectangle; outside that
rectangle it delegates to the generator's secondary interface at +0x38.
The modern secondary vtable `0x52411f8` selects `0x3355270`, a climate/noise
height calculation, not a constant or the current spline-only estimate.
Village eligibility falls back to Y=1 only when the optional query is absent.
Its final density scan is now implemented below. Deriving and validating its
terrain pair, cache and blending inputs remains required before claiming
automatic native village acceptance.

### Native fallback height scan (2026-11-06)

`getBedrockVillageHeightFromTerrainModel` implements the scalar scan in
`0x3355270` and slide helper `0x33556d0`, from an explicit **final native
terrain offset/factor pair**. It does not derive these inputs from a world seed
or claim actual terrain heights. The source pipeline is climate sampling
`0x33ada20`, terrain shaping/cache/blending `0x33547b0`, then this scan.
Constructor `0x3213130` stores offset bias float32(-0.50375) (bits bf00f5c3)
at +0x1f8 and factor scale 128 at +0x1fc. Offset evaluator `0x32183d0` adds
that bias; factor evaluator `0x32184d0` multiplies by the scale. Passing an
unscaled Java/reference factor into the scan is wrong. The already existing
Java `samplePreliminarySurfaceLevel` has different slides, bounds and precision
and must not be substituted for this native routine.

The scan visits exactly forty indices i=39..0, regardless of build range.
For signed-short minimum m and maximum M, let b=floor(m/8), t=floor(M/8).
Each index tests y=8*(b+i), rounding every arithmetic operation to float32:

1. d=((1-y/128)+offset)*factor; then d=(d>0 ? 4*d : d)-90.
2. a=(t-b-i-8)/2. If a<0, d=-10; if 0<=a<=1,
   d=(d+10)*a-10; otherwise leave d unchanged.
3. a=i*float32(1/3). If 0<=a<=1, d=(d-15)*a+15.
4. Return the first y with **d>50**, wrapping y to a signed short.

If no index passes, native still returns an initialized optional containing
32767, not an absent optional and not the lowest scanned height. The village
volume predicate now accepts all signed-short center heights and applies the
native short wrapping before clipping centerY+/-2. In particular, center 32767
normally gives an empty Y interval, which the native area loop accepts.
This is distinct from the Y=1 fallback used for an absent height optional.

The C implementation prevents floating-point contraction across operations;
non-finite inputs/intermediate arithmetic and invalid ranges return an atomic
error. 120 independent NumPy vectors cover native-scaled pairs, no-hit sentinels,
strict-threshold neighbors, upper/lower slides, unaligned and extreme build
bounds and short wrapping. For bounds [-64,320], offset -0.50375 and final
factor float32(6.3)*128 produce 56; these are explicit-input regression values,
not a new game observation. CTest target `bedrock_village_height`; regenerate
with `python -B tests/bedrock_village_height_export.py`.

Next dependency: independently audit the native offset/factor spline graphs
and the float climate-coordinate path before connecting a world-seeded height
query to cold stronghold initialization. Cached per-pass height values and
old/new-chunk blending also remain separate inputs.

### World-seeded cold-search estimate

`estimateBedrockVillageHeight` now derives a terrain pair from the seeded
backend's shifted climate samples, offset spline and shared factor-spline
builder, applies the native -0.50375/128 units, and executes the native scan.
The query is at the chunk origin in quart coordinates, matching the village
height request, with default bounds [-64,320]. It is explicitly an estimate:
native noise seed initialization, spline evaluation and cache/blending parity
remain open. Float32 sampling was added in the following continuation.

`initializeBedrockStrongholdEligibilityEstimate` connects that estimate to
the native village-volume footprint and cold scan schedule. It requires a
seeded Overworld generator, but no caller acceptance decisions, terrain pair,
intermediate seed or RNG skip. This is a separate approximate API; the explicit
acceptance model and reference candidate finder retain their contracts.

The factor graph builder is now shared through `createTerrainFactorSpline`
in `terrainnoise.h/.c`. It is immutable terrain math, not Java noise/seeding or
Java height scanning. Bedrock owns its own initialized 25-node/43-constant
graph in `BedrockGenerator`; its final-address/no-copy requirement still applies.
The native outer factor construction at `0x3213dd1..0x3213fdb` matches knots
[-0.19,-0.15,-0.1,0.03,0.06], initial value 3.95, and child parameters
(6.25,true), (5.47,true), (5.08,true), (4.69,false). The child builder is
`0x3214b30`; its nested factor graph is now independently transcribed and
checked as described below. The offset graph still needs that audit.

Backend regression cases cover 24 heights across four seeds and four full
cold-search estimates, including seed 1 versus 4294967297. Both placement
schedules start from the same low32 seed, while biome/height estimates retain
all world-seed bits. For seed 1 the estimated sequence is chunks (-158,85),
(-228,-158), (46,-501), with 113 attempts and final word 3458533170 after
initialization. The first chunk agrees with the already observed linked
stronghold; no new game observations were collected. These snapshots guard
integration, not native world parity. The next accuracy work is native float
climate sampling and nested spline parity, followed by per-pass height cache
and blending behavior.

### Native float noise math

`bedrock_noise.h/.c` now implements the float32 Perlin, octave and
double-Perlin math. `estimateBedrockVillageHeight` uses it for the two domain
warps and continentalness/erosion/weirdness samples. Each warp multiplies by
four and adds the quart coordinate at separate float operation boundaries.
The general biome and Nether APIs retain their existing reference samplers;
the change here is the experimental village-height path.

Native `0x3052d80` adds three float offsets, floors coordinates and forwards
fractions to `0x3052e80`. Its gradients are the sixteen integer triples at
`0x427b620`; dot products add Y*gy, X*gx, then Z*gz. Fade evaluates
`(((6*x-15)*x+10)*x)*(x*x)`, with a float rounding after each operation.
Interpolation order is **X,Y,Z**. Register xmm6 holds fade(Y) and the final
fade uses the saved Z fraction; these must not be confused when reading the
reused registers. This matches the shared sampler's axis order, while its
double arithmetic and alternative gradient evaluation differ.

Octave loop `0x3053db0` rounds coordinate-frequency products, each weighted
sample and each accumulation to float. The double composition uses
float32(337/331)=1.0181268453598022 for the second stream, adds the streams,
then applies the final amplitude. Explicit stores in the C model prevent
floating-point contraction/reassociation. Empty and disabled octaves consume
no work; out-of-range floors and non-finite arithmetic return atomic errors.

The APIs accept existing noise state and therefore do not prove native seed
initialization or octave configuration. 56 independent NumPy fixtures compare
raw float bits for synthetic permutations/offsets and octave coefficients,
including negative cells, near-boundaries, large coordinates, zero/disabled
octaves and invalid inputs. Existing 24 height estimates and four complete
cold-search regression sequences still pass without changing expected values.
These are math and backend regressions, not new game observations. Reproduce
with `python -B tests/bedrock_noise_export.py`; CTest is `bedrock_float_noise`.

### Native float spline evaluation

`sampleBedrockSplineFloatModel` implements `0x3262aa0` on the existing graph
representation, with no changes to the shared Java evaluator. The native
binary search uses upper_bound: at an exact knot, choose the segment to its
right, or extrapolate from the last knot. The shared evaluator's left-segment
choice is mathematically equivalent for exact real arithmetic, but can differ
after float rounding or cancellation.

For neighboring values a,b, knot spacing w, derivatives l,r and local fraction
t, native evaluation rounds every operation to float32 in this order:

```
delta = b-a
p = w*l-delta
q = delta-w*r
base = delta*t+a
correction = (q-p)*t+p
weight = (1-t)*t
result = correction*weight+base
```

Extrapolation is `(x-knot)*derivative+childValue`, including at equality to
the last knot. Fixed leaves return their stored float directly. The model
validates finite inputs, active node metadata and strictly increasing knots;
depth/node limits reject cycles or excessive traversal. Output is atomic on
errors. It does not claim that the native nested graphs have all been rebuilt.

The world-seeded village-height estimate now evaluates its offset and factor
with this native float routine. Its 24 height/four cold-search snapshots
continue to pass unchanged. 144 independent NumPy raw-bit vectors exercise
synthetic graphs across all four axes, nested children, exact/adjacent knots,
extrapolation and large-value cancellation. Invalid graphs, cycles, non-finite
coordinates and missing inputs are rejected without changing output. These
are evaluator tests, not native graph or world observations. Regenerate with
`python -B tests/bedrock_spline_export.py`; CTest is `bedrock_float_spline`.
Remaining accuracy work includes native graph construction, seed initialization
and per-pass cache/blending behavior.

### Native factor graph audit

The factor child builder `0x3214b30..0x32160fe` matches the shared factor
graph, including both erosion branches. Coordinate descriptor initializers
`0xa8e370`, `0xa8e410`, `0xa8e4c0`, `0xa8e560` bind getters
`0x2f466d0`, `0x32130d0`, `0x32130e0`, `0xfaf380` respectively:
continentalness, erosion, folded ridges and raw weirdness (float offsets
0, 4, 8, 12). These descriptors live in BSS; their getters were resolved
from initializer instructions, not from uninitialized file bytes.

| Child component | Native evidence | Knots and values |
| --- | --- | --- |
| Base raw weirdness | `0x3214b92..0x3214c5b` | [-.2,.2], [6.3,v] |
| Narrow raw weirdness curves | `0x3214dea..0x3214efe`, `0x3215193..0x32152ad` | [-.05,.05], [6.3,2.67] and reversed values |
| Common erosion prefix | `0x3214da8..0x3215424` | [-.6,-.5,-.35,-.25,-.1,.03], [base,narrowA,base,base,narrowB,base] |
| True branch | `0x32154da..0x3215a7b` | Raw weirdness [0,.1] maps [v,.625]; ridge [-.9,-.69] maps [v,that curve]; erosion appends [.35,.45,.55,.62] with [v,ridge,ridge,v] |
| False branch | `0x3215b0f..0x3215f65` | Ridge [.45,.7] maps [base,1.56], ridge [-.7,-.15] maps [base,1.37]; erosion appends [.05,.4,.45,.55,.58] with [high,high,low,low,v] |

All these knot derivatives are zero. `tests/bedrock_factor_export.py`
independently transcribes this graph and generates 1,485 NumPy raw-bit cases
over continentalness, erosion and weirdness, deriving folded ridges separately.
The existing `bedrock_float_spline` test compares the owned factor graph with
these fixtures. This verifies graph construction separately from noise and
height scanning; it adds no game observations or seed-initialization evidence.
The offset graph, noise initialization and cache/blending parity remain open.

### Offset constructor mismatch found, 2026-11-07

The outer offset graph in `0x3213280..0x3213d42` matches the existing ten
continentalness knots and four land-branch parameter sets. However, the
native ridge constructor `0x3214570` is not bit-equivalent to the reference
`createSpline_38219` and `getOffsetValue` in `biomenoise.c`:

- Native leaf `0x3214510` computes `w * A + B` with separate float operations,
  where A is float bits `0x3eebf1d8` (0.460829496383667) and B is
  bits `0x3f0a0714` (0.539170503616333). The reference computes
  `(w + 1.17f) * 0.46082947f`. The
  authoritative loads are `0x4408ebc` and `0x4408f14`.
- Native knot calculation at `0x321464c..0x321465f` computes
  `((2.17f / a) * b) - 1.17f`, where `b=(1-f)*.5f` and `a=1-b`,
  rounding after every operation. The reference uses
  `b / (0.46082947f * a) - 1.17f`. For f=.1 these give raw knot bits
  `0x3f1aff12` and `0x3f1aff14`, respectively.
- Native endpoint values are simplified separately: at `0x3214610` the
  negative endpoint uses coefficient 0.07834099233150482; at `0x3214636`
  the positive endpoint is `max(a-b,0)`.
- Native land builder `0x3216220` computes the first two ridge parameters as
  `f*.8999999761581421f+.6000000238418579f` and
  `f*.3999999761581421f+.6000000238418579f`, with separate float operations.

These findings required a Bedrock-specific offset constructor rather than
changing the shared Java builder. This is now implemented and integrated as
described below.
Read-only disassemblies are saved in TEMP as `cubiomes-native-offset-land.asm`
and `cubiomes-native-offset-ridge.asm`; the pinned PE/probe can reproduce them.

### Default Bedrock offset graph implemented, 2026-11-07

`createBedrockTerrainOffsetSplineModel` in `bedrock_noise.c` builds the default
native graph, clearing a caller-owned `SplineStack`. Its 41 nodes and 151 fixed
leaves fit the existing storage exactly; storage must stay at its final address.
`BedrockGenerator` now owns this graph separately from the reference biome
offset and factor graph. `estimateBedrockVillageHeight` evaluates the native
offset graph; general biome sampling retains its existing contract.

The flat constructor `0x32174a0` matches the five ridge knots [-1,-.4,0,.4,1]
and derivatives [l,min(m,l),m,(i-h)+(i-h),.7*(j-i)], with
l=max(.5*(g-f),minimum) and m=5*(h-g). The land builder `0x3216220`
uses the same erosion/child graph as the reference, with the distinct native
float arithmetic recorded above. Its additional erosion knots are gated at
`0x3216fcd`; the default outer constructor supplies matching ridge/erosion flags
for each of the four branches. The ridge and flat descriptors resolve to
folded ridges (`0x54021d0`), and the land descriptor to erosion (`0x5402110`).

`tests/bedrock_offset_export.py` independently transcribes these constructors
and generates 2,688 NumPy raw-bit output cases, covering every outer/erosion
knot, extrapolation and the reference/native knee difference. The existing
`bedrock_float_spline` suite checks these alongside the 1,485 factor and 144
synthetic evaluation cases. The 24 world-height and four cold-search regression
snapshots remain unchanged. These are constructor/integration checks, not new
game observations or validation of native climate seed initialization.
Remaining height accuracy work is native noise initialization, cache lookup
and old/new chunk blending; amplified/experimental terrain is not supported.

Five independent NumPy seed/direction vectors cover origin, signed/extreme
coordinates and low32 equivalence. The seed-1 selected chunk (-158,85) yields
all 122 previously checked pieces, native offset -49, doorway choice and final
MT checkpoint, without supplying seed 1870958366 or skipping a caller-chosen word.
Errors, including failed capacity/build validation, preserve every output.

## Construction contract

`buildBedrockStrongholdLayoutModel` accepts an explicit MT state immediately
before the root's direction draw, and the root world-block X/Z anchor, normally
start chunk times 16 plus two. Initial root bounds are 5x11x5 at Y=64. The
direction draw is raw modulo four, normalized as `(draw+2)%4`, matching this
library's 0=north, 1=east, 2=south, 3=west convention.

The result contains pieces in insertion order, their inclusive bounds after
aggregate height adjustment, type, direction, depth, room/branch variants and
the raw modulo-five entrance choice. The entrance field is -1 for root,
portal room and filler corridor because those constructors do not draw it.
Corridor variant bits encode left/right branches; five-way bits encode its
four optional side branches; room-crossing variant is its raw modulo-five
choice; library variant is one for a tall library and zero otherwise.

Child selection uses a temporary copy of the current construction MT. Its
draws are discarded from the outer stream, but accepted pieces, quotas,
previous type and pending-list mutations persist. Pending pieces are selected
by raw modulo pending count. Removing the selected entry preserves the order
of the remaining entries. The outer stream advances once for root direction,
once for each selected pending piece, and conditionally once for height.
`layout.draws` counts that outer advancement, excluding draws on discarded
copies. It does not include the caller's preceding start-check word.

The native height rule computes `top = height + buildMinY + 5`, and adds
`raw % (seaLevel - 5 - top)` when that interval is positive. This differs from
the pinned reference's `+1` and `seaLevel-10`. An interval of one still draws;
zero/negative intervals draw nothing. The returned common vertical offset
translates every piece and the aggregate bounds. Default settings are -64/63.

Capacity 1..4096 is a strict piece budget. A would-be accepted piece beyond
capacity returns `BEDROCK_INSUFFICIENT_CAPACITY`, leaving all caller outputs
and input RNG unchanged. No silently truncated successful layout is returned.
The builder allocates temporary storage and returns `OUT_OF_MEMORY` if it
cannot allocate. An attempt without a portal room is a valid result with
`portalIndex=-1`; the caller must not assume this is a final generated start.

## Native audits

The read-only native inspection tool pins the installed 1.18.30.4 client by
SHA256. No native game code is executed by these inspections.

| Path | Observed behavior |
| --- | --- |
| `0x33df460` / `0x33e1c00` / `0x33e1290` | Root anchor is chunk*16+2; Y=64, top=74; one direction draw |
| `0x33df820` | Root children first, then random pending index and stable vector erase |
| `0x33e0210` | Parent depth >50 or displacement >112 rejects before selector; append accepted child to pieces and pending |
| `0x33dfe20` | Temporary RNG constructor, full state copy at `0x33dff09..0x33dff11`, five weighted attempts, previous-type exclusion, quota removal, filler fallback |
| `0x33bddd0` | Leaf MT-copy helper copies index, 624 state words and trailing state fields; it has no unwind entry, so inspect its bytes directly |
| `0x2e23770` | Total active weight is usable only while some limited type still has capacity |
| `0x33e8d80` / `0x33e8ca0` | Corridor 5x5x7 collision/high-enough gate, entrance modulo five, two separate modulo-two branch draws |
| `0x33e2ab0` / `0x33e29c0` | Five-way 10x9x11 gate, entrance, three booleans and modulo-three branch draw |
| `0xc3ede0` | Native boolean uses raw bit 27 |
| `0x33df2c6..0x33df33e` | Aggregate native stronghold height and common translation |

The root forces a five-way child without incrementing the weighted quota for
that type. The bounded selector and reference geometry preserve this behavior.
Source attribution and license notice are retained in the implementation;
the matching MIT permission notice is in the root LICENSE.

## Chest attempt positions

`getBedrockStrongholdChestPositionsModel` transforms the following native local
positions into world coordinates, in placement-call order:

| Piece | Local X,Y,Z | Native chest-helper call |
| --- | --- | --- |
| Chest corridor | (3,2,3) | `0x33e230c` |
| Room crossing, variant 2 | (3,4,8) | `0x33e871f` |
| Library, first chest | (3,3,5) | `0x33e5596` |
| Tall library, second chest | (12,8,1) | `0x33e56c2` |

These are explicit native stack arguments to `0x2e1c610`. For crossing Y,
all control-flow paths joining at `0x33e8668` set ESI to four; the apparent
variable argument is still a constant. Library EBP is three at the first
call, while R13D remains one at the second. The pinned reference shortcut's
Y offsets (1,1,1,5) must not be reused as native chest geometry.

The helper validates dimensions, direction, relevant variants and integer
arithmetic before changing output. It returns zero for other valid piece
types and leaves the position buffer unchanged for an empty result. Positions
are chest attempts, not successful chests: bounds, block/entity state,
placement failure and saved seeds are not predicted.

## Randomized stone-shell population phase

`rollBedrockStrongholdStoneShellModel` implements selector `0x33df8d0` and
the dense box's Y/X/Z traversal. Boundary cells each draw one float; interiors
draw nothing. It returns interior/normal/cracked/mossy/infested IDs with Z
fastest. The native comparisons are float32 `<0.2`, `<0.5` and `<0.55`.
Later block-write bounds do not suppress the selector call or draw. Dimensions
are explicit local extents, each 1..64, with capacity for the entire volume.
Capacity/argument failures preserve RNG, buffer and draw-count output.

This models an explicit stone-box phase, not the complete piece. In particular,
the portal room's initial 11x8x16 shell consumes 652 words, not the retained
audit's full 760-word reference count plus 12 eye draws. The small library's shell consumes 636 words;
its later native web loop `0x33e4300..0x33e436b` spans X=2..11, Y=1..4,
Z=1..13, consuming another 520 floats. These later phases are now included in
the piece RNG API below.

The portal's additional 108 stone draws are now independently traced as ten
native boxes, each with every selector call marked as a boundary cell. They
follow the initial shell and doorway, in the following call order. X is the
outer loop and Z the inner loop when both vary; Y is fixed within each box.

| Native selector call | Inclusive local box, min..max | Draws |
| --- | --- | --- |
| `0x33e5a51` | (1,6,1)..(1,6,14) | 14 |
| `0x33e5ac2` | (9,6,1)..(9,6,14) | 14 |
| `0x33e5b45` | (2,6,1)..(8,6,2) | 14 |
| `0x33e5bc4` | (2,6,14)..(8,6,14) | 7 |
| `0x33e5c51` | (1,1,1)..(2,1,4) | 8 |
| `0x33e5ce1` | (8,1,1)..(9,1,4) | 8 |
| `0x33e5e01` | (3,1,8)..(7,1,12) | 25 |
| `0x33e61e3` | (4,1,5)..(6,1,7) | 9 |
| `0x33e6275` | (4,2,6)..(6,2,7) | 6 |
| `0x33e62f4` | (4,3,7)..(6,3,7) | 3 |

The last call uses `[rbx+8]`; filtering only `[rax+8]` misses those three words.
The eye loop at `0x33e6500..0x33e6520` consumes twelve floats and compares them
strictly greater than 0.9f, before per-block writes. Thus these phases account
for 652+108+12=772 words. The post-eye spawner path does not forward the shared
RNG: at `0x33e6eeb..0x33e6f08` it gets the spawner, constructs entity type
0x40b27 and invokes `0x2a0dfc0`. That setter resets its cached state and copies
the entity identifier, without consuming the passed population stream. This
establishes external RNG cost, not spawner/block placement simulation.

Six NumPy fixtures compare whole dense-shell hashes, exact draw counts and next
words, including a twist boundary and observed shell sizes. Eight
synthetic raw-word fixtures isolate rounding immediately around each threshold,
including equality reached by float rounding and the raw-maximum result 1.0f.
The C overlap export now includes C-generated shell variants as well as layout
geometry. The Python replay independently checks every generated boundary
variant against NumPy, then checks all 643 saved stones after the native
door-frame overwrite. The C export now derives entries by executing piece
stages; retained audit entries are checked as expected values, not supplied
skips. This is not a general world-to-block placement prediction.

## Complete per-piece population RNG stages

`rollBedrockStrongholdPieceRngModel` accepts one constructed piece, an already
positioned shared population RNG and a chest-success mask. It executes every
external RNG phase for all thirteen piece types, assuming the initialized
vanilla block registry and that traversal has selected this piece for the
population pass. It validates dimensions, variants and doorway metadata.
Errors preserve RNG and result. Unused array cells and fields are zeroed.

The output retains the initial dense shell, extra stone-box choices, library
web rolls, corridor torch rolls, portal eye rolls and successful chest seeds.
These are rolls before block bounds/overwrites and do not promise a placed
block. Eye bits are the twelve draw-order values before directional frame
mapping. `chestCreatedMask` must encode the actual placement-time helper
outcomes, including bounds, prior piece state, existing block/entity and
successful creation; each set bit consumes one nextInt31 at its native point.
Positions/attempt order come from the chest geometry helper.

| Piece | Initial shell draws | Later draws | Total before successful chest seeds |
| --- | --- | --- | --- |
| Root / spiral staircase | 194 | 0 | 194 |
| Corridor | 130 | 4 torch floats, strictly <0.1f | 134 |
| Prison hall | 306 | 12 column stone choices | 318 |
| Left / right turn | 98 | 0 | 98 |
| Room crossing | 442 | 0 | 442 |
| Straight stairs | 278 | 0 | 278 |
| Five-way crossing | 486 | 109 extra stone choices | 595 |
| Chest corridor | 130 | 0 | 130 |
| Small / tall library | 636 / 906 | 520 web floats, <=0.07f | 1156 / 1426 |
| Portal room | 652 | 108 stone choices, 12 eye floats >0.9f | 772 |
| Filler corridor | 0 | 0 | 0 |

The corridor's four calls at `0x33e909c`, `0x33e90e6`, `0x33e911f` and
`0x33e9158` draw before write bounds. Constant `0x4408bf0` is float 0.1.
The library's `0x33e432c` loop draws 520 times independent of whether the web
is written; `0x4408b80` is float 0.07 and the native rejection is strictly
greater, so equality succeeds. Doorway helper `0x33e0360` and constant-block
decoration do not consume this stream. Library chest calls follow the web loop,
and no intervening external draws separate the first and second chest helpers.

Prison method `0x33e7160` selects its 9x5x11 shell, then four columns at
X=4, Y=1..3 and Z=1,3,7,9. The selector calls are `0x33e72f5`, `0x33e7366`,
`0x33e73d5` and `0x33e7445`, respectively. Every column call is a boundary
selection, yielding 306+4*3=318 words. Later bars/doors are constant writes.

Five-way method `0x33e2c30` selects a 10x9x11 shell, then these six boxes:

| Native selector call | Inclusive local box | Draws |
| --- | --- | --- |
| `0x33e2f26` | (1,2,1)..(8,2,6) | 48 |
| `0x33e2f96` | (4,1,5)..(4,4,9) | 20 |
| `0x33e3006` | (8,1,5)..(8,4,9) | 20 |
| `0x33e3076` | (1,4,7)..(3,4,9) | 9 |
| `0x33e30e6` | (1,3,5)..(3,3,6) | 6 |
| `0x33e3276` | (5,1,7)..(7,1,8) | 6 |

Y/X/Z order matches each native loop's varying axes. All boxes have one unit
extent and every selector call is marked as a boundary, hence 109 more words.
Branch flags only control earlier constant-block opening writes. The intervening
`0x2e37e30` calls select block-state properties from literal values, not RNG.
Straight stairs `0x33e9500` and room crossing `0x33e77f0` consume only their
shell draws plus the crossing variant-2 successful chest helper when applicable.
Crossing variants 3 and 4 still have the shell, with no extra decoration RNG.

Twenty-eight independent NumPy fixtures cover all types, both library heights,
both chest-success bits, no-success paths, all room-crossing variants and twist
boundaries, each in all four orientations. They compare dense-shell/detail
hashes, all roll masks, seeds, complete MT exit state and the next word.
Synthetic MT fixtures additionally isolate float rounding at the torch/web/eye
cutoffs after actual shell traversal, including their strict/inclusive equality
behavior. These are native-derived stage checks, not new client observations.

The supply-shipwreck C regression now constructs the selected 122-piece
stronghold, filters its ten intersecting pieces in native insertion order,
and executes these phases from population seed 1846776050. The only in-bounds
chest succeeds according to its independent saved entity; its seed is exactly
554390494. The cumulative 2949 words are an assertion, not a supplied skip.
The mineshaft's 112-word stage then reaches the shipwreck, whose saved supply
seed is still 1152557260. Thus the two earlier checkpoints no longer stand in
for missing stronghold population implementation in this sample.

Conditions still matter: initialized eligibility, the selected starts, initial
stream entry before the first piece, successful chest creation, mineshaft
placement-time environment and shipwreck marker/chest state are not universally
predicted. The replay is evidence for this sample and these explicit stages,
not universal world-to-chest parity.

## Validation and reproduction

Ten reference-guided fixtures compare all **1,810 pieces**, covering every
piece type, all entrance values, negative/extreme anchors and a twist-boundary
input. Hashes include type, direction, depth, all six bounds and variant, in
insertion order. Tests also check exact final RNG state, next word, aggregate
bounds, quotas, exact-capacity success, one-short/early capacity failures and
atomic invalid arguments. Height equality and modulo-one cases are separate.
These are reference comparisons, not ten additional game observations.

The saved overlap now uses the selected-start API with world seed 1, chunk
(-158,85) and initialized eligibility, yielding 122 pieces with offset -49. Piece 81
selects raw entrance two (native wooden door), compatible with the independently
saved door at (-2516,0/1,1425). Piece 89's native chest attempt gives exactly
the independently saved chest at (-2513,-5,1436). The saved stone replay now
also accepts geometry exported by the local C builder. With that output it
checks all 643 stones with zero unresolved mismatches, and verifies the native
wooden-door choice instead of merely supplying it as an inferred input.
Population entry counts now come from the C stage sequence and are compared
with the retained audit. This replay does not independently establish parity
for all layouts.

With `$researchPath` set to external commit
`294c72ab0392dd818a91d293dbd5774d4874d64b`:

```powershell
gcc -O2 -fwrapv -I $researchPath tests/bedrock_stronghold_layout_reference_probe.c "$researchPath/noise.c" "$researchPath/biomes.c" "$researchPath/layers.c" "$researchPath/biomenoise.c" "$researchPath/cave.c" "$researchPath/generator.c" "$researchPath/util.c" "$researchPath/quadbase.c" "$researchPath/mt.c" -lm -o "$env:TEMP/cubiomes-stronghold-layout-reference-probe.exe"
& "$env:TEMP/cubiomes-stronghold-layout-reference-probe.exe" --stronghold-construction-fixtures | Set-Content -Encoding ascii tests/bedrock_stronghold_layout_fixtures.h
cmake --build build -j 8
ctest --test-dir build --output-on-failure
python -B tests/bedrock_stronghold_overlap_probe.py
& ./build/bedrock_stronghold_layout_tests.exe --overlap-layout | Set-Content -Encoding ascii "$env:TEMP/cubiomes-local-stronghold-overlap.json"
python -B tests/bedrock_stronghold_overlap_probe.py --model-layout "$env:TEMP/cubiomes-local-stronghold-overlap.json"
python -B tests/bedrock_stronghold_population_export.py | Set-Content -Encoding ascii tests/bedrock_stronghold_population_fixtures.h
```

Next: derive native village acceptance for cold eligibility, independently audit remaining
construction/child geometry, and derive general placement-time state instead
of supplying successful chest and mineshaft environment conditions. Stronghold
piece RNG consumption in the saved overlap no longer needs an exit checkpoint.
