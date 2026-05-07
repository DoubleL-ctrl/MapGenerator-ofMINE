#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include "render.h"
#include "../core/core.h"

static TileRenderer* global_renderer = NULL;
static bool layer_visible[LAYER_COUNT];
static float layer_opacity[LAYER_COUNT];

bool render_init(u32 tile_size) {
    core_log("INFO", "Initializing render subsystem with tile size: %u", tile_size);

    global_renderer = core_alloc(sizeof(TileRenderer));
    memset(global_renderer, 0, sizeof(TileRenderer));

    global_renderer->tile_size = tile_size;
    global_renderer->cache_width = 16;
    global_renderer->cache_height = 16;
    global_renderer->tile_count = global_renderer->cache_width * global_renderer->cache_height;
    global_renderer->tiles = core_alloc(global_renderer->tile_count * sizeof(TileCache));
    memset(global_renderer->tiles, 0, global_renderer->tile_count * sizeof(TileCache));

    for (int i = 0; i < LAYER_COUNT; i++) {
        layer_visible[i] = true;
        layer_opacity[i] = 1.0f;
    }

    core_log("INFO", "Render subsystem initialized");
    return true;
}

void render_shutdown(void) {
    if (global_renderer) {
        for (u32 i = 0; i < global_renderer->tile_count; i++) {
            if (global_renderer->tiles[i].texture) {
                SDL_DestroyTexture(global_renderer->tiles[i].texture);
            }
        }
        core_free(global_renderer->tiles);
        core_free(global_renderer);
        global_renderer = NULL;
    }

    core_log("INFO", "Render subsystem shutdown");
}

Viewport* render_create_viewport(u32 width, u32 height) {
    Viewport* vp = core_alloc(sizeof(Viewport));
    vp->x = 0;
    vp->y = 0;
    vp->width = width;
    vp->height = height;
    vp->zoom = 1.0f;
    vp->pan_x = 0.0f;
    vp->pan_y = 0.0f;
    return vp;
}

void render_destroy_viewport(Viewport* vp) {
    if (vp) {
        core_free(vp);
    }
}

void render_set_viewport(Viewport* vp) {
    (void)vp;
}

void render_zoom(float delta) {
    (void)delta;
}

void render_pan(float dx, float dy) {
    (void)dx;
    (void)dy;
}

void render_center_on(u32 x, u32 y) {
    (void)x;
    (void)y;
}

void render_tile(TileRenderer* renderer, u32 tile_x, u32 tile_y, World* world) {
    (void)renderer;
    (void)tile_x;
    (void)tile_y;
    (void)world;
}

static u8 biome_to_r(BiomeType biome) {
    switch (biome) {
        case BIOME_OCEAN: return 30;
        case BIOME_PLAINS: return 120;
        case BIOME_FOREST: return 50;
        case BIOME_TAIGA: return 80;
        case BIOME_DESERT: return 220;
        case BIOME_TUNDRA: return 200;
        case BIOME_HILLS: return 100;
        case BIOME_MOUNTAINS: return 140;
        case BIOME_JUNGLE: return 40;
        case BIOME_SWAMP: return 80;
        case BIOME_RAINFOREST: return 30;
        case BIOME_STEPPE: return 160;
        default: return 100;
    }
}

static u8 biome_to_g(BiomeType biome) {
    switch (biome) {
        case BIOME_OCEAN: return 90;
        case BIOME_PLAINS: return 180;
        case BIOME_FOREST: return 120;
        case BIOME_TAIGA: return 100;
        case BIOME_DESERT: return 200;
        case BIOME_TUNDRA: return 210;
        case BIOME_HILLS: return 150;
        case BIOME_MOUNTAINS: return 140;
        case BIOME_JUNGLE: return 100;
        case BIOME_SWAMP: return 100;
        case BIOME_RAINFOREST: return 90;
        case BIOME_STEPPE: return 150;
        default: return 100;
    }
}

static u8 biome_to_b(BiomeType biome) {
    switch (biome) {
        case BIOME_OCEAN: return 150;
        case BIOME_PLAINS: return 80;
        case BIOME_FOREST: return 50;
        case BIOME_TAIGA: return 80;
        case BIOME_DESERT: return 140;
        case BIOME_TUNDRA: return 220;
        case BIOME_HILLS: return 70;
        case BIOME_MOUNTAINS: return 140;
        case BIOME_JUNGLE: return 40;
        case BIOME_SWAMP: return 60;
        case BIOME_RAINFOREST: return 40;
        case BIOME_STEPPE: return 100;
        default: return 100;
    }
}

void render_world(World* world, SDL_Renderer* sdl_renderer, Viewport* vp) {
    if (!world || !sdl_renderer || !vp) return;

    u32 map_width = world->config.generation.dimensions.width;
    u32 map_height = world->config.generation.dimensions.height;

    u32 render_width = map_width;
    u32 render_height = map_height;

    if (render_width > 1000) render_width = 1000;
    if (render_height > 1000) render_height = 1000;

    f32 scale_x = (f32)vp->width / (f32)render_width;
    f32 scale_y = (f32)vp->height / (f32)render_height;
    f32 scale = (scale_x < scale_y) ? scale_x : scale_y;

    u32 tile_step = 5;
    if (scale < 0.5f) tile_step = 20;
    if (scale < 0.2f) tile_step = 50;
    if (scale > 2.0f) tile_step = 1;

    for (u32 y = 0; y < map_height; y += tile_step) {
        for (u32 x = 0; x < map_width; x += tile_step) {
            u32 idx = y * map_width + x;
            if (idx >= world->tile_count) continue;

            Tile* tile = &world->tiles[idx];

            if (!layer_visible[LAYER_TERRAIN]) continue;

            u8 r = biome_to_r(tile->biome);
            u8 g = biome_to_g(tile->biome);
            u8 b = biome_to_b(tile->biome);

            if (layer_opacity[LAYER_TERRAIN] < 1.0f) {
                r = (u8)(r * layer_opacity[LAYER_TERRAIN]);
                g = (u8)(g * layer_opacity[LAYER_TERRAIN]);
                b = (u8)(b * layer_opacity[LAYER_TERRAIN]);
            }

            SDL_SetRenderDrawColor(sdl_renderer, r, g, b, 255);

            f32 draw_x = vp->pan_x + (f32)x * scale;
            f32 draw_y = vp->pan_y + (f32)y * scale;
            f32 draw_w = scale * tile_step;
            f32 draw_h = scale * tile_step;

            SDL_Rect rect = {
                (int)draw_x,
                (int)draw_y,
                (int)draw_w + 1,
                (int)draw_h + 1
            };

            SDL_RenderFillRect(sdl_renderer, &rect);
        }
    }
}

void render_tile_to_texture(SDL_Renderer* renderer, TileCache* tile, World* world) {
    (void)renderer;
    (void)tile;
    (void)world;
}

void render_set_layer_visibility(MapLayer layer, bool visible) {
    if (layer >= 0 && layer < LAYER_COUNT) {
        layer_visible[layer] = visible;
    }
}

void render_set_layer_opacity(MapLayer layer, float opacity) {
    if (layer >= 0 && layer < LAYER_COUNT) {
        if (opacity < 0.0f) opacity = 0.0f;
        if (opacity > 1.0f) opacity = 1.0f;
        layer_opacity[layer] = opacity;
    }
}
