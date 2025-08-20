#include "s21_test.h"

START_TEST(s21_strlen_test_1) {
  char str[50] = "1234567";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(s21_strlen_test_2) {
  char str[50] = "";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(s21_strlen_test_3) {
  char str[50] = " ";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(s21_strlen_test_4) {
  char str[50] = "Length is 12";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

Suite *s21_strlen_test(void) {
  Suite *suite = suite_create("s21_strlen");
  TCase *tcase_core = tcase_create("case_s21_strlen");

  tcase_add_test(tcase_core, s21_strlen_test_1);
  tcase_add_test(tcase_core, s21_strlen_test_2);
  tcase_add_test(tcase_core, s21_strlen_test_3);
  tcase_add_test(tcase_core, s21_strlen_test_4);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
