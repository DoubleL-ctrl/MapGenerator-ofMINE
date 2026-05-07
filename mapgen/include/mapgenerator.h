#ifndef MAPGENERATOR_H
#define MAPGENERATOR_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define VERSION "0.1.0"
#define AUTHOR "MapGenerator Team"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

#define MAX_NAME_LENGTH 256
#define MAX_PATH_LENGTH 512
#define MAX_STRING_LENGTH 1024

#define MIN_MAP_SIZE 100
#define MAX_MAP_SIZE 100000

#define AUTOSAVE_INTERVAL_MIN 1
#define AUTOSAVE_INTERVAL_MAX 60

#endif
