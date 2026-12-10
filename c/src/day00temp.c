#include "day.h"
#include <stdio.h>

#ifdef AOC_DEBUG
// #include "day0x.h"
// static day0x_debug_t s_debug;
#endif

const char *day_input_path(void) {
    return "rom:/day02.txt";
}

aoc_result_t solve_day(const char *input, size_t len) {


#ifdef AOC_DEBUG
    printf("Hello");
    printf("\n");
#endif
    aoc_result_t solution = {0};
    solution.part1 = 0;
    solution.part2 = 1;
#ifdef AOC_DEBUG
    //s_debug.part1 = 1;
    //s_debug.part2 = 0;
    //solution.debug = &s_debug;
#endif
    return solution;
}


#ifdef AOC_DEBUG
void day_print_debug(const void *debug) {
    if (!debug)
        return;
}
#endif
