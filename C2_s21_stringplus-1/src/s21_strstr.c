#include "s21_string.h"

char *s21_strstr(const char *haystack, const char *needle) {
  // Обработка случаев, когда строка-needle пустая или пустая строка-haystack
  if (*needle == '\0') return (char *)haystack;

  // Поиск вхождения первого символа needle в haystack
  while (*haystack != '\0') {
    // Если символы совпадают, проверяем, является ли подстрока needle
    // совпадающей с остальной частью haystack
    if (*haystack == *needle) {
      const char *h = haystack;
      const char *n = needle;
      // Сравнение остальной части стога с подстрокой иглы
      while (*h != '\0' && *n != '\0' && *h == *n) {
        h++;
        n++;
      }
      // Если все символы подстроки иглы совпадают, возвращаем указатель на
      // начало вхождения
      if (*n == '\0') return (char *)haystack;
    }
    // Переход к следующему символу в стоге
    haystack++;
  }
  // Вхождение не найдено
  return S21_NULL;
}
