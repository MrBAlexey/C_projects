#include "../s21_test_matrix.h"

START_TEST(zero_determinant) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i * 3 + j + 1;
    }
  }

  matrix_t result;
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_inverse_matrix(&A, &result));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(null_test) {
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_inverse_matrix(NULL, NULL));

  matrix_t res;
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_inverse_matrix(NULL, &res));

  matrix_t A;
  s21_create_matrix(3, 3, &A);
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_inverse_matrix(&A, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(ok_result_1) {
  const int a_copy[3][3] = {{2, 5, 7}, {6, 3, 4}, {5, -2, -3}};
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = a_copy[i][j];
    }
  }

  const int ok_result[3][3] = {{1, -1, 1}, {-38, 41, -34}, {27, -29, 24}};
  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_inverse_matrix(&A, &result));
  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      ck_assert_double_eq(result.matrix[i][j], ok_result[i][j]);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(ok_result_2) {
  const double a_copy[2][2] = {{3, 4}, {1, 2}};

  matrix_t A;
  s21_create_matrix(2, 2, &A);
  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = a_copy[i][j];
    }
  }

  matrix_t E;
  s21_create_matrix(2, 2, &E);
  E.matrix[0][0] = 1;
  E.matrix[1][1] = 1;

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_inverse_matrix(&A, &result));

  matrix_t mult;
  ck_assert_int_eq(s21_OK, s21_mult_matrix(&A, &result, &mult));

  ck_assert_int_eq(S21_SUCCESS, s21_eq_matrix(&E, &mult));

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&E);
  s21_remove_matrix(&mult);
}
END_TEST

START_TEST(ok_result_3) {
  const double a_copy[3][3] = {{1, -2, 3}, {0, 4, -1}, {5, 0, 1}};
  matrix_t A;
  s21_create_matrix(3, 3, &A);
  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = a_copy[i][j];
    }
  }

  matrix_t E;
  s21_create_matrix(3, 3, &E);
  E.matrix[0][0] = 1;
  E.matrix[1][1] = 1;
  E.matrix[2][2] = 1;

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_inverse_matrix(&A, &result));

  matrix_t mult;
  ck_assert_int_eq(s21_OK, s21_mult_matrix(&A, &result, &mult));

  ck_assert_int_eq(S21_SUCCESS, s21_eq_matrix(&E, &mult));

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&E);
  s21_remove_matrix(&mult);
}
END_TEST

Suite *test_suite_inverse_matrix() {
  Suite *suite = suite_create("suite_inverse_matrix");

  TCase *tc = tcase_create("inverse_matrix_test_case");
  tcase_add_test(tc, zero_determinant);
  tcase_add_test(tc, null_test);
  tcase_add_test(tc, ok_result_1);
  tcase_add_test(tc, ok_result_2);
  tcase_add_test(tc, ok_result_3);

  suite_add_tcase(suite, tc);

  return suite;
}
