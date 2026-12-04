#include "day.h"
#include <stdio.h>
#include <stdlib.h>

const char *day_input_path(void) {
    return "rom:/day02.txt";
}

aoc_result_t solve_day(const char *input, size_t len) {

    aoc_result_t solution = {0};

    if (!input || len == 0) {
        return solution;
    }
    const char *pointer = input;
    const char *end = input + len;
    int currentLocation = 0;
    int nextLocation;
    int traveled = 0;

    while (pointer < end) {
        switch (*pointer) {
        case 'r':
            nextLocation = 0;
            break;
        case 'o':
            nextLocation = 1;
            break;
        case 'y':
            nextLocation = 2;
            break;
        case 'g':
            nextLocation = 3;
            break;
        case 'b':
            nextLocation = 4;
            break;
        case 'v':
            nextLocation = 5;
            break;
        default:
            nextLocation = -1;
            break;
        }

        printf("currentLocation %d \nnextLocation %d \n", currentLocation, nextLocation);
        if (nextLocation == -1)
            break;
        if (currentLocation == nextLocation) {
            traveled += 6;
        } else if (currentLocation < nextLocation) {
            traveled += nextLocation - currentLocation;
            currentLocation = nextLocation;
        } else if (currentLocation > nextLocation) {
            traveled += (6 + nextLocation - currentLocation);
            currentLocation = nextLocation;
        }
        pointer++;
        nextLocation = -1;
        printf("traveled %d \n ====\n", traveled);
    }
    solution.part1 = traveled;
#ifdef AOC_DEBUG
    solution.debug = 0;
#endif
    return solution;
}

#ifdef AOC_DEBUG
void day_print_debug(const void *debug) {
    if (!debug)
        return;
}
#endif
