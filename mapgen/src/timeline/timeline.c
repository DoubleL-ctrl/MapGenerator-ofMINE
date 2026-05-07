#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "timeline.h"
#include "../core/core.h"

#define MAX_EVENTS 50000
#define MAX_ERAS 100

static TimelineEvent* events[MAX_EVENTS];
static u32 event_count = 0;
static Era eras[MAX_ERAS];
static u32 era_count = 0;

bool timeline_init(void) {
    core_log("INFO", "Initializing timeline subsystem");
    event_count = 0;
    memset(events, 0, sizeof(events));
    era_count = 0;
    return true;
}

void timeline_shutdown(void) {
    for (u32 i = 0; i < event_count; i++) {
        if (events[i]) {
            core_free(events[i]);
        }
    }
    event_count = 0;
    core_log("INFO", "Timeline subsystem shutdown");
}

bool timeline_add_event(TimelineEvent* event) {
    if (!event || event_count >= MAX_EVENTS) return false;

    TimelineEvent* new_event = core_alloc(sizeof(TimelineEvent));
    *new_event = *event;
    new_event->id = event_count;

    events[event_count] = new_event;
    event_count++;

    return true;
}

bool timeline_update_event(TimelineEvent* event) {
    if (!event || event->id >= event_count) return false;

    TimelineEvent* existing = events[event->id];
    if (!existing) return false;

    *existing = *event;
    return true;
}

bool timeline_delete_event(u32 id) {
    if (id >= event_count || !events[id]) return false;

    core_free(events[id]);
    events[id] = NULL;

    for (u32 i = id; i < event_count - 1; i++) {
        events[i] = events[i + 1];
    }
    event_count--;

    return true;
}

TimelineEvent* timeline_get_event(u32 id) {
    if (id >= event_count) return NULL;
    return events[id];
}

TimelineEvent* timeline_get_all_events(u32* count) {
    if (!count) return NULL;
    *count = event_count;

    TimelineEvent* result = core_alloc(event_count * sizeof(TimelineEvent));
    for (u32 i = 0; i < event_count; i++) {
        if (events[i]) {
            result[i] = *events[i];
        }
    }
    return result;
}

TimelineEvent* timeline_get_events_by_year(u32 year, u32* count) {
    if (!count) return NULL;

    *count = 0;
    TimelineEvent* result = core_alloc(MAX_EVENTS * sizeof(TimelineEvent));

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if (events[i]->start_year <= year && events[i]->end_year >= year) {
            result[*count] = *events[i];
            (*count)++;
        }
    }

    return result;
}

TimelineEvent* timeline_get_events_by_era(u32 start_year, u32 end_year, u32* count) {
    if (!count) return NULL;

    *count = 0;
    TimelineEvent* result = core_alloc(MAX_EVENTS * sizeof(TimelineEvent));

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if ((events[i]->start_year >= start_year && events[i]->start_year <= end_year) ||
            (events[i]->end_year >= start_year && events[i]->end_year <= end_year)) {
            result[*count] = *events[i];
            (*count)++;
        }
    }

    return result;
}

TimelineEvent* timeline_get_events_by_country(u32 country_id, u32* count) {
    if (!count) return NULL;

    *count = 0;
    TimelineEvent* result = core_alloc(MAX_EVENTS * sizeof(TimelineEvent));

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if (events[i]->country_id == country_id) {
            result[*count] = *events[i];
            (*count)++;
        }
    }

    return result;
}

TimelineEvent* timeline_get_events_by_religion(u32 religion_id, u32* count) {
    if (!count) return NULL;

    *count = 0;
    TimelineEvent* result = core_alloc(MAX_EVENTS * sizeof(TimelineEvent));

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if (events[i]->religion_id == religion_id) {
            result[*count] = *events[i];
            (*count)++;
        }
    }

    return result;
}

TimelineEvent* timeline_get_events_by_type(EventType type, u32* count) {
    if (!count) return NULL;

    *count = 0;
    TimelineEvent* result = core_alloc(MAX_EVENTS * sizeof(TimelineEvent));

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if (events[i]->type == type) {
            result[*count] = *events[i];
            (*count)++;
        }
    }

    return result;
}

TimelineEvent* timeline_get_events_by_hero(u32 hero_id, u32* count) {
    if (!count) return NULL;

    *count = 0;
    TimelineEvent* result = core_alloc(MAX_EVENTS * sizeof(TimelineEvent));

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if (events[i]->hero_id == hero_id) {
            result[*count] = *events[i];
            (*count)++;
        }
    }

    return result;
}

Era* timeline_get_eras(u32* count) {
    if (!count) return NULL;

    era_count = 0;
    u32 current_era_start = 0;

    for (u32 i = 0; i < event_count; i++) {
        if (!events[i]) continue;

        if (events[i]->importance > 50) {
            if (era_count == 0 || (events[i]->start_year - eras[era_count - 1].start_year) > 100) {
                if (era_count > 0) {
                    eras[era_count - 1].end_year = events[i]->start_year;
                }
                eras[era_count].start_year = events[i]->start_year;
                eras[era_count].event_count = 0;
                eras[era_count].events = core_alloc(100 * sizeof(TimelineEvent));
                era_count++;
            }

            if (era_count > 0) {
                Era* current = &eras[era_count - 1];
                if (current->event_count < 100) {
                    current->events[current->event_count] = *events[i];
                    current->event_count++;
                }
            }
        }
    }

    if (era_count > 0) {
        eras[era_count - 1].end_year = 9999;
    }

    *count = era_count;
    return eras;
}

Era* timeline_get_current_era(u32 year) {
    static Era unknown_era = {0, 9999, 0, NULL};

    for (u32 i = 0; i < era_count; i++) {
        if (year >= eras[i].start_year && year < eras[i].end_year) {
            return &eras[i];
        }
    }

    return &unknown_era;
}

bool timeline_generate_story(World* world, char* output, u32 max_length) {
    if (!world || !output) return false;

    char* ptr = output;
    u32 remaining = max_length;

    snprintf(ptr, remaining, "In the age of legends, the world of ");
    u32 len = strlen(ptr);
    ptr += len;
    remaining -= len;

    snprintf(ptr, remaining, " was forged from chaos and order.\n\n");
    len = strlen(ptr);
    ptr += len;
    remaining -= len;

    if (world->continent_count > 0) {
        snprintf(ptr, remaining, "The great continent of %s stretches across the realm.\n",
                 world->continents[0].name);
        len = strlen(ptr);
        ptr += len;
        remaining -= len;
    }

    if (world->country_count > 0) {
        snprintf(ptr, remaining, "Many kingdoms rose and fell, including the %s.\n",
                 world->countries[0].name);
        len = strlen(ptr);
        ptr += len;
        remaining -= len;
    }

    if (world->hero_count > 0) {
        snprintf(ptr, remaining, "Heroes walked the land, such as %s, whose name is still remembered.\n",
                 world->heroes[0].name);
        len = strlen(ptr);
        ptr += len;
        remaining -= len;
    }

    return true;
}

char* timeline_generate_chronicle(World* world, u32 start_year, u32 end_year) {
    if (!world) return NULL;

    char* chronicle = core_alloc(MAX_STRING_LENGTH * 4);
    char* ptr = chronicle;
    u32 remaining = MAX_STRING_LENGTH * 4;

    snprintf(ptr, remaining, "=== Chronicle of Years %u - %u ===\n\n", start_year, end_year);
    u32 len = strlen(ptr);
    ptr += len;
    remaining -= len;

    for (u32 i = 0; i < world->event_count; i++) {
        HistoricalEvent* event = &world->events[i];

        if (event->start_year >= start_year && event->start_year <= end_year) {
            snprintf(ptr, remaining, "Year %u: %s\n", event->start_year, event->name);
            len = strlen(ptr);
            ptr += len;
            remaining -= len;

            if (remaining > 10) {
                snprintf(ptr, remaining, "  %s\n\n", event->description);
                len = strlen(ptr);
                ptr += len;
                remaining -= len;
            }
        }

        if (remaining < 100) break;
    }

    return chronicle;
}

char* timeline_generate_legend(TimelineEvent* event) {
    if (!event) return NULL;

    char* legend = core_alloc(MAX_STRING_LENGTH);

    static const char* type_prefixes[] = {
        "The Battle of",
        "The Founding of",
        "The Disaster of",
        "The Discovery of",
        "The Cultural Event of",
        "The Religious Event of",
        "The Tale of",
        "The Magical Event of"
    };

    const char* prefix = type_prefixes[event->type % EVENT_TYPE_COUNT];

    snprintf(legend, MAX_STRING_LENGTH,
             "They say that in the year %u, %s %s.\n\n"
             "The chronicles tell us that %s\n\n"
             "To this day, bards sing of this event, and its echoes "
             "can still be felt in the hearts of the people.",
             event->start_year,
             prefix,
             event->title,
             event->description);

    return legend;
}

const char* timeline_get_event_type_name(EventType type) {
    static const char* names[] = {
        "War", "Foundation", "Disaster", "Exploration",
        "Cultural", "Religious", "Personal", "Magical"
    };

    if (type >= 0 && type < EVENT_TYPE_COUNT) {
        return names[type];
    }
    return "Unknown";
}

EventType timeline_get_event_type_by_name(const char* name) {
    if (!name) return EVENT_TYPE_WAR;

    static const char* names[] = {
        "War", "Foundation", "Disaster", "Exploration",
        "Cultural", "Religious", "Personal", "Magical"
    };

    for (int i = 0; i < EVENT_TYPE_COUNT; i++) {
        if (strcmp(names[i], name) == 0) {
            return (EventType)i;
        }
    }

    return EVENT_TYPE_WAR;
}
