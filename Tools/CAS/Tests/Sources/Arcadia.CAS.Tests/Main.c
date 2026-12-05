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
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
