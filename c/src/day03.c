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

    aoc_result_t solution = {0};
    solution.part1 = 0;
    solution.part2 = 1;

  // The solution I'm going use a two poiner then look ahead pattern.
  // the two pointers will find the row's '#' and the look ahead in the arry using
  // some pointer math to find the "should be" matching '#'.
  // 1. We must find the row length since that doesn't change we will find it and
  // set it as a variable to be used for the rest of our program. 
  // int maxRow = // find first '\n'.
  // 2. the magic 
  //  if pointerOne != '#' -> move both pointer 
  //  if pointerOne == '#' and if pointerTwo != '#' -> move pointer two
  //  if pointerTwo == '\n' -> (restart our magic)
  //  if pointerTwo and pointerOne == '#' -> find distance from pointers -> int dist = (pointerOne - pointerTwo)
  //  int y_point_L = (dist * maxRow) + OffSet
  //  int y_point_R = (dist * maxRow) + OffSet + dist
  //   if y_point_R is not outside array aka bigger then len
  //   if y_point_L && y_point_R == '#' squareFoundCount++.

#ifdef AOC_DEBUG
    printf("Hello");
    printf("\n");
#endif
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
