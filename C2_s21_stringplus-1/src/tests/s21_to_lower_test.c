#include "s21_test.h"

START_TEST(lower_test_1) {
  const char str[] = " ";
  char expect[] = " ";
  char *got = s21_to_lower(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(lower_test_2) {
  const char str[] = "";
  char expect[] = "";
  char *got = s21_to_lower(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(lower_test_3) {
  const char str[] = "ABRA";
  char expect[] = "abra";
  char *got = s21_to_lower(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(lower_test_4) {
  const char str[] = "TO_LOWER";
  char expect[] = "to_lower";
  char *got = s21_to_lower(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

START_TEST(lower_test_5) {
  const char str[] = "456_-+=*,;";
  char expect[] = "456_-+=*,;";
  char *got = s21_to_lower(str);

  ck_assert_str_eq(got, expect);
  if (got) free(got);
}
END_TEST

Suite *s21_to_lower_test(void) {
  Suite *suite = suite_create("s21_to_lower");
  TCase *tcase_core = tcase_create("case_s21_to_lower");

  tcase_add_test(tcase_core, lower_test_1);
  tcase_add_test(tcase_core, lower_test_2);
  tcase_add_test(tcase_core, lower_test_3);
  tcase_add_test(tcase_core, lower_test_4);
  tcase_add_test(tcase_core, lower_test_5);

  suite_add_tcase(suite, tcase_core);

  return suite;
}
