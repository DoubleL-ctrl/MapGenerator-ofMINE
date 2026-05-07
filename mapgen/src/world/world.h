#ifndef WORLD_H
#define WORLD_H

#include <stdbool.h>
#include "../include/world_types.h"

struct World;
typedef struct World World;

bool world_init(void);
void world_shutdown(void);

World* world_create(ProjectConfig* config);
void world_destroy(World* world);

bool world_generate(World* world);
void world_step(World* world, u32 years);

#endif
