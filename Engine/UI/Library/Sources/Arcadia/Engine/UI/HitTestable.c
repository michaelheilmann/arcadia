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
#include "Arcadia/Engine/UI/HitTestable.h"

static Arcadia_Value
interfaceAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Integer32Value p0 = Arcadia_Value_getInteger32Value(&args[0]);
  Arcadia_Integer32Value p1 = Arcadia_Value_getInteger32Value(&args[1]);
  Arcadia_BooleanValue result = Arcadia_Engine_UI_HitTestable_hitTest(thread, object, p0, p1);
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
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"hitTest", sizeof(u8"hitTest") - 1);
    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[0].name);
      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }
      names[lockedCount++] = methods[0].name;
    }
    methods[0].returnType = _Arcadia_BooleanValue_getType(thread);
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_0[] = { _Arcadia_Integer32Value_getType(thread), _Arcadia_Integer32Value_getType(thread) };
    Arcadia_Natural8Value qualifiers_0[] = { 0, 0 };
    methods[0].numberOfParameters = 2;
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

Arcadia_defineInterfaceTypeWithMembers(u8"Arcadia.Engine.UI.HitTestable", Arcadia_Engine_UI_HitTestable, &publishInterfaceMembers

                         , NULL
                         )

Arcadia_BooleanValue
Arcadia_Engine_UI_HitTestable_hitTest
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Integer32Value x,
    Arcadia_Integer32Value y
  )
{
  Arcadia_InterfaceCallWithReturn(Arcadia_Engine_UI_HitTestable, hitTest, self, x, y);
}
