#ifndef DATABASE_H
#define DATABASE_H

#include <stdbool.h>
#include <stdint.h>
#include "../world/world_internal.h"

bool database_init(void);
void database_shutdown(void);

bool database_open(const char* project_path);
void database_close(void);
bool database_save(void);
bool database_load(void);

bool database_begin_transaction(void);
bool database_commit_transaction(void);
bool database_rollback_transaction(void);

bool database_save_world(World* world);
World* database_load_world(void);

bool database_save_config(ProjectConfig* config);
ProjectConfig* database_load_config(void);

bool database_add_event(HistoricalEvent* event);
HistoricalEvent* database_get_events(u32* count);
HistoricalEvent* database_get_events_by_year(u32 year);
HistoricalEvent* database_get_events_by_country(u32 country_id);
HistoricalEvent* database_get_events_by_religion(u32 religion_id);

bool database_add_lore_entry(LoreEntry* entry);
LoreEntry* database_get_lore_entries(u32* count);
LoreEntry* database_get_lore_by_id(u32 id);
LoreEntry* database_search_lore(const char* query);

bool database_add_hero(Hero* hero);
Hero* database_get_heroes(u32* count);
Hero* database_get_heroes_by_country(u32 country_id);
Hero* database_get_heroes_by_religion(u32 religion_id);

bool database_update_lore_entry(LoreEntry* entry);
bool database_delete_lore_entry(u32 id);

#endif
