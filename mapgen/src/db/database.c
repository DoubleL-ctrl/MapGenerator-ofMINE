#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sqlite3.h>
#include "../core/core.h"
#include "database.h"

static sqlite3* db = NULL;
static char db_path[512] = {0};

bool database_init(void) {
    core_log("INFO", "Initializing database subsystem");
    return true;
}

void database_shutdown(void) {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
    core_log("INFO", "Database subsystem shutdown");
}

static const char* schema_sql =
    "CREATE TABLE IF NOT EXISTS config ("
    "   key TEXT PRIMARY KEY,"
    "   value TEXT"
    ");"

    "CREATE TABLE IF NOT EXISTS continents ("
    "   id INTEGER PRIMARY KEY,"
    "   name TEXT NOT NULL,"
    "   parent_id INTEGER,"
    "   depth INTEGER,"
    "   center_x REAL,"
    "   center_y REAL"
    ");"

    "CREATE TABLE IF NOT EXISTS countries ("
    "   id INTEGER PRIMARY KEY,"
    "   continent_id INTEGER,"
    "   name TEXT NOT NULL,"
    "   parent_id INTEGER,"
    "   name_local TEXT,"
    "   FOREIGN KEY (continent_id) REFERENCES continents(id)"
    ");"

    "CREATE TABLE IF NOT EXISTS settlements ("
    "   id INTEGER PRIMARY KEY,"
    "   country_id INTEGER,"
    "   name TEXT NOT NULL,"
    "   name_local TEXT,"
    "   population INTEGER,"
    "   is_capital INTEGER,"
    "   is_port INTEGER,"
    "   FOREIGN KEY (country_id) REFERENCES countries(id)"
    ");"

    "CREATE TABLE IF NOT EXISTS religions ("
    "   id INTEGER PRIMARY KEY,"
    "   name TEXT NOT NULL,"
    "   type INTEGER,"
    "   parent_id INTEGER,"
    "   holy_book TEXT,"
    "   symbol TEXT"
    ");"

    "CREATE TABLE IF NOT EXISTS cultures ("
    "   id INTEGER PRIMARY KEY,"
    "   name TEXT NOT NULL,"
    "   parent_id INTEGER,"
    "   depth INTEGER,"
    "   country_id INTEGER"
    ");"

    "CREATE TABLE IF NOT EXISTS races ("
    "   id INTEGER PRIMARY KEY,"
    "   type INTEGER,"
    "   name TEXT NOT NULL,"
    "   naming_prefix TEXT,"
    "   naming_suffix TEXT,"
    "   naming_syllables INTEGER,"
    "   alphabet TEXT,"
    "   country_id INTEGER"
    ");"

    "CREATE TABLE IF NOT EXISTS lore_entries ("
    "   id INTEGER PRIMARY KEY,"
    "   name TEXT NOT NULL,"
    "   continent_id INTEGER,"
    "   country_id INTEGER,"
    "   settlement_id INTEGER,"
    "   x INTEGER,"
    "   y INTEGER,"
    "   FOREIGN KEY (continent_id) REFERENCES continents(id),"
    "   FOREIGN KEY (country_id) REFERENCES countries(id),"
    "   FOREIGN KEY (settlement_id) REFERENCES settlements(id)"
    ");"

    "CREATE TABLE IF NOT EXISTS historical_events ("
    "   id INTEGER PRIMARY KEY,"
    "   name TEXT NOT NULL,"
    "   parent_id INTEGER,"
    "   start_year INTEGER,"
    "   end_year INTEGER,"
    "   description TEXT,"
    "   settlement_id INTEGER,"
    "   country_id INTEGER,"
    "   religion_id INTEGER"
    ");"

    "CREATE TABLE IF NOT EXISTS heroes ("
    "   id INTEGER PRIMARY KEY,"
    "   name TEXT NOT NULL,"
    "   birth_year INTEGER,"
    "   death_year INTEGER,"
    "   country_id INTEGER,"
    "   religion_id INTEGER,"
    "   deeds TEXT,"
    "   is_mythical INTEGER"
    ");"

    "CREATE TABLE IF NOT EXISTS fantasy_elements ("
    "   id INTEGER PRIMARY KEY,"
    "   type INTEGER,"
    "   name TEXT NOT NULL,"
    "   x INTEGER,"
    "   y INTEGER,"
    "   power_level INTEGER,"
    "   description TEXT,"
    "   legend_id INTEGER"
    ");"

    "CREATE INDEX IF NOT EXISTS idx_events_year ON historical_events(start_year);"
    "CREATE INDEX IF NOT EXISTS idx_events_country ON historical_events(country_id);"
    "CREATE INDEX IF NOT EXISTS idx_lore_country ON lore_entries(country_id);"
    "CREATE INDEX IF NOT EXISTS idx_heroes_country ON heroes(country_id);";

bool database_open(const char* project_path) {
    if (!project_path) {
        project_path = "./default_project";
    }

    snprintf(db_path, sizeof(db_path), "%s/mapgenerator.db", project_path);

    int rc = sqlite3_open(db_path, &db);
    if (rc != SQLITE_OK) {
        core_log("ERROR", "Failed to open database: %s", sqlite3_errmsg(db));
        db = NULL;
        return false;
    }

    core_log("INFO", "Opened database: %s", db_path);

    char* err_msg = NULL;
    rc = sqlite3_exec(db, schema_sql, NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        core_log("ERROR", "Failed to create schema: %s", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        db = NULL;
        return false;
    }

    core_log("INFO", "Database schema initialized");
    return true;
}

void database_close(void) {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}

bool database_save(void) {
    if (!db) return false;
    return true;
}

bool database_load(void) {
    if (!db) return false;
    return true;
}

bool database_begin_transaction(void) {
    if (!db) return false;
    char* err;
    int rc = sqlite3_exec(db, "BEGIN TRANSACTION", NULL, NULL, &err);
    if (rc != SQLITE_OK) {
        core_log("ERROR", "Transaction begin failed: %s", err);
        sqlite3_free(err);
        return false;
    }
    return true;
}

bool database_commit_transaction(void) {
    if (!db) return false;
    char* err;
    int rc = sqlite3_exec(db, "COMMIT", NULL, NULL, &err);
    if (rc != SQLITE_OK) {
        core_log("ERROR", "Transaction commit failed: %s", err);
        sqlite3_free(err);
        return false;
    }
    return true;
}

bool database_rollback_transaction(void) {
    if (!db) return false;
    char* err;
    int rc = sqlite3_exec(db, "ROLLBACK", NULL, NULL, &err);
    if (rc != SQLITE_OK) {
        core_log("ERROR", "Transaction rollback failed: %s", err);
        sqlite3_free(err);
        return false;
    }
    return true;
}

bool database_add_event(HistoricalEvent* event) {
    if (!db || !event) return false;

    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO historical_events (name, parent_id, start_year, end_year, description, settlement_id, country_id, religion_id) VALUES (?, ?, ?, ?, ?, ?, ?, ?)";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, event->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, event->parent_id);
    sqlite3_bind_int(stmt, 3, event->start_year);
    sqlite3_bind_int(stmt, 4, event->end_year);
    sqlite3_bind_text(stmt, 5, event->description, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 6, event->settlement_id);
    sqlite3_bind_int(stmt, 7, event->country_id);
    sqlite3_bind_int(stmt, 8, event->religion_id);

    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    if (result) {
        event->id = sqlite3_last_insert_rowid(db);
    }

    sqlite3_finalize(stmt);
    return result;
}

HistoricalEvent* database_get_events(u32* count) {
    if (!db || !count) return NULL;

    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, parent_id, start_year, end_year, description, settlement_id, country_id, religion_id FROM historical_events ORDER BY start_year";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    u32 capacity = 100;
    u32 size = 0;
    HistoricalEvent* events = core_alloc(capacity * sizeof(HistoricalEvent));

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (size >= capacity) {
            capacity *= 2;
            events = core_realloc(events, capacity * sizeof(HistoricalEvent));
        }

        events[size].id = sqlite3_column_int(stmt, 0);
        strncpy(events[size].name, (const char*)sqlite3_column_text(stmt, 1), MAX_NAME_LENGTH - 1);
        events[size].parent_id = sqlite3_column_int(stmt, 2);
        events[size].start_year = sqlite3_column_int(stmt, 3);
        events[size].end_year = sqlite3_column_int(stmt, 4);
        strncpy(events[size].description, (const char*)sqlite3_column_text(stmt, 5), MAX_STRING_LENGTH - 1);
        events[size].settlement_id = sqlite3_column_int(stmt, 6);
        events[size].country_id = sqlite3_column_int(stmt, 7);
        events[size].religion_id = sqlite3_column_int(stmt, 8);
        size++;
    }

    sqlite3_finalize(stmt);
    *count = size;
    return events;
}

HistoricalEvent* database_get_events_by_year(u32 year) {
    if (!db) return NULL;
    (void)year;
    u32 count = 0;
    return database_get_events(&count);
}

HistoricalEvent* database_get_events_by_country(u32 country_id) {
    if (!db) return NULL;
    (void)country_id;
    u32 count = 0;
    return database_get_events(&count);
}

HistoricalEvent* database_get_events_by_religion(u32 religion_id) {
    if (!db) return NULL;
    (void)religion_id;
    u32 count = 0;
    return database_get_events(&count);
}

bool database_add_lore_entry(LoreEntry* entry) {
    if (!db || !entry) return false;

    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO lore_entries (name, continent_id, country_id, settlement_id, x, y) VALUES (?, ?, ?, ?, ?, ?)";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, entry->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, entry->continent_id);
    sqlite3_bind_int(stmt, 3, entry->country_id);
    sqlite3_bind_int(stmt, 4, entry->settlement_id);
    sqlite3_bind_int(stmt, 5, entry->x);
    sqlite3_bind_int(stmt, 6, entry->y);

    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    if (result) {
        entry->id = sqlite3_last_insert_rowid(db);
    }

    sqlite3_finalize(stmt);
    return result;
}

LoreEntry* database_get_lore_entries(u32* count) {
    if (!db || !count) return NULL;

    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, continent_id, country_id, settlement_id, x, y FROM lore_entries";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    u32 capacity = 100;
    u32 size = 0;
    LoreEntry* entries = core_alloc(capacity * sizeof(LoreEntry));

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (size >= capacity) {
            capacity *= 2;
            entries = core_realloc(entries, capacity * sizeof(LoreEntry));
        }

        entries[size].id = sqlite3_column_int(stmt, 0);
        strncpy(entries[size].name, (const char*)sqlite3_column_text(stmt, 1), MAX_NAME_LENGTH - 1);
        entries[size].continent_id = sqlite3_column_int(stmt, 2);
        entries[size].country_id = sqlite3_column_int(stmt, 3);
        entries[size].settlement_id = sqlite3_column_int(stmt, 4);
        entries[size].x = sqlite3_column_int(stmt, 5);
        entries[size].y = sqlite3_column_int(stmt, 6);
        size++;
    }

    sqlite3_finalize(stmt);
    *count = size;
    return entries;
}

LoreEntry* database_get_lore_by_id(u32 id) {
    if (!db) return NULL;

    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, continent_id, country_id, settlement_id, x, y FROM lore_entries WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    sqlite3_bind_int(stmt, 1, id);

    LoreEntry* entry = NULL;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        entry = core_alloc(sizeof(LoreEntry));
        entry->id = sqlite3_column_int(stmt, 0);
        strncpy(entry->name, (const char*)sqlite3_column_text(stmt, 1), MAX_NAME_LENGTH - 1);
        entry->continent_id = sqlite3_column_int(stmt, 2);
        entry->country_id = sqlite3_column_int(stmt, 3);
        entry->settlement_id = sqlite3_column_int(stmt, 4);
        entry->x = sqlite3_column_int(stmt, 5);
        entry->y = sqlite3_column_int(stmt, 6);
    }

    sqlite3_finalize(stmt);
    return entry;
}

LoreEntry* database_search_lore(const char* query) {
    if (!db || !query) return NULL;

    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, continent_id, country_id, settlement_id, x, y FROM lore_entries WHERE name LIKE ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    char search[256];
    snprintf(search, sizeof(search), "%%%s%%", query);
    sqlite3_bind_text(stmt, 1, search, -1, SQLITE_TRANSIENT);

    u32 capacity = 100;
    u32 size = 0;
    LoreEntry* entries = core_alloc(capacity * sizeof(LoreEntry));

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (size >= capacity) {
            capacity *= 2;
            entries = core_realloc(entries, capacity * sizeof(LoreEntry));
        }

        entries[size].id = sqlite3_column_int(stmt, 0);
        strncpy(entries[size].name, (const char*)sqlite3_column_text(stmt, 1), MAX_NAME_LENGTH - 1);
        entries[size].continent_id = sqlite3_column_int(stmt, 2);
        entries[size].country_id = sqlite3_column_int(stmt, 3);
        entries[size].settlement_id = sqlite3_column_int(stmt, 4);
        entries[size].x = sqlite3_column_int(stmt, 5);
        entries[size].y = sqlite3_column_int(stmt, 6);
        size++;
    }

    sqlite3_finalize(stmt);
    return entries;
}

bool database_update_lore_entry(LoreEntry* entry) {
    if (!db || !entry) return false;

    sqlite3_stmt* stmt;
    const char* sql = "UPDATE lore_entries SET name = ?, continent_id = ?, country_id = ?, settlement_id = ?, x = ?, y = ? WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, entry->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, entry->continent_id);
    sqlite3_bind_int(stmt, 3, entry->country_id);
    sqlite3_bind_int(stmt, 4, entry->settlement_id);
    sqlite3_bind_int(stmt, 5, entry->x);
    sqlite3_bind_int(stmt, 6, entry->y);
    sqlite3_bind_int(stmt, 7, entry->id);

    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return result;
}

bool database_delete_lore_entry(u32 id) {
    if (!db) return false;

    sqlite3_stmt* stmt;
    const char* sql = "DELETE FROM lore_entries WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);
    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return result;
}

bool database_add_hero(Hero* hero) {
    if (!db || !hero) return false;

    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO heroes (name, birth_year, death_year, country_id, religion_id, deeds, is_mythical) VALUES (?, ?, ?, ?, ?, ?, ?)";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, hero->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, hero->birth_year);
    sqlite3_bind_int(stmt, 3, hero->death_year);
    sqlite3_bind_int(stmt, 4, hero->country_id);
    sqlite3_bind_int(stmt, 5, hero->religion_id);
    sqlite3_bind_text(stmt, 6, hero->deeds, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, hero->is_mythical);

    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    if (result) {
        hero->id = sqlite3_last_insert_rowid(db);
    }

    sqlite3_finalize(stmt);
    return result;
}

Hero* database_get_heroes(u32* count) {
    if (!db || !count) return NULL;

    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, birth_year, death_year, country_id, religion_id, deeds, is_mythical FROM heroes ORDER BY birth_year";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    u32 capacity = 100;
    u32 size = 0;
    Hero* heroes = core_alloc(capacity * sizeof(Hero));

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (size >= capacity) {
            capacity *= 2;
            heroes = core_realloc(heroes, capacity * sizeof(Hero));
        }

        heroes[size].id = sqlite3_column_int(stmt, 0);
        strncpy(heroes[size].name, (const char*)sqlite3_column_text(stmt, 1), MAX_NAME_LENGTH - 1);
        heroes[size].birth_year = sqlite3_column_int(stmt, 2);
        heroes[size].death_year = sqlite3_column_int(stmt, 3);
        heroes[size].country_id = sqlite3_column_int(stmt, 4);
        heroes[size].religion_id = sqlite3_column_int(stmt, 5);
        strncpy(heroes[size].deeds, (const char*)sqlite3_column_text(stmt, 6), MAX_STRING_LENGTH - 1);
        heroes[size].is_mythical = sqlite3_column_int(stmt, 7);
        size++;
    }

    sqlite3_finalize(stmt);
    *count = size;
    return heroes;
}

Hero* database_get_heroes_by_country(u32 country_id) {
    if (!db) return NULL;
    (void)country_id;
    u32 count = 0;
    return database_get_heroes(&count);
}

Hero* database_get_heroes_by_religion(u32 religion_id) {
    if (!db) return NULL;
    (void)religion_id;
    u32 count = 0;
    return database_get_heroes(&count);
}

bool database_save_world(World* world) {
    if (!db || !world) return false;
    return true;
}

World* database_load_world(void) {
    if (!db) return NULL;
    return NULL;
}

bool database_save_config(ProjectConfig* config) {
    if (!db || !config) return false;
    return true;
}

ProjectConfig* database_load_config(void) {
    if (!db) return NULL;
    return NULL;
}
