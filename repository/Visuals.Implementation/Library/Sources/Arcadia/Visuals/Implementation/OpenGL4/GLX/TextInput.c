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

#include "Arcadia/Visuals/Implementation/OpenGL4/GLX/TextInput.h"
#include "Arcadia/Visuals/Implementation/OpenGL4/TextInputPayload.h"
#include <stdlib.h>

// Ownership of the heap buffer is transferred here before entering Arcadia
// code; it is released both on ordinary return and on a runtime jump.
static Arcadia_String*
consumeBuffer
  (
    Arcadia_Thread* thread,
    char* buffer,
    int size,
    Status status,
    int capacity
  )
{
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    free(buffer);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_String* result = NULL;
  if (size > 0 && size <= capacity && (status == XLookupChars || status == XLookupBoth)) {
    result = Arcadia_Visuals_TextInputPayload_create(thread, buffer, (Arcadia_SizeValue)size);
  }
  Arcadia_Thread_popJumpTarget(thread);
  free(buffer);
  return result;
}

Arcadia_String*
Arcadia_GLX_TextInput_lookup
  (
    Arcadia_Thread* thread,
    XIC context,
    XKeyPressedEvent* event,
    Arcadia_GLX_TextInput_LookupFunction* lookup
  )
{
  char local[64];
  KeySym symbol = NoSymbol;
  Status status = XLookupNone;
  int size = lookup(context, event, local, sizeof(local), &symbol, &status);
  if (status != XBufferOverflow) {
    if (size > 0 && size <= (int)sizeof(local) && (status == XLookupChars || status == XLookupBoth)) {
      return Arcadia_Visuals_TextInputPayload_create(thread, local, (Arcadia_SizeValue)size);
    }
    return NULL;
  }
  int capacity = (int)sizeof(local);
  while (status == XBufferOverflow && size > capacity) {
    capacity = size;
    char* buffer = malloc((size_t)capacity);
    if (!buffer) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
      Arcadia_Thread_jump(thread);
    }
    size = lookup(context, event, buffer, capacity, &symbol, &status);
    if (status != XBufferOverflow) {
      return consumeBuffer(thread, buffer, size, status, capacity);
    }
    free(buffer);
  }
  return NULL;
}
