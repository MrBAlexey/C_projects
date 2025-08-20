#include "s21_test.h"

START_TEST(s21_strncat_test_1) {
  char dest1[50] = "0123456";
  char dest2[50] = "0123456";
  char src[50] = "789";
  ck_assert_str_eq(s21_strncat(dest1, src, 10), strncat(dest2, src, 10));
}
END_TEST

START_TEST(s21_strncat_test_2) {
  char dest1[50] = "";
  char dest2[50] = "";
  char src[50] = "some added text";
  ck_assert_str_eq(s21_strncat(dest1, src, 10), strncat(dest2, src, 10));
}
END_TEST

START_TEST(s21_strncat_test_3) {
  char dest1[50] = "just first part";
  char dest2[50] = "just first part";
  char src[50] = "";
  ck_assert_str_eq(s21_strncat(dest1, src, 10), strncat(dest2, src, 10));
}
END_TEST

START_TEST(s21_strncat_test_4) {
  char dest1[50] = "first part";
  char dest2[50] = "first part";
  char src[50] = "second part is more then the 3-rd argument";
  ck_assert_str_eq(s21_strncat(dest1, src, 10), strncat(dest2, src, 10));
}
END_TEST

Suite *s21_strncat_test() {
  Suite *suite = suite_create("s21_strncat");
  TCase *tcase_core = tcase_create("case_s21_strncat");

  tcase_add_test(tcase_core, s21_strncat_test_1);
  tcase_add_test(tcase_core, s21_strncat_test_2);
  tcase_add_test(tcase_core, s21_strncat_test_3);
  tcase_add_test(tcase_core, s21_strncat_test_4);

  suite_add_tcase(suite, tcase_core);

  return suite;
}