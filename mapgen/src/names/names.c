#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "names.h"
#include "../core/core.h"

#define MAX_HISTORY 10000
#define MAX_NAME_LENGTH 256

typedef struct MarkovChain MarkovChain;

typedef struct {
    char state[32];
    float probability;
} MarkovState;

struct MarkovChain {
    MarkovState states[256];
    u32 state_count;
    u32 order;
};

static MarkovChain* chains = NULL;
static u32 chain_count = 0;
static char* name_history[MAX_HISTORY];
static u32 history_count = 0;
static u32 current_seed = 0;

static LanguageProfile default_profiles[] = {
    {"european", "aeiou", "bcdfghjklmnpqrstvwxyz", 0.42f},
    {"asian", "aeiouy", "bcdfgjklmnpqrstvwxyz", 0.45f},
    {"arabic", "aeiou", "bcdfgjklmnpqrstvwxyz", 0.40f},
    {"fantasy", "aeiouy", "bcdfgjklmnpqrstvwxyz", 0.48f},
    {"nordic", "aeiouy", "bcdfghjklmnpqrstvwxyz", 0.35f}
};

void names_init(void) {
    core_log("INFO", "Initializing names generator");

    const char* base_names[] = {
        "Aldoria", "Valdren", "Morinth", "Selvaria", "Galdor", "Thandril",
        "Ironforge", "Stormwind", "Goldshire", "Northdale", "Silvermoon",
        "Brightwater", "Darkhollow", "Elderwood", "Shadowmere", "Crystalvale",
        "Ardoria", "Balmora", "Cyrodiil", "Daggerfall", "Evermore", "Falkreath",
        "Greymarch", "Helgen", "Ivarstead", "Jurah", "Karthwasten", "Lemvir",
        "Whiterun", "Windhelm", "Riften", "Markarth", "Solitude", "Winterhold",
        "Anvil", "Bravil", "Cheydinhal", "Skingrad", "Chorrol", "Sutch",
        "Bruma", "Leyawiin", "Kvatch", "Orcrest", "Hearthfire", "Dawnstar",
        "Morthal", "Riften", "Windstad", "Loneg", "Stonehills", "Rorikstead",
        "Riverwood", "Heljarchen", "Mill", "Dragon Bridge", "Kynesgrove",
        "Ashfords", "Battle-Born", "Gray-Mane", "Iron-Back", "Strong-Fore"
    };

    for (u32 i = 0; i < 50; i++) {
        names_add_to_history(base_names[i]);
    }

    core_log("INFO", "Names generator initialized with %u base names", 50);
}

void names_shutdown(void) {
    for (u32 i = 0; i < history_count; i++) {
        if (name_history[i]) {
            core_free(name_history[i]);
        }
    }
    history_count = 0;

    if (chains) {
        core_free(chains);
        chains = NULL;
    }
    chain_count = 0;

    core_log("INFO", "Names generator shutdown");
}

void names_set_seed(u32 seed) {
    current_seed = seed;
    core_srand(seed);
}

char* names_generate_generic_name(int min_syllables, int max_syllables) {
    char* name = core_alloc(MAX_NAME_LENGTH);
    name[0] = '\0';

    if (min_syllables < 1) min_syllables = 1;
    if (max_syllables < min_syllables) max_syllables = min_syllables;

    int syllable_count = (core_rand() % (max_syllables - min_syllables + 1)) + min_syllables;

    static const char* prefixes[] = {"Al", "Ar", "Bar", "Bel", "Cor", "Dar", "El", "Er", "Fa", "Gal", "Gor", "Har", "Il", "Jar", "Kar", "Lor", "Mar", "Nar", "Or", "Pal", "Qu", "Ran", "Sal", "Tar", "Ul", "Val", "War", "Xan", "Yar", "Zan"};
    static const char* middles[] = {"an", "ar", "el", "en", "er", "ia", "il", "in", "ir", "is", "or", "us", "on", "al", "ul"};
    static const char* suffixes[] = {"a", "ia", "ion", "is", "or", "os", "us", "ax", "on", "an", "en", "ia", "um", "eth", "oth"};

    int prefix_count = sizeof(prefixes) / sizeof(prefixes[0]);
    int middle_count = sizeof(middles) / sizeof(middles[0]);
    int suffix_count = sizeof(suffixes) / sizeof(suffixes[0]);

    strcat(name, prefixes[core_rand() % prefix_count]);

    for (int i = 1; i < syllable_count; i++) {
        strcat(name, middles[core_rand() % middle_count]);
    }

    if (core_randf() > 0.3f) {
        strcat(name, suffixes[core_rand() % suffix_count]);
    }

    name[0] = toupper(name[0]);

    return name;
}

char* names_generate_country_name(void) {
    static const char* titles[] = {"Kingdom of", "Empire of", "Republic of", "Principality of", "Duchy of", "Realm of", "Confederation of", "Dominion of", "Union of", "Free Cities of"};
    static const char* bases[] = {"Valdoria", "Stormhelm", "Ironmarch", "Silvervale", "Goldmere", "Brightwood", "Darkwater", "Eastmark", "Westfall", "Northreach", "Southport", "Highland", "Lowlands", "Frontier", "Heartland"};

    char* base = names_generate_generic_name(2, 4);

    char* result = core_alloc(MAX_NAME_LENGTH);
    int style = core_rand() % 3;

    if (style == 0) {
        snprintf(result, MAX_NAME_LENGTH, "%s %s", titles[core_rand() % 10], base);
    } else if (style == 1) {
        snprintf(result, MAX_NAME_LENGTH, "The %ser", base);
    } else {
        snprintf(result, MAX_NAME_LENGTH, "%s", base);
    }

    core_free(base);
    return result;
}

char* names_generate_settlement_name(int complexity) {
    if (complexity < 1) complexity = 1;
    if (complexity > 4) complexity = 4;

    char* base = names_generate_generic_name(complexity, complexity + 1);

    static const char* prefixes[] = {"New", "Old", "High", "Low", "Great", "Little", "North", "South", "East", "West", "Upper", "Lower", "Fort", "Port"};
    static const char* suffixes[] = {"ton", "ville", "burg", "stead", "haven", "ford", "dale", "wood", "field", "bridge", "gate", "keep", "hold", "mark", "shire"};

    char* result = core_alloc(MAX_NAME_LENGTH);

    int style = core_rand() % 5;

    if (style == 0) {
        snprintf(result, MAX_NAME_LENGTH, "%s %s", prefixes[core_rand() % 14], base);
    } else if (style == 1) {
        snprintf(result, MAX_NAME_LENGTH, "%s%s", base, suffixes[core_rand() % 15]);
    } else if (style == 2) {
        snprintf(result, MAX_NAME_LENGTH, "%s-%%s", prefixes[core_rand() % 14], suffixes[core_rand() % 15]);
    } else if (style == 3) {
        snprintf(result, MAX_NAME_LENGTH, "Fort %s", base);
    } else {
        snprintf(result, MAX_NAME_LENGTH, "%s", base);
    }

    core_free(base);
    return result;
}

char* names_generate_hero_name(void) {
    char* first = names_generate_generic_name(2, 3);
    char* last = names_generate_generic_name(2, 3);

    char* result = core_alloc(MAX_NAME_LENGTH);
    snprintf(result, MAX_NAME_LENGTH, "%s %s", first, last);

    core_free(first);
    core_free(last);

    return result;
}

char* names_generate_religion_name(void) {
    static const char* types[] = {"Order of", "Church of", "Temple of", "Cult of", "Brotherhood of", "Faith of", "Circle of", "Path of", "Doctrine of", "Covenant of"};
    static const char* divine[] = {"Light", "Shadow", "Flame", "Stone", "Water", "Wind", "Thunder", "Frost", "Life", "Death", "Time", "Space", "Soul", "Spirit", "Void"};
    static const char* nature[] = {"the Rising Sun", "the Eternal Night", "the Sacred Flame", "the Ancient One", "the Silent Watcher", "the Dreamer", "the Creator", "the Destroyer", "the Guardian", "the Wanderer"};

    char* result = core_alloc(MAX_NAME_LENGTH);

    int style = core_rand() % 3;

    if (style == 0) {
        snprintf(result, MAX_NAME_LENGTH, "%s %s", types[core_rand() % 10], divine[core_rand() % 15]);
    } else if (style == 1) {
        snprintf(result, MAX_NAME_LENGTH, "The %s %s", divine[core_rand() % 15], nature[core_rand() % 10]);
    } else {
        snprintf(result, MAX_NAME_LENGTH, "%s of %s", divine[core_rand() % 15], nature[core_rand() % 10]);
    }

    return result;
}

char* names_generate_culture_name(void) {
    static const char* types[] = {"Highland", "Lowland", "Northern", "Southern", "Eastern", "Western", "Coastal", "Mountain", "Forest", "Desert", "Plains", "River"};
    static const char* suffix = "People";

    char* result = core_alloc(MAX_NAME_LENGTH);
    snprintf(result, MAX_NAME_LENGTH, "The %s %s", types[core_rand() % 12], suffix);

    return result;
}

char* names_generate_race_name(RaceType race) {
    char* result = core_alloc(MAX_NAME_LENGTH);
    snprintf(result, MAX_NAME_LENGTH, "%s", names_generate_generic_name(2, 3));
    return result;
}

char* names_generate_fantasy_name(void) {
    static const char* prefixes[] = {"Lost", "Ancient", "Cursed", "Forgotten", "Eternal", "Dark", "Crystal", "Shadow", "Eldritch", "Astral"};
    static const char* middles[] = {"Haven", "Realm", "Domain", "Citadel", "Temple", "Ruin", "Vault", "Gate", "Nexus", "Spire"};
    static const char* suffix = "of Legend";

    char* result = core_alloc(MAX_NAME_LENGTH);

    if (core_randf() > 0.5f) {
        snprintf(result, MAX_NAME_LENGTH, "The %s %s", prefixes[core_rand() % 10], middles[core_rand() % 10]);
    } else {
        snprintf(result, MAX_NAME_LENGTH, "The %s %s %s", prefixes[core_rand() % 10], middles[core_rand() % 10], suffix);
    }

    return result;
}

char* names_generate_river_name(void) {
    static const char* prefixes[] = {"Silver", "Golden", "Iron", "Crystal", "Shadow", "Blue", "Red", "Black", "White", "Green", "Swift", "Mighty", "Ancient", "Frozen", "Burning"};
    static const char* roots[] = {"water", "stream", "flow", "current", "brook", "run", "tide", "vein", "blood", "tear"};

    char* result = core_alloc(MAX_NAME_LENGTH);
    snprintf(result, MAX_NAME_LENGTH, "The %s %s", prefixes[core_rand() % 15], roots[core_rand() % 10]);

    return result;
}

char* names_generate_mountain_name(void) {
    static const char* prefixes[] = {"Great", "High", "Ancient", "Eternal", "Sacred", "Cursed", "Iron", "Crystal", "Storm", "Thunder", "Frost", "Fire", "Shadow", "Golden", "Silver"};
    static const char* middles[] = {"Mount", "Peak", "Spire", "Towers", "Crown", " Throne", "Rise", "Watch", "Might", "Apex"};
    static const char* names[] = {"Kara", "Vorn", "Thal", "Mord", "Gorn", "Zeph", "Nyx", "Onyx", "Obsid", "Aurum"};

    char* result = core_alloc(MAX_NAME_LENGTH);

    if (core_randf() > 0.5f) {
        snprintf(result, MAX_NAME_LENGTH, "%s %s", prefixes[core_rand() % 15], middles[core_rand() % 10]);
    } else {
        snprintf(result, MAX_NAME_LENGTH, "%s %s", middles[core_rand() % 10], names[core_rand() % 10]);
    }

    return result;
}

char* names_generate_from_template(const char* template_str) {
    if (!template_str) {
        return names_generate_generic_name(2, 3);
    }

    char* result = core_alloc(MAX_NAME_LENGTH);
    snprintf(result, MAX_NAME_LENGTH, "%s", template_str);

    return result;
}

bool names_add_custom_profile(const char* name, LanguageProfile* profile) {
    (void)name;
    (void)profile;
    return true;
}

LanguageProfile* names_get_profile(const char* name) {
    for (u32 i = 0; i < sizeof(default_profiles) / sizeof(default_profiles[0]); i++) {
        if (strcmp(default_profiles[i].style, name) == 0) {
            return &default_profiles[i];
        }
    }
    return &default_profiles[0];
}

void names_add_to_history(const char* name) {
    if (!name || history_count >= MAX_HISTORY) return;

    name_history[history_count] = core_strdup(name);
    history_count++;
}

bool names_is_unique(const char* name) {
    if (!name) return true;

    for (u32 i = 0; i < history_count; i++) {
        if (name_history[i] && strcmp(name_history[i], name) == 0) {
            return false;
        }
    }
    return true;
}
