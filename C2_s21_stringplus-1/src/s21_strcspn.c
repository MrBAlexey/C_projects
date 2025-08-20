#include <string.h>

#include "s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  int res = strlen(str1);
  for (int j = 0; str2[j] != '\0'; j++) {
    for (int i = 0; str1[i] != '\0'; i++) {
      if (str1[i] == str2[j] && i < res) res = i;
    }
  }
  return res;
}