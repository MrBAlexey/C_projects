#include "s21_test.h"

START_TEST(upper_test_1) {
  const char str[] = " ";
  char expect[] = " ";
  char *got = s21_to_upper(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(upper_test_2) {
  const char str[] = "";
  char expect[] = "";
  char *got = s21_to_upper(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(upper_test_3) {
  const char str[] = "abra";
  char expect[] = "ABRA";
  char *got = s21_to_upper(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(upper_test_4) {
  const char str[] = "to_upper";
  char expect[] = "TO_UPPER";
  char *got = s21_to_upper(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(upper_test_5) {
  const char str[] = "456_-+=*,;";
  char expect[] = "456_-+=*,;";
  char *got = s21_to_upper(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

Suite *s21_to_upper_test(void) {
  Suite *suite = suite_create("s21_to_upper");
  TCase *tcase_core = tcase_create("case_s21_to_upper");

  tcase_add_test(tcase_core, upper_test_1);
  tcase_add_test(tcase_core, upper_test_2);
  tcase_add_test(tcase_core, upper_test_3);
  tcase_add_test(tcase_core, upper_test_4);
  tcase_add_test(tcase_core, upper_test_5);

  suite_add_tcase(suite, tcase_core);

  return suite;
}