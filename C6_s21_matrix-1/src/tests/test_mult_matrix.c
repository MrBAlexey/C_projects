#include "../s21_test_matrix.h"

START_TEST(simple_matrix_1_1) {
  matrix_t A, B;
  int rows = 1, columns = 1;

  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);

  A.matrix[0][0] = 0.08;
  B.matrix[0][0] = 4;

  matrix_t res;
  ck_assert_int_eq(s21_OK, s21_mult_matrix(&A, &B, &res));
  ck_assert_int_eq(0.32, res.matrix[0][0]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(different_size_1) {
  matrix_t A, B;
  s21_create_matrix(49, 100, &A);
  s21_create_matrix(102, 17, &B);

  matrix_t res;
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_mult_matrix(&A, &B, &res));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(different_size_2) {
  matrix_t A, B;
  s21_create_matrix(5, 7, &A);
  s21_create_matrix(5, 4, &B);

  matrix_t res;
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_mult_matrix(&A, &B, &res));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(incorrect_matrix) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  matrix_t res;

  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_matrix(&A, &B, NULL));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR,
                   s21_mult_matrix(NULL, NULL, &res));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_matrix(&A, NULL, &res));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_matrix(&A, NULL, NULL));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_matrix(NULL, &B, &res));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_mult_matrix(NULL, &B, NULL));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR,
                   s21_mult_matrix(NULL, NULL, NULL));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(result_and_precision) {
  const int rows_a = 3, columns_a = 5, rows_b = columns_a, columns_b = 2;

  const double matrix_a[3][5] = {
      {0.04, 3, 2, 33, 0}, {-4, 108, 105, 19, 34}, {0.3, 9, 9, 0, 3}};

  const double matrix_b[5][2] = {
      {12, 0.4}, {34.3, 0.001}, {4, 4}, {4, 1}, {0, 1}};

  const double matrix_result[3][2] = {
      {243.38, 41.019}, {4152.4, 471.508}, {348.3, 39.129}};

  matrix_t A, B;
  s21_create_matrix(rows_a, columns_a, &A);
  s21_create_matrix(rows_b, columns_b, &B);

  for (int i = 0; i < rows_a; i++) {
    for (int j = 0; j < columns_a; j++) {
      A.matrix[i][j] = matrix_a[i][j];
    }
  }

  for (int i = 0; i < rows_b; i++) {
    for (int j = 0; j < columns_b; j++) {
      B.matrix[i][j] = matrix_b[i][j];
    }
  }

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_mult_matrix(&A, &B, &result));

  for (int i = 0; i < result.rows; i++) {
    for (int j = 0; j < result.columns; j++) {
      ck_assert_double_eq_tol(matrix_result[i][j], result.matrix[i][j],
                              EPSILON);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

Suite *test_suite_mult_matrix() {
  Suite *suite = suite_create("suite_mult_matrix");

  TCase *tc = tcase_create("mult_matrix_test_case");
  tcase_add_test(tc, simple_matrix_1_1);
  tcase_add_test(tc, different_size_1);
  tcase_add_test(tc, different_size_2);
  tcase_add_test(tc, incorrect_matrix);
  tcase_add_test(tc, result_and_precision);

  suite_add_tcase(suite, tc);

  return suite;
}