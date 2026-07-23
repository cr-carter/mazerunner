/**
 * @file test_main.c
 *
 * @author Chase Carter
 *
 * @brief Entry for testing the radix.c functions
 */

#include "unity.h"

// Test matrix.c
void test_radix_default(void);
void test_radix_descending_prefix(void);
void test_radix_late_divergence(void);
void test_radix_middle_split(void);
void test_radix_prefix_last(void);
void test_radix_branching(void);
void test_radix_duplicate(void);
void test_radix_worst_order(void);
void test_radix_invalid_strings(void);
void test_radix_search(void);
void test_radix_prefix_search(void);
void test_radix_print_traversal(void);

void setUp(void)
{
}

void tearDown(void)
{
}
int main(void)
{

    UNITY_BEGIN();

    RUN_TEST(test_radix_default);
    RUN_TEST(test_radix_descending_prefix);
    RUN_TEST(test_radix_late_divergence);
    RUN_TEST(test_radix_middle_split);
    RUN_TEST(test_radix_prefix_last);
    RUN_TEST(test_radix_branching);
    RUN_TEST(test_radix_duplicate);
    RUN_TEST(test_radix_worst_order);
    RUN_TEST(test_radix_invalid_strings);
    RUN_TEST(test_radix_search);
    RUN_TEST(test_radix_prefix_search);
    RUN_TEST(test_radix_print_traversal);

    UNITY_END();

    return 0;
}

/* End of test_main.c */
