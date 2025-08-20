#include "s21_test.h"

START_TEST(strncpy_test_1) {
  char str1[512] = "1234567890";
  const char str2[512] = "0987654321";
  char exp[512] = "1234567890";
  s21_size_t num = 5;

  s21_strncpy(str1, str2, num);
  strncpy(exp, str2, num);

  ck_assert_str_eq(str1, exp);
}
END_TEST

START_TEST(strncpy_test_2) {
  char str1[512] = "qwerty";
  const char str2[512] = "0987654321";
  char exp[512] = "qwerty";
  s21_size_t num = 2;

  s21_strncpy(str1, str2, num);
  strncpy(exp, str2, num);

  ck_assert_str_eq(str1, exp);
}
END_TEST

START_TEST(strncpy_test_3) {
  char str1[512] = "QwErTy";
  const char str2[512] = "09";
  char exp[512] = "QwErTy";
  s21_size_t num = 3;

  s21_strncpy(str1, str2, num);
  strncpy(exp, str2, num);

  ck_assert_str_eq(str1, exp);
}
END_TEST

START_TEST(strncpy_test_4) {
  char str1[512] = "1234567890";
  const char str2[512] = "±§";
  char exp[512] = "1234567890";
  s21_size_t num = 5;

  s21_strncpy(str1, str2, num);
  strncpy(exp, str2, num);

  ck_assert_str_eq(str1, exp);
}
END_TEST

START_TEST(strncpy_test_5) {
  char str1[512] = "";
  const char str2[512] = "";
  char exp[512] = "";
  s21_size_t num = 0;

  s21_strncpy(str1, str2, num);
  strncpy(exp, str2, num);

  ck_assert_str_eq(str1, exp);
}
END_TEST

Suite *s21_strncpy_test(void) {
  Suite *suite = suite_create("s21_strncpy");
  TCase *tcase_core = tcase_create("case_s21_strncpy");

  tcase_add_test(tcase_core, strncpy_test_1);
  tcase_add_test(tcase_core, strncpy_test_2);
  tcase_add_test(tcase_core, strncpy_test_3);
  tcase_add_test(tcase_core, strncpy_test_4);
  tcase_add_test(tcase_core, strncpy_test_5);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
