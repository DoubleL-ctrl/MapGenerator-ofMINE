#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "../world/world_internal.h"

typedef struct {
    const char* title;
    const char* name;
    u32 width;
    u32 height;
    bool visible;
} Tab;

bool ui_init(void);
void ui_shutdown(void);

int ui_run(const char* project_path, const char* new_project_name);

void ui_show_progress(const char* stage, float progress);
void ui_update(void);
void ui_render(void);

void ui_switch_tab(int tab_index);
void ui_show_error(const char* message);
void ui_show_info(const char* message);

typedef void (*ButtonCallback)(void);
void ui_register_button(int id, ButtonCallback callback);

#endif
