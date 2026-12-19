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

#define ARCADIA_ADL_PRIVATE (1)
#include "Arcadia/Ring1/Include.h"
#include <stddef.h>
#include "Arcadia/ADL/Definitions/UI/ButtonDefinition.h"
#include "Arcadia/ADL/Definition.h"
#include "Arcadia/ADL/Definitions.h"
#include "Arcadia/ADL/Reference.h"
#include "Arcadia/ADL/UI/createOptionalColorReference.h"
#include "Arcadia/ADL/UI/requireLabelString.h"

static Arcadia_Value
pdlGet
  (
    Arcadia_Thread* t,
    Arcadia_SizeValue b,
    Arcadia_SizeValue i
  )
{
  return Arcadia_ValueStack_getValue(t, Arcadia_ValueStack_getSize(t)-b-i-1);
}

static void
pdlPut
  (
    Arcadia_Thread* t,
    Arcadia_SizeValue b,
    Arcadia_SizeValue i,
    Arcadia_Value v
  )
{
  Arcadia_ValueStack_setValue(t, Arcadia_ValueStack_getSize(t)-b-i-1, &v);
}

static void
pdlRequire
  (
    Arcadia_Thread* t,
    Arcadia_BooleanValue b
  )
{
  if (!b) { Arcadia_Thread_setStatus(t, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(t); }
}

static Arcadia_Value
pdlBoxObjectReference
  (
    Arcadia_ObjectReferenceValue object
  )
{
  return object ? Arcadia_Value_makeObjectReferenceValue(object) : Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Object*
pdlAsObjectReference
  (
    Arcadia_Thread* thread,
    Arcadia_Value v,
    Arcadia_TypeDescriptor* type
  )
{
  if (Arcadia_Value_isVoidValue(&v)) return NULL;
  pdlRequire(thread, Arcadia_Value_isObjectReferenceValue(&v) && Arcadia_Value_getObjectReferenceValue(&v));
  return (Arcadia_Object*)Arcadia_Value_getObjectReferenceValueChecked(thread, v, type);
}

static Arcadia_Integer32Value
pdlAsInteger32
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isInteger32Value(&v));
  return Arcadia_Value_getInteger32Value(&v);
}

static Arcadia_Natural8Value
pdlAsNatural8
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isNatural8Value(&v));
  return Arcadia_Value_getNatural8Value(&v);
}

static Arcadia_Natural32Value
pdlAsNatural32
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isNatural32Value(&v));
  return Arcadia_Value_getNatural32Value(&v);
}

static void
Arcadia_ADL_UI_ButtonDefinition_construct
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ButtonDefinition* self,
    Arcadia_ADL_Definitions* p0,
    Arcadia_String* p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3,
    Arcadia_Natural32Value p4,
    Arcadia_Natural32Value p5,
    Arcadia_String* p6,
    Arcadia_String* p7,
    Arcadia_String* p8,
    Arcadia_String* p9,
    Arcadia_String* p10,
    Arcadia_String* p11,
    Arcadia_String* p12,
    Arcadia_String* p13,
    Arcadia_Natural32Value p14,
    Arcadia_Natural32Value p15,
    Arcadia_Natural8Value p16,
    Arcadia_Natural8Value p17,
    Arcadia_Natural8Value p18
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 33; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 23, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  pdlPut(thread, base, 10, pdlBoxObjectReference(p6));
  pdlPut(thread, base, 11, pdlBoxObjectReference(p7));
  pdlPut(thread, base, 12, pdlBoxObjectReference(p8));
  pdlPut(thread, base, 13, pdlBoxObjectReference(p9));
  pdlPut(thread, base, 14, pdlBoxObjectReference(p10));
  pdlPut(thread, base, 15, pdlBoxObjectReference(p11));
  pdlPut(thread, base, 16, pdlBoxObjectReference(p12));
  pdlPut(thread, base, 17, pdlBoxObjectReference(p13));
  pdlPut(thread, base, 6, Arcadia_Value_makeInteger32Value(p2));
  pdlPut(thread, base, 7, Arcadia_Value_makeInteger32Value(p3));
  pdlPut(thread, base, 8, Arcadia_Value_makeNatural32Value(p4));
  pdlPut(thread, base, 9, Arcadia_Value_makeNatural32Value(p5));
  pdlPut(thread, base, 18, Arcadia_Value_makeNatural32Value(p14));
  pdlPut(thread, base, 19, Arcadia_Value_makeNatural32Value(p15));
  pdlPut(thread, base, 20, Arcadia_Value_makeNatural8Value(p16));
  pdlPut(thread, base, 21, Arcadia_Value_makeNatural8Value(p17));
  pdlPut(thread, base, 22, Arcadia_Value_makeNatural8Value(p18));
  (void)((Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_ADL_Definitions_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_String_getType(thread)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 6)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 7)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 8)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 9)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 10), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 11), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 12), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 13), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 14), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 15), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 16), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 17), _Arcadia_String_getType(thread)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 18)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 19)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 20)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 21)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 22)));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 5); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
    Arcadia_Value receiver = pdlGet(thread, base, 1);
    pdlRequire(thread, Arcadia_Value_isObjectReferenceValue(&receiver) && Arcadia_Value_getObjectReferenceValue(&receiver) == (Arcadia_Object*)self);
    Arcadia_ValueStack_pushValue(thread, &args[0]);
    Arcadia_ValueStack_pushValue(thread, &args[1]);
    Arcadia_ValueStack_pushNatural8Value(thread, 2);
    Arcadia_TypeDescriptor_getOperations(_Arcadia_ADL_Definition_getType(thread))->objectTypeOperations->construct(thread, (Arcadia_Object*)self);
    Arcadia_Object_setType(thread, (Arcadia_Object*)self, _Arcadia_ADL_UI_ButtonDefinition_getType(thread));
  pdlPut(thread, base, 0, receiver);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 24, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 6));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->left = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 7));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->bottom = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 8));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->width = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 9));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->height = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 10); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_requireLabelString(thread, (Arcadia_String*)pdlAsObjectReference(thread, args[0], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 25, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 25));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->text = (Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_String_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 11); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_requireLabelString(thread, (Arcadia_String*)pdlAsObjectReference(thread, args[0], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 26, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 26));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->horizontalAlignment = (Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_String_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 12); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_requireLabelString(thread, (Arcadia_String*)pdlAsObjectReference(thread, args[0], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 27, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 27));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->verticalAlignment = (Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_String_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 13); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_createOptionalColorReference(thread, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 28, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 28));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->backgroundColor = (Arcadia_ADL_Reference*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_ADL_Reference_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 14); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_createOptionalColorReference(thread, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 29, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 29));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->hoveredBackgroundColor = (Arcadia_ADL_Reference*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_ADL_Reference_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 15); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_createOptionalColorReference(thread, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 30, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 30));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->pressedBackgroundColor = (Arcadia_ADL_Reference*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_ADL_Reference_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 16); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_createOptionalColorReference(thread, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 31, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 31));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->disabledBackgroundColor = (Arcadia_ADL_Reference*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_ADL_Reference_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 17); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_ADL_UI_createOptionalColorReference(thread, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 32, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 32));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->focusedBackgroundColor = (Arcadia_ADL_Reference*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_ADL_Reference_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 18));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->pixelSize = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 19));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->borderWidth = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 20));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->borderRed = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 21));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->borderGreen = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 23));
  pdlPut(thread, base, 2, pdlGet(thread, base, 22));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ButtonDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ButtonDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->borderBlue = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

static void
Arcadia_ADL_UI_ButtonDefinition_link_impl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ButtonDefinition* self
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 5; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 4, pdlBoxObjectReference(self));
  extern void Arcadia_ADL_UI_ButtonDefinition_linkImpl(Arcadia_Thread* thread, Arcadia_ADL_UI_ButtonDefinition* self);
  Arcadia_ADL_UI_ButtonDefinition_linkImpl(thread, (Arcadia_ADL_UI_ButtonDefinition*)self);
  goto pdlReturn;
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_ADL_UI_ButtonDefinition_link
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ButtonDefinition* self
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_ADL_UI_ButtonDefinition_getType(thread)));
  Arcadia_ADL_DefinitionDispatch* dispatch = (Arcadia_ADL_DefinitionDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->link) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->link(thread, (Arcadia_ADL_Definition*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_ADL_UI_ButtonDefinition_link_dispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_Definition* self
  )
{
  Arcadia_ADL_UI_ButtonDefinition_link_impl(thread, (Arcadia_ADL_UI_ButtonDefinition*)self);
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ButtonDefinition* self
  )
{
  Arcadia_EnterConstructor(Arcadia_ADL_UI_ButtonDefinition);
  if (_numberOfArguments != 19) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  self->left = (Arcadia_Integer32Value){0};
  self->bottom = (Arcadia_Integer32Value){0};
  self->width = (Arcadia_Natural32Value){0};
  self->height = (Arcadia_Natural32Value){0};
  self->text = (Arcadia_String*){0};
  self->horizontalAlignment = (Arcadia_String*){0};
  self->verticalAlignment = (Arcadia_String*){0};
  self->backgroundColor = (Arcadia_ADL_Reference*){0};
  self->hoveredBackgroundColor = (Arcadia_ADL_Reference*){0};
  self->pressedBackgroundColor = (Arcadia_ADL_Reference*){0};
  self->disabledBackgroundColor = (Arcadia_ADL_Reference*){0};
  self->focusedBackgroundColor = (Arcadia_ADL_Reference*){0};
  self->pixelSize = (Arcadia_Natural32Value){0};
  self->borderWidth = (Arcadia_Natural32Value){0};
  self->borderRed = (Arcadia_Natural8Value){0};
  self->borderGreen = (Arcadia_Natural8Value){0};
  self->borderBlue = (Arcadia_Natural8Value){0};
  { Arcadia_Value args[20];
    args[0] = Arcadia_ValueStack_getValue(thread, 19);
    args[1] = Arcadia_ValueStack_getValue(thread, 18);
    args[2] = Arcadia_ValueStack_getValue(thread, 17);
    args[3] = Arcadia_ValueStack_getValue(thread, 16);
    args[4] = Arcadia_ValueStack_getValue(thread, 15);
    args[5] = Arcadia_ValueStack_getValue(thread, 14);
    args[6] = Arcadia_ValueStack_getValue(thread, 13);
    args[7] = Arcadia_ValueStack_getValue(thread, 12);
    args[8] = Arcadia_ValueStack_getValue(thread, 11);
    args[9] = Arcadia_ValueStack_getValue(thread, 10);
    args[10] = Arcadia_ValueStack_getValue(thread, 9);
    args[11] = Arcadia_ValueStack_getValue(thread, 8);
    args[12] = Arcadia_ValueStack_getValue(thread, 7);
    args[13] = Arcadia_ValueStack_getValue(thread, 6);
    args[14] = Arcadia_ValueStack_getValue(thread, 5);
    args[15] = Arcadia_ValueStack_getValue(thread, 4);
    args[16] = Arcadia_ValueStack_getValue(thread, 3);
    args[17] = Arcadia_ValueStack_getValue(thread, 2);
    args[18] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_ADL_UI_ButtonDefinition_construct(thread, self, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[2]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[3]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[4]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[5]), (Arcadia_String*)pdlAsObjectReference(thread, args[6], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[7], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[8], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[9], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[10], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[11], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[12], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[13], _Arcadia_String_getType(thread)), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[14]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[15]), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[16]), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[17]), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[18]));
  }
  Arcadia_LeaveConstructor(Arcadia_ADL_UI_ButtonDefinition);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ButtonDefinition* self
  )
{
  if (self->text) Arcadia_Object_visit(thread, (Arcadia_Object*)self->text);
  if (self->horizontalAlignment) Arcadia_Object_visit(thread, (Arcadia_Object*)self->horizontalAlignment);
  if (self->verticalAlignment) Arcadia_Object_visit(thread, (Arcadia_Object*)self->verticalAlignment);
  if (self->backgroundColor) Arcadia_Object_visit(thread, (Arcadia_Object*)self->backgroundColor);
  if (self->hoveredBackgroundColor) Arcadia_Object_visit(thread, (Arcadia_Object*)self->hoveredBackgroundColor);
  if (self->pressedBackgroundColor) Arcadia_Object_visit(thread, (Arcadia_Object*)self->pressedBackgroundColor);
  if (self->disabledBackgroundColor) Arcadia_Object_visit(thread, (Arcadia_Object*)self->disabledBackgroundColor);
  if (self->focusedBackgroundColor) Arcadia_Object_visit(thread, (Arcadia_Object*)self->focusedBackgroundColor);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ButtonDefinitionDispatch* self
  )
{
  ((Arcadia_ADL_DefinitionDispatch*)self)->link = Arcadia_ADL_UI_ButtonDefinition_link_dispatchImpl;
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)initializeDispatchImpl,
};

static Arcadia_Value
fieldGet_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->left);
}

static void
fieldSet_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->left = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->bottom);
}

static void
fieldSet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->bottom = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->width);
}

static void
fieldSet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->width = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->height);
}

static void
fieldSet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->height = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->text);
}

static void
fieldSet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->text = (Arcadia_String*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->horizontalAlignment);
}

static void
fieldSet_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->horizontalAlignment = (Arcadia_String*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_6
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->verticalAlignment);
}

static void
fieldSet_6
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->verticalAlignment = (Arcadia_String*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_7
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->backgroundColor);
}

static void
fieldSet_7
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->backgroundColor = (Arcadia_ADL_Reference*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_8
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->hoveredBackgroundColor);
}

static void
fieldSet_8
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->hoveredBackgroundColor = (Arcadia_ADL_Reference*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_9
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->pressedBackgroundColor);
}

static void
fieldSet_9
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->pressedBackgroundColor = (Arcadia_ADL_Reference*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_10
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->disabledBackgroundColor);
}

static void
fieldSet_10
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->disabledBackgroundColor = (Arcadia_ADL_Reference*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_11
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_ButtonDefinition*)object)->focusedBackgroundColor);
}

static void
fieldSet_11
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->focusedBackgroundColor = (Arcadia_ADL_Reference*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_12
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->pixelSize);
}

static void
fieldSet_12
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->pixelSize = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_13
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->borderWidth);
}

static void
fieldSet_13
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->borderWidth = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_14
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->borderRed);
}

static void
fieldSet_14
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->borderRed = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
fieldGet_15
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->borderGreen);
}

static void
fieldSet_15
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->borderGreen = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
fieldGet_16
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_ButtonDefinition*)object)->borderBlue);
}

static void
fieldSet_16
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_ADL_UI_ButtonDefinition*)object)->borderBlue = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
boxedMethodAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_ADL_UI_ButtonDefinition_link(thread, (Arcadia_ADL_UI_ButtonDefinition*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[18] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_FieldSpecification fields[17] = { 0 };
    Arcadia_MethodSpecification methods[1] = { 0 };
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"left", sizeof(u8"left") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[0].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, left);
    fields[0].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->left);
    fields[0].get = &fieldGet_0;
    fields[0].set = &fieldSet_0;
    fields[1].name = Arcadia_Names_getOrCreateName(thread, u8"bottom", sizeof(u8"bottom") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[1].name;
    fields[1].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[1].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, bottom);
    fields[1].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->bottom);
    fields[1].get = &fieldGet_1;
    fields[1].set = &fieldSet_1;
    fields[2].name = Arcadia_Names_getOrCreateName(thread, u8"width", sizeof(u8"width") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[2].name;
    fields[2].valueType = _Arcadia_Natural32Value_getType(thread);
    fields[2].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, width);
    fields[2].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->width);
    fields[2].get = &fieldGet_2;
    fields[2].set = &fieldSet_2;
    fields[3].name = Arcadia_Names_getOrCreateName(thread, u8"height", sizeof(u8"height") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[3].name;
    fields[3].valueType = _Arcadia_Natural32Value_getType(thread);
    fields[3].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, height);
    fields[3].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->height);
    fields[3].get = &fieldGet_3;
    fields[3].set = &fieldSet_3;
    fields[4].name = Arcadia_Names_getOrCreateName(thread, u8"text", sizeof(u8"text") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[4].name;
    fields[4].valueType = _Arcadia_String_getRegisteredType(thread);
    fields[4].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, text);
    fields[4].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->text);
    fields[4].get = &fieldGet_4;
    fields[4].set = &fieldSet_4;
    fields[5].name = Arcadia_Names_getOrCreateName(thread, u8"horizontalAlignment", sizeof(u8"horizontalAlignment") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[5].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[5].name;
    fields[5].valueType = _Arcadia_String_getRegisteredType(thread);
    fields[5].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, horizontalAlignment);
    fields[5].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->horizontalAlignment);
    fields[5].get = &fieldGet_5;
    fields[5].set = &fieldSet_5;
    fields[6].name = Arcadia_Names_getOrCreateName(thread, u8"verticalAlignment", sizeof(u8"verticalAlignment") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[6].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[6].name;
    fields[6].valueType = _Arcadia_String_getRegisteredType(thread);
    fields[6].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, verticalAlignment);
    fields[6].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->verticalAlignment);
    fields[6].get = &fieldGet_6;
    fields[6].set = &fieldSet_6;
    fields[7].name = Arcadia_Names_getOrCreateName(thread, u8"backgroundColor", sizeof(u8"backgroundColor") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[7].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[7].name;
    fields[7].valueType = _Arcadia_ADL_Reference_getRegisteredType(thread);
    fields[7].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, backgroundColor);
    fields[7].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->backgroundColor);
    fields[7].get = &fieldGet_7;
    fields[7].set = &fieldSet_7;
    fields[8].name = Arcadia_Names_getOrCreateName(thread, u8"hoveredBackgroundColor", sizeof(u8"hoveredBackgroundColor") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[8].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[8].name;
    fields[8].valueType = _Arcadia_ADL_Reference_getRegisteredType(thread);
    fields[8].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, hoveredBackgroundColor);
    fields[8].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->hoveredBackgroundColor);
    fields[8].get = &fieldGet_8;
    fields[8].set = &fieldSet_8;
    fields[9].name = Arcadia_Names_getOrCreateName(thread, u8"pressedBackgroundColor", sizeof(u8"pressedBackgroundColor") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[9].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[9].name;
    fields[9].valueType = _Arcadia_ADL_Reference_getRegisteredType(thread);
    fields[9].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, pressedBackgroundColor);
    fields[9].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->pressedBackgroundColor);
    fields[9].get = &fieldGet_9;
    fields[9].set = &fieldSet_9;
    fields[10].name = Arcadia_Names_getOrCreateName(thread, u8"disabledBackgroundColor", sizeof(u8"disabledBackgroundColor") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[10].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[10].name;
    fields[10].valueType = _Arcadia_ADL_Reference_getRegisteredType(thread);
    fields[10].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, disabledBackgroundColor);
    fields[10].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->disabledBackgroundColor);
    fields[10].get = &fieldGet_10;
    fields[10].set = &fieldSet_10;
    fields[11].name = Arcadia_Names_getOrCreateName(thread, u8"focusedBackgroundColor", sizeof(u8"focusedBackgroundColor") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[11].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[11].name;
    fields[11].valueType = _Arcadia_ADL_Reference_getRegisteredType(thread);
    fields[11].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, focusedBackgroundColor);
    fields[11].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->focusedBackgroundColor);
    fields[11].get = &fieldGet_11;
    fields[11].set = &fieldSet_11;
    fields[12].name = Arcadia_Names_getOrCreateName(thread, u8"pixelSize", sizeof(u8"pixelSize") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[12].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[12].name;
    fields[12].valueType = _Arcadia_Natural32Value_getType(thread);
    fields[12].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, pixelSize);
    fields[12].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->pixelSize);
    fields[12].get = &fieldGet_12;
    fields[12].set = &fieldSet_12;
    fields[13].name = Arcadia_Names_getOrCreateName(thread, u8"borderWidth", sizeof(u8"borderWidth") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[13].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[13].name;
    fields[13].valueType = _Arcadia_Natural32Value_getType(thread);
    fields[13].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, borderWidth);
    fields[13].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->borderWidth);
    fields[13].get = &fieldGet_13;
    fields[13].set = &fieldSet_13;
    fields[14].name = Arcadia_Names_getOrCreateName(thread, u8"borderRed", sizeof(u8"borderRed") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[14].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[14].name;
    fields[14].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[14].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, borderRed);
    fields[14].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->borderRed);
    fields[14].get = &fieldGet_14;
    fields[14].set = &fieldSet_14;
    fields[15].name = Arcadia_Names_getOrCreateName(thread, u8"borderGreen", sizeof(u8"borderGreen") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[15].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[15].name;
    fields[15].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[15].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, borderGreen);
    fields[15].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->borderGreen);
    fields[15].get = &fieldGet_15;
    fields[15].set = &fieldSet_15;
    fields[16].name = Arcadia_Names_getOrCreateName(thread, u8"borderBlue", sizeof(u8"borderBlue") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[16].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[16].name;
    fields[16].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[16].offset = offsetof(Arcadia_ADL_UI_ButtonDefinition, borderBlue);
    fields[16].storageSize = sizeof(((Arcadia_ADL_UI_ButtonDefinition*)0)->borderBlue);
    fields[16].get = &fieldGet_16;
    fields[16].set = &fieldSet_16;
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"link", sizeof(u8"link") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[0].name;
    methods[0].returnType = NULL;
    methods[0].numberOfParameters = 0;
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[0].invoke = &boxedMethodAdapter_0;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 17, methods, 1);
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) {
      Arcadia_Process_unlockObject(process, (void*)lockedNames[--lockedCount]);
    }
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) {
      Arcadia_Process_unlockObject(process, (void*)lockedNames[--lockedCount]);
    }
    Arcadia_Thread_jump(thread);
  }
}

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
  .publishMembers = &publishMembersImpl,
};

Arcadia_defineObjectType(u8"Arcadia.ADL.UI.ButtonDefinition", Arcadia_ADL_UI_ButtonDefinition,
                         u8"Arcadia.ADL.Definition", Arcadia_ADL_Definition,
                         &typeOperations);

Arcadia_ADL_UI_ButtonDefinition*
Arcadia_ADL_UI_ButtonDefinition_create
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_Definitions* p0,
    Arcadia_String* p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3,
    Arcadia_Natural32Value p4,
    Arcadia_Natural32Value p5,
    Arcadia_String* p6,
    Arcadia_String* p7,
    Arcadia_String* p8,
    Arcadia_String* p9,
    Arcadia_String* p10,
    Arcadia_String* p11,
    Arcadia_String* p12,
    Arcadia_String* p13,
    Arcadia_Natural32Value p14,
    Arcadia_Natural32Value p15,
    Arcadia_Natural8Value p16,
    Arcadia_Natural8Value p17,
    Arcadia_Natural8Value p18
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p1); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p6); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p7); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p8); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p9); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p10); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p11); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p12); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p13); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p1); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeInteger32Value(p2); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeInteger32Value(p3); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p4); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p5); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p6); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p7); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p8); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p9); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p10); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p11); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p12); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p13); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p14); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p15); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p16); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p17); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p18); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_ValueStack_pushNatural8Value(thread, 19);
  Arcadia_ADL_UI_ButtonDefinition* result = _Arcadia_EndCreate0(thread, _Arcadia_ADL_UI_ButtonDefinition_getType(thread), argumentsBase);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
