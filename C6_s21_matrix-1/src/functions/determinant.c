#include "../s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  }

  else if (A->rows != A->columns || result == NULL) {
    exit_flag = s21_CALCULATION_ERROR;
  }

  else if (A->rows == 1)
    *result = A->matrix[0][0];

  else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  }

  else {
    double sign = 1.0;

    for (int i = 0; i < A->columns; i++) {
      //при пересдаче исправить на matrix_t minor_matrix = {0};
      matrix_t minor_matrix;
      s21_minor_matrix(0, i, A, &minor_matrix);

      double temp = 0;
      s21_determinant(&minor_matrix, &temp);

      *result += sign * temp * A->matrix[0][i];
      sign = -sign;

      s21_remove_matrix(&minor_matrix);
    }
  }

  return exit_flag;
}