#ifndef S21_SPRINTF_H
#define S21_SPRINTF_H

#include "s21_string.h"

typedef struct s_spec {
  char spec;
  char flags[5];
  int percision;
  int width;
  char len;
} t_spec;

void handle_percent(char **str, char *format, va_list arg_list, int *idx);
void parse_percent(char *format, va_list arg_list, t_spec *arg_params,
                   int *idx);
void execute_c(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_d(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_i(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_e(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_caps_e(char **str, char *format, va_list arg_list,
                    t_spec arg_params);
void execute_f(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_g(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_caps_g(char **str, char *format, va_list arg_list,
                    t_spec arg_params);
void execute_o(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_s(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_u(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_x(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_caps_x(char **str, char *format, va_list arg_list,
                    t_spec arg_params);
void execute_p(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_n(char **str, char *format, va_list arg_list, t_spec arg_params);
void execute_prc(char **str, char *format, va_list arg_list, t_spec arg_params);

#endif