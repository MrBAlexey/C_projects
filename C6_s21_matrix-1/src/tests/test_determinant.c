#include "../s21_test_matrix.h"

START_TEST(simple_matrix_1_1) {
  int n = 1;
  matrix_t A;
  s21_create_matrix(n, n, &A);
  A.matrix[0][0] = 4.2;

  double result = 0.0;
  ck_assert_int_eq(s21_OK, s21_determinant(&A, &result));

  ck_assert_double_eq(result, A.matrix[0][0]);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(different_size_1) {
  matrix_t A;
  s21_create_matrix(12, 18, &A);

  double result = 0.0;
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_determinant(&A, &result));

  s21_remove_matrix(&A);
}

START_TEST(null_test) {
  double result;
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_determinant(NULL, &result));

  matrix_t A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 1;

  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_determinant(&A, NULL));

  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_determinant(NULL, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(OK_result_1) {
  int n = 3;
  const double matrix_a[3][3] = {{0.04, 3, 2}, {-4, 108, 105}, {0.3, 9, 9}};

  matrix_t A;
  s21_create_matrix(n, n, &A);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      A.matrix[i][j] = matrix_a[i][j];
    }
  }

  double result = 0.0;

  ck_assert_int_eq(s21_OK, s21_determinant(&A, &result));
  ck_assert_double_eq(66.78, result);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(OK_result_2) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      A.matrix[i][j] = i * 3 + j + 1;
    }
  }

  double result = 0.0;

  ck_assert_int_eq(s21_OK, s21_determinant(&A, &result));
  ck_assert_double_eq(0.0, result);

  s21_remove_matrix(&A);
}
END_TEST

Suite *test_suite_determinant_matrix() {
  Suite *suite = suite_create("suite_determinant_matrix");

  TCase *tc = tcase_create("determinant_matrix_test_case");
  tcase_add_test(tc, simple_matrix_1_1);
  tcase_add_test(tc, different_size_1);
  tcase_add_test(tc, null_test);
  tcase_add_test(tc, OK_result_1);
  tcase_add_test(tc, OK_result_2);

  suite_add_tcase(suite, tc);

  return suite;
}