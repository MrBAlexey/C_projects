#include <stddef.h>

char *s21_strpbrk(const char *str, const char *accept) {
  // Перебираем каждый символ в строке str:
  while (*str) {
    const char *ch = accept;
    // Перебираем каждый символ в строке accept:
    while (*ch) {
      // Если символ в строке str совпадает с символом в строке accept,
      // возвращаем указатель на этот символ в строке str
      if (*str == *ch) {
        return (char *)str;
      }
      ++ch;
    }
    // Переходим к следующему символу в строке str
    ++str;
  }
  // Если не найдено ни одного совпадения, возвращаем NULL
  return NULL;
}
