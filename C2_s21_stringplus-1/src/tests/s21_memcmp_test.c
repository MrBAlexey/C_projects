#include "s21_test.h"

START_TEST(zero_byte) {
  char str1[] = "Alphabat";
  char str2[] = "Alphabat";
  int n = 0;

  ck_assert_int_eq(s21_memcmp(str1, str2, n), memcmp(str1, str2, n));
}
END_TEST

START_TEST(register_test) {
  char str1[] = "alphabat";
  char str2[] = "Alphabat";
  int n = 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, n), memcmp(str1, str2, n));
}
END_TEST

START_TEST(first_byte_in_num) {
  char str1[] = "1";
  char str2[] = "1234";
  int n = 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, n), memcmp(str1, str2, n));
}
END_TEST

START_TEST(eq_long_string) {
  char str1[] = "AlphabatAlphabatAlphabat3";
  char str2[] = "AlphabatAlphabatAlphabat3";
  int n = 25;

  ck_assert_int_eq(s21_memcmp(str1, str2, n), memcmp(str1, str2, n));
}
END_TEST

START_TEST(not_eq_long_string) {
  char str1[] = "AlphabatAlphabatAlphabat3";
  char str2[] = "AlphabatAlphabatAlphabat2";
  int n = 25;

  ck_assert_int_eq(s21_memcmp(str1, str2, n), memcmp(str1, str2, n));
}
END_TEST

Suite *s21_memcmp_test(void) {
  Suite *suite = suite_create("s21_memcmp");
  TCase *tcase_core = tcase_create("case_s21_memcmp");

  tcase_add_test(tcase_core, zero_byte);
  tcase_add_test(tcase_core, register_test);
  tcase_add_test(tcase_core, first_byte_in_num);
  tcase_add_test(tcase_core, eq_long_string);
  tcase_add_test(tcase_core, not_eq_long_string);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
