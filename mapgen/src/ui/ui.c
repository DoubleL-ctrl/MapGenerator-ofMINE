#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "ui.h"
#include "../core/core.h"
#include "../world/world.h"
#include "../world/world_internal.h"
#include "../generation/generation.h"
#include "../names/names.h"
#include "../include/entities.h"

#define WIN_W 1280
#define WIN_H 720
#define TAB_H 50
#define STAT_H 25

typedef struct {
    SDL_Window* win;
    SDL_Renderer* rnd;
    TTF_Font* fnt;
    int cur_tab;
    float progress;
    const char* stage;
    World* world;
    ProjectConfig cfg;
    int mx, my;
    int w, h;
    int running;
} UI;

static UI* ui = NULL;
static char tmp[512];

typedef struct { int x, y, w, h; const char* t; void (*f)(void); } Btn;
static Btn btns[100];
static int bc = 0;

#define C(r,g,b) (SDL_Color){r,g,b,255}

static void reg_btn(int x, int y, int w, int h, const char* t, void (*f)(void)) {
    if (bc < 100) btns[bc++] = (Btn){x, y, w, h, t, f};
}

static void clr_btn(void) { bc = 0; }

static void draw_btn(int i) {
    if (i < 0 || i >= bc) return;
    Btn* b = &btns[i];
    int hov = (ui->mx >= b->x && ui->mx <= b->x+b->w && ui->my >= b->y && ui->my <= b->y+b->h);
    SDL_Color bg = hov ? C(100,104,126) : C(60,64,76);
    SDL_SetRenderDrawColor(ui->rnd, bg.r, bg.g, bg.b, 255);
    SDL_RenderFillRect(ui->rnd, &(SDL_Rect){b->x, b->y, b->w, b->h});
    SDL_SetRenderDrawColor(ui->rnd, hov?255:120, hov?255:120, hov?255:120, 255);
    SDL_RenderDrawRect(ui->rnd, &(SDL_Rect){b->x, b->y, b->w, b->h});
    if (b->t && ui->fnt) {
        int tw, th; TTF_SizeText(ui->fnt, b->t, &tw, &th);
        SDL_Surface* s = TTF_RenderText_Blended(ui->fnt, b->t, C(255,255,255));
        if (s) {
            SDL_Texture* t = SDL_CreateTextureFromSurface(ui->rnd, s);
            SDL_RenderCopy(ui->rnd, t, NULL, &(SDL_Rect){b->x + (b->w-tw)/2, b->y + (b->h-th)/2, tw, th});
            SDL_DestroyTexture(t); SDL_FreeSurface(s);
        }
    }
}

static void txt(const char* s, int x, int y, SDL_Color c) {
    if (!s || !ui->fnt) return;
    SDL_Surface* surf = TTF_RenderText_Blended(ui->fnt, s, c);
    if (!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(ui->rnd, surf);
    SDL_RenderCopy(ui->rnd, tex, NULL, &(SDL_Rect){x, y, surf->w, surf->h});
    SDL_DestroyTexture(tex); SDL_FreeSurface(surf);
}

static void fill(int x, int y, int w, int h, SDL_Color c) {
    SDL_SetRenderDrawColor(ui->rnd, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(ui->rnd, &(SDL_Rect){x, y, w, h});
}

static Uint32 get_random_seed(void) {
    return ((Uint32)time(NULL) << 16) ^ ((Uint32)clock() & 0xFFFF) ^ ((Uint32)rand() & 0xFFFF);
}

static void do_gen(void) {
    ui->cfg.generation.seed = get_random_seed();
    srand(ui->cfg.generation.seed);
    names_init();
    if (ui->world) world_destroy(ui->world);
    ui->world = world_create(&ui->cfg);
    generation_set_progress_callback(ui_show_progress);
    world_generate(ui->world);
    ui->cur_tab = 3;
}

static void do_sim(void) {
    if (ui->world) world_step(ui->world, 50);
    ui->cur_tab = 3;
}

static void do_export_png(void) {
    if (!ui->world || !ui->world->tiles) return;
    char path[256];
    snprintf(path, sizeof(path), "map_%u.png", ui->cfg.generation.seed);
    FILE* f = fopen(path, "wb");
    if (!f) return;
    u32 w = ui->cfg.generation.dimensions.width;
    u32 h = ui->cfg.generation.dimensions.height;
    fprintf(f, "P6\n%d %d\n255\n", w > 1000 ? 1000 : w, h > 1000 ? 1000 : h);
    u32 ww = w > 1000 ? 1000 : w;
    u32 hh = h > 1000 ? 1000 : h;
    for (u32 y = 0; y < hh; y++) {
        for (u32 x = 0; x < ww; x++) {
            u32 idx = y * w + x;
            if (idx >= ui->world->tile_count) continue;
            Tile* t = &ui->world->tiles[idx];
            u8 r, g, b;
            switch (t->biome) {
                case BIOME_OCEAN: r=25; g=75; b=130; break;
                case BIOME_PLAINS: r=100; g=160; b=70; break;
                case BIOME_FOREST: r=45; g=100; b=40; break;
                case BIOME_DESERT: r=200; g=180; b=120; break;
                case BIOME_MOUNTAINS: r=120; g=120; b=120; break;
                case BIOME_HILLS: r=90; g=130; b=60; break;
                case BIOME_TUNDRA: r=180; g=190; b=200; break;
                case BIOME_SWAMP: r=70; g=90; b=55; break;
                default: r=80; g=80; b=80;
            }
            fwrite(&r, 1, 1, f);
            fwrite(&g, 1, 1, f);
            fwrite(&b, 1, 1, f);
        }
    }
    fclose(f);
    ui_show_info(path);
}

static void upd(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) ui->running = 0;
        else if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_ESCAPE) ui->running = 0;
            else if (e.key.keysym.sym >= SDLK_1 && e.key.keysym.sym <= SDLK_6) ui->cur_tab = e.key.keysym.sym - SDLK_1;
            else if (e.key.keysym.sym == SDLK_g && (e.key.keysym.mod & KMOD_LCTRL)) do_gen();
            else if (e.key.keysym.sym == SDLK_h && (e.key.keysym.mod & KMOD_LCTRL)) do_sim();
        }
        else if (e.type == SDL_MOUSEMOTION) { ui->mx = e.motion.x; ui->my = e.motion.y; }
        else if (e.type == SDL_MOUSEBUTTONDOWN) {
            ui->mx = e.button.x; ui->my = e.button.y;
            if (ui->my < TAB_H && ui->mx > 10) {
                int t = (ui->mx - 10) / 200;
                if (t >= 0 && t < 6) ui->cur_tab = t;
            } else {
                for (int i = 0; i < bc; i++) {
                    Btn* b = &btns[i];
                    if (ui->mx >= b->x && ui->mx <= b->x+b->w && ui->my >= b->y && ui->my <= b->y+b->h) {
                        if (b->f) { b->f(); break; }
                    }
                }
            }
        }
        else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_RESIZED) {
            ui->w = e.window.data1; ui->h = e.window.data2;
        }
    }
}

static void draw_tabs(void) {
    fill(0, 0, ui->w, TAB_H, C(45,49,62));
    const char* tabs[] = {"Projects","Generation","Simulation","Map View","Lorebook","Export"};
    for (int i = 0; i < 6; i++) {
        int x = 10 + i*200;
        int active = (i == ui->cur_tab);
        SDL_Color bg = active ? C(70,74,84) : C(55,59,72);
        fill(x, 5, 190, 40, bg);
        if (active) {
            SDL_SetRenderDrawColor(ui->rnd, 233,69,96,255);
            SDL_RenderDrawRect(ui->rnd, &(SDL_Rect){x, 5, 190, 40});
        }
        txt(tabs[i], x + 10, 12, C(active?233:200, active?69:200, active?96:200));
    }
}

static void draw_status(void) {
    fill(0, ui->h - STAT_H, ui->w, STAT_H, C(35,39,50));
    snprintf(tmp, sizeof(tmp), "MapGenerator | Seed:%u | Map:%ux%u | Year:%u | Countries:%u | Settlements:%u",
             ui->cfg.generation.seed, ui->cfg.generation.dimensions.width, ui->cfg.generation.dimensions.height,
             ui->world ? ui->world->current_year : 0, ui->world ? ui->world->country_count : 0,
             ui->world ? ui->world->settlement_count : 0);
    txt(tmp, 10, ui->h - STAT_H + 5, C(180,180,180));
}

static void draw_progress(void) {
    if (ui->progress <= 0 || ui->progress >= 1) return;
    int bx = 100, by = ui->h - STAT_H - 50, bw = ui->w - 200, bh = 30;
    fill(bx, by, bw, bh, C(233,69,96));
    fill(bx, by, (int)(bw * ui->progress), bh, C(100,180,100));
    snprintf(tmp, sizeof(tmp), "%s (%.0f%%)", ui->stage ? ui->stage : "Loading", ui->progress * 100);
    txt(tmp, bx + 10, by + 6, C(255,255,255));
}

static void tab_projects(void) {
    clr_btn();
    int y = TAB_H + 30;
    txt("MapGenerator - Projects", 20, y, C(233,69,96));
    y += 50;
    txt("Project Directory:", 20, y, C(220,220,220));
    y += 30;
    fill(20, y, 400, 30, C(45,49,62));
    txt("./projects", 30, y + 8, C(200,200,200));
    reg_btn(430, y, 80, 30, "Browse", NULL);
    y += 50;
    txt("Create New Project:", 20, y, C(220,220,220));
    y += 35;
    reg_btn(20, y, 150, 35, "New World", do_gen);
    y += 60;
    txt("Recent Projects:", 20, y, C(220,220,220));
    y += 30;
    fill(20, y, 350, 30, C(45,49,62));
    txt("  No projects yet", 30, y + 8, C(150,150,150));
}

static void tab_generation(void) {
    clr_btn();
    int y = TAB_H + 30;
    txt("Generation Settings", 20, y, C(233,69,96));
    y += 50;
    txt("Map Configuration:", 20, y, C(220,220,220));
    y += 35;
    snprintf(tmp, sizeof(tmp), "Seed: %u", ui->cfg.generation.seed);
    txt(tmp, 40, y, C(200,200,200));
    reg_btn(350, y - 3, 80, 25, "Random", do_gen);
    y += 35;
    snprintf(tmp, sizeof(tmp), "Map Size: %u x %u units", ui->cfg.generation.dimensions.width, ui->cfg.generation.dimensions.height);
    txt(tmp, 40, y, C(200,200,200));
    y += 35;
    snprintf(tmp, sizeof(tmp), "Aspect Ratio: %s", ui->cfg.generation.dimensions.aspect_ratio);
    txt(tmp, 40, y, C(200,200,200));
    y += 50;
    txt("World Parameters:", 20, y, C(220,220,220));
    y += 35;
    snprintf(tmp, sizeof(tmp), "Continents: %u", ui->cfg.generation.continent_count);
    txt(tmp, 40, y, C(200,200,200));
    y += 30;
    snprintf(tmp, sizeof(tmp), "Ocean Level: %u%%", ui->cfg.generation.ocean_level);
    txt(tmp, 40, y, C(200,200,200));
    y += 50;
    txt("Quality Preset:", 20, y, C(220,220,220));
    y += 30;
    reg_btn(40, y, 80, 28, "Fast", NULL);
    reg_btn(130, y, 80, 28, "Standard", NULL);
    reg_btn(220, y, 80, 28, "High", NULL);
    y += 60;
    reg_btn(ui->w/2 - 90, y, 180, 45, "Generate World", do_gen);
}

static void tab_simulation(void) {
    clr_btn();
    int y = TAB_H + 30;
    txt("Simulation Settings", 20, y, C(233,69,96));
    y += 50;
    snprintf(tmp, sizeof(tmp), "Simulation Years: %u", ui->cfg.simulation.simulation_years);
    txt(tmp, 40, y, C(200,200,200));
    y += 35;
    snprintf(tmp, sizeof(tmp), "Event Frequency: Every %u years", ui->cfg.simulation.event_frequency);
    txt(tmp, 40, y, C(200,200,200));
    y += 35;
    snprintf(tmp, sizeof(tmp), "War Frequency: %u", ui->cfg.simulation.war_frequency);
    txt(tmp, 40, y, C(200,200,200));
    y += 35;
    snprintf(tmp, sizeof(tmp), "Disaster Frequency: %u", ui->cfg.simulation.disaster_frequency);
    txt(tmp, 40, y, C(200,200,200));
    y += 50;
    txt("Story Length:", 20, y, C(220,220,220));
    y += 30;
    reg_btn(40, y, 80, 28, "Short", NULL);
    reg_btn(130, y, 80, 28, "Medium", NULL);
    reg_btn(220, y, 80, 28, "Long", NULL);
    y += 60;
    reg_btn(ui->w/2 - 100, y, 200, 45, "Simulate History", do_sim);
}

static void tab_map(void) {
    clr_btn();
    int sw = 260, mx = sw + 30, my = TAB_H + 20, mw = ui->w - sw - 50, mh = ui->h - TAB_H - STAT_H - 40;
    fill(sw + 15, TAB_H + 10, 1, ui->h - TAB_H - STAT_H - 20, C(233,69,96));
    fill(sw + 25, my, sw - 20, ui->h - TAB_H - STAT_H - 40, C(45,49,62));
    txt("Map Controls", sw + 35, my + 10, C(233,69,96));
    int py = my + 45;
    const char* layers[] = {"Terrain","Hydrology","Borders","Names","Religion","Culture","Fantasy"};
    txt("Layers:", sw + 35, py, C(220,220,220)); py += 25;
    for (int i = 0; i < 7; i++) {
        txt(layers[i], sw + 45, py, C(200,200,200));
        fill(sw + 180, py + 3, 60, 16, C(80,180,100));
        py += 26;
    }
    py += 20;
    txt("Info:", sw + 35, py, C(220,220,220)); py += 25;
    if (ui->world) {
        snprintf(tmp, sizeof(tmp), "Countries: %u", ui->world->country_count);
        txt(tmp, sw + 45, py, C(180,180,180)); py += 22;
        snprintf(tmp, sizeof(tmp), "Settlements: %u", ui->world->settlement_count);
        txt(tmp, sw + 45, py, C(180,180,180)); py += 22;
        snprintf(tmp, sizeof(tmp), "Religions: %u", ui->world->religion_count);
        txt(tmp, sw + 45, py, C(180,180,180)); py += 22;
        snprintf(tmp, sizeof(tmp), "Events: %u", ui->world->event_count);
        txt(tmp, sw + 45, py, C(180,180,180));
    }
    fill(mx, my, mw, mh, C(25,35,55));
    SDL_SetRenderDrawColor(ui->rnd, 80,80,100,255);
    SDL_RenderDrawRect(ui->rnd, &(SDL_Rect){mx, my, mw, mh});
    if (ui->world && ui->world->tiles) {
        u32 ww = ui->cfg.generation.dimensions.width;
        u32 wh = ui->cfg.generation.dimensions.height;
        if (ww > 800) ww = 800;
        if (wh > 800) wh = 800;
        f32 sc = (mw < mh) ? (f32)mw / (f32)ww : (f32)mh / (f32)wh;
        if (sc > 2) sc = 2;
        u32 ox = mx + (mw - ww*sc)/2;
        u32 oy = my + (mh - wh*sc)/2;
        u32 st = sc < 0.5 ? 20 : sc < 1 ? 10 : 5;
        for (u32 gy = 0; gy < wh; gy += st) {
            for (u32 gx = 0; gx < ww; gx += st) {
                u32 idx = gy * ui->cfg.generation.dimensions.width + gx;
                if (idx >= ui->world->tile_count) continue;
                Tile* t = &ui->world->tiles[idx];
                SDL_Color c;
                switch (t->biome) {
                    case BIOME_OCEAN: c = C(25,75,130); break;
                    case BIOME_PLAINS: c = C(100,160,70); break;
                    case BIOME_FOREST: c = C(45,100,40); break;
                    case BIOME_DESERT: c = C(200,180,120); break;
                    case BIOME_MOUNTAINS: c = C(120,120,120); break;
                    case BIOME_HILLS: c = C(90,130,60); break;
                    case BIOME_TUNDRA: c = C(180,190,200); break;
                    case BIOME_SWAMP: c = C(70,90,55); break;
                    default: c = C(80,80,80);
                }
                fill(ox + gx*sc, oy + gy*sc, st*sc + 1, st*sc + 1, c);
            }
        }
        snprintf(tmp, sizeof(tmp), "World: %ux%u Seed: %u", ww, wh, ui->cfg.generation.seed);
        txt(tmp, mx + 5, my + 5, C(200,200,200));
    } else {
        txt("No world. Press 'Generate World' or Ctrl+G", mx + mw/2 - 120, my + mh/2, C(200,200,200));
    }
}

static void tab_lorebook(void) {
    clr_btn();
    int y = TAB_H + 20;
    fill(20, y, ui->w - 40, 50, C(45,49,62));
    txt("Search:", 30, y + 15, C(220,220,220));
    fill(100, y + 10, 300, 30, C(35,39,50));
    txt("Type to search...", 110, y + 17, C(120,120,120));
    reg_btn(420, y + 10, 60, 30, "Go", NULL);
    y += 70;
    txt("Categories:", 20, y, C(220,220,220)); y += 30;
    const char* cats[] = {"All","History","Geography","Characters","Religion","Culture","Fantasy"};
    for (int i = 0; i < 7; i++) reg_btn(20 + i*95, y, 85, 25, cats[i], NULL);
    y += 40;
    if (ui->world) {
        snprintf(tmp, sizeof(tmp), "Statistics: %u Events | %u Heroes | %u Religions",
                 ui->world->event_count, ui->world->hero_count, ui->world->religion_count);
        txt(tmp, 20, y, C(200,200,200)); y += 35;
        txt("Recent Events:", 20, y, C(220,220,220)); y += 30;
        for (u32 i = 0; i < ui->world->event_count && i < 8 && y < ui->h - 100; i++) {
            HistoricalEvent* ev = &ui->world->events[i];
            snprintf(tmp, sizeof(tmp), "- %s (Year %u)", ev->name, ev->start_year);
            txt(tmp, 40, y, C(180,180,180)); y += 22;
        }
    } else txt("Generate a world first.", 20, y, C(180,180,180));
}

static void tab_export(void) {
    clr_btn();
    int y = TAB_H + 30;
    txt("Export Map", 20, y, C(233,69,96)); y += 50;
    txt("Format:", 20, y, C(220,220,220)); y += 30;
    const char* fmt[] = {"PNG","JPEG","SVG","GeoJSON","PDF"};
    for (int i = 0; i < 5; i++) {
        if (i == 0) reg_btn(20 + i*100, y, 90, 32, fmt[i], do_export_png);
        else reg_btn(20 + i*100, y, 90, 32, fmt[i], NULL);
    }
    y += 50;
    txt("Quality:", 20, y, C(220,220,220)); y += 30;
    reg_btn(20, y, 90, 30, "1x Fast", NULL);
    reg_btn(120, y, 90, 30, "2x Normal", NULL);
    reg_btn(220, y, 90, 30, "4x High", NULL);
    y += 50;
    txt("Click PNG to export current map to file", 20, y, C(150,150,150));
}

static void render(void) {
    SDL_SetRenderDrawColor(ui->rnd, 32,34,46,255);
    SDL_RenderClear(ui->rnd);
    draw_tabs();
    switch (ui->cur_tab) {
        case 0: tab_projects(); break;
        case 1: tab_generation(); break;
        case 2: tab_simulation(); break;
        case 3: tab_map(); break;
        case 4: tab_lorebook(); break;
        case 5: tab_export(); break;
    }
    for (int i = 0; i < bc; i++) draw_btn(i);
    draw_progress();
    draw_status();
    SDL_RenderPresent(ui->rnd);
}

int ui_run(const char* p, const char* n) {
    (void)p; (void)n;
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;
    if (TTF_Init() < 0) { SDL_Quit(); return 1; }
    ui = calloc(1, sizeof(UI));
    ui->w = WIN_W; ui->h = WIN_H;
    ui->cur_tab = 0;
    ui->running = 1;
    ui->win = SDL_CreateWindow("MapGenerator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_W, WIN_H, SDL_WINDOW_RESIZABLE);
    ui->rnd = SDL_CreateRenderer(ui->win, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_PRESENTVSYNC);
    const char* fonts[] = {"/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf","/usr/share/fonts/dejavu/DejaVuSans.ttf"};
    for (int i = 0; i < 2 && !ui->fnt; i++) ui->fnt = TTF_OpenFont(fonts[i], 16);
    ui->cfg.generation.seed = get_random_seed();
    srand(ui->cfg.generation.seed);
    ui->cfg.generation.dimensions.width = 800;
    ui->cfg.generation.dimensions.height = 600;
    strcpy(ui->cfg.generation.dimensions.aspect_ratio, "4:3");
    ui->cfg.generation.continent_count = 5;
    ui->cfg.simulation.simulation_years = 100;
    while (ui->running) { upd(); render(); SDL_Delay(16); }
    if (ui->world) world_destroy(ui->world);
    if (ui->fnt) TTF_CloseFont(ui->fnt);
    if (ui->rnd) SDL_DestroyRenderer(ui->rnd);
    if (ui->win) SDL_DestroyWindow(ui->win);
    free(ui); ui = NULL;
    TTF_Quit(); SDL_Quit(); return 0;
}

void ui_show_progress(const char* s, float p) { if (ui) { ui->stage = s; ui->progress = p; } }
void ui_switch_tab(int t) { if (ui && t >= 0 && t < 6) ui->cur_tab = t; }
void ui_show_error(const char* m) { if (ui && ui->win) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", m, ui->win); }
void ui_show_info(const char* m) { if (ui && ui->win) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Info", m, ui->win); }
void ui_register_button(int i, void (*c)(void)) { (void)i; (void)c; }
