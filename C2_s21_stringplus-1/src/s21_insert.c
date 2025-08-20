#include "s21_string.h"

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  char *res = S21_NULL;

  if (src != S21_NULL) {
    s21_size_t src_len = s21_strlen(src);
    s21_size_t str_len = (str != S21_NULL) ? s21_strlen(str) : 0;
    s21_size_t new_len = src_len + str_len;

    res = calloc(new_len + 1, sizeof(char));

    if (res) {
      for (s21_size_t i = 0, j = 0, m = 0; i < new_len; i++) {
        if (str == S21_NULL || i < start_index || !str[m])
          res[i] = src[j++];
        else
          res[i] = str[m++];
      }
      res[new_len] = '\0';
    }
  }
  return res;
}

// Возвращает новую строку, в которой указанная строка (str) вставлена в
// указанную позицию (start_index) в данной строке (src)

//   src Строка, которую необходимо вставить.
//   str Цель вставки.
//   start_index Начальный индекс вставки src в цель.