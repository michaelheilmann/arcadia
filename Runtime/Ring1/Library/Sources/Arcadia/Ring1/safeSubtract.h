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

#if !defined(ARCADIA_RING1_SAFESUBTRACT_H_INCLUDED)
#define ARCADIA_RING1_SAFESUBTRACT_H_INCLUDED

#if !defined(ARCADIA_RING1_MODULE)
  #error("do not include directly, include `Arcadia/Ring1/Include.h` instead")
#endif

#include "Arcadia/Ring1/Boolean.h"

#include "Arcadia/Ring1/Integer16.h"
#include "Arcadia/Ring1/Integer32.h"
#include "Arcadia/Ring1/Integer64.h"
#include "Arcadia/Ring1/Integer8.h"

#include "Arcadia/Ring1/Natural16.h"
#include "Arcadia/Ring1/Natural32.h"
#include "Arcadia/Ring1/Natural64.h"
#include "Arcadia/Ring1/Natural8.h"

#include "Arcadia/Ring1/Process.h"

#include "Arcadia/Ring1/Size.h"

// Checked operations require a non-null result pointer. Return True and write
// the result if representable; otherwise return False and leave it unchanged.
static inline Arcadia_BooleanValue
Arcadia_safeSubtractInteger8Value
  (
    Arcadia_Integer8Value a,
    Arcadia_Integer8Value b,
    Arcadia_Integer8Value* result
  )
{
  if ((b > 0 && a < Arcadia_Integer8Value_Minimum + b) ||
      (b < 0 && a > Arcadia_Integer8Value_Maximum + b)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer8Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractInteger16Value
  (
    Arcadia_Integer16Value a,
    Arcadia_Integer16Value b,
    Arcadia_Integer16Value* result
  )
{
  if ((b > 0 && a < Arcadia_Integer16Value_Minimum + b) ||
      (b < 0 && a > Arcadia_Integer16Value_Maximum + b)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer16Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractInteger32Value
  (
    Arcadia_Integer32Value a,
    Arcadia_Integer32Value b,
    Arcadia_Integer32Value* result
  )
{
  if ((b > 0 && a < Arcadia_Integer32Value_Minimum + b) ||
      (b < 0 && a > Arcadia_Integer32Value_Maximum + b)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer32Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractInteger64Value
  (
    Arcadia_Integer64Value a,
    Arcadia_Integer64Value b,
    Arcadia_Integer64Value* result
  )
{
  if ((b > 0 && a < Arcadia_Integer64Value_Minimum + b) ||
      (b < 0 && a > Arcadia_Integer64Value_Maximum + b)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer64Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractNatural8Value
  (
    Arcadia_Natural8Value a,
    Arcadia_Natural8Value b,
    Arcadia_Natural8Value* result
  )
{
  if (a < b) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural8Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractNatural16Value
  (
    Arcadia_Natural16Value a,
    Arcadia_Natural16Value b,
    Arcadia_Natural16Value* result
  )
{
  if (a < b) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural16Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractNatural32Value
  (
    Arcadia_Natural32Value a,
    Arcadia_Natural32Value b,
    Arcadia_Natural32Value* result
  )
{
  if (a < b) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural32Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractNatural64Value
  (
    Arcadia_Natural64Value a,
    Arcadia_Natural64Value b,
    Arcadia_Natural64Value* result
  )
{
  if (a < b) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural64Value)(a - b);
  return Arcadia_BooleanValue_True;
}

static inline Arcadia_BooleanValue
Arcadia_safeSubtractSizeValue
  (
    Arcadia_SizeValue a,
    Arcadia_SizeValue b,
    Arcadia_SizeValue* result
  )
{
  if (a < b) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_SizeValue)(a - b);
  return Arcadia_BooleanValue_True;
}

#endif // ARCADIA_RING1_SAFESUBTRACT_H_INCLUDED
