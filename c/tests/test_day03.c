#include "unity.h"
#include "day.h"
#include "utils.h"
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

// util
char *test_day_input_path(int index) {
    char *filePath;
    switch (index) {
    case 0:
        filePath = "tests/data/day03-0.txt";
        break;
    case 1:
        filePath = "tests/data/day03-1.txt";
        break;
    case 2:
        filePath = "tests/data/day03-2.txt";
        break;
    case 3:
        filePath = "tests/data/day03-3.txt";
        break;
    default:
        filePath = "tests/data/day03-0.txt";
        break;
    }
    return filePath;
}

// House keeping
void test_day03_input_path(void) {
    TEST_ASSERT_EQUAL_STRING("rom:/day03.txt", day_input_path());
}

void test_day03_empty_input(void) {
    aoc_result_t solution = solve_day("", 0);
    TEST_ASSERT_EQUAL_INT64(0, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}

void test_day03_debug_output(void) {
    const char *sample = "rr";
    aoc_result_t solution = solve_day(sample, strlen(sample));

    TEST_ASSERT_NOT_NULL(solution.debug);
}

void test_day03_happy_path(void) {
    const char *sample = "r";
    aoc_result_t solution = solve_day(sample, strlen(sample));

    TEST_ASSERT_EQUAL_INT64(1, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}

// Real Test
void test_day03_puzzle_test(void) {
    fileBuffer fpZero = makeFilePointer(test_day_input_path(0));
    aoc_result_t solution0 = solve_day(fpZero.filePointer, fpZero.fileLength);

    TEST_ASSERT_EQUAL_INT64(16, solution0.part1);
    TEST_ASSERT_EQUAL_INT64(25, solution0.part2);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_day03_happy_path);
    RUN_TEST(test_day03_empty_input);
    RUN_TEST(test_day03_input_path);
    RUN_TEST(test_day03_debug_output);
    RUN_TEST(test_day03_puzzle_test);
    return UNITY_END();
}
