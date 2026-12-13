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

#include "Arcadia/Testing/Include.h"

#include <stdlib.h>
#include <string.h>

#include "Arcadia/Ring1/Include.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/DecimalString.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/Additive.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/And.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/Multiplicative.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/Or.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/PowersOf.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/QuotientRemainder.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/Relational.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/SetInteger.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/Shift.h"
#include "Arcadia.Ring1.Tests.BigIntegerTests/TwosComplement.h"

static void
expectScalarConversionFailure
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* value,
    Arcadia_BooleanValue signedResult
  )
{
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (Arcadia_JumpTarget_save(&target)) {
    if (signedResult) Arcadia_BigInteger_toInteger64(thread, value);
    else Arcadia_BigInteger_toNatural64(thread, value);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ConversionFailed, status);
  }
}

static void
testScalarConversionSafety
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* value = Arcadia_BigInteger_create(thread);
  Arcadia_BooleanValue truncated = true;
  // Canonical zero has no readable limbs, including immediately after create.
  Arcadia_Tests_assertEqualSize(thread, 0, value->numberOfLimps);
  Arcadia_Tests_assertEqualNatural64(thread, 0, Arcadia_BigInteger_toNatural64(thread, value));
  Arcadia_Tests_assertEqualInteger64(thread, 0, Arcadia_BigInteger_toInteger64(thread, value));
  Arcadia_Tests_assertEqualNatural64(thread, 0, Arcadia_BigInteger_toNatural64WithTruncation(thread, value, &truncated));
  Arcadia_Tests_assertFalse(thread, truncated);
  Arcadia_BigInteger_setNatural64(thread, value, UINT64_MAX);
  Arcadia_Tests_assertEqualNatural64(thread, UINT64_MAX, Arcadia_BigInteger_toNatural64(thread, value));
  expectScalarConversionFailure(thread, value, true);
  Arcadia_BigInteger_setInteger64(thread, value, INT64_MIN);
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isNegative(thread, value));
  Arcadia_Tests_assertEqualSize(thread, 2, value->numberOfLimps);
  Arcadia_Tests_assertEqualInteger64(thread, INT64_MIN, Arcadia_BigInteger_toInteger64(thread, value));
  expectScalarConversionFailure(thread, value, false);
  Arcadia_BigInteger_setInteger64(thread, value, INT64_MAX);
  Arcadia_Tests_assertEqualInteger64(thread, INT64_MAX, Arcadia_BigInteger_toInteger64(thread, value));
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, value, 64);
  expectScalarConversionFailure(thread, value, true);
  expectScalarConversionFailure(thread, value, false);
  Arcadia_Tests_assertEqualNatural64(thread, UINT64_C(4294967296), Arcadia_BigInteger_toNatural64WithTruncation(thread, value, &truncated));
  Arcadia_Tests_assertTrue(thread, truncated);
  Arcadia_BigInteger_setZero(thread, value);
  Arcadia_Tests_assertEqualNatural64(thread, 0, Arcadia_BigInteger_toNatural64(thread, value));
  Arcadia_Tests_assertEqualInteger64(thread, 0, Arcadia_BigInteger_toInteger64(thread, value));
}

static int
runScalarConversionSafety
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testScalarConversionSafety) ? EXIT_SUCCESS : EXIT_FAILURE;
}

// Regression.
static void
testZeroInitialization
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* x = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setInteger8(thread, x, Arcadia_Natural8Value_Literal(0));
}

// Regression.
static void
testDecimalToInteger64
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Integer64Value u = Arcadia_Integer64Value_Literal(9007199254740992);
  Arcadia_Tests_assertTrue(thread, u <= Arcadia_Natural64Value_Maximum);
  Arcadia_Tests_assertTrue(thread, u <= Arcadia_Integer64Value_Maximum);
  Arcadia_BigInteger* bigInteger = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_fromDecimalString(thread, bigInteger, u8"9007199254740992", sizeof(u8"9007199254740992") - 1);
  Arcadia_Integer64Value v = Arcadia_BigInteger_toInteger64(thread, bigInteger);
  Arcadia_Tests_assertTrue(thread, u == v);
}

// Regression.
static void
testDecimalToNatural64
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural64Value u = Arcadia_Natural64Value_Literal(9007199254740992);
  Arcadia_Tests_assertTrue(thread, u <= Arcadia_Natural64Value_Maximum);
  Arcadia_Tests_assertTrue(thread, u <= Arcadia_Integer64Value_Maximum);
  Arcadia_BigInteger* bigInteger = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_fromDecimalString(thread, bigInteger, u8"9007199254740992", sizeof(u8"9007199254740992") - 1);
  Arcadia_Natural64Value v = Arcadia_BigInteger_toNatural64(thread, bigInteger);
  Arcadia_Tests_assertTrue(thread, u == v);
}

// Regression.
static void
testDecimalToNatural64WithTruncation
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural64Value u = Arcadia_Natural64Value_Literal(9007199254740992);
  Arcadia_Tests_assertTrue(thread, u <= Arcadia_Natural64Value_Maximum);
  Arcadia_Tests_assertTrue(thread, u <= Arcadia_Integer64Value_Maximum);
  Arcadia_BigInteger* bigInteger = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_fromDecimalString(thread, bigInteger, u8"9007199254740992", sizeof(u8"9007199254740992") - 1);
  Arcadia_BooleanValue w;
  Arcadia_Natural64Value v = Arcadia_BigInteger_toNatural64WithTruncation(thread, bigInteger, &w);
  Arcadia_Tests_assertTrue(thread, !w && u == v);
}

// Regression.
static void
testMultiplyInteger8
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* a = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setInteger8(thread, a, 3);
  Arcadia_BigInteger_multiplyInteger8(thread, a, 10);
  Arcadia_Natural64Value v = Arcadia_BigInteger_toNatural64(thread, a);
  Arcadia_Tests_assertTrue(thread, v == 30);
}

// Regression.
static void
testAddInteger8
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* a = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setInteger8(thread, a, 3);
  Arcadia_BigInteger_addInteger8(thread, a, 27);
  Arcadia_Natural64Value v = Arcadia_BigInteger_toNatural64(thread, a);
  Arcadia_Tests_assertTrue(thread, v == 30);
}

// Regression.
static void
testAddThenMultiply
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* a = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_addInteger8(thread, a, 3);
  Arcadia_BigInteger_multiplyInteger8(thread, a, 10);
  Arcadia_Natural64Value v = Arcadia_BigInteger_toNatural64(thread, a);
  Arcadia_Tests_assertTrue(thread, v == 30);
}

// Regression.
static void
testDecimalAccumulation
  (
    Arcadia_Thread* thread
  )
{
  char const* p = "9007199254740992";
  Arcadia_SizeValue n = strlen(p);
  Arcadia_BigInteger* p10 = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, p10, 10);
  Arcadia_BigInteger* v = Arcadia_BigInteger_create(thread);

  Arcadia_Natural64Value u1 = Arcadia_RuntimeUTF8String_toNatural64(thread, Arcadia_RuntimeUTF8String_create(thread, p, n));
  Arcadia_Natural64Value u2 = 0;
  for (Arcadia_SizeValue i = 0; i < n; ++i) {
    Arcadia_Natural8Value digit = ((Arcadia_Natural64Value)p[i]) - '0';
    u2 *= 10;
    u2 += digit;
    Arcadia_BigInteger_multiply(thread, v, p10);
    Arcadia_BigInteger_addNatural64(thread, v, digit);
  }
  Arcadia_Tests_assertTrue(thread, u1 == u2);
  Arcadia_Tests_assertTrue(thread, u1 == Arcadia_BigInteger_toNatural64(thread, v));
  Arcadia_BigInteger_toStdoutDebug(thread, v);
}

// Regression.
static void
testLargePowerOfTen
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* v = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, v, 1);
  Arcadia_BigInteger* p10 = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setPowerOfTenNatural16(thread, p10, 309);
  Arcadia_BigInteger_multiply(thread, v, p10);
  Arcadia_BigInteger_toStdoutDebug(thread, v);
}

// Regression. Natural8.Maximum == 1 << Natural8.NumberOfbits - 1.
// @todo: Add this to the subtraction test suite.
static void
testNatural8Maximum
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* v = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, v, Arcadia_Natural8Value_Maximum);
  Arcadia_BigInteger* w = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, w, Arcadia_Natural64Value_Literal(1));
  Arcadia_BigInteger_shiftLeftNatural8(thread, w, Arcadia_Natural8Value_NumberOfBits);
  Arcadia_BigInteger_subtractInteger8(thread, w, Arcadia_Integer8Value_Literal(1));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualTo(thread, v, w));
}

// Regression. Natural16.Maximum == 1 << Natural16.NumberOfbits - 1.
// @todo: Add this to the subtraction test suite.
static void
testNatural16Maximum
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* v = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural16(thread, v, Arcadia_Natural16Value_Maximum);
  Arcadia_BigInteger* w = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, w, Arcadia_Natural64Value_Literal(1));
  Arcadia_BigInteger_shiftLeftNatural8(thread, w, Arcadia_Natural16Value_NumberOfBits);
  Arcadia_BigInteger_subtractInteger8(thread, w, Arcadia_Integer8Value_Literal(1));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualTo(thread, v, w));
}

// Regression. Natural32.Maximum == 1 << Natural32.NumberOfbits - 1.
// @todo: Add this to the subtraction test suite.
static void
testNatural32Maximum
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* v = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural32(thread, v, Arcadia_Natural32Value_Maximum);
  Arcadia_BigInteger* w = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, w, Arcadia_Natural64Value_Literal(1));
  Arcadia_BigInteger_shiftLeftNatural8(thread, w, Arcadia_Natural32Value_NumberOfBits);
  Arcadia_BigInteger_subtractInteger8(thread, w, Arcadia_Integer8Value_Literal(1));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualTo(thread, v, w));
}

// Regression. Natural64.Maximum == 1 << Natural64.NumberOBits - 1.
// @todo: Add this to the subtraction test suite.
static void
testNatural64Maximum
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* v = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural64(thread, v, Arcadia_Natural64Value_Maximum);
  Arcadia_BigInteger* w = Arcadia_BigInteger_create(thread);
  Arcadia_BigInteger_setNatural8(thread, w, Arcadia_Natural64Value_Literal(1));
  Arcadia_BigInteger_shiftLeftNatural8(thread, w, Arcadia_Natural64Value_NumberOfBits);
  Arcadia_BigInteger_subtractInteger8(thread, w, Arcadia_Integer8Value_Literal(1));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualTo(thread, v, w));
}

// TODO: Subsume this under an a tool called environment compatibility tester.
static void
checkTwosComplementIntegers
  (
    Arcadia_Thread* thread
  )
{
  {
    // Every implicit conversion as if by assignment is allowed. (https://en.cppreference.com/w/c/language/cast.html)
    // If the target type can represent the value, the value is unchanged. (https://en.cppreference.com/w/c/language/conversion.html)
    int8_t x;
    uint8_t z;
    x = 0;
    z = (uint8_t)x;
    Arcadia_Tests_assertTrue(thread, z == 0);
  }
  {
    // Every implicit conversion as if by assignment is allowed. (https://en.cppreference.com/w/c/language/cast.html)
    // If the target type can represent the value, the value is unchanged. (https://en.cppreference.com/w/c/language/conversion.html)
    int8_t x;
    uint8_t z;
    x = INT8_MAX;
    z = (uint8_t)x;
    Arcadia_Tests_assertTrue(thread, z == 127);
  }
  {
    // Every implicit conversion as if by assignment is allowed.* (https://en.cppreference.com/w/c/language/cast.html)
    // If the target type is unsigned, the value 2^b, where b is the number of value bits in the target type, is
    // repeatedly subtracted or added to the source value until the result fits in the target type.
    // (https://en.cppreference.com/w/c/language/conversion.html)
    int8_t x;
    uint8_t z;
    x = INT8_MIN;
    z = (uint8_t)x;
    Arcadia_Tests_assertTrue(thread, z == (x + UINT8_MAX + 1));
  }
  {
    // Every implicit conversion as if by assignment is allowed.* (https://en.cppreference.com/w/c/language/cast.html)
    // If the target type is unsigned, the value 2^b, where b is the number of value bits in the target type, is
    // repeatedly subtracted or added to the source value until the result fits in the target type.
    // (https://en.cppreference.com/w/c/language/conversion.html)
    int8_t x;
    uint8_t z;
    x = INT8_MIN + 3;
    z = (uint8_t)x;
    Arcadia_Tests_assertTrue(thread, z == (x + UINT8_MAX + 1));
  }
}

static int
runNativeTwosComplement
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&checkTwosComplementIntegers) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runZeroInitialization
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testZeroInitialization) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDecimalToInteger64
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDecimalToInteger64) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDecimalToNatural64
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDecimalToNatural64) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDecimalToNatural64WithTruncation
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDecimalToNatural64WithTruncation) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runMultiplyInteger8
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMultiplyInteger8) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runAddInteger8
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testAddInteger8) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runAddThenMultiply
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testAddThenMultiply) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDecimalAccumulation
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDecimalAccumulation) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runLargePowerOfTen
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testLargePowerOfTen) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural8Maximum
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNatural8Maximum) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural16Maximum
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNatural16Maximum) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural32Maximum
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNatural32Maximum) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural64Maximum
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNatural64Maximum) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDecimalStringOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_decimalStringOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runSetIntegerOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_setIntegerOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runAdditiveOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_additiveOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runAndOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_andOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runMultiplicativeOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_multiplicativeOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runOrOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_orOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runPowersOfOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_powersOfOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runQuotientRemainderOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_quotientRemainderOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runRelationalOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_relationalOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runShiftOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_shiftOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTwosComplementOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_BigInteger_twosComplementOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testValueHash
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_BigInteger* a = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, a);
  Arcadia_BigInteger* b = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, b);
  Arcadia_Value x = Arcadia_Value_makeBigIntegerValue(a);
  Arcadia_Value y = Arcadia_Value_makeBigIntegerValue(b);
  Arcadia_Tests_assertTrue(thread, a != b);
  Arcadia_Integer64Value signedValues[] = { 0, 1, -1, 42, -42, INT64_MIN, INT64_MAX };
  for (size_t i = 0; i < sizeof(signedValues) / sizeof(signedValues[0]); ++i) {
    Arcadia_BigInteger_setInteger64(thread, a, signedValues[i]);
    Arcadia_BigInteger_setInteger64(thread, b, signedValues[i]);
    Arcadia_Value scalar = Arcadia_Value_makeInteger64Value(signedValues[i]);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &x, &y));
    Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &scalar), Arcadia_Value_getHash(thread, &x));
    Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &x), Arcadia_Value_getHash(thread, &y));
    Arcadia_Tests_assertEqualInteger64(thread, signedValues[i], Arcadia_BigInteger_toInteger64(thread, a));
  }
  Arcadia_BigInteger_setNatural64(thread, a, UINT64_MAX);
  Arcadia_BigInteger_setNatural64(thread, b, UINT64_MAX);
  Arcadia_Value scalar = Arcadia_Value_makeNatural64Value(UINT64_MAX);
  Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &scalar), Arcadia_Value_getHash(thread, &x));
  Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &x), Arcadia_Value_getHash(thread, &y));

  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, a, 96);
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, b, 96);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &x, &y));
  Arcadia_SizeValue hash = Arcadia_Value_getHash(thread, &x);
  Arcadia_Tests_assertEqualSize(thread, hash, Arcadia_Value_getHash(thread, &y));
  Arcadia_BigInteger_addNatural64(thread, b, 1);
  Arcadia_Tests_assertTrue(thread, hash != Arcadia_Value_getHash(thread, &y));
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, b, 97);
  Arcadia_Tests_assertTrue(thread, hash != Arcadia_Value_getHash(thread, &y));
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, b, 96);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &x, &y));
  Arcadia_Tests_assertEqualSize(thread, hash, Arcadia_Value_getHash(thread, &x));
  Arcadia_Tests_assertEqualSize(thread, base + 2, Arcadia_ValueStack_getSize(thread));
  Arcadia_ValueStack_popValues(thread, 2);
}

static int
runValueHash
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testValueHash) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
checkMixedIntegerPair
  (
    Arcadia_Thread* thread,
    Arcadia_Value* a,
    Arcadia_Value* b,
    Arcadia_BooleanValue equal
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, a, b) == equal);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isNotEqualTo(thread, a, b) == !equal);
  Arcadia_TypeDescriptor_Operations const* operations = Arcadia_TypeDescriptor_getOperations(Arcadia_Value_getTypeDescriptor(thread, a));
  Arcadia_ValueStack_pushValue(thread, a);
  Arcadia_ValueStack_pushValue(thread, b);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  operations->isNotEqualTo(thread);
  Arcadia_Tests_assertEqualSize(thread, base + 1, Arcadia_ValueStack_getSize(thread));
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getBooleanValue(thread, 0) == !equal);
  Arcadia_ValueStack_popValues(thread, 1);
  if (equal) {
    Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, a), Arcadia_Value_getHash(thread, b));
  }
  Arcadia_Tests_assertEqualSize(thread, base, Arcadia_ValueStack_getSize(thread));
}

static void
testFixedIntegerEquality
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_BigInteger* big = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, big);
  Arcadia_Value value = Arcadia_Value_makeBigIntegerValue(big);
  Arcadia_Value peers[] = {
    Arcadia_Value_makeInteger8Value(42),
    Arcadia_Value_makeInteger16Value(42),
    Arcadia_Value_makeInteger32Value(42),
    Arcadia_Value_makeInteger64Value(42),
    Arcadia_Value_makeNatural8Value(42),
    Arcadia_Value_makeNatural16Value(42),
    Arcadia_Value_makeNatural32Value(42),
    Arcadia_Value_makeNatural64Value(42),
    Arcadia_Value_makeSizeValue(42),
  };
  Arcadia_BigInteger_setNatural64(thread, big, 42);
  for (size_t i = 0; i < sizeof(peers) / sizeof(peers[0]); ++i) {
    checkMixedIntegerPair(thread, &value, &peers[i], true);
    checkMixedIntegerPair(thread, &peers[i], &value, true);
  }
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToInteger8(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToInteger8(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToInteger8(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToInteger16(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToInteger16(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToInteger16(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToInteger32(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToInteger32(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToInteger32(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToInteger64(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToInteger64(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToInteger64(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToNatural8(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToNatural8(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToNatural8(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToNatural16(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToNatural16(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToNatural16(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToNatural32(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToNatural32(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToNatural32(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToNatural64(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToNatural64(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToNatural64(thread, big, 43));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToSize(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, !Arcadia_BigInteger_notEqualToSize(thread, big, 42));
  Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToSize(thread, big, 43));
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, big, 100);
  for (size_t i = 0; i < sizeof(peers) / sizeof(peers[0]); ++i) {
    checkMixedIntegerPair(thread, &value, &peers[i], false);
    checkMixedIntegerPair(thread, &peers[i], &value, false);
  }
  Arcadia_Value signedCases[] = {
    Arcadia_Value_makeInteger8Value(0),
    Arcadia_Value_makeInteger8Value(-1),
    Arcadia_Value_makeInteger8Value(INT8_MIN),
    Arcadia_Value_makeInteger8Value(INT8_MAX),
    Arcadia_Value_makeInteger16Value(0),
    Arcadia_Value_makeInteger16Value(-1),
    Arcadia_Value_makeInteger16Value(INT16_MIN),
    Arcadia_Value_makeInteger16Value(INT16_MAX),
    Arcadia_Value_makeInteger32Value(0),
    Arcadia_Value_makeInteger32Value(-1),
    Arcadia_Value_makeInteger32Value(INT32_MIN),
    Arcadia_Value_makeInteger32Value(INT32_MAX),
    Arcadia_Value_makeInteger64Value(0),
    Arcadia_Value_makeInteger64Value(-1),
    Arcadia_Value_makeInteger64Value(INT64_MIN),
    Arcadia_Value_makeInteger64Value(INT64_MAX),
  };
  for (size_t i = 0; i < sizeof(signedCases) / sizeof(signedCases[0]); ++i) {
    Arcadia_Integer64Value scalar;
    switch (Arcadia_Value_getTag(&signedCases[i])) {
      case Arcadia_ValueTag_Integer8: scalar = Arcadia_Value_getInteger8Value(&signedCases[i]); break;
      case Arcadia_ValueTag_Integer16: scalar = Arcadia_Value_getInteger16Value(&signedCases[i]); break;
      case Arcadia_ValueTag_Integer32: scalar = Arcadia_Value_getInteger32Value(&signedCases[i]); break;
      case Arcadia_ValueTag_Integer64: scalar = Arcadia_Value_getInteger64Value(&signedCases[i]); break;
      default: scalar = 0; break;
    }
    Arcadia_BigInteger_setInteger64(thread, big, scalar);
    checkMixedIntegerPair(thread, &value, &signedCases[i], true);
    checkMixedIntegerPair(thread, &signedCases[i], &value, true);
    Arcadia_Tests_assertEqualInteger64(thread, scalar, Arcadia_BigInteger_toInteger64(thread, big));
  }
  Arcadia_Value unsignedCases[] = {
    Arcadia_Value_makeNatural8Value(0),
    Arcadia_Value_makeNatural8Value(UINT8_MAX),
    Arcadia_Value_makeNatural16Value(0),
    Arcadia_Value_makeNatural16Value(UINT16_MAX),
    Arcadia_Value_makeNatural32Value(0),
    Arcadia_Value_makeNatural32Value(UINT32_MAX),
    Arcadia_Value_makeNatural64Value(0),
    Arcadia_Value_makeNatural64Value(UINT64_MAX),
    Arcadia_Value_makeSizeValue(0),
    Arcadia_Value_makeSizeValue(SIZE_MAX),
  };
  for (size_t i = 0; i < sizeof(unsignedCases) / sizeof(unsignedCases[0]); ++i) {
    Arcadia_Natural64Value scalar;
    switch (Arcadia_Value_getTag(&unsignedCases[i])) {
      case Arcadia_ValueTag_Natural8: scalar = Arcadia_Value_getNatural8Value(&unsignedCases[i]); break;
      case Arcadia_ValueTag_Natural16: scalar = Arcadia_Value_getNatural16Value(&unsignedCases[i]); break;
      case Arcadia_ValueTag_Natural32: scalar = Arcadia_Value_getNatural32Value(&unsignedCases[i]); break;
      case Arcadia_ValueTag_Natural64: scalar = Arcadia_Value_getNatural64Value(&unsignedCases[i]); break;
      case Arcadia_ValueTag_Size: scalar = Arcadia_Value_getSizeValue(&unsignedCases[i]); break;
      default: scalar = 0; break;
    }
    Arcadia_BigInteger_setNatural64(thread, big, scalar);
    checkMixedIntegerPair(thread, &value, &unsignedCases[i], true);
    checkMixedIntegerPair(thread, &unsignedCases[i], &value, true);
    Arcadia_Tests_assertEqualNatural64(thread, scalar, Arcadia_BigInteger_toNatural64(thread, big));
  }
  Arcadia_Value maximum = Arcadia_Value_makeNatural64Value(UINT64_MAX);
  Arcadia_Value minusOne = Arcadia_Value_makeInteger64Value(-1);
  Arcadia_BigInteger_setInteger64(thread, big, -1);
  checkMixedIntegerPair(thread, &value, &maximum, false);
  checkMixedIntegerPair(thread, &maximum, &value, false);
  Arcadia_BigInteger_setNatural64(thread, big, UINT64_MAX);
  checkMixedIntegerPair(thread, &value, &minusOne, false);
  checkMixedIntegerPair(thread, &minusOne, &value, false);
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, big, 64);
  checkMixedIntegerPair(thread, &value, &maximum, false);
  checkMixedIntegerPair(thread, &maximum, &value, false);
  Arcadia_Tests_assertEqualSize(thread, base + 1, Arcadia_ValueStack_getSize(thread));
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runFixedIntegerEquality
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testFixedIntegerEquality) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static Arcadia_Value
mixedReal32FromBits
  (
    Arcadia_Natural32Value bits
  )
{
  Arcadia_Value value = Arcadia_Value_makeReal32Value(0);
  memcpy(&value.real32Value, &bits, sizeof(bits));
  return value;
}

static Arcadia_Value
mixedReal64FromBits
  (
    Arcadia_Natural64Value bits
  )
{
  Arcadia_Value value = Arcadia_Value_makeReal64Value(0);
  memcpy(&value.real64Value, &bits, sizeof(bits));
  return value;
}

static void
checkBigRealPair
  (
    Arcadia_Thread* thread,
    Arcadia_Value* big,
    Arcadia_Value real,
    Arcadia_BooleanValue equal
  )
{
  checkMixedIntegerPair(thread, big, &real, equal);
  checkMixedIntegerPair(thread, &real, big, equal);
  Arcadia_BigInteger* self = Arcadia_Value_getBigIntegerValue(big);
  if (Arcadia_Value_isReal32Value(&real)) {
    Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToReal32(thread, self, real.real32Value) == equal);
    Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToReal32(thread, self, real.real32Value) == !equal);
  } else {
    Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_isEqualToReal64(thread, self, real.real64Value) == equal);
    Arcadia_Tests_assertTrue(thread, Arcadia_BigInteger_notEqualToReal64(thread, self, real.real64Value) == !equal);
  }
}

static void
testRealEquality
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_BigInteger* big = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, big);
  Arcadia_Value value = Arcadia_Value_makeBigIntegerValue(big);
  Arcadia_BigInteger_setNatural64(thread, big, 0);
  checkBigRealPair(thread, &value, mixedReal32FromBits(UINT32_C(0x80000000)), true);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x8000000000000000)), true);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal32Value(0.0f), true);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal64Value(0.0), true);
  checkBigRealPair(thread, &value, mixedReal32FromBits(UINT32_C(1)), false);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(1)), false);
  Arcadia_BigInteger_setInteger64(thread, big, -42);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal32Value(-42.0f), true);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal64Value(-42.0), true);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal64Value(-42.5), false);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal32Value(42.0f), false);
  Arcadia_BigInteger_setNatural64(thread, big, 42);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal32Value(42.0f), true);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal64Value(42.0), true);
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal32Value(42.5f), false);
  checkBigRealPair(thread, &value, mixedReal32FromBits(UINT32_C(0x7f800001)), false);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0xfff8000000000001)), false);
  checkBigRealPair(thread, &value, mixedReal32FromBits(UINT32_C(0xff800000)), false);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x7ff0000000000000)), false);
  Arcadia_BigInteger_setNatural64(thread, big, UINT64_C(9007199254740993));
  checkBigRealPair(thread, &value, Arcadia_Value_makeReal64Value(9007199254740992.0), false);
  Arcadia_BigInteger_setNatural64(thread, big, UINT64_MAX);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x43f0000000000000)), false);

  // Independent powers of two cover every exponent, including limp boundaries.
  for (Arcadia_Natural16Value exponent = 0; exponent <= 1023; ++exponent) {
    Arcadia_BigInteger_setPowerOfTwoNatural16(thread, big, exponent);
    Arcadia_Natural64Value bits = ((Arcadia_Natural64Value)exponent + 1023) << 52;
    checkBigRealPair(thread, &value, mixedReal64FromBits(bits), true);
    if (exponent <= 127) {
      Arcadia_Natural32Value bits32 = ((Arcadia_Natural32Value)exponent + 127) << 23;
      checkBigRealPair(thread, &value, mixedReal32FromBits(bits32), true);
    }
    if (exponent >= 64) {
      checkBigRealPair(thread, &value, mixedReal64FromBits(bits | UINT64_C(1)), false);
      Arcadia_BigInteger_addNatural64(thread, big, 1);
      checkBigRealPair(thread, &value, mixedReal64FromBits(bits), false);
    }
  }
  Arcadia_BigInteger_setPowerOfTwoNatural16(thread, big, 100);
  Arcadia_BigInteger_multiplyInteger8(thread, big, -1);
  checkBigRealPair(thread, &value, mixedReal32FromBits(UINT32_C(0xf1800000)), true);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0xc630000000000000)), true);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x4630000000000000)), false);

  // Nontrivial significands spanning multiple limps, including the maximum finite reals.
  Arcadia_BigInteger_setNatural64(thread, big, UINT64_C(0x00ffffff));
  Arcadia_BigInteger_shiftLeftNatural16(thread, big, 104);
  checkBigRealPair(thread, &value, mixedReal32FromBits(UINT32_C(0x7f7fffff)), true);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x47efffffe0000000)), true);
  Arcadia_BigInteger_setNatural64(thread, big, UINT64_C(0x001fffffffffffff));
  Arcadia_BigInteger_shiftLeftNatural16(thread, big, 971);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x7fefffffffffffff)), true);
  Arcadia_BigInteger_addNatural64(thread, big, 1);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x7fefffffffffffff)), false);
  Arcadia_BigInteger_setPowerOfTwoNatural16(thread, big, 1024);
  checkBigRealPair(thread, &value, mixedReal64FromBits(UINT64_C(0x7fefffffffffffff)), false);
  Arcadia_Tests_assertEqualSize(thread, base + 1, Arcadia_ValueStack_getSize(thread));
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runRealEquality
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testRealEquality) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "NativeTwosComplement", &runNativeTwosComplement },
    { "ZeroInitialization", &runZeroInitialization },
    { "ScalarConversionSafety", &runScalarConversionSafety },
    { "ValueHash", &runValueHash },
    { "FixedIntegerEquality", &runFixedIntegerEquality },
    { "RealEquality", &runRealEquality },
    { "DecimalToInteger64", &runDecimalToInteger64 },
    { "DecimalToNatural64", &runDecimalToNatural64 },
    { "DecimalToNatural64WithTruncation", &runDecimalToNatural64WithTruncation },
    { "MultiplyInteger8", &runMultiplyInteger8 },
    { "AddInteger8", &runAddInteger8 },
    { "AddThenMultiply", &runAddThenMultiply },
    { "DecimalAccumulation", &runDecimalAccumulation },
    { "LargePowerOfTen", &runLargePowerOfTen },
    { "Natural8Maximum", &runNatural8Maximum },
    { "Natural16Maximum", &runNatural16Maximum },
    { "Natural32Maximum", &runNatural32Maximum },
    { "Natural64Maximum", &runNatural64Maximum },
    { "DecimalStringOperations", &runDecimalStringOperations },
    { "SetIntegerOperations", &runSetIntegerOperations },
    { "AdditiveOperations", &runAdditiveOperations },
    { "AndOperations", &runAndOperations },
    { "MultiplicativeOperations", &runMultiplicativeOperations },
    { "OrOperations", &runOrOperations },
    { "PowersOfOperations", &runPowersOfOperations },
    { "QuotientRemainderOperations", &runQuotientRemainderOperations },
    { "RelationalOperations", &runRelationalOperations },
    { "ShiftOperations", &runShiftOperations },
    { "TwosComplementOperations", &runTwosComplementOperations },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
