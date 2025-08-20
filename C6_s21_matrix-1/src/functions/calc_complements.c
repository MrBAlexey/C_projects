#include "../s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK || result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else if (A->rows != A->columns || A->columns < 2) {
    exit_flag = s21_CALCULATION_ERROR;
  } else {
    if (s21_create_matrix(A->rows, A->columns, result) != s21_OK) {
      s21_remove_matrix(result);
      exit_flag = s21_CALCULATION_ERROR;
    } else {
      exit_flag = s21_calc_complements_simple(A, result);
    }
  }
  return exit_flag;
}

int s21_calc_complements_simple(matrix_t *A, matrix_t *result) {
  int exit_flag = s21_OK;

  for (int i = 0; i < A->columns; i++) {
    for (int j = 0; j < A->rows; j++) {
      if (exit_flag == s21_OK) {
        matrix_t minor;
        if (s21_minor_matrix(i, j, A, &minor) == s21_OK) {
          double sign = 0.0;

          exit_flag = s21_determinant(&minor, &sign);

          result->matrix[i][j] = (i + j) % 2 == 0 ? sign : sign * (-1);
          s21_remove_matrix(&minor);
        } else {
          exit_flag = s21_CALCULATION_ERROR;
          s21_remove_matrix(&minor);
        }
      } else {
        break;
      }
    }
  }
  return exit_flag;
}

int s21_minor_matrix(int row, int col, matrix_t *A, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK || A->rows != A->columns ||
      result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else if (A->rows < row || A->columns < col) {
    exit_flag = s21_CALCULATION_ERROR;
  } else {
    if (s21_create_matrix(A->rows - 1, A->columns - 1, result) == s21_OK) {
      int del_row = 0;
      int del_col = 0;

      for (int i = 0; i < result->rows; i++) {
        if (i == row) {
          del_row = 1;
        }
        for (int j = 0; j < result->columns; j++) {
          if (j == col) {
            del_col = 1;
          }
          result->matrix[i][j] = A->matrix[i + del_row][j + del_col];
        }
        del_col = 0;
      }
    } else {
      exit_flag = s21_CALCULATION_ERROR;
      s21_remove_matrix(result);
    }
  }
  return exit_flag;
}