// Arcadia
// Copyright (C) 2024-2026 Michael Heilmann
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "Arcadia/Ring1/Include.h"
#include "Arcadia/Testing/Include.h"
#include <stdlib.h>

void arcadia_cas_multiply_2_3_4(double a[2][3], double b[3][4], double result[2][4]);
void arcadia_cas_multiply_4_2_3(double a[4][2], double b[2][3], double result[4][3]);
void arcadia_cas_matrix_vector_2_3(double a[2][3], double b[3], double result[2]);
double arcadia_cas_determinant_3_3(double a[3][3]);
void arcadia_cas_adjugate_2_2(double a[2][2], double result[2][2]);
void arcadia_cas_cofactor_2_2(double a[2][2], double result[2][2]);
void arcadia_cas_identity_2_2(double result[2][2]);
void arcadia_cas_zero_2_3(double result[2][3]);
void arcadia_cas_add_2_3(double a[2][3], double b[2][3], double result[2][3]);
void arcadia_cas_subtract_2_3(double a[2][3], double b[2][3], double result[2][3]);
void arcadia_cas_scale_2_3(double a[2][3], double s, double result[2][3]);
void arcadia_cas_transpose_2_3(double a[2][3], double result[3][2]);
double arcadia_cas_dot_3_1(double a[3], double b[3]);
void arcadia_cas_vector_multiply_3_1(double a[3], double b[3], double result[3]);
void arcadia_cas_vector_divide_3_1(double a[3], double b[3], double result[3]);

void arcadia_cas_vector_zero_3_1(double result[3]);
void arcadia_cas_vector_add_3_1(double a[3], double b[3], double result[3]);
void arcadia_cas_vector_subtract_3_1(double a[3], double b[3], double result[3]);
void arcadia_cas_vector_scale_3_1(double a[3], double s, double result[3]);
void arcadia_cas_matrix_position_4_4(double a[4][4], double b[3], double result[4]);
void arcadia_cas_matrix_direction_4_4(double a[4][4], double b[3], double result[4]);

static void
testRectangularProduct
  (
    Arcadia_Thread* thread
  )
{
  double a[2][3] = {{1, -2, 3}, {4, 5, -6}};
  double b[3][4] = {{2, 3, 5, 7}, {11, 13, 17, 19}, {23, 29, 31, 37}};
  double ab[2][4];
  arcadia_cas_multiply_2_3_4(a, b, ab);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 4; ++j) {
      double expected = 0;
      for (int k = 0; k < 3; ++k) {
        expected += a[i][k] * b[k][j];
      }
      Arcadia_Tests_assertFalse(thread, ab[i][j] != expected);
    }
  }
}

static int
runRectangularProduct
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testRectangularProduct) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testReverseRectangularProduct
  (
    Arcadia_Thread* thread
  )
{
  double c[4][2] = {{1, 2}, {-3, 4}, {5, -6}, {7, 8}};
  double d[2][3] = {{2, 4, 8}, {3, 9, 27}};
  double cd[4][3];
  arcadia_cas_multiply_4_2_3(c, d, cd);
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 3; ++j) {
      Arcadia_Tests_assertFalse(thread, cd[i][j] != c[i][0] * d[0][j] + c[i][1] * d[1][j]);
    }
  }
}

static int
runReverseRectangularProduct
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testReverseRectangularProduct) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testVectorProducts
  (
    Arcadia_Thread* thread
  )
{
  double a[2][3] = {{1, -2, 3}, {4, 5, -6}};
  double v[3] = {2, -3, 4}, w[3] = {1, 2, -4}, mv[2], out[3];
  arcadia_cas_matrix_vector_2_3(a, v, mv);
  Arcadia_Tests_assertFalse(thread, mv[0] != 20 || mv[1] != -31 || arcadia_cas_dot_3_1(v, w) != -20);
  arcadia_cas_vector_multiply_3_1(v, w, out);
  Arcadia_Tests_assertFalse(thread, out[0] != 2 || out[1] != -6 || out[2] != -16);
  arcadia_cas_vector_divide_3_1(v, w, out);
  Arcadia_Tests_assertFalse(thread, out[0] != 2 || out[1] != -1.5 || out[2] != -1);
}

static int
runVectorProducts
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testVectorProducts) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testDeterminantAndAdjugate
  (
    Arcadia_Thread* thread
  )
{
  double square[3][3] = {{1, 2, 3}, {0, 4, 5}, {1, 0, 6}};
  Arcadia_Tests_assertFalse(thread, arcadia_cas_determinant_3_3(square) != 22);
  double s[2][2] = {{2, 3}, {5, 7}}, adj[2][2], cof[2][2], id[2][2];
  arcadia_cas_adjugate_2_2(s, adj);
  arcadia_cas_cofactor_2_2(s, cof);
  arcadia_cas_identity_2_2(id);
  Arcadia_Tests_assertFalse(thread, adj[0][0] != 7 || adj[0][1] != -3 || adj[1][0] != -5 || adj[1][1] != 2);
}

static int
runDeterminantAndAdjugate
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDeterminantAndAdjugate) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testMatrixArithmetic
  (
    Arcadia_Thread* thread
  )
{
  double a[2][3] = {{1, -2, 3}, {4, 5, -6}};
  double d[2][3] = {{2, 4, 8}, {3, 9, 27}};
  double s[2][2] = {{2, 3}, {5, 7}}, adj[2][2], cof[2][2], id[2][2];
  arcadia_cas_adjugate_2_2(s, adj);
  arcadia_cas_cofactor_2_2(s, cof);
  arcadia_cas_identity_2_2(id);
  double z[2][3], add[2][3], sub[2][3], scaled[2][3], transposed[3][2];
  arcadia_cas_zero_2_3(z);
  arcadia_cas_add_2_3(a, d, add);
  arcadia_cas_subtract_2_3(a, d, sub);
  arcadia_cas_scale_2_3(a, -2, scaled);
  arcadia_cas_transpose_2_3(a, transposed);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      Arcadia_Tests_assertFalse(thread, cof[i][j] != adj[j][i] || id[i][j] != (i == j));
    }
    for (int j = 0; j < 3; ++j) {
      Arcadia_Tests_assertFalse(thread, z[i][j] != 0 || add[i][j] != a[i][j] + d[i][j] ||
          sub[i][j] != a[i][j] - d[i][j] || scaled[i][j] != -2 * a[i][j] ||
          transposed[j][i] != a[i][j]);
    }
  }
}

static int
runMatrixArithmetic
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMatrixArithmetic) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testVectorArithmetic
  (
    Arcadia_Thread* thread
  )
{
  double v[3] = {2, -3, 4}, w[3] = {1, 2, -4};
  double vz[3], va[3], vs[3], vc[3];
  arcadia_cas_vector_zero_3_1(vz);
  arcadia_cas_vector_add_3_1(v, w, va);
  arcadia_cas_vector_subtract_3_1(v, w, vs);
  arcadia_cas_vector_scale_3_1(v, -2, vc);
  for (int i = 0; i < 3; ++i) {
    Arcadia_Tests_assertFalse(thread, vz[i] != 0 || va[i] != v[i] + w[i] || vs[i] != v[i] - w[i] || vc[i] != -2 * v[i]);
  }
}

static int
runVectorArithmetic
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testVectorArithmetic) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testHomogeneousTransformations
  (
    Arcadia_Thread* thread
  )
{
  double v[3] = {2, -3, 4};
  double transform[4][4] = {{2, 0, 0, 10}, {0, 3, 0, 20}, {0, 0, 4, 30}, {1, 2, 3, 5}};
  double position[4], direction[4];
  arcadia_cas_matrix_position_4_4(transform, v, position);
  arcadia_cas_matrix_direction_4_4(transform, v, direction);
  for (int i = 0; i < 4; ++i) {
    double expected = 0;
    for (int j = 0; j < 3; ++j) {
      expected += transform[i][j] * v[j];
    }
    Arcadia_Tests_assertFalse(thread, direction[i] != expected || position[i] != expected + transform[i][3]);
  }
}

static int
runHomogeneousTransformations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testHomogeneousTransformations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "RectangularProduct", &runRectangularProduct },
    { "ReverseRectangularProduct", &runReverseRectangularProduct },
    { "VectorProducts", &runVectorProducts },
    { "DeterminantAndAdjugate", &runDeterminantAndAdjugate },
    { "MatrixArithmetic", &runMatrixArithmetic },
    { "VectorArithmetic", &runVectorArithmetic },
    { "HomogeneousTransformations", &runHomogeneousTransformations },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
