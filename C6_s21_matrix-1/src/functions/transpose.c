#include "../s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK || result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else {
    if (s21_create_matrix(A->columns, A->rows, result) == s21_OK) {
      for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->columns; j++) {
          result->matrix[i][j] = A->matrix[j][i];
        }
      }
    } else
      exit_flag = s21_INCORRECT_MATRIX_ERROR;
  }
  return exit_flag;
}