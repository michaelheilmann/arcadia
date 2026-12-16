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
#include "Arcadia/ADL/Definitions/UI/LabelDefinition.h"
#include "Arcadia/ADL/Definition.h"
#include "Arcadia/ADL/Definitions.h"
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
Arcadia_ADL_UI_LabelDefinition_construct
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_LabelDefinition* self,
    Arcadia_ADL_Definitions* p0,
    Arcadia_String* p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3,
    Arcadia_Natural32Value p4,
    Arcadia_Natural32Value p5,
    Arcadia_String* p6,
    Arcadia_String* p7,
    Arcadia_String* p8,
    Arcadia_Natural8Value p9,
    Arcadia_Natural8Value p10,
    Arcadia_Natural8Value p11,
    Arcadia_Natural8Value p12,
    Arcadia_Natural32Value p13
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
  for (Arcadia_SizeValue i = 0; i < 23; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 18, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  pdlPut(thread, base, 10, pdlBoxObjectReference(p6));
  pdlPut(thread, base, 11, pdlBoxObjectReference(p7));
  pdlPut(thread, base, 12, pdlBoxObjectReference(p8));
  pdlPut(thread, base, 6, Arcadia_Value_makeInteger32Value(p2));
  pdlPut(thread, base, 7, Arcadia_Value_makeInteger32Value(p3));
  pdlPut(thread, base, 8, Arcadia_Value_makeNatural32Value(p4));
  pdlPut(thread, base, 9, Arcadia_Value_makeNatural32Value(p5));
  pdlPut(thread, base, 13, Arcadia_Value_makeNatural8Value(p9));
  pdlPut(thread, base, 14, Arcadia_Value_makeNatural8Value(p10));
  pdlPut(thread, base, 15, Arcadia_Value_makeNatural8Value(p11));
  pdlPut(thread, base, 16, Arcadia_Value_makeNatural8Value(p12));
  pdlPut(thread, base, 17, Arcadia_Value_makeNatural32Value(p13));
  (void)((Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_ADL_Definitions_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_String_getType(thread)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 6)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 7)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 8)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 9)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 10), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 11), _Arcadia_String_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 12), _Arcadia_String_getType(thread)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 13)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 14)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 15)));
  (void)((Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 16)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 17)));
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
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
    Arcadia_Object_setType(thread, (Arcadia_Object*)self, _Arcadia_ADL_UI_LabelDefinition_getType(thread));
  pdlPut(thread, base, 0, receiver);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 19, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 6));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->left = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 7));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->bottom = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 8));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->width = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 9));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->height = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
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
  pdlPut(thread, base, 20, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 20));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->text = (Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_String_getType(thread));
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
  pdlPut(thread, base, 21, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 21));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->horizontalAlignment = (Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_String_getType(thread));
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
  pdlPut(thread, base, 22, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 22));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->verticalAlignment = (Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_String_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 13));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->red = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 14));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->green = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 15));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->blue = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 16));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->alpha = (Arcadia_Natural8Value)pdlAsNatural8(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 18));
  pdlPut(thread, base, 2, pdlGet(thread, base, 17));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_LabelDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_LabelDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->pixelSize = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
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
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_LabelDefinition* self
  )
{
  Arcadia_EnterConstructor(Arcadia_ADL_UI_LabelDefinition);
  if (_numberOfArguments != 14) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  self->left = (Arcadia_Integer32Value){0};
  self->bottom = (Arcadia_Integer32Value){0};
  self->width = (Arcadia_Natural32Value){0};
  self->height = (Arcadia_Natural32Value){0};
  self->text = (Arcadia_String*){0};
  self->horizontalAlignment = (Arcadia_String*){0};
  self->verticalAlignment = (Arcadia_String*){0};
  self->red = (Arcadia_Natural8Value){0};
  self->green = (Arcadia_Natural8Value){0};
  self->blue = (Arcadia_Natural8Value){0};
  self->alpha = (Arcadia_Natural8Value){0};
  self->pixelSize = (Arcadia_Natural32Value){0};
  { Arcadia_Value args[15];
    args[0] = Arcadia_ValueStack_getValue(thread, 14);
    args[1] = Arcadia_ValueStack_getValue(thread, 13);
    args[2] = Arcadia_ValueStack_getValue(thread, 12);
    args[3] = Arcadia_ValueStack_getValue(thread, 11);
    args[4] = Arcadia_ValueStack_getValue(thread, 10);
    args[5] = Arcadia_ValueStack_getValue(thread, 9);
    args[6] = Arcadia_ValueStack_getValue(thread, 8);
    args[7] = Arcadia_ValueStack_getValue(thread, 7);
    args[8] = Arcadia_ValueStack_getValue(thread, 6);
    args[9] = Arcadia_ValueStack_getValue(thread, 5);
    args[10] = Arcadia_ValueStack_getValue(thread, 4);
    args[11] = Arcadia_ValueStack_getValue(thread, 3);
    args[12] = Arcadia_ValueStack_getValue(thread, 2);
    args[13] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_ADL_UI_LabelDefinition_construct(thread, self, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[2]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[3]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[4]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[5]), (Arcadia_String*)pdlAsObjectReference(thread, args[6], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[7], _Arcadia_String_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[8], _Arcadia_String_getType(thread)), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[9]), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[10]), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[11]), (Arcadia_Natural8Value)pdlAsNatural8(thread, args[12]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[13]));
  }
  Arcadia_LeaveConstructor(Arcadia_ADL_UI_LabelDefinition);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_LabelDefinition* self
  )
{
  if (self->text) Arcadia_Object_visit(thread, (Arcadia_Object*)self->text);
  if (self->horizontalAlignment) Arcadia_Object_visit(thread, (Arcadia_Object*)self->horizontalAlignment);
  if (self->verticalAlignment) Arcadia_Object_visit(thread, (Arcadia_Object*)self->verticalAlignment);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_LabelDefinitionDispatch* self
  )
{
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
  return Arcadia_Value_makeInteger32Value(((Arcadia_ADL_UI_LabelDefinition*)object)->left);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->left = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_ADL_UI_LabelDefinition*)object)->bottom);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->bottom = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_LabelDefinition*)object)->width);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->width = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_LabelDefinition*)object)->height);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->height = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_LabelDefinition*)object)->text);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->text = (Arcadia_String*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_LabelDefinition*)object)->horizontalAlignment);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->horizontalAlignment = (Arcadia_String*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_6
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_ADL_UI_LabelDefinition*)object)->verticalAlignment);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->verticalAlignment = (Arcadia_String*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_7
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_LabelDefinition*)object)->red);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->red = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
fieldGet_8
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_LabelDefinition*)object)->green);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->green = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
fieldGet_9
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_LabelDefinition*)object)->blue);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->blue = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
fieldGet_10
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural8Value(((Arcadia_ADL_UI_LabelDefinition*)object)->alpha);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->alpha = (Arcadia_Natural8Value)pdlAsNatural8(thread, value);
}

static Arcadia_Value
fieldGet_11
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_LabelDefinition*)object)->pixelSize);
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
  ((Arcadia_ADL_UI_LabelDefinition*)object)->pixelSize = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[12] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_FieldSpecification fields[12] = { 0 };
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"left", sizeof(u8"left") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[0].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, left);
    fields[0].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->left);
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
    fields[1].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, bottom);
    fields[1].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->bottom);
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
    fields[2].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, width);
    fields[2].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->width);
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
    fields[3].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, height);
    fields[3].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->height);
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
    fields[4].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, text);
    fields[4].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->text);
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
    fields[5].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, horizontalAlignment);
    fields[5].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->horizontalAlignment);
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
    fields[6].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, verticalAlignment);
    fields[6].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->verticalAlignment);
    fields[6].get = &fieldGet_6;
    fields[6].set = &fieldSet_6;
    fields[7].name = Arcadia_Names_getOrCreateName(thread, u8"red", sizeof(u8"red") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[7].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[7].name;
    fields[7].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[7].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, red);
    fields[7].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->red);
    fields[7].get = &fieldGet_7;
    fields[7].set = &fieldSet_7;
    fields[8].name = Arcadia_Names_getOrCreateName(thread, u8"green", sizeof(u8"green") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[8].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[8].name;
    fields[8].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[8].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, green);
    fields[8].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->green);
    fields[8].get = &fieldGet_8;
    fields[8].set = &fieldSet_8;
    fields[9].name = Arcadia_Names_getOrCreateName(thread, u8"blue", sizeof(u8"blue") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[9].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[9].name;
    fields[9].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[9].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, blue);
    fields[9].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->blue);
    fields[9].get = &fieldGet_9;
    fields[9].set = &fieldSet_9;
    fields[10].name = Arcadia_Names_getOrCreateName(thread, u8"alpha", sizeof(u8"alpha") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[10].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[10].name;
    fields[10].valueType = _Arcadia_Natural8Value_getType(thread);
    fields[10].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, alpha);
    fields[10].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->alpha);
    fields[10].get = &fieldGet_10;
    fields[10].set = &fieldSet_10;
    fields[11].name = Arcadia_Names_getOrCreateName(thread, u8"pixelSize", sizeof(u8"pixelSize") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[11].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[11].name;
    fields[11].valueType = _Arcadia_Natural32Value_getType(thread);
    fields[11].offset = offsetof(Arcadia_ADL_UI_LabelDefinition, pixelSize);
    fields[11].storageSize = sizeof(((Arcadia_ADL_UI_LabelDefinition*)0)->pixelSize);
    fields[11].get = &fieldGet_11;
    fields[11].set = &fieldSet_11;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 12, NULL, 0);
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

Arcadia_defineObjectType(u8"Arcadia.ADL.UI.LabelDefinition", Arcadia_ADL_UI_LabelDefinition,
                         u8"Arcadia.ADL.Definition", Arcadia_ADL_Definition,
                         &typeOperations);

Arcadia_ADL_UI_LabelDefinition*
Arcadia_ADL_UI_LabelDefinition_create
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
    Arcadia_Natural8Value p9,
    Arcadia_Natural8Value p10,
    Arcadia_Natural8Value p11,
    Arcadia_Natural8Value p12,
    Arcadia_Natural32Value p13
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
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p9); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p10); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p11); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural8Value(p12); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p13); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_ValueStack_pushNatural8Value(thread, 14);
  Arcadia_ADL_UI_LabelDefinition* result = _Arcadia_EndCreate0(thread, _Arcadia_ADL_UI_LabelDefinition_getType(thread), argumentsBase);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
