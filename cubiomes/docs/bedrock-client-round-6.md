# Client round 6: high seed bits and Overworld viability

Status: user results received; positive locations visually confirmed. Release,
seed/settings follow the requested protocol and were not independently captured.
The user reported no village/shipwreck near the two old seed-1 sites, preserving
the distinction between an unsuccessful visual search and exhaustive absence.

| Search origin X/Z | Query | Reported locate X/Z | Predicted chunk origin X/Z | Presence |
| --- | --- | --- | --- | --- |
| 152,808 | village | 216,200 | 208,192 | Visually confirmed |
| -184,-136 | shipwreck | -728,392 | -736,384 | Visually confirmed |

Both new candidates pass the model's biome/area/exclusion checks; both locate
offsets are +8,+8. Both old sites fail BIOME while retaining the same regional
candidate positions as seed 1. This is consistent with the model's split
between low-32-bit regional placement and full-seed Overworld biome context.
It does not establish numerical biome IDs or general nearest-/locate parity.
`tests/bedrock_game.c` retains the raw coordinates, successful presence reports
and unsuccessful old-site searches as game regressions, separate from reference
fixtures. Updated tests pass with GCC and Zig/Clang.

## Requested protocol

Keep earlier seed-1 observations separate. Create a **fresh** Bedrock 1.18.30 default/infinite world with seed
**4294967297**, Creative, cheats enabled, and no experiments or add-ons.

This seed has the same low 32 bits as seed 1. The model predicts unchanged
regional candidate grids but different full-seed Overworld biomes. Two sites
with visually confirmed structures in seed 1 should be rejected in this world.
These predictions were recorded before the observations. An unsuccessful visual
search remains distinct from an exhaustive chunk inspection.

In the Overworld, while flying in Creative:

```text
/tp @s 152 100 808
/locate village
```

Record the returned coordinates and whether a village exists around the
teleport spot. Then:

```text
/tp @s -184 100 -136
/locate shipwreck
```

Record the returned coordinates and whether a shipwreck exists around this
second teleport spot. Returned structures elsewhere are not the same as the
specific old seed-1 sites being tested.

## Current model predictions, not game data

| Site | Candidate origin | Seed 1 | Seed 4294967297 |
| --- | --- | --- | --- |
| Village locate (152,808) | (144,800) | Pass; representative plains; visually confirmed | Reject BIOME; representative forest |
| Shipwreck locate (-184,-136) | (-192,-144) | Pass; representative deep ocean; visually confirmed | Reject BIOME; representative plains |

The predictions were evaluated directly through the current
`checkBedrockStructureViability` with each seed. Representative biome IDs are
model outputs, not measured in-game biome IDs. The API does not implement
nearest village/shipwreck lookup, so no exact alternative locate coordinate is
predicted. Returned locate positions should instead be checked for candidate
placement and viability after the user reports them.
