#ifndef DAY_H
#define DAY_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    int64_t part1;
    int64_t part2;
#ifdef AOC_DEBUG
    void *debug;
#endif
} aoc_result_t;

aoc_result_t solve_day(const char *input, size_t len);
const char *day_input_path(void);

#ifdef AOC_DEBUG
void day_print_debug(const void *debug);
#endif

#endif
