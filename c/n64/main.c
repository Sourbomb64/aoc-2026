#include <libdragon.h>
#include <n64sys.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include "day.h"

int main(void) {
    console_init();
    debug_init_isviewer();
    dfs_init(DFS_DEFAULT_LOCATION);

    struct mallinfo mi = mallinfo();
    size_t total_ram = get_memory_size();

    FILE *filePtr = fopen(day_input_path(), "rb");
    if (!filePtr) {
        printf("Failed to open %s\n", day_input_path());
        while (1) {
        }
    }

    fseek(filePtr, 0, SEEK_END);
    size_t fileLen = (size_t)ftell(filePtr);
    fseek(filePtr, 0L, SEEK_SET);

    char *fileBufPtr = malloc(fileLen + 1);
    fread(fileBufPtr, 1, fileLen, filePtr);
    fileBufPtr[fileLen] = '\0';
    fclose(filePtr);

    uint64_t stopWatchStart = get_ticks_ms();
    aoc_result_t answer = solve_day(fileBufPtr, fileLen);
    uint64_t stopWatchElapsed = get_ticks_ms() - stopWatchStart;

#ifdef AOC_DEBUG
    if (answer.debug) {
        day_print_debug(answer.debug);
    }
#endif

    printf("Part 1: %lld\n", (long long)answer.part1);
    printf("Part 2: %lld\n", (long long)answer.part2);
    printf("Time:   %llu ms\n", (unsigned long long)stopWatchElapsed);
    printf("=== Memory Usage ===\n");
    printf("Total RDRAM:   %u KB\n", total_ram / 1024);
    printf("Heap Allocated: %d KB\n", mi.uordblks / 1024);
    printf("Heap Free Pool: %d KB\n", mi.fordblks / 1024);
    printf("Heap Arena:     %d KB\n", mi.arena / 1024);

    free(fileBufPtr);

    while (1) {
    }
}
