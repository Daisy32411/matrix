#include "s21_matrix.h"

int s21_is_correct_matrix(matrix_t *A) {
  int error = SUCCESS;
  if (A->columns < 1 || A->rows < 1 || !A->matrix) {
    error = FAILURE;
  }
  return error;
}

double s21_determinant_calculating(matrix_t *A) {
  double det = 0;
  if (A->rows == 1)
    det = A->matrix[0][0];
  else if (A->rows == 2)
    det = A->matrix[0][0] * A->matrix[1][1] - A->matrix[1][0] * A->matrix[0][1];
  else {
    for (int j = 0; j < A->columns; ++j) {
      matrix_t B = {0};
      s21_create_matrix(A->rows - 1, A->columns - 1, &B);
      s21_get_new_matrix(0, j, A, &B);
      if (j % 2 == 0)
        det += A->matrix[0][j] * s21_determinant_calculating(&B);
      else
        det -= A->matrix[0][j] * s21_determinant_calculating(&B);

      s21_remove_matrix(&B);
    }
  }

  return det;
}

void s21_get_new_matrix(int row, int col, matrix_t *src, matrix_t *dst) {
  if (s21_is_correct_matrix(src) && s21_is_correct_matrix(dst)) {
    int new_r = 0;
    for (int i = 0; i < src->rows; ++i) {
      int new_c = 0;
      if (i == row) continue;
      for (int j = 0; j < src->columns; ++j) {
        if (j == col) continue;
        dst->matrix[new_r][new_c] = src->matrix[i][j];
        new_c++;
      }
      new_r++;
    }
  }
}