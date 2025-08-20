#include "../s21_test_matrix.h"

unsigned int run_suite(Suite *suite, char *file_logs) {
  //создаём ранер тестов
  SRunner *srunner = srunner_create(suite);

  //запись результатов тестов в файл
  srunner_set_log(srunner, file_logs);
  srunner_run_all(srunner, CK_ENV);

  //подсчёт зафейленых тестов
  int failed_test_counter = srunner_ntests_failed(srunner);

  srunner_free(srunner);
  srunner = NULL;
  return failed_test_counter;
}

void s21_size_eq(matrix_t *a, int rows, int columns) {
  ck_assert_int_eq(a->rows, rows);
  ck_assert_int_eq(a->columns, columns);
}

int main() {
  int failed_test_counter = 0;
  // equal / равенство
  failed_test_counter +=
      run_suite(test_suite_equal_matrix(), "logs/test_equal_marix.log");

  // sum / сумма
  failed_test_counter +=
      run_suite(test_suite_sum_matrix(), "logs/test_sum_matrix.log");

  // subtraction / вычитание
  failed_test_counter +=
      run_suite(test_suite_sub_matrix(), "logs/test_sub_matrix.log");

  // matrix_multiplications / умножение матриц
  failed_test_counter +=
      run_suite(test_suite_mult_matrix(), "logs/test_mult_matrix.log");

  // number_multiplications / умножение на число
  failed_test_counter +=
      run_suite(test_suite_mult_number(), "logs/test_mult_number.log");

  // determinant / определитель
  failed_test_counter +=
      run_suite(test_suite_determinant_matrix(), "logs/test_determinant.log");

  // transpose / транспонирование
  failed_test_counter +=
      run_suite(test_suite_transpose_matrix(), "logs/test_transpose.log");

  // calc_comlements / алгебраическое дополение
  failed_test_counter += run_suite(test_suite_calc_complements_matrix(),
                                   "logs/test_calc_complements.log");

  // inverse / инверсия
  failed_test_counter +=
      run_suite(test_suite_inverse_matrix(), "logs/test_inverse.log");

  return failed_test_counter == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}