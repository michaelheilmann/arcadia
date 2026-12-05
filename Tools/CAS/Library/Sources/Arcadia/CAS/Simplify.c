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
#include "Arcadia/CAS/Simplify.h"

static Arcadia_CAS_Expression*
simplify
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression,
    Arcadia_SizeValue depth,
    Arcadia_SizeValue* remaining
  )
{
  if (depth > 256 || !*remaining) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  --*remaining;
  Arcadia_CAS_ExpressionKind kind = Arcadia_CAS_Expression_getKind(thread, expression);
  if (kind == Arcadia_CAS_ExpressionKind_Negate) {
    Arcadia_CAS_Expression* old = Arcadia_CAS_Expression_getOperand(thread, expression);
    Arcadia_CAS_Expression* operand = simplify(thread, old, depth + 1, remaining);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)operand);
    Arcadia_CAS_ExpressionKind operandKind = Arcadia_CAS_Expression_getKind(thread, operand);
    Arcadia_CAS_Expression* result;
    if (operandKind == Arcadia_CAS_ExpressionKind_Zero) {
      result = operand;
    } else if (operandKind == Arcadia_CAS_ExpressionKind_Negate) {
      result = Arcadia_CAS_Expression_getOperand(thread, operand);
    } else if (operand == old) {
      result = expression;
    } else {
      result = Arcadia_CAS_Expression_createUnary(thread, kind, operand);
    }
    Arcadia_ValueStack_popValues(thread, 1);
    return result;
  }
  if (kind < Arcadia_CAS_ExpressionKind_Add || kind > Arcadia_CAS_ExpressionKind_Divide) {
    return expression;
  }
  Arcadia_CAS_Expression* oldLeft = Arcadia_CAS_Expression_getLeft(thread, expression);
  Arcadia_CAS_Expression* oldRight = Arcadia_CAS_Expression_getRight(thread, expression);
  Arcadia_CAS_Expression* left = simplify(thread, oldLeft, depth + 1, remaining);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
  Arcadia_CAS_Expression* right = simplify(thread, oldRight, depth + 1, remaining);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)right);
  Arcadia_CAS_ExpressionKind lk = Arcadia_CAS_Expression_getKind(thread, left);
  Arcadia_CAS_ExpressionKind rk = Arcadia_CAS_Expression_getKind(thread, right);
  Arcadia_CAS_Expression* result = NULL;
  switch (kind) {
    case Arcadia_CAS_ExpressionKind_Add:
      if (lk == Arcadia_CAS_ExpressionKind_Zero) {
        result = right;
      } else if (rk == Arcadia_CAS_ExpressionKind_Zero) {
        result = left;
      }
      break;
    case Arcadia_CAS_ExpressionKind_Subtract:
      if (rk == Arcadia_CAS_ExpressionKind_Zero) {
        result = left;
      } else if (lk == Arcadia_CAS_ExpressionKind_One && rk == Arcadia_CAS_ExpressionKind_One) {
        result = Arcadia_CAS_Expression_createConstant(thread, false);
      } else if (lk == Arcadia_CAS_ExpressionKind_Zero) {
        result = Arcadia_CAS_Expression_createUnary(thread, Arcadia_CAS_ExpressionKind_Negate, right);
      }
      break;
    case Arcadia_CAS_ExpressionKind_Multiply:
      if (lk == Arcadia_CAS_ExpressionKind_Zero) {
        result = left;
      } else if (rk == Arcadia_CAS_ExpressionKind_Zero) {
        result = right;
      } else if (lk == Arcadia_CAS_ExpressionKind_One) {
        result = right;
      } else if (rk == Arcadia_CAS_ExpressionKind_One) {
        result = left;
      }
      break;
    case Arcadia_CAS_ExpressionKind_Divide:
      if (rk == Arcadia_CAS_ExpressionKind_One) {
        result = left;
      }
      break;
    default:
      break;
  }
  if (!result) {
    if (left == oldLeft && right == oldRight) {
      result = expression;
    } else {
      result = Arcadia_CAS_Expression_createBinary(thread, kind, left, right);
    }
  }
  Arcadia_ValueStack_popValues(thread, 2);
  return result;
}

Arcadia_CAS_Expression*
Arcadia_CAS_simplifyAlgebraic
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
  )
{
  if (!expression) {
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
  Arcadia_SizeValue remaining = 262144;
  Arcadia_CAS_Expression* result = simplify(thread, expression, 0, &remaining);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}
