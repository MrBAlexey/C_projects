#include "s21_string.h"

char *s21_strchr(const char *str, int ch) {
  char *symbol = S21_NULL;

  while (*str != '\0') {
    if (*str == ch) {
      symbol = (char *)str;
      break;
    }
    str++;
  }
  return symbol;
}