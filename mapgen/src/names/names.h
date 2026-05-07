#ifndef NAMES_H
#define NAMES_H

#include <stdbool.h>
#include "../include/entities.h"

typedef struct {
    const char* prefix;
    const char* suffix;
    float probability;
} NamePart;

typedef struct {
    const char* style;
    const char* vowels;
    const char* consonants;
    float vowel_ratio;
} LanguageProfile;

void names_init(void);
void names_shutdown(void);

void names_set_seed(u32 seed);

char* names_generate_country_name(void);
char* names_generate_settlement_name(int complexity);
char* names_generate_hero_name(void);
char* names_generate_religion_name(void);
char* names_generate_culture_name(void);
char* names_generate_race_name(RaceType race);
char* names_generate_fantasy_name(void);
char* names_generate_river_name(void);
char* names_generate_mountain_name(void);

char* names_generate_generic_name(int min_syllables, int max_syllables);
char* names_generate_from_template(const char* template_str);

bool names_add_custom_profile(const char* name, LanguageProfile* profile);
LanguageProfile* names_get_profile(const char* name);

void names_add_to_history(const char* name);
bool names_is_unique(const char* name);

#endif
