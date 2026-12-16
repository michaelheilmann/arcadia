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
#include "Arcadia/Engine/UI/KeyboardInput.h"

#include "Arcadia/Engine/Include.h"
static Arcadia_Value
interfaceAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_Input_KeyboardKeyEvent* p0 = (Arcadia_Engine_Input_KeyboardKeyEvent*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]));
  Arcadia_BooleanValue result = Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, object, p0);
  return Arcadia_Value_makeBooleanValue(result);
}

static void
publishInterfaceMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_Name* volatile names[1];
  volatile size_t lockedCount = 0;
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_MethodSpecification methods[1] = { 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"handleKeyboardKeyEvent", sizeof(u8"handleKeyboardKeyEvent") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[0].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[0].name;
    }
    methods[0].returnType = _Arcadia_BooleanValue_getType(thread);
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_0[] = { _Arcadia_Engine_Input_KeyboardKeyEvent_getRegisteredType(thread) };
    Arcadia_Natural8Value qualifiers_0[] = { 0 };
    methods[0].numberOfParameters = 1;
    methods[0].parameterTypes = parameterTypes_0;
    methods[0].parameterQualifiers = qualifiers_0;
    methods[0].invoke = &interfaceAdapter_0;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, methods, 1);
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_defineInterfaceTypeWithMembers(u8"Arcadia.Engine.UI.KeyboardInput", Arcadia_Engine_UI_KeyboardInput, &publishInterfaceMembers

                         , NULL
                         )

Arcadia_BooleanValue
Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Engine_Input_KeyboardKeyEvent* event
  )
{
  Arcadia_InterfaceCallWithReturn(Arcadia_Engine_UI_KeyboardInput, handleKeyboardKeyEvent, self, event);
}
