#include "s21_matrix_test.h"

START_TEST(inverse1) {
  int rows = 3;
  int cols = 3;

  matrix_t m = {0};
  matrix_t check = {0};
  matrix_t res = {0};

  s21_create_matrix(rows, cols, &m);
  s21_create_matrix(rows, cols, &check);

  m.matrix[0][0] = 2;
  m.matrix[0][1] = 5;
  m.matrix[0][2] = 7;
  m.matrix[1][0] = 6;
  m.matrix[1][1] = 3;
  m.matrix[1][2] = 4;
  m.matrix[2][0] = 5;
  m.matrix[2][1] = -2;
  m.matrix[2][2] = -3;

  check.matrix[0][0] = 1;
  check.matrix[0][1] = -1;
  check.matrix[0][2] = 1;
  check.matrix[1][0] = -38;
  check.matrix[1][1] = 41;
  check.matrix[1][2] = -34;
  check.matrix[2][0] = 27;
  check.matrix[2][1] = -29;
  check.matrix[2][2] = 24;

  ck_assert_int_eq(s21_inverse_matrix(&m, &res), OK);
  ck_assert_int_eq(s21_eq_matrix(&res, &check), 1);

  s21_remove_matrix(&m);
  s21_remove_matrix(&res);
  s21_remove_matrix(&check);
}
END_TEST

START_TEST(inverse2) {
  int rows = 2;
  int cols = 2;

  matrix_t m;
  matrix_t check;
  matrix_t res;

  s21_create_matrix(rows, cols, &m);
  s21_create_matrix(rows, cols, &check);

  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[1][0] = 6;
  m.matrix[1][1] = 7;

  ck_assert_int_eq(s21_inverse_matrix(&m, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], -1.4, 1);
  ck_assert_double_eq_tol(res.matrix[0][1], 0.4, 1);
  ck_assert_double_eq_tol(res.matrix[1][0], 1.2, 1);
  ck_assert_double_eq_tol(res.matrix[1][1], -0.2, 1);

  s21_remove_matrix(&m);
  s21_remove_matrix(&res);
  s21_remove_matrix(&check);
}
END_TEST

START_TEST(inverse_error1) {
  int rows = 3;
  int cols = 3;

  matrix_t m;
  matrix_t res;

  s21_create_matrix(rows, cols, &m);

  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[0][2] = 3;
  m.matrix[1][0] = 4;
  m.matrix[1][1] = 5;
  m.matrix[1][2] = 6;
  m.matrix[2][0] = 7;
  m.matrix[2][1] = 8;
  m.matrix[2][2] = 9;

  ck_assert_int_eq(s21_inverse_matrix(&m, &res), ARITHMETIC_ERROR);

  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_error2) {
  int rows = 3;
  int cols = 2;

  matrix_t m = {0};
  matrix_t res = {0};

  s21_create_matrix(rows, cols, &m);
  ck_assert_int_eq(s21_inverse_matrix(&m, &res), ARITHMETIC_ERROR);

  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_error3) {
  int rows = -3;
  int cols = -2;

  matrix_t m = {0};
  matrix_t res = {0};

  s21_create_matrix(rows, cols, &m);
  ck_assert_int_eq(s21_inverse_matrix(&m, &res), INCORRECT_MATRIX);

  s21_remove_matrix(&m);
}
END_TEST

Suite *suite_inverse_matrix(void) {
  Suite *s = suite_create("\033[30;43m S21_INVERSE_MATRIX \033[0m");

  TCase *tc = tcase_create("tcase_inverse_matrix");
  tcase_add_test(tc, inverse1);
  tcase_add_test(tc, inverse2);

  TCase *tc_error = tcase_create("tcase_error_tests");
  tcase_add_test(tc, inverse_error1);
  tcase_add_test(tc, inverse_error2);
  tcase_add_test(tc, inverse_error3);

  suite_add_tcase(s, tc);
  suite_add_tcase(s, tc_error);
  return s;
}