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

#include "Arcadia/CAS/Include.h"
#include "Arcadia/Testing/Include.h"
#include <stdlib.h>

static void
testScalarTree
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_CAS_Expression* zero = Arcadia_CAS_Expression_createConstant(thread, false);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)zero);
  Arcadia_CAS_Expression* one = Arcadia_CAS_Expression_createConstant(thread, true);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)one);
  Arcadia_CAS_Expression* sum = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Add, zero, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
  Arcadia_CAS_Expression* negation = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, sum);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)negation);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, zero) == Arcadia_CAS_ExpressionKind_Zero);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, one) == Arcadia_CAS_ExpressionKind_One);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, sum) == Arcadia_CAS_ExpressionKind_Add);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, sum) == zero);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRight(thread, sum) == one);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getOperand(thread, negation) == sum);
  Arcadia_ValueStack_popValues(thread, 4);
}

static int
runScalarTree
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testScalarTree) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testRectangularProduct
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_String* a = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_String* b = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"b", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)b);
  Arcadia_CAS_Matrix* left = Arcadia_CAS_Matrix_createSymbolic(thread, 2, 3, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
  Arcadia_CAS_Matrix* right = Arcadia_CAS_Matrix_createSymbolic(thread, 3, 4, b);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
  Arcadia_CAS_Matrix* result = Arcadia_CAS_Matrix_multiply(thread, left, right);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)result);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, result) == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, result) == 4);
  for (Arcadia_SizeValue i = 0; i < 2; ++i) {
    for (Arcadia_SizeValue j = 0; j < 4; ++j) {
      Arcadia_CAS_Expression* sum = Arcadia_CAS_Matrix_getElement(thread, result, i, j);
      for (Arcadia_SizeValue k = 3; k > 0; --k) {
        Arcadia_CAS_Expression* term = sum;
        if (k > 1) {
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, sum) == Arcadia_CAS_ExpressionKind_Add);
          term = Arcadia_CAS_Expression_getRight(thread, sum);
          sum = Arcadia_CAS_Expression_getLeft(thread, sum);
        }
        Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, term) == Arcadia_CAS_ExpressionKind_Multiply);
        Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, term) == Arcadia_CAS_Matrix_getElement(thread, left, i, k - 1));
        Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRight(thread, term) == Arcadia_CAS_Matrix_getElement(thread, right, k - 1, j));
      }
    }
  }
  Arcadia_String* output = Arcadia_CAS_emitExpression(thread, Arcadia_CAS_Matrix_getElement(thread, result, 1, 3));
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"a[1][0] * b[0][3] + a[1][1] * b[1][3] + a[1][2] * b[2][3]", sizeof(u8"a[1][0] * b[0][3] + a[1][1] * b[1][3] + a[1][2] * b[2][3]") - 1));
  Arcadia_CAS_Expression* index = Arcadia_CAS_Matrix_getElement(thread, left, 1, 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, index) == Arcadia_CAS_ExpressionKind_Index2d);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getName(thread, index) == a);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRow(thread, index) == 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getColumn(thread, index) == 2);
  Arcadia_ValueStack_popValues(thread, 5);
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
testEmission
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Expression* a = Arcadia_CAS_Expression_createIndex2d(thread, name, 1, 2);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_CAS_Expression* one = Arcadia_CAS_Expression_createConstant(thread, true);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)one);
  Arcadia_CAS_Expression* sum = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Add, a, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
  Arcadia_CAS_Expression* product = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Multiply, sum, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
  Arcadia_String* output = Arcadia_CAS_emitExpression(thread, product);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"(a[1][2] + 1) * 1", sizeof(u8"(a[1][2] + 1) * 1") - 1));
  Arcadia_CAS_Expression* difference = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Subtract, a, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)difference);
  Arcadia_CAS_Expression* nested = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Subtract, one, difference);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)nested);
  output = Arcadia_CAS_emitExpression(thread, nested);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"1 - (a[1][2] - a[1][2])", sizeof(u8"1 - (a[1][2] - a[1][2])") - 1));
  Arcadia_CAS_Expression* negative = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)negative);
  Arcadia_CAS_Expression* twice = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, negative);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)twice);
  output = Arcadia_CAS_emitExpression(thread, twice);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"-(-a[1][2])", sizeof(u8"-(-a[1][2])") - 1));
  Arcadia_ValueStack_popValues(thread, 9);
}

static int
runEmission
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testEmission) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testSimplification
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"x", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Expression* x = Arcadia_CAS_Expression_createVariable(thread, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)x);
  Arcadia_CAS_Expression* zero = Arcadia_CAS_Expression_createConstant(thread, false);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)zero);
  Arcadia_CAS_Expression* one = Arcadia_CAS_Expression_createConstant(thread, true);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)one);
  Arcadia_CAS_Expression* sum = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Add, zero, x);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
  Arcadia_CAS_Expression* product = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Multiply, sum, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_simplifyAlgebraic(thread, product) == x);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, product) == sum);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, sum) == zero);
  Arcadia_CAS_Expression* difference = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Subtract, one, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)difference);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_simplifyAlgebraic(thread, difference)) == Arcadia_CAS_ExpressionKind_Zero);
  Arcadia_CAS_Expression* quotient = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Divide, x, zero);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)quotient);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_simplifyAlgebraic(thread, quotient) == quotient);
  Arcadia_CAS_Expression* negative = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, x);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)negative);
  Arcadia_CAS_Expression* twice = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, negative);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)twice);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_simplifyAlgebraic(thread, twice) == x);
  Arcadia_ValueStack_popValues(thread, 10);
}

static int
runSimplification
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testSimplification) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testMatrixOperations
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Matrix* a = Arcadia_CAS_Matrix_createSymbolic(thread, 2, 3, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_CAS_Matrix* zero = Arcadia_CAS_Matrix_createZero(thread, 2, 3);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)zero);
  Arcadia_CAS_Matrix* identity = Arcadia_CAS_Matrix_createIdentity(thread, 3);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)identity);
  Arcadia_CAS_Matrix* sum = Arcadia_CAS_Matrix_add(thread, a, zero);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
  Arcadia_CAS_Matrix* difference = Arcadia_CAS_Matrix_subtract(thread, a, zero);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)difference);
  Arcadia_CAS_Matrix* transposed = Arcadia_CAS_Matrix_transpose(thread, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)transposed);
  Arcadia_CAS_Matrix* product = Arcadia_CAS_Matrix_multiply(thread, a, identity);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
  Arcadia_CAS_Matrix* reduced = Arcadia_CAS_Matrix_simplify(thread, product);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)reduced);
  Arcadia_CAS_Expression* one = Arcadia_CAS_Expression_createConstant(thread, true);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)one);
  Arcadia_CAS_Matrix* scaled = Arcadia_CAS_Matrix_multiplyScalar(thread, a, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)scaled);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, transposed) == 3);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, transposed) == 2);
  for (Arcadia_SizeValue i = 0; i < 3; ++i) {
    for (Arcadia_SizeValue j = 0; j < 3; ++j) {
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_getElement(thread, identity, i, j)) == (i == j ? Arcadia_CAS_ExpressionKind_One : Arcadia_CAS_ExpressionKind_Zero));
    }
  }
  for (Arcadia_SizeValue i = 0; i < 2; ++i) {
    for (Arcadia_SizeValue j = 0; j < 3; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Matrix_getElement(thread, a, i, j);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_getElement(thread, zero, i, j)) == Arcadia_CAS_ExpressionKind_Zero);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_simplifyAlgebraic(thread, Arcadia_CAS_Matrix_getElement(thread, sum, i, j)) == element);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_simplifyAlgebraic(thread, Arcadia_CAS_Matrix_getElement(thread, difference, i, j)) == element);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_simplifyAlgebraic(thread, Arcadia_CAS_Matrix_getElement(thread, scaled, i, j)) == element);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, transposed, j, i) == element);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, reduced, i, j) == element);
    }
  }
  Arcadia_ValueStack_popValues(thread, 11);
}

static int
runMatrixOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMatrixOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testMinors
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Matrix* a = Arcadia_CAS_Matrix_createSymbolic(thread, 3, 4, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_CAS_Matrix* rows = Arcadia_CAS_Matrix_deleteRow(thread, a, 1);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)rows);
  Arcadia_CAS_Matrix* columns = Arcadia_CAS_Matrix_deleteColumn(thread, a, 1);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)columns);
  Arcadia_CAS_Matrix* sub = Arcadia_CAS_Matrix_deleteRowColumn(thread, a, 1, 1);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sub);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, rows) == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, rows) == 4);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, columns) == 3);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, columns) == 3);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, sub) == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, sub) == 3);
  for (Arcadia_SizeValue i = 0; i < 2; ++i) {
    for (Arcadia_SizeValue j = 0; j < 3; ++j) {
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, sub, i, j) == Arcadia_CAS_Matrix_getElement(thread, a, i + (i >= 1), j + (j >= 1)));
    }
  }
  Arcadia_ValueStack_popValues(thread, 5);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runMinors
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMinors) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testDeterminants
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Matrix* empty = Arcadia_CAS_Matrix_createIdentity(thread, 0);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)empty);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_determinant(thread, empty)) == Arcadia_CAS_ExpressionKind_One);
  Arcadia_CAS_Matrix* single = Arcadia_CAS_Matrix_createSymbolic(thread, 1, 1, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)single);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_determinant(thread, single) == Arcadia_CAS_Matrix_getElement(thread, single, 0, 0));
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_minor(thread, single, 0, 0)) == Arcadia_CAS_ExpressionKind_One);
  Arcadia_CAS_Matrix* a = Arcadia_CAS_Matrix_createSymbolic(thread, 2, 2, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_CAS_Expression* determinant = Arcadia_CAS_Matrix_determinant(thread, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)determinant);
  Arcadia_String* output = Arcadia_CAS_emitExpression(thread, determinant);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"a[0][0] * a[1][1] - a[0][1] * a[1][0]", sizeof(u8"a[0][0] * a[1][1] - a[0][1] * a[1][0]") - 1));
  Arcadia_CAS_Matrix* cofactors = Arcadia_CAS_Matrix_cofactorMatrix(thread, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)cofactors);
  Arcadia_CAS_Matrix* adjugate = Arcadia_CAS_Matrix_adjugate(thread, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)adjugate);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, cofactors, 0, 0) == Arcadia_CAS_Matrix_getElement(thread, a, 1, 1));
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getOperand(thread, Arcadia_CAS_Matrix_getElement(thread, cofactors, 0, 1)) == Arcadia_CAS_Matrix_getElement(thread, a, 1, 0));
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getOperand(thread, Arcadia_CAS_Matrix_getElement(thread, adjugate, 0, 1)) == Arcadia_CAS_Matrix_getElement(thread, a, 0, 1));
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, adjugate, 1, 1) == Arcadia_CAS_Matrix_getElement(thread, a, 0, 0));
  Arcadia_ValueStack_popValues(thread, 7);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runDeterminants
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDeterminants) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testVectorOperations
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* a = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_String* b = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"b", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)b);
  Arcadia_CAS_Matrix* left = Arcadia_CAS_Matrix_createSymbolicVector(thread, 3, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
  Arcadia_CAS_Matrix* right = Arcadia_CAS_Matrix_createSymbolicVector(thread, 3, b);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, left) == 3);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, left) == 1);
  Arcadia_CAS_Matrix* products = Arcadia_CAS_Matrix_multiplyElements(thread, left, right);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)products);
  Arcadia_CAS_Matrix* quotients = Arcadia_CAS_Matrix_divideElements(thread, left, right);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)quotients);
  for (Arcadia_SizeValue i = 0; i < 3; ++i) {
    Arcadia_CAS_Expression* x = Arcadia_CAS_Matrix_getElement(thread, left, i, 0);
    Arcadia_CAS_Expression* y = Arcadia_CAS_Matrix_getElement(thread, right, i, 0);
    Arcadia_CAS_Expression* product = Arcadia_CAS_Matrix_getElement(thread, products, i, 0);
    Arcadia_CAS_Expression* quotient = Arcadia_CAS_Matrix_getElement(thread, quotients, i, 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, x) == Arcadia_CAS_ExpressionKind_Index1d);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, product) == Arcadia_CAS_ExpressionKind_Multiply);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, quotient) == Arcadia_CAS_ExpressionKind_Divide);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, product) == x);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRight(thread, product) == y);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, quotient) == x);
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRight(thread, quotient) == y);
  }
  Arcadia_CAS_Expression* dot = Arcadia_CAS_Matrix_dot(thread, left, right);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)dot);
  Arcadia_String* output = Arcadia_CAS_emitExpression(thread, dot);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"a[0] * b[0] + a[1] * b[1] + a[2] * b[2]", sizeof(u8"a[0] * b[0] + a[1] * b[1] + a[2] * b[2]") - 1));
  Arcadia_CAS_Matrix* matrix = Arcadia_CAS_Matrix_createSymbolic(thread, 2, 3, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)matrix);
  Arcadia_CAS_Matrix* vector = Arcadia_CAS_Matrix_multiplyVector(thread, matrix, right);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)vector);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getRows(thread, vector) == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getColumns(thread, vector) == 1);
  output = Arcadia_CAS_emitExpression(thread, Arcadia_CAS_Matrix_getElement(thread, vector, 1, 0));
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"a[1][0] * b[0] + a[1][1] * b[1] + a[1][2] * b[2]", sizeof(u8"a[1][0] * b[0] + a[1][1] * b[1] + a[1][2] * b[2]") - 1));
  Arcadia_CAS_Matrix* empty = Arcadia_CAS_Matrix_createSymbolicVector(thread, 0, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)empty);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_dot(thread, empty, empty)) == Arcadia_CAS_ExpressionKind_Zero);
  Arcadia_ValueStack_popValues(thread, 10);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runVectorOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testVectorOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testAggregateEmission
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Matrix* matrix = Arcadia_CAS_Matrix_createSymbolic(thread, 2, 2, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)matrix);
  Arcadia_CAS_Matrix* vector = Arcadia_CAS_Matrix_createSymbolicVector(thread, 2, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)vector);
  Arcadia_CAS_Matrix* empty = Arcadia_CAS_Matrix_createSymbolicVector(thread, 0, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)empty);
  Arcadia_String* output;
  output = Arcadia_CAS_emitExpressionWithOptions(thread, Arcadia_CAS_Matrix_getElement(thread, matrix, 0, 1), false);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"a[0,1]", sizeof(u8"a[0,1]") - 1));
  output = Arcadia_CAS_emitMatrix(thread, matrix, true, true);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"matrix((a[0][0], a[0][1]), (a[1][0], a[1][1]))", sizeof(u8"matrix((a[0][0], a[0][1]), (a[1][0], a[1][1]))") - 1));
  output = Arcadia_CAS_emitMatrix(thread, matrix, false, false);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"matrix(a[0,0], a[0,1], a[1,0], a[1,1])", sizeof(u8"matrix(a[0,0], a[0,1], a[1,0], a[1,1])") - 1));
  output = Arcadia_CAS_emitMatrix(thread, matrix, true, false);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"matrix(a[0][0], a[0][1], a[1][0], a[1][1])", sizeof(u8"matrix(a[0][0], a[0][1], a[1][0], a[1][1])") - 1));
  output = Arcadia_CAS_emitMatrix(thread, matrix, false, true);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"matrix((a[0,0], a[0,1]), (a[1,0], a[1,1]))", sizeof(u8"matrix((a[0,0], a[0,1]), (a[1,0], a[1,1]))") - 1));
  output = Arcadia_CAS_emitVector(thread, vector, true);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"vector(a[0], a[1])", sizeof(u8"vector(a[0], a[1])") - 1));
  output = Arcadia_CAS_emitVector(thread, vector, false);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"vector(a[0], a[1])", sizeof(u8"vector(a[0], a[1])") - 1));
  output = Arcadia_CAS_emitVector(thread, empty, true);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"vector()", sizeof(u8"vector()") - 1));
  Arcadia_ValueStack_popValues(thread, 4);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runAggregateEmission
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testAggregateEmission) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testMatrixProductFunction
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* output = Arcadia_CAS_emitMatrixProductFunction(thread, 1, 2, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"void arcadia_cas_multiply_1_2_1(double a[1][2], double b[2][1], double result[1][1])\n{\n  result[0][0] = a[0][0] * b[0][0] + a[0][1] * b[1][0];\n}\n", sizeof(u8"void arcadia_cas_multiply_1_2_1(double a[1][2], double b[2][1], double result[1][1])\n{\n  result[0][0] = a[0][0] * b[0][0] + a[0][1] * b[1][0];\n}\n") - 1));
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runMatrixProductFunction
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMatrixProductFunction) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testFunctionEmission
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* output;
  output = Arcadia_CAS_emitFunction(thread, Arcadia_CAS_FunctionKind_Zero, 1, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"void arcadia_cas_zero_1_1(double result[1][1])\n{\n  result[0][0] = 0.0;\n}\n", sizeof(u8"void arcadia_cas_zero_1_1(double result[1][1])\n{\n  result[0][0] = 0.0;\n}\n") - 1));
  output = Arcadia_CAS_emitFunction(thread, Arcadia_CAS_FunctionKind_Identity, 1, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"void arcadia_cas_identity_1_1(double result[1][1])\n{\n  result[0][0] = 1.0;\n}\n", sizeof(u8"void arcadia_cas_identity_1_1(double result[1][1])\n{\n  result[0][0] = 1.0;\n}\n") - 1));
  output = Arcadia_CAS_emitFunction(thread, Arcadia_CAS_FunctionKind_Dot, 2, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"double arcadia_cas_dot_2_1(double a[2], double b[2])\n{\n  return a[0] * b[0] + a[1] * b[1];\n}\n", sizeof(u8"double arcadia_cas_dot_2_1(double a[2], double b[2])\n{\n  return a[0] * b[0] + a[1] * b[1];\n}\n") - 1));
  output = Arcadia_CAS_emitFunction(thread, Arcadia_CAS_FunctionKind_Transpose, 1, 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"void arcadia_cas_transpose_1_2(double a[1][2], double result[2][1])\n{\n  result[0][0] = a[0][0];\n  result[1][0] = a[0][1];\n}\n", sizeof(u8"void arcadia_cas_transpose_1_2(double a[1][2], double result[2][1])\n{\n  result[0][0] = a[0][0];\n  result[1][0] = a[0][1];\n}\n") - 1));
  output = Arcadia_CAS_emitFunction(thread, Arcadia_CAS_FunctionKind_Determinant, 1, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"double arcadia_cas_determinant_1_1(double a[1][1])\n{\n  return a[0][0];\n}\n", sizeof(u8"double arcadia_cas_determinant_1_1(double a[1][1])\n{\n  return a[0][0];\n}\n") - 1));
  output = Arcadia_CAS_emitFunction(thread, Arcadia_CAS_FunctionKind_MatrixVector, 1, 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, output, u8"void arcadia_cas_matrix_vector_1_2(double a[1][2], double b[2], double result[1])\n{\n  result[0] = a[0][0] * b[0] + a[0][1] * b[1];\n}\n", sizeof(u8"void arcadia_cas_matrix_vector_1_2(double a[1][2], double b[2], double result[1])\n{\n  result[0] = a[0][0] * b[0] + a[0][1] * b[1];\n}\n") - 1));
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runFunctionEmission
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testFunctionEmission) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testMatrixConstruction
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Matrix* matrix = Arcadia_CAS_Matrix_createSymbolicFlat(thread, 2, 3, name);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)matrix);
  Arcadia_CAS_Expression* old = Arcadia_CAS_Matrix_getElement(thread, matrix, 1, 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, old) == Arcadia_CAS_ExpressionKind_Index1d);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRow(thread, old) == 5);
  Arcadia_CAS_Expression* one = Arcadia_CAS_Expression_createConstant(thread, true);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)one);
  Arcadia_CAS_Matrix* changed = Arcadia_CAS_Matrix_withElement(thread, matrix, 1, 2, one);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)changed);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, matrix, 1, 2) == old);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, changed, 1, 2) == one);
  Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, changed, 0, 1) == Arcadia_CAS_Matrix_getElement(thread, matrix, 0, 1));
  Arcadia_ValueStack_popValues(thread, 4);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
}

static int
runMatrixConstruction
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMatrixConstruction) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testLegacyBoundaries
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_CAS_Expression* zero = Arcadia_CAS_Expression_createConstant(thread, false);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)zero);
  Arcadia_CAS_Expression* one = Arcadia_CAS_Expression_createConstant(thread, true);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)one);
  Arcadia_CAS_ExpressionKind kinds[] = {
    Arcadia_CAS_ExpressionKind_Add, Arcadia_CAS_ExpressionKind_Add,
    Arcadia_CAS_ExpressionKind_Multiply, Arcadia_CAS_ExpressionKind_Multiply,
    Arcadia_CAS_ExpressionKind_Subtract, Arcadia_CAS_ExpressionKind_Subtract,
  };
  for (Arcadia_SizeValue i = 0; i < 6; ++i) {
    Arcadia_CAS_Expression* left = (i == 1 || i == 2) ? zero : one;
    Arcadia_CAS_Expression* right = (i == 1 || i == 2 || i == 4) ? one : zero;
    Arcadia_CAS_Expression* expression = Arcadia_CAS_Expression_createBinary(thread, kinds[i], left, right);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)expression);
    Arcadia_CAS_ExpressionKind expected = (i == 2 || i == 3 || i == 4) ? Arcadia_CAS_ExpressionKind_Zero : Arcadia_CAS_ExpressionKind_One;
    Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_simplifyAlgebraic(thread, expression)) == expected);
    Arcadia_ValueStack_popValues(thread, 1);
  }
  for (Arcadia_SizeValue n = 1; n <= 4; ++n) {
    Arcadia_CAS_Matrix* a = Arcadia_CAS_Matrix_createSymbolic(thread, n, n, name);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
    for (Arcadia_SizeValue k = 0; k < n; ++k) {
      Arcadia_CAS_Matrix* r = Arcadia_CAS_Matrix_deleteRow(thread, a, k);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)r);
      Arcadia_CAS_Matrix* c = Arcadia_CAS_Matrix_deleteColumn(thread, a, k);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)c);
      Arcadia_Tests_assertEqualSize(thread, n - 1, Arcadia_CAS_Matrix_getRows(thread, r));
      Arcadia_Tests_assertEqualSize(thread, n, Arcadia_CAS_Matrix_getColumns(thread, r));
      Arcadia_Tests_assertEqualSize(thread, n, Arcadia_CAS_Matrix_getRows(thread, c));
      Arcadia_Tests_assertEqualSize(thread, n - 1, Arcadia_CAS_Matrix_getColumns(thread, c));
      for (Arcadia_SizeValue i = 0; i < n - 1; ++i) {
        for (Arcadia_SizeValue j = 0; j < n; ++j) {
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, r, i, j) == Arcadia_CAS_Matrix_getElement(thread, a, i + (i >= k), j));
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, c, j, i) == Arcadia_CAS_Matrix_getElement(thread, a, j, i + (i >= k)));
        }
      }
      Arcadia_ValueStack_popValues(thread, 2);
    }
    if (n <= 2) {
      Arcadia_CAS_Matrix* sum = Arcadia_CAS_Matrix_add(thread, a, a);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
      Arcadia_CAS_Matrix* difference = Arcadia_CAS_Matrix_subtract(thread, a, a);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)difference);
      Arcadia_CAS_Matrix* product = Arcadia_CAS_Matrix_multiply(thread, a, a);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
      for (Arcadia_SizeValue i = 0; i < n; ++i) {
        for (Arcadia_SizeValue j = 0; j < n; ++j) {
          Arcadia_CAS_Expression* x = Arcadia_CAS_Matrix_getElement(thread, a, i, j);
          Arcadia_CAS_Expression* add = Arcadia_CAS_Matrix_getElement(thread, sum, i, j);
          Arcadia_CAS_Expression* sub = Arcadia_CAS_Matrix_getElement(thread, difference, i, j);
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, add) == Arcadia_CAS_ExpressionKind_Add);
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, sub) == Arcadia_CAS_ExpressionKind_Subtract);
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, add) == x && Arcadia_CAS_Expression_getRight(thread, add) == x);
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, sub) == x && Arcadia_CAS_Expression_getRight(thread, sub) == x);
          Arcadia_CAS_Expression* term = Arcadia_CAS_Matrix_getElement(thread, product, i, j);
          if (n == 2) {
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, term) == Arcadia_CAS_ExpressionKind_Add);
            Arcadia_CAS_Expression* second = Arcadia_CAS_Expression_getRight(thread, term);
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, second) == Arcadia_CAS_ExpressionKind_Multiply);
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, second) == Arcadia_CAS_Matrix_getElement(thread, a, i, 1));
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRight(thread, second) == Arcadia_CAS_Matrix_getElement(thread, a, 1, j));
            term = Arcadia_CAS_Expression_getLeft(thread, term);
          }
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, term) == Arcadia_CAS_ExpressionKind_Multiply);
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getLeft(thread, term) == Arcadia_CAS_Matrix_getElement(thread, a, i, 0));
          Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getRight(thread, term) == Arcadia_CAS_Matrix_getElement(thread, a, 0, j));
          Arcadia_CAS_Expression* minor = Arcadia_CAS_Matrix_minor(thread, a, i, j);
          Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)minor);
          Arcadia_Tests_assertTrue(thread, n == 1 ? Arcadia_CAS_Expression_getKind(thread, minor) == Arcadia_CAS_ExpressionKind_One : minor == Arcadia_CAS_Matrix_getElement(thread, a, 1 - i, 1 - j));
          Arcadia_CAS_Expression* cofactor = Arcadia_CAS_Matrix_cofactor(thread, a, i, j);
          if (n == 1) {
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, cofactor) == Arcadia_CAS_ExpressionKind_One);
          } else if ((i + j) % 2) {
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, cofactor) == Arcadia_CAS_ExpressionKind_Negate);
            Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getOperand(thread, cofactor) == minor);
          } else {
            Arcadia_Tests_assertTrue(thread, cofactor == minor);
          }
          Arcadia_ValueStack_popValues(thread, 1);
        }
      }
      Arcadia_ValueStack_popValues(thread, 3);
    }
    if (n == 1) {
      Arcadia_CAS_Matrix* cofactor = Arcadia_CAS_Matrix_cofactorMatrix(thread, a);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)cofactor);
      Arcadia_CAS_Matrix* adjugate = Arcadia_CAS_Matrix_adjugate(thread, a);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)adjugate);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_getElement(thread, cofactor, 0, 0)) == Arcadia_CAS_ExpressionKind_One);
      Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Expression_getKind(thread, Arcadia_CAS_Matrix_getElement(thread, adjugate, 0, 0)) == Arcadia_CAS_ExpressionKind_One);
      Arcadia_ValueStack_popValues(thread, 2);
    }
    Arcadia_ValueStack_popValues(thread, 1);
  }
  for (Arcadia_SizeValue n = 1; n <= 3; ++n) {
    Arcadia_CAS_Matrix* a = Arcadia_CAS_Matrix_createSymbolic(thread, n, 4 - n, name);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
    Arcadia_CAS_Matrix* b = Arcadia_CAS_Matrix_transpose(thread, a);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)b);
    Arcadia_Tests_assertEqualSize(thread, 4 - n, Arcadia_CAS_Matrix_getRows(thread, b));
    Arcadia_Tests_assertEqualSize(thread, n, Arcadia_CAS_Matrix_getColumns(thread, b));
    for (Arcadia_SizeValue i = 0; i < n; ++i) {
      for (Arcadia_SizeValue j = 0; j < 4 - n; ++j) {
        Arcadia_Tests_assertTrue(thread, Arcadia_CAS_Matrix_getElement(thread, b, j, i) == Arcadia_CAS_Matrix_getElement(thread, a, i, j));
      }
    }
    if (n == 1 || n == 3) {
      Arcadia_CAS_Matrix* empty = n == 1 ? Arcadia_CAS_Matrix_deleteRow(thread, a, 0) : Arcadia_CAS_Matrix_deleteColumn(thread, a, 0);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)empty);
      Arcadia_Tests_assertEqualSize(thread, n == 1 ? 0 : 3, Arcadia_CAS_Matrix_getRows(thread, empty));
      Arcadia_Tests_assertEqualSize(thread, n == 1 ? 3 : 0, Arcadia_CAS_Matrix_getColumns(thread, empty));
      Arcadia_ValueStack_popValues(thread, 1);
    }
    Arcadia_ValueStack_popValues(thread, 2);
  }
  Arcadia_ValueStack_popValues(thread, 3);
  Arcadia_Tests_assertEqualSize(thread, depth, Arcadia_ValueStack_getSize(thread));
}

static int
runLegacyBoundaries
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testLegacyBoundaries) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "ScalarTree", &runScalarTree },
    { "RectangularProduct", &runRectangularProduct },
    { "Emission", &runEmission },
    { "Simplification", &runSimplification },
    { "MatrixOperations", &runMatrixOperations },
    { "Minors", &runMinors },
    { "Determinants", &runDeterminants },
    { "VectorOperations", &runVectorOperations },
    { "AggregateEmission", &runAggregateEmission },
    { "MatrixProductFunction", &runMatrixProductFunction },
    { "FunctionEmission", &runFunctionEmission },
    { "MatrixConstruction", &runMatrixConstruction },
    { "LegacyBoundaries", &runLegacyBoundaries },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
