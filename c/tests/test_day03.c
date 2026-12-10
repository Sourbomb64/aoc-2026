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
        filePath = "tests/data/day03-0-1s.txt";
        break;
    case 1:
        filePath = "tests/data/day03-1-1s.txt";
        break;
    case 2:
        filePath = "tests/data/day03-2-1s.txt";
        break;
    case 3:
        filePath = "tests/data/day03-3-1s.txt";
        break;
    case 4:
        filePath = "tests/data/day03-4-2s.txt";
        break;
    case 5:
        filePath = "tests/data/day03-5-2s.txt";
        break;
    case 6:
        filePath = "tests/data/day03-6-2s.txt";
        break;
    case 7:
        filePath = "tests/data/day03-7-2s.txt";
        break;
    case 8:
        filePath = "tests/data/day03-8-5s.txt";
        break;
    case 9:
        filePath = "tests/data/day03-9-30s.txt";
        break;
    default:
        filePath = "tests/data/day03-0-1s.txt";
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
void test_day03_puzzle_test_one_squares(void) {
    fileBuffer fpZero = makeFilePointer(test_day_input_path(0));
    aoc_result_t solution = solve_day(fpZero.filePointer, fpZero.fileLength);

    TEST_ASSERT_EQUAL_INT64(1, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);

    fileBuffer fpOne = makeFilePointer(test_day_input_path(1));
    aoc_result_t solutionOne = solve_day(fpOne.filePointer, fpOne.fileLength);

    TEST_ASSERT_EQUAL_INT64(1, solutionOne.part1);
    TEST_ASSERT_EQUAL_INT64(0, solutionOne.part2);

    fileBuffer fpTwo = makeFilePointer(test_day_input_path(2));
    aoc_result_t solutionTwo = solve_day(fpTwo.filePointer, fpTwo.fileLength);

    TEST_ASSERT_EQUAL_INT64(1, solutionTwo.part1);
    TEST_ASSERT_EQUAL_INT64(0, solutionTwo.part2);

    fileBuffer fpThree = makeFilePointer(test_day_input_path(3));
    aoc_result_t solutionThree = solve_day(fpThree.filePointer, fpThree.fileLength);

    TEST_ASSERT_EQUAL_INT64(1, solutionThree.part1);
    TEST_ASSERT_EQUAL_INT64(0, solutionThree.part2);
}

void test_day03_puzzle_test_two_squares(void) {
    fileBuffer fpZero = makeFilePointer(test_day_input_path(4));
    aoc_result_t solution = solve_day(fpZero.filePointer, fpZero.fileLength);

    TEST_ASSERT_EQUAL_INT64(2, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);

    fileBuffer fpOne = makeFilePointer(test_day_input_path(5));
    aoc_result_t solutionOne = solve_day(fpOne.filePointer, fpOne.fileLength);

    TEST_ASSERT_EQUAL_INT64(2, solutionOne.part1);
    TEST_ASSERT_EQUAL_INT64(0, solutionOne.part2);

    fileBuffer fpTwo = makeFilePointer(test_day_input_path(6));
    aoc_result_t solutionTwo = solve_day(fpTwo.filePointer, fpTwo.fileLength);

    TEST_ASSERT_EQUAL_INT64(2, solutionTwo.part1);
    TEST_ASSERT_EQUAL_INT64(0, solutionTwo.part2);

    fileBuffer fpThree = makeFilePointer(test_day_input_path(7));
    aoc_result_t solutionThree = solve_day(fpThree.filePointer, fpThree.fileLength);

    TEST_ASSERT_EQUAL_INT64(2, solutionThree.part1);
    TEST_ASSERT_EQUAL_INT64(0, solutionThree.part2);
}
void test_day03_puzzle_test_five_squares(void) {
    fileBuffer fpZero = makeFilePointer(test_day_input_path(8));
    aoc_result_t solution = solve_day(fpZero.filePointer, fpZero.fileLength);

    TEST_ASSERT_EQUAL_INT64(5, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}
void test_day03_puzzle_test_many_squares(void) {
    fileBuffer fpZero = makeFilePointer(test_day_input_path(9));
    aoc_result_t solution = solve_day(fpZero.filePointer, fpZero.fileLength);

    TEST_ASSERT_EQUAL_INT64(30, solution.part1);
    TEST_ASSERT_EQUAL_INT64(0, solution.part2);
}
int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_day03_happy_path);
    RUN_TEST(test_day03_empty_input);
    RUN_TEST(test_day03_input_path);
    RUN_TEST(test_day03_debug_output);
    RUN_TEST(test_day03_puzzle_test_one_squares);
    RUN_TEST(test_day03_puzzle_test_two_squares);
    RUN_TEST(test_day03_puzzle_test_five_squares);
    RUN_TEST(test_day03_puzzle_test_many_squares);
    return UNITY_END();
}
