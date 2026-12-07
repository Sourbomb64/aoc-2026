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
    // Using "Stable Counting Sort" Algorithm for this problem.

    // Max value is know. Only have 'r' - 'v' waypoints.
    int maxVal = 6;
    int *cntArr = (int *)calloc(maxVal + 1, sizeof(int));

#ifdef AOC_DEBUG
    printf("the input:\n");
    for (int i = 0; pointer[i] != '\0'; i++) {
        printf("[%d,%c],", i, pointer[i]);
    }
    printf("\n");
#endif

    // we loop through to count the occurrences of our element store it in cntArr
    const char *firstChar = pointer;
    int index = 0;
    while (pointer < end) {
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

    // Here compute our prefix here we can either have ascending or descending order
    // depending if we prefix sum from the left or right.
    // how many values have a key <= i (Ascending)
    // how many values have a key >= i (Descending)
    for (int i = (maxVal - 1); i >= 0; i--) {
        cntArr[i] += cntArr[i + 1];
    }
    // Code bellow is just for reading to see how Ascending would work
    /*
      for (int i = 1; i <= maxVal; i++) {
          cntArr[i] += cntArr[i - 1];
      }
    */

#ifdef AOC_DEBUG
    printf("output prefix sum (reversied)\n");
    for (int i = 0; i != (maxVal + 1); i++) {
        printf("[%d,%d],", i, cntArr[i]);
    }
    printf("\n");
#endif
    // Placement pass for our answer (going backwards means it's stable)
    /* 
   let's assume the element that have the same key ('r' - 'v') also have some meta data that we are 
   not accounting for but we still the order they are in the list to remain. Like b#1, b#2 and b#3 (#n) 
   being the meta data
   and we need to keep that order. Well with a stable counting sort we pick up the first element (b#3) and
   place it at the right most (or left most) index which 'b' is suppose to be at. BECAUSE we came at the
   array backwards. If we just came at it forward we would have an non-stable counting sort meaning our grouping 
   would end up like this b#3 b#2 b#1. If that meta data was important to the order we now lost it.

   I just did stable sort as I'm already had my pointer at the end.

   No example code i would encourage you check out this video for a better expiations.
  */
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
