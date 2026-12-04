#include <libdragon.h>
#include <n64sys.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include "day.h"
#include "utils.h"

int main(void) {
    // Basic libdragon stuff
    console_init();
    debug_init_isviewer();
    dfs_init(DFS_DEFAULT_LOCATION);

    // used to see ram Usage
    struct mallinfo mi = mallinfo();
    size_t total_ram = get_memory_size();

    // read from file
    fileBuffer file = makeFilePointer(day_input_path());

    // start timer
    uint64_t stopWatchStart = get_ticks_ms();
    // calling out the advent of Code day
    aoc_result_t answer = solve_day(file.filePointer, file.fileLength);
    // end timer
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

    while (1) {
    }
}
