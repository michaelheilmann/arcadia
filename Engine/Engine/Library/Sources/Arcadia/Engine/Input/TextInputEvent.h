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

#if !defined(ARCADIA_ENGINE_INPUT_TEXTINPUTEVENT_H_INCLUDED)
#define ARCADIA_ENGINE_INPUT_TEXTINPUTEVENT_H_INCLUDED

#if !defined(ARCADIA_ENGINE_PRIVATE) || 1 != ARCADIA_ENGINE_PRIVATE
  #error("do not include `Arcadia/Engine/Input/TextInputEvent.h` directly, include `Arcadia/Engine/Include.h` instead")
#endif

#include "Arcadia/Ring1/Include.h"
#include "Arcadia/Engine/Event.h"
#include "Arcadia/Engine/Input/KeyboardKeyEvent.h"

Arcadia_declareObjectType(u8"Arcadia.Engine.Input.TextInputEvent", Arcadia_Engine_Input_TextInputEvent,
                          u8"Arcadia.Engine.Event");

struct Arcadia_Engine_Input_TextInputEventDispatch {
  Arcadia_Engine_EventDispatch _parent;
};

struct Arcadia_Engine_Input_TextInputEvent {
  Arcadia_Engine_Event _parent;
  // Strong reference to immutable, nonempty UTF-8 committed text. Do not replace.
  Arcadia_String* text;
  // Optional retained identity of the physical press that produced this commit.
  Arcadia_Engine_Input_KeyboardKeyEvent* originatingKeyPress;
};

/// Return the immutable text retained by the event. The caller must root it
/// independently if it needs the string after the event becomes unreachable.
Arcadia_String*
Arcadia_Engine_Input_TextInputEvent_getText
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_TextInputEvent* self
  );

/// Create a committed-text event, independently of physical keyboard keys.
/// The text can contain multiple Unicode scalar values. Null and empty text
/// raise ArgumentValueInvalid. Arcadia.String validates UTF-8 on construction.
Arcadia_Engine_Input_TextInputEvent*
Arcadia_Engine_Input_TextInputEvent_create
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value timestamp,
    Arcadia_String* text
  );

// Native backends may associate a commit with the actual physical Pressed
// event. Enqueue that press first and retain its identity until translation.
// This is routing metadata only; standalone/IME text need not have an origin.
Arcadia_Engine_Input_TextInputEvent*
Arcadia_Engine_Input_TextInputEvent_createForKeyPress
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value timestamp,
    Arcadia_String* text,
    Arcadia_Engine_Input_KeyboardKeyEvent* originatingKeyPress
  );

Arcadia_Engine_Input_KeyboardKeyEvent*
Arcadia_Engine_Input_TextInputEvent_getOriginatingKeyPress
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_TextInputEvent* self
  );

#endif // ARCADIA_ENGINE_INPUT_TEXTINPUTEVENT_H_INCLUDED
