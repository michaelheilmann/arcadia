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

#define ARCADIA_CAS_PRIVATE (1)
#include "Arcadia/CAS/Emitter.h"

static void
invalid
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
  Arcadia_Thread_jump(thread);
}

static void
append
  (
    Arcadia_Thread* thread,
    Arcadia_StringBuilder* builder,
    char const* bytes,
    Arcadia_SizeValue length
  )
{
  Arcadia_StringBuilder_insertBack(thread, builder, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, bytes, length)));
}

#define Append(text) append(thread, builder, text, sizeof(text) - 1)

static void
appendIndex
  (
    Arcadia_Thread* thread,
    Arcadia_StringBuilder* builder,
    Arcadia_SizeValue index
  )
{
  Arcadia_String* number = Arcadia_String_createFromSize(thread, index);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)number);
  Arcadia_StringBuilder_insertBack(thread, builder, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)number));
  Arcadia_ValueStack_popValues(thread, 1);
}

static void
appendName
  (
    Arcadia_Thread* thread,
    Arcadia_StringBuilder* builder,
    Arcadia_String* name
  )
{
  Arcadia_SizeValue length = Arcadia_String_getNumberOfBytes(thread, name);
  if (!length) {
    invalid(thread);
  }
  for (Arcadia_SizeValue i = 0; i < length; ++i) {
    Arcadia_Natural8Value ch = Arcadia_String_getByteAt(thread, name, i);
    if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_' || (i && ch >= '0' && ch <= '9'))) {
      invalid(thread);
    }
  }
  Arcadia_StringBuilder_insertBack(thread, builder, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)name));
}

static int
precedence
  (
    Arcadia_CAS_ExpressionKind kind
  )
{
  switch (kind) {
    case Arcadia_CAS_ExpressionKind_Add:
    case Arcadia_CAS_ExpressionKind_Subtract:
      return 1;
    case Arcadia_CAS_ExpressionKind_Multiply:
    case Arcadia_CAS_ExpressionKind_Divide:
      return 2;
    case Arcadia_CAS_ExpressionKind_Negate:
      return 3;
    default:
      return 4;
  }
}

static void
emit
  (
    Arcadia_Thread* thread,
    Arcadia_StringBuilder* builder,
    Arcadia_CAS_Expression* expression,
    int minimum,
    Arcadia_SizeValue depth,
    Arcadia_SizeValue* remaining,
    Arcadia_BooleanValue cxxIndices,
    Arcadia_BooleanValue floatingConstants
  )
{
  if (depth > 256 || !*remaining) {
    invalid(thread);
  }
  --*remaining;
  Arcadia_CAS_ExpressionKind kind = Arcadia_CAS_Expression_getKind(thread, expression);
  int priority = precedence(kind);
  if (priority < minimum) {
    Append("(");
  }
  switch (kind) {
    case Arcadia_CAS_ExpressionKind_Zero:
      if (floatingConstants) {
        Append("0.0");
      } else {
        Append("0");
      }
      break;
    case Arcadia_CAS_ExpressionKind_One:
      if (floatingConstants) {
        Append("1.0");
      } else {
        Append("1");
      }
      break;
    case Arcadia_CAS_ExpressionKind_Variable:
    case Arcadia_CAS_ExpressionKind_Index1d:
    case Arcadia_CAS_ExpressionKind_Index2d:
      appendName(thread, builder, Arcadia_CAS_Expression_getName(thread, expression));
      if (kind != Arcadia_CAS_ExpressionKind_Variable) {
        Append("[");
        appendIndex(thread, builder, Arcadia_CAS_Expression_getRow(thread, expression));
        if (kind == Arcadia_CAS_ExpressionKind_Index2d) {
          if (cxxIndices) {
            Append("][");
          } else {
            Append(",");
          }
          appendIndex(thread, builder, Arcadia_CAS_Expression_getColumn(thread, expression));
        }
        Append("]");
      }
      break;
    case Arcadia_CAS_ExpressionKind_Negate:
      Append("-");
      emit(thread, builder, Arcadia_CAS_Expression_getOperand(thread, expression), priority + 1, depth + 1, remaining, cxxIndices, floatingConstants);
      break;
    case Arcadia_CAS_ExpressionKind_Add:
    case Arcadia_CAS_ExpressionKind_Subtract:
    case Arcadia_CAS_ExpressionKind_Multiply:
    case Arcadia_CAS_ExpressionKind_Divide:
      emit(thread, builder, Arcadia_CAS_Expression_getLeft(thread, expression), priority, depth + 1, remaining, cxxIndices, floatingConstants);
      switch (kind) {
        case Arcadia_CAS_ExpressionKind_Add: Append(" + "); break;
        case Arcadia_CAS_ExpressionKind_Subtract: Append(" - "); break;
        case Arcadia_CAS_ExpressionKind_Multiply: Append(" * "); break;
        case Arcadia_CAS_ExpressionKind_Divide: Append(" / "); break;
        default: break;
      }
      emit(thread, builder, Arcadia_CAS_Expression_getRight(thread, expression), priority + 1, depth + 1, remaining, cxxIndices, floatingConstants);
      break;
    default:
      invalid(thread);
  }
  if (priority < minimum) {
    Append(")");
  }
}

#undef Append

Arcadia_String*
Arcadia_CAS_emitExpressionWithOptions
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression,
    Arcadia_BooleanValue cxxIndices
  )
{
  if (!expression) {
    invalid(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_StringBuilder* builder = Arcadia_StringBuilder_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)builder);
  Arcadia_SizeValue remaining = 262144;
  emit(thread, builder, expression, 0, 0, &remaining, cxxIndices, false);
  Arcadia_String* result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_String*
Arcadia_CAS_emitExpression
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
  )
{
  return Arcadia_CAS_emitExpressionWithOptions(thread, expression, true);
}

#define Append(text) append(thread, builder, text, sizeof(text) - 1)

Arcadia_String*
Arcadia_CAS_emitMatrix
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* matrix,
    Arcadia_BooleanValue cxxIndices,
    Arcadia_BooleanValue rowDelimiters
  )
{
  if (!matrix) {
    invalid(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_StringBuilder* builder = Arcadia_StringBuilder_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)builder);
  Arcadia_SizeValue remaining = 262144;
  Arcadia_SizeValue rows = Arcadia_CAS_Matrix_getRows(thread, matrix);
  Arcadia_SizeValue columns = Arcadia_CAS_Matrix_getColumns(thread, matrix);
  Append("matrix(");
  for (Arcadia_SizeValue i = 0; i < rows; ++i) {
    if (i) {
      Append(", ");
    }
    if (rowDelimiters) {
      Append("(");
    }
    for (Arcadia_SizeValue j = 0; j < columns; ++j) {
      if (j) {
        Append(", ");
      }
      emit(thread, builder, Arcadia_CAS_Matrix_getElement(thread, matrix, i, j), 0, 0, &remaining, cxxIndices, false);
    }
    if (rowDelimiters) {
      Append(")");
    }
  }
  Append(")");
  Arcadia_String* result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_String*
Arcadia_CAS_emitVector
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* vector,
    Arcadia_BooleanValue cxxIndices
  )
{
  if (!vector || Arcadia_CAS_Matrix_getColumns(thread, vector) != 1) {
    invalid(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_StringBuilder* builder = Arcadia_StringBuilder_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)builder);
  Arcadia_SizeValue remaining = 262144;
  Append("vector(");
  for (Arcadia_SizeValue i = 0, n = Arcadia_CAS_Matrix_getRows(thread, vector); i < n; ++i) {
    if (i) {
      Append(", ");
    }
    emit(thread, builder, Arcadia_CAS_Matrix_getElement(thread, vector, i, 0), 0, 0, &remaining, cxxIndices, false);
  }
  Append(")");
  Arcadia_String* result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}


static void
appendDimension
  (
    Arcadia_Thread* thread,
    Arcadia_StringBuilder* builder,
    Arcadia_SizeValue size
  )
{
  Append("[");
  appendIndex(thread, builder, size);
  Append("]");
}

Arcadia_String*
Arcadia_CAS_emitMatrixProductFunction
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue inner,
    Arcadia_SizeValue columns
  )
{
  if (!rows || !inner || !columns ||
      rows > 65536 / inner || inner > 65536 / columns ||
      rows > 65536 / columns || inner > 65536 / (rows * columns)) {
    invalid(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_String* a = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_String* b = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"b", 1)));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)b);
  Arcadia_CAS_Matrix* left = Arcadia_CAS_Matrix_createSymbolic(thread, rows, inner, a);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
  Arcadia_CAS_Matrix* right = Arcadia_CAS_Matrix_createSymbolic(thread, inner, columns, b);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
  Arcadia_CAS_Matrix* product = Arcadia_CAS_Matrix_multiply(thread, left, right);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
  Arcadia_StringBuilder* builder = Arcadia_StringBuilder_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)builder);
  Append("void arcadia_cas_multiply_");
  appendIndex(thread, builder, rows);
  Append("_");
  appendIndex(thread, builder, inner);
  Append("_");
  appendIndex(thread, builder, columns);
  Append("(double a");
  appendDimension(thread, builder, rows);
  appendDimension(thread, builder, inner);
  Append(", double b");
  appendDimension(thread, builder, inner);
  appendDimension(thread, builder, columns);
  Append(", double result");
  appendDimension(thread, builder, rows);
  appendDimension(thread, builder, columns);
  Append(")\n{\n");
  Arcadia_SizeValue remaining = 262144;
  for (Arcadia_SizeValue i = 0; i < rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < columns; ++j) {
      Append("  result");
      appendDimension(thread, builder, i);
      appendDimension(thread, builder, j);
      Append(" = ");
      emit(thread, builder, Arcadia_CAS_Matrix_getElement(thread, product, i, j), 0, 0, &remaining, true, true);
      Append(";\n");
    }
  }
  Append("}\n");
  Arcadia_String* result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}


Arcadia_String*
Arcadia_CAS_emitFunction
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_FunctionKind kind,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  )
{
  if (!rows || !columns || rows > 65536 / columns) {
    invalid(thread);
  }
  Arcadia_BooleanValue homogeneous = kind == Arcadia_CAS_FunctionKind_MatrixPosition || kind == Arcadia_CAS_FunctionKind_MatrixDirection;
  Arcadia_BooleanValue square = homogeneous || kind == Arcadia_CAS_FunctionKind_Identity ||
    kind == Arcadia_CAS_FunctionKind_Adjugate || kind == Arcadia_CAS_FunctionKind_Cofactor ||
    kind == Arcadia_CAS_FunctionKind_Determinant;
  Arcadia_BooleanValue vector = kind == Arcadia_CAS_FunctionKind_Dot ||
    kind == Arcadia_CAS_FunctionKind_VectorMultiply || kind == Arcadia_CAS_FunctionKind_VectorDivide ||
    kind == Arcadia_CAS_FunctionKind_VectorZero || kind == Arcadia_CAS_FunctionKind_VectorAdd ||
    kind == Arcadia_CAS_FunctionKind_VectorSubtract || kind == Arcadia_CAS_FunctionKind_VectorScale;
  Arcadia_BooleanValue scalar = kind == Arcadia_CAS_FunctionKind_Dot || kind == Arcadia_CAS_FunctionKind_Determinant;
  Arcadia_BooleanValue binary = kind == Arcadia_CAS_FunctionKind_Add || kind == Arcadia_CAS_FunctionKind_Subtract ||
    kind == Arcadia_CAS_FunctionKind_Dot || kind == Arcadia_CAS_FunctionKind_VectorMultiply ||
    kind == Arcadia_CAS_FunctionKind_VectorDivide || kind == Arcadia_CAS_FunctionKind_VectorAdd ||
    kind == Arcadia_CAS_FunctionKind_VectorSubtract || kind == Arcadia_CAS_FunctionKind_MatrixVector || homogeneous;
  Arcadia_BooleanValue noInput = kind == Arcadia_CAS_FunctionKind_Zero || kind == Arcadia_CAS_FunctionKind_Identity || kind == Arcadia_CAS_FunctionKind_VectorZero;
  if ((square && rows != columns) || (vector && columns != 1) || (homogeneous && rows < 2)) {
    invalid(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_CAS_Matrix* left = NULL;
  Arcadia_CAS_Matrix* right = NULL;
  if (!noInput) {
    Arcadia_String* a = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"a", 1)));
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
    left = vector ? Arcadia_CAS_Matrix_createSymbolicVector(thread, rows, a) : Arcadia_CAS_Matrix_createSymbolic(thread, rows, columns, a);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
  }
  if (binary) {
    Arcadia_String* b = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"b", 1)));
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)b);
    if (vector || kind == Arcadia_CAS_FunctionKind_MatrixVector || homogeneous) {
      right = Arcadia_CAS_Matrix_createSymbolicVector(thread, vector ? rows : columns, b);
    } else {
      right = Arcadia_CAS_Matrix_createSymbolic(thread, rows, columns, b);
    }
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
    if (homogeneous) {
      Arcadia_CAS_Expression* coordinate = Arcadia_CAS_Expression_createConstant(thread, kind == Arcadia_CAS_FunctionKind_MatrixPosition);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)coordinate);
      right = Arcadia_CAS_Matrix_withElement(thread, right, columns - 1, 0, coordinate);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
    }
  }
  Arcadia_CAS_Matrix* matrix = NULL;
  Arcadia_CAS_Expression* expression = NULL;
  Arcadia_StringBuilder* builder = Arcadia_StringBuilder_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)builder);
  if (scalar) {
    Append("double arcadia_cas_");
  } else {
    Append("void arcadia_cas_");
  }
  switch (kind) {
    case Arcadia_CAS_FunctionKind_VectorAdd:
    case Arcadia_CAS_FunctionKind_Add:
      if (vector) {
        Append("vector_add");
      } else {
        Append("add");
      }
      matrix = Arcadia_CAS_Matrix_add(thread, left, right);
      break;
    case Arcadia_CAS_FunctionKind_VectorSubtract:
    case Arcadia_CAS_FunctionKind_Subtract:
      if (vector) {
        Append("vector_subtract");
      } else {
        Append("subtract");
      }
      matrix = Arcadia_CAS_Matrix_subtract(thread, left, right);
      break;
    case Arcadia_CAS_FunctionKind_VectorScale:
    case Arcadia_CAS_FunctionKind_Scale:
      if (vector) {
        Append("vector_scale");
      } else {
        Append("scale");
      }
      {
        Arcadia_String* name = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, u8"s", 1)));
        Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
        Arcadia_CAS_Expression* factor = Arcadia_CAS_Expression_createVariable(thread, name);
        Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)factor);
        matrix = Arcadia_CAS_Matrix_multiplyScalar(thread, left, factor);
      }
      break;
    case Arcadia_CAS_FunctionKind_Transpose:
      Append("transpose");
      matrix = Arcadia_CAS_Matrix_transpose(thread, left);
      break;
    case Arcadia_CAS_FunctionKind_VectorZero:
    case Arcadia_CAS_FunctionKind_Zero:
      if (vector) {
        Append("vector_zero");
      } else {
        Append("zero");
      }
      matrix = Arcadia_CAS_Matrix_createZero(thread, rows, columns);
      break;
    case Arcadia_CAS_FunctionKind_Identity:
      Append("identity");
      matrix = Arcadia_CAS_Matrix_createIdentity(thread, rows);
      break;
    case Arcadia_CAS_FunctionKind_Adjugate:
      Append("adjugate");
      matrix = Arcadia_CAS_Matrix_adjugate(thread, left);
      break;
    case Arcadia_CAS_FunctionKind_Cofactor:
      Append("cofactor");
      matrix = Arcadia_CAS_Matrix_cofactorMatrix(thread, left);
      break;
    case Arcadia_CAS_FunctionKind_Determinant:
      Append("determinant");
      expression = Arcadia_CAS_Matrix_determinant(thread, left);
      break;
    case Arcadia_CAS_FunctionKind_MatrixPosition:
    case Arcadia_CAS_FunctionKind_MatrixDirection:
      if (kind == Arcadia_CAS_FunctionKind_MatrixPosition) {
        Append("matrix_position");
      } else {
        Append("matrix_direction");
      }
      matrix = Arcadia_CAS_Matrix_multiplyVector(thread, left, right);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)matrix);
      matrix = Arcadia_CAS_Matrix_simplify(thread, matrix);
      break;
    case Arcadia_CAS_FunctionKind_MatrixVector:
      Append("matrix_vector");
      matrix = Arcadia_CAS_Matrix_multiplyVector(thread, left, right);
      break;
    case Arcadia_CAS_FunctionKind_Dot:
      Append("dot");
      expression = Arcadia_CAS_Matrix_dot(thread, left, right);
      break;
    case Arcadia_CAS_FunctionKind_VectorMultiply:
      Append("vector_multiply");
      matrix = Arcadia_CAS_Matrix_multiplyElements(thread, left, right);
      break;
    case Arcadia_CAS_FunctionKind_VectorDivide:
      Append("vector_divide");
      matrix = Arcadia_CAS_Matrix_divideElements(thread, left, right);
      break;
    default:
      invalid(thread);
  }
  if (scalar) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)expression);
  } else {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)matrix);
  }
  Append("_");
  appendIndex(thread, builder, rows);
  Append("_");
  appendIndex(thread, builder, columns);
  Append("(");
  if (!noInput) {
    Append("double a");
    appendDimension(thread, builder, rows);
    if (!vector) {
      appendDimension(thread, builder, columns);
    }
  }
  if (binary) {
    Append(", double b");
    appendDimension(thread, builder, homogeneous ? columns - 1 : kind == Arcadia_CAS_FunctionKind_MatrixVector ? columns : rows);
    if (!vector && kind != Arcadia_CAS_FunctionKind_MatrixVector && !homogeneous) {
      appendDimension(thread, builder, columns);
    }
  }
  if (kind == Arcadia_CAS_FunctionKind_Scale || kind == Arcadia_CAS_FunctionKind_VectorScale) {
    Append(", double s");
  }
  Arcadia_BooleanValue vectorOutput = vector || kind == Arcadia_CAS_FunctionKind_MatrixVector || homogeneous;
  if (!scalar) {
    if (!noInput) {
      Append(", ");
    }
    Append("double result");
    appendDimension(thread, builder, Arcadia_CAS_Matrix_getRows(thread, matrix));
    if (!vectorOutput) {
      appendDimension(thread, builder, Arcadia_CAS_Matrix_getColumns(thread, matrix));
    }
  }
  Append(")\n{\n");
  Arcadia_SizeValue remaining = 262144;
  if (scalar) {
    Append("  return ");
    emit(thread, builder, expression, 0, 0, &remaining, true, true);
    Append(";\n");
  } else {
    for (Arcadia_SizeValue i = 0, m = Arcadia_CAS_Matrix_getRows(thread, matrix); i < m; ++i) {
      for (Arcadia_SizeValue j = 0, n = Arcadia_CAS_Matrix_getColumns(thread, matrix); j < n; ++j) {
        Append("  result");
        appendDimension(thread, builder, i);
        if (!vectorOutput) {
          appendDimension(thread, builder, j);
        }
        Append(" = ");
        emit(thread, builder, Arcadia_CAS_Matrix_getElement(thread, matrix, i, j), 0, 0, &remaining, true, true);
        Append(";\n");
      }
    }
  }
  Append("}\n");
  Arcadia_String* result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

#undef Append
