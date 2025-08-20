#include "string.h"

int is_delimiter(char ch, const char *delim);

char *s21_strtok(char *str, const char *delim) {
  // Статическая переменная для хранения текущего состояния
  static char *next_token = NULL;

  // Если передана новая строка, начинаем обработку с начала
  if (str != NULL) {
    next_token = str;
  }

  // Пропускаем разделители в начале строки
  while (*next_token && is_delimiter(*next_token, delim)) {
    ++next_token;
  }

  // Если достигнут конец строки, возвращаем NULL
  if (*next_token == '\0') {
    return NULL;
  }

  // Находим конец текущего токена
  char *token_end = next_token;
  while (*token_end && !is_delimiter(*token_end, delim)) {
    ++token_end;
  }

  // Заменяем разделитель в конце токена на нулевой символ
  *token_end = '\0';

  // Сохраняем указатель на начало следующего токена
  char *result = next_token;

  // Перемещаем указатель на начало следующего токена
  next_token = token_end + 1;

  return result;
}

// Функция для проверки, является ли символ разделителем
int is_delimiter(char ch, const char *delim) {
  while (*delim) {
    if (ch == *delim) {
      return 1;
    }
    ++delim;
  }
  return 0;
}
