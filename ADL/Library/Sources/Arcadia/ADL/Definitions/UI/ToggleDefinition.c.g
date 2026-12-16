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
#include "Arcadia/ADL/Definitions/UI/ToggleDefinition.h"
#include "Arcadia/ADL/Definition.h"
#include "Arcadia/ADL/Definitions.h"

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

static Arcadia_BooleanValue
pdlAsBoolean
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isBooleanValue(&v));
  return Arcadia_Value_getBooleanValue(&v);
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
Arcadia_ADL_UI_ToggleDefinition_construct
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ToggleDefinition* self,
    Arcadia_ADL_Definitions* p0,
    Arcadia_String* p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3,
    Arcadia_Natural32Value p4,
    Arcadia_Natural32Value p5,
    Arcadia_BooleanValue p6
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
  for (Arcadia_SizeValue i = 0; i < 13; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 11, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  pdlPut(thread, base, 6, Arcadia_Value_makeInteger32Value(p2));
  pdlPut(thread, base, 7, Arcadia_Value_makeInteger32Value(p3));
  pdlPut(thread, base, 8, Arcadia_Value_makeNatural32Value(p4));
  pdlPut(thread, base, 9, Arcadia_Value_makeNatural32Value(p5));
  pdlPut(thread, base, 10, Arcadia_Value_makeBooleanValue(p6));
  (void)((Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_ADL_Definitions_getType(thread)));
  (void)((Arcadia_String*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_String_getType(thread)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 6)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 7)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 8)));
  (void)((Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 9)));
  (void)((Arcadia_BooleanValue)pdlAsBoolean(thread, pdlGet(thread, base, 10)));
  pdlPut(thread, base, 1, pdlGet(thread, base, 11));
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
    Arcadia_Object_setType(thread, (Arcadia_Object*)self, _Arcadia_ADL_UI_ToggleDefinition_getType(thread));
  pdlPut(thread, base, 0, receiver);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 12, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 11));
  pdlPut(thread, base, 2, pdlGet(thread, base, 6));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ToggleDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ToggleDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->left = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 11));
  pdlPut(thread, base, 2, pdlGet(thread, base, 7));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ToggleDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ToggleDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->bottom = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 11));
  pdlPut(thread, base, 2, pdlGet(thread, base, 8));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ToggleDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ToggleDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->width = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 11));
  pdlPut(thread, base, 2, pdlGet(thread, base, 9));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ToggleDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ToggleDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->height = (Arcadia_Natural32Value)pdlAsNatural32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 11));
  pdlPut(thread, base, 2, pdlGet(thread, base, 10));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_ADL_UI_ToggleDefinition_getType(thread))) {
      ((Arcadia_ADL_UI_ToggleDefinition*)Arcadia_Value_getObjectReferenceValue(&receiver))->checked = (Arcadia_BooleanValue)pdlAsBoolean(thread, pdlGet(thread, base, 2));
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
    Arcadia_ADL_UI_ToggleDefinition* self
  )
{
  Arcadia_EnterConstructor(Arcadia_ADL_UI_ToggleDefinition);
  if (_numberOfArguments != 7) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  self->left = (Arcadia_Integer32Value){0};
  self->bottom = (Arcadia_Integer32Value){0};
  self->width = (Arcadia_Natural32Value){0};
  self->height = (Arcadia_Natural32Value){0};
  self->checked = (Arcadia_BooleanValue){0};
  { Arcadia_Value args[8];
    args[0] = Arcadia_ValueStack_getValue(thread, 7);
    args[1] = Arcadia_ValueStack_getValue(thread, 6);
    args[2] = Arcadia_ValueStack_getValue(thread, 5);
    args[3] = Arcadia_ValueStack_getValue(thread, 4);
    args[4] = Arcadia_ValueStack_getValue(thread, 3);
    args[5] = Arcadia_ValueStack_getValue(thread, 2);
    args[6] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_ADL_UI_ToggleDefinition_construct(thread, self, (Arcadia_ADL_Definitions*)pdlAsObjectReference(thread, args[0], _Arcadia_ADL_Definitions_getType(thread)), (Arcadia_String*)pdlAsObjectReference(thread, args[1], _Arcadia_String_getType(thread)), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[2]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[3]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[4]), (Arcadia_Natural32Value)pdlAsNatural32(thread, args[5]), (Arcadia_BooleanValue)pdlAsBoolean(thread, args[6]));
  }
  Arcadia_LeaveConstructor(Arcadia_ADL_UI_ToggleDefinition);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ToggleDefinition* self
  )
{
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_ToggleDefinitionDispatch* self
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
  return Arcadia_Value_makeInteger32Value(((Arcadia_ADL_UI_ToggleDefinition*)object)->left);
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
  ((Arcadia_ADL_UI_ToggleDefinition*)object)->left = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_ADL_UI_ToggleDefinition*)object)->bottom);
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
  ((Arcadia_ADL_UI_ToggleDefinition*)object)->bottom = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_ToggleDefinition*)object)->width);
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
  ((Arcadia_ADL_UI_ToggleDefinition*)object)->width = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeNatural32Value(((Arcadia_ADL_UI_ToggleDefinition*)object)->height);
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
  ((Arcadia_ADL_UI_ToggleDefinition*)object)->height = (Arcadia_Natural32Value)pdlAsNatural32(thread, value);
}

static Arcadia_Value
fieldGet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeBooleanValue(((Arcadia_ADL_UI_ToggleDefinition*)object)->checked);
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
  ((Arcadia_ADL_UI_ToggleDefinition*)object)->checked = (Arcadia_BooleanValue)pdlAsBoolean(thread, value);
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[5] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_FieldSpecification fields[5] = { 0 };
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"left", sizeof(u8"left") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[0].offset = offsetof(Arcadia_ADL_UI_ToggleDefinition, left);
    fields[0].storageSize = sizeof(((Arcadia_ADL_UI_ToggleDefinition*)0)->left);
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
    fields[1].offset = offsetof(Arcadia_ADL_UI_ToggleDefinition, bottom);
    fields[1].storageSize = sizeof(((Arcadia_ADL_UI_ToggleDefinition*)0)->bottom);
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
    fields[2].offset = offsetof(Arcadia_ADL_UI_ToggleDefinition, width);
    fields[2].storageSize = sizeof(((Arcadia_ADL_UI_ToggleDefinition*)0)->width);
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
    fields[3].offset = offsetof(Arcadia_ADL_UI_ToggleDefinition, height);
    fields[3].storageSize = sizeof(((Arcadia_ADL_UI_ToggleDefinition*)0)->height);
    fields[3].get = &fieldGet_3;
    fields[3].set = &fieldSet_3;
    fields[4].name = Arcadia_Names_getOrCreateName(thread, u8"checked", sizeof(u8"checked") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[4].name;
    fields[4].valueType = _Arcadia_BooleanValue_getType(thread);
    fields[4].offset = offsetof(Arcadia_ADL_UI_ToggleDefinition, checked);
    fields[4].storageSize = sizeof(((Arcadia_ADL_UI_ToggleDefinition*)0)->checked);
    fields[4].get = &fieldGet_4;
    fields[4].set = &fieldSet_4;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 5, NULL, 0);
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

Arcadia_defineObjectType(u8"Arcadia.ADL.UI.ToggleDefinition", Arcadia_ADL_UI_ToggleDefinition,
                         u8"Arcadia.ADL.Definition", Arcadia_ADL_Definition,
                         &typeOperations);

Arcadia_ADL_UI_ToggleDefinition*
Arcadia_ADL_UI_ToggleDefinition_create
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_Definitions* p0,
    Arcadia_String* p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3,
    Arcadia_Natural32Value p4,
    Arcadia_Natural32Value p5,
    Arcadia_BooleanValue p6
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
  Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p1); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeInteger32Value(p2); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeInteger32Value(p3); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p4); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeNatural32Value(p5); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeBooleanValue(p6); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_ValueStack_pushNatural8Value(thread, 7);
  Arcadia_ADL_UI_ToggleDefinition* result = _Arcadia_EndCreate0(thread, _Arcadia_ADL_UI_ToggleDefinition_getType(thread), argumentsBase);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
