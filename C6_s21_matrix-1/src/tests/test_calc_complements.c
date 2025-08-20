#include "../s21_test_matrix.h"

START_TEST(ok_result_1) {
  matrix_t check_result, src_matrix, result;
  s21_create_matrix(3, 3, &check_result);
  s21_create_matrix(3, 3, &src_matrix);

  src_matrix.matrix[0][0] = 1;
  src_matrix.matrix[0][1] = 2;
  src_matrix.matrix[0][2] = 3;

  src_matrix.matrix[1][0] = 0;
  src_matrix.matrix[1][1] = 4;
  src_matrix.matrix[1][2] = 2;

  src_matrix.matrix[2][0] = 5;
  src_matrix.matrix[2][1] = 2;
  src_matrix.matrix[2][2] = 1;

  check_result.matrix[0][0] = 0;
  check_result.matrix[0][1] = 10;
  check_result.matrix[0][2] = -20;

  check_result.matrix[1][0] = 4;
  check_result.matrix[1][1] = -14;
  check_result.matrix[1][2] = 8;

  check_result.matrix[2][0] = -8;
  check_result.matrix[2][1] = -2;
  check_result.matrix[2][2] = 4;

  int error_code = s21_calc_complements(&src_matrix, &result);

  ck_assert_int_eq(error_code, s21_OK);
  for (int i = 0; i < result.rows; i++) {
    for (int j = 0; j < result.columns; j++) {
      ck_assert_double_eq(check_result.matrix[i][j], result.matrix[i][j]);
    }
  }

  s21_remove_matrix(&src_matrix);
  s21_remove_matrix(&result);
  s21_remove_matrix(&check_result);
}
END_TEST

START_TEST(ok_result_2) {
  const double source_matrix[3][3] = {{1, 2, 3}, {0, 4, 2}, {5, 2, 1}};

  matrix_t a;
  s21_create_matrix(3, 3, &a);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      a.matrix[i][j] = source_matrix[i][j];
    }
  }

  const double check_result[3][3] = {{0, 10, -20}, {4, -14, 8}, {-8, -2, 4}};
  matrix_t result;
  int error_code = s21_calc_complements(&a, &result);

  ck_assert_int_eq(error_code, s21_OK);
  for (int i = 0; i < result.rows; i++) {
    for (int j = 0; j < result.columns; j++) {
      ck_assert_double_eq(result.matrix[i][j], check_result[i][j]);
    }
  }

  s21_remove_matrix(&a);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(null_test) {
  matrix_t result;
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR,
                   s21_calc_complements(NULL, &result));

  matrix_t a;
  s21_create_matrix(1, 1, &a);
  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR, s21_calc_complements(&a, NULL));

  ck_assert_int_eq(s21_INCORRECT_MATRIX_ERROR,
                   s21_calc_complements(NULL, NULL));

  s21_remove_matrix(&a);
}
END_TEST

START_TEST(simple_matrix_1_1) {
  matrix_t a, result;
  s21_create_matrix(1, 1, &a);
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_calc_complements(&a, &result));
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(incorrect_size) {
  matrix_t a, result;
  s21_create_matrix(20, 21, &a);
  ck_assert_int_eq(s21_CALCULATION_ERROR, s21_calc_complements(&a, &result));
  s21_remove_matrix(&a);
}
END_TEST

Suite *test_suite_calc_complements_matrix() {
  Suite *suite = suite_create("suite_calc_complements_matrix");

  TCase *tc = tcase_create("calc_complements_matrix_test_case");
  tcase_add_test(tc, ok_result_1);
  tcase_add_test(tc, ok_result_2);
  tcase_add_test(tc, null_test);
  tcase_add_test(tc, simple_matrix_1_1);
  tcase_add_test(tc, incorrect_size);

  suite_add_tcase(suite, tc);

  return suite;
}
