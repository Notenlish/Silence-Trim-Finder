/* Game observation: 1.18.30.4, world seed 4294967297, chest (-727,48,389).
 * Before opening: shipwreck.json, Int LootTableSeed=665211772, Items=[].
 * User confirmed one treasure map, four books and eleven paper. Process was
 * closed before a fresh read-only snapshot supplied these slots. No LootTable
 * or LootTableSeed remains. Slots not listed are empty; WasPickedUp=0 for all.
 * The map tag has map_display_players=1 and map_uuid=-12884901843; the item
 * models deliberately do not generate world-owned map NBT.
 * Independently captured game data, NOT generated model expectations.
 */
static const struct { int slot; const char *item; int count,data; } openedMapSlots[] = {
    {3,"minecraft:paper",2,0},
    {4,"minecraft:book",1,0},
    {7,"minecraft:paper",1,0},
    {8,"minecraft:book",1,0},
    {11,"minecraft:paper",1,0},
    {12,"minecraft:filled_map",1,5},
    {15,"minecraft:paper",1,0},
    {16,"minecraft:paper",3,0},
    {19,"minecraft:paper",3,0},
    {20,"minecraft:book",1,0},
    {22,"minecraft:book",1,0},
};
