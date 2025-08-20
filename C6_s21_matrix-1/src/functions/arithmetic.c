#include "../s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK ||
      s21_check_valid_matrix(B) != s21_OK || result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else {
    if (A->rows != B->rows && A->columns != B->columns) {
      exit_flag = s21_CALCULATION_ERROR;
    } else {
      if (s21_create_matrix(A->rows, B->columns, result) == s21_OK) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < B->columns; j++) {
            result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
          }
        }
      } else {
        s21_remove_matrix(result);
        exit_flag = s21_CALCULATION_ERROR;
      }
    }
  }
  return exit_flag;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK ||
      s21_check_valid_matrix(B) != s21_OK || result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else {
    if (A->rows != B->rows && A->columns != B->columns) {
      exit_flag = s21_CALCULATION_ERROR;
    } else {
      if (s21_create_matrix(A->rows, B->columns, result) == s21_OK) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < B->columns; j++) {
            result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
          }
        }
      } else {
        s21_remove_matrix(result);
        exit_flag = s21_CALCULATION_ERROR;
      }
    }
  }
  return exit_flag;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK || result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else if ((isinf(number) || isnan(number))) {
    exit_flag = s21_CALCULATION_ERROR;
  } else {
    if (s21_create_matrix(A->rows, A->columns, result) == s21_OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
          //ВНИМАНИЕ КОСТЫЛЬ!!!!
          //   if (result->matrix[i][j] - 0 <= EPSILON && result->matrix[i][j]
          //   > -1)
          //     result->matrix[i][j] = 0;
        }
      }
    } else {
      s21_remove_matrix(result);
      exit_flag = s21_CALCULATION_ERROR;
    }
  }
  return exit_flag;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK ||
      s21_check_valid_matrix(B) != s21_OK || result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else {
    if (A->columns != B->rows) {
      exit_flag = s21_CALCULATION_ERROR;
    } else {
      if (s21_create_matrix(A->rows, B->columns, result) == s21_OK) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < B->columns; j++) {
            for (int k = 0; k < A->columns; k++) {
              result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
              //ВНИМАНИЕ КОСТЫЛЬ!!!!
              // if (result->matrix[i][k] - 0 <= EPSILON &&
              //     result->matrix[i][k] > -1) {
              //   result->matrix[i][k] = 0;
              //}
            }
          }
        }
      } else {
        s21_remove_matrix(result);
        exit_flag = s21_CALCULATION_ERROR;
      }
    }
  }
  return exit_flag;
}