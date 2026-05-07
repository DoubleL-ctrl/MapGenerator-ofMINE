#ifndef CORE_H
#define CORE_H

#include <stdbool.h>
#include "../include/mapgenerator.h"

bool core_init(void);
void core_shutdown(void);

void core_log(const char* level, const char* format, ...);
void core_set_verbose(bool verbose);

u32 core_rand(void);
void core_srand(u32 seed);
f32 core_randf(void);
f32 core_noise2d(f32 x, f32 y);
f32 core_simplex2d(f32 x, f32 y);

void* core_alloc(size_t size);
void* core_realloc(void* ptr, size_t size);
void core_free(void* ptr);

char* core_strdup(const char* str);

#endif
