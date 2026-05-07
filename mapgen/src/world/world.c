#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "world.h"
#include "world_internal.h"
#include "../core/core.h"
#include "../generation/generation.h"

bool world_init(void) {
    core_log("INFO", "Initializing world subsystem");
    return true;
}

void world_shutdown(void) {
    core_log("INFO", "Shutting down world subsystem");
}

World* world_create(ProjectConfig* config) {
    World* world = core_alloc(sizeof(World));
    if (!world) return NULL;

    memset(world, 0, sizeof(World));
    world->config = *config;
    world->seed = config->generation.seed;
    world->current_year = 0;

    core_srand(world->seed);

    u32 tile_count = config->generation.dimensions.width *
                     config->generation.dimensions.height;
    world->tiles = core_alloc(tile_count * sizeof(Tile));
    world->tile_count = tile_count;

    for (u32 i = 0; i < tile_count; i++) {
        world->tiles[i].id = i;
        world->tiles[i].biome = BIOME_OCEAN;
        world->tiles[i].elevation = 0.0f;
        world->tiles[i].humidity = 0.0f;
        world->tiles[i].temperature = 0.0f;
    }

    core_log("INFO", "World created: %ux%u tiles, seed: %u",
             config->generation.dimensions.width,
             config->generation.dimensions.height,
             world->seed);

    return world;
}

void world_destroy(World* world) {
    if (!world) return;

    if (world->tiles) core_free(world->tiles);
    if (world->continents) core_free(world->continents);
    if (world->countries) core_free(world->countries);
    if (world->settlements) core_free(world->settlements);
    if (world->religions) core_free(world->religions);
    if (world->cultures) core_free(world->cultures);
    if (world->heroes) core_free(world->heroes);
    if (world->events) core_free(world->events);
    if (world->fantasy_elements) core_free(world->fantasy_elements);

    core_free(world);
}

bool world_generate(World* world) {
    core_log("INFO", "Starting world generation...");

    generation_generate_geography(world);
    generation_generate_hydrology(world);
    generation_generate_biomes(world);
    generation_generate_political(world);
    generation_generate_settlements(world);
    generation_generate_religion(world);
    generation_generate_cultures(world);

    if (world->config.generation.generate_fantasy) {
        generation_generate_fantasy(world);
    }

    generation_generate_history(world);

    core_log("INFO", "World generation complete!");
    core_log("INFO", "  Continents: %u", world->continent_count);
    core_log("INFO", "  Countries: %u", world->country_count);
    core_log("INFO", "  Settlements: %u", world->settlement_count);
    core_log("INFO", "  Religions: %u", world->religion_count);
    core_log("INFO", "  Historical events: %u", world->event_count);

    return true;
}

void world_step(World* world, u32 years) {
    if (!world) return;

    core_log("INFO", "Simulating %u years of history...", years);

    for (u32 i = 0; i < years; i++) {
        world->current_year++;
        generation_simulate_year(world);
    }

    core_log("INFO", "Simulation complete. Year: %u", world->current_year);
}
