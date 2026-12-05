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
#include "Arcadia/CAS/Expression.h"

struct Arcadia_CAS_Expression {
  Arcadia_Object _parent;
  Arcadia_CAS_ExpressionKind kind;
  Arcadia_String* name;
  Arcadia_CAS_Expression* left;
  Arcadia_CAS_Expression* right;
  Arcadia_SizeValue row;
  Arcadia_SizeValue column;
};

static void
construct
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

static void
visit
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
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

Arcadia_defineObjectType(u8"Arcadia.CAS.Expression", Arcadia_CAS_Expression,
                         u8"Arcadia.Object", Arcadia_Object,
                         &_typeOperations);

static void
visit
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->name) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->name);
  }
  if (self->left) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->left);
  }
  if (self->right) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->right);
  }
}

static void
construct
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  Arcadia_EnterConstructor(Arcadia_CAS_Expression);
  if (_numberOfArguments != 1 && _numberOfArguments != 2 && _numberOfArguments != 3 && _numberOfArguments != 4) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->name = NULL;
  self->left = NULL;
  self->right = NULL;
  self->row = 0;
  self->column = 0;
  self->kind = Arcadia_ValueStack_getInteger32Value(thread, _numberOfArguments);
  switch (self->kind) {
    case Arcadia_CAS_ExpressionKind_Zero:
    case Arcadia_CAS_ExpressionKind_One:
      if (_numberOfArguments != 1) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
        Arcadia_Thread_jump(thread);
      }
      break;
    case Arcadia_CAS_ExpressionKind_Variable:
    case Arcadia_CAS_ExpressionKind_Negate:
      if (_numberOfArguments != 2) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
        Arcadia_Thread_jump(thread);
      }
      if (self->kind == Arcadia_CAS_ExpressionKind_Variable) {
        self->name = (Arcadia_String*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_String_getType(thread));
      } else {
        self->left = (Arcadia_CAS_Expression*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_CAS_Expression_getType(thread));
      }
      break;
    case Arcadia_CAS_ExpressionKind_Index1d:
    case Arcadia_CAS_ExpressionKind_Index2d:
      if (_numberOfArguments != (self->kind == Arcadia_CAS_ExpressionKind_Index1d ? 3 : 4)) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
        Arcadia_Thread_jump(thread);
      }
      self->name = (Arcadia_String*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, _numberOfArguments - 1, _Arcadia_String_getType(thread));
      self->row = Arcadia_ValueStack_getSizeValue(thread, _numberOfArguments - 2);
      if (self->kind == Arcadia_CAS_ExpressionKind_Index2d) {
        self->column = Arcadia_ValueStack_getSizeValue(thread, 1);
      }
      break;
    case Arcadia_CAS_ExpressionKind_Add:
    case Arcadia_CAS_ExpressionKind_Subtract:
    case Arcadia_CAS_ExpressionKind_Multiply:
    case Arcadia_CAS_ExpressionKind_Divide:
      if (_numberOfArguments != 3) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
        Arcadia_Thread_jump(thread);
      }
      self->left = (Arcadia_CAS_Expression*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 2, _Arcadia_CAS_Expression_getType(thread));
      self->right = (Arcadia_CAS_Expression*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_CAS_Expression_getType(thread));
      break;
    default:
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
      Arcadia_Thread_jump(thread);
  }
  Arcadia_LeaveConstructor(Arcadia_CAS_Expression);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createConstant
  (
    Arcadia_Thread* thread,
    Arcadia_BooleanValue one
  )
{
  _Arcadia_BeginCreate(Arcadia_CAS_Expression);
  Arcadia_ValueStack_pushInteger32Value(thread, one ? Arcadia_CAS_ExpressionKind_One : Arcadia_CAS_ExpressionKind_Zero);
  Arcadia_ValueStack_pushNatural8Value(thread, 1);
  _Arcadia_EndCreate(Arcadia_CAS_Expression);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createVariable
  (
    Arcadia_Thread* thread,
    Arcadia_String* name
  )
{
  if (!name) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  _Arcadia_BeginCreate(Arcadia_CAS_Expression);
  Arcadia_ValueStack_pushInteger32Value(thread, Arcadia_CAS_ExpressionKind_Variable);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  _Arcadia_EndCreate(Arcadia_CAS_Expression);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createUnary
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_ExpressionKind kind,
    Arcadia_CAS_Expression* operand
  )
{
  if (kind != Arcadia_CAS_ExpressionKind_Negate || !operand) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  _Arcadia_BeginCreate(Arcadia_CAS_Expression);
  Arcadia_ValueStack_pushInteger32Value(thread, kind);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)operand);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  _Arcadia_EndCreate(Arcadia_CAS_Expression);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createBinary
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_ExpressionKind kind,
    Arcadia_CAS_Expression* left,
    Arcadia_CAS_Expression* right
  )
{
  if (kind < Arcadia_CAS_ExpressionKind_Add || kind > Arcadia_CAS_ExpressionKind_Divide || !left || !right) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  _Arcadia_BeginCreate(Arcadia_CAS_Expression);
  Arcadia_ValueStack_pushInteger32Value(thread, kind);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
  Arcadia_ValueStack_pushNatural8Value(thread, 3);
  _Arcadia_EndCreate(Arcadia_CAS_Expression);
}

Arcadia_CAS_ExpressionKind
Arcadia_CAS_Expression_getKind
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  return self->kind;
}

Arcadia_String*
Arcadia_CAS_Expression_getName
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->kind != Arcadia_CAS_ExpressionKind_Variable && self->kind != Arcadia_CAS_ExpressionKind_Index1d && self->kind != Arcadia_CAS_ExpressionKind_Index2d) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return self->name;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getOperand
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->kind != Arcadia_CAS_ExpressionKind_Negate) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return self->left;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getLeft
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->kind < Arcadia_CAS_ExpressionKind_Add || self->kind > Arcadia_CAS_ExpressionKind_Divide) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return self->left;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getRight
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->kind < Arcadia_CAS_ExpressionKind_Add || self->kind > Arcadia_CAS_ExpressionKind_Divide) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return self->right;
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createIndex1d
  (
    Arcadia_Thread* thread,
    Arcadia_String* name,
    Arcadia_SizeValue index
  )
{
  if (!name) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  _Arcadia_BeginCreate(Arcadia_CAS_Expression);
  Arcadia_ValueStack_pushInteger32Value(thread, Arcadia_CAS_ExpressionKind_Index1d);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_ValueStack_pushSizeValue(thread, index);
  Arcadia_ValueStack_pushNatural8Value(thread, 3);
  _Arcadia_EndCreate(Arcadia_CAS_Expression);
}

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createIndex2d
  (
    Arcadia_Thread* thread,
    Arcadia_String* name,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  )
{
  if (!name) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  _Arcadia_BeginCreate(Arcadia_CAS_Expression);
  Arcadia_ValueStack_pushInteger32Value(thread, Arcadia_CAS_ExpressionKind_Index2d);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_ValueStack_pushSizeValue(thread, row);
  Arcadia_ValueStack_pushSizeValue(thread, column);
  Arcadia_ValueStack_pushNatural8Value(thread, 4);
  _Arcadia_EndCreate(Arcadia_CAS_Expression);
}

Arcadia_SizeValue
Arcadia_CAS_Expression_getRow
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->kind != Arcadia_CAS_ExpressionKind_Index2d && self->kind != Arcadia_CAS_ExpressionKind_Index1d) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return self->row;
}

Arcadia_SizeValue
Arcadia_CAS_Expression_getColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  )
{
  if (self->kind != Arcadia_CAS_ExpressionKind_Index2d) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return self->column;
}
