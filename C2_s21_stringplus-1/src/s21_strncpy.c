#include "s21_string.h"

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  if (n && dest && src) {
    for (s21_size_t i = 0; i < n; i++) {
      dest[i] = '\0';
      if (s21_strlen(src) > i) {
        dest[i] = src[i];
      } else {
        dest[i] = '\0';
      }
    }
  }
  return dest;
}
