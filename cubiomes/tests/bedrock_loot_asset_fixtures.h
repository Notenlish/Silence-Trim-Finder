/* External 1.18.30 asset metadata, not game loot-generation fixtures.
 * shipwreck.json: SHA256 ecd31113fa81adb02ba7fa8fb8ad44dcfd054d7f62a221dd0fab4bd09bc06867
 * shipwrecksupply.json: SHA256 5d239ffccf95a0a2b2f39c5ce89f769535402d14bb199e1ec979c37ec72a7970
 * shipwrecktreasure.json: SHA256 95a6849f1217fbfacf0e55b14450442a74c1a37246458d6cf1a5b8e6c69df577
 */
static const struct { int type,pool,min,max,weight,entries; } lootPoolFixtures[] = {
{0,0,1,1,1,1},
{0,1,3,3,38,6},
{1,0,3,10,84,17},
{2,0,3,6,150,5},
{2,1,2,5,80,3},
};
static const struct { int type,pool,entry; const char *item; int weight,minCount,maxCount,minData,maxData; uint32_t functions; const char *destination; } lootEntryFixtures[] = {
{0,0,0,"minecraft:map",1,1,1,0,0,16,"buriedtreasure"},
{0,1,0,"minecraft:compass",1,1,1,0,0,0,NULL},
{0,1,1,"minecraft:map",1,1,1,0,0,0,NULL},
{0,1,2,"minecraft:clock",1,1,1,0,0,0,NULL},
{0,1,3,"minecraft:paper",20,1,10,0,0,1,NULL},
{0,1,4,"minecraft:feather",10,1,5,0,0,1,NULL},
{0,1,5,"minecraft:book",5,1,5,0,0,1,NULL},
{1,0,0,"minecraft:paper",8,1,12,0,0,1,NULL},
{1,0,1,"minecraft:potato",7,2,6,0,0,1,NULL},
{1,0,2,"minecraft:moss_block",7,1,4,0,0,1,NULL},
{1,0,3,"minecraft:poisonous_potato",7,2,6,0,0,1,NULL},
{1,0,4,"minecraft:carrot",7,4,8,0,0,1,NULL},
{1,0,5,"minecraft:wheat",7,8,21,0,0,1,NULL},
{1,0,6,"minecraft:coal",6,2,8,0,0,1,NULL},
{1,0,7,"minecraft:rotten_flesh",5,5,24,0,0,1,NULL},
{1,0,8,"minecraft:bamboo",2,1,3,0,0,1,NULL},
{1,0,9,"minecraft:pumpkin",2,1,3,0,0,1,NULL},
{1,0,10,"minecraft:gunpowder",3,1,5,0,0,1,NULL},
{1,0,11,"minecraft:tnt",1,1,2,0,0,1,NULL},
{1,0,12,"minecraft:leather_helmet",3,1,1,0,0,8,NULL},
{1,0,13,"minecraft:leather_chestplate",3,1,1,0,0,8,NULL},
{1,0,14,"minecraft:leather_leggings",3,1,1,0,0,8,NULL},
{1,0,15,"minecraft:leather_boots",3,1,1,0,0,8,NULL},
{1,0,16,"minecraft:suspicious_stew",10,1,1,0,6,4,NULL},
{2,0,0,"minecraft:iron_ingot",90,1,5,0,0,1,NULL},
{2,0,1,"minecraft:gold_ingot",10,1,5,0,0,1,NULL},
{2,0,2,"minecraft:emerald",40,1,5,0,0,1,NULL},
{2,0,3,"minecraft:diamond",5,1,1,0,0,0,NULL},
{2,0,4,"minecraft:experience_bottle",5,1,1,0,0,0,NULL},
{2,1,0,"minecraft:iron_nugget",50,1,10,0,0,1,NULL},
{2,1,1,"minecraft:gold_nugget",10,1,10,0,0,1,NULL},
{2,1,2,"minecraft:dye",20,1,10,4,4,3,NULL},
};
