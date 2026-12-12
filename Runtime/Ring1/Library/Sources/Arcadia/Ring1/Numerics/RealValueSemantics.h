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

// Extract an exact finite integer with magnitude below 2^64 from canonical binary64 bits.
// Negative zero has already been canonicalized. No floating-to-integer cast is needed.
static inline Arcadia_BooleanValue
_Arcadia_realTryExtractIntegerMagnitude
  (
    Arcadia_Natural64Value bits,
    Arcadia_BooleanValue* negative,
    Arcadia_Natural64Value* magnitude
  )
{
  if (!bits) {
    *negative = Arcadia_BooleanValue_False;
    *magnitude = 0;
    return Arcadia_BooleanValue_True;
  }
  int exponent = (int)((bits & Arcadia_Real64Value_ExponentBitsMask) >> Arcadia_Real64Value_ExponentBitsShift)
               - Arcadia_Real64Value_ExponentBias;
  if (exponent < 0 || exponent >= 64) {
    return Arcadia_BooleanValue_False;
  }
  Arcadia_Natural64Value significand = (bits & Arcadia_Real64Value_SignificandBitsMask) | (UINT64_C(1) << 52);
  if (exponent >= 52) {
    *magnitude = significand << (exponent - 52);
  } else {
    int shift = 52 - exponent;
    if (significand & ((UINT64_C(1) << shift) - 1)) {
      return Arcadia_BooleanValue_False;
    }
    *magnitude = significand >> shift;
  }
  *negative = (bits & Arcadia_Real64Value_SignBitsMask) != 0;
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
_Arcadia_realBitsEqualInteger
  (
    Arcadia_Natural64Value bits,
    Arcadia_BooleanValue negative,
    Arcadia_Natural64Value magnitude
  )
{
  Arcadia_BooleanValue realNegative;
  Arcadia_Natural64Value realMagnitude;
  return _Arcadia_realTryExtractIntegerMagnitude(bits, &realNegative, &realMagnitude)
      && negative == realNegative && magnitude == realMagnitude;
}

static inline Arcadia_BooleanValue
_Arcadia_realBitsEqualSignedInteger
  (
    Arcadia_Natural64Value bits,
    Arcadia_Integer64Value integer
  )
{
  // Unsigned subtraction avoids overflow for INT64_MIN.
  Arcadia_Natural64Value magnitude = (Arcadia_Natural64Value)integer;
  if (integer < 0) {
    magnitude = (Arcadia_Natural64Value)0 - magnitude;
  }
  return _Arcadia_realBitsEqualInteger(bits, integer < 0, magnitude);
}

static inline Arcadia_BooleanValue
_Arcadia_real32EqualInteger
  (
    Arcadia_Thread* thread,
    Arcadia_Real32Value real,
    Arcadia_Value const* integer
  )
{
  if (_Arcadia_real32IsNaN(Arcadia_Real32Value_getBits(thread, real))) {
    return Arcadia_BooleanValue_False;
  }
  switch (Arcadia_Value_getTag(integer)) {
    case Arcadia_ValueTag_Integer8: return (Arcadia_Real32Value)real == (Arcadia_Real32Value)Arcadia_Value_getInteger8Value(integer);
    case Arcadia_ValueTag_Integer16: return (Arcadia_Real32Value)real == (Arcadia_Real32Value)Arcadia_Value_getInteger16Value(integer);
    case Arcadia_ValueTag_Integer32: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getInteger32Value(integer);
    case Arcadia_ValueTag_Natural8: return (Arcadia_Real32Value)real == (Arcadia_Real32Value)Arcadia_Value_getNatural8Value(integer);
    case Arcadia_ValueTag_Natural16: return (Arcadia_Real32Value)real == (Arcadia_Real32Value)Arcadia_Value_getNatural16Value(integer);
    case Arcadia_ValueTag_Natural32: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getNatural32Value(integer);
    case Arcadia_ValueTag_Integer64:
      return _Arcadia_realBitsEqualSignedInteger(_Arcadia_real32CanonicalBits(thread, real), Arcadia_Value_getInteger64Value(integer));
    case Arcadia_ValueTag_Natural64:
      return _Arcadia_realBitsEqualInteger(_Arcadia_real32CanonicalBits(thread, real), Arcadia_BooleanValue_False, Arcadia_Value_getNatural64Value(integer));
    case Arcadia_ValueTag_Size:
      if (sizeof(Arcadia_SizeValue) <= 4) {
        return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getSizeValue(integer);
      }
      return _Arcadia_realBitsEqualInteger(_Arcadia_real32CanonicalBits(thread, real), Arcadia_BooleanValue_False, Arcadia_Value_getSizeValue(integer));
    default: return Arcadia_BooleanValue_False;
  }
}

static inline Arcadia_BooleanValue
_Arcadia_real64EqualInteger
  (
    Arcadia_Thread* thread,
    Arcadia_Real64Value real,
    Arcadia_Value const* integer
  )
{
  if (_Arcadia_real64IsNaN(Arcadia_Real64Value_getBits(thread, real))) {
    return Arcadia_BooleanValue_False;
  }
  switch (Arcadia_Value_getTag(integer)) {
    case Arcadia_ValueTag_Integer8: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getInteger8Value(integer);
    case Arcadia_ValueTag_Integer16: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getInteger16Value(integer);
    case Arcadia_ValueTag_Integer32: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getInteger32Value(integer);
    case Arcadia_ValueTag_Natural8: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getNatural8Value(integer);
    case Arcadia_ValueTag_Natural16: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getNatural16Value(integer);
    case Arcadia_ValueTag_Natural32: return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getNatural32Value(integer);
    case Arcadia_ValueTag_Integer64:
      return _Arcadia_realBitsEqualSignedInteger(_Arcadia_real64CanonicalBits(thread, real), Arcadia_Value_getInteger64Value(integer));
    case Arcadia_ValueTag_Natural64:
      return _Arcadia_realBitsEqualInteger(_Arcadia_real64CanonicalBits(thread, real), Arcadia_BooleanValue_False, Arcadia_Value_getNatural64Value(integer));
    case Arcadia_ValueTag_Size:
      if (sizeof(Arcadia_SizeValue) <= 4) {
        return (Arcadia_Real64Value)real == (Arcadia_Real64Value)Arcadia_Value_getSizeValue(integer);
      }
      return _Arcadia_realBitsEqualInteger(_Arcadia_real64CanonicalBits(thread, real), Arcadia_BooleanValue_False, Arcadia_Value_getSizeValue(integer));
    default: return Arcadia_BooleanValue_False;
  }
}

static inline Arcadia_SizeValue
_Arcadia_realHash
  (
    Arcadia_Natural64Value bits
  )
{
  Arcadia_BooleanValue negative;
  Arcadia_Natural64Value magnitude;
  if (_Arcadia_realTryExtractIntegerMagnitude(bits, &negative, &magnitude)) {
    Arcadia_SizeValue hash = (Arcadia_SizeValue)magnitude;
    return negative ? (Arcadia_SizeValue)0 - hash : hash;
  }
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
