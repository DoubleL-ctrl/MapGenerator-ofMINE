#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "core.h"

static bool verbose_mode = false;
static u32 seed_value = 0;

#define PERLIN_SIZE 512
static f32 perlin_buffer[PERLIN_SIZE][PERLIN_SIZE];
static bool perlin_initialized = false;

static void perlin_init(u32 seed) {
    if (perlin_initialized && seed_value == seed) {
        return;
    }

    srand(seed);
    for (int i = 0; i < PERLIN_SIZE; i++) {
        for (int j = 0; j < PERLIN_SIZE; j++) {
            perlin_buffer[i][j] = (f32)rand() / (f32)RAND_MAX;
        }
    }

    seed_value = seed;
    perlin_initialized = true;
}

static f32 fade(f32 t) {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

static f32 lerp(f32 a, f32 b, f32 t) {
    return a + t * (b - a);
}

static f32 grad(int hash, f32 x, f32 y) {
    int h = hash & 3;
    f32 u = h < 2 ? x : y;
    f32 v = h < 2 ? y : x;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

static f32 perlin_noise(f32 x, f32 y) {
    int X = (int)floorf(x) & 255;
    int Y = (int)floorf(y) & 255;

    x -= floorf(x);
    y -= floorf(y);

    f32 u = fade(x);
    f32 v = fade(y);

    int A = (perlin_buffer[X % PERLIN_SIZE][Y % PERLIN_SIZE] * 255.0f);
    int B = (perlin_buffer[(X + 1) % PERLIN_SIZE][Y % PERLIN_SIZE] * 255.0f);
    int C = (perlin_buffer[X % PERLIN_SIZE][(Y + 1) % PERLIN_SIZE] * 255.0f);
    int D = (perlin_buffer[(X + 1) % PERLIN_SIZE][(Y + 1) % PERLIN_SIZE] * 255.0f);

    return lerp(
        lerp(grad(A, x, y), grad(B, x - 1.0f, y), u),
        lerp(grad(C, x, y - 1.0f), grad(D, x - 1.0f, y - 1.0f), u),
        v
    );
}

bool core_init(void) {
    seed_value = (u32)time(NULL);
    srand(seed_value);
    perlin_init(seed_value);
    return true;
}

void core_shutdown(void) {
    perlin_initialized = false;
}

void core_log(const char* level, const char* format, ...) {
    va_list args;
    va_start(args, format);
    printf("[%s] ", level);
    vprintf(format, args);
    printf("\n");
    va_end(args);
}

void core_set_verbose(bool verbose) {
    verbose_mode = verbose;
}

u32 core_rand(void) {
    return rand();
}

void core_srand(u32 seed) {
    seed_value = seed;
    srand(seed);
    perlin_init(seed);
}

f32 core_randf(void) {
    return (f32)rand() / (f32)RAND_MAX;
}

f32 core_noise2d(f32 x, f32 y) {
    if (!perlin_initialized) {
        perlin_init(seed_value);
    }
    return perlin_noise(x, y);
}

f32 core_simplex2d(f32 x, f32 y) {
    return core_noise2d(x, y);
}

void* core_alloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr && size > 0) {
        fprintf(stderr, "[ERROR] Out of memory: %zu bytes\n", size);
        exit(1);
    }
    return ptr;
}

void* core_realloc(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (!new_ptr && size > 0) {
        fprintf(stderr, "[ERROR] Out of memory: %zu bytes\n", size);
        exit(1);
    }
    return new_ptr;
}

void core_free(void* ptr) {
    if (ptr) {
        free(ptr);
    }
}

char* core_strdup(const char* str) {
    if (!str) return NULL;
    char* dup = strdup(str);
    if (!dup) {
        fprintf(stderr, "[ERROR] Out of memory during strdup\n");
        exit(1);
    }
    return dup;
}
