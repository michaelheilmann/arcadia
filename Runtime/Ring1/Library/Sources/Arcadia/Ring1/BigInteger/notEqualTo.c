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

#define ARCADIA_RING1_MODULE (1)
#include "Arcadia/Ring1/BigInteger/notEqualTo.h"

#include "Arcadia/Ring1/Include.h"

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualTo
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_BigInteger* other
  )
{ return Arcadia_Integer8Value_Literal(0) != Arcadia_BigInteger_compareTo(thread, self, other); }

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer16Value other
  )
{
  return !Arcadia_BigInteger_isEqualToInteger16(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer32Value other
  )
{
  return !Arcadia_BigInteger_isEqualToInteger32(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer64Value other
  )
{
  return !Arcadia_BigInteger_isEqualToInteger64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer8Value other
  )
{
  return !Arcadia_BigInteger_isEqualToInteger8(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural16Value other
  )
{
  return !Arcadia_BigInteger_isEqualToNatural16(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural32Value other
  )
{
  return !Arcadia_BigInteger_isEqualToNatural32(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural64Value other
  )
{
  return !Arcadia_BigInteger_isEqualToNatural64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural8Value other
  )
{
  return !Arcadia_BigInteger_isEqualToNatural8(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToSize
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_SizeValue other
  )
{
  return !Arcadia_BigInteger_isEqualToNatural64(thread, self, (Arcadia_Natural64Value)other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToReal32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real32Value other
  )
{
  return !Arcadia_BigInteger_isEqualToReal32(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToReal64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real64Value other
  )
{
  return !Arcadia_BigInteger_isEqualToReal64(thread, self, other);
}
