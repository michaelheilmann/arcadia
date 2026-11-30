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

#if !defined(ARCADIA_ENGINE_SCENETEXTINPUT_H_INCLUDED)
#define ARCADIA_ENGINE_SCENETEXTINPUT_H_INCLUDED

#if !defined(ARCADIA_ENGINE_PRIVATE) || 1 != ARCADIA_ENGINE_PRIVATE
  #error("do not include `Arcadia/Engine/SceneTextInput.h` directly, include `Arcadia/Engine/Include.h` instead")
#endif

#include "Arcadia/Ring1/Include.h"

typedef struct Arcadia_Engine_Scene Arcadia_Engine_Scene;
typedef struct Arcadia_Engine_Input_TextInputEvent Arcadia_Engine_Input_TextInputEvent;

// Optional scene capability; existing Scene virtual slots are unchanged.
Arcadia_declareInterfaceType(u8"Arcadia.Engine.SceneTextInput", Arcadia_Engine_SceneTextInput)

struct Arcadia_Engine_SceneTextInputDispatch {
  Arcadia_InterfaceDispatch parent;
  Arcadia_BooleanValue (*handleTextInputEvent)(Arcadia_Thread* thread, Arcadia_Object* self, Arcadia_Engine_Input_TextInputEvent* event);
};

// Missing scenes/capabilities return false. Keep scene and event rooted during
// callbacks. A true result precludes any application-level text fallback.
Arcadia_BooleanValue
Arcadia_Engine_Scene_handleTextInputEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_TextInputEvent* event
  );

#endif // ARCADIA_ENGINE_SCENETEXTINPUT_H_INCLUDED
