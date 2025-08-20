#include "s21_test.h"

START_TEST(s21_insert_test_1) {
  char str[] = "Alphabet";
  char src[] = "I know a song about the ";
  s21_size_t index = 24;
  char expected[] = "I know a song about the Alphabet";
  char *got = (char *)s21_insert(src, str, index);
  ck_assert_str_eq(got, expected);
  if (got != S21_NULL) free(got);
}
END_TEST

START_TEST(s21_insert_test_2) {
  char str[] = "";
  char src[] = "";
  s21_size_t index = 10;
  char *expected = "";
  char *got = (char *)s21_insert(src, str, index);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

START_TEST(s21_insert_test_3) {
  char *src = S21_NULL;
  char *str = S21_NULL;
  s21_size_t index = 10;
  char *expected = S21_NULL;
  char *got = (char *)s21_insert(src, str, index);
  ck_assert_ptr_eq(got, expected);
}
END_TEST

START_TEST(s21_insert_test_4) {
  char *str = S21_NULL;
  char src[] = "Space ";
  s21_size_t index = 6;
  char expected[] = "Space ";
  char *got = (char *)s21_insert(src, str, index);
  ck_assert_str_eq(got, expected);
  if (got) free(got);
}
END_TEST

Suite *s21_insert_test(void) {
  Suite *suite = suite_create("s21_insert");
  TCase *tcase_core = tcase_create("case_s21_insert");

  tcase_add_test(tcase_core, s21_insert_test_1);
  tcase_add_test(tcase_core, s21_insert_test_2);
  tcase_add_test(tcase_core, s21_insert_test_3);
  tcase_add_test(tcase_core, s21_insert_test_4);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
