#ifndef TIMELINE_H
#define TIMELINE_H

#include <stdbool.h>
#include "../include/entities.h"
#include "../world/world_internal.h"

typedef enum {
    EVENT_TYPE_WAR = 0,
    EVENT_TYPE_FOUNDATION,
    EVENT_TYPE_DISASTER,
    EVENT_TYPE_EXPLORATION,
    EVENT_TYPE_CULTURAL,
    EVENT_TYPE_RELIGIOUS,
    EVENT_TYPE_PERSONAL,
    EVENT_TYPE_MAGICAL,
    EVENT_TYPE_COUNT
} EventType;

typedef struct {
    u32 id;
    EventType type;
    char title[MAX_NAME_LENGTH];
    char description[MAX_STRING_LENGTH];
    u32 start_year;
    u32 end_year;
    u32 country_id;
    u32 religion_id;
    u32 settlement_id;
    u32 hero_id;
    u32 importance;
} TimelineEvent;

typedef struct {
    u32 start_year;
    u32 end_year;
    u32 event_count;
    TimelineEvent* events;
} Era;

bool timeline_init(void);
void timeline_shutdown(void);

bool timeline_add_event(TimelineEvent* event);
bool timeline_update_event(TimelineEvent* event);
bool timeline_delete_event(u32 id);
TimelineEvent* timeline_get_event(u32 id);

TimelineEvent* timeline_get_all_events(u32* count);
TimelineEvent* timeline_get_events_by_year(u32 year, u32* count);
TimelineEvent* timeline_get_events_by_era(u32 start_year, u32 end_year, u32* count);
TimelineEvent* timeline_get_events_by_country(u32 country_id, u32* count);
TimelineEvent* timeline_get_events_by_religion(u32 religion_id, u32* count);
TimelineEvent* timeline_get_events_by_type(EventType type, u32* count);
TimelineEvent* timeline_get_events_by_hero(u32 hero_id, u32* count);

Era* timeline_get_eras(u32* count);
Era* timeline_get_current_era(u32 year);

bool timeline_generate_story(World* world, char* output, u32 max_length);
char* timeline_generate_chronicle(World* world, u32 start_year, u32 end_year);
char* timeline_generate_legend(TimelineEvent* event);

const char* timeline_get_event_type_name(EventType type);
EventType timeline_get_event_type_by_name(const char* name);

#endif
