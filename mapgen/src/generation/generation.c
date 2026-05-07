#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../core/core.h"
#include "generation.h"
#include "../names/names.h"

typedef struct World World;

static void (*progress_callback)(const char* stage, float progress) = NULL;

void generation_set_progress_callback(void (*callback)(const char* stage, float progress)) {
    progress_callback = callback;
}

static void report_progress(const char* stage, float progress) {
    if (progress_callback) {
        progress_callback(stage, progress);
    }
}

void generation_generate_geography(World* world) {
    report_progress("Geography", 0.0f);

    if (!world || !world->tiles) return;

    u32 width = world->config.generation.dimensions.width;
    u32 height = world->config.generation.dimensions.height;
    u32 continent_count = world->config.generation.continent_count;
    u32 ocean_level = world->config.generation.ocean_level;

    core_log("INFO", "Generating geography: %u continents, %ux%u tiles",
             continent_count, width, height);

    f32 center_x = width / 2.0f;
    f32 center_y = height / 2.0f;
    f32 max_dist = (width < height) ? width : height;
    max_dist = max_dist / 2.0f * 0.7f;

    for (u32 y = 0; y < height; y++) {
        for (u32 x = 0; x < width; x++) {
            u32 idx = y * width + x;
            Tile* tile = &world->tiles[idx];

            f32 dx = (f32)x - center_x;
            f32 dy = (f32)y - center_y;
            f32 dist = sqrtf(dx * dx + dy * dy);

            f32 noise_val = core_noise2d((f32)x * 0.01f, (f32)y * 0.01f);
            f32 noise_val2 = core_noise2d((f32)x * 0.005f, (f32)y * 0.005f);
            f32 combined_noise = (noise_val + noise_val2 * 0.5f) / 1.5f;

            f32 normalized_dist = dist / max_dist;
            f32 elevation = 1.0f - normalized_dist;
            elevation = elevation * 0.7f + combined_noise * 0.3f;

            if (elevation < 0.0f) elevation = 0.0f;
            if (elevation > 1.0f) elevation = 1.0f;

            tile->elevation = elevation;
            tile->x = x;
            tile->y = y;
        }

        if (y % 100 == 0) {
            report_progress("Geography", (f32)y / (f32)height);
        }
    }

    for (u32 i = 0; i < continent_count; i++) {
        world->continents = core_realloc(world->continents, (world->continent_count + 1) * sizeof(Continent));
        Continent* cont = &world->continents[world->continent_count];
        cont->id = world->continent_count;
        cont->parent_id = 0;
        cont->depth = 0;

        f32 angle = (f32)i * 6.28318f / (f32)continent_count;
        f32 radius = (max_dist * 0.3f) + core_randf() * (max_dist * 0.4f);
        cont->center_x = center_x + cosf(angle) * radius;
        cont->center_y = center_y + sinf(angle) * radius;

        snprintf(cont->name, MAX_NAME_LENGTH, "Continent %d", i + 1);
        world->continent_count++;
    }

    report_progress("Geography", 1.0f);
    core_log("INFO", "Geography generation complete");
}

void generation_generate_hydrology(World* world) {
    report_progress("Hydrology", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating hydrology...");

    u32 width = world->config.generation.dimensions.width;
    u32 height = world->config.generation.dimensions.height;

    u32 lake_count = (u32)(core_randf() * 20) + 10;
    for (u32 i = 0; i < lake_count; i++) {
        world->settlements = core_realloc(world->settlements, (world->settlement_count + 1) * sizeof(Settlement));
    }

    report_progress("Hydrology", 1.0f);
    core_log("INFO", "Hydrology generation complete");
}

void generation_generate_biomes(World* world) {
    report_progress("Biomes", 0.0f);

    if (!world || !world->tiles) return;

    core_log("INFO", "Generating biomes...");

    u32 width = world->config.generation.dimensions.width;
    u32 height = world->config.generation.dimensions.height;

    for (u32 y = 0; y < height; y++) {
        for (u32 x = 0; x < width; x++) {
            u32 idx = y * width + x;
            Tile* tile = &world->tiles[idx];

            if (tile->elevation < 0.3f) {
                tile->biome = BIOME_OCEAN;
            } else if (tile->elevation < 0.35f) {
                tile->biome = BIOME_SWAMP;
            } else if (tile->elevation < 0.5f) {
                f32 hum = core_noise2d((f32)x * 0.02f + 100, (f32)y * 0.02f + 100);
                if (hum > 0.3f) {
                    tile->biome = BIOME_FOREST;
                } else if (hum < -0.3f) {
                    tile->biome = BIOME_DESERT;
                } else {
                    tile->biome = BIOME_PLAINS;
                }
            } else if (tile->elevation < 0.7f) {
                f32 hum = core_noise2d((f32)x * 0.02f + 200, (f32)y * 0.02f + 200);
                if (hum > 0.0f) {
                    tile->biome = BIOME_TAIGA;
                } else {
                    tile->biome = BIOME_STEPPE;
                }
            } else if (tile->elevation < 0.85f) {
                tile->biome = BIOME_HILLS;
            } else {
                tile->biome = BIOME_MOUNTAINS;
            }

            tile->humidity = core_noise2d((f32)x * 0.01f, (f32)y * 0.01f);
            tile->temperature = 1.0f - (tile->elevation * 0.5f) - (tile->humidity * 0.2f);
        }

        if (y % 100 == 0) {
            report_progress("Biomes", (f32)y / (f32)height);
        }
    }

    report_progress("Biomes", 1.0f);
    core_log("INFO", "Biomes generation complete");
}

void generation_generate_political(World* world) {
    report_progress("Political", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating political divisions...");

    u32 complexity = world->config.generation.political_complexity;
    u32 country_count = (complexity / 10) + 5;

    for (u32 i = 0; i < country_count; i++) {
        world->countries = core_realloc(world->countries, (world->country_count + 1) * sizeof(Country));
        Country* country = &world->countries[world->country_count];

        country->id = world->country_count;
        country->continent_id = 0;
        country->parent_id = 0;

        char* generated_name = names_generate_country_name();
        snprintf(country->name, MAX_NAME_LENGTH, "%s", generated_name);
        core_free(generated_name);

        world->country_count++;

        if (i % 10 == 0) {
            report_progress("Political", (f32)i / (f32)country_count);
        }
    }

    report_progress("Political", 1.0f);
    core_log("INFO", "Political generation complete: %u countries", world->country_count);
}

void generation_generate_settlements(World* world) {
    report_progress("Settlements", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating settlements...");

    u32 density = world->config.generation.settlement_density;
    u32 settlement_count = (density / 10) + 50;

    for (u32 i = 0; i < settlement_count; i++) {
        world->settlements = core_realloc(world->settlements, (world->settlement_count + 1) * sizeof(Settlement));
        Settlement* settlement = &world->settlements[world->settlement_count];

        settlement->id = world->settlement_count;
        settlement->country_id = (world->country_count > 0) ? (core_rand() % world->country_count) : 0;
        settlement->is_capital = false;
        settlement->is_port = false;
        settlement->population = (core_rand() % 10000) + 100;

        if (i < world->country_count) {
            settlement->is_capital = true;
            settlement->population = (core_rand() % 100000) + 50000;
        }

        char* generated_name = names_generate_settlement_name(settlement->is_capital ? 3 : 2);
        snprintf(settlement->name, MAX_NAME_LENGTH, "%s", generated_name);
        core_free(generated_name);

        world->settlement_count++;

        if (i % 50 == 0) {
            report_progress("Settlements", (f32)i / (f32)settlement_count);
        }
    }

    report_progress("Settlements", 1.0f);
    core_log("INFO", "Settlements generation complete: %u settlements", world->settlement_count);
}

void generation_generate_religion(World* world) {
    report_progress("Religion", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating religions...");

    const char* religion_templates[] = {
        "Faith of the Light",
        "Old Gods",
        "The Three",
        "Way of the Ancestors",
        "Sacred Order",
        "Divine Covenant",
        "Spirits of Nature",
        "The Burning One"
    };

    u32 religion_count = 8;
    for (u32 i = 0; i < religion_count; i++) {
        world->religions = core_realloc(world->religions, (world->religion_count + 1) * sizeof(Religion));
        Religion* religion = &world->religions[world->religion_count];

        religion->id = world->religion_count;
        religion->type = (ReligionType)(core_rand() % RELIGION_MYSTICAL);
        religion->parent_id = 0;

        snprintf(religion->name, MAX_NAME_LENGTH, "%s", religion_templates[i]);

        world->religion_count++;
    }

    report_progress("Religion", 1.0f);
    core_log("INFO", "Religion generation complete: %u religions", world->religion_count);
}

void generation_generate_cultures(World* world) {
    report_progress("Cultures", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating cultures...");

    const char* culture_templates[] = {
        "Northern",
        "Southern",
        "Eastern",
        "Western",
        "Highland",
        "Coastal",
        "Desert",
        "Forest",
        "Mountain",
        "Plains"
    };

    u32 culture_count = 10;
    for (u32 i = 0; i < culture_count; i++) {
        world->cultures = core_realloc(world->cultures, (world->culture_count + 1) * sizeof(Culture));
        Culture* culture = &world->cultures[world->culture_count];

        culture->id = world->culture_count;
        culture->parent_id = 0;
        culture->depth = 0;
        culture->country_id = (world->country_count > 0) ? i % world->country_count : 0;

        snprintf(culture->name, MAX_NAME_LENGTH, "%s Culture", culture_templates[i]);

        world->culture_count++;
    }

    report_progress("Cultures", 1.0f);
    core_log("INFO", "Cultures generation complete: %u cultures", world->culture_count);
}

void generation_generate_fantasy(World* world) {
    report_progress("Fantasy", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating fantasy elements...");

    const char* fantasy_names[] = {
        "Ancient Ruins",
        "Mystical Anomaly",
        "Dragon's Lair",
        "Magical Spring",
        "Forbidden Cave",
        "Haunted Tower",
        "Cursed Land",
        "Portal Nexus"
    };

    u32 element_count = 20;
    for (u32 i = 0; i < element_count; i++) {
        world->fantasy_elements = core_realloc(world->fantasy_elements, (world->fantasy_count + 1) * sizeof(FantasyElement));
        FantasyElement* element = &world->fantasy_elements[world->fantasy_count];

        element->id = world->fantasy_count;
        element->type = (FantasyType)(core_rand() % FANTASY_DUNGEON);
        element->power_level = (core_rand() % 100) + 1;

        snprintf(element->name, MAX_NAME_LENGTH, "%s #%u", fantasy_names[core_rand() % 8], i + 1);
        snprintf(element->description, MAX_STRING_LENGTH, "A mysterious location shrouded in legend and mystery.");

        world->fantasy_count++;
    }

    report_progress("Fantasy", 1.0f);
    core_log("INFO", "Fantasy generation complete: %u elements", world->fantasy_count);
}

void generation_generate_history(World* world) {
    report_progress("History", 0.0f);

    if (!world) return;

    core_log("INFO", "Generating historical events...");

    const char* event_templates[] = {
        "The Great War",
        "Foundation of Kingdom",
        "Plague of Darkness",
        "Age of Exploration",
        "Rise of Empire",
        "The Great Famine",
        "Battle of Legends",
        "Discovery of Magic",
        "The Long Winter",
        "Unification Ceremony"
    };

    const char* hero_titles[] = {
        "the Brave",
        "the Wise",
        "the Conqueror",
        "the Builder",
        "the Prophet",
        "the Defender",
        "the Explorer",
        "the Legendary"
    };

    u32 event_count = 50;
    for (u32 i = 0; i < event_count; i++) {
        world->events = core_realloc(world->events, (world->event_count + 1) * sizeof(HistoricalEvent));
        HistoricalEvent* event = &world->events[world->event_count];

        event->id = world->event_count;
        event->parent_id = 0;
        event->start_year = (core_rand() % 1000);
        event->end_year = event->start_year + (core_rand() % 100);
        event->country_id = (world->country_count > 0) ? (core_rand() % world->country_count) : 0;
        event->religion_id = (world->religion_count > 0) ? (core_rand() % world->religion_count) : 0;
        event->settlement_id = (world->settlement_count > 0) ? (core_rand() % world->settlement_count) : 0;

        snprintf(event->name, MAX_NAME_LENGTH, "%s", event_templates[core_rand() % 10]);
        snprintf(event->description, MAX_STRING_LENGTH, "A significant event that shaped the history of the realm.");

        world->event_count++;

        if (core_randf() > 0.7f) {
            world->heroes = core_realloc(world->heroes, (world->hero_count + 1) * sizeof(Hero));
            Hero* hero = &world->heroes[world->hero_count];

            hero->id = world->hero_count;
            hero->country_id = event->country_id;
            hero->religion_id = event->religion_id;
            hero->birth_year = event->start_year - (core_rand() % 50);
            hero->death_year = event->start_year + (core_rand() % 80);
            hero->is_mythical = (core_randf() > 0.8f);

            char* hero_name = names_generate_hero_name();
            snprintf(hero->name, MAX_NAME_LENGTH, "%s %s", hero_name, hero_titles[core_rand() % 8]);
            core_free(hero_name);

            snprintf(hero->deeds, MAX_STRING_LENGTH, "A legendary figure known for their actions during %s.", event->name);

            world->hero_count++;
        }

        if (i % 10 == 0) {
            report_progress("History", (f32)i / (f32)event_count);
        }
    }

    report_progress("History", 1.0f);
    core_log("INFO", "History generation complete: %u events, %u heroes", world->event_count, world->hero_count);
}

void generation_simulate_year(World* world) {
    if (!world) return;

    if (core_randf() > 0.95f) {
        world->events = core_realloc(world->events, (world->event_count + 1) * sizeof(HistoricalEvent));
        HistoricalEvent* event = &world->events[world->event_count];

        event->id = world->event_count;
        event->start_year = world->current_year;
        event->end_year = world->current_year + 1;
        event->country_id = (world->country_count > 0) ? (core_rand() % world->country_count) : 0;

        snprintf(event->name, MAX_NAME_LENGTH, "Event #%u", world->event_count);
        snprintf(event->description, MAX_STRING_LENGTH, "A new era dawns upon the world.");

        world->event_count++;
    }
}

GenerationStage* generation_get_stages(u32* count) {
    static GenerationStage stages[] = {
        {"Geography", 0.0f, false},
        {"Hydrology", 0.0f, false},
        {"Biomes", 0.0f, false},
        {"Political", 0.0f, false},
        {"Settlements", 0.0f, false},
        {"Religion", 0.0f, false},
        {"Cultures", 0.0f, false},
        {"Fantasy", 0.0f, false},
        {"History", 0.0f, false}
    };

    if (count) {
        *count = sizeof(stages) / sizeof(stages[0]);
    }

    return stages;
}
