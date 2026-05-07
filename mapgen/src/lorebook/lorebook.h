#ifndef LOREBOOK_H
#define LOREBOOK_H

#include <stdbool.h>
#include "../include/entities.h"

typedef enum {
    LORE_CATEGORY_GENERAL = 0,
    LORE_CATEGORY_HISTORY,
    LORE_CATEGORY_GEOGRAPHY,
    LORE_CATEGORY_CHARACTERS,
    LORE_CATEGORY_RELIGION,
    LORE_CATEGORY_CULTURE,
    LORE_CATEGORY_FANTASY,
    LORE_CATEGORY_LANGUAGES,
    LORE_CATEGORY_COUNT
} LoreCategory;

typedef struct {
    u32 id;
    LoreCategory category;
    char title[MAX_NAME_LENGTH];
    char content[MAX_STRING_LENGTH * 4];
    char tags[256];
    u32 continent_id;
    u32 country_id;
    u32 settlement_id;
    u32 x;
    u32 y;
    u32 linked_entries[32];
    u32 linked_count;
    u32 created_year;
    u32 modified_year;
} LoreEntryData;

bool lorebook_init(void);
void lorebook_shutdown(void);

bool lorebook_create_entry(LoreEntryData* entry);
bool lorebook_update_entry(LoreEntryData* entry);
bool lorebook_delete_entry(u32 id);
LoreEntryData* lorebook_get_entry(u32 id);

LoreEntryData* lorebook_search(const char* query, u32* count);
LoreEntryData* lorebook_get_by_category(LoreCategory category, u32* count);
LoreEntryData* lorebook_get_by_location(u32 continent_id, u32 country_id, u32 settlement_id, u32* count);

bool lorebook_add_link(u32 entry_id, u32 linked_id);
bool lorebook_remove_link(u32 entry_id, u32 linked_id);
LoreEntryData** lorebook_get_linked(u32 entry_id, u32* count);

bool lorebook_export_html(const char* path);
bool lorebook_import_html(const char* path);

char* lorebook_get_category_name(LoreCategory category);
LoreCategory lorebook_get_category_by_name(const char* name);

#endif
