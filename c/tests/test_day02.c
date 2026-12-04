
#include "unity.h"
#include "day.h"
#include "unity_internals.h"
#include "utils.h"
#include <linux/limits.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

char *test_day_input_path(int index) {
    char *filePath;
    switch (index) {
    case 0:
        filePath = "tests/data/day02-0.txt";
        break;
    case 1:
        filePath = "tests/data/day02-1.txt";
        break;
    case 2:
        filePath = "tests/data/day02-2.txt";
        break;
    case 3:
        filePath = "tests/data/day02-3.txt";
        break;
    default:
        filePath = "tests/data/day02-0.txt";
        break;
    }
    return filePath;
}

void test_day02_happy_path(void) {
    const char *sample = "r";
    aoc_result_t solution_same_waypoint = solve_day(sample, strlen(sample));
    const char *sample_1 = "v";
    aoc_result_t solution_higher_waypoint = solve_day(sample_1, strlen(sample_1));
    const char *sample_2 = "or";
    aoc_result_t solution_lower_waypoint = solve_day(sample_2, strlen(sample_2));

    TEST_ASSERT_EQUAL_INT64(6, solution_same_waypoint.part1);
    TEST_ASSERT_EQUAL_INT64(5, solution_higher_waypoint.part1);
    TEST_ASSERT_EQUAL_INT64(6, solution_lower_waypoint.part1);
    // TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}

void test_day02_empty_input(void) {
    aoc_result_t solution = solve_day("", 0);
    TEST_ASSERT_EQUAL_INT64(0, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}

void test_day02_input_path(void) {
    TEST_ASSERT_EQUAL_STRING("rom:/day02.txt", day_input_path());
}

void test_day02_debug_output(void) {
    const char *sample = "rr";
    aoc_result_t solution = solve_day(sample, strlen(sample));

    TEST_ASSERT_NOT_NULL(solution.debug);
    // const day02_debug_t *dbg = (const day02_debug_t *)solution.debug;
    // TEST_ASSERT_EQUAL_INT32(10, dbg->first);
    // TEST_ASSERT_EQUAL_INT32(20, dbg->second);
    // TEST_ASSERT_EQUAL_INT32(30, dbg->third);
}

void test_day02_puzzle_test(void) {
    fileBuffer fpZero = makeFilePointer(test_day_input_path(0));
    aoc_result_t solution0 = solve_day(fpZero.filePointer, fpZero.fileLength);

    TEST_ASSERT_EQUAL_INT64(16, solution0.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution0.part2);
}
void test_day02_puzzle_test_1(void) {
    fileBuffer fpOne = makeFilePointer(test_day_input_path(1));
    aoc_result_t solution1 = solve_day(fpOne.filePointer, fpOne.fileLength);
    TEST_ASSERT_EQUAL_INT64(11, solution1.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution1.part2);
}
void test_day02_puzzle_test_2(void) {
    fileBuffer fpTwo = makeFilePointer(test_day_input_path(2));
    aoc_result_t solution2 = solve_day(fpTwo.filePointer, fpTwo.fileLength);
    TEST_ASSERT_EQUAL_INT64(30, solution2.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution2.part2);
}
void test_day02_puzzle_test_3(void) {
    fileBuffer fpThree = makeFilePointer(test_day_input_path(3));
    aoc_result_t solution3 = solve_day(fpThree.filePointer, fpThree.fileLength);
    TEST_ASSERT_EQUAL_INT64(35, solution3.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution3.part2);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_day02_happy_path);
    RUN_TEST(test_day02_empty_input);
    RUN_TEST(test_day02_input_path);
    // RUN_TEST(test_day02_debug_output);
    RUN_TEST(test_day02_puzzle_test);
    RUN_TEST(test_day02_puzzle_test_1);
    RUN_TEST(test_day02_puzzle_test_2);
    RUN_TEST(test_day02_puzzle_test_3);
    return UNITY_END();
}
