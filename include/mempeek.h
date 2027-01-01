#ifndef MEMPEEK_H
#define MEMPEEK_H

#include <stddef.h>

#define MEMPEEK_VERSION "0.1.0"

typedef struct {
    long page_size;
    long phys_pages;
    double total_mb;
} mem_stats_t;

int get_system_memory(mem_stats_t *stats);
void print_summary(const mem_stats_t *stats);
void print_pid_info(int pid);

#endif // MEMPEEK_H
