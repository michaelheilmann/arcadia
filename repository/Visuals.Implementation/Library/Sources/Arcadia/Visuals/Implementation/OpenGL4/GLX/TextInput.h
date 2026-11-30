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

#if !defined(ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_GLX_TEXTINPUT_H_INCLUDED)
#define ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_GLX_TEXTINPUT_H_INCLUDED

#include "Arcadia/Ring1/Include.h"
#include <X11/Xlib.h>

// Explicit-length lookup, retrying XBufferOverflow. The injectable lookup
// function allows the exact production overflow path to be tested headlessly.
typedef int (Arcadia_GLX_TextInput_LookupFunction)(XIC, XKeyPressedEvent*, char*, int, KeySym*, Status*);

Arcadia_String*
Arcadia_GLX_TextInput_lookup
  (
    Arcadia_Thread* thread,
    XIC context,
    XKeyPressedEvent* event,
    Arcadia_GLX_TextInput_LookupFunction* lookup
  );

#endif // ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_GLX_TEXTINPUT_H_INCLUDED
