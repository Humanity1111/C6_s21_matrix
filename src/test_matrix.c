#include <check.h>

#include "s21_matrix.h"

START_TEST(test_create_remove_matrix_ok) {
  s21_matrix m = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &m), OK);
  ck_assert_ptr_nonnull(m.matrix);
  ck_assert_int_eq(m.rows, 2);
  ck_assert_int_eq(m.columns, 3);
  for (int i = 0; i < m.rows; i++) {
    for (int j = 0; j < m.columns; j++) {
      ck_assert_double_eq_tol(m.matrix[i][j], 0.0, S21_EPS);
    }
  }
  s21_remove_matrix(&m);
  ck_assert_ptr_null(m.matrix);
  ck_assert_int_eq(m.rows, 0);
  ck_assert_int_eq(m.columns, 0);
}
END_TEST

START_TEST(test_create_matrix_invalid) {
  s21_matrix m = {0};
  ck_assert_int_eq(s21_create_matrix(0, 3, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, -1, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, 3, NULL), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_eq_matrix_ok_and_tol) {
  s21_matrix a = {0}, b = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(2, 2, &b);
  a.matrix[0][0] = 1.1234561;
  a.matrix[0][1] = 2.0;
  a.matrix[1][0] = -3.0;
  a.matrix[1][1] = 4.0;
  b.matrix[0][0] = 1.1234567;
  b.matrix[0][1] = 2.0;
  b.matrix[1][0] = -3.0;
  b.matrix[1][1] = 4.0;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), SUCCESS);
  b.matrix[1][1] = 4.1;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(test_eq_matrix_invalid) {
  s21_matrix a = {0}, b = {0};
  s21_create_matrix(2, 2, &a);
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(test_sum_matrix_ok) {
  s21_matrix a = {0}, b = {0}, r = {0}, expected = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(2, 2, &b);
  s21_create_matrix(2, 2, &expected);

  a.matrix[0][0] = 1.0;
  a.matrix[0][1] = 2.0;
  a.matrix[1][0] = 3.0;
  a.matrix[1][1] = 4.0;
  b.matrix[0][0] = 5.0;
  b.matrix[0][1] = 6.0;
  b.matrix[1][0] = 7.0;
  b.matrix[1][1] = 8.0;
  expected.matrix[0][0] = 6.0;
  expected.matrix[0][1] = 8.0;
  expected.matrix[1][0] = 10.0;
  expected.matrix[1][1] = 12.0;

  ck_assert_int_eq(s21_sum_matrix(&a, &b, &r), OK);
  ck_assert_int_eq(s21_eq_matrix(&r, &expected), SUCCESS);

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&r);
  s21_remove_matrix(&expected);
}
END_TEST

START_TEST(test_sum_matrix_errors) {
  s21_matrix a = {0}, b = {0}, r = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(3, 2, &b);
  ck_assert_int_eq(s21_sum_matrix(&a, &b, &r), CALCULATION_ERROR);
  ck_assert_int_eq(s21_sum_matrix(&a, NULL, &r), INCORRECT_MATRIX);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(test_sub_matrix_ok) {
  s21_matrix a = {0}, b = {0}, r = {0}, expected = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(2, 2, &b);
  s21_create_matrix(2, 2, &expected);
  a.matrix[0][0] = 8.0;
  a.matrix[0][1] = 7.0;
  a.matrix[1][0] = 6.0;
  a.matrix[1][1] = 5.0;
  b.matrix[0][0] = 1.0;
  b.matrix[0][1] = 2.0;
  b.matrix[1][0] = 3.0;
  b.matrix[1][1] = 4.0;
  expected.matrix[0][0] = 7.0;
  expected.matrix[0][1] = 5.0;
  expected.matrix[1][0] = 3.0;
  expected.matrix[1][1] = 1.0;
  ck_assert_int_eq(s21_sub_matrix(&a, &b, &r), OK);
  ck_assert_int_eq(s21_eq_matrix(&r, &expected), SUCCESS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&r);
  s21_remove_matrix(&expected);
}
END_TEST

START_TEST(test_mult_number_ok) {
  s21_matrix a = {0}, r = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1.5;
  a.matrix[0][1] = -2.0;
  a.matrix[1][0] = 0.5;
  a.matrix[1][1] = 3.0;
  ck_assert_int_eq(s21_mult_number(&a, 2.0, &r), OK);
  ck_assert_double_eq_tol(r.matrix[0][0], 3.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[0][1], -4.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][0], 1.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][1], 6.0, S21_EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&r);
}
END_TEST

START_TEST(test_mult_matrix_ok) {
  s21_matrix a = {0}, b = {0}, r = {0};
  s21_create_matrix(3, 2, &a);
  s21_create_matrix(2, 3, &b);

  a.matrix[0][0] = 1;
  a.matrix[0][1] = 4;
  a.matrix[1][0] = 2;
  a.matrix[1][1] = 5;
  a.matrix[2][0] = 3;
  a.matrix[2][1] = 6;

  b.matrix[0][0] = 1;
  b.matrix[0][1] = -1;
  b.matrix[0][2] = 1;
  b.matrix[1][0] = 2;
  b.matrix[1][1] = 3;
  b.matrix[1][2] = 4;

  ck_assert_int_eq(s21_mult_matrix(&a, &b, &r), OK);
  ck_assert_double_eq_tol(r.matrix[0][0], 9, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[0][1], 11, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[0][2], 17, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][0], 12, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][1], 13, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][2], 22, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[2][0], 15, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[2][1], 15, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[2][2], 27, S21_EPS);

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&r);
}
END_TEST

START_TEST(test_mult_matrix_error) {
  s21_matrix a = {0}, b = {0}, r = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(3, 2, &b);
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &r), CALCULATION_ERROR);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(test_transpose_ok) {
  s21_matrix a = {0}, r = {0};
  s21_create_matrix(2, 3, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[0][2] = 3;
  a.matrix[1][0] = 4;
  a.matrix[1][1] = 5;
  a.matrix[1][2] = 6;
  ck_assert_int_eq(s21_transpose(&a, &r), OK);
  ck_assert_int_eq(r.rows, 3);
  ck_assert_int_eq(r.columns, 2);
  ck_assert_double_eq_tol(r.matrix[2][1], 6.0, S21_EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&r);
}
END_TEST

START_TEST(test_determinant_1x1_2x2_3x3) {
  s21_matrix a = {0}, b = {0}, c = {0};
  double det = 0.0;
  s21_create_matrix(1, 1, &a);
  a.matrix[0][0] = 7.0;
  ck_assert_int_eq(s21_determinant(&a, &det), OK);
  ck_assert_double_eq_tol(det, 7.0, S21_EPS);

  s21_create_matrix(2, 2, &b);
  b.matrix[0][0] = 1;
  b.matrix[0][1] = 2;
  b.matrix[1][0] = 3;
  b.matrix[1][1] = 4;
  ck_assert_int_eq(s21_determinant(&b, &det), OK);
  ck_assert_double_eq_tol(det, -2.0, S21_EPS);

  s21_create_matrix(3, 3, &c);
  c.matrix[0][0] = 1;
  c.matrix[0][1] = 2;
  c.matrix[0][2] = 3;
  c.matrix[1][0] = 4;
  c.matrix[1][1] = 5;
  c.matrix[1][2] = 6;
  c.matrix[2][0] = 7;
  c.matrix[2][1] = 8;
  c.matrix[2][2] = 9;
  ck_assert_int_eq(s21_determinant(&c, &det), OK);
  ck_assert_double_eq_tol(det, 0.0, S21_EPS);

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&c);
}
END_TEST

START_TEST(test_determinant_errors) {
  s21_matrix a = {0};
  double det = 0.0;
  s21_create_matrix(2, 3, &a);
  ck_assert_int_eq(s21_determinant(&a, &det), CALCULATION_ERROR);
  ck_assert_int_eq(s21_determinant(NULL, &det), INCORRECT_MATRIX);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(test_calc_complements_ok) {
  s21_matrix a = {0}, r = {0};
  s21_create_matrix(3, 3, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[0][2] = 3;
  a.matrix[1][0] = 0;
  a.matrix[1][1] = 4;
  a.matrix[1][2] = 2;
  a.matrix[2][0] = 5;
  a.matrix[2][1] = 2;
  a.matrix[2][2] = 1;
  ck_assert_int_eq(s21_calc_complements(&a, &r), OK);
  ck_assert_double_eq_tol(r.matrix[0][0], 0.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[0][1], 10.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[0][2], -20.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][0], 4.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][1], -14.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[1][2], 8.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[2][0], -8.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[2][1], -2.0, S21_EPS);
  ck_assert_double_eq_tol(r.matrix[2][2], 4.0, S21_EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&r);
}
END_TEST

START_TEST(test_calc_complements_1x1_and_error) {
  s21_matrix a = {0}, b = {0}, r = {0};
  s21_create_matrix(1, 1, &a);
  a.matrix[0][0] = 42.0;
  ck_assert_int_eq(s21_calc_complements(&a, &r), OK);
  ck_assert_double_eq_tol(r.matrix[0][0], 1.0, S21_EPS);

  s21_create_matrix(2, 3, &b);
  ck_assert_int_eq(s21_calc_complements(&b, &r), CALCULATION_ERROR);

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&r);
}
END_TEST

START_TEST(test_inverse_matrix_ok) {
  s21_matrix a = {0}, inv = {0};
  s21_create_matrix(3, 3, &a);
  a.matrix[0][0] = 2;
  a.matrix[0][1] = 5;
  a.matrix[0][2] = 7;
  a.matrix[1][0] = 6;
  a.matrix[1][1] = 3;
  a.matrix[1][2] = 4;
  a.matrix[2][0] = 5;
  a.matrix[2][1] = -2;
  a.matrix[2][2] = -3;

  ck_assert_int_eq(s21_inverse_matrix(&a, &inv), OK);
  ck_assert_double_eq_tol(inv.matrix[0][0], 1.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[0][1], -1.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[0][2], 1.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[1][0], -38.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[1][1], 41.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[1][2], -34.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[2][0], 27.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[2][1], -29.0, S21_EPS);
  ck_assert_double_eq_tol(inv.matrix[2][2], 24.0, S21_EPS);

  s21_remove_matrix(&a);
  s21_remove_matrix(&inv);
}
END_TEST

START_TEST(test_inverse_matrix_error) {
  s21_matrix a = {0}, r = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 2;
  a.matrix[1][1] = 4;
  ck_assert_int_eq(s21_inverse_matrix(&a, &r), CALCULATION_ERROR);
  s21_remove_matrix(&a);
}
END_TEST

Suite *matrix_suite(void) {
  Suite *suite = suite_create("s21_matrix");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_create_remove_matrix_ok);
  tcase_add_test(tc, test_create_matrix_invalid);
  tcase_add_test(tc, test_eq_matrix_ok_and_tol);
  tcase_add_test(tc, test_eq_matrix_invalid);
  tcase_add_test(tc, test_sum_matrix_ok);
  tcase_add_test(tc, test_sum_matrix_errors);
  tcase_add_test(tc, test_sub_matrix_ok);
  tcase_add_test(tc, test_mult_number_ok);
  tcase_add_test(tc, test_mult_matrix_ok);
  tcase_add_test(tc, test_mult_matrix_error);
  tcase_add_test(tc, test_transpose_ok);
  tcase_add_test(tc, test_determinant_1x1_2x2_3x3);
  tcase_add_test(tc, test_determinant_errors);
  tcase_add_test(tc, test_calc_complements_ok);
  tcase_add_test(tc, test_calc_complements_1x1_and_error);
  tcase_add_test(tc, test_inverse_matrix_ok);
  tcase_add_test(tc, test_inverse_matrix_error);
  suite_add_tcase(suite, tc);
  return suite;
}

int main(void) {
  Suite *suite = matrix_suite();
  SRunner *runner = srunner_create(suite);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
