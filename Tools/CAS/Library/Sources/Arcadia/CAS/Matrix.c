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
#include "Arcadia/CAS/Matrix.h"
#include "Arcadia/CAS/Simplify.h"
#include "Arcadia/Collections/Include.h"

struct Arcadia_CAS_Matrix {
  Arcadia_Object _parent;
  Arcadia_SizeValue rows;
  Arcadia_SizeValue columns;
  Arcadia_List* elements;
};

static void
construct
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

static void
visit
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

static const Arcadia_ObjectType_Operations _objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&construct,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visit,
};

static const Arcadia_TypeDescriptor_Operations _typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.CAS.Matrix", Arcadia_CAS_Matrix,
                         u8"Arcadia.Object", Arcadia_Object,
                         &_typeOperations);

static void
checkShape
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  )
{
  if (rows > 65536 || columns > 65536 || (columns && rows > 65536 / columns)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
}

static void
visit
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  if (self->elements) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->elements);
  }
}

static void
construct
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  Arcadia_EnterConstructor(Arcadia_CAS_Matrix);
  if (_numberOfArguments != 3) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->rows = Arcadia_ValueStack_getSizeValue(thread, 3);
  self->columns = Arcadia_ValueStack_getSizeValue(thread, 2);
  checkShape(thread, self->rows, self->columns);
  self->elements = (Arcadia_List*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_ImmutableList_getType(thread));
  if (Arcadia_Collection_getSize(thread, (Arcadia_Collection*)self->elements) != self->rows * self->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_LeaveConstructor(Arcadia_CAS_Matrix);
}

static Arcadia_CAS_Matrix*
create
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_List* elements
  )
{
  Arcadia_ImmutableList* snapshot = Arcadia_ImmutableList_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)elements));
  _Arcadia_BeginCreate(Arcadia_CAS_Matrix);
  Arcadia_ValueStack_pushSizeValue(thread, rows);
  Arcadia_ValueStack_pushSizeValue(thread, columns);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)snapshot);
  Arcadia_ValueStack_pushNatural8Value(thread, 3);
  _Arcadia_EndCreate(Arcadia_CAS_Matrix);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolic
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_String* name
  )
{
  checkShape(thread, rows, columns);
  if (!name) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < columns; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Expression_createIndex2d(thread, name, i, j);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, rows, columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolicFlat
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_String* name
  )
{
  checkShape(thread, rows, columns);
  if (!name) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < columns; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Expression_createIndex1d(thread, name, i * columns + j);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, rows, columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_withElement
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column,
    Arcadia_CAS_Expression* element
  )
{
  if (!self || !element || row >= self->rows || column >= self->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < self->rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < self->columns; ++j) {
      Arcadia_CAS_Expression* value = i == row && j == column ? element : Arcadia_CAS_Matrix_getElement(thread, self, i, j);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)value);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, self->rows, self->columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_SizeValue
Arcadia_CAS_Matrix_getRows
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  return self->rows;
}

Arcadia_SizeValue
Arcadia_CAS_Matrix_getColumns
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  return self->columns;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_getElement
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  )
{
  if (row >= self->rows || column >= self->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return (Arcadia_CAS_Expression*)Arcadia_List_getObjectReferenceValueAt(thread, self->elements, row * self->columns + column);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiply
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  if (!left || !right || left->columns != right->rows) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  checkShape(thread, left->rows, right->columns);
  Arcadia_SizeValue count = left->rows * right->columns;
  if (count && left->columns > 65536 / count) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < left->rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < right->columns; ++j) {
      Arcadia_CAS_Expression* sum = NULL;
      for (Arcadia_SizeValue k = 0; k < left->columns; ++k) {
        Arcadia_CAS_Expression* a = Arcadia_CAS_Matrix_getElement(thread, left, i, k);
        Arcadia_CAS_Expression* b = Arcadia_CAS_Matrix_getElement(thread, right, k, j);
        Arcadia_CAS_Expression* product = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Multiply, a, b);
        Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
        if (sum) {
          Arcadia_CAS_Expression* next = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Add, sum, product);
          Arcadia_ValueStack_popValues(thread, 2);
          sum = next;
          Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
        } else {
          sum = product;
        }
      }
      if (!sum) {
        sum = Arcadia_CAS_Expression_createConstant(thread, false);
        Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)sum);
      }
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)sum);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, left->rows, right->columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

static Arcadia_CAS_Matrix*
createFilled
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_BooleanValue identity
  )
{
  checkShape(thread, rows, columns);
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < columns; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Expression_createConstant(thread, identity && i == j);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, rows, columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

static Arcadia_CAS_Matrix*
combine
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right,
    Arcadia_CAS_ExpressionKind kind
  )
{
  if (!left || !right || left->rows != right->rows || left->columns != right->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < left->rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < left->columns; ++j) {
      Arcadia_CAS_Expression* a = Arcadia_CAS_Matrix_getElement(thread, left, i, j);
      Arcadia_CAS_Expression* b = Arcadia_CAS_Matrix_getElement(thread, right, i, j);
      Arcadia_CAS_Expression* element = Arcadia_CAS_Expression_createBinary(thread, kind, a, b);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, left->rows, left->columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createZero
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  )
{
  return createFilled(thread, rows, columns, false);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createIdentity
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue size
  )
{
  return createFilled(thread, size, size, true);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_add
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  return combine(thread, left, right, Arcadia_CAS_ExpressionKind_Add);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_subtract
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  return combine(thread, left, right, Arcadia_CAS_ExpressionKind_Subtract);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyScalar
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_CAS_Expression* scalar
  )
{
  if (!self || !scalar) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < self->rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < self->columns; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Multiply, scalar, Arcadia_CAS_Matrix_getElement(thread, self, i, j));
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, self->rows, self->columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_transpose
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  if (!self) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < self->columns; ++i) {
    for (Arcadia_SizeValue j = 0; j < self->rows; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Matrix_getElement(thread, self, j, i);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, self->columns, self->rows, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_simplify
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  if (!self) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < self->rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < self->columns; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_simplifyAlgebraic(thread, Arcadia_CAS_Matrix_getElement(thread, self, i, j));
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, self->rows, self->columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

static Arcadia_CAS_Matrix*
deleteAxes
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < self->rows; ++i) {
    if (i == row) {
      continue;
    }
    for (Arcadia_SizeValue j = 0; j < self->columns; ++j) {
      if (j == column) {
        continue;
      }
      Arcadia_CAS_Expression* element = Arcadia_CAS_Matrix_getElement(thread, self, i, j);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, self->rows - (row < self->rows), self->columns - (column < self->columns), elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteRow
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row
  )
{
  if (!self || row >= self->rows) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return deleteAxes(thread, self, row, self->columns);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue column
  )
{
  if (!self || column >= self->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return deleteAxes(thread, self, self->rows, column);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteRowColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  )
{
  if (!self || row >= self->rows || column >= self->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return deleteAxes(thread, self, row, column);
}

static void
checkDeterminantShape
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  // Cofactor expansion grows factorially. Bound the order before allocating.
  if (!self || self->rows != self->columns || self->rows > 7) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
}

static Arcadia_CAS_Expression*
determinant
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  if (!self->rows) {
    return Arcadia_CAS_Expression_createConstant(thread, true);
  }
  if (self->rows == 1) {
    return Arcadia_CAS_Matrix_getElement(thread, self, 0, 0);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_CAS_Expression* result = NULL;
  for (Arcadia_SizeValue j = 0; j < self->columns; ++j) {
    Arcadia_CAS_Matrix* submatrix = deleteAxes(thread, self, 0, j);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)submatrix);
    Arcadia_CAS_Expression* subdeterminant = determinant(thread, submatrix);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)subdeterminant);
    Arcadia_CAS_Expression* term = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Multiply, Arcadia_CAS_Matrix_getElement(thread, self, 0, j), subdeterminant);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)term);
    if (result) {
      result = Arcadia_CAS_Expression_createBinary(thread, j % 2 ? Arcadia_CAS_ExpressionKind_Subtract : Arcadia_CAS_ExpressionKind_Add, result, term);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)result);
    } else {
      result = term;
    }
  }
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_determinant
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  checkDeterminantShape(thread, self);
  return determinant(thread, self);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_minor
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  )
{
  checkDeterminantShape(thread, self);
  if (row >= self->rows || column >= self->columns) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_CAS_Matrix* submatrix = deleteAxes(thread, self, row, column);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)submatrix);
  Arcadia_CAS_Expression* result = determinant(thread, submatrix);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_cofactor
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_CAS_Expression* result = Arcadia_CAS_Matrix_minor(thread, self, row, column);
  if ((row + column) % 2) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)result);
    result = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, result);
  }
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

static Arcadia_CAS_Matrix*
createCofactors
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_BooleanValue transpose
  )
{
  checkDeterminantShape(thread, self);
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < self->rows; ++i) {
    for (Arcadia_SizeValue j = 0; j < self->columns; ++j) {
      Arcadia_CAS_Expression* element = Arcadia_CAS_Matrix_cofactor(thread, self, transpose ? j : i, transpose ? i : j);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
      Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
      Arcadia_ValueStack_popValues(thread, 1);
    }
  }
  Arcadia_CAS_Matrix* result = create(thread, self->rows, self->columns, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_cofactorMatrix
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  return createCofactors(thread, self, false);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_adjugate
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  )
{
  return createCofactors(thread, self, true);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolicVector
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue size,
    Arcadia_String* name
  )
{
  checkShape(thread, size, 1);
  if (!name) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* elements = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)elements);
  for (Arcadia_SizeValue i = 0; i < size; ++i) {
    Arcadia_CAS_Expression* element = Arcadia_CAS_Expression_createIndex1d(thread, name, i);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)element);
    Arcadia_List_insertBackObjectReferenceValue(thread, elements, (Arcadia_Object*)element);
    Arcadia_ValueStack_popValues(thread, 1);
  }
  Arcadia_CAS_Matrix* result = create(thread, size, 1, elements);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyElements
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  return combine(thread, left, right, Arcadia_CAS_ExpressionKind_Multiply);
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_divideElements
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  return combine(thread, left, right, Arcadia_CAS_ExpressionKind_Divide);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_dot
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  if (!left || !right || left->columns != 1 || right->columns != 1 || left->rows != right->rows) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (!Arcadia_JumpTarget_save(&target)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_CAS_Expression* result = NULL;
  for (Arcadia_SizeValue i = 0; i < left->rows; ++i) {
    Arcadia_CAS_Expression* product = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Multiply, Arcadia_CAS_Matrix_getElement(thread, left, i, 0), Arcadia_CAS_Matrix_getElement(thread, right, i, 0));
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)product);
    if (result) {
      Arcadia_CAS_Expression* sum = Arcadia_CAS_Expression_createBinary(thread, Arcadia_CAS_ExpressionKind_Add, result, product);
      Arcadia_ValueStack_popValues(thread, 2);
      result = sum;
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)result);
    } else {
      result = product;
    }
  }
  if (!result) {
    result = Arcadia_CAS_Expression_createConstant(thread, false);
  }
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyVector
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  )
{
  if (!right || right->columns != 1) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return Arcadia_CAS_Matrix_multiply(thread, left, right);
}
