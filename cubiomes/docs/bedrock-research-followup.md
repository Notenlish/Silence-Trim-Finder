# User-supplied research follow-up, 2026-11-02

Continuation, 2026-11-03: the native height-rule audit now derives the former
-12/-42 sample corrections. A conditional mineshaft replay accounts for the
112 words and matches all fourteen saved rail/air cells and two webs, including
native protection of one plank targeted by another successful web roll.
See [the current audit](bedrock-mineshafts.md) for reproduction, assumptions
and the remaining native layout/read-eligibility work. Historical unresolved
height statements below predate that audit.

A later continuation adapts the pinned MIT normal-mineshaft child rules into
`bedrock_mineshaft_layout.c`, with explicit RNG, native height correction and
atomic capacity handling. This supersedes the historical statement below that
none of the inspected layout implementation was adapted into the runtime.
Ten reference construction fixtures compare 1,120 pieces; the sampled overlap
now builds locally. World-to-construction state/start eligibility remain open.

All five repositories were inspected. External checkouts remain in TEMP;
none of their implementations were copied into the runtime backend. Commits
identify inspected sources, not future heads.

| Repository / inspected commit | Result and limit for this task |
| --- | --- |
| [anupamme/seeder](https://github.com/anupamme/seeder/tree/b9a4d33756c4f33c747844a0d43e91f7dd9f07bd) | README/UI explicitly limit Bedrock usefulness to the biome map; structure, stronghold and slime results are Java. No Bedrock population accounting found. |
| [FragrantResult186/cubiomes-bedrock](https://github.com/FragrantResult186/cubiomes-bedrock/tree/294c72ab0392dd818a91d293dbd5774d4874d64b) | `finders.c` has stronghold/mineshaft layouts and private stronghold RNG counts. Useful piece-order hypothesis, with discrepancies against the pinned client detailed below. |
| [Earthcomputer/bedrockified](https://github.com/Earthcomputer/bedrockified/tree/044483147b7137e2c88b1a91b2de9378f82b297c) | Historical MT, candidate locations, village-linked stronghold and mineshaft start research. README targets Java 1.13.1; inspected patches do not reproduce modern piece population or inventories. |
| [bedrock-dev/MCBEStructureFinder](https://github.com/bedrock-dev/MCBEStructureFinder/tree/37190f1c74898c71140a6b778b242588a364480a) | Candidate regions and two/four MT-word offsets in `be_finder.cpp`, checks/search in `structure.cpp`. Branch `1.18+` identifies itself as being refactored; does not account for placement draws. |
| [depressed-pho/slime-finder-pe](https://github.com/depressed-pho/slime-finder-pe/tree/31bf9c478ac62df36432163fb6c392d9fdfe7a79) | `lib/chunk.ts` confirms historical seed-independent coordinate-mixed MT slime checks. Separate subsystem; does not explain shipwreck population. |

Bedrockified's shipwreck exclusion loop computes `dx,dz` but passes the original
chunk coordinates to every monument test. Historical code needs validation.
Its shared RNG patch changes large-feature seeding, without establishing the
default 1.18.30 shared population contract already traced in the executable.

The useful new lead is the cubiomes-bedrock stronghold layout. For seed 1,
start chunk `(-158,85)`, it yields 122 pieces, ten intersecting population
chunk `(-158,89)`. The final chest corridor has the independently inferred
X/Z bounds. Two corrections must remain explicit:

- Reference corridor Y=5..9 versus saved Y=-7..-3 requires an inferred uniform
  **-12 Y translation** for the sampled stronghold. Native height is not derived.
- Reference population accounting omits **12 portal-eye floats**. Native
  `0x33e6500..0x33e651d` draws all twelve before later frame writes. Including
  them aligns subsequent saved stone patterns.

| Layout index / piece | Entry word | Draws through next piece | Checked stones |
| --- | --- | --- | --- |
| 20 / portal room | 0 | 772 | 26 |
| 40 / library | 772 | 1156 | 6 |
| 62 / corridor | 1928 | 134 | 87 |
| 63 / spiral staircase | 2062 | 194 | 176 |
| 64 / right turn | 2256 | 98 | 55 |
| 74 / corridor | 2354 | 134 | 77 |
| 81 / left turn | 2488 | 98 | 51 |
| 86 / corridor | 2586 | 134 | 62 |
| 88 / right turn | 2720 | 98 | 44 |
| 89 / chest corridor | 2818 | 130 shell + 1 chest seed | 59 |

Counts are reference-guided and supported by the observed stone sequence;
full native layout, all conditional phases and height are not implemented.
**643 saved stone checks match**, including four initially different from the
random shell. Those four lie in the left turn's wooden-door frame: native
helper `0x33e0d15..0x33e0e8b` overwrites seven frame positions with ordinary
stone brick after shell selection. Saved door halves at `(-2516,0,1425)` and
`(-2516,1,1425)` independently support that entrance. The diagnostic checks
the four raw differences first, then the frame overwrite; none are discarded.

Durable files:

- `tests/bedrock_stronghold_layout_reference_probe.c`: wrapper compiled against
  external pinned source; prints reference-only piece bounds/order/counts.
  `--mineshafts` inspects normal mineshaft starts in a finite 33x33 area.
- `tests/bedrock_stronghold_overlap_observation.json`: reference output separate
  from saved stone/door observations and inferred corrections. Source subchunk
  checksums remain in `bedrock_population_overlap_observation.json`.
- `tests/bedrock_stronghold_overlap_probe.py`: NumPy replay, no game/reference
  checkout/TEMP dependency.
- `tests/bedrock_mineshaft_overlap_observation.json`: actual rails/webs/oak fences
  separate from the reference mineshaft hypothesis.

Rebuild the wrapper with `$researchPath` set to the pinned external checkout:

```powershell
gcc -O2 -fwrapv -I $researchPath tests/bedrock_stronghold_layout_reference_probe.c "$researchPath/noise.c" "$researchPath/biomes.c" "$researchPath/layers.c" "$researchPath/biomenoise.c" "$researchPath/cave.c" "$researchPath/generator.c" "$researchPath/util.c" "$researchPath/quadbase.c" "$researchPath/mt.c" -lm -o "$env:TEMP/cubiomes-stronghold-layout-reference-probe.exe"
& "$env:TEMP/cubiomes-stronghold-layout-reference-probe.exe"
& "$env:TEMP/cubiomes-stronghold-layout-reference-probe.exe" --mineshafts
python -B tests/bedrock_stronghold_overlap_probe.py
```

The mineshaft model finds start `(-156,92)`: a four-section corridor at
X=-2526..-2507, Z=1434..1436, and crossing at X=-2520..-2516, Z=1437..1441.
Saved rails at Z=1435 and support pairs at X=-2524,-2519 fit its horizontal
geometry. Reference floor Y=34 differs from saved floor Y=-8 by **42**; do
not reuse the stronghold's -12 correction. This does not yet account for
words 2949..3060.

Native tracing also expands the support cost: after `nextInt(4)`, its full-beam
branch calls `0x2e232a0` twice, at `0x3381629` and `0x338169e`. That helper
draws a float at `0x2e232be` before deciding to write. Support cost is not always
one draw. Web/rail eligibility helper `0x2e231c0` compares against the loaded
chunk's height map (+0xab0), rejecting when unavailable or above bounds;
it is not a simple check for an existing web/air block.

Next: native height adjustment and independent piece construction/order checks;
then this corridor's supports, web eligibility, optional torch draws and rails
against placement-time state. Keep world-to-chest prediction unsupported until
the remaining 112 words and these dependencies are derived.
