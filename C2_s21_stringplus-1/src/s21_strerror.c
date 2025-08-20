#include "s21_strerror.h"

#include <stdio.h>

char *s21_strerror(int errnum) {
  char *error;
  static char buff[500] = {'\0'};
  if (errnum >= 0 && errnum < ERROR_LIST) {
    error = error_list[errnum];
  } else {
#if defined __APPLE__
    sprintf(buff, "Unknown error: %d", errnum);
#elif __linux__
    sprintf(buff, "Unknown error %d", errnum);
#endif
    error = buff;
  }
  return error;
}