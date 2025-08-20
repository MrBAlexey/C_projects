#include "s21_string.h"

void *s21_trim(const char *src, const char *trim_chars) {
  // Находим начало строки
  const char *start = src;

  // Пропускаем символы из trim_chars в начале строки
  while (*start && s21_strchr(trim_chars, *start) != NULL) {
    ++start;
  }

  // Если достигнут конец строки, возвращаем NULL
  if (*start == '\0') {
    return NULL;
  }

  // Находим конец строки
  const char *end = start;
  while (*end) {
    ++end;
  }
  --end;

  // Пропускаем символы из trim_chars в конце строки
  while (end > start && s21_strchr(trim_chars, *end) != NULL) {
    --end;
  }

  // Если строка пустая, возвращаем NULL
  if (end < start) {
    return NULL;
  }

  // Копируем подстроку без символов из trim_chars в новый буфер
  s21_size_t len = end - start + 1;
  char *result = (char *)malloc(len + 1);
  if (result == NULL) {
    return NULL;
  }
  s21_memcpy(result, start, len);
  result[len] = '\0';

  return result;
}
