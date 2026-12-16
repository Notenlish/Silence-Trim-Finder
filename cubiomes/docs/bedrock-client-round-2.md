# Bedrock 1.18.30 client verification: stronghold placement

Status: user reported results on 2026-11-01. Both strongholds and both villages
below were visually confirmed. Exact release/settings follow this protocol;
they were not independently captured. Y coordinates remain unknown.

| Search origin X/Z | Query | Reported locate X/Z | Chunk origin X/Z | Presence |
| --- | --- | --- | --- | --- |
| 0, 0 | stronghold | 1058, 1218 | 1056, 1216 | Visually confirmed |
| 0, 0 | village | 152, 808 | 144, 800 | Visually confirmed again |
| -2524, 1364 | stronghold | -2526, 1362 | -2528, 1360 | Visually confirmed |
| -2524, 1364 | village | -2520, 1368 | -2528, 1360 | Visually confirmed |

Both stronghold chunks match the predictions below, covering static regional
and first village-linked placement. Observed stronghold locate anchors are
chunk origin +2,+2 in both cases, whereas the reference fork returns +4,+4.
The village anchor remains +8,+8. Public candidate APIs continue returning
chunk origins; no generalized locate-anchor API is inferred from two samples.
These observations are retained in `tests/bedrock_game.c` as game regressions.
Two successful nearest comparisons do not establish general /locate parity,
terrain accuracy, biome IDs, stronghold layouts, or portal-room guarantees.

Use Bedrock **1.18.30**, seed **1**, default/infinite world, Creative, cheats
enabled, and no experiments/add-ons. An existing world is suitable only if it
was created with these settings in this release and was not upgraded. Record
the actual client version and seed before interpreting results.

## Commands

In the Overworld, execute the first block and record its full locate response:

```text
/tp @s 0 150 0
/locate stronghold
```

Then execute the second block and record both locate responses:

```text
/tp @s -2524 150 1364
/locate stronghold
/locate village
```

Wait for chunks to load at each teleport. Do not add the newer `structure`
subcommand to this release's locate syntax. Report errors verbatim. This round
does not require excavation, portal-room discovery or Y-coordinate guessing.

## Model predictions, not observations

The completed reference tests and current model predict these chunk origins:

| Search origin X/Z | Prediction | Candidate chunk origin X/Z | Source |
| --- | --- | --- | --- |
| 0, 0 | Nearest modeled stronghold within radius 10,000 | 1056, 1216 | Static regional |
| -2524, 1364 | Nearest modeled stronghold within radius 10,000 | -2528, 1360 | First village-linked |
| -2524, 1364 | Supporting village candidate | -2528, 1360 | Village placement plus approximate biome-area viability |

The fork uses +4 anchors for strongholds and +8 for villages; the game's anchor
must be established from observations rather than assumed. A different locate
result is a discrepancy to investigate, not proof that a candidate is absent:
game search ordering, anchor convention and viability remain unverified.

After receiving the coordinates, normalize them to chunks, evaluate candidate
and biome diagnostics, and plan a small visual check. Keep results separate
from the reference fixtures. Do not record an unseen underground stronghold as
absent solely because the surface contains no visible structure.
