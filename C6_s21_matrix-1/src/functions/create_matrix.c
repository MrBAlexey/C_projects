#include "../s21_matrix.h"

int s21_memory_allocate(matrix_t *new) {
  int exit_flag = s21_OK;

  new->matrix = calloc(new->rows, sizeof(double *));
  for (int i = 0; i < new->rows; i++) {
    new->matrix[i] = calloc(new->columns, sizeof(double));

    if (new->matrix[i] == NULL) {
      exit_flag = s21_INCORRECT_MATRIX_ERROR;
      s21_remove_matrix(new);
    }
  }
  return exit_flag;
}

int s21_check_valid_matrix(matrix_t *new) {
  int exit_flag = s21_OK;

  if (new == NULL || new->rows <= 0 || new->columns <= 0 ||
      new->matrix == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  }
  return exit_flag;
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int exit_flag = s21_OK;

  result->rows = rows;
  result->columns = columns;
  s21_memory_allocate(result);

  if (s21_check_valid_matrix(result) != s21_OK) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
    s21_remove_matrix(result);
  }

  return exit_flag;
}

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL) {
    for (int i = 0; A->matrix && i < A->rows; i++) {
      if (A->matrix[i] != NULL) free(A->matrix[i]);
    }
    free(A->matrix);
    A->matrix = NULL;
    A->columns = 0;
    A->rows = 0;
    A = NULL;
  }
}
