#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/mapgenerator.h"
#include "../include/world_types.h"
#include "../include/entities.h"
#include "core/core.h"
#include "world/world.h"
#include "db/database.h"
#include "ui/ui.h"

static void print_banner(void) {
    printf("╔═══════════════════════════════════════════════════════╗\n");
    printf("║                                                           ║\n");
    printf("║     ███╗   ███╗███████╗██████╗  ██████╗ ███████╗           ║\n");
    printf("║     ████╗ ████║██╔════╝██╔══██╗██╔═══██╗██╔════╝           ║\n");
    printf("║     ██╔████╔██║█████╗  ██████╔╝██║   ██║███████╗           ║\n");
    printf("║     ██║╚██╔╝██║██╔══╝  ██╔══██╗██║   ██║╚════██║           ║\n");
    printf("║     ██║ ╚═╝ ██║███████╗██████╔╝╚██████╔╝███████║           ║\n");
    printf("║     ╚═╝     ╚═╝╚══════╝╚═════╝  ╚═════╝ ╚══════╝           ║\n");
    printf("║                                                           ║\n");
    printf("║          FANTASY WORLD MAP GENERATOR                       ║\n");
    printf("║          Version %s by %s                ║\n", VERSION, AUTHOR);
    printf("║                                                           ║\n");
    printf("╚═══════════════════════════════════════════════════════╝\n");
    printf("\n");
}

static void print_usage(const char* program) {
    printf("Usage: %s [OPTIONS]\n\n", program);
    printf("Options:\n");
    printf("  -h, --help          Show this help message\n");
    printf("  -v, --version       Show version information\n");
    printf("  -p, --project DIR   Open or create project in DIR\n");
    printf("  -n, --new NAME      Create new project with NAME\n");
    printf("  -g, --generate      Start generation immediately\n");
    printf("  --no-gui            Run in headless mode (CLI only)\n");
    printf("  --verbose           Enable verbose output\n");
    printf("\n");
}

int main(int argc, char** argv) {
    bool headless = false;
    bool verbose = false;
    bool auto_generate = false;
    char* project_path = NULL;
    char* new_project_name = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_banner();
            print_usage(argv[0]);
            return 0;
        }
        else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            printf("MapGenerator %s\n", VERSION);
            return 0;
        }
        else if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--project") == 0) {
            if (i + 1 < argc) {
                project_path = argv[++i];
            }
        }
        else if (strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--new") == 0) {
            if (i + 1 < argc) {
                new_project_name = argv[++i];
            }
        }
        else if (strcmp(argv[i], "-g") == 0 || strcmp(argv[i], "--generate") == 0) {
            auto_generate = true;
        }
        else if (strcmp(argv[i], "--no-gui") == 0) {
            headless = true;
        }
        else if (strcmp(argv[i], "--verbose") == 0) {
            verbose = true;
        }
    }

    print_banner();

    if (verbose) {
        printf("[INFO] MapGenerator starting...\n");
        printf("[INFO] Seed: %u\n", (unsigned int)time(NULL));
    }

    if (headless) {
        printf("[HEADLESS MODE] CLI operations only\n");
        printf("[INFO] Headless mode not fully implemented yet\n");
        return 1;
    }

    printf("[INFO] Initializing subsystems...\n");

    if (!core_init()) {
        fprintf(stderr, "[ERROR] Failed to initialize core subsystem\n");
        return 1;
    }

    if (!database_init()) {
        fprintf(stderr, "[ERROR] Failed to initialize database subsystem\n");
        core_shutdown();
        return 1;
    }

    if (!world_init()) {
        fprintf(stderr, "[ERROR] Failed to initialize world subsystem\n");
        database_shutdown();
        core_shutdown();
        return 1;
    }

    printf("[INFO] All subsystems initialized successfully\n");
    printf("[INFO] Starting UI...\n");

    int result = ui_run(project_path, new_project_name);

    printf("[INFO] Shutting down...\n");

    world_shutdown();
    database_shutdown();
    core_shutdown();

    printf("[INFO] Goodbye!\n");

    return result;
}
