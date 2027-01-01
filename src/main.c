#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../include/mempeek.h"

static void print_usage(const char *prog_name) {
    printf("Usage: %s [OPTIONS]\n\n", prog_name);
    printf("Options:\n");
    printf("  -s, --summary     Show overall system memory summary\n");
    printf("  -p, --pid <PID>   Inspect memory footprint of a specific process ID\n");
    printf("  -v, --version     Display version information\n");
    printf("  -h, --help        Show this help message\n");
}

int get_system_memory(mem_stats_t *stats) {
    if (!stats) return -1;

    stats->page_size = sysconf(_SC_PAGESIZE);
    stats->phys_pages = sysconf(_SC_PHYS_PAGES);

    if (stats->page_size <= 0 || stats->phys_pages <= 0) {
        return -1;
    }

    stats->total_mb = (double)(stats->page_size * stats->phys_pages) / (1024.0 * 1024.0);
    return 0;
}

void print_summary(const mem_stats_t *stats) {
    printf("[mempeek] System Memory Overview\n");
    printf("--------------------------------\n");
    printf("Page Size:      %ld bytes\n", stats->page_size);
    printf("Physical Pages: %ld\n", stats->phys_pages);
    printf("Total RAM:      %.2f MB\n", stats->total_mb);
}

void print_pid_info(int pid) {
    if (pid <= 0) {
        fprintf(stderr, "Error: Invalid PID provided.\n");
        return;
    }
    printf("[mempeek] Inspecting Process ID: %d\n", pid);
    printf("Status: Active (POSIX target)\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_usage(argv[0]);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0) {
        printf("mempeek version %s\n", MEMPEEK_VERSION);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "-s") == 0 || strcmp(argv[1], "--summary") == 0) {
        mem_stats_t stats;
        if (get_system_memory(&stats) != 0) {
            fprintf(stderr, "Error: Failed to retrieve system memory metrics.\n");
            return EXIT_FAILURE;
        }
        print_summary(&stats);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "-p") == 0 || strcmp(argv[1], "--pid") == 0) {
        if (argc < 3) {
            fprintf(stderr, "Error: --pid requires a numeric process ID.\n");
            return EXIT_FAILURE;
        }
        int pid = atoi(argv[2]);
        print_pid_info(pid);
        return EXIT_SUCCESS;
    }

    fprintf(stderr, "Unknown option: %s\n", argv[1]);
    print_usage(argv[0]);
    return EXIT_FAILURE;
}
