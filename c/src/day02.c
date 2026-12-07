#include "day.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef AOC_DEBUG
#include "day02.h"
static day02_debug_t s_debug;
#endif

const char *day_input_path(void) {
    return "rom:/day02.txt";
}

int wayPointValue(char wayPoint) {
    int val;
    switch (wayPoint) {
    case 'r':
        val = 6;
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
           startLocatoin, endLocation, distance);
#endif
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

char *optimizedTraveledPath(const char *pointer, const char *end) {
    // Using Stable Counting sort. (not really needed just doing it to learn)
    // as we know how many element are in the arrey (ie wayPoints)
    // we'll use the value of the waypoint as a way 'int' way of represnting our char.

    // Max value is know as we only have 'r' - 'v' commands
    int maxVal = 6;
    // init and creating our occurrences array
    int *cntArr = (int *)calloc(maxVal + 1, sizeof(int));

#ifdef AOC_DEBUG
    printf("the input:\n");
    for (int i = 0; pointer[i] != '\0'; i++) {
        printf("[%d,%c],", i, pointer[i]);
    }
    printf("\n");
#endif

    // value of the waypoint since we start at 'r'
    // cntArr[wayPointValue('r')]++;
    const char *firstChar = pointer;
    int index = 0;
    while (pointer < end) {
        // value of the waypoint at each point along the way.
        int val = wayPointValue(*pointer);
        if (val != -1) {
            cntArr[val]++;
            index++;
        }
        pointer++;
    }

#ifdef AOC_DEBUG
    printf("occurrences of element\n");
    for (int i = 0; i != (maxVal + 1); i++) {
        printf("[%d,%d],", i, cntArr[i]);
    }
    printf("\n");
#endif

    // compute prefix sum (the part i don't understand).
    for (int i = (maxVal - 1); i >= 0; i--) {
        cntArr[i] += cntArr[i + 1];
    }

#ifdef AOC_DEBUG
    printf("output prefix sum (reversied)\n");
    for (int i = 0; i != (maxVal + 1); i++) {
        printf("[%d,%d],", i, cntArr[i]);
    }
    printf("\n");
#endif
    // profit.
    char *ans = (char *)malloc((index + 1) * sizeof(char));
    if (!ans) {
        free(cntArr);
        return NULL;
    }
    while (pointer > firstChar) {
        pointer--;
        int val = wayPointValue(*pointer);
        if (val != -1) {
            cntArr[val]--;
            ans[cntArr[val]] = *pointer;
        }
    }
    ans[index] = '\0';
#ifdef AOC_DEBUG
    printf("ans:%s.", ans);
    printf("\n");
#endif
    free(cntArr);

    return ans;
}

aoc_result_t solve_day(const char *input, size_t len) {

    aoc_result_t solution = {0};

    if (!input || len == 0) {
        return solution;
    }
    const char *unSortedpointer = input;
    const char *lastChar = input + len;
    const char *sortedPointer = optimizedTraveledPath(unSortedpointer, lastChar);
    const char *sortedlastChar = sortedPointer + strlen(sortedPointer);

    solution.part1 = findPathTraveld(unSortedpointer, lastChar);
    solution.part2 = findPathTraveld(sortedPointer, sortedlastChar);

#ifdef AOC_DEBUG
    s_debug.sortedPath = sortedPointer;
    s_debug.unSortedPath = sortedPointer;
    solution.debug = &s_debug;
#endif
    return solution;
}

#ifdef AOC_DEBUG
void day_print_debug(const void *debug) {
    if (!debug)
        return;
}
#endif
