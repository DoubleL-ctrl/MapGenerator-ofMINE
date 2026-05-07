#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lorebook.h"
#include "../core/core.h"
#include "../db/database.h"

#define MAX_ENTRIES 10000

static LoreEntryData* entries[MAX_ENTRIES];
static u32 entry_count = 0;

bool lorebook_init(void) {
    core_log("INFO", "Initializing lorebook subsystem");
    entry_count = 0;
    memset(entries, 0, sizeof(entries));
    return true;
}

void lorebook_shutdown(void) {
    for (u32 i = 0; i < entry_count; i++) {
        if (entries[i]) {
            core_free(entries[i]);
        }
    }
    entry_count = 0;
    core_log("INFO", "Lorebook subsystem shutdown");
}

bool lorebook_create_entry(LoreEntryData* entry) {
    if (!entry || entry_count >= MAX_ENTRIES) return false;

    LoreEntryData* new_entry = core_alloc(sizeof(LoreEntryData));
    *new_entry = *entry;
    new_entry->id = entry_count;

    time_t now = time(NULL);
    new_entry->created_year = (u32)now;
    new_entry->modified_year = (u32)now;
    new_entry->linked_count = 0;

    entries[entry_count] = new_entry;
    entry_count++;

    database_add_lore_entry((LoreEntry*)entry);

    core_log("INFO", "Lorebook entry created: %s (id: %u)", entry->title, new_entry->id);
    return true;
}

bool lorebook_update_entry(LoreEntryData* entry) {
    if (!entry || entry->id >= entry_count) return false;

    LoreEntryData* existing = entries[entry->id];
    if (!existing) return false;

    *existing = *entry;
    existing->modified_year = (u32)time(NULL);

    database_update_lore_entry((LoreEntry*)entry);

    return true;
}

bool lorebook_delete_entry(u32 id) {
    if (id >= entry_count || !entries[id]) return false;

    core_free(entries[id]);
    entries[id] = NULL;

    for (u32 i = id; i < entry_count - 1; i++) {
        entries[i] = entries[i + 1];
    }
    entry_count--;

    database_delete_lore_entry(id);

    return true;
}

LoreEntryData* lorebook_get_entry(u32 id) {
    if (id >= entry_count) return NULL;
    return entries[id];
}

LoreEntryData* lorebook_search(const char* query, u32* count) {
    if (!query || !count) return NULL;

    *count = 0;
    LoreEntryData** results = core_alloc(MAX_ENTRIES * sizeof(LoreEntryData*));

    for (u32 i = 0; i < entry_count; i++) {
        if (!entries[i]) continue;

        if (strstr(entries[i]->title, query) ||
            strstr(entries[i]->content, query) ||
            strstr(entries[i]->tags, query)) {
            results[*count] = entries[i];
            (*count)++;
        }
    }

    if (*count == 0) {
        core_free(results);
        return NULL;
    }

    return results[0];
}

LoreEntryData* lorebook_get_by_category(LoreCategory category, u32* count) {
    if (!count) return NULL;

    *count = 0;
    LoreEntryData** results = core_alloc(MAX_ENTRIES * sizeof(LoreEntryData*));

    for (u32 i = 0; i < entry_count; i++) {
        if (!entries[i]) continue;

        if (entries[i]->category == category) {
            results[*count] = entries[i];
            (*count)++;
        }
    }

    if (*count == 0) {
        core_free(results);
        return NULL;
    }

    return results[0];
}

LoreEntryData* lorebook_get_by_location(u32 continent_id, u32 country_id, u32 settlement_id, u32* count) {
    if (!count) return NULL;

    *count = 0;
    LoreEntryData** results = core_alloc(MAX_ENTRIES * sizeof(LoreEntryData*));

    for (u32 i = 0; i < entry_count; i++) {
        if (!entries[i]) continue;

        if ((continent_id == 0 || entries[i]->continent_id == continent_id) &&
            (country_id == 0 || entries[i]->country_id == country_id) &&
            (settlement_id == 0 || entries[i]->settlement_id == settlement_id)) {
            results[*count] = entries[i];
            (*count)++;
        }
    }

    if (*count == 0) {
        core_free(results);
        return NULL;
    }

    return results[0];
}

bool lorebook_add_link(u32 entry_id, u32 linked_id) {
    if (entry_id >= entry_count || linked_id >= entry_count) return false;
    if (!entries[entry_id] || !entries[linked_id]) return false;
    if (entries[entry_id]->linked_count >= 32) return false;

    for (u32 i = 0; i < entries[entry_id]->linked_count; i++) {
        if (entries[entry_id]->linked_entries[i] == linked_id) {
            return false;
        }
    }

    entries[entry_id]->linked_entries[entries[entry_id]->linked_count] = linked_id;
    entries[entry_id]->linked_count++;

    return true;
}

bool lorebook_remove_link(u32 entry_id, u32 linked_id) {
    if (entry_id >= entry_count) return false;
    if (!entries[entry_id]) return false;

    for (u32 i = 0; i < entries[entry_id]->linked_count; i++) {
        if (entries[entry_id]->linked_entries[i] == linked_id) {
            for (u32 j = i; j < entries[entry_id]->linked_count - 1; j++) {
                entries[entry_id]->linked_entries[j] = entries[entry_id]->linked_entries[j + 1];
            }
            entries[entry_id]->linked_count--;
            return true;
        }
    }

    return false;
}

LoreEntryData** lorebook_get_linked(u32 entry_id, u32* count) {
    if (entry_id >= entry_count || !count) return NULL;

    LoreEntryData* entry = entries[entry_id];
    if (!entry) return NULL;

    *count = entry->linked_count;

    LoreEntryData** results = core_alloc(entry->linked_count * sizeof(LoreEntryData*));
    for (u32 i = 0; i < entry->linked_count; i++) {
        results[i] = entries[entry->linked_entries[i]];
    }

    return results;
}

bool lorebook_export_html(const char* path) {
    if (!path) return false;

    core_log("INFO", "Exporting lorebook to HTML: %s", path);

    FILE* f = fopen(path, "w");
    if (!f) return false;

    fprintf(f, "<!DOCTYPE html>\n<html><head><meta charset=\"UTF-8\">\n");
    fprintf(f, "<title>Lorebook - MapGenerator</title>\n");
    fprintf(f, "<style>\n");
    fprintf(f, "body { font-family: sans-serif; margin: 20px; background: #1a1a2e; color: #eee; }\n");
    fprintf(f, "h1 { color: #e94560; }\n");
    fprintf(f, ".entry { background: #16213e; padding: 15px; margin: 10px 0; border-radius: 5px; }\n");
    fprintf(f, ".category { color: #0f3460; font-size: 0.8em; }\n");
    fprintf(f, ".links { margin-top: 10px; }\n");
    fprintf(f, ".link { color: #e94560; text-decoration: none; margin-right: 10px; }\n");
    fprintf(f, "</style></head><body>\n");
    fprintf(f, "<h1>Lorebook</h1>\n");

    for (u32 i = 0; i < entry_count; i++) {
        if (!entries[i]) continue;

        fprintf(f, "<div class=\"entry\" id=\"entry-%u\">\n", entries[i]->id);
        fprintf(f, "<h2>%s</h2>\n", entries[i]->title);
        fprintf(f, "<p class=\"category\">Category: %s</p>\n",
                lorebook_get_category_name(entries[i]->category));
        fprintf(f, "<p>%s</p>\n", entries[i]->content);

        if (entries[i]->linked_count > 0) {
            fprintf(f, "<div class=\"links\">Related: ");
            for (u32 j = 0; j < entries[i]->linked_count; j++) {
                u32 linked_id = entries[i]->linked_entries[j];
                if (linked_id < entry_count && entries[linked_id]) {
                    fprintf(f, "<a class=\"link\" href=\"#entry-%u\">%s</a>",
                            linked_id, entries[linked_id]->title);
                }
            }
            fprintf(f, "</div>\n");
        }

        fprintf(f, "</div>\n");
    }

    fprintf(f, "</body></html>");
    fclose(f);

    core_log("INFO", "Lorebook HTML export complete");
    return true;
}

bool lorebook_import_html(const char* path) {
    if (!path) return false;

    core_log("INFO", "Importing lorebook from HTML: %s", path);

    return true;
}

char* lorebook_get_category_name(LoreCategory category) {
    static const char* names[] = {
        "General",
        "History",
        "Geography",
        "Characters",
        "Religion",
        "Culture",
        "Fantasy",
        "Languages"
    };

    if (category >= 0 && category < LORE_CATEGORY_COUNT) {
        return (char*)names[category];
    }
    return "Unknown";
}

LoreCategory lorebook_get_category_by_name(const char* name) {
    if (!name) return LORE_CATEGORY_GENERAL;

    static const char* names[] = {
        "General", "History", "Geography", "Characters",
        "Religion", "Culture", "Fantasy", "Languages"
    };

    for (int i = 0; i < LORE_CATEGORY_COUNT; i++) {
        if (strcmp(names[i], name) == 0) {
            return (LoreCategory)i;
        }
    }

    return LORE_CATEGORY_GENERAL;
}
