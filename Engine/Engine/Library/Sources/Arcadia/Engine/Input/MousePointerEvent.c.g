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

#define ARCADIA_ENGINE_PRIVATE (1)
#include "Arcadia/Ring1/Include.h"
#include <stddef.h>
#include "Arcadia/Engine/Input/MousePointerEvent.h"
#include "Arcadia/Engine/Event.h"
#include "Arcadia/Engine/Input/MousePointerAction.h"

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

static Arcadia_Integer32Value
pdlAsEnumeration
  (
    Arcadia_Thread* t,
    Arcadia_Value v,
    Arcadia_TypeDescriptor* type
  )
{
  pdlRequire(t, Arcadia_Value_isEnumerationValue(&v) && Arcadia_Value_getEnumerationValue(&v).type == type);
  return Arcadia_Value_getEnumerationValue(&v).value;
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

static Arcadia_Natural64Value
pdlAsNatural64
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isNatural64Value(&v));
  return Arcadia_Value_getNatural64Value(&v);
}

static void
Arcadia_Engine_Input_MousePointerEvent_construct
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_MousePointerEvent* self,
    Arcadia_Natural64Value p0,
    Arcadia_Engine_Input_MousePointerAction p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3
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
  for (Arcadia_SizeValue i = 0; i < 10; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 8, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, Arcadia_Value_makeNatural64Value(p0));
  pdlPut(thread, base, 5, Arcadia_Value_makeEnumerationValue(Arcadia_EnumerationValue_make(_Arcadia_Engine_Input_MousePointerAction_getType(thread), p1)));
  pdlPut(thread, base, 6, Arcadia_Value_makeInteger32Value(p2));
  pdlPut(thread, base, 7, Arcadia_Value_makeInteger32Value(p3));
  (void)((Arcadia_Natural64Value)pdlAsNatural64(thread, pdlGet(thread, base, 4)));
  (void)((Arcadia_Engine_Input_MousePointerAction)pdlAsEnumeration(thread, pdlGet(thread, base, 5), _Arcadia_Engine_Input_MousePointerAction_getType(thread)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 6)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 7)));
  pdlPut(thread, base, 1, pdlGet(thread, base, 8));
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 0);
    Arcadia_Value receiver = pdlGet(thread, base, 1);
    pdlRequire(thread, Arcadia_Value_isObjectReferenceValue(&receiver) && Arcadia_Value_getObjectReferenceValue(&receiver) == (Arcadia_Object*)self);
    Arcadia_ValueStack_pushValue(thread, &args[0]);
    Arcadia_ValueStack_pushNatural8Value(thread, 1);
    Arcadia_TypeDescriptor_getOperations(_Arcadia_Engine_Event_getType(thread))->objectTypeOperations->construct(thread, (Arcadia_Object*)self);
    Arcadia_Object_setType(thread, (Arcadia_Object*)self, _Arcadia_Engine_Input_MousePointerEvent_getType(thread));
  pdlPut(thread, base, 0, receiver);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 9, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 8));
  pdlPut(thread, base, 2, pdlGet(thread, base, 5));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Input_MousePointerEvent_getType(thread))) {
      ((Arcadia_Engine_Input_MousePointerEvent*)Arcadia_Value_getObjectReferenceValue(&receiver))->action = (Arcadia_Engine_Input_MousePointerAction)pdlAsEnumeration(thread, pdlGet(thread, base, 2), _Arcadia_Engine_Input_MousePointerAction_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 8));
  pdlPut(thread, base, 2, pdlGet(thread, base, 6));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Input_MousePointerEvent_getType(thread))) {
      ((Arcadia_Engine_Input_MousePointerEvent*)Arcadia_Value_getObjectReferenceValue(&receiver))->x = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 8));
  pdlPut(thread, base, 2, pdlGet(thread, base, 7));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Input_MousePointerEvent_getType(thread))) {
      ((Arcadia_Engine_Input_MousePointerEvent*)Arcadia_Value_getObjectReferenceValue(&receiver))->y = (Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 2));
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
    Arcadia_Engine_Input_MousePointerEvent* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Input_MousePointerEvent);
  if (_numberOfArguments != 4) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  self->action = (Arcadia_Engine_Input_MousePointerAction){0};
  self->x = (Arcadia_Integer32Value){0};
  self->y = (Arcadia_Integer32Value){0};
  self->wheelDeltaX = (Arcadia_Integer32Value){0};
  self->wheelDeltaY = (Arcadia_Integer32Value){0};
  { Arcadia_Value args[5];
    args[0] = Arcadia_ValueStack_getValue(thread, 4);
    args[1] = Arcadia_ValueStack_getValue(thread, 3);
    if (Arcadia_Value_isInteger32Value(&args[1])) args[1] = Arcadia_Value_makeEnumerationValue(Arcadia_EnumerationValue_make(_Arcadia_Engine_Input_MousePointerAction_getType(thread), Arcadia_Value_getInteger32Value(&args[1])));
    args[2] = Arcadia_ValueStack_getValue(thread, 2);
    args[3] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_Engine_Input_MousePointerEvent_construct(thread, self, (Arcadia_Natural64Value)pdlAsNatural64(thread, args[0]), (Arcadia_Engine_Input_MousePointerAction)pdlAsEnumeration(thread, args[1], _Arcadia_Engine_Input_MousePointerAction_getType(thread)), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[2]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[3]));
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_Input_MousePointerEvent);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_MousePointerEvent* self
  )
{
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_MousePointerEventDispatch* self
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
  return Arcadia_Value_makeEnumerationValue(Arcadia_EnumerationValue_make(_Arcadia_Engine_Input_MousePointerAction_getType(thread), ((Arcadia_Engine_Input_MousePointerEvent*)object)->action));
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
  ((Arcadia_Engine_Input_MousePointerEvent*)object)->action = (Arcadia_Engine_Input_MousePointerAction)pdlAsEnumeration(thread, value, _Arcadia_Engine_Input_MousePointerAction_getType(thread));
}

static Arcadia_Value
fieldGet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_Engine_Input_MousePointerEvent*)object)->x);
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
  ((Arcadia_Engine_Input_MousePointerEvent*)object)->x = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_Engine_Input_MousePointerEvent*)object)->y);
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
  ((Arcadia_Engine_Input_MousePointerEvent*)object)->y = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_Engine_Input_MousePointerEvent*)object)->wheelDeltaX);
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
  ((Arcadia_Engine_Input_MousePointerEvent*)object)->wheelDeltaX = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
}

static Arcadia_Value
fieldGet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeInteger32Value(((Arcadia_Engine_Input_MousePointerEvent*)object)->wheelDeltaY);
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
  ((Arcadia_Engine_Input_MousePointerEvent*)object)->wheelDeltaY = (Arcadia_Integer32Value)pdlAsInteger32(thread, value);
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
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"action", sizeof(u8"action") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_Engine_Input_MousePointerAction_getType(thread);
    fields[0].offset = offsetof(Arcadia_Engine_Input_MousePointerEvent, action);
    fields[0].storageSize = sizeof(((Arcadia_Engine_Input_MousePointerEvent*)0)->action);
    fields[0].get = &fieldGet_0;
    fields[0].set = &fieldSet_0;
    fields[1].name = Arcadia_Names_getOrCreateName(thread, u8"x", sizeof(u8"x") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[1].name;
    fields[1].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[1].offset = offsetof(Arcadia_Engine_Input_MousePointerEvent, x);
    fields[1].storageSize = sizeof(((Arcadia_Engine_Input_MousePointerEvent*)0)->x);
    fields[1].get = &fieldGet_1;
    fields[1].set = &fieldSet_1;
    fields[2].name = Arcadia_Names_getOrCreateName(thread, u8"y", sizeof(u8"y") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[2].name;
    fields[2].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[2].offset = offsetof(Arcadia_Engine_Input_MousePointerEvent, y);
    fields[2].storageSize = sizeof(((Arcadia_Engine_Input_MousePointerEvent*)0)->y);
    fields[2].get = &fieldGet_2;
    fields[2].set = &fieldSet_2;
    fields[3].name = Arcadia_Names_getOrCreateName(thread, u8"wheelDeltaX", sizeof(u8"wheelDeltaX") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[3].name;
    fields[3].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[3].offset = offsetof(Arcadia_Engine_Input_MousePointerEvent, wheelDeltaX);
    fields[3].storageSize = sizeof(((Arcadia_Engine_Input_MousePointerEvent*)0)->wheelDeltaX);
    fields[3].get = &fieldGet_3;
    fields[3].set = &fieldSet_3;
    fields[4].name = Arcadia_Names_getOrCreateName(thread, u8"wheelDeltaY", sizeof(u8"wheelDeltaY") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[4].name;
    fields[4].valueType = _Arcadia_Integer32Value_getType(thread);
    fields[4].offset = offsetof(Arcadia_Engine_Input_MousePointerEvent, wheelDeltaY);
    fields[4].storageSize = sizeof(((Arcadia_Engine_Input_MousePointerEvent*)0)->wheelDeltaY);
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

Arcadia_defineObjectType(u8"Arcadia.Engine.Input.MousePointerEvent", Arcadia_Engine_Input_MousePointerEvent,
                         u8"Arcadia.Engine.Event", Arcadia_Engine_Event,
                         &typeOperations);

Arcadia_Engine_Input_MousePointerEvent*
Arcadia_Engine_Input_MousePointerEvent_create
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value p0,
    Arcadia_Engine_Input_MousePointerAction p1,
    Arcadia_Integer32Value p2,
    Arcadia_Integer32Value p3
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
  Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
  { Arcadia_Value value = Arcadia_Value_makeNatural64Value(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeEnumerationValue(Arcadia_EnumerationValue_make(_Arcadia_Engine_Input_MousePointerAction_getType(thread), p1)); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeInteger32Value(p2); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = Arcadia_Value_makeInteger32Value(p3); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_ValueStack_pushNatural8Value(thread, 4);
  Arcadia_Engine_Input_MousePointerEvent* result = _Arcadia_EndCreate0(thread, _Arcadia_Engine_Input_MousePointerEvent_getType(thread), argumentsBase);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
