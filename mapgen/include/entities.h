#ifndef ENTITIES_H
#define ENTITIES_H

#include "../include/mapgenerator.h"
#include "world_types.h"

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    u32 depth;
    f32 center_x;
    f32 center_y;
} Continent;

typedef struct {
    u32 id;
    u32 continent_id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    char name_local[MAX_NAME_LENGTH];
} Country;

typedef struct {
    u32 id;
    u32 country_id;
    char name[MAX_NAME_LENGTH];
    char name_local[MAX_NAME_LENGTH];
    u32 population;
    bool is_capital;
    bool is_port;
} Settlement;

typedef enum {
    SETTLEMENT_VILLAGE = 0,
    SETTLEMENT_TOWN,
    SETTLEMENT_CITY,
    SETTLEMENT_CAPITAL,
    SETTLEMENT_METROPOLIS
} SettlementType;

typedef struct {
    u32 id;
    u32 settlement_id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    u32 depth;
} AdministrativeDivision;

typedef enum {
    BIOME_OCEAN = 0,
    BIOME_PLAINS,
    BIOME_FOREST,
    BIOME_TAIGA,
    BIOME_DESERT,
    BIOME_TUNDRA,
    BIOME_HILLS,
    BIOME_MOUNTAINS,
    BIOME_JUNGLE,
    BIOME_SWAMP,
    BIOME_RAINFOREST,
    BIOME_STEPPE,
    BIOME_COUNT
} BiomeType;

typedef struct {
    u32 id;
    u32 x;
    u32 y;
    BiomeType biome;
    f32 elevation;
    f32 humidity;
    f32 temperature;
} Tile;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 source_country_id;
    bool has_mouth;
} River;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 x;
    u32 y;
    f32 size;
} Lake;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    bool is_global;
} Sea;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 continent_id;
    u32 country_id;
    u32 settlement_id;
    u32 x;
    u32 y;
} LoreEntry;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    u32 start_year;
    u32 end_year;
    char description[MAX_STRING_LENGTH];
    u32 settlement_id;
    u32 country_id;
    u32 religion_id;
} HistoricalEvent;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 culture_id;
    u32 country_id;
    u32 religion_id;
    u32 race_id;
} NameTemplate;

typedef enum {
    RACE_ALTMER = 0,
    RACE_ARGONIAN,
    RACE_BOSMER,
    RACE_BRETON,
    RACE_DUNMER,
    RACE_IMPERIAL,
    RACE_KHAJIIT,
    RACE_NORD,
    RACE_ORSIMER,
    RACE_REDGUARD,
    RACE_DRAGONBORN,
    RACE_DROW,
    RACE_DWARF,
    RACE_ELF,
    RACE_GNOME,
    RACE_HALFELF,
    RACE_HALFORC,
    RACE_HALFLING,
    RACE_HUMAN,
    RACE_TIEFLING,
    RACE_COUNT
} RaceType;

typedef struct {
    u32 id;
    RaceType type;
    char name[MAX_NAME_LENGTH];
    char naming_prefix[MAX_NAME_LENGTH];
    char naming_suffix[MAX_NAME_LENGTH];
    u32 naming_syllables;
    char alphabet[256];
    u32 country_id;
} Race;

typedef enum {
    RELIGION_MONOTHEISTIC = 0,
    RELIGION_POLYTHEISTIC,
    RELIGION_ATHEIST,
    RELIGION_SHAMANIC,
    RELIGION_MYSTICAL
} ReligionType;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    ReligionType type;
    u32 parent_id;
    char holy_book[MAX_NAME_LENGTH];
    char symbol[64];
} Religion;

typedef struct {
    u32 id;
    u32 religion_id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    char holy_site[MAX_NAME_LENGTH];
} ReligionBranch;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 parent_id;
    u32 depth;
    u32 country_id;
} Culture;

typedef enum {
    FANTASY_RUIN = 0,
    FANTASY_ANOMALY,
    FANTASY_BEST_LAIR,
    FANTASY_MAGICAL_SITE,
    FANTASY_DUNGEON
} FantasyType;

typedef struct {
    u32 id;
    FantasyType type;
    char name[MAX_NAME_LENGTH];
    u32 x;
    u32 y;
    u32 power_level;
    char description[MAX_STRING_LENGTH];
    u32 legend_id;
} FantasyElement;

typedef struct {
    u32 id;
    char name[MAX_NAME_LENGTH];
    u32 birth_year;
    u32 death_year;
    u32 country_id;
    u32 religion_id;
    char deeds[MAX_STRING_LENGTH];
    bool is_mythical;
} Hero;

#endif
