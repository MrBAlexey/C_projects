#include "s21_test.h"

START_TEST(Alphabat_test) {
  char res[] = "Alphabat";
  char expected[] = "Alphabat";
  char replace = 'g';
  s21_size_t n_byte = 8;

  s21_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(zero_byte) {
  char res[] = "Alphabat";
  char expected[] = "Alphabat";
  char replace = 'g';
  s21_size_t n_byte = 0;

  s21_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST
START_TEST(empty) {
  char res[] = "";
  char expected[] = "";
  char replace = '\0';
  s21_size_t n_byte = 0;

  s21_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(replace_on_register_sim) {
  char res[] = "alphabat";
  char expected[] = "alphabat";
  char replace = 'A';
  s21_size_t n_byte = 8;

  s21_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);

  ck_assert_str_eq(res, expected);
}
END_TEST

Suite *s21_memset_test(void) {
  Suite *suite = suite_create("s21_memset");
  TCase *tcase_core = tcase_create("case_s21_memset");

  tcase_add_test(tcase_core, Alphabat_test);
  tcase_add_test(tcase_core, zero_byte);
  tcase_add_test(tcase_core, empty);
  tcase_add_test(tcase_core, replace_on_register_sim);

  suite_add_tcase(suite, tcase_core);

  return suite;
}