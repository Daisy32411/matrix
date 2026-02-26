#include "s21_matrix.h"

#define SUCCESS 1
#define FAILURE 0

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL && A->matrix != NULL) {
    for (int i = 0; i < A->rows; ++i) free(A->matrix[i]);
    free(A->matrix);
    A->matrix = NULL;
  }
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int ret = OK;
  if (result == NULL || rows <= 0 || columns <= 0) {
    ret = INCORRECT_MATRIX;
  } else {
    result->rows = rows;
    result->columns = columns;

    result->matrix = malloc(rows * sizeof(double *));
    if (result->matrix != NULL) {
      for (int i = 0; i < rows; ++i) {
        result->matrix[i] = malloc(columns * sizeof(double));
        if (!result->matrix[i]) {
          for (int j = 0; j < i; j++) free(result->matrix[j]);
          free(result->matrix);
          ret = INCORRECT_MATRIX;
        }
      }
    } else
      ret = INCORRECT_MATRIX;
  }

  return ret;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int ret = SUCCESS;
  if (!s21_is_correct_matrix(A) || !s21_is_correct_matrix(B) ||
      A->rows != B->rows || A->columns != B->columns) {
    ret = FAILURE;
  } else {
    int r = A->rows, c = A->columns;

    for (int i = 0; i < r && ret == SUCCESS; ++i) {
      for (int j = 0; j < c && ret == SUCCESS; ++j) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1E-6) ret = FAILURE;
      }
    }
  }

  return ret;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int ret = OK;
  if (!s21_is_correct_matrix(A) || !s21_is_correct_matrix(B)) {
    ret = INCORRECT_MATRIX;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    ret = ARITHMETIC_ERROR;
  } else {
    ret = s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows && ret == OK; ++i)
      for (int j = 0; j < A->columns; ++j)
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
  }

  return ret;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int ret = 0;
  if (!s21_is_correct_matrix(A) || !s21_is_correct_matrix(B)) {
    ret = 1;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    ret = 2;
  } else {
    ret = s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows && ret == 0; ++i)
      for (int j = 0; j < A->columns; ++j)
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
  }

  return ret;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int ret = 0;
  if (!s21_is_correct_matrix(A)) {
    ret = 1;
  } else {
    ret = s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows && ret == 0; ++i)
      for (int j = 0; j < A->columns; ++j)
        result->matrix[i][j] = A->matrix[i][j] * number;
  }

  return ret;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int ret = 0;
  if (!s21_is_correct_matrix(A) || !s21_is_correct_matrix(B)) {
    ret = 1;
  } else if (A->columns != B->rows) {
    ret = 2;
  } else {
    int new_r = A->rows;
    int new_c = B->columns;
    int l = A->columns;
    ret = s21_create_matrix(new_r, new_c, result);
    for (int i = 0; i < new_r && ret == 0; ++i)
      for (int j = 0; j < new_c; ++j) {
        double el = 0;
        for (int k = 0; k < l; ++k) el += A->matrix[i][k] * B->matrix[k][j];
        result->matrix[i][j] = el;
      }
  }

  return ret;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int ret = 0;
  if (!s21_is_correct_matrix(A)) {
    ret = 1;
  } else {
    int new_r = A->columns;
    int new_c = A->rows;
    ret = s21_create_matrix(new_r, new_c, result);
    for (int i = 0; i < new_r && ret == 0; ++i)
      for (int j = 0; j < new_c; ++j) result->matrix[i][j] = A->matrix[j][i];
  }

  return ret;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int ret = 0;
  if (!s21_is_correct_matrix(A))
    ret = 1;
  else if (A->columns != A->rows)
    ret = 2;
  else {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows; ++i)
      for (int j = 0; j < A->columns; ++j) {
        matrix_t m = {0};
        s21_create_matrix(A->rows - 1, A->columns - 1, &m);
        s21_get_new_matrix(i, j, A, &m);
        double minor = s21_determinant_calculating(&m);
        double calc_comp = pow(-1, i + j) * minor;
        result->matrix[i][j] = calc_comp;
        s21_remove_matrix(&m);
      }
  }
  return ret;
}

int s21_determinant(matrix_t *A, double *result) {
  int ret = 0;
  if (!s21_is_correct_matrix(A))
    ret = 1;
  else if (A->columns != A->rows)
    ret = 2;
  else {
    *result = s21_determinant_calculating(A);
  }

  return ret;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int ret = 0;
  double det;
  s21_determinant(A, &det);
  if (!s21_is_correct_matrix(A))
    ret = 1;
  else if (A->columns != A->rows || det == 0)
    ret = 2;
  else {
    matrix_t calc_comp = {0};
    matrix_t calc_comp_t = {0};

    s21_calc_complements(A, &calc_comp);
    s21_transpose(&calc_comp, &calc_comp_t);
    s21_mult_number(&calc_comp_t, 1 / det, result);

    s21_remove_matrix(&calc_comp);
    s21_remove_matrix(&calc_comp_t);
  }

  return ret;
}