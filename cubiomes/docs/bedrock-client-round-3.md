# Bedrock client round 3: Nether structures

User-reported results, 2026-11-01. Release/settings follow the existing
Bedrock 1.18.30, seed-1 protocol; not independently captured. The requested
Nether search origin was (0,0), after `/tp @s 0 100 0`. Actual structure Y is
unknown. Both structures were visually confirmed by the user.

| Type | Reported locate X/Z | Predicted chunk origin X/Z | Observed locate offset | Model checks |
| --- | --- | --- | --- | --- |
| Fortress | -336, 80 | -336, 80 | +0,+0 | Selected fortress; biome check passes |
| Bastion remnant | -664, 744 | -672, 736 | +8,+8 | Selected bastion; rotated starting-piece biome check passes |

The associated regions are (-1,0) and (-2,1), respectively, at 30 chunks per
region. The model's representative fortress biome ID is 171 (crimson forest);
the bastion's sampled starting-piece biome is 170 (soul sand valley). These
biome IDs are predictions, not visually or programmatically verified game IDs.

`tests/bedrock_game.c` retains the raw locate coordinates and observed offsets,
and checks candidate selection plus default viability. It does not claim exact
nearest /locate ordering, terrain heights, layouts, loot or Nether biome parity.
Terrain remains pending in model diagnostics despite these confirmed presences.
One sample per type is insufficient to generalize the observed anchor offsets.

## Round 4: End-city placement and height-estimate pass

The user reported `/locate endcity` at **(1336,-1192)** and visually confirmed
the city. The requested search origin was the same X/Z. This matches predicted
chunk origin **(1328,-1200)**, with an observed +8,+8 locate offset. Default,
region-only, height-only and combined filters all preserve this confirmed city.
`tests/bedrock_game.c` now retains the observation independently of the reference
fixtures. No ground Y or footprint-corner heights were measured; visible
presence does not verify the numerical height estimate or its general accuracy.

The requested commands, in the same seed-1 world and End dimension, were:

```text
/tp @s 1336 100 -1192
/locate endcity
```

Record the full locate output and visually confirm the structure if practical.
This release uses the old `endcity` command token; use autocomplete if needed.
The model predicts an End-city candidate at chunk origin (1328,-1200),
with a passing modeled midlands region and four corner heights (60,60,61,60).
These numeric heights remain predictions, not measured game ground heights.
The sampled heights refer to the starting footprint's surface blocks, not the
structure roof or the full height profile of the island. First compare the
locate chunk and presence; do not infer measured height from visual presence.

### Round 5: modeled height rejection

The user reported `/locate endcity` **(-600,-1816)** and **no city near the
teleport spot (40,-1256)**. The user subsequently **visually confirmed** the
returned city at (-600,-1816). The coordinates normalize to candidate (-608,-1824)
with +8,+8 offset and pass default, region-only, height-only and combined model
filters. The original candidate (32,-1264) passes default/region-only filtering
but fails height-only/combined filtering through TERRAIN, marked approximate
and still pending exact terrain. Updated game regressions pass on GCC and
Zig/Clang. This is consistent with the height rejection, not proof of absence
from an exhaustive scan or proof of the numerical corner-height estimates.

The requested commands, still in the End while flying in Creative, were:

```text
/tp @s 40 100 -1256
/locate endcity
```

The model selects chunk (32,-1264) and classifies it as highlands, but its
four-corner height estimate fails (0,57,0,56). Record the locate output and
whether a city is visible around the teleport spot. This targets a candidate
that biome/region filtering alone would retain. A locate result elsewhere or
failure to visually find a city does not by itself prove the candidate absent;
retain that distinction when adding observations.

To complete the returned-location presence check, teleport while flying:

```text
/tp @s -600 100 -1816
```

Status: returned city visually confirmed by the user. This End smoke-test
packet is complete; exhaustive absence, numerical heights and general
generation accuracy remain outside what these observations establish.
