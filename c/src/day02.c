#include "day.h"
#include <stdio.h>
#include <stdlib.h>

const char *day_input_path(void) {
    return "rom:/day02.txt";
}

int wayPointValue(char wayPoint) {
    int val;
    switch (wayPoint) {
    case 'r':
        val = 0;
        break;
    case 'o':
        val = 1;
        break;
    case 'y':
        val = 2;
        break;
    case 'g':
        val = 3;
        break;
    case 'b':
        val = 4;
        break;
    case 'v':
        val = 5;
        break;
    default:
        val = -1;
        break;
    }
#ifdef AOC_DEBUG
    printf("the way points value of %c is %d \n", wayPoint, val);
#endif
    return val;
}

int distances(char startLocatoin, char endLocation) {
    int at = wayPointValue(startLocatoin);
    int next = wayPointValue(endLocation);
    int distance = 0;

    if (next == -1) {
#ifdef AOC_DEBUG
        printf("== end ==\n");
#endif
        return 0;
    }
    if (at == next) {
        distance += 6;
    } else if (at < next) {
        distance += next - at;
    } else if (at > next) {
        distance += (6 + next - at);
    }
#ifdef AOC_DEBUG
    printf("the distances of the starting waypoint %c and ending waypoint %c is %d \n<====>\n",
#endif
           startLocatoin, endLocation, distance);
    return distance;
}

int findPathTraveld(const char *pointer, const char *end) {
    int traveled = distances('r', *pointer);
    while (pointer < end) {
        traveled += distances(*pointer, pointer[1]);
        pointer++;
    }
    return traveled;
}

const char *optimizedTraveledPath(const char *pointer, const char *end) {
    while (pointer < end) {
        pointer++;
    }
    return NULL;
}

aoc_result_t solve_day(const char *input, size_t len) {

    aoc_result_t solution = {0};

    if (!input || len == 0) {
        return solution;
    }
    const char *pointer = input;
    const char *end = input + len;
    const char *sortedPointer = optimizedTraveledPath(pointer, end);

    solution.part1 = findPathTraveld(pointer, end);
    solution.part2 = 0; // findPathTraveld(sortedPointer, end);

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
