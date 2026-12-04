#include "unity.h"
#include "day.h"
#include "unity_internals.h"
#include <linux/limits.h>
#include <string.h>
#include <stdlib.h>
#include <day01.h>

void setUp(void) {}
void tearDown(void) {}

char *test_day_input_path(void) {
    return "tests/data/day01.txt";
}

void test_day01_happy_path(void) {
    const char *sample = "10\n20\n30\n";
    aoc_result_t solution = solve_day(sample, strlen(sample));

    TEST_ASSERT_EQUAL_INT64(6000, solution.part1);
    TEST_ASSERT_EQUAL_INT64(6000, solution.part2);
}

void test_day01_empty_input(void) {
    aoc_result_t solution = solve_day("", 0);
    TEST_ASSERT_EQUAL_INT64(0, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}

void test_day01_input_path(void) {
    TEST_ASSERT_EQUAL_STRING("rom:/day01.txt", day_input_path());
}

void test_day01_debug_output(void) {
    const char *sample = "10\n20\n30\n";
    aoc_result_t solution = solve_day(sample, strlen(sample));

    TEST_ASSERT_NOT_NULL(solution.debug);
    const day01_debug_t *dbg = (const day01_debug_t *)solution.debug;
    TEST_ASSERT_EQUAL_INT32(10, dbg->first);
    TEST_ASSERT_EQUAL_INT32(20, dbg->second);
    TEST_ASSERT_EQUAL_INT32(30, dbg->third);
}

void test_day01_puzzle_test(void) {
    FILE *filePtr = fopen(test_day_input_path(), "rb");
    if (!filePtr) {
        printf("Failed to open %s\n", test_day_input_path());
    }

    fseek(filePtr, 0, SEEK_END);
    size_t fileLen = (size_t)ftell(filePtr);
    fseek(filePtr, 0L, SEEK_SET);

    char *fileBufPtr = malloc(fileLen + 1);
    fread(fileBufPtr, 1, fileLen, filePtr);
    fileBufPtr[fileLen] = '\0';
    fclose(filePtr);

    aoc_result_t solution = solve_day(fileBufPtr, fileLen);

    TEST_ASSERT_EQUAL_INT64(186276, solution.part1);
    TEST_ASSERT_EQUAL_INT64(193050, solution.part2);

    const day01_debug_t *dbg = (const day01_debug_t *)solution.debug;
    TEST_ASSERT_EQUAL_INT32(57, dbg->first);
    TEST_ASSERT_EQUAL_INT32(43, dbg->second);
    TEST_ASSERT_EQUAL_INT32(76, dbg->third);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_day01_happy_path);
    RUN_TEST(test_day01_empty_input);
    RUN_TEST(test_day01_input_path);
    RUN_TEST(test_day01_debug_output);
    RUN_TEST(test_day01_puzzle_test);
    return UNITY_END();
}
