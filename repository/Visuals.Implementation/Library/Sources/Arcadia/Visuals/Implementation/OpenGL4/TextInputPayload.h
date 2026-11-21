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

#if !defined(ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_TEXTINPUTPAYLOAD_H_INCLUDED)
#define ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_TEXTINPUTPAYLOAD_H_INCLUDED

#include "Arcadia/Ring1/Include.h"

// Accept an explicit-length native UTF-8 commit. Remove editing controls
// (C0, DEL, C1). Return NULL for empty, control-only or malformed input.
// The result is immutable and independent of the caller's byte storage.
Arcadia_String*
Arcadia_Visuals_TextInputPayload_create
  (
    Arcadia_Thread* thread,
    const void* bytes,
    Arcadia_SizeValue size
  );

#endif // ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_TEXTINPUTPAYLOAD_H_INCLUDED
