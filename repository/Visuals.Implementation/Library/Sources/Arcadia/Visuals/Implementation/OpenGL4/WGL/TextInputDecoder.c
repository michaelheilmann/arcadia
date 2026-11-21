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

#include "Arcadia/Visuals/Implementation/OpenGL4/WGL/TextInputDecoder.h"

void
Arcadia_WGL_TextInputDecoder_reset
  (
    Arcadia_WGL_TextInputDecoder* self
  )
{
  self->highSurrogate = 0;
  self->repeatCount = 0;
}

static Arcadia_Natural16Value
acceptScalar
  (
    Arcadia_Natural32Value codePoint,
    Arcadia_Natural16Value repeatCount,
    Arcadia_Natural32Value* scalar
  )
{
  // Editing keys (including Return, Backspace, Tab and Escape) remain
  // physical input. Do not insert C0, DEL or C1 control characters.
  if (codePoint < 0x20 || (codePoint >= 0x7f && codePoint <= 0x9f) ||
      (codePoint >= 0xd800 && codePoint <= 0xdfff) || codePoint > 0x10ffff) {
    return 0;
  }
  *scalar = codePoint;
  return repeatCount ? repeatCount : 1;
}

Arcadia_Natural16Value
Arcadia_WGL_TextInputDecoder_feed
  (
    Arcadia_WGL_TextInputDecoder* self,
    Arcadia_Natural32Value codeUnit,
    Arcadia_Natural16Value repeatCount,
    Arcadia_Natural32Value* scalar
  )
{
  if (!repeatCount) {
    repeatCount = 1;
  }
  if (codeUnit >= 0xd800 && codeUnit <= 0xdbff) {
    // A new high surrogate replaces an unmatched previous high surrogate.
    self->highSurrogate = (Arcadia_Natural16Value)codeUnit;
    self->repeatCount = repeatCount;
    return 0;
  }
  if (codeUnit >= 0xdc00 && codeUnit <= 0xdfff) {
    if (!self->highSurrogate) {
      return 0;
    }
    Arcadia_Natural32Value codePoint = 0x10000 +
      (((Arcadia_Natural32Value)self->highSurrogate - 0xd800) << 10) +
      (codeUnit - 0xdc00);
    // Only complete pairs are emitted if the counts disagree.
    Arcadia_Natural16Value pairs = self->repeatCount < repeatCount ? self->repeatCount : repeatCount;
    Arcadia_WGL_TextInputDecoder_reset(self);
    return acceptScalar(codePoint, pairs, scalar);
  }
  Arcadia_WGL_TextInputDecoder_reset(self);
  if (codeUnit > 0xffff) {
    return 0;
  }
  return acceptScalar(codeUnit, repeatCount, scalar);
}

Arcadia_Natural16Value
Arcadia_WGL_TextInputDecoder_feedScalar
  (
    Arcadia_WGL_TextInputDecoder* self,
    Arcadia_Natural32Value codePoint,
    Arcadia_Natural16Value repeatCount,
    Arcadia_Natural32Value* scalar
  )
{
  Arcadia_WGL_TextInputDecoder_reset(self);
  return acceptScalar(codePoint, repeatCount, scalar);
}

Arcadia_BooleanValue
Arcadia_WGL_TextInputDecoder_matchesOrigin
  (
    Arcadia_Natural32Value pressFlags,
    Arcadia_Natural32Value characterFlags
  )
{
  // Reject absent scan codes; compare scan and extended-key flag only.
  return (pressFlags & 0x00ff0000) &&
         (pressFlags & 0x01ff0000) == (characterFlags & 0x01ff0000);
}
