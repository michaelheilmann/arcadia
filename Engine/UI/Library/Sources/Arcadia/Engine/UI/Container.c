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

#define ARCADIA_ENGINE_UI_PRIVATE (1)
#include "Arcadia/Engine/UI/Container.h"

static Arcadia_Value
interfaceAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Natural64Value result = Arcadia_Engine_UI_Container_getChildCount(thread, object);
  return Arcadia_Value_makeNatural64Value(result);
}

static Arcadia_Value
interfaceAdapter_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Natural64Value p0 = Arcadia_Value_getNatural64Value(&args[0]);
  Arcadia_Object* result = Arcadia_Engine_UI_Container_getChildAt(thread, object, p0);
  return result ? Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)result) : Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
interfaceAdapter_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Object* p0 = (Arcadia_Object*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]));
  Arcadia_Engine_UI_Container_addChild(thread, object, p0);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
interfaceAdapter_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Object* p0 = (Arcadia_Object*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]));
  Arcadia_Engine_UI_Container_removeChild(thread, object, p0);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static void
publishInterfaceMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_Name* volatile names[4];
  volatile size_t lockedCount = 0;
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_MethodSpecification methods[4] = { 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"getChildCount", sizeof(u8"getChildCount") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[0].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[0].name;
    }
    methods[0].returnType = _Arcadia_Natural64Value_getType(thread);
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[0].invoke = &interfaceAdapter_0;
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"getChildAt", sizeof(u8"getChildAt") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[1].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[1].name;
    }
    methods[1].returnType = _Arcadia_Object_getRegisteredType(thread);
    methods[1].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_1[] = { _Arcadia_Natural64Value_getType(thread) };
    Arcadia_Natural8Value qualifiers_1[] = { 0 };
    methods[1].numberOfParameters = 1;
    methods[1].parameterTypes = parameterTypes_1;
    methods[1].parameterQualifiers = qualifiers_1;
    methods[1].invoke = &interfaceAdapter_1;
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"addChild", sizeof(u8"addChild") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[2].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[2].name;
    }
    methods[2].returnType = NULL;
    methods[2].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_2[] = { _Arcadia_Object_getRegisteredType(thread) };
    Arcadia_Natural8Value qualifiers_2[] = { 0 };
    methods[2].numberOfParameters = 1;
    methods[2].parameterTypes = parameterTypes_2;
    methods[2].parameterQualifiers = qualifiers_2;
    methods[2].invoke = &interfaceAdapter_2;
    methods[3].name = Arcadia_Names_getOrCreateName(thread, u8"removeChild", sizeof(u8"removeChild") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[3].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[3].name;
    }
    methods[3].returnType = NULL;
    methods[3].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_3[] = { _Arcadia_Object_getRegisteredType(thread) };
    Arcadia_Natural8Value qualifiers_3[] = { 0 };
    methods[3].numberOfParameters = 1;
    methods[3].parameterTypes = parameterTypes_3;
    methods[3].parameterQualifiers = qualifiers_3;
    methods[3].invoke = &interfaceAdapter_3;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, methods, 4);
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_defineInterfaceTypeWithMembers(u8"Arcadia.Engine.UI.Container", Arcadia_Engine_UI_Container, &publishInterfaceMembers

                         , NULL
                         )

Arcadia_Natural64Value
Arcadia_Engine_UI_Container_getChildCount
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self
  )
{
  Arcadia_InterfaceCallWithReturn(Arcadia_Engine_UI_Container, getChildCount, self);
}

Arcadia_Object*
Arcadia_Engine_UI_Container_getChildAt
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Natural64Value index
  )
{
  Arcadia_InterfaceCallWithReturn(Arcadia_Engine_UI_Container, getChildAt, self, index);
}

void
Arcadia_Engine_UI_Container_addChild
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Object* child
  )
{
  Arcadia_InterfaceCall(Arcadia_Engine_UI_Container, addChild, self, child);
}

void
Arcadia_Engine_UI_Container_removeChild
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Object* child
  )
{
  Arcadia_InterfaceCall(Arcadia_Engine_UI_Container, removeChild, self, child);
}
