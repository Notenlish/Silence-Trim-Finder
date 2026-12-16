# Bedrock 1.18.30 mineshaft stages

Continuation checkpoint, 2026-11-04. `bedrock_mineshaft.h` exposes experimental
explicit-input construction and population stages. The normal layout builder
returns a complete bounded piece list from a supplied construction RNG state.
`getBedrockMineshaftStartModel` now derives construction state and RNG start
eligibility from the world seed. Normal versus mesa classification is still
an explicit caller responsibility; the builder only handles normal layouts.

## World-seed start eligibility and construction state

Native mineshaft vtable `0x5226858`, slot +0x28, points to `0x337f110`.
That method initializes MT with the passed 32-bit seed, draws two 31-bit
coefficients, then reseeds with `(chunkX*a) XOR (chunkZ*b) XOR seed`, with
32-bit wrapping products. The shared structure caller uses the low 32 bits
of the world seed. This is the carver-style seed, distinct from the additive
coordinate mixing in the population stream.

The concrete RNG vtable `0x5000410` maps +0x10 to `0xc3ee50` (raw >> 1),
+0x28 to `0xc3ee00` (float), and +0x08 to `0xc3ee80` (unsigned raw modulo).
After reseeding, `0x337f16c..0x337f18d` always draws discard, float and
modulo 80, in that order. Only then does it compare the float against
`0.004000000189989805` at `0x440896c`, and the modulo against
`max(abs(chunkX),abs(chunkZ))`. Both comparisons are strict. Unlike the
reference's short-circuit implementation, a failed probability check still
consumes the distance word. The returned RNG is three words into the stream
on both success and failure. It is an output and needs no prior initialization.

The native eligibility method has no biome query. It does not prove normal
versus mesa classification, terrain acceptance or placement success. For the
saved overlap, world seed 1 and start (-156,92) produce seed 2789127941 and
an eligible result. Passing the resulting state directly to the normal builder
reproduces all 113 reference-guided pieces, the -61 aggregate translation,
and the saved corridor floor at -8. The shipwreck integration now uses this
world-seed setup instead of an explicit seed plus three skipped words.

Eight independent NumPy vectors cover positive/negative coordinates, origin,
low32 equivalence, uint32 wrap, probability failure, and probability success
with distance failure. Tests check the entire returned MT state and its next
word, then connect the eligible result to the existing layout fixture.
Invalid arguments preserve outputs. These are native-derived stage tests
and reference comparisons, not new game observations.

The follow-up audit below derives both previously unexplained vertical shifts
and gives a conditional 112-word population replay. It supersedes the earlier
height-discrepancy status further down this document.

## Height discrepancy resolved for the saved sample

The pinned external reference's `moveBelowSeaLevel` uses `height + B + 1` and
`seaLevel - 10`. Native normal mineshafts instead use `height + B + 5`;
native strongholds also change the upper limit to `seaLevel - 5`, at
`0x33df2c6..0x33df33e`. Reusing the reference's final construction word with
these native rules gives:

| Structure | Aggregate height | Final raw word | Reference top | Native top | Derived correction |
| --- | --- | --- | --- | --- | --- |
| Stronghold, start (-158,85) | 35 | 726197789 | 37 | 25 | -12 |
| Mineshaft, start (-156,92) | 19 | 4018020027 | 41 | -1 | -42 |

These are mathematical consequences of the different rules, not fitted shifts.
`tests/bedrock_stronghold_layout_reference_probe.c --height-audit` recovers the
last tempered word from the reference MT state without advancing it. The saved
audit fields in both overlap fixtures let the Python probes independently
recompute the corrections without external files. Construction states and
piece lists remain reference-guided; this does not establish a full native
layout implementation for other seeds.

## Normal layout construction model

`buildBedrockMineshaftLayoutModel` now constructs the normal room, corridor,
crossing and stair piece graph without an external checkout at runtime. It
accepts an explicit RNG positioned at initial room creation and a world-block
X/Z anchor, normally start chunk times 16 plus two. Initial room Y is 50.
It returns depth-first insertion order, inclusive piece/aggregate bounds,
corridor length, rail/spider flags, height offset and total draw count.

Child rules are adapted from the pinned MIT-licensed reference, with native
selector, constructor, limit and traversal audits and the corrected native
height stage. Attribution is in `bedrock_mineshaft_layout.c`; the root LICENSE
contains the matching permission notice. This newly adapted runtime module
supersedes historical statements that no reference layout implementation had
been adapted. It does not imply independently verified native parity everywhere.

| Native path | Audited rule |
| --- | --- |
| `0x337faa0` | One modulo-100 selector; crossing >=80, stair >=70, corridor otherwise |
| `0x337fdb0` | Reject parent depth >8 or X/Z displacement >80 before selecting; append successful piece, then recursively construct its children |
| `0x3380210` | Room draws Z, Y, X dimensions modulo 6, with inclusive min Y=50 |
| `0x3380320` | Room child traversal and normal-room probability float |
| `0x3380ab0` | Corridor length starts at modulo 3 plus 2; shorten on inclusive 3D collision without redrawing length |
| `0x3380d20` | Rail modulo 3, conditional spider modulo 23; derive sections from bounds |
| `0x3380e20` | Corridor forward child before side branches; stop side branches at depth >=8 |
| `0x3382840` | Crossing children and conditional upper-level branches |
| `0xc3ede0` | Crossing boolean uses raw MT bit 27, not the low or sign bit |
| `0x337f57f` | Aggregate native normal height adjustment |

The caller's capacity (1..4096) is also the piece budget. Exhausting it reports
`BEDROCK_INSUFFICIENT_CAPACITY` and preserves all output/RNG instead of returning
a truncated layout. Construction uses temporary heap memory and explicit RNG;
there is no global reference MT state. Mesa layouts and block placement are
outside this API. Logical room rotation is zero by API convention; crossing
rotation denotes incoming direction, not the native base piece's transform.

Ten reference-guided fixtures compare **all 1,120 pieces**, in order, using a
stable hash of type, direction, depth, all six bounds and corridor sections.
They also compare the next RNG word after native height adjustment. Tests
cover a twist boundary, negative/extreme anchors, collision exclusion, bounds,
flags, and early/late capacity exhaustion with unchanged output/RNG.
The reference does not retain rail/spider flags, so those flags are excluded
from its piece hashes; native flag draw rules and the saved rail sample are
checked separately. These are reference comparisons, not ten new game worlds.

Continuation, 2026-11-04: corrected capacity handling so an exactly sized
buffer succeeds even when subsequent child attempts collide and are discarded.
The capacity check now follows collision rejection; discarded attempts still
consume their normal construction draws. Every fixture also runs with exactly
its recorded piece count and checks identical pieces and final RNG, then with
one fewer slot and checks atomic failure. This changes no construction rules
or world-to-layout support claims.

For the saved overlap, construction seed 2789127941 after three start-check
words and anchor (-2494,1474) yields 113 pieces. Piece 96 is the four-section
rail corridor at (-2526,-8,1434)..(-2507,-6,1436), direction 3, no spider flag;
piece 98 is the crossing at Y=-8. Both are selected by intersection with
population chunk (-158,89) in the shipwreck integration test. Native crossing
placement `0x3382c10` overwrites the incoming RNG argument at its first move,
`0x3382c19`, and does not consume that external stream.

This construction seed/start prefix is still **reference-guided input**.
There is no new world-seed-to-mineshaft or full world-to-shipwreck API claim.
The integration derives corridor geometry/flags locally, but retains the
stronghold exit checkpoint and saved environment inputs for population.

Rebuild the external wrapper as described in `bedrock-research-followup.md`,
then regenerate the durable fixture header with:

```powershell
& "$env:TEMP/cubiomes-stronghold-layout-reference-probe.exe" --construction-fixtures | Set-Content -Encoding ascii tests/bedrock_mineshaft_layout_fixtures.h
```

The external checkout was clean at pinned commit
`294c72ab0392dd818a91d293dbd5774d4874d64b` when these fixtures were generated.

## Conditional accounting of the 112 words

`python -B tests/bedrock_mineshaft_overlap_probe.py` replays the four-section
rail corridor from population word 2949 to shipwreck entry 3061:

| Phase | Words |
| --- | --- |
| Ceiling removal | 60 |
| Two accepted full-beam supports and four torch floats | 6 |
| Thirty-two eligible web attempts | 32 |
| Fourteen eligible rail rolls | 14 |
| Total | 112 |

The resulting fourteen rail/air decisions match every saved cell along
X=-2526..-2513, Y=-8, Z=1435: seven rails and seven air cells. This supplies
independent block-pattern evidence for the stream position, beyond matching
the following supply chest seed. The two observed webs also match. A third
successful web roll targets existing support planks at (-2524,-6,1436): the
native mineshaft replacement predicate rejects those planks, explaining why
the saved block stays wood. The replay checks this exception explicitly.

The corridor vtable starts at `0x5244490`; its block writer slot +0x48 points
to `0x2e22960`, which calls replacement predicate slot +0x50 at `0x2e22a2a`.
That override is `0x337fef0`; the comparison with piece material +0x40 and
rejection at `0x337ff65..0x337ff74` protects the existing top planks. The web
helper `0x2e23310` also checks for at least two non-air neighboring blocks
after a successful float, before attempting the write. Neither rejection
undoes or adds an RNG draw.

**Follow-up:** all four roof results now come from saved blocks. In neighboring
chunk (-157,89), the first roof row at X=-2509, Y=-5 has air at Z=1434, then
mossy and infested stronghold bricks at Z=1435,1436. One air cell rejects the
entire support. Its saved subchunk sequence is 101919, preceding the population
chunk's relevant subchunk sequence 103643. Record hashes remain in the fixture.

The six out-of-bounds rail-floor reads are also resolved statically: helper
`0x2e22d10` checks the caller's bounds at `0x2e22d7b..0x2e22d96` and returns
air at `0x2e22da8`. It never queries neighboring terrain for these reads.
This differs from roof checks, which directly call the block source.

The saved tag-0x2b records for both chunks contain 256 height values of 127.
Native loader dispatch `0x2b13ff0` subtracts 0x2b from the key tag; jump-table
entry zero (`0x2b14590`, targets at `0x2b1453c`) reaches `0x2b14095`, which
loads the first 512 bytes directly into chunk +0xab0. This establishes the
connection to the memory height map used by the web helper, rather than merely
assuming a saved surface estimate is equivalent. Both full-record and
height-prefix hashes are retained. The Python replay reconstructs and checks
the height prefixes before using them.

**Remaining assumptions:** both chunks are available during these checks and
their saved height maps equal their placement-time maps. Given those inputs,
every web query probes world Y=-5, relative Y=59, below 127, and passes.
Native layout construction/order also still needs independent derivation.
This is a sample-specific explanation of the gap using saved environment,
not yet a universal world-to-chest predictor.

## Rail corridor RNG API and height predicate

`rollBedrockMineshaftRailCorridorRngModel` implements the full external RNG
sequence of a rail corridor from `0x3381880`, conditional on a successful
initial liquid test and explicit placement-time environment masks. It draws
all ceiling floats (including outside the active write bounds), then visits
support/web phases per section, then eligible rails in increasing local Z.
It returns roll masks and each support result, without placing blocks.

Web chances are 0.1 for the first four attempts per section and 0.05 for the
last four. Failed height eligibility skips a web draw. Ceiling removal uses
`<= 0.8f`; web, torch and rail rolls use strict `<` comparisons. Rail eligibility
first rejects air/non-supporting floor blocks; after that, the height helper
chooses 0.9 on rejection and 0.7 otherwise. A rail height rejection changes its
probability, not its draw count. Native constants were checked at `0x440904c`,
`0x4408bf0`, `0x4408b34`, `0x44090bc`, and `0x4408ff0`, respectively.

`getBedrockMineshaftHeightRejectionModel` implements `0x2e231c0` from explicit
world probe Y, build limits, loaded-chunk status and a memory column-height
value. The probe includes localY+1. Y at/above the maximum rejects; Y below
the minimum passes even without a chunk; otherwise an unavailable chunk
rejects. Loaded columns reject when signed16(probeY-buildMinY) is at least
the signed 16-bit height. Native signed-word comparison behavior is preserved.

The block source constructed at population `0x324623e..0x32462ba` has vtable
`0x5175d40`; getBlock slot +0x10 reaches `0x2a146b0`. That getter checks build
limits and chunk availability and returns air when unavailable. Chunk lookup
uses `0x2a13990`, with an existing cached-chunk fast path; the population
source's flag +0x1c selects `0x2cc4420`, which requires chunk state at least 2.
Thus saved neighboring blocks alone do not prove placement-time availability.

The C regression now derives stronghold exit word 2949 by constructing the
selected stronghold and executing its intersecting piece RNG stages, then
advances through this corridor and the shipwreck selection/template/chest APIs,
reproducing saved supply seed 1152557260. Neither 2949 nor 3061 is a supplied
skip. Selected starts, initialized stronghold eligibility, successful chest
creation and placement-time environment remain conditional inputs. Both local
layouts now supply piece bounds/flags; broad native construction parity is
still unproven. See [stronghold population stages](bedrock-strongholds.md).

The source is read-only static inspection of the installed 1.18.30.4 client,
SHA256 `de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.
No executable bytes or external implementation are bundled. Addresses below
are RVAs for this executable only.

## Normal mineshaft height adjustment

`rollBedrockMineshaftHeightModel` implements `0x337f57f..0x337f608` in the
mineshaft start constructor (`0x337f280`). The constructor first builds pieces,
unions their bounds, and then enters this branch for non-mesa mineshafts.
Given inclusive aggregate bounds `[minY,maxY]`, explicit build minimum `B`
and sea level `L`, it computes:

```
height = maxY - minY + 1
top = height + B + 5
limit = L - 10
if top < limit:
    top += nextRawUInt() % (limit - top)
offsetY = top - maxY
```

The same offset moves every piece and the aggregate bounds. The draw at
`0x337f5b5` calls raw MT (`0xc3f280`), followed by unsigned division at
`0x337f5bc`. This is not a 31-bit draw or a floating-point distribution.
The upper random endpoint is excluded; a range of one still draws. Equality
with the limit and over-tall structures consume no draw. Native settings
come from signed 16-bit fields at generator offsets `+0xc8` and `+0xcc`;
the API accepts their values explicitly. Default settings are -64 and 63,
consistent with the reference's `moveBelowSeaLevel` call. Inputs that would
overflow the API's integer result are rejected atomically.

Use the **construction RNG after all children are built**, not the later shared
chunk population RNG. Mesa's branches at `0x337f508..0x337f57a` are excluded.
The audit above explains the observed corridor's reference floor 34 versus
saved floor -8 using reference-guided construction state. This API does not
establish its input aggregate bounds or construction state. Do not apply -42
universally.

## Corridor support RNG

`rollBedrockMineshaftSupportRngModel` implements RNG behavior in
`0x3381400..0x33816c7`. The caller supplies the result of the placement-time
roof test at `0x3381423`; this stage does not query blocks.

| Condition | Draws | Result |
| --- | --- | --- |
| Roof test fails | 0 | No support |
| Roof succeeds, raw modulo 4 equals zero | 1 | Two separate top planks |
| Roof succeeds, raw modulo 4 is nonzero | 3 | Full beam, two independent torch rolls |

The bounded draw is at `0x33814e7`. The two float helpers are called at
`0x3381629` and `0x338169e`, for local support Z minus/plus one, respectively.
`0x2e232a0` draws at `0x2e232be`, then tests **strictly less than** the supplied
threshold before calling the block writer. The constant at `0x4408b34` is
`0.05000000074505806` (float 0.05). A successful roll is not a guarantee of a
placed torch: write bounds still apply afterwards. Both floats consume words
even when the target write would be outside the population bounds.

The roof helper `0x33811c0` scans the transformed three-block row at local Y=3
and returns false on air. It does not take population bounds as an eligibility
argument. In particular, counting only supports visible inside the current
chunk is not a valid way to infer this RNG cost.

This stage takes the **shared population RNG positioned at this support**.
This support-only API does not execute surrounding phases; the rail-corridor
API above does. Spider interiors and spawner attempts remain unimplemented.

## Reproduction and validation

With `$gameExe` set to the pinned installed client:

```powershell
python -B tests/bedrock_native_probe.py --exe $gameExe --function 0x337f280 --objdump C:/msys64/mingw64/bin/objdump.exe
python -B tests/bedrock_native_probe.py --exe $gameExe --function 0x3381400 --objdump C:/msys64/mingw64/bin/objdump.exe
python -B tests/bedrock_native_probe.py --exe $gameExe --function 0x33811c0 --objdump C:/msys64/mingw64/bin/objdump.exe
python -B tests/bedrock_native_probe.py --exe $gameExe --function 0x2e232a0 --objdump C:/msys64/mingw64/bin/objdump.exe
cmake --build build -j 8
ctest --test-dir build --output-on-failure
```

`tests/bedrock_mineshaft.c` retains independent NumPy MT raw-word vectors,
including a twist between the bounded and float draws, torch success/failure,
both beam branches and missing roofs. Height checks cover raw modulo results,
negative offsets, equality, over-tall structures, range one, overflow and
invalid arguments. RNG/output preservation is checked on rejected calls.
These are native-derived model checks, not additional game observations.

The corridor regression checks independent ceiling/web/rail masks, exact
112-word state advancement, sparse environment masks, a twist boundary,
both rail probabilities, bounds on all masks and atomic errors. Shipwreck
integration reproduces the observed chest seed after executing this stage.
Height rejection checks cover absent chunks, exact bounds/height equality,
negative Y, signed-word behavior and invalid arguments.

The raw-word fixtures can be regenerated using NumPy (not needed at runtime):

```python
import numpy as np
for seed, skip in [(0, 0), (1, 0), (42, 623),
                   (1846776050, 3009), (1846776050, 3030)]:
    words = np.random.RandomState(seed).randint(
        0, 2**32, size=skip + 3, dtype=np.uint32)
    print(seed, skip, [int(v) for v in words[skip:]])
```
