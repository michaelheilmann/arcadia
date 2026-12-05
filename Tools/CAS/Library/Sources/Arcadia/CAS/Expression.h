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

#if !defined(ARCADIA_CAS_EXPRESSION_H_INCLUDED)
#define ARCADIA_CAS_EXPRESSION_H_INCLUDED

#if !defined(ARCADIA_CAS_PRIVATE) || 1 != ARCADIA_CAS_PRIVATE
  #error("do not include `Arcadia/CAS/Expression.h` directly, include `Arcadia/CAS/Include.h` instead")
#endif

#include "Arcadia/Ring1/Include.h"

typedef enum Arcadia_CAS_ExpressionKind {
  Arcadia_CAS_ExpressionKind_Zero = 0,
  Arcadia_CAS_ExpressionKind_One = 1,
  Arcadia_CAS_ExpressionKind_Variable = 2,
  Arcadia_CAS_ExpressionKind_Negate = 3,
  Arcadia_CAS_ExpressionKind_Add = 4,
  Arcadia_CAS_ExpressionKind_Subtract = 5,
  Arcadia_CAS_ExpressionKind_Multiply = 6,
  Arcadia_CAS_ExpressionKind_Divide = 7,
  Arcadia_CAS_ExpressionKind_Index1d = 8,
  Arcadia_CAS_ExpressionKind_Index2d = 9,
} Arcadia_CAS_ExpressionKind;

Arcadia_declareObjectType(u8"Arcadia.CAS.Expression", Arcadia_CAS_Expression,
                          u8"Arcadia.Object");

struct Arcadia_CAS_ExpressionDispatch {
  Arcadia_ObjectDispatch _parent;
};

// Expressions are immutable. Callers root arguments and results across operations that may collect.

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createConstant
  (
    Arcadia_Thread* thread,
    Arcadia_BooleanValue one
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createVariable
  (
    Arcadia_Thread* thread,
    Arcadia_String* name
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createUnary
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_ExpressionKind kind,
    Arcadia_CAS_Expression* operand
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createBinary
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_ExpressionKind kind,
    Arcadia_CAS_Expression* left,
    Arcadia_CAS_Expression* right
  );

Arcadia_CAS_ExpressionKind
Arcadia_CAS_Expression_getKind
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_String*
Arcadia_CAS_Expression_getName
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getOperand
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getLeft
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getRight
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createIndex1d
  (
    Arcadia_Thread* thread,
    Arcadia_String* name,
    Arcadia_SizeValue index
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createIndex2d
  (
    Arcadia_Thread* thread,
    Arcadia_String* name,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_SizeValue
Arcadia_CAS_Expression_getRow
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_SizeValue
Arcadia_CAS_Expression_getColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

#endif // ARCADIA_CAS_EXPRESSION_H_INCLUDED
