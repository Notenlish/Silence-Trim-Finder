/* Read-only closed-world snapshots, 2026-11-01, lastOpenedWithVersion
 * [1,18,30,4,0], experiments_ever_used=0. Current manifest/live tables and WAL
 * were inspected in TEMP copies, not opened with a database writer.
 * These chests had empty Items and a saved Int LootTableSeed: UNOPENED loot.
 * Seeds/positions/table IDs are game data; generated contents are NOT yet
 * observed. No world-to-chest seed formula or template-selection order implied.
 */
static const struct {
    uint64_t worldSeed;
    Pos3 chest;
    int tableType;
    uint32_t lootSeed;
} shipwreckChestObservations[] = {
    {UINT64_C(1),{-180,39,-146},BEDROCK_SHIPWRECK_MAP,UINT32_C(1031213336)},
    {UINT64_C(4294967297),{-727,48,389},BEDROCK_SHIPWRECK_MAP,UINT32_C(665211772)},
    {UINT64_C(4294967297),{-733,50,390},BEDROCK_SHIPWRECK_TREASURE,UINT32_C(1545921123)},
    /* Additional unopened chest found by scanning the same immutable seed-1
     * snapshot. Items=[], seed tag Int, manifest sequence 103644, chunk key
     * 62ffffff5900000031. Exact block-entity NBT SHA256:
     * b4ca86fbf93dc6f6b4b64952a6683a2a38cc2d7053018f75a18a9bada874e516.
     * No opened inventory or manual structure observation is implied. */
    {UINT64_C(1),{-2521,48,1429},BEDROCK_SHIPWRECK_SUPPLY,UINT32_C(1152557260)},
};
