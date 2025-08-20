#include "s21_test.h"

START_TEST(strchr_test_1) {
  char str[] = " ";
  char find = ' ';

  ck_assert_pstr_eq(s21_strchr(str, find), strchr(str, find));
}
END_TEST

START_TEST(strchr_test_2) {
  char str[] = "1234567";
  char find = '7';

  ck_assert_pstr_eq(s21_strchr(str, find), strchr(str, find));
}
END_TEST

START_TEST(strchr_test_3) {
  char str[] = "abra";
  char find = 'b';

  ck_assert_pstr_eq(s21_strchr(str, find), strchr(str, find));
}
END_TEST

START_TEST(strchr_test_4) {
  char str[] = "to_uppeR";
  char find = 'R';

  ck_assert_pstr_eq(s21_strchr(str, find), strchr(str, find));
}
END_TEST

START_TEST(strchr_test_5) {
  char str[] = "456_-+=*,;";
  char find = '+';

  ck_assert_pstr_eq(s21_strchr(str, find), strchr(str, find));
}
END_TEST

Suite *s21_strchr_test(void) {
  Suite *suite = suite_create("s21_strchr");
  TCase *tcase_core = tcase_create("case_s21_strchr");

  tcase_add_test(tcase_core, strchr_test_1);
  tcase_add_test(tcase_core, strchr_test_2);
  tcase_add_test(tcase_core, strchr_test_3);
  tcase_add_test(tcase_core, strchr_test_4);
  tcase_add_test(tcase_core, strchr_test_5);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
