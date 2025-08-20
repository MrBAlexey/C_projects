#include "s21_test.h"

s21_size_t s21_strcspn(const char *str1, const char *str2);

START_TEST(s21_strcspn_test_1) {
  char str1[50] = "1234567";
  char str2[50] = "789";

  ck_assert_uint_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(s21_strcspn_test_2) {
  char str1[50] = "hgg kkdg mdl";
  char str2[50] = "JL";

  ck_assert_uint_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(s21_strcspn_test_3) {
  char str1[50] = "hgg kkdg mdl";
  char str2[50] = "klh";

  ck_assert_uint_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(s21_strcspn_test_4) {
  char str1[50] = "";
  char str2[50] = "klh";

  ck_assert_uint_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(s21_strcspn_test_5) {
  char str1[50] = "hgg kkdg mdl";
  char str2[50] = "";

  ck_assert_uint_eq(s21_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

Suite *s21_strcspn_test(void) {
  Suite *suite = suite_create("s21_strcspn");
  TCase *tcase_core = tcase_create("case_s21_strcspn");

  tcase_add_test(tcase_core, s21_strcspn_test_1);
  tcase_add_test(tcase_core, s21_strcspn_test_2);
  tcase_add_test(tcase_core, s21_strcspn_test_3);
  tcase_add_test(tcase_core, s21_strcspn_test_4);
  tcase_add_test(tcase_core, s21_strcspn_test_5);

  suite_add_tcase(suite, tcase_core);

  return suite;
}