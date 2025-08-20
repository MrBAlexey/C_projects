#include "../s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int exit_flag = s21_OK;

  if (s21_check_valid_matrix(A) != s21_OK || A->rows != A->columns ||
      result == NULL) {
    exit_flag = s21_INCORRECT_MATRIX_ERROR;
  } else {
    double determinant = 0.0;
    if (s21_determinant(A, &determinant) == s21_OK) {
      matrix_t complements_matrix;
      if (s21_calc_complements(A, &complements_matrix) == s21_OK) {
        matrix_t transpose_compl_matrix;
        if (s21_transpose(&complements_matrix, &transpose_compl_matrix) ==
            s21_OK) {
          exit_flag =
              s21_mult_number(&transpose_compl_matrix, 1 / determinant, result);
          s21_remove_matrix(&transpose_compl_matrix);
        }
        s21_remove_matrix(&complements_matrix);
      }
    }
  }
  return exit_flag;
}