#include "../s21_test_matrix.h"

START_TEST(equal_matrix) {
  matrix_t A, B;
  int rows = 5, columns = 3;

  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = i + j;
      B.matrix[i][j] = A.matrix[i][j];
    }
  }
  ck_assert_int_eq(S21_SUCCESS, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(different_matrix) {
  matrix_t A, B;
  int rows = 5, columns = 3;

  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);

  for (int i = 0; i < A.rows; ++i) {
    for (int j = 0; j < A.columns; ++j) {
      A.matrix[i][j] = i + j;
      B.matrix[i][j] = A.matrix[i][j];
    }
  }
  B.matrix[0][0] = 15;
  ck_assert_int_eq(S21_FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(different_size) {
  matrix_t A, B;

  s21_create_matrix(12, 18, &A);
  s21_create_matrix(17, 12, &B);

  ck_assert_int_eq(S21_FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(null_test) {
  matrix_t A;
  s21_create_matrix(4, 2, &A);
  ck_assert_int_eq(S21_FAILURE, s21_eq_matrix(NULL, &A));
  ck_assert_int_eq(S21_FAILURE, s21_eq_matrix(&A, NULL));
  ck_assert_int_eq(S21_FAILURE, s21_eq_matrix(NULL, NULL));

  s21_remove_matrix(&A);
}
END_TEST

Suite *test_suite_equal_matrix() {
  Suite *suite = suite_create("suite_equal_matrix");

  TCase *tc = tcase_create("equal_matrix_test_case");
  tcase_add_test(tc, equal_matrix);
  tcase_add_test(tc, different_matrix);
  tcase_add_test(tc, different_size);
  tcase_add_test(tc, null_test);

  suite_add_tcase(suite, tc);

  return suite;
}