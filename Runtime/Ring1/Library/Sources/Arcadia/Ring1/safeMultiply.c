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
#include "Arcadia/Ring1/safeMultiply.h"

void
Arcadia_safeMultiplyFullInteger8Value
  (
    Arcadia_Integer8Value multiplier,
    Arcadia_Integer8Value multiplicand,
    Arcadia_Integer8Value* productHigh,
    Arcadia_Natural8Value* productLow
  )
{
  Arcadia_Natural8Value hi, lo;
  Arcadia_safeMultiplyFullNatural8Value((Arcadia_Natural8Value)multiplier, (Arcadia_Natural8Value)multiplicand, &hi, &lo);
  if (multiplier < 0) {
    hi = (Arcadia_Natural8Value)(hi - (Arcadia_Natural8Value)multiplicand);
  }
  if (multiplicand < 0) {
    hi = (Arcadia_Natural8Value)(hi - (Arcadia_Natural8Value)multiplier);
  }
  if (productHigh) {
    *productHigh = (Arcadia_Integer8Value)hi;
  }
  if (productLow) {
    *productLow = lo;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyInteger8Value
  (
    Arcadia_Integer8Value multiplier,
    Arcadia_Integer8Value multiplicand,
    Arcadia_Integer8Value* result
  )
{
  Arcadia_Integer8Value hi;
  Arcadia_Natural8Value lo;
  Arcadia_safeMultiplyFullInteger8Value(multiplier, multiplicand, &hi, &lo);
  if (hi != (lo > (Arcadia_Natural8Value)Arcadia_Integer8Value_Maximum ? -1 : 0)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer8Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullInteger16Value
  (
    Arcadia_Integer16Value multiplier,
    Arcadia_Integer16Value multiplicand,
    Arcadia_Integer16Value* productHigh,
    Arcadia_Natural16Value* productLow
  )
{
  Arcadia_Natural16Value hi, lo;
  Arcadia_safeMultiplyFullNatural16Value((Arcadia_Natural16Value)multiplier, (Arcadia_Natural16Value)multiplicand, &hi, &lo);
  if (multiplier < 0) {
    hi = (Arcadia_Natural16Value)(hi - (Arcadia_Natural16Value)multiplicand);
  }
  if (multiplicand < 0) {
    hi = (Arcadia_Natural16Value)(hi - (Arcadia_Natural16Value)multiplier);
  }
  if (productHigh) {
    *productHigh = (Arcadia_Integer16Value)hi;
  }
  if (productLow) {
    *productLow = lo;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyInteger16Value
  (
    Arcadia_Integer16Value multiplier,
    Arcadia_Integer16Value multiplicand,
    Arcadia_Integer16Value* result
  )
{
  Arcadia_Integer16Value hi;
  Arcadia_Natural16Value lo;
  Arcadia_safeMultiplyFullInteger16Value(multiplier, multiplicand, &hi, &lo);
  if (hi != (lo > (Arcadia_Natural16Value)Arcadia_Integer16Value_Maximum ? -1 : 0)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer16Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullInteger32Value
  (
    Arcadia_Integer32Value multiplier,
    Arcadia_Integer32Value multiplicand,
    Arcadia_Integer32Value* productHigh,
    Arcadia_Natural32Value* productLow
  )
{
  Arcadia_Natural32Value hi, lo;
  Arcadia_safeMultiplyFullNatural32Value((Arcadia_Natural32Value)multiplier, (Arcadia_Natural32Value)multiplicand, &hi, &lo);
  if (multiplier < 0) {
    hi = (Arcadia_Natural32Value)(hi - (Arcadia_Natural32Value)multiplicand);
  }
  if (multiplicand < 0) {
    hi = (Arcadia_Natural32Value)(hi - (Arcadia_Natural32Value)multiplier);
  }
  if (productHigh) {
    *productHigh = (Arcadia_Integer32Value)hi;
  }
  if (productLow) {
    *productLow = lo;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyInteger32Value
  (
    Arcadia_Integer32Value multiplier,
    Arcadia_Integer32Value multiplicand,
    Arcadia_Integer32Value* result
  )
{
  Arcadia_Integer32Value hi;
  Arcadia_Natural32Value lo;
  Arcadia_safeMultiplyFullInteger32Value(multiplier, multiplicand, &hi, &lo);
  if (hi != (lo > (Arcadia_Natural32Value)Arcadia_Integer32Value_Maximum ? -1 : 0)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer32Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullInteger64Value
  (
    Arcadia_Integer64Value multiplier,
    Arcadia_Integer64Value multiplicand,
    Arcadia_Integer64Value* productHigh,
    Arcadia_Natural64Value* productLow
  )
{
  Arcadia_Natural64Value hi, lo;
  Arcadia_safeMultiplyFullNatural64Value((Arcadia_Natural64Value)multiplier, (Arcadia_Natural64Value)multiplicand, &hi, &lo);
  if (multiplier < 0) {
    hi = (Arcadia_Natural64Value)(hi - (Arcadia_Natural64Value)multiplicand);
  }
  if (multiplicand < 0) {
    hi = (Arcadia_Natural64Value)(hi - (Arcadia_Natural64Value)multiplier);
  }
  if (productHigh) {
    *productHigh = (Arcadia_Integer64Value)hi;
  }
  if (productLow) {
    *productLow = lo;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyInteger64Value
  (
    Arcadia_Integer64Value multiplier,
    Arcadia_Integer64Value multiplicand,
    Arcadia_Integer64Value* result
  )
{
  Arcadia_Integer64Value hi;
  Arcadia_Natural64Value lo;
  Arcadia_safeMultiplyFullInteger64Value(multiplier, multiplicand, &hi, &lo);
  if (hi != (lo > (Arcadia_Natural64Value)Arcadia_Integer64Value_Maximum ? -1 : 0)) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Integer64Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullNatural8Value
  (
    Arcadia_Natural8Value multiplier,
    Arcadia_Natural8Value multiplicand,
    Arcadia_Natural8Value* productHigh,
    Arcadia_Natural8Value* productLow
  )
{
  Arcadia_Natural16Value product = (Arcadia_Natural16Value)multiplier * (Arcadia_Natural16Value)multiplicand;
  if (productHigh) {
    *productHigh = (Arcadia_Natural8Value)(product >> 8);
  }
  if (productLow) {
    *productLow = (Arcadia_Natural8Value)product;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyNatural8Value
  (
    Arcadia_Natural8Value multiplier,
    Arcadia_Natural8Value multiplicand,
    Arcadia_Natural8Value* result
  )
{
  Arcadia_Natural8Value hi;
  Arcadia_Natural8Value lo;
  Arcadia_safeMultiplyFullNatural8Value(multiplier, multiplicand, &hi, &lo);
  if (hi != 0) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural8Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullNatural16Value
  (
    Arcadia_Natural16Value multiplier,
    Arcadia_Natural16Value multiplicand,
    Arcadia_Natural16Value* productHigh,
    Arcadia_Natural16Value* productLow
  )
{
  Arcadia_Natural32Value product = (Arcadia_Natural32Value)multiplier * (Arcadia_Natural32Value)multiplicand;
  if (productHigh) {
    *productHigh = (Arcadia_Natural16Value)(product >> 16);
  }
  if (productLow) {
    *productLow = (Arcadia_Natural16Value)product;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyNatural16Value
  (
    Arcadia_Natural16Value multiplier,
    Arcadia_Natural16Value multiplicand,
    Arcadia_Natural16Value* result
  )
{
  Arcadia_Natural16Value hi;
  Arcadia_Natural16Value lo;
  Arcadia_safeMultiplyFullNatural16Value(multiplier, multiplicand, &hi, &lo);
  if (hi != 0) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural16Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullNatural32Value
  (
    Arcadia_Natural32Value multiplier,
    Arcadia_Natural32Value multiplicand,
    Arcadia_Natural32Value* productHigh,
    Arcadia_Natural32Value* productLow
  )
{
  Arcadia_Natural64Value product = (Arcadia_Natural64Value)multiplier * (Arcadia_Natural64Value)multiplicand;
  if (productHigh) {
    *productHigh = (Arcadia_Natural32Value)(product >> 32);
  }
  if (productLow) {
    *productLow = (Arcadia_Natural32Value)product;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplyNatural32Value
  (
    Arcadia_Natural32Value multiplier,
    Arcadia_Natural32Value multiplicand,
    Arcadia_Natural32Value* result
  )
{
  Arcadia_Natural32Value hi;
  Arcadia_Natural32Value lo;
  Arcadia_safeMultiplyFullNatural32Value(multiplier, multiplicand, &hi, &lo);
  if (hi != 0) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural32Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullNatural64Value
  (
    Arcadia_Natural64Value multiplier,
    Arcadia_Natural64Value multiplicand,
    Arcadia_Natural64Value* productHigh,
    Arcadia_Natural64Value* productLow
  )
{
  Arcadia_Natural64Value a = multiplier >> 32;
  Arcadia_Natural64Value b = multiplier & 0xffffffff;
  Arcadia_Natural64Value c = multiplicand >> 32;
  Arcadia_Natural64Value d = multiplicand & 0xffffffff;

  // Compute the partial products.
  // The products cannot overflow:
  // a, b, c, d are all smaller than or equal to 2^32-1 and hence a product of two of these has the maximal value of (2^32-1)^2 = 2^64 - 2^33 + 1 which is strictly smaller than 2^64 - 1.
  Arcadia_Natural64Value ac = a * c;
  Arcadia_Natural64Value ad = a * d;
  Arcadia_Natural64Value bc = b * c;
  Arcadia_Natural64Value bd = b * d;

  // Compute the middle part.
  Arcadia_Natural64Value mi = ad + bc; // CAN overflow. However, it's bitwise value is proper.
  Arcadia_Natural64Value miCarry = mi < ad ? 1 : 0;

  // Compute the low part.
  Arcadia_Natural64Value lo = bd + (mi << 32); // CAN overflow. However, it's bitwise value is proper.
  Arcadia_Natural64Value loCarry = lo < bd ? 1 : 0;

  // Compute the high part.
  Arcadia_Natural64Value hi = ac + (mi >> 32) + (miCarry << 32) + loCarry;

  if (productHigh) {
    *productHigh = hi;
  }
  if (productLow) {
    *productLow = lo;
  }

}

Arcadia_BooleanValue
Arcadia_safeMultiplyNatural64Value
  (
    Arcadia_Natural64Value multiplier,
    Arcadia_Natural64Value multiplicand,
    Arcadia_Natural64Value* result
  )
{
  Arcadia_Natural64Value hi;
  Arcadia_Natural64Value lo;
  Arcadia_safeMultiplyFullNatural64Value(multiplier, multiplicand, &hi, &lo);
  if (hi != 0) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_Natural64Value)lo;
  return Arcadia_BooleanValue_True;
}

void
Arcadia_safeMultiplyFullSizeValue
  (
    Arcadia_SizeValue multiplier,
    Arcadia_SizeValue multiplicand,
    Arcadia_SizeValue* productHigh,
    Arcadia_SizeValue* productLow
  )
{
  Arcadia_Natural64Value hi, lo;
  Arcadia_safeMultiplyFullNatural64Value(multiplier, multiplicand, &hi, &lo);
  if (productHigh) {
    *productHigh = (Arcadia_SizeValue)(Arcadia_SizeValue_NumberOfBits == 64 ? hi : lo >> 32);
  }
  if (productLow) {
    *productLow = (Arcadia_SizeValue)lo;
  }
}

Arcadia_BooleanValue
Arcadia_safeMultiplySizeValue
  (
    Arcadia_SizeValue multiplier,
    Arcadia_SizeValue multiplicand,
    Arcadia_SizeValue* result
  )
{
  Arcadia_SizeValue hi;
  Arcadia_SizeValue lo;
  Arcadia_safeMultiplyFullSizeValue(multiplier, multiplicand, &hi, &lo);
  if (hi != 0) {
    return Arcadia_BooleanValue_False;
  }
  *result = (Arcadia_SizeValue)lo;
  return Arcadia_BooleanValue_True;
}

