#include "s21_matrix.h"

static int s21_is_valid_matrix(s21_matrix *A) {
  return A != NULL && A->rows > 0 && A->columns > 0 && A->matrix != NULL;
}

static int s21_create_minor(s21_matrix *A, int skip_row, int skip_col,
                            s21_matrix *minor) {
  int code = s21_create_matrix(A->rows - 1, A->columns - 1, minor);
  if (code != OK) return code;

  int mi = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == skip_row) continue;
    int mj = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == skip_col) continue;
      minor->matrix[mi][mj++] = A->matrix[i][j];
    }
    mi++;
  }

  return OK;
}

int s21_create_matrix(int rows, int columns, s21_matrix *result) {
  int code = OK;
  if (result == NULL || rows <= 0 || columns <= 0) {
    code = INCORRECT_MATRIX;
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = (double **)calloc(rows, sizeof(double *));
    if (result->matrix == NULL) {
      code = INCORRECT_MATRIX;
    } else {
      for (int i = 0; i < rows && code == OK; i++) {
        result->matrix[i] = (double *)calloc(columns, sizeof(double));
        if (result->matrix[i] == NULL) {
          code = INCORRECT_MATRIX;
        }
      }
      if (code != OK) {
        s21_remove_matrix(result);
      }
    }
  }
  return code;
}

void s21_remove_matrix(s21_matrix *A) {
  if (A != NULL) {
    if (A->matrix != NULL) {
      for (int i = 0; i < A->rows; i++) {
        free(A->matrix[i]);
      }
      free(A->matrix);
    }
    A->matrix = NULL;
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_eq_matrix(s21_matrix *A, s21_matrix *B) {
  int result = SUCCESS;
  if (!s21_is_valid_matrix(A) || !s21_is_valid_matrix(B) ||
      A->rows != B->rows || A->columns != B->columns) {
    result = FAILURE;
  } else {
    for (int i = 0; i < A->rows && result == SUCCESS; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) > S21_EPS) {
          result = FAILURE;
          break;
        }
      }
    }
  }
  return result;
}

int s21_sum_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || !s21_is_valid_matrix(B) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    code = CALCULATION_ERROR;
  } else {
    code = s21_create_matrix(A->rows, A->columns, result);
    if (code == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
        }
      }
    }
  }
  return code;
}

int s21_sub_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || !s21_is_valid_matrix(B) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    code = CALCULATION_ERROR;
  } else {
    code = s21_create_matrix(A->rows, A->columns, result);
    if (code == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
        }
      }
    }
  }
  return code;
}

int s21_mult_number(s21_matrix *A, double number, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else {
    code = s21_create_matrix(A->rows, A->columns, result);
    if (code == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
        }
      }
    }
  }
  return code;
}

int s21_mult_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || !s21_is_valid_matrix(B) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else if (A->columns != B->rows) {
    code = CALCULATION_ERROR;
  } else {
    code = s21_create_matrix(A->rows, B->columns, result);
    if (code == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->columns; j++) {
          double sum = 0.0;
          for (int k = 0; k < A->columns; k++) {
            sum += A->matrix[i][k] * B->matrix[k][j];
          }
          result->matrix[i][j] = sum;
        }
      }
    }
  }
  return code;
}

int s21_transpose(s21_matrix *A, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else {
    code = s21_create_matrix(A->columns, A->rows, result);
    if (code == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[j][i] = A->matrix[i][j];
        }
      }
    }
  }
  return code;
}

int s21_determinant(s21_matrix *A, double *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else if (A->rows != A->columns) {
    code = CALCULATION_ERROR;
  } else if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    double det = 0.0;
    for (int j = 0; j < A->columns; j++) {
      s21_matrix minor = {0};
      code = s21_create_minor(A, 0, j, &minor);
      if (code != OK) break;

      double minor_det = 0.0;
      code = s21_determinant(&minor, &minor_det);
      s21_remove_matrix(&minor);
      if (code != OK) break;

      double sign = (j % 2 == 0) ? 1.0 : -1.0;
      det += sign * A->matrix[0][j] * minor_det;
    }
    if (code == OK) {
      *result = det;
    }
  }
  return code;
}

int s21_calc_complements(s21_matrix *A, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else if (A->rows != A->columns) {
    code = CALCULATION_ERROR;
  } else {
    code = s21_create_matrix(A->rows, A->columns, result);
    if (code == OK) {
      if (A->rows == 1) {
        result->matrix[0][0] = 1.0;
      } else {
        for (int i = 0; i < A->rows && code == OK; i++) {
          for (int j = 0; j < A->columns; j++) {
            s21_matrix minor = {0};
            code = s21_create_minor(A, i, j, &minor);
            if (code != OK) break;

            double det_minor = 0.0;
            code = s21_determinant(&minor, &det_minor);
            s21_remove_matrix(&minor);
            if (code != OK) break;

            double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
            result->matrix[i][j] = sign * det_minor;
          }
        }
      }
      if (code != OK) {
        s21_remove_matrix(result);
      }
    }
  }
  return code;
}

int s21_inverse_matrix(s21_matrix *A, s21_matrix *result) {
  int code = OK;
  if (!s21_is_valid_matrix(A) || result == NULL) {
    code = INCORRECT_MATRIX;
  } else if (A->rows != A->columns) {
    code = CALCULATION_ERROR;
  } else {
    double det = 0.0;
    code = s21_determinant(A, &det);
    if (code == OK && fabs(det) < S21_EPS) {
      code = CALCULATION_ERROR;
    }
    if (code == OK) {
      s21_matrix complements = {0};
      s21_matrix transposed = {0};

      code = s21_calc_complements(A, &complements);
      if (code == OK) {
        code = s21_transpose(&complements, &transposed);
      }
      if (code == OK) {
        code = s21_mult_number(&transposed, 1.0 / det, result);
      }

      s21_remove_matrix(&complements);
      s21_remove_matrix(&transposed);
    }
  }
  return code;
}
