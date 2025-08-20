#ifndef TEST_MATRIX
#define TEST_MATRIX

#include <check.h>

#include "s21_matrix.h"

// Suites

Suite *test_suite_equal_matrix();
Suite *test_suite_sum_matrix();
Suite *test_suite_sub_matrix();
Suite *test_suite_mult_matrix();
Suite *test_suite_mult_number();
Suite *test_suite_determinant_matrix();
Suite *test_suite_transpose_matrix();
Suite *test_suite_calc_complements_matrix();
Suite *test_suite_inverse_matrix();

// Additional function for test
void s21_size_eq(matrix_t *a, int rows, int columns);
unsigned int run_suite(Suite *suite, char *file_logs);

#endif