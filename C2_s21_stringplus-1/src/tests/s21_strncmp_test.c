#include "s21_test.h"

START_TEST(strncmp_test_1) {
  const char str1[512] = "ghjdhg";
  const char str2[512] = "ghjDhg";
  int n = 5;

  int got = s21_strncmp(str1, str2, n);
  int expected = strncmp(str1, str2, n);

  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(strncmp_test_2) {
  const char str1[512] = "1234567";
  const char str2[512] = "1234567";
  int n = 5;

  int got = s21_strncmp(str1, str2, n);
  int expected = strncmp(str1, str2, n);

  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(strncmp_test_3) {
  const char str1[512] = "abrar";
  const char str2[512] = "abr_(09ar";
  int n = 5;

  int got = s21_strncmp(str1, str2, n);
  int expected = strncmp(str1, str2, n);

  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(strncmp_test_4) {
  const char str1[512] = "to_uppeR";
  const char str2[512] = "to_upper";
  int n = 5;

  int got = s21_strncmp(str1, str2, n);
  int expected = strncmp(str1, str2, n);

  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(strncmp_test_5) {
  const char str1[512] = "456_-+=*,;";
  const char str2[512] = "456";
  int n = 5;

  int got = s21_strncmp(str1, str2, n);
  int expected = strncmp(str1, str2, n);

  ck_assert_int_eq(got, expected);
}
END_TEST

Suite *s21_strncmp_test(void) {
  Suite *suite = suite_create("s21_strncmp");
  TCase *tcase_core = tcase_create("case_s21_strncmp");

  tcase_add_test(tcase_core, strncmp_test_1);
  tcase_add_test(tcase_core, strncmp_test_2);
  tcase_add_test(tcase_core, strncmp_test_3);
  tcase_add_test(tcase_core, strncmp_test_4);
  tcase_add_test(tcase_core, strncmp_test_5);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
