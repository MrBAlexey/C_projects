#include "../s21_test_matrix.h"

START_TEST(mult_number_ok) {
  matrix_t A;
  int rows = 4, columns = 5;

  s21_create_matrix(rows, columns, &A);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      A.matrix[i][j] = i + j;
    }
  }

  double number = 85.7;
  matrix_t res;
  ck_assert_int_eq(s21_OK, s21_mult_number(&A, number, &res));
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      ck_assert_double_eq(res.matrix[i][j], (i + j) * number);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(number_check_infinity_nan) {
  matrix_t A;
  s21_create_matrix(7, 14, &A);

  matrix_t res;
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_mult_number(&A, INFINITY, &res));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(incorrect_matrix) {
  matrix_t res;
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_number(NULL, 5, &res));

  matrix_t A;
  s21_create_matrix(1, 3, &A);
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_number(NULL, 0, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(result_and_precision) {
  int rows = 3, columns = 5;
  matrix_t A, check_res;
  double num = 2;

  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &check_res);

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      A.matrix[i][j] = i + j + 1;
      check_res.matrix[i][j] = A.matrix[i][j] * num;
    }
  }

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_mult_number(&A, num, &result));
  ck_assert_int_eq(S21_SUCCESS, s21_eq_matrix(&check_res, &result));

  for (int i = 0; i < result.rows; ++i) {
    for (int j = 0; j < result.columns; ++j) {
      ck_assert_double_eq_tol(check_res.matrix[i][j], result.matrix[i][j],
                              EPSILON);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&check_res);
  s21_remove_matrix(&result);
}
END_TEST

Suite *test_suite_mult_number() {
  Suite *suite = suite_create("suite_mult_number");

  TCase *tc = tcase_create("mult_number_test_case");
  tcase_add_test(tc, mult_number_ok);
  tcase_add_test(tc, number_check_infinity_nan);
  tcase_add_test(tc, incorrect_matrix);
  tcase_add_test(tc, result_and_precision);

  suite_add_tcase(suite, tc);

  return suite;
}