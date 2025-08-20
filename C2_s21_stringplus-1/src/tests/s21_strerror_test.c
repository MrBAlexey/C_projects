#include "s21_test.h"

char *s21_strerror(int errnum);

START_TEST(s21_strerror_test_1) {
  for (int i = 0; i < 107; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }
}
END_TEST

START_TEST(s21_strerror_test_2) {
  ck_assert_str_eq(s21_strerror(-2), strerror(-2));
}
END_TEST

START_TEST(s21_strerror_test_3) {
  ck_assert_str_eq(s21_strerror(-1), strerror(-1));
}
END_TEST

START_TEST(s21_strerror_test_4) {
  ck_assert_str_eq(s21_strerror(138), strerror(138));
}
END_TEST

Suite *s21_strerror_test() {
  Suite *suite = suite_create("s21_strerror");
  TCase *tcase_core = tcase_create("case_s21_strerror");

  tcase_add_test(tcase_core, s21_strerror_test_1);
  tcase_add_test(tcase_core, s21_strerror_test_2);
  tcase_add_test(tcase_core, s21_strerror_test_3);
  tcase_add_test(tcase_core, s21_strerror_test_4);

  suite_add_tcase(suite, tcase_core);

  return suite;
}