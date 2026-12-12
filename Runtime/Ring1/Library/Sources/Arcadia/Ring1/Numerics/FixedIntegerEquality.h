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

#if !defined(ARCADIA_RING1_NUMERICS_FIXEDINTEGEREQUALITY_H_INCLUDED)
#define ARCADIA_RING1_NUMERICS_FIXEDINTEGEREQUALITY_H_INCLUDED

#if !defined(ARCADIA_RING1_MODULE)
  #error("do not include directly, include \x60Arcadia/Ring1/Include.h\x60 instead")
#endif

#include "Arcadia/Ring1/Value.h"

static inline Arcadia_BooleanValue
_Arcadia_fixedIntegerEqualSigned
  (
    Arcadia_Thread* thread,
    Arcadia_Integer64Value x,
    Arcadia_Value const* y
  )
{
  switch (Arcadia_Value_getTag(y)) {
    case Arcadia_ValueTag_Integer8: return x == Arcadia_Value_getInteger8Value(y);
    case Arcadia_ValueTag_Integer16: return x == Arcadia_Value_getInteger16Value(y);
    case Arcadia_ValueTag_Integer32: return x == Arcadia_Value_getInteger32Value(y);
    case Arcadia_ValueTag_Integer64: return x == Arcadia_Value_getInteger64Value(y);
    case Arcadia_ValueTag_Natural8: return x >= 0 && (Arcadia_Natural64Value)x == Arcadia_Value_getNatural8Value(y);
    case Arcadia_ValueTag_Natural16: return x >= 0 && (Arcadia_Natural64Value)x == Arcadia_Value_getNatural16Value(y);
    case Arcadia_ValueTag_Natural32: return x >= 0 && (Arcadia_Natural64Value)x == Arcadia_Value_getNatural32Value(y);
    case Arcadia_ValueTag_Natural64: return x >= 0 && (Arcadia_Natural64Value)x == Arcadia_Value_getNatural64Value(y);
    case Arcadia_ValueTag_Size: return x >= 0 && (Arcadia_Natural64Value)x == Arcadia_Value_getSizeValue(y);
    case Arcadia_ValueTag_BigInteger: return Arcadia_BigInteger_isEqualToInteger64(thread, Arcadia_Value_getBigIntegerValue(y), x);
    default: return Arcadia_BooleanValue_False;
  }
}

static inline Arcadia_BooleanValue
_Arcadia_fixedIntegerEqualUnsigned
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value x,
    Arcadia_Value const* y
  )
{
  switch (Arcadia_Value_getTag(y)) {
    case Arcadia_ValueTag_Natural8: return x == Arcadia_Value_getNatural8Value(y);
    case Arcadia_ValueTag_Natural16: return x == Arcadia_Value_getNatural16Value(y);
    case Arcadia_ValueTag_Natural32: return x == Arcadia_Value_getNatural32Value(y);
    case Arcadia_ValueTag_Natural64: return x == Arcadia_Value_getNatural64Value(y);
    case Arcadia_ValueTag_Size: return x == Arcadia_Value_getSizeValue(y);
    case Arcadia_ValueTag_Integer8: return Arcadia_Value_getInteger8Value(y) >= 0 && x == (Arcadia_Natural64Value)Arcadia_Value_getInteger8Value(y);
    case Arcadia_ValueTag_Integer16: return Arcadia_Value_getInteger16Value(y) >= 0 && x == (Arcadia_Natural64Value)Arcadia_Value_getInteger16Value(y);
    case Arcadia_ValueTag_Integer32: return Arcadia_Value_getInteger32Value(y) >= 0 && x == (Arcadia_Natural64Value)Arcadia_Value_getInteger32Value(y);
    case Arcadia_ValueTag_Integer64: return Arcadia_Value_getInteger64Value(y) >= 0 && x == (Arcadia_Natural64Value)Arcadia_Value_getInteger64Value(y);
    case Arcadia_ValueTag_BigInteger: return Arcadia_BigInteger_isEqualToNatural64(thread, Arcadia_Value_getBigIntegerValue(y), x);
    default: return Arcadia_BooleanValue_False;
  }
}

#endif // ARCADIA_RING1_NUMERICS_FIXEDINTEGEREQUALITY_H_INCLUDED
