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

#if !defined(ARCADIA_ENGINE_UI_TEXTINPUT_H_INCLUDED)
#define ARCADIA_ENGINE_UI_TEXTINPUT_H_INCLUDED

#if !defined(ARCADIA_ENGINE_UI_PRIVATE) || 1 != ARCADIA_ENGINE_UI_PRIVATE
  #error("do not include `Arcadia/Engine/UI/TextInput.h` directly, include `Arcadia/Engine/UI/Include.h` instead")
#endif

#include "Arcadia/Ring1/Include.h"

typedef struct Arcadia_Engine_Input_TextInputEvent Arcadia_Engine_Input_TextInputEvent;

Arcadia_declareInterfaceType(u8"Arcadia.Engine.UI.TextInput", Arcadia_Engine_UI_TextInput)

struct Arcadia_Engine_UI_TextInputDispatch {
  Arcadia_InterfaceDispatch parent;
  Arcadia_BooleanValue (*handleTextInputEvent)(Arcadia_Thread* thread, Arcadia_Object* self, Arcadia_Engine_Input_TextInputEvent* event);
};

Arcadia_BooleanValue
Arcadia_Engine_UI_TextInput_handleTextInputEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Engine_Input_TextInputEvent* event
  );

// Optional forwarding boundary: absent capability returns false. Roots target
// and event across reentrant callbacks, restoring the stack on runtime jumps.
Arcadia_BooleanValue
Arcadia_Engine_UI_TextInput_route
  (
    Arcadia_Thread* thread,
    Arcadia_Object* target,
    Arcadia_Engine_Input_TextInputEvent* event
  );

#endif // ARCADIA_ENGINE_UI_TEXTINPUT_H_INCLUDED
