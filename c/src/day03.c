#include "day.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#ifdef AOC_DEBUG
// #include "day0x.h"
// static day0x_debug_t s_debug;
#endif

const char *day_input_path(void) {
    return "rom:/day02.txt";
}

bool checkAhead(const char *input, size_t distance, size_t maxRow, int offSet) {
    bool leftCheck = false;
    bool rightCheck = false;
    size_t y_point_L = (distance * maxRow) + offSet;
    size_t y_point_R = (distance * maxRow) + offSet + distance;
#ifdef AOC_DEBUG
    printf("Checking  Left index  : %d\n", y_point_L);
    printf("Checking Right index  : %d\n", y_point_R);
#endif
    if (input[y_point_L] == '#')
        leftCheck = true;
    if (input[y_point_R] == '#')
        rightCheck = true;
    return (leftCheck == rightCheck);
}

aoc_result_t solve_day(const char *input, size_t len) {

    // The solution I'm going use a two poiner then look ahead pattern.
    // the two pointers will find the row's '#' and the look ahead in the arry using
    // some pointer math to find the "should be" matching '#'.
    // 1. We must find the row length since that doesn't change we will find it and
    // set it as a variable to be used for the rest of our program.
    // int maxRow = // find first '\n'.

    const char *found = strchr(input, '\n');
    const char *end = input + len;

    if (found == NULL) {
        printf("Error could not find our row's Max");
    }
    size_t maxRow = (size_t)(found - input);

    aoc_result_t solution = {0};
    const char *pointerOne = input;
    const char *pointerTwo = input;
    int offSet = 0;
    int foundSqaures = 0;

  // we can quit one row early as doing the final row we'll never find anything.
    while (pointerOne < end) {
#ifdef AOC_DEBUG
    printf("==== Status ====\n");
    printf("Found Sqaures  : %d\n", foundSqaures);
    printf("Off set from the right: %d\n", offSet);
    printf("Pointer One on index  : %d\n",(pointerOne - input));
#endif
        if (*pointerOne == '#') {
            pointerTwo++;
            while (*pointerTwo != '\n') {
#ifdef AOC_DEBUG
    printf("Pointer Two on index : %d\n",(pointerTwo - input));
#endif
                if (*pointerTwo == '#' &&
                    checkAhead(input, (pointerTwo - pointerOne), maxRow, offSet)) {
                    foundSqaures++;
                }
                pointerTwo++;
            }
            pointerOne++;
            pointerTwo = pointerOne;
            offSet++;
        } else if (*pointerOne == '\n') {
            pointerOne++;
            pointerTwo++;
            offSet = 0;
        } else if (*pointerOne != '#') {
            pointerOne++;
            pointerTwo++;
            offSet++;
        }
    }

    // 2. the magic
    //  if pointerOne != '#' -> move both pointer
    //  if pointerOne == '#' and if pointerTwo != '#' -> move pointer two
    //  if pointerTwo == '\n' -> (restart our magic)
    //  if pointerTwo and pointerOne == '#' -> find distance from pointers -> int dist = (pointerOne
    //  - pointerTwo)     //   if y_point_R is not outside array aka bigger then len
    //   if y_point_L && y_point_R == '#' squareFoundCount++.

    solution.part1 = foundSqaures;
    solution.part2 = 0;
#ifdef AOC_DEBUG
    // s_debug.part1 = 1;
    // s_debug.part2 = 0;
    // solution.debug = &s_debug;
#endif

    return solution;
}

#ifdef AOC_DEBUG
void day_print_debug(const void *debug) {
    if (!debug)
        return;
}
#endif
