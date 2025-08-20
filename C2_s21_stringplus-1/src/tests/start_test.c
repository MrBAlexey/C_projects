#include "s21_test.h"

void case_test(Suite *s) {
  SRunner *runner = srunner_create(s);
  srunner_set_fork_status(runner, CK_NOFORK);
  srunner_run_all(runner, CK_NORMAL);
  srunner_ntests_failed(runner);
  srunner_free(runner);
}
int main() {
  Suite *(*utils_tests_funcs[])() = {
      s21_memchr_test,        s21_memcmp_test,       s21_memcpy_test,
      s21_memset_test,        s21_strncat_test,      s21_strchr_test,
      s21_strncmp_test,       s21_strncpy_test,      s21_strcspn_test,
      s21_strerror_test,      s21_strlen_test,       s21_strpbrk_test,
      s21_strrchr_test,       s21_strstr_test,       s21_strtok_test,
      s21_to_upper_test,      s21_to_lower_test,     s21_insert_test,
      s21_trim_test,          s21_sprintf_c_test,    s21_sprintf_d_test,
      s21_sprintf_e_test,     s21_sprintf_f_test,    s21_sprintf_g_test,
      s21_sprintf_other_test, s21_sprintf_ouxX_test, s21_sprintf_s_test};

  int utils_tests_count =
      sizeof(utils_tests_funcs) / sizeof(*utils_tests_funcs);
  for (int i = 0; i < utils_tests_count; i++) case_test(utils_tests_funcs[i]());
  return 0;
}