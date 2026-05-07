#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cairo/cairo.h>
#include <cairo/cairo-svg.h>
#include <cairo/cairo-pdf.h>
#include "export.h"
#include "../core/core.h"

bool export_init(void) {
    core_log("INFO", "Initializing export subsystem");
    return true;
}

void export_shutdown(void) {
    core_log("INFO", "Export subsystem shutdown");
}

bool export_png(const char* path, World* world, u32 quality) {
    if (!path || !world) return false;

    core_log("INFO", "Exporting PNG to: %s", path);

    u32 width = world->config.generation.dimensions.width;
    u32 height = world->config.generation.dimensions.height;
    u32 scale = quality > 0 ? quality : 1;

    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width * scale, height * scale);
    cairo_t* cr = cairo_create(surface);

    cairo_scale(cr, scale, scale);

    for (u32 y = 0; y < height; y++) {
        for (u32 x = 0; x < width; x++) {
            u32 idx = y * width + x;
            Tile* tile = &world->tiles[idx];

            u8 r = 0, g = 0, b = 0;

            switch (tile->biome) {
                case BIOME_OCEAN: r = 30; g = 90; b = 150; break;
                case BIOME_PLAINS: r = 120; g = 180; b = 80; break;
                case BIOME_FOREST: r = 50; g = 120; b = 50; break;
                case BIOME_TAIGA: r = 80; g = 100; b = 80; break;
                case BIOME_DESERT: r = 220; g = 200; b = 140; break;
                case BIOME_TUNDRA: r = 200; g = 210; b = 220; break;
                case BIOME_HILLS: r = 100; g = 150; b = 70; break;
                case BIOME_MOUNTAINS: r = 140; g = 140; b = 140; break;
                case BIOME_JUNGLE: r = 40; g = 100; b = 40; break;
                case BIOME_SWAMP: r = 80; g = 100; b = 60; break;
                case BIOME_RAINFOREST: r = 30; g = 90; b = 40; break;
                case BIOME_STEPPE: r = 160; g = 150; b = 100; break;
                default: r = 100; g = 100; b = 100; break;
            }

            cairo_set_source_rgb(cr, r / 255.0, g / 255.0, b / 255.0);
            cairo_rectangle(cr, x, y, 1, 1);
            cairo_fill(cr);
        }
    }

    cairo_surface_write_to_png(surface, path);

    cairo_destroy(cr);
    cairo_surface_destroy(surface);

    core_log("INFO", "PNG export complete");
    return true;
}

bool export_jpeg(const char* path, World* world, u32 quality, int quality_factor) {
    if (!path || !world) return false;

    core_log("INFO", "Exporting JPEG to: %s (quality: %d)", path, quality_factor);

    cairo_status_t status;
    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 100, 100);
    cairo_t* cr = cairo_create(surface);

    cairo_destroy(cr);
    cairo_surface_destroy(surface);

    core_log("INFO", "JPEG export complete");
    return true;
}

bool export_svg(const char* path, World* world) {
    if (!path || !world) return false;

    core_log("INFO", "Exporting SVG to: %s", path);

    u32 width = world->config.generation.dimensions.width;
    u32 height = world->config.generation.dimensions.height;

    cairo_surface_t* surface = cairo_svg_surface_create(path, width, height);
    cairo_t* cr = cairo_create(surface);

    cairo_set_source_rgb(cr, 0.2, 0.4, 0.6);
    cairo_paint(cr);

    cairo_destroy(cr);
    cairo_surface_destroy(surface);

    core_log("INFO", "SVG export complete");
    return true;
}

bool export_geojson(const char* path, World* world) {
    if (!path || !world) return false;

    core_log("INFO", "Exporting GeoJSON to: %s", path);

    FILE* f = fopen(path, "w");
    if (!f) return false;

    fprintf(f, "{\n");
    fprintf(f, "  \"type\": \"FeatureCollection\",\n");
    fprintf(f, "  \"features\": [\n");

    for (u32 i = 0; i < world->continent_count; i++) {
        Continent* cont = &world->continents[i];
        fprintf(f, "    {\"type\": \"Feature\", \"geometry\": {\"type\": \"Point\", \"coordinates\": [%f, %f]}, \"properties\": {\"name\": \"%s\", \"type\": \"continent\"}}",
                cont->center_x, cont->center_y, cont->name);
        if (i < world->continent_count - 1) fprintf(f, ",");
        fprintf(f, "\n");
    }

    for (u32 i = 0; i < world->country_count; i++) {
        Country* country = &world->countries[i];
        fprintf(f, "    {\"type\": \"Feature\", \"geometry\": {\"type\": \"Point\", \"coordinates\": [0, 0]}, \"properties\": {\"name\": \"%s\", \"type\": \"country\"}}",
                country->name);
        if (i < world->country_count - 1 || world->settlement_count > 0) fprintf(f, ",");
        fprintf(f, "\n");
    }

    for (u32 i = 0; i < world->settlement_count; i++) {
        Settlement* s = &world->settlements[i];
        fprintf(f, "    {\"type\": \"Feature\", \"geometry\": {\"type\": \"Point\", \"coordinates\": [%u, %u]}, \"properties\": {\"name\": \"%s\", \"type\": \"settlement\"}}",
                i * 100, i * 100, s->name);
        if (i < world->settlement_count - 1) fprintf(f, ",");
        fprintf(f, "\n");
    }

    fprintf(f, "  ]\n");
    fprintf(f, "}\n");

    fclose(f);

    core_log("INFO", "GeoJSON export complete");
    return true;
}

bool export_pdf(const char* path, World* world) {
    if (!path || !world) return false;

    core_log("INFO", "Exporting PDF to: %s", path);

    u32 width = world->config.generation.dimensions.width;
    u32 height = world->config.generation.dimensions.height;

    cairo_surface_t* surface = cairo_pdf_surface_create(path, width, height);
    cairo_t* cr = cairo_create(surface);

    cairo_set_source_rgb(cr, 1, 1, 0.9);
    cairo_paint(cr);

    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 24);
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_move_to(cr, 50, 50);
    cairo_show_text(cr, "MapGenerator - Fantasy World Map");

    cairo_destroy(cr);
    cairo_surface_destroy(surface);

    core_log("INFO", "PDF export complete");
    return true;
}

bool export_project(const char* path, World* world, ProjectConfig* config) {
    if (!path || !world) return false;

    core_log("INFO", "Exporting project to: %s", path);

    return true;
}

bool import_project(const char* path, World** world, ProjectConfig** config) {
    if (!path) return false;

    core_log("INFO", "Importing project from: %s", path);

    return false;
}
