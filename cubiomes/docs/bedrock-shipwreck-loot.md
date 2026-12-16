# Bedrock 1.18.30 shipwreck geometry and loot

This increment adds installed-template geometry, versioned loot-table metadata,
and an **explicit-seed treasure-loot/inventory model checked against one opened
game chest**, supply modeling for rolls without enchanted armor, and map-chest
item/slot modeling with unresolved map targets. It is not complete
world-seed-to-shipwreck-layout or world-seed-to-chest-loot prediction.

## Sources checked

The user's installed game is `1.18.30.4`. Read-only inspection of the two test
worlds' `level.dat` independently confirms seeds 1 and 4294967297,
`lastOpenedWithVersion=[1,18,30,4,0]`, default generator 1, and experiments never
used. This corroborates those settings for the saved worlds; it does not
retroactively provide screenshots of earlier command execution.

The historical vanilla template-pack archive
[bedrock-dot-dev/packs, 2dcffd9933c803c6be5da6aa0ebbb04c362ab9cd](https://github.com/bedrock-dot-dev/packs/tree/2dcffd9933c803c6be5da6aa0ebbb04c362ab9cd)
is labeled Stable 1.18.30.4. Its map and treasure JSON agree structurally with
the installed `data/behavior_packs/vanilla/loot_tables/chests` assets. Its supply
JSON agrees with the installed **vanilla_1.17.0 override**, not the base vanilla
supply file. The base supply table has weight 77; the override adds moss and has
weight 84. Tests use the matching versioned override. Current online tables are
not substituted: later loot additions would change both contents and RNG use.

Installed files used:

- `data/structures/shipwreck/*.nbt`: 20 gzip-compressed big-endian NBT templates.
- `data/behavior_packs/vanilla/loot_tables/chests/shipwreck.json` (map).
- `data/behavior_packs/vanilla/loot_tables/chests/shipwrecktreasure.json`.
- `data/behavior_packs/vanilla_1.17.0/loot_tables/chests/shipwrecksupply.json`.

Raw game files, structure blocks and world databases are not bundled. Generated
metadata records factual dimensions, chest locations, item IDs, weights and
functions. Source-file SHA256 fingerprints are retained in generated headers;
the archive loot blobs are a946fb7a3958ff98bd38ceffe7a21e07dbf83150 (map),
360f9dca1c4eb88566a64ec7d2bdd95aeb5d9294 (supply), and
b36a6d88c18a1c6427c38804a2b3a24f5e19d972 (treasure). Game assets originate from
Mojang/Microsoft. New generator/geometry code does not copy Java loot logic or
the source of another Bedrock generator.

## Template geometry

`bedrock_shipwreck.h` exposes all 20 named templates through
`getBedrockShipwreckTemplate`. IDs identify resources; they deliberately do not
claim the engine's RNG selection order. Metadata includes dimensions and the
actual local chest block coordinates and their map/supply/treasure table types.
The asset exporter checks that each DATA marker has a chest immediately below
and that all chest blocks are accounted for. It stores the chest Y, not marker Y.

`placeBedrockShipwreckTemplate` transforms a caller-selected template at a
caller-supplied origin and rotation. The four X/Z transforms are `(x,z)`,
`(-z,x)`, `(-x,-z)`, `(z,-x)`; Y is preserved. Results include inclusive template
bounds and absolute chest coordinates. The origin means the transformed location
of local (0,0,0), with no hidden Java pivot adjustment. Coordinate overflow is
rejected before touching output. The API neither places raw blocks nor selects
world-seed variants, beached/sunken state, origin, height or terrain adaptation.

```c
#include "bedrock_shipwreck.h"

BedrockShipwreckLayout layout;
int status = placeBedrockShipwreckTemplate(MCBE_1_18_30,
    BEDROCK_WRECK_RIGHTSIDEUP_BACK, 1, (Pos3){-721,46,384}, &layout);
```

This explicit placement maps the two chests to (-727,48,389) and (-733,50,390),
matching saved chests in the second test world. It is a compatible geometry,
not proof of the actual variant: full/mast/degraded templates can share chest
relative offsets. Template selection still requires separate evidence.

### Native selection and chest-marker stages

`selectBedrockShipwreckTemplateModel` now implements the native resource-choice
stage from a caller-positioned placement RNG and an explicit beach flag. It
draws rotation modulo four and resource index modulo twenty. On beaches it
additionally draws modulo fourteen, replacing the twenty-way choice. The
discarded twenty-way draw still matters. The fourteen beach resources exclude
all upside-down shapes. Native resource order is mast/mast-degraded, sideways
full/front/back followed by their degraded versions, right-side-up full/front/
back and their degraded versions, then upside-down full/front/back and their
degraded versions. This differs from the public catalog IDs; code translates
the native index to an existing catalog ID.

The installed executable initializes that order at RVA 0xac80b0..0xac84e4.
The selection draws are at 0x33dceb1..0x33dcef8. This API stops immediately
after selection: terrain fitting, palette draws and block placement intervene
before marker handling. Its advanced RNG must not be passed straight to the
marker API as if those steps consumed nothing. The explicit intervening RNG
stage now accounts for wood replacement and provisional chest seeds when the
caller knows how many chests were placed without a saved seed.

`rollBedrockShipwreckTemplateRngModel` consumes one modulo-nine wood-replacement
choice, then a 31-bit provisional seed per **seedless placed chest**. It accepts
that count (0..3) from the caller and returns the native wood-palette index,
provisional seeds in placement traversal order, and draw count. It does not
associate those seeds with catalog chest indices. Later markers overwrite
provisional seeds for surviving chests; do not use them as final loot seeds.
An absent chest or one whose template NBT already has `LootTableSeed` consumes
no such seed draw. All twenty installed templates have seedless chest NBT;
the exporter checks that fact. Filtering and placement success remain external.
Native integrity/block RNG uses a separate local state; this API models only
the external placement stream and does not place blocks.

The wood-choice draw is at RVA `0x33dd0c4..0x33dd0d1`; its two replacement
settings are built by `0x2e344b0`. Template vtable `0x51a71f8`, slot 8, reaches
`0x2e125e0` from `0x33dd37b`. That routine constructs a local RNG at
`0x2e12651..0x2e12694`; its only direct use of the supplied external RNG is at
`0x2e131a3..0x2e131aa`: chest block entity type 2, missing `LootTableSeed`,
draw nextInt31 and insert that tag. This explains why a marker can overwrite
a seed while the earlier provisional draw still affects the final stream.

`rollBedrockShipwreckChestSeedModel` models one already-filtered marker from a
caller-positioned RNG and an explicit chest-block-entity presence flag:

| Marker | Chance draw | Seed draw |
| --- | --- | --- |
| Map | None | nextInt31 if chest exists |
| Supply | nextInt(10), remove if below 5 | nextInt31 only if roll passes and chest exists |
| Treasure | nextInt(10), remove if below 5 | nextInt31 only if roll passes and chest exists |

Absent supply/treasure chest block entities still consume the chance draw;
absent map chests consume nothing. A removed/absent chest is a successful result
with `present=0`, not an error. A present chest may have saved seed zero, the
native entropy sentinel; the loot inventory model deliberately rejects that
sentinel. All API errors preserve both RNG and output. Marker order, bounds
filtering, block/entity placement and the source of the RNG state remain the
caller's responsibility. Native evidence is at 0x33dd51a/0x33dd5c2 (map seed),
0x33dd63d/0x33dd699 (supply gate/seed), 0x33dd7b5/0x33dd811 (treasure gate/seed),
and 0x33dd8fa (failed-gate removal).

The explicit MT stream seeded 1609374607, advanced five words, reproduces the
saved map seed 665211772, then a passing treasure gate and saved treasure seed
1545921123. The first two words of the same stream select rotation one and the
right-side-up back template, compatible with the observed chest geometry. This
is a useful intermediate-state match, **not proof of world-to-placement RNG
seeding**. A candidate chunk seed expression matched this stream but has not
reproduced the first world's saved chest seed. No speculative world-seeding API
is shipped, and the unexplained prior draws are not hardcoded as a general rule.

Tests cover all twenty sunken and fourteen beach templates, all four rotations,
exact two/three-word selection consumption, 1,024 placement RNG seeds across
all marker types and chest-presence combinations, observed saved seeds from the
explicit intermediate state, and error preservation. These are model checks;
the marker presence rolls still need broader independent game observations.

## Loot-table metadata

`getBedrockShipwreckLootTable` returns static, read-only tables for MAP, SUPPLY
and TREASURE. Five pools and 32 entries reproduce the inspected assets,
including roll ranges, weights, counts, auxiliary/data values and function flags.

- Map: `shipwreck.json`, exploration-map function to `buriedtreasure`, plus
  three extra rolls of compass/map/clock/paper/feather/book, total weight 38.
- Supply: 3..10 rolls, weight 84, including moss, enchanted leather armor and
  suspicious stew with random auxiliary values 0..6.
- Treasure: 3..6 valuable rolls (weight 150), then 2..5 nugget/dye rolls (80).
  Lapis retains the Bedrock identifier `minecraft:dye` with data value 4.

No armor trims, later armor variants, Java IDs, Java enchantment behavior or
treasure-map target search is inferred. Unknown releases/types fail explicitly.

### Explicit marker-container ordering

`getBedrockShipwreckMarkerOrderModel` accepts up to three distinct transformed
DATA-marker positions **in caller-supplied insertion order**, and returns their
indices in native traversal order. Marker Y is chest Y + 1. It consumes no RNG.
It does not establish insertion order from asset/catalog order, derive a
placement origin, or decide which markers pass the extraction bounds. Zero
markers is supported; duplicate positions are rejected without changing output.

The installed Windows build's marker container initializer at RVA `0x2e33300`
sets eight buckets, mask seven and max load factor one. At most three shipwreck
markers cannot trigger rehashing. Insertion at `0x2e37430..0x2e37695` appends
a new bucket's first marker to the traversal list; a collision inserts before
that bucket's existing first marker. Bucket groups retain first-appearance
order, with reverse insertion order inside each group. Duplicate-position
lookup returns the existing node natively; the distinct-marker API rejects that
case since it does not model replacement of marker metadata.

Hash helper `0xf1bb40..0xf1bc2f` hashes each signed coordinate's 32-bit pattern
as four little-endian bytes with 64-bit FNV-1a. Starting with zero, it combines
X, Y, Z in that order with unsigned wraparound:
`h ^= coordinateHash + 0x9e3779b9 + (h << 6) + (h >> 2)`.
The low three bits choose the bucket. Explicit integer operations avoid host
STL, endianness and signed-overflow differences.

For the explicit layouts compatible with the two original observations, the
first layout's supply/map/treasure marker buckets are 2/6/5; the second layout's
map/treasure marker buckets are 2/7. All are distinct within each layout, so
this container preserves whichever insertion order its input supplies. This
supports the prior conditional traces but does not prove the template loader's
insertion order or the first removed marker's identity.

`tests/bedrock_shipwreck_marker_export.py` independently groups markers by
bucket and reverses each group to generate 708 model fixtures: all 512 triple
bucket patterns, random signed coordinates, both original layouts, empty input
and signed extremes. These are native-derived model checks, not game captures.
The C suite also checks invalid inputs, output preservation and overlapping
input/output storage. Regenerate with:

```powershell
python tests/bedrock_shipwreck_marker_export.py --output tests/bedrock_shipwreck_marker_fixtures.h
```

## Experimental loot generation

`generateBedrockShipwreckLootModel` accepts an initialized, independent
`BedrockRandom`, not a world seed. TREASURE is implemented. SUPPLY is implemented
for rolls without enchanted armor, including suspicious-stew data values 0..6
from inclusive `random_aux_value` draws. Any selected armor entry returns
UNSUPPORTED for the entire call, preserving RNG and output. No unenchanted
substitute is returned. MAP models item counts, data and slots. Its exploration
map carries a non-NULL `mapDestination="buriedtreasure"`, explicitly identifying
an unresolved target search. It does not generate target coordinates, map UUIDs,
names, pixels or marker NBT. A successful item-model call is not a usable map
NBT generator. Ordinary items, including the extra plain map, have NULL
`mapDestination`.

The corrected model first consumes each pool's default zero-bonus float draw,
then inclusive integer roll counts, weighted entry choices and explicit
`set_count`/`set_data` functions in pool order. Explicit range functions consume
a draw even for a fixed value: lapis's `set_data: 4` calls bounded range one.
Absent functions consume no draw. These details were traced in the installed
1.18.30.4 executable after the initial model failed the opened-chest comparison.
Metadata retains legacy `dye:4`; generated stacks normalize it to the observed
inventory identifier `minecraft:lapis_lazuli` with data zero.

The raw API returns up to 11 unmerged stacks and its raw-draw count. RNG state
advances only on success. One game's aggregate counts now match, and the
separate inventory API below matches all 27 slots; Model naming remains until
broader independent chest checks are available.

```c
#include "bedrock_loot.h"

BedrockRandom rng;
BedrockLootResult loot;
bedrockSetSeed(&rng, UINT32_C(1545921123));
int status = generateBedrockShipwreckLootModel(MCBE_1_18_30,
    BEDROCK_SHIPWRECK_TREASURE, &rng, &loot);
```

The example uses a saved chest seed observed in a closed-world snapshot. It
does not derive that seed from world seed or coordinates.

### Empty chest inventory

`generateBedrockShipwreckInventoryModel(release, type, lootSeed, result)`
generates an empty 27-slot treasure, map-item, or supported supply inventory from a saved,
nonzero loot seed. Supply armor rejection preserves the entire inventory output.
Zero saved seed triggers entropy fallback in the native code, so this API
returns UNSUPPORTED rather than pretending it is a deterministic seed-zero
game chest. The raw explicit-RNG API still accepts independently seeded RNGs.

The split phase moves stacks with count >1 into an ordered work list. It draws
a stack index, erases that entry in order, and splits off 1..floor(count/2)
items, consuming bound-one draws too. Each resulting part above one item
consumes a Boolean draw using bit 27; a true coin returns the part to the work
list, otherwise it is finalized. Finalized singletons consume no coin. The
maximum treasure total is 80 units; supply has at most 240 units. Fixed local
workspace covers both. Stew variants retain separate data values throughout.

Two **separate** standard-MT streams, each seeded from the original loot seed,
shuffle the available-slot indices and finalized-item indices. They do not
continue the main loot/split RNG state. The 1.18.30 Windows shuffle uses forward
Fisher-Yates with MSVC's unbiased unsigned-modulo adapter. Items consume slots
from the back of the shuffled slot list. Surplus finalized stacks are dropped
by the native fill path; the model reports discarded stack/item counts rather
than silently hiding this behavior. Only an initially empty chest is modeled.

```c
BedrockLootInventory inventory;
int status = generateBedrockShipwreckInventoryModel(MCBE_1_18_30,
    BEDROCK_SHIPWRECK_TREASURE, UINT32_C(1545921123), &inventory);
```

The public result includes occupied slots and draw counts for the main stream
and both independent shuffles. No game binary, world database or native code
execution is needed at runtime; the implementation uses the project's MT code
and fixed local arrays. All API errors preserve output.

### Supply evidence and limitations

The installed executable's `random_aux_value` parser at RVA 0x3086420 builds
integer range bounds. The non-block item path at 0x3085caf calls the same
inclusive integer range routine as `set_count`. This covers suspicious stew.
The `enchant_randomly` apply path at 0x3064510 consumes one loot-RNG word modulo
30 and invokes the item-enchant path at 0x2fdaa40. Its enchantment generation at
0x2fdb100 reaches the thread-local RNG getter at 0xef7b50. The relationship
between that thread-local stream and saved chest seeds has not been established;
this implementation does not guess it. Armor rolls remain unsupported.

`tests/bedrock_supply_model_export.py` reads the external effective supply table
and uses NumPy's MT19937 to generate raw model cross-check fixtures, including
the next RNG word. NumPy is only needed to regenerate those fixtures, not to
build or use the library. These are independently implemented model checks,
**not game observations**. A further 4,096 seeds exercise successful supply
inventories, all non-armor entries, every stew value, overflow conservation,
repeatability, and unchanged RNG/output on rejected armor rolls. Supply slots
reuse the split/shuffle path verified against the opened treasure chest;
an independently opened supply chest is still needed.

### Map item-model evidence and limitations

The exploration-map apply function at RVA 0x3064840 never reads its loot-RNG
argument (R8); it uses world/player context to search for a structure and create
world-owned map data. The structure-name mapping at 0x3083073..0x30830a4 maps
`buriedtreasure` to native type 10. The apply function maps type 10 to item data
5, even when the target search fails. No extra loot-RNG draw is added. Both
fixed roll counts and the first pool's single weighted entry still consume
their normal draws, as do the pools' zero-bonus floats.

The map raw model has four stacks and 9..12 loot draws. Its known maximum is
31 item units (one exploration map and three paper rolls of ten). It reuses the
shared inventory split/shuffle implementation. Model fixtures from NumPy plus
the external map JSON check seventeen seeds and the next raw RNG word. Another
1,024 seeds check all six extra entries, plain/exploration map separation,
unresolved-destination propagation, conservation and deterministic slots.
These are model checks, separate from the opened-game comparison below.

Before opening, the saved seed 665211772 predicts one buried-treasure map,
four books and eleven paper. The first-world map seed 1031213336 predicts one
buried-treasure map, one book and five paper. These are predictions, not observed
inventories for the first-world chest. The user subsequently confirmed the
former prediction at (-727,48,389) in world seed 4294967297. After verifying
the game process was closed, a fresh read-only snapshot recorded eleven
occupied slots and sixteen empty slots. The initial map model needed one
identifier correction: legacy table item `minecraft:map` saves as inventory
item `minecraft:filled_map`. Metadata preserves the asset ID; generated items
normalize it. The observed exploration map has data 5, as traced natively.

With that correction, **all 27 slots match the saved map chest**, including
names, counts, data values and empty slots. This checks the shared split/shuffle
path on a sparse inventory in addition to the earlier full treasure inventory.
`tests/bedrock_shipwreck_opened_map_observation.h` retains the independent game
slots. Its map tag contains `map_display_players=1` and
`map_uuid=-12884901843`; these world-owned fields remain unmodeled. This verifies
one map chest's item layout, not exploration-map target search or full NBT.

## Closed-world chest observations

After the user saved and closed the game, both test worlds were copied to a
temporary directory. Only the copies were inspected. The originals were not
opened by any database writer. A local diagnostic reader followed CURRENT and
the manifest's live tables, applied internal sequence numbers/deletions and
current WAL batches, then parsed little-endian block-entity NBT. It is a
diagnostic script in TEMP, not a shipped LevelDB API. The file formats were
checked against [LevelDB's table format](https://github.com/google/leveldb/blob/main/doc/table_format.md),
[log format](https://github.com/google/leveldb/blob/main/doc/log_format.md) and
[the Bedrock-compatible fork's manifest tags](https://github.com/Amulet-Team/leveldb-mcpe/blob/master/db/version_edit.cc).

The saved chests had empty `Items` and an Int `LootTableSeed`:

| World seed | Chest X,Y,Z | Table | Saved seed |
| --- | --- | --- | --- |
| 1 | -180,39,-146 | map | 1031213336 |
| 4294967297 | -727,48,389 | map | 665211772 |
| 4294967297 | -733,50,390 | treasure | 1545921123 |

These are retained as pre-opening game-data observations in
`tests/bedrock_shipwreck_chest_observations.h`.

A later scan of **the same existing immutable seed-1 snapshot**, covering all
block-entity keys rather than just the original search areas, found another
unopened shipwreck supply chest at `(-2521,48,1429)`, table
`loot_tables/chests/shipwrecksupply.json`, Int seed `1152557260`, empty `Items`.
The manifest sequence is 103644, chunk key `62ffffff5900000031`; its exact
block-entity NBT SHA256 is
`b4ca86fbf93dc6f6b4b64952a6683a2a38cc2d7053018f75a18a9bada874e516`.
The fixture retains this additional saved-seed fact. It is not an opened supply
inventory verification or a new manual structure/locate observation.

The existing candidate API returns chunk `(-158,89)` at this site. Applying the
native-derived population seeding gives intermediate seed `1846776050`; the saved
supply seed occurs at zero-based word **3066**, with a passing modulo-ten gate
(6) at word 3065. This is a finite stream match, not an explained placement
sequence. A later trace finds a compatible shipwreck entry at word **3061**:
rotation 1, native index 6 (`swsidewaysfronthalfdegraded`), wood index 1,
one provisional seed `1805976676`, passing supply gate, then the saved seed.
The sunken horizontal offset is (+15,0), giving origin X/Z `(-2513,1424)`;
with inferred template Y=45 its chest is exactly `(-2521,48,1429)`. This is a
geometry-compatible conditional trace, not an independently observed template
or a terrain-height prediction. The 3061 words before selection remain unknown.
It exposes a limit of the short conditional traces. Do not hardcode this offset or claim
that selection always begins at the population stream's first word. The durable
seed probe now prints this unresolved case alongside the original two traces.

The user then opened only the treasure chest, left the contents inside, and
saved/closed. A new read-only snapshot shows the loot key/seed removed and 27
inventory stacks, all with Damage=0 and WasPickedUp=0. Their totals are:

| Item | Actual count |
| --- | --- |
| Iron ingots | 9 |
| Gold ingots | 5 |
| Iron nuggets | 15 |
| Gold nuggets | 8 |
| Lapis lazuli | 5 |

The initial model's prediction (10 emeralds, 5 iron ingots, 24 iron nuggets,
6 gold nuggets) failed. It is not treated as an oracle. Tracing the executable
identified missing zero-bonus and fixed-data draws. The corrected generator
matches the actual totals and, after native split/shuffle behavior was added,
**all 27 item/quantity/data slots exactly**. The actual NBT slots are retained in
`tests/bedrock_shipwreck_opened_observation.h`, independently of the model.

This is one independently captured chest seed and resulting inventory, not
general loot verification. More saved seeds should be checked before removing
the Model qualification or extrapolating to other loot tables.

### Native call-path evidence

Static inspection used only the installed 1.18.30.4 `Minecraft.Windows.exe`,
SHA256 `de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42`.
No binary was modified, injected, or redistributed. The relevant observed RVAs
are 0x2e74550 (saved-loot unpack), 0x24979a0 (context/fill dispatch),
0x30613a0 (table fill), 0x30604a0 (pool draws), 0x3060280 (weighted choice),
0x30849c0 (set_count apply), 0x30622e0 (inclusive integer bounds),
0x3061130 (available-slot shuffle), and 0x3060b30 (split/final-item shuffle).
The RNG initializer at 0xc3f1e0 and wrapper at 0xef79d0..0xef7ac6 confirm
standard MT seeding, modulo bounds and the Boolean bit used in this path.
These are behavioral notes, not copied native code. Build-specific addresses
are evidence for this exact executable, not portable API entry points.

## Regeneration and tests

The Python exporters require external assets; the NBT exporter additionally
requires `nbtlib`. Neither is a runtime dependency of the C library or C tests.

```powershell
python tests/bedrock_loot_asset_export.py --tables "$game/data/behavior_packs/vanilla/loot_tables/chests" --supply-tables "$game/data/behavior_packs/vanilla_1.17.0/loot_tables/chests" --output tests/bedrock_loot_asset_fixtures.h
python tests/bedrock_shipwreck_asset_export.py --templates "$game/data/structures/shipwreck" --catalog tables/bedrock_shipwreck_1_18_30.h --fixtures tests/bedrock_shipwreck_layout_fixtures.h
python tests/bedrock_supply_model_export.py --table "$game/data/behavior_packs/vanilla_1.17.0/loot_tables/chests/shipwrecksupply.json" --output tests/bedrock_supply_model_fixtures.h
python tests/bedrock_supply_model_export.py --map --table "$game/data/behavior_packs/vanilla/loot_tables/chests/shipwreck.json" --output tests/bedrock_map_model_fixtures.h
```

`$game` is the caller's 1.18.30.4 installation directory. Code/table fixtures
come from external assets; no game JSON/NBT file is vendored. Geometry tests
cover 20 templates, four rotations and three origins (240 cases), local/world
chest coordinates, bounds, table linkage, all chest counts and coordinate-error
preservation. Loot tests check every pool/entry against external asset facts,
unimplemented-function rejection, deterministic model contracts, raw-draw
accounting, all treasure entries/count-of-roll endpoints and weighted selection.
The opened-game regression compares aggregate counts in both directions and
all 27 inventory slots. Another 1,024 deterministic seed cases check inventory
repeatability, empty-slot handling, overflow/discard accounting and conservation
of item totals. These contract cases are not additional game observations.
All fifteen suites pass on Windows GCC and Zig/Clang.

## Remaining work in this path

### Stronghold chest and mineshaft consumption audit, 2026-11-02

**Later update:** [user-supplied research follow-up](bedrock-research-followup.md)
adds reference-guided accounting from word 0 through the chest at 2948, supported
by 643 saved stone checks and native portal-eye/door-frame tracing. Height and
general layout prediction remain unresolved. The 112-word tail remains open.

The chest corridor's stone shell now has an independent block-level check.
Its native loop `0x33e1ed0..0x33e1f56` traverses Y=0..4, X=0..4, Z=0..6,
with Z innermost. The selector draws for the 130 boundary cells and returns
air without a draw for the 45 interior cells. Taking entry word **2818** and
local-to-world translation **(-2516,-7,1433)** reproduces **all 59 surviving
saved stone variants** within this candidate shell, with zero mismatches.
The next draw, word 2948, reproduces the independently saved corridor chest
seed. All eight tested horizontal axis/sign transforms anchored to local
chest `(3,2,3)` were compared; the other seven had 9..39 mismatches against
the saved stones falling within their respective candidate shells. Comparisons
cover different surviving subsets, so these counts are not a statistical test.

`tests/bedrock_stronghold_shell_observation.json` retains the 59 actual world
positions/variants, source subchunk key/sequence/SHA256, and separately labeled
inferred origin/entry. It does not store predicted variants as observations.
The source record is the immutable snapshot's subchunk -1, already fingerprinted
in `tests/bedrock_population_overlap_observation.json`. Reproduce the independent
MT/float comparison without game files or TEMP scripts:

```powershell
python -B tests/bedrock_stronghold_shell_probe.py
```

This validates the inferred SHCH segment (130 shell draws followed by its
chest seed), rather than merely finding an isolated integer in a stream.
It does not explain the first 2818 words, determine a complete structure layout,
or resolve the subsequent 112 words. Missing/replaced shell cells are not
treated as failed predictions.

The SHCH placement function `0x33e1ea0..0x33e2371` calls the shared chest
helper at `0x33e230c`, with local position `(3,2,3)`, facing 4, bounds and
the external population RNG. After that call the piece only cleans up its
loot-path string and returns. The helper `0x2e1c610..0x2e1c7bb` checks bounds,
checks the current block, places the chest and obtains its block entity before
drawing through RNG slot `0x10` at `0x2e1c77a`. The successful path draws once;
failure paths before that point draw nothing. Setter `0x2e74510..0x2e74550`
copies the loot path and stores that integer at chest +0xe8, without receiving
the RNG or drawing again. Consequently, conditional on the observed stronghold
seed being population word 2948, words 2949 onward belong to later piece/start
processing, rather than a hidden RNG tail in this chest-corridor piece. This
does not identify which later pieces were processed.

Mineshaft MSCO placement `0x3381880..0x338228c` forwards the same external RNG.
For a processed corridor with section count `S` at piece +0x5c, after its
initial environment rejection test, the traced phases include:

| Phase | External RNG use | Relevant RVAs |
| --- | --- | --- |
| Ceiling removal | `15*S` floats over x=0..2 and z=0..5*S-1, before conditional writes | `0x338196d` |
| Spider-corridor interior | When piece +0x59 is set, `30*S` floats over two Y levels, before the later environment test | `0x33819f8` |
| Supports | One `nextInt(4)` per support whose roof/environment check succeeds; rejected supports skip it | helper `0x3381400`, check `0x33811c0`, draw `0x33814e7` |
| Support decorations | Two additional floats on the full-beam branch, before optional writes | calls `0x3381629`, `0x338169e`; helper draw `0x2e232be` |
| Web attempts | Eight helper calls per section; each first checks environment, then draws one float on either subsequent branch | calls `0x3381af8..0x3381bff`, helper `0x3381300` |
| Spider spawner position | One `nextInt(3)` per eligible section while +0x59 is set and +0x5a remains clear, before position bounds/height tests | `0x3381c23` |
| Rails | A float only after block/environment eligibility tests when piece +0x58 is set | `0x338201a` |

Web helper `0x3381300` can return at `0x338134b` before drawing. Otherwise it
either draws at `0x338139e` or calls `0x2e23310`, whose first RNG action is the
float at `0x2e23347`; subsequent neighbor/write filtering does not undo that
draw. Support rejection likewise precedes the `nextInt(4)` call. The virtual
calls at `0x3381c3c` and `0x3381c62` are **piece coordinate transforms**, not
additional RNG calls: their receiver is the piece, unlike the RNG receiver
at `0x3381c23`.

These are phase-specific counts, not a complete corridor simulator or an
assignment of the 112-word gap to a mineshaft. Actual piece lists, flags,
environment state at the time of each call and traversal order remain needed.
Saved rails/webs show final blocks and cannot recover failed attempts or
overwrites. Reproduce each function inspection with the SHA-pinned read-only
`tests/bedrock_native_probe.py --exe <installed-exe> --function <RVA> --objdump
<objdump>`; no TEMP assembly file is required to resume this audit.

Further traversal inspection at `0x2e23a40` confirms forward iteration over the
start's piece-pointer vector (+0x28 to +0x30), with inclusive X/Y/Z box overlap
checks before piece dispatch at `0x2e23ab4`. It does not sort pieces by position
or stop after the first successful piece. The actual vector contents remain
unresolved. Stronghold turn placements SHLT `0x33e38e0` and SHRT `0x33e3cb0`
each select a 5x5x5 shell (98 boundary draws); SHFI `0x33e26f0` only performs
deterministic block writes and does not use its incoming RNG. Thus later
intersecting stronghold pieces cannot all be assigned the same draw cost.

### Shared-stream overlap checkpoint, 2026-11-02

Further read-only inspection of the same seed-1 snapshot finds a second
unopened chest in chunk `(-158,89)`: stronghold corridor chest
`(-2513,-5,1436)`, table `loot_tables/chests/stronghold_corridor.json`, Int
seed **554390494**, empty Items. Its block-entity NBT SHA256 is
`36db4bf62c6f2e39182a00818a45b4664a90b2eeb3d9a234653263b8d48ed944`.
It shares block-entity sequence 103644 with the supply observation.

The stronghold seed equals nextInt31 at **zero-based population word 2948**
in stream `1846776050`. Shipwreck selection remains the compatible entry at
3061, leaving **112 intervening words** (2949..3060). This independently saved
checkpoint links earlier structure generation to the same stream; it does not
identify all consumers, explain the initial 2948 words, or establish which
structure consumes each of the following 112. The seed probe now retains both
saved chest seeds separately from its conditional shipwreck-stage trace.

`tests/bedrock_population_overlap_observation.json` retains both chest facts
and SHA256 fingerprints/sequence numbers for selected saved subchunk records.
Decoding the actual primary-layer palette indices, rather than merely searching
palette names, found **304 ordinary, 133 cracked, 198 mossy and 22 infested
stone-brick blocks**, 14 iron bars, one wooden door (two blocks), six rails and
two cobwebs across subchunks -1, 0 and 1. These are final saved block counts,
not RNG draw counts or structure bounds. The separate chest block at local
`(7,0,5)` in subchunk 3 matches the saved supply chest, checking coordinate
index interpretation against an independently parsed block entity. No original
world was opened or modified; no raw blocks or world database are bundled.

The default structure-list builder `0x31c97f0` adds native type 7 (village),
then type 5 (linked stronghold), then other types including type 3 (mineshaft),
before type 9 (shipwreck). Type-5 factory `0x31d1df0` retains the village
reference at +0x188 and uses vtable `0x5248f58`; start factory `0x33de640`
reaches `0x33df170`, whose start vtable `0x5249018` has the shared traversal
`0x2e23a40` at slot 8. Stronghold piece IDs `SHSD/SHPR/SHCH/...` resolve to
placement functions in `0x33e14d0..0x33e9500`. Native type 3's start factory
`0x337f1e0` reaches the `MSRM/MSCO/MSCR/MSST` piece family. These paths make
strongholds and mineshafts concrete earlier-consumer candidates; final saved
blocks and stream checkpoints do not yet reconstruct their piece lists.

Stronghold stone selector `0x33df8d0..0x33df9b6` draws one float for boundary
cells, compares against float32 0.2/0.5/0.55, and draws nothing for interior
air. In the SHSD placement loop `0x33e1510..0x33e1596`, selector dispatch occurs
at `0x33e1565` **before** the block writer at `0x33e1581` receives generation
bounds. Its entire 5x11x5 box therefore makes 194 boundary draws once that piece
is processed, including boundary cells outside the write bounds. This is one
traced piece's stone-selection phase, not a universal piece cost: other pieces,
chest creation, rails/webs, optional decorations, overlap and traversal order
still require separate accounting. Counting only blocks saved in this chunk
would omit real draws and also confuse overwritten blocks with original calls.

The native-inspection tool previously treated each `.pdata` entry as a whole
function. That truncated this selector at `0x33df8e5`, omitting its draw and
branches. It now follows explicit x64 chained unwind metadata and joins only
contiguous fragments with the same chain owner. It keeps noncontiguous cold
ranges separate and does not merge unrelated functions merely because they
share unwind bytes. Four synthetic regressions cover alignment, multi-link
chains, shared unwind data, cold ranges and cyclic-chain rejection. The pinned
selector now resolves to `0x33df8d0..0x33df9b6`, and querying an address in its
second fragment resolves to the same range. These inspection-tool tests require
neither the game executable nor third-party Python packages:

```powershell
python -B tests/bedrock_native_probe_tests.py
```

### Population-seeding continuation, 2026-11-01

`getBedrockStructurePopulationSeedModel` now exposes the **initial shared
Overworld structure-population stream seed** for MCBE_1_18_30. It accepts a
64-bit world seed and signed chunk coordinates; only the low seed word affects
this stage. This boundary is now native-traced rather than a high-bit hypothesis.
It does not return an individual structure or chest seed, or predict earlier
structure consumption. Seed an independent `BedrockRandom` with its result.
All errors preserve output. Population seed zero is deterministic MT seed zero;
the saved-loot-seed entropy sentinel is a separate contract.

The getter at RVA `0x2b781b0..0x2b7822e` is slot `0x368` in the Level vtable
`0x5184740` and both inspected derived Level vtables `0x50fa798/0x5056b70`.
It reads the 64-bit seed property keyed by `0x4de6d70`, including a LevelData
override lookup. The saved `RandomSeed` reader at `0x2a4d1c5..0x2a4d238`
loads a Long and calls setter `0x2a4f150`, which writes that same property key.
The population caller moves EAX to EDX before MT initialization, discarding
the high 32 bits without folding them. The generator base constructor at
`0x2b29d44..0x2b29d53` obtains the Level pointer from dimension +0xc0 and stores
it at generator +0x10, closing the getter-to-population object path.

The earlier inspected `0x3248f70` path belongs to a different generator class.
The **default-world** path is now traced separately: generator selector
`0x31c92f0`, branch for saved Generator=1, constructs `0x335b2e0` with vtable
`0x5241e10`; slot 0x40 reaches `0x3245df0`. Its structure stage at
`0x3246961..0x32469d4` derives the same two odd coefficients and reseeds with
the sum of coordinate products XOR low32(worldSeed). It then traverses the
structure list at generator +0x48 via `0x3246a14 -> 0x2e1b080`, forwarding
the same RNG across entries **without a per-structure reseed**. This establishes
why other intersecting structures can alter shipwreck selection. The exact
contributors to the supply sample's 3061 earlier draws are still unresolved.

Tests compare 800 seed/coordinate combinations with independently seeded
`std::mt19937`, repeat each with changed upper seed bits, cover all coordinate
extremes and fixed NumPy intermediate-seed vectors, and check error contracts.
These are native-derived model checks, not 800 new game observations.

Sunken fitting at `0x33dda80..0x33de027` returns X/Z equal to the piece anchor
plus offsets `(0,0),(15,0),(15,15),(0,15)` for rotations 0..3. Y is a separate
terrain calculation, followed by the template-dependent sinking offset. The
new supply fixture uses the traced horizontal rule and a supplied/inferred Y;
the 3061-word offset is explicitly an observation, never a generic skip.

`tests/bedrock_native_probe.py` durably supports read-only PE pointer/call/RIP
xref inspection and objdump function ranges, checking the pinned executable
SHA256 first. Byte-pattern references are candidates requiring disassembly;
the tool never executes game code. No old TEMP probes are required to use it.

```powershell
python tests/bedrock_native_probe.py --exe "$game/Minecraft.Windows.exe" --pointers 0x5184aa8 --count 1
python tests/bedrock_native_probe.py --exe "$game/Minecraft.Windows.exe" --function 0x2b781b0 --objdump C:/msys64/mingw64/bin/objdump.exe
python tests/bedrock_native_probe.py --exe "$game/Minecraft.Windows.exe" --function 0x3245df0 --objdump C:/msys64/mingw64/bin/objdump.exe
```

Read-only native inspection found a more specific seeding sequence at RVAs
`0x3249260..0x32492c7`: seed MT from a getter's 32-bit return, take two raw
words, convert each to `(raw >> 1) | 1`, multiply the two coordinates, add the
products with 32-bit wraparound, then XOR the getter's return and reseed MT.
The same arithmetic appears at `0x307f395..0x307f3e8`. Getter dispatch is
virtual slot `0x368`; the getter and default path are resolved above.
The former path subsequently dispatches a structure list through
`0x32492fa -> 0x2e1b080 -> 0x2e1af80`. The remaining dispatch is now traced:
callback vtable `0x51a6e60`, slot 16, reaches `0x2e38770`, which calls the
start's slot 8. Shipwreck start vtable `0x5249070` resolves that slot to
`0x2e23a40`. It traverses intersecting pieces and calls slot 40; shipwreck
piece vtable `0x5248fb0` resolves that to `0x33dcd20`. This chain forwards the
external RNG without drawing or reseeding. Addresses refer to the pinned executable
hash above; no native execution or modification was used.

The traced use of the low world-seed word gives
coefficients `895547923,2141438069` for both captured worlds:

| Candidate chunk | Intermediate seed | Captured saved-seed match (zero-based word) |
| --- | --- | --- |
| `(-12,-9)` | `45253374` | map `1031213336` at 7 |
| `(-46,24)` | `1609374607` | map `665211772` at 5, treasure `1545921123` at 7 |
| `(-158,89)` | `1846776050` | supply `1152557260` at 3066; selection entry 3061 |

The old search omitted `(x*a + z*b) XOR seed`: it tested final addition and
XOR of both products separately. Final addition coincides for the second
sample but fails the first. Checking the first map chest's own chunk
`(-12,-10)` with the corrected formula finds no match in the first 16,384
words. These are finite stream searches, not proof of marker processing order.
The first stream's initial selection is rotation 2, native sunken index 17
(`swupsidedownfulldegraded`); that template can place its map chest at the
observed position with origin `(-177,34,-129)`. Neither that origin nor the
actual template was independently observed.

Reproduce without game assets or old TEMP scripts:

```powershell
python tests/bedrock_shipwreck_seed_probe.py
python tests/bedrock_shipwreck_seed_probe.py --chunk -12 -10 --target 1031213336
```

NumPy is diagnostic-only. The C suite checks the population seed and explicit
marker-entry states separately. The original two wrecks' prior word counts
now have a conditional native explanation: second world, two selection draws,
one wood draw, two provisional chest seeds, then map and treasure markers;
first world, two selection draws, one wood draw, three provisional chest seeds,
one rejected non-map marker, then map. The first rejected marker's identity
is not established (supply and treasure gates consume the same draw). These
sequences reproduce the three saved seeds with no arbitrary skip.

Marker extraction inserts transformed positions into an unordered container
at `0x2e37430` (hash helper `0xf1bb40`), and the shipwreck traverses its linked
order. The container's ordering is now modeled from explicit insertion input;
catalog/asset order must not be assumed to be native insertion order. Loader
insertion order and the actual placed-chest count need independent verification.
The additional supply sample at word 3066 also requires tracing earlier stream
use before the shipwreck stages; the short sequences are not universal.
Additional chunks, earlier shared-stream consumers, loader marker insertion
and placement filtering must be traced before adding a
world-to-chest API.

1. Validate more independently saved/opened treasure seeds, including sparse
   and overfull inventories; the first complete inventory now matches.
2. Verify further map/treasure inventories and the first supply inventory in game;
   establish the thread-local enchantment
   stream and implement armor, exploration-map target search and map NBT.
3. Establish native world-to-variant/rotation/height and chest-seed streams.
4. Validate multiple shipwreck shapes, rotations, negative coordinates and both
   beached/sunken cases before claiming end-to-end world-seed prediction.
