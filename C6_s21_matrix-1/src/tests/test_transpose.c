#include "../s21_test_matrix.h"

START_TEST(simple_matrix_1_1) {
  int n = 1;
  matrix_t A;
  s21_create_matrix(n, n, &A);
  A.matrix[0][0] = 4.2;

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_transpose(&A, &result));

  s21_size_eq(&result, A.rows, A.columns);
  ck_assert_int_eq(result.matrix[0][0], A.matrix[0][0]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(null_test) {
  matrix_t result;
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_transpose(NULL, &result));

  matrix_t A;
  s21_create_matrix(1, 1, &A);
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_transpose(&A, NULL));

  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_transpose(NULL, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(ok_square) {
  int n = 3;
  const double matrix_a[3][3] = {{0.04, 3, 2}, {-4, 108, 105}, {0.3, 9, 9}};

  matrix_t A;
  s21_create_matrix(n, n, &A);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      A.matrix[i][j] = matrix_a[i][j];
    }
  }

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_transpose(&A, &result));
  s21_size_eq(&result, n, n);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      ck_assert_double_eq(A.matrix[j][i], result.matrix[i][j]);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(ok_vector) {
  int rows = 1, columns = 8;

  matrix_t A;
  s21_create_matrix(rows, columns, &A);
  for (int i = 0; i < columns; i++) {
    A.matrix[0][i] = i;
  }

  matrix_t result;
  ck_assert_int_eq(s21_OK, s21_transpose(&A, &result));

  s21_size_eq(&result, columns, rows);
  for (int i = 0; i < columns; i++) {
    ck_assert_double_eq(result.matrix[i][0], A.matrix[0][i]);
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

Suite *test_suite_transpose_matrix() {
  Suite *suite = suite_create("suite_transpose_matrix");

  TCase *tc = tcase_create("suite_transpose_test_case");
  tcase_add_test(tc, simple_matrix_1_1);
  tcase_add_test(tc, null_test);
  tcase_add_test(tc, ok_square);
  tcase_add_test(tc, ok_vector);

  suite_add_tcase(suite, tc);

  return suite;
}
