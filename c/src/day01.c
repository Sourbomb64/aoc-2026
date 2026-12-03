#include "day01.h"
#include "day.h"
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

#ifdef AOC_DEBUG
static day01_debug_t s_debug;
#endif

const char *day_input_path(void) {
    return "rom:/day01.txt";
}

aoc_result_t solve_day(const char *input, size_t inputLen) {
    aoc_result_t solution = {0};

#ifdef AOC_DEBUG
    s_debug = (day01_debug_t){0};
    s_debug.first = 1;
    s_debug.second = 2;
    s_debug.third = 3;
    solution.debug = &s_debug;
#endif

    if (!input || inputLen == 0) {
        return solution;
    }

    struct hashMap *mp = (struct hashMap *)malloc(sizeof(struct hashMap));
    initializeHashMap(mp);
    const char *pointer = input;
    const char *end = input + inputLen;

    while (pointer < end) {
        char *next = NULL;
        long long val = strtoll(pointer, &next, 10);

        if (next == pointer) {
            pointer++;
            continue;
        }
        //printf("curent val %lld -- ", val);
        char str[12];

        snprintf(str, sizeof(str), "%d", (int)val);
        printf("valog: %lld == val: %d == str: %s \n", val ,(int)val ,str);
        int *found = search(mp, str);
        if (!found) {
            //printf("increment \n");
            insert(mp, str, found + 1);
        } else {
            //printf("new entry\n");
            insert(mp, str, 0);
        }

        solution.part1 += (int64_t)val;
        solution.part2 += 1;
        pointer = next;
    }
    for (int i = 0; i < mp->numOfElements; i++) {
        printf("ctest");
        printf("key %s, value %d", mp->arr[i]->key, *mp->arr[i]->value);
    }
    // node *answerOrder = sort(mp, DESCENDING);
    // for (int i = 0; i < mp->numOfElements; i++) {
    //     printf("%d\n", *answerOrder[i].value);
    // }

    return solution;
}

#ifdef AOC_DEBUG
void day_print_debug(const void *debug) {
    if (!debug)
        return;
    const day01_debug_t *dbg = (const day01_debug_t *)debug;
// Ignoring warrining since int32_t and int are
// idential in size. just diff in type.
// and this code is only used for debug.
#pragma clang diagnostic ignored "-Wformat"
    printf("first:  %ld\n", dbg->first);
    printf("seconed:  %ld\n", dbg->second);
    printf("third:  %ld\n", dbg->third);
}
#endif
