#ifndef WORLD_TYPES_H
#define WORLD_TYPES_H

#include "../include/mapgenerator.h"

typedef struct {
    u32 width;
    u32 height;
    char aspect_ratio[32];
    f32 pixels_per_unit;
} MapDimensions;

typedef enum {
    LAYER_TERRAIN = 0,
    LAYER_HYDROLOGY,
    LAYER_BORDERS,
    LAYER_NAMES,
    LAYER_RELIGION,
    LAYER_CULTURE,
    LAYER_FANTASY,
    LAYER_COUNT
} MapLayer;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    bool visible;
    f32 opacity;
} LayerConfig;

typedef struct {
    u32 seed;
    MapDimensions dimensions;
    u32 continent_count;
    bool has_ocean;
    u32 ocean_level;
    u32 biome_detail;
    u32 political_complexity;
    u32 settlement_density;
    bool generate_fantasy;
} GenerationConfig;

typedef struct {
    u32 simulation_years;
    u32 event_frequency;
    u32 text_length;
    u32 war_frequency;
    u32 disaster_frequency;
    u32 migration_frequency;
} SimulationConfig;

typedef struct {
    u32 quality_preset;
    bool enable_lod;
    u32 lod_levels;
    u32 tile_size;
    u32 render_threads;
} RenderConfig;

typedef struct {
    u32 autosave_interval;
    bool autosave_enabled;
    char palette[64];
    char projects_dir[MAX_PATH_LENGTH];
} AppConfig;

typedef struct {
    GenerationConfig generation;
    SimulationConfig simulation;
    RenderConfig render;
    AppConfig app;
} ProjectConfig;

#endif
