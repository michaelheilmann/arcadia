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

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "ScalarTree", &runScalarTree },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
