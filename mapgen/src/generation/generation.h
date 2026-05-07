#ifndef GENERATION_H
#define GENERATION_H

#include <stdbool.h>
#include "../include/entities.h"
#include "../include/world_types.h"
#include "../world/world_internal.h"

typedef struct {
    const char* name;
    float progress;
    bool completed;
} GenerationStage;

void generation_generate_geography(World* world);
void generation_generate_hydrology(World* world);
void generation_generate_biomes(World* world);
void generation_generate_political(World* world);
void generation_generate_settlements(World* world);
void generation_generate_religion(World* world);
void generation_generate_cultures(World* world);
void generation_generate_fantasy(World* world);
void generation_generate_history(World* world);

void generation_simulate_year(World* world);

GenerationStage* generation_get_stages(u32* count);
void generation_set_progress_callback(void (*callback)(const char* stage, float progress));

#endif
