#include "../s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int exit_flag = S21_SUCCESS;

  if (s21_check_valid_matrix(A) != s21_OK ||
      s21_check_valid_matrix(B) != s21_OK) {
    exit_flag = S21_FAILURE;
  } else {
    if (A->rows == B->rows && A->columns == B->columns) {
      for (int i = 0; i < A->rows && exit_flag == S21_SUCCESS; i++) {
        for (int j = 0; j < B->columns && exit_flag == S21_SUCCESS; j++) {
          if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPSILON) {
            exit_flag = S21_FAILURE;
          }
        }
      }
    } else
      exit_flag = S21_FAILURE;
  }
  return exit_flag;
}