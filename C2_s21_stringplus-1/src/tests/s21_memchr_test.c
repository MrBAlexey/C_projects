#include "s21_test.h"

START_TEST(empty_str) {
  s21_size_t n_byte = 0;
  char str[10] = "";
  int find_byte = '\0';

  ck_assert_ptr_eq(s21_memchr(str, find_byte, n_byte),
                   memchr(str, find_byte, n_byte));
}
END_TEST

START_TEST(find_zero_in_string) {
  s21_size_t n_byte = 7;
  char str[10] = "simbol";
  int find_byte = '\0';

  ck_assert_ptr_eq(s21_memchr(str, find_byte, n_byte),
                   memchr(str, find_byte, n_byte));
}
END_TEST

START_TEST(find_simbol_in_string_in_start) {
  s21_size_t n_byte = 9;
  char str[10] = "Alphabat";
  int find_byte = 'A';

  ck_assert_ptr_eq(s21_memchr(str, find_byte, n_byte),
                   memchr(str, find_byte, n_byte));
}
END_TEST

START_TEST(find_simbol_in_string_in_end) {
  s21_size_t n_byte = 9;
  char str[10] = "Alphabat";
  int find_byte = 't';

  ck_assert_ptr_eq(s21_memchr(str, find_byte, n_byte),
                   memchr(str, find_byte, n_byte));
}
END_TEST

START_TEST(find_num_in_string_in_mid) {
  s21_size_t n_byte = 9;
  char str[10] = "Alphabat";
  int find_byte = 'h';

  ck_assert_ptr_eq(s21_memchr(str, find_byte, n_byte),
                   memchr(str, find_byte, n_byte));
}
END_TEST

START_TEST(find_num_in_array_num) {
  int array[] = {1, 2, 3, 6, 5, 9, 10};
  s21_size_t n_byte = sizeof(int) * 7;
  int find_byte = 6;

  ck_assert_ptr_eq(s21_memchr(array, find_byte, n_byte),
                   memchr(array, find_byte, n_byte));
}
END_TEST

START_TEST(error_test) {
  s21_size_t n_byte = 9;
  char str[10] = "Alphabat";
  int find_byte = 'c';

  ck_assert_ptr_eq(s21_memchr(str, find_byte, n_byte),
                   memchr(str, find_byte, n_byte));
}
END_TEST

Suite *s21_memchr_test(void) {
  Suite *suite = suite_create("s21_memchr");
  TCase *tcase_core = tcase_create("case_s21_memchr");

  tcase_add_test(tcase_core, empty_str);
  tcase_add_test(tcase_core, find_zero_in_string);
  tcase_add_test(tcase_core, find_simbol_in_string_in_start);
  tcase_add_test(tcase_core, find_simbol_in_string_in_end);
  tcase_add_test(tcase_core, find_num_in_string_in_mid);
  tcase_add_test(tcase_core, find_num_in_array_num);
  tcase_add_test(tcase_core, error_test);
  suite_add_tcase(suite, tcase_core);

  return suite;
}
