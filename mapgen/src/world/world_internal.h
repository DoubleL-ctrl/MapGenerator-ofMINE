#ifndef WORLD_INTERNAL_H
#define WORLD_INTERNAL_H

#include "../include/entities.h"
#include "../include/world_types.h"

struct World {
    ProjectConfig config;
    u32 seed;
    u32 current_year;
    Tile* tiles;
    u32 tile_count;
    Continent* continents;
    u32 continent_count;
    Country* countries;
    u32 country_count;
    Settlement* settlements;
    u32 settlement_count;
    Religion* religions;
    u32 religion_count;
    Culture* cultures;
    u32 culture_count;
    Hero* heroes;
    u32 hero_count;
    HistoricalEvent* events;
    u32 event_count;
    FantasyElement* fantasy_elements;
    u32 fantasy_count;
};

typedef struct World World;

#endif
