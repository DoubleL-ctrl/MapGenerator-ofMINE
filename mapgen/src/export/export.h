#ifndef EXPORT_H
#define EXPORT_H

#include <stdbool.h>
#include "../world/world_internal.h"

bool export_init(void);
void export_shutdown(void);

bool export_png(const char* path, World* world, u32 quality);
bool export_jpeg(const char* path, World* world, u32 quality, int quality_factor);
bool export_svg(const char* path, World* world);
bool export_geojson(const char* path, World* world);
bool export_pdf(const char* path, World* world);

bool export_project(const char* path, World* world, ProjectConfig* config);
bool import_project(const char* path, World** world, ProjectConfig** config);

#endif
