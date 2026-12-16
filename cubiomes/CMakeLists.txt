cmake_minimum_required(VERSION 3.15)
project(cubiomes)

if (MSVC)
	message(FATAL_ERROR "MSVC is not supported for this project. Please use MinGW, UCRT64, Clang, or GCC.")
endif()

if (NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()
if (WIN32)
	set(CMAKE_C_FLAGS "-D_WIN32")
endif()

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O3 -DNDEBUG")
set(CMAKE_C_FLAGS_DEBUG "-O0 -g3 -DDEBUG")

set(HEADERS
	bedrock_noise.h
	bedrock_stronghold.h
	bedrock_mineshaft.h
	bedrock.h
	bedrock_ancient_city.h
	bedrock_rng.h
	bedrock_loot.h
	bedrock_shipwreck.h
	finders.h
	carver.h
	generator.h
	layers.h
	biomenoise.h
	biomes.h
	noise.h
	terrainnoise.h
	rng.h
	util.h
	quadbase.h
	xrms.h
	features/end_city.h
	features/fortress.h
	features/ore.h
	features/stronghold.h
	features/mineshaft.h
	jigsaw/jigsaw.h
	jigsaw/jigsaw_data.h
	jigsaw/jigsaw_1_16_1.h
	jigsaw/jigsaw_1_16_5.h
	jigsaw/jigsaw_1_18_2.h
	jigsaw/jigsaw_1_19_2.h
	jigsaw/jigsaw_1_19_4.h
	jigsaw/jigsaw_1_20_1.h
	jigsaw/jigsaw_1_20_6.h
	jigsaw/jigsaw_1_21_11.h
	jigsaw/jigsaw_1_21_4.h
	jigsaw/jigsaw_1_21_8.h
	loot/items.h
	loot/logging.h
	loot/loot_functions.h
	loot/loot_tables.h
	loot/loot_table_context.h
	loot/loot_table_parser.h
	loot/mc_loot.h
	loot/loot_tables/ancient_city_1_20.h
	loot/loot_tables/ancient_city_1_21_1.h
	loot/loot_tables/ancient_city_1_21_6.h
	loot/loot_tables/ancient_city_1_21_11.h
	loot/loot_tables/ancient_city_26_1.h
	loot/loot_tables/ancient_city_26_2.h
	loot/loot_tables/ancient_city_ice_box_1_21_11.h
	loot/loot_tables/ancient_city_ice_box_26_2.h
	loot/loot_tables/bastion_bridge_1_16_1.h
	loot/loot_tables/bastion_bridge_1_16_5.h
	loot/loot_tables/bastion_bridge_1_20.h
	loot/loot_tables/bastion_hoglin_stable_1_16_1.h
	loot/loot_tables/bastion_hoglin_stable_1_16_5.h
	loot/loot_tables/bastion_other_1_16_1.h
	loot/loot_tables/bastion_other_1_16_5.h
	loot/loot_tables/bastion_other_1_20.h
	loot/loot_tables/bastion_other_1_21_1.h
	loot/loot_tables/bastion_other_1_21_9.h
	loot/loot_tables/bastion_treasure_1_16_1.h
	loot/loot_tables/bastion_treasure_1_16_5.h
	loot/loot_tables/buried_treasure_1_13.h
	loot/loot_tables/buried_treasure_1_18.h
	loot/loot_tables/buried_treasure_1_21_11.h
	loot/loot_tables/desert_pyramid_1_13.h
	loot/loot_tables/desert_pyramid_1_20.h
	loot/loot_tables/desert_pyramid_1_21_6.h
	loot/loot_tables/desert_pyramid_1_21_9.h
	loot/loot_tables/desert_pyramid_1_21_11.h
	loot/loot_tables/end_city_treasure_1_13.h
	loot/loot_tables/end_city_treasure_1_20.h
	loot/loot_tables/end_city_treasure_1_21_9.h
	loot/loot_tables/end_city_treasure_1_21_11.h
	loot/loot_tables/igloo_chest_1_13.h
	loot/loot_tables/jungle_temple_1_13.h
	loot/loot_tables/jungle_temple_1_14.h
	loot/loot_tables/jungle_temple_1_20.h
	loot/loot_tables/jungle_temple_1_21_6.h
	loot/loot_tables/jungle_temple_1_21_9.h
	loot/loot_tables/jungle_temple_1_21_11.h
	loot/loot_tables/jungle_temple_dispenser_1_13.h
	loot/loot_tables/nether_bridge_1_13.h
	loot/loot_tables/nether_bridge_1_20.h
	loot/loot_tables/nether_bridge_1_21_9.h
	loot/loot_tables/pillager_outpost_1_14.h
	loot/loot_tables/pillager_outpost_1_19_2.h
	loot/loot_tables/pillager_outpost_1_20.h
	loot/loot_tables/pillager_outpost_1_21_11.h
	loot/loot_tables/ruined_portal_1_16_1.h
	loot/loot_tables/ruined_portal_1_21_5.h
	loot/loot_tables/shipwreck_map_1_13.h
	loot/loot_tables/shipwreck_map_1_18.h
	loot/loot_tables/shipwreck_map_1_20.h
	loot/loot_tables/shipwreck_map_1_21_11.h
	loot/loot_tables/shipwreck_supply_1_13.h
	loot/loot_tables/shipwreck_supply_1_14.h
	loot/loot_tables/shipwreck_supply_1_17.h
	loot/loot_tables/shipwreck_supply_1_20.h
	loot/loot_tables/shipwreck_supply_1_21_11.h
	loot/loot_tables/shipwreck_treasure_1_13.h
	loot/loot_tables/shipwreck_treasure_1_20.h
	loot/loot_tables/shipwreck_treasure_1_21_11.h
	loot/loot_tables/simple_dungeon_1_14.h
	loot/loot_tables/stronghold_corridor_1_13.h
	loot/loot_tables/stronghold_corridor_1_18.h
	loot/loot_tables/stronghold_corridor_1_20.h
	loot/loot_tables/stronghold_corridor_1_21_6.h
	loot/loot_tables/stronghold_corridor_1_21_9.h
	loot/loot_tables/stronghold_crossing_1_13.h
	loot/loot_tables/stronghold_library_1_13.h
	loot/loot_tables/stronghold_library_1_20.h
	loot/loot_tables/village_armorer_1_16_1.h
	loot/loot_tables/village_butcher_1_16_1.h
	loot/loot_tables/village_cartographer_1_16_1.h
	loot/loot_tables/village_desert_house_1_16_1.h
	loot/loot_tables/village_fisher_1_16_1.h
	loot/loot_tables/village_fletcher_1_16_1.h
	loot/loot_tables/village_mason_1_16_1.h
	loot/loot_tables/village_plains_house_1_16_1.h
	loot/loot_tables/village_savanna_house_1_16_1.h
	loot/loot_tables/village_shepherd_1_16_1.h
	loot/loot_tables/village_snowy_house_1_16_1.h
	loot/loot_tables/village_taiga_house_1_16_1.h
	loot/loot_tables/village_tannery_1_16_1.h
	loot/loot_tables/village_temple_1_16_1.h
	loot/loot_tables/village_toolsmith_1_16_1.h
	loot/loot_tables/village_weaponsmith_1_16_1.h
	loot/cjson/cJSON.h
)
set(SOURCES
	bedrock_noise.c
	bedrock_climate_sort.c
	bedrock_climate_tree.c
	bedrock_biome_table.c
	bedrock_stronghold.c
	bedrock_mineshaft.c
	bedrock_mineshaft_layout.c
	bedrock_ancient_city_jigsaw.c
	bedrock_ancient_city_search.c
	bedrock.c
	bedrock_rng.c
	bedrock_loot.c
	bedrock_shipwreck.c
	finders.c
	carver.c
	generator.c
	layers.c
	biomenoise.c
	biomes.c
	noise.c
	terrainnoise.c
	util.c
	quadbase.c
	xradv.c
	features/end_city.c
	features/fortress.c
	features/ore.c
	features/stronghold.c
	features/mineshaft.c
	features/dungeon.c
	jigsaw/jigsaw.c
	jigsaw/jigsaw_1_16_1.c
	jigsaw/jigsaw_1_16_5.c
	jigsaw/jigsaw_1_18_2.c
	jigsaw/jigsaw_1_19_2.c
	jigsaw/jigsaw_1_19_4.c
	jigsaw/jigsaw_1_20_1.c
	jigsaw/jigsaw_1_20_6.c
	jigsaw/jigsaw_1_21_11.c
	jigsaw/jigsaw_1_21_4.c
	jigsaw/jigsaw_1_21_8.c
	loot/items.c
	loot/loot_functions.c
	loot/loot_tables.c
	loot/loot_table_context.c
	loot/loot_table_parser.c
	loot/loot_tables/ancient_city_1_20.c
	loot/loot_tables/ancient_city_1_21_1.c
	loot/loot_tables/ancient_city_1_21_6.c
	loot/loot_tables/ancient_city_1_21_11.c
	loot/loot_tables/ancient_city_26_1.c
	loot/loot_tables/ancient_city_26_2.c
	loot/loot_tables/ancient_city_ice_box_1_21_11.c
	loot/loot_tables/ancient_city_ice_box_26_2.c
	loot/loot_tables/bastion_bridge_1_16_1.c
	loot/loot_tables/bastion_bridge_1_16_5.c
	loot/loot_tables/bastion_bridge_1_20.c
	loot/loot_tables/bastion_hoglin_stable_1_16_1.c
	loot/loot_tables/bastion_hoglin_stable_1_16_5.c
	loot/loot_tables/bastion_other_1_16_1.c
	loot/loot_tables/bastion_other_1_16_5.c
	loot/loot_tables/bastion_other_1_20.c
	loot/loot_tables/bastion_other_1_21_1.c
	loot/loot_tables/bastion_other_1_21_9.c
	loot/loot_tables/bastion_treasure_1_16_1.c
	loot/loot_tables/bastion_treasure_1_16_5.c
	loot/loot_tables/buried_treasure_1_13.c
	loot/loot_tables/buried_treasure_1_18.c
	loot/loot_tables/buried_treasure_1_21_11.c
	loot/loot_tables/desert_pyramid_1_13.c
	loot/loot_tables/desert_pyramid_1_20.c
	loot/loot_tables/desert_pyramid_1_21_6.c
	loot/loot_tables/desert_pyramid_1_21_9.c
	loot/loot_tables/desert_pyramid_1_21_11.c
	loot/loot_tables/end_city_treasure_1_13.c
	loot/loot_tables/end_city_treasure_1_20.c
	loot/loot_tables/end_city_treasure_1_21_9.c
	loot/loot_tables/end_city_treasure_1_21_11.c
	loot/loot_tables/igloo_chest_1_13.c
	loot/loot_tables/jungle_temple_1_13.c
	loot/loot_tables/jungle_temple_1_14.c
	loot/loot_tables/jungle_temple_1_20.c
	loot/loot_tables/jungle_temple_1_21_6.c
	loot/loot_tables/jungle_temple_1_21_9.c
	loot/loot_tables/jungle_temple_1_21_11.c
	loot/loot_tables/jungle_temple_dispenser_1_13.c
	loot/loot_tables/nether_bridge_1_13.c
	loot/loot_tables/nether_bridge_1_20.c
	loot/loot_tables/nether_bridge_1_21_9.c
	loot/loot_tables/pillager_outpost_1_14.c
	loot/loot_tables/pillager_outpost_1_19_2.c
	loot/loot_tables/pillager_outpost_1_20.c
	loot/loot_tables/pillager_outpost_1_21_11.c
	loot/loot_tables/ruined_portal_1_16_1.c
	loot/loot_tables/ruined_portal_1_21_5.c
	loot/loot_tables/shipwreck_map_1_13.c
	loot/loot_tables/shipwreck_map_1_18.c
	loot/loot_tables/shipwreck_map_1_20.c
	loot/loot_tables/shipwreck_map_1_21_11.c
	loot/loot_tables/shipwreck_supply_1_13.c
	loot/loot_tables/shipwreck_supply_1_14.c
	loot/loot_tables/shipwreck_supply_1_17.c
	loot/loot_tables/shipwreck_supply_1_20.c
	loot/loot_tables/shipwreck_supply_1_21_11.c
	loot/loot_tables/shipwreck_treasure_1_13.c
	loot/loot_tables/shipwreck_treasure_1_20.c
	loot/loot_tables/shipwreck_treasure_1_21_11.c
	loot/loot_tables/simple_dungeon_1_14.c
	loot/loot_tables/stronghold_corridor_1_13.c
	loot/loot_tables/stronghold_corridor_1_18.c
	loot/loot_tables/stronghold_corridor_1_20.c
	loot/loot_tables/stronghold_corridor_1_21_6.c
	loot/loot_tables/stronghold_corridor_1_21_9.c
	loot/loot_tables/stronghold_crossing_1_13.c
	loot/loot_tables/stronghold_library_1_13.c
	loot/loot_tables/stronghold_library_1_20.c
	loot/loot_tables/village_armorer_1_16_1.c
	loot/loot_tables/village_butcher_1_16_1.c
	loot/loot_tables/village_cartographer_1_16_1.c
	loot/loot_tables/village_desert_house_1_16_1.c
	loot/loot_tables/village_fisher_1_16_1.c
	loot/loot_tables/village_fletcher_1_16_1.c
	loot/loot_tables/village_mason_1_16_1.c
	loot/loot_tables/village_plains_house_1_16_1.c
	loot/loot_tables/village_savanna_house_1_16_1.c
	loot/loot_tables/village_shepherd_1_16_1.c
	loot/loot_tables/village_snowy_house_1_16_1.c
	loot/loot_tables/village_taiga_house_1_16_1.c
	loot/loot_tables/village_tannery_1_16_1.c
	loot/loot_tables/village_temple_1_16_1.c
	loot/loot_tables/village_toolsmith_1_16_1.c
	loot/loot_tables/village_weaponsmith_1_16_1.c
	loot/cjson/cJSON.c
)

add_library(objects OBJECT ${SOURCES})
set_property(TARGET objects PROPERTY POSITION_INDEPENDENT_CODE 1)

add_library(cubiomes SHARED $<TARGET_OBJECTS:objects>)
add_library(cubiomes_static STATIC $<TARGET_OBJECTS:objects>)

if (WIN32)
	set_target_properties(cubiomes PROPERTIES PREFIX "")
endif()

install(TARGETS cubiomes cubiomes_static DESTINATION lib)
install(FILES ${HEADERS} DESTINATION include)

option(CUBIOMES_BUILD_TESTS "Build automated API and worldgen tests" OFF)
if (CUBIOMES_BUILD_TESTS)
	enable_testing()
	add_executable(bedrock_climate_tree_build_tests tests/bedrock_climate_tree_build.c)
	add_executable(bedrock_biome_table_tests tests/bedrock_biome_table.c)
	add_executable(bedrock_blending_tests tests/bedrock_blending.c)
	target_include_directories(bedrock_blending_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_blending_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_native_blending COMMAND bedrock_blending_tests)
	target_include_directories(bedrock_biome_table_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_biome_table_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_native_biome_table COMMAND bedrock_biome_table_tests)
	target_include_directories(bedrock_climate_tree_build_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_climate_tree_build_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_climate_tree_build COMMAND bedrock_climate_tree_build_tests)
	add_executable(bedrock_climate_sort_tests tests/bedrock_climate_sort.c)
	target_include_directories(bedrock_climate_sort_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_climate_sort_tests PRIVATE m)
	add_test(NAME bedrock_climate_ordering COMMAND bedrock_climate_sort_tests)
	add_executable(bedrock_spline_tests tests/bedrock_spline.c)
	target_include_directories(bedrock_spline_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_spline_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_float_spline COMMAND bedrock_spline_tests)
	add_executable(bedrock_noise_tests tests/bedrock_noise.c)
	add_executable(bedrock_ancient_city_biome_compare tests/bedrock_ancient_city_biome_compare.c)
	target_include_directories(bedrock_ancient_city_biome_compare PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_ancient_city_biome_compare PRIVATE cubiomes_static m)
	target_include_directories(bedrock_noise_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_noise_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_float_noise COMMAND bedrock_noise_tests)
	add_executable(bedrock_village_height_tests tests/bedrock_village_height.c)
	target_include_directories(bedrock_village_height_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_village_height_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_village_height COMMAND bedrock_village_height_tests)
	add_executable(bedrock_stronghold_eligibility_tests tests/bedrock_stronghold_eligibility.c)
	target_include_directories(bedrock_stronghold_eligibility_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_stronghold_eligibility_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_stronghold_eligibility COMMAND bedrock_stronghold_eligibility_tests)
	add_executable(bedrock_stronghold_population_tests tests/bedrock_stronghold_population.c)
	target_include_directories(bedrock_stronghold_population_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_stronghold_population_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_stronghold_population COMMAND bedrock_stronghold_population_tests)
	add_executable(bedrock_stronghold_layout_tests tests/bedrock_stronghold_layout.c)
	target_include_directories(bedrock_stronghold_layout_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_stronghold_layout_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_stronghold_layout COMMAND bedrock_stronghold_layout_tests)
	add_executable(bedrock_mineshaft_tests tests/bedrock_mineshaft.c)
	target_include_directories(bedrock_mineshaft_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_mineshaft_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_mineshaft_stages COMMAND bedrock_mineshaft_tests)
	add_executable(version_api_tests tests/version_api.c)
	target_include_directories(version_api_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(version_api_tests PRIVATE cubiomes_static)
	if (NOT MSVC)
		target_link_libraries(version_api_tests PRIVATE m)
	endif()
	add_test(NAME version_api COMMAND version_api_tests)
	add_executable(bedrock_rng_tests tests/bedrock_rng.cpp)
	target_include_directories(bedrock_rng_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_rng_tests PRIVATE cubiomes_static)
	set_property(TARGET bedrock_rng_tests PROPERTY CXX_STANDARD 11)
	add_test(NAME bedrock_rng COMMAND bedrock_rng_tests)
	add_executable(bedrock_candidate_tests tests/bedrock_candidates.c)
	target_include_directories(bedrock_candidate_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_candidate_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_candidates COMMAND bedrock_candidate_tests)
	add_executable(bedrock_game_tests tests/bedrock_game.c)
	target_include_directories(bedrock_game_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_game_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_game_observations COMMAND bedrock_game_tests)
	add_executable(bedrock_biome_tests tests/bedrock_biomes.c)
	target_include_directories(bedrock_biome_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_biome_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_biomes COMMAND bedrock_biome_tests)
	add_executable(bedrock_viability_tests tests/bedrock_viability.c)
	target_include_directories(bedrock_viability_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_viability_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_viability COMMAND bedrock_viability_tests)
	add_executable(bedrock_terrain_tests tests/bedrock_terrain.c)
	target_include_directories(bedrock_terrain_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_terrain_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_terrain_estimates COMMAND bedrock_terrain_tests)
	add_executable(bedrock_nether_tests tests/bedrock_nether.c)
	target_include_directories(bedrock_nether_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_nether_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_nether COMMAND bedrock_nether_tests)
	add_executable(bedrock_end_tests tests/bedrock_end.c)
	target_include_directories(bedrock_end_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_end_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_end COMMAND bedrock_end_tests)
	add_executable(bedrock_stronghold_tests tests/bedrock_strongholds.c)
	target_include_directories(bedrock_stronghold_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_stronghold_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_strongholds COMMAND bedrock_stronghold_tests)
	add_executable(bedrock_stronghold_area_tests tests/bedrock_stronghold_area.c)
	target_include_directories(bedrock_stronghold_area_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_stronghold_area_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_stronghold_areas COMMAND bedrock_stronghold_area_tests)
	add_executable(bedrock_nearest_stronghold_tests tests/bedrock_nearest_stronghold.c)
	target_include_directories(bedrock_nearest_stronghold_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_nearest_stronghold_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_nearest_stronghold COMMAND bedrock_nearest_stronghold_tests)
	add_executable(bedrock_coarse_tests tests/bedrock_coarse.c)
	target_include_directories(bedrock_coarse_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_coarse_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_coarse_biomes COMMAND bedrock_coarse_tests)
	add_executable(bedrock_loot_tests tests/bedrock_loot.c)
	target_include_directories(bedrock_loot_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_loot_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_shipwreck_loot COMMAND bedrock_loot_tests)
	add_executable(bedrock_shipwreck_tests tests/bedrock_shipwreck.c)
	target_include_directories(bedrock_shipwreck_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_shipwreck_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_shipwreck_templates COMMAND bedrock_shipwreck_tests)
	add_executable(bedrock_ancient_city_search_tests tests/bedrock_ancient_city_search.c)
	target_include_directories(bedrock_ancient_city_search_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_link_libraries(bedrock_ancient_city_search_tests PRIVATE cubiomes_static m)
	add_test(NAME bedrock_ancient_city_search COMMAND bedrock_ancient_city_search_tests)
endif()

option(EXPORT_HEADERS "Export project headers" OFF)

if (EXPORT_HEADERS)
	string(JOIN "\n" HEADER_LIST ${HEADERS})
	file(WRITE "${CMAKE_BINARY_DIR}/headers.txt" "${HEADER_LIST}\n")
endif()
