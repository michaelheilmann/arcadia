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
#include "Arcadia/Engine/UI/Focusable.h"

static Arcadia_Value
interfaceAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_UI_Focusable_focus(thread, object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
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
  Arcadia_Engine_UI_Focusable_blur(thread, object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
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
  Arcadia_BooleanValue result = Arcadia_Engine_UI_Focusable_isFocused(thread, object);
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
  Arcadia_Name* volatile names[3];
  volatile size_t lockedCount = 0;
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_MethodSpecification methods[3] = { 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"focus", sizeof(u8"focus") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[0].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[0].name;
    }
    methods[0].returnType = NULL;
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[0].invoke = &interfaceAdapter_0;
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"blur", sizeof(u8"blur") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[1].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[1].name;
    }
    methods[1].returnType = NULL;
    methods[1].isVirtual = Arcadia_BooleanValue_True;
    methods[1].invoke = &interfaceAdapter_1;
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"isFocused", sizeof(u8"isFocused") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[2].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[2].name;
    }
    methods[2].returnType = _Arcadia_BooleanValue_getType(thread);
    methods[2].isVirtual = Arcadia_BooleanValue_True;
    methods[2].invoke = &interfaceAdapter_2;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, methods, 3);
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_defineInterfaceTypeWithMembers(u8"Arcadia.Engine.UI.Focusable", Arcadia_Engine_UI_Focusable, &publishInterfaceMembers

                         , NULL
                         )

void
Arcadia_Engine_UI_Focusable_focus
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self
  )
{
  Arcadia_InterfaceCall(Arcadia_Engine_UI_Focusable, focus, self);
}

void
Arcadia_Engine_UI_Focusable_blur
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self
  )
{
  Arcadia_InterfaceCall(Arcadia_Engine_UI_Focusable, blur, self);
}

Arcadia_BooleanValue
Arcadia_Engine_UI_Focusable_isFocused
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self
  )
{
  Arcadia_InterfaceCallWithReturn(Arcadia_Engine_UI_Focusable, isFocused, self);
}
