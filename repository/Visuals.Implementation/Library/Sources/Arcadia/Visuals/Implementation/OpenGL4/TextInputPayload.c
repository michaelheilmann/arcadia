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

#include "Arcadia/Visuals/Implementation/OpenGL4/TextInputPayload.h"

Arcadia_String*
Arcadia_Visuals_TextInputPayload_create
  (
    Arcadia_Thread* thread,
    const void* bytes,
    Arcadia_SizeValue size
  )
{
  if (!size || !bytes || size == Arcadia_SizeValue_Maximum || !Arcadia_Unicode_isUTF8(thread, bytes, size, NULL)) {
    return NULL;
  }
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_StringBuilder* builder = Arcadia_StringBuilder_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)builder);
  _Arcadia_UTF8ArrayIterator iterator;
  _Arcadia_UTF8ArrayIterator_initialize(thread, &iterator, bytes, size);
  _Arcadia_UTF8ArrayIterator_next(thread, &iterator);
  while (_Arcadia_UTF8ArrayIterator_hasCodePoint(thread, &iterator)) {
    Arcadia_Natural32Value scalar = _Arcadia_UTF8ArrayIterator_getCodePoint(thread, &iterator);
    if (scalar >= 0x20 && !(scalar >= 0x7f && scalar <= 0x9f)) {
      Arcadia_StringBuilder_insertBackCodePoints(thread, builder, &scalar, 1);
    }
    _Arcadia_UTF8ArrayIterator_next(thread, &iterator);
  }
  Arcadia_String* result = NULL;
  if (!_Arcadia_UTF8ArrayIterator_hasError(thread, &iterator) &&
      Arcadia_StringBuilder_getNumberOfBytes(thread, builder)) {
    result = Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)builder));
  }
  _Arcadia_UTF8ArrayIterator_uninitialize(thread, &iterator);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
