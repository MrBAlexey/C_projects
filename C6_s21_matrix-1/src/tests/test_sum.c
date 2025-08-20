#include "../s21_test_matrix.h"

START_TEST(simple_matrix_1_1) {
  matrix_t A, B;
  int rows = 1, columns = 1;

  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);

  A.matrix[0][0] = 8;
  B.matrix[0][0] = 4;

  matrix_t res;
  ck_assert_int_eq(s21_OK, s21_sum_matrix(&A, &B, &res));

  s21_size_eq(&res, rows, columns);

  ck_assert_int_eq(12, res.matrix[0][0]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(ok_null_res) {
  matrix_t A, B;
  int rows = 2, columns = 5;

  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      A.matrix[i][j] = i;
      B.matrix[i][j] = -i;
    }
  }

  matrix_t res;
  ck_assert_int_eq(s21_OK, s21_sum_matrix(&A, &B, &res));

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      ck_assert_int_eq(res.matrix[i][j], 0);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(different_size) {
  matrix_t A, B;
  s21_create_matrix(3, 7, &A);
  s21_create_matrix(6, 4, &B);

  matrix_t res;
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_sum_matrix(&A, &B, &res));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(incorrect_matrix) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  matrix_t res;

  // ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_sum_matrix(&A, &B, NULL));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR,
                   s21_sum_matrix(NULL, NULL, &res));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_sum_matrix(&A, NULL, &res));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_sum_matrix(&A, NULL, NULL));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_sum_matrix(NULL, &B, &res));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_sum_matrix(NULL, &B, NULL));
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR,
                   s21_sum_matrix(NULL, NULL, NULL));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(check_result) {
  matrix_t A, B, check_result;
  int rows = 5, columns = 6;
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  s21_create_matrix(rows, columns, &check_result);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = i + 1;
      B.matrix[i][j] = j + 1;
      check_result.matrix[i][j] = A.matrix[i][j] + B.matrix[i][j];
    }
  }

  matrix_t res;
  ck_assert_int_eq(s21_OK, s21_sum_matrix(&A, &B, &res));
  ck_assert_int_eq(S21_SUCCESS, s21_eq_matrix(&check_result, &res));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
  s21_remove_matrix(&check_result);
}
END_TEST

Suite *test_suite_sum_matrix() {
  Suite *suite = suite_create("suite_sum_matrix");

  TCase *tc = tcase_create("sum_matrix_test_case");
  tcase_add_test(tc, simple_matrix_1_1);
  tcase_add_test(tc, ok_null_res);
  tcase_add_test(tc, different_size);
  tcase_add_test(tc, incorrect_matrix);
  tcase_add_test(tc, check_result);

  suite_add_tcase(suite, tc);

  return suite;
}