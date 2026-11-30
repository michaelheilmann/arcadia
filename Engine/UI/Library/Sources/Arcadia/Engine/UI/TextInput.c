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
#include "Arcadia/Engine/UI/TextInput.h"

Arcadia_defineInterfaceType
  (
    u8"Arcadia.Engine.UI.TextInput",
    Arcadia_Engine_UI_TextInput,
    NULL
  )

Arcadia_BooleanValue
Arcadia_Engine_UI_TextInput_handleTextInputEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Engine_Input_TextInputEvent* event
  )
{
  Arcadia_InterfaceCallWithReturn(Arcadia_Engine_UI_TextInput, handleTextInputEvent, self, event);
}

Arcadia_BooleanValue
Arcadia_Engine_UI_TextInput_route
  (
    Arcadia_Thread* thread,
    Arcadia_Object* target,
    Arcadia_Engine_Input_TextInputEvent* event
  )
{
  if (!target) {
    return Arcadia_BooleanValue_False;
  }
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushObjectReferenceValue(thread, target);
  if (!event) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)event);
  Arcadia_Engine_UI_TextInputDispatch* dispatch =
    (Arcadia_Engine_UI_TextInputDispatch*)Arcadia_ObjectType_getInterfaceDispatch(thread,
      (Arcadia_ObjectType*)Arcadia_Object_getType(thread, target),
      (Arcadia_InterfaceType*)_Arcadia_Engine_UI_TextInput_getType(thread));
  Arcadia_BooleanValue consumed = Arcadia_BooleanValue_False;
  if (dispatch && dispatch->handleTextInputEvent) {
    consumed = dispatch->handleTextInputEvent(thread, target, event);
  }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return consumed;
}
