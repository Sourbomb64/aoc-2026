#include "day01.h"
#include "day.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#ifdef AOC_DEBUG
static day01_debug_t s_debug;
#endif

typedef struct {
    long long int key;
    int value;
} valCount;

typedef struct {
    valCount *items;
    size_t count;
    size_t capacity;
} valList;

size_t searchList(valList list, long long int key) {
    if (list.items == NULL)
        return SIZE_MAX;

    for (size_t x = 0; x <= list.count; x++) {
        if (list.items[x].key == key) {
            return x;
        }
    }
    return SIZE_MAX;
}

void printList(valList list) {
    for (size_t x = 0; x <= list.count; x++) {
        printf("index:%llu key:%lld value:%d \n", (unsigned long long)x, list.items[x].key,
               list.items[x].value);
    }
}

int apppend(valList *list, valCount item) {
    if (list->count >= list->capacity) {
        if (list->capacity == 0) {
            list->capacity = 256;
        } else {
            list->capacity *= 2;
        }

        void *tmp = realloc(list->items, list->capacity * sizeof(*list->items));
        // if realloc fails then there is no point to go on
        if (tmp == NULL) {
            return -1;
        }
        list->items = tmp;
    }
    list->items[list->count++] = item;
    return 1;
}

void top3Sort(valList *list, valCount sorted[static 3]) {
    for (size_t x = 0; x <= list->count; x++) {
        if (list->items[x].value > sorted[0].value) {
            sorted[2] = sorted[1];
            sorted[1] = sorted[0];
            sorted[0] = list->items[x];
        } else if (list->items[x].value > sorted[1].value) {
            sorted[2] = sorted[1];
            sorted[1] = list->items[x];
        } else if (list->items[x].value > sorted[2].value) {
            sorted[2] = list->items[x];
        }
    printf("top - 1st:%lld 2nd:%lld  3rd:%lld\n", sorted[0].key, sorted[1].key, sorted[2].key);
    }
}

void bottom3Sort(valList *list, valCount sorted[static 3]) {
    for (size_t x = 0; x <= list->count; x++) {
        if (list->items[x].value < sorted[0].value) {
            sorted[2] = sorted[1];
            sorted[1] = sorted[0];
            sorted[0] = list->items[x];
        } else if (list->items[x].value < sorted[1].value) {
            sorted[2] = sorted[1];
            sorted[1] = list->items[x];
        } else if (list->items[x].value < sorted[2].value) {
            sorted[2] = list->items[x];
        }
    printf("bottom - 1st:%lld 2nd:%lld  3rd:%lld\n", sorted[0].key, sorted[1].key, sorted[2].key);
    }
}

const char *day_input_path(void) {
    return "rom:/day01.txt";
}

aoc_result_t solve_day(const char *input, size_t inputLen) {
    aoc_result_t solution = {0};
    valList list = {NULL, 0, 0};

    if (!input || inputLen == 0) {
        return solution;
    }

    const char *pointer = input;
    const char *end = input + inputLen;

    while (pointer < end) {
        char *next = NULL;
        long long val = strtoll(pointer, &next, 10);

        if (next == pointer) {
            pointer++;
            continue;
        }
        size_t found = searchList(list, val);
        if (found == SIZE_MAX) {
            valCount newItem = {val, 1};
            apppend(&list, newItem);
        } else {
            list.items[found].value++;
        }
        pointer = next;
    }

    printList(list);
    valCount fillThis[3] = {0};
    valCount leastCommon[3] = {
    {.key = 0, .value = INT_MAX},
    {.key = 1, .value = INT_MAX},
    {.key = 2, .value = INT_MAX}
  };
    top3Sort(&list, fillThis);
    bottom3Sort(&list, leastCommon);
#ifdef AOC_DEBUG
    s_debug = (day01_debug_t){0};
    s_debug.first = fillThis[0].key;
    s_debug.second = fillThis[1].key;
    s_debug.third = fillThis[2].key;
    solution.debug = &s_debug;
#endif
    solution.part1 = (fillThis[0].key * fillThis[1].key * fillThis[2].key);
    solution.part2 = (leastCommon[0].key * leastCommon[1].key * leastCommon[2].key);
    return solution;
}

#ifdef AOC_DEBUG
void day_print_debug(const void *debug) {
    if (!debug)
        return;
//    const day01_debug_t *dbg = (const day01_debug_t *)debug;
// Ignoring warrining since int32_t and int are
// idential in size. just diff in type.
// and this code is only used for debug.
//#pragma clang diagnostic ignored "-Wformat"
//    printf("first:  %ld\n", dbg->first);
//    printf("seconed:  %ld\n", dbg->second);
//    printf("third:  %ld\n", dbg->third);
}
#endif
