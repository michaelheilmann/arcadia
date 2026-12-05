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
    Arcadia_SizeValue* remaining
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
      Append("0");
      break;
    case Arcadia_CAS_ExpressionKind_One:
      Append("1");
      break;
    case Arcadia_CAS_ExpressionKind_Variable:
    case Arcadia_CAS_ExpressionKind_Index1d:
    case Arcadia_CAS_ExpressionKind_Index2d:
      appendName(thread, builder, Arcadia_CAS_Expression_getName(thread, expression));
      if (kind != Arcadia_CAS_ExpressionKind_Variable) {
        Append("[");
        appendIndex(thread, builder, Arcadia_CAS_Expression_getRow(thread, expression));
        Append("]");
        if (kind == Arcadia_CAS_ExpressionKind_Index2d) {
          Append("[");
          appendIndex(thread, builder, Arcadia_CAS_Expression_getColumn(thread, expression));
          Append("]");
        }
      }
      break;
    case Arcadia_CAS_ExpressionKind_Negate:
      Append("-");
      emit(thread, builder, Arcadia_CAS_Expression_getOperand(thread, expression), priority + 1, depth + 1, remaining);
      break;
    case Arcadia_CAS_ExpressionKind_Add:
    case Arcadia_CAS_ExpressionKind_Subtract:
    case Arcadia_CAS_ExpressionKind_Multiply:
    case Arcadia_CAS_ExpressionKind_Divide:
      emit(thread, builder, Arcadia_CAS_Expression_getLeft(thread, expression), priority, depth + 1, remaining);
      switch (kind) {
        case Arcadia_CAS_ExpressionKind_Add: Append(" + "); break;
        case Arcadia_CAS_ExpressionKind_Subtract: Append(" - "); break;
        case Arcadia_CAS_ExpressionKind_Multiply: Append(" * "); break;
        case Arcadia_CAS_ExpressionKind_Divide: Append(" / "); break;
        default: break;
      }
      emit(thread, builder, Arcadia_CAS_Expression_getRight(thread, expression), priority + 1, depth + 1, remaining);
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
Arcadia_CAS_emitExpression
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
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
  emit(thread, builder, expression, 0, 0, &remaining);
  Arcadia_String* result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}
