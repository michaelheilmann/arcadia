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

#if !defined(ARCADIA_CAS_MATRIX_H_INCLUDED)
#define ARCADIA_CAS_MATRIX_H_INCLUDED

#if !defined(ARCADIA_CAS_PRIVATE) || 1 != ARCADIA_CAS_PRIVATE
  #error("do not include `Arcadia/CAS/Matrix.h` directly, include `Arcadia/CAS/Include.h` instead")
#endif

#include "Arcadia/CAS/Expression.h"

Arcadia_declareObjectType(u8"Arcadia.CAS.Matrix", Arcadia_CAS_Matrix,
                          u8"Arcadia.Object");

struct Arcadia_CAS_MatrixDispatch {
  Arcadia_ObjectDispatch _parent;
};

// Matrices have immutable shapes and elements. A vector is represented by a one-column matrix.
// Callers root arguments and results across operations that may collect.
// The initial expansion limit is 65536 element/term slots per operation.

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolic
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_String* name
  );

Arcadia_SizeValue
Arcadia_CAS_Matrix_getRows
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_SizeValue
Arcadia_CAS_Matrix_getColumns
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_getElement
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiply
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createZero
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createIdentity
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue size
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_add
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_subtract
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyScalar
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_CAS_Expression* scalar
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_transpose
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_simplify
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteRow
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteRowColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

// Determinants, minors, cofactors and adjugates require square matrices of order <= 7.
// The empty determinant is one. Expansion preserves operand order without simplification.
Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_determinant
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_minor
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_cofactor
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_cofactorMatrix
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_adjugate
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

#endif // ARCADIA_CAS_MATRIX_H_INCLUDED
