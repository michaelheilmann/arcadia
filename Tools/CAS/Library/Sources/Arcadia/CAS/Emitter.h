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

#if !defined(ARCADIA_CAS_EMITTER_H_INCLUDED)
#define ARCADIA_CAS_EMITTER_H_INCLUDED

#if !defined(ARCADIA_CAS_PRIVATE) || 1 != ARCADIA_CAS_PRIVATE
  #error("do not include `Arcadia/CAS/Emitter.h` directly, include `Arcadia/CAS/Include.h` instead")
#endif

#include "Arcadia/CAS/Expression.h"
#include "Arcadia/CAS/Matrix.h"

// Emit a C expression. Names must be ASCII identifier spellings.
// The caller supplies identifiers valid in its C scope and roots the expression.
// Preserve grouping without algebraic reassociation.

Arcadia_String*
Arcadia_CAS_emitExpression
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
  );

// Select Cxx indexing (a[i][j]) or Hll indexing (a[i,j]).
// The original scalar entry point selects Cxx indexing.
Arcadia_String*
Arcadia_CAS_emitExpressionWithOptions
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression,
    Arcadia_BooleanValue cxxIndices
  );

// Emit matrix(...) in row-major order, optionally enclosing each row in parentheses.
Arcadia_String*
Arcadia_CAS_emitMatrix
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* matrix,
    Arcadia_BooleanValue cxxIndices,
    Arcadia_BooleanValue rowDelimiters
  );

// Emit vector(...) from a one-column matrix.
Arcadia_String*
Arcadia_CAS_emitVector
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* vector,
    Arcadia_BooleanValue cxxIndices
  );

// Emit a standalone C function named arcadia_cas_multiply_<rows>_<inner>_<columns>.
// Dimensions must be positive and within the symbolic expansion and emission limits.
// Inputs are read-only by convention (not const-qualified for C17 array compatibility).
// The output array must not overlap either input array. Inputs may overlap each other.
// Arithmetic uses double, with no algebraic simplification.
Arcadia_String*
Arcadia_CAS_emitMatrixProductFunction
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue inner,
    Arcadia_SizeValue columns
  );

typedef enum Arcadia_CAS_FunctionKind {
  Arcadia_CAS_FunctionKind_Add,
  Arcadia_CAS_FunctionKind_Subtract,
  Arcadia_CAS_FunctionKind_Scale,
  Arcadia_CAS_FunctionKind_Transpose,
  Arcadia_CAS_FunctionKind_Zero,
  Arcadia_CAS_FunctionKind_Identity,
  Arcadia_CAS_FunctionKind_Adjugate,
  Arcadia_CAS_FunctionKind_Cofactor,
  Arcadia_CAS_FunctionKind_Determinant,
  Arcadia_CAS_FunctionKind_MatrixVector,
  Arcadia_CAS_FunctionKind_Dot,
  Arcadia_CAS_FunctionKind_VectorMultiply,
  Arcadia_CAS_FunctionKind_VectorDivide,
  Arcadia_CAS_FunctionKind_VectorZero,
  Arcadia_CAS_FunctionKind_VectorAdd,
  Arcadia_CAS_FunctionKind_VectorSubtract,
  Arcadia_CAS_FunctionKind_VectorScale,
  Arcadia_CAS_FunctionKind_MatrixPosition,
  Arcadia_CAS_FunctionKind_MatrixDirection,
} Arcadia_CAS_FunctionKind;

// Generate a standalone double C function; output arrays must not overlap inputs.
// rows and columns describe the input matrix; square operations require equal dimensions.
// Vector-only operations require columns == 1; matrix-vector uses both dimensions.
// Dimensions must be positive. Scalar results are returned directly.
// Position/direction require square order N >= 2; input vector has N-1 elements.
// The result has N elements, with no perspective division. The fixed last input
// coordinate is one for positions and zero for directions (algebraically omitted).
Arcadia_String*
Arcadia_CAS_emitFunction
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_FunctionKind kind,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  );

#endif // ARCADIA_CAS_EMITTER_H_INCLUDED
