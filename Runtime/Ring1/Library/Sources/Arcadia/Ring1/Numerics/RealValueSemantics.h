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

#if !defined(ARCADIA_RING1_NUMERICS_REALVALUESEMANTICS_H_INCLUDED)
#define ARCADIA_RING1_NUMERICS_REALVALUESEMANTICS_H_INCLUDED

#if !defined(ARCADIA_RING1_MODULE)
  #error("do not include directly, include the Ring1 aggregate header instead")
#endif

#include "Arcadia/Ring1/Include.h"

static inline Arcadia_BooleanValue
_Arcadia_real32IsNaN
  (
    Arcadia_Natural32Value bits
  )
{
  return (bits & Arcadia_Real32Value_ExponentBitsMask) == Arcadia_Real32Value_ExponentBitsMask
      && (bits & Arcadia_Real32Value_SignificandBitsMask) != 0;
}

static inline Arcadia_BooleanValue
_Arcadia_real64IsNaN
  (
    Arcadia_Natural64Value bits
  )
{
  return (bits & Arcadia_Real64Value_ExponentBitsMask) == Arcadia_Real64Value_ExponentBitsMask
      && (bits & Arcadia_Real64Value_SignificandBitsMask) != 0;
}

static inline Arcadia_Natural64Value
_Arcadia_real32CanonicalBits
  (
    Arcadia_Thread* thread,
    Arcadia_Real32Value value
  )
{
  Arcadia_Natural32Value bits = Arcadia_Real32Value_getBits(thread, value);
  if (_Arcadia_real32IsNaN(bits)) {
    return UINT64_C(0x7ff8000000000000);
  }
  if (!(bits & ~Arcadia_Real32Value_SignBitsMask)) {
    return 0;
  }
  return Arcadia_Real64Value_getBits(thread, (Arcadia_Real64Value)value);
}

static inline Arcadia_Natural64Value
_Arcadia_real64CanonicalBits
  (
    Arcadia_Thread* thread,
    Arcadia_Real64Value value
  )
{
  Arcadia_Natural64Value bits = Arcadia_Real64Value_getBits(thread, value);
  if (_Arcadia_real64IsNaN(bits)) {
    return UINT64_C(0x7ff8000000000000);
  }
  return (bits & ~Arcadia_Real64Value_SignBitsMask) ? bits : 0;
}

static inline Arcadia_BooleanValue
_Arcadia_real32Equal
  (
    Arcadia_Thread* thread,
    Arcadia_Real32Value x,
    Arcadia_Real32Value y
  )
{
  Arcadia_Natural32Value a = Arcadia_Real32Value_getBits(thread, x);
  Arcadia_Natural32Value b = Arcadia_Real32Value_getBits(thread, y);
  if (_Arcadia_real32IsNaN(a)) {
    return _Arcadia_real32IsNaN(b);
  }
  if (_Arcadia_real32IsNaN(b)) {
    return Arcadia_BooleanValue_False;
  }
  return x == y;
}

static inline Arcadia_BooleanValue
_Arcadia_real64Equal
  (
    Arcadia_Thread* thread,
    Arcadia_Real64Value x,
    Arcadia_Real64Value y
  )
{
  Arcadia_Natural64Value a = Arcadia_Real64Value_getBits(thread, x);
  Arcadia_Natural64Value b = Arcadia_Real64Value_getBits(thread, y);
  if (_Arcadia_real64IsNaN(a)) {
    return _Arcadia_real64IsNaN(b);
  }
  if (_Arcadia_real64IsNaN(b)) {
    return Arcadia_BooleanValue_False;
  }
  return x == y;
}

static inline Arcadia_SizeValue
_Arcadia_realHash
  (
    Arcadia_Natural64Value bits
  )
{
  if (!bits) {
    return 0;
  }
  int exponent = (int)((bits & Arcadia_Real64Value_ExponentBitsMask) >> Arcadia_Real64Value_ExponentBitsShift)
               - Arcadia_Real64Value_ExponentBias;
  // Integral magnitudes below 2^64 use the same unsigned narrowing as scalar integer hashes.
  // Shifts are bounded by the exponent checks; no out-of-range floating-to-integer cast.
  if (exponent >= 0 && exponent < 64) {
    Arcadia_Natural64Value significand = (bits & Arcadia_Real64Value_SignificandBitsMask) | (UINT64_C(1) << 52);
    Arcadia_Natural64Value magnitude;
    if (exponent >= 52) {
      magnitude = significand << (exponent - 52);
    } else {
      int shift = 52 - exponent;
      if (significand & ((UINT64_C(1) << shift) - 1)) {
        goto mix;
      }
      magnitude = significand >> shift;
    }
    Arcadia_SizeValue hash = (Arcadia_SizeValue)magnitude;
    return bits & Arcadia_Real64Value_SignBitsMask ? (Arcadia_SizeValue)0 - hash : hash;
  }
mix:
  // MurmurHash3 64-bit finalizer; fold both halves on 32-bit targets.
  bits ^= bits >> 33;
  bits *= UINT64_C(0xff51afd7ed558ccd);
  bits ^= bits >> 33;
  bits *= UINT64_C(0xc4ceb9fe1a85ec53);
  bits ^= bits >> 33;
  if (sizeof(Arcadia_SizeValue) == 4) {
    bits ^= bits >> 32;
  }
  return (Arcadia_SizeValue)bits;
}

#endif // ARCADIA_RING1_NUMERICS_REALVALUESEMANTICS_H_INCLUDED
