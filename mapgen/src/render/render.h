#ifndef RENDER_H
#define RENDER_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include "../include/entities.h"
#include "../world/world_internal.h"

typedef struct {
    u32 x;
    u32 y;
    u32 width;
    u32 height;
    float zoom;
    float pan_x;
    float pan_y;
} Viewport;

typedef struct {
    u32 tile_x;
    u32 tile_y;
    u32 width;
    u32 height;
    SDL_Texture* texture;
    bool dirty;
} TileCache;

typedef struct {
    u32 tile_size;
    u32 cache_width;
    u32 cache_height;
    TileCache* tiles;
    u32 tile_count;
} TileRenderer;

bool render_init(u32 tile_size);
void render_shutdown(void);

Viewport* render_create_viewport(u32 width, u32 height);
void render_destroy_viewport(Viewport* vp);
void render_set_viewport(Viewport* vp);
void render_zoom(float delta);
void render_pan(float dx, float dy);
void render_center_on(u32 x, u32 y);

void render_tile(TileRenderer* renderer, u32 tile_x, u32 tile_y, World* world);
void render_world(World* world, SDL_Renderer* sdl_renderer, Viewport* vp);
void render_tile_to_texture(SDL_Renderer* renderer, TileCache* tile, World* world);

void render_set_layer_visibility(MapLayer layer, bool visible);
void render_set_layer_opacity(MapLayer layer, float opacity);

#endif
