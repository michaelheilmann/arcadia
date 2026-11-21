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

#if !defined(ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_WGL_TEXTINPUTDECODER_H_INCLUDED)
#define ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_WGL_TEXTINPUTDECODER_H_INCLUDED

#include "Arcadia/Ring1/Include.h"

typedef struct Arcadia_WGL_TextInputDecoder Arcadia_WGL_TextInputDecoder;

struct Arcadia_WGL_TextInputDecoder {
  Arcadia_Natural16Value highSurrogate;
  Arcadia_Natural16Value repeatCount;
};

// Discard an incomplete UTF-16 sequence on focus loss or window recreation.
void
Arcadia_WGL_TextInputDecoder_reset
  (
    Arcadia_WGL_TextInputDecoder* self
  );

// Return the number of copies of a completed scalar, or zero for an incomplete
// or malformed sequence or an editing control. A malformed surrogate is
// discarded, never encoded. An ordinary following scalar is still delivered.
Arcadia_Natural16Value
Arcadia_WGL_TextInputDecoder_feed
  (
    Arcadia_WGL_TextInputDecoder* self,
    Arcadia_Natural32Value codeUnit,
    Arcadia_Natural16Value repeatCount,
    Arcadia_Natural32Value* scalar
  );

// Validate a UTF-32 WM_UNICHAR payload and clear any incomplete UTF-16 sequence.
Arcadia_Natural16Value
Arcadia_WGL_TextInputDecoder_feedScalar
  (
    Arcadia_WGL_TextInputDecoder* self,
    Arcadia_Natural32Value codePoint,
    Arcadia_Natural16Value repeatCount,
    Arcadia_Natural32Value* scalar
  );

// Scan-code metadata may corroborate a freshly translated message only.
Arcadia_BooleanValue
Arcadia_WGL_TextInputDecoder_matchesOrigin
  (
    Arcadia_Natural32Value pressFlags,
    Arcadia_Natural32Value characterFlags
  );

#endif // ARCADIA_VISUALS_IMPLEMENTATION_OPENGL4_WGL_TEXTINPUTDECODER_H_INCLUDED
