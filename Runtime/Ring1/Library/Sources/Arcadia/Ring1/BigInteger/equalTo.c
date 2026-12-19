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
#include "Arcadia/Ring1/BigInteger/equalTo.h"

#include "Arcadia/Ring1/Include.h"
#include "Arcadia/Ring1/Numerics/RealValueSemantics.h"

// Compare the normalized magnitude without allocating a temporary BigInteger.
static Arcadia_BooleanValue
equalToMagnitude
  (
    Arcadia_BigInteger const* self,
    Arcadia_Integer8Value sign,
    Arcadia_Natural64Value magnitude
  )
{
  if (self->sign != sign) {
    return Arcadia_BooleanValue_False;
  }
  if (self->numberOfLimps > 64 / Arcadia_BigInteger_BitsPerLimp) {
    return Arcadia_BooleanValue_False;
  }
  Arcadia_Natural64Value actual = 0;
  for (Arcadia_SizeValue i = 0; i < self->numberOfLimps; ++i) {
  #if Arcadia_Configuration_BigInteger_LimpOrder == Arcadia_Configuration_BigInteger_LimpOrder_LittleEndian
    actual = (actual << Arcadia_BigInteger_BitsPerLimp) | self->limps[self->numberOfLimps - 1 - i];
  #else
    actual = (actual << Arcadia_BigInteger_BitsPerLimp) | self->limps[i];
  #endif
  }
  return actual == magnitude;
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualTo
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_BigInteger* other
  )
{ return Arcadia_Integer8Value_Literal(0) == Arcadia_BigInteger_compareTo(thread, self, other); }

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer16Value other
  )
{
  return Arcadia_BigInteger_isEqualToInteger64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer32Value other
  )
{
  return Arcadia_BigInteger_isEqualToInteger64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer64Value other
  )
{
  (void)thread;
  Arcadia_Natural64Value magnitude = (Arcadia_Natural64Value)other;
  if (other < 0) {
    magnitude = (Arcadia_Natural64Value)0 - magnitude;
  }
  return equalToMagnitude(self, other < 0 ? -1 : other > 0 ? 1 : 0, magnitude);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer8Value other
  )
{
  return Arcadia_BigInteger_isEqualToInteger64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural16Value other
  )
{
  return Arcadia_BigInteger_isEqualToNatural64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural32Value other
  )
{
  return Arcadia_BigInteger_isEqualToNatural64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural64Value other
  )
{
  (void)thread;
  return equalToMagnitude(self, other ? 1 : 0, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural8Value other
  )
{
  return Arcadia_BigInteger_isEqualToNatural64(thread, self, other);
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToSize
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_SizeValue other
  )
{
  return Arcadia_BigInteger_isEqualToNatural64(thread, self, (Arcadia_Natural64Value)other);
}

static Arcadia_BooleanValue
equalToRealBits
  (
    Arcadia_BigInteger const* self,
    Arcadia_Natural64Value bits
  )
{
  Arcadia_BooleanValue negative;
  Arcadia_Natural64Value magnitude;
  if (_Arcadia_realTryExtractIntegerMagnitude(bits, &negative, &magnitude)) {
    return equalToMagnitude(self, magnitude ? (negative ? -1 : 1) : 0, magnitude);
  }
  _Arcadia_LargeRealInteger integer;
  if (!_Arcadia_realTryExtractLargeInteger(bits, &integer)) {
    return Arcadia_BooleanValue_False;
  }
  if (self->sign != (integer.negative ? -1 : 1) || self->numberOfLimps != integer.count) {
    return Arcadia_BooleanValue_False;
  }
  for (Arcadia_SizeValue i = 0; i < integer.count; ++i) {
  #if Arcadia_Configuration_BigInteger_LimpOrder == Arcadia_Configuration_BigInteger_LimpOrder_LittleEndian
    Arcadia_BigInteger_Limp actual = self->limps[i];
  #else
    Arcadia_BigInteger_Limp actual = self->limps[integer.count - 1 - i];
  #endif
    if (actual != _Arcadia_largeRealIntegerGetLimp(&integer, i)) {
      return Arcadia_BooleanValue_False;
    }
  }
  return Arcadia_BooleanValue_True;
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToReal32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real32Value other
  )
{
  return equalToRealBits(self, _Arcadia_real32CanonicalBits(thread, other));
}

Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToReal64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real64Value other
  )
{
  return equalToRealBits(self, _Arcadia_real64CanonicalBits(thread, other));
}
