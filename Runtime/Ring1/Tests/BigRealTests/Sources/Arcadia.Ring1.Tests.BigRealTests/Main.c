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
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
// for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "Arcadia/Testing/Include.h"
#include "Arcadia/Ring1/Include.h"
#include <stdlib.h>

static Arcadia_BigReal*
parse
  (
    Arcadia_Thread* thread,
    Arcadia_Natural8Value const* bytes,
    Arcadia_SizeValue numberOfBytes
  )
{
  Arcadia_BigReal* result = Arcadia_BigReal_create(thread);
  Arcadia_BigReal_fromDecimalString(thread, result, bytes, numberOfBytes);
  return result;
}

static void
testCanonical
  (
    Arcadia_Thread* thread,
    Arcadia_Natural8Value const* input,
    Arcadia_SizeValue inputLength,
    Arcadia_Natural8Value const* expected,
    Arcadia_SizeValue expectedLength
  )
{
  Arcadia_BigReal* value = parse(thread, input, inputLength);
  Arcadia_RuntimeUTF8String* received = Arcadia_BigReal_toScientificString(thread, value);
  Arcadia_Tests_assertEqualBytes(thread, expected, expectedLength,
                                received->bytes, received->numberOfBytes);
  Arcadia_BigReal* reparsed = parse(thread, received->bytes, received->numberOfBytes);
  Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, value, reparsed));
}

static void
testInvalid
  (
    Arcadia_Thread* thread,
    Arcadia_Natural8Value const* bytes,
    Arcadia_SizeValue numberOfBytes
  )
{
  Arcadia_BigReal* value = parse(thread, u8"7.5", sizeof(u8"7.5") - 1);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (Arcadia_JumpTarget_save(&target)) {
    Arcadia_BigReal_fromDecimalString(thread, value, bytes, numberOfBytes);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    // A failed reparse must leave the previously parsed value untouched.
    Arcadia_RuntimeUTF8String* retained = Arcadia_BigReal_toScientificString(thread, value);
    Arcadia_Tests_assertEqualBytes(thread, u8"75e-1", sizeof(u8"75e-1") - 1,
                                  retained->bytes, retained->numberOfBytes);
  }
}

static void
testComparison
  (
    Arcadia_Thread* thread,
    Arcadia_Natural8Value const* aBytes,
    Arcadia_SizeValue aLength,
    Arcadia_Natural8Value const* bBytes,
    Arcadia_SizeValue bLength,
    Arcadia_Integer8Value expected
  )
{
  Arcadia_BigReal* a = parse(thread, aBytes, aLength);
  Arcadia_BigReal* b = parse(thread, bBytes, bLength);
  Arcadia_Tests_assertEqualInteger64(thread, expected, Arcadia_BigReal_compareTo(thread, a, b));
  Arcadia_Tests_assertEqualInteger64(thread, -expected, Arcadia_BigReal_compareTo(thread, b, a));
  Arcadia_Tests_assertTrue(thread, (expected < 0) == Arcadia_BigReal_isLowerThan(thread, a, b));
  Arcadia_Tests_assertTrue(thread, (expected <= 0) == Arcadia_BigReal_isLowerThanOrEqualTo(thread, a, b));
  Arcadia_Tests_assertTrue(thread, (expected > 0) == Arcadia_BigReal_isGreaterThan(thread, a, b));
  Arcadia_Tests_assertTrue(thread, (expected >= 0) == Arcadia_BigReal_isGreaterThanOrEqualTo(thread, a, b));
  Arcadia_Tests_assertTrue(thread, (expected == 0) == Arcadia_BigReal_isEqualTo(thread, a, b));
}


static void
testAdditive
  (
    Arcadia_Thread* thread,
    Arcadia_Natural8Value const* aBytes,
    Arcadia_SizeValue aLength,
    Arcadia_Natural8Value const* bBytes,
    Arcadia_SizeValue bLength,
    Arcadia_Natural8Value const* expectedBytes,
    Arcadia_SizeValue expectedLength,
    Arcadia_BooleanValue subtract
  )
{
  Arcadia_BigReal* expected = parse(thread, expectedBytes, expectedLength);
  for (Arcadia_Natural8Value alias = 0; alias < 3; ++alias) {
    Arcadia_BigReal* a = parse(thread, aBytes, aLength);
    Arcadia_BigReal* b = parse(thread, bBytes, bLength);
    Arcadia_BigReal* result = alias == 1 ? a : alias == 2 ? b : Arcadia_BigReal_create(thread);
    if (subtract) {
      Arcadia_BigReal_subtract3(thread, result, a, b);
    } else {
      Arcadia_BigReal_add3(thread, result, a, b);
    }
    Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, expected, result));
    if (alias != 1) {
      Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, a, parse(thread, aBytes, aLength)));
    }
    if (alias != 2) {
      Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, b, parse(thread, bBytes, bLength)));
    }
  }
}

static void
testAdditiveLimit
  (
    Arcadia_Thread* thread,
    Arcadia_BigReal* a,
    Arcadia_BigReal* b,
    Arcadia_BooleanValue subtract
  )
{
  Arcadia_RuntimeUTF8String* before = Arcadia_BigReal_toScientificString(thread, a);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (Arcadia_JumpTarget_save(&target)) {
    if (subtract) {
      Arcadia_BigReal_subtract3(thread, a, a, b);
    } else {
      Arcadia_BigReal_add3(thread, a, a, b);
    }
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_AllocationFailed, status);
    Arcadia_RuntimeUTF8String* after = Arcadia_BigReal_toScientificString(thread, a);
    Arcadia_Tests_assertEqualBytes(thread, before->bytes, before->numberOfBytes,
                                  after->bytes, after->numberOfBytes);
  }
}

static void
testBigRealOperations
  (
    Arcadia_Thread* thread
  )
{
#define Canonical(input, expected) \
  testCanonical(thread, u8##input, sizeof(u8##input) - 1, u8##expected, sizeof(u8##expected) - 1)
  Canonical("0", "0");
  Canonical("-0.000e999", "0");
  Canonical("+01.000", "1");
  Canonical("12.3400", "1234e-2");
  Canonical("-00123.4500e+3", "-12345e1");
  Canonical("1e-100", "1e-100");
  Canonical("1e100", "1e100");
  Canonical("9007199254740993", "9007199254740993");
  Canonical("1e123456789012345678901234567890", "1e123456789012345678901234567890");
#undef Canonical
#define Compare(a, b, expected) \
  testComparison(thread, u8##a, sizeof(u8##a) - 1, u8##b, sizeof(u8##b) - 1, expected)
  // All four DDLS numeric-bound predicates share the exact comparator.
  Compare("0", "-0.0", 0);
  Compare("+01", "1.0e0", 0);
  Compare("0", "0.0001", -1);
  Compare("-0.1", "-0", -1);
  Compare("-3", "10", -1);
  Compare("10.0001", "10", +1);
  Compare("5", "6", -1);
  Compare("9.999", "10", -1);
  Compare("1.0001", "1", +1);
  Compare("9007199254740992", "9007199254740993", -1);
  Compare("1e100", "9e99", +1);
  Compare("1e-100", "1e-99", -1);
  Compare("12e1", "119", +1);
  Compare("12e1", "121", -1);
  Compare("-12e1", "-119", -1);
  Compare("-12e1", "-121", +1);
  Compare("1e123456789012345678901234567890",
          "9e123456789012345678901234567889", +1);
  Compare("1e-123456789012345678901234567890",
          "1e-123456789012345678901234567889", -1);
  Compare("100e10", "1e12", 0);
  Compare("-0e-999999999999999999999999", "0e999999999999999999999999", 0);
#undef Compare

  Arcadia_BigReal* a = parse(thread, u8"9007199254740992", sizeof(u8"9007199254740992") - 1);
  Arcadia_BigReal* b = parse(thread, u8"9007199254740993", sizeof(u8"9007199254740993") - 1);
  Arcadia_Tests_assertFalse(thread, Arcadia_BigReal_isEqualTo(thread, a, b));

  Arcadia_BigReal* x = parse(thread, u8"1.25", sizeof(u8"1.25") - 1);
  Arcadia_BigReal* y = parse(thread, u8"-0.2", sizeof(u8"-0.2") - 1);
  Arcadia_BigReal_multiply3(thread, x, x, y); // Destination may alias an input.
  Arcadia_RuntimeUTF8String* product = Arcadia_BigReal_toScientificString(thread, x);
  Arcadia_Tests_assertEqualBytes(thread, u8"-25e-2", sizeof(u8"-25e-2") - 1,
                                product->bytes, product->numberOfBytes);

  Arcadia_BigReal* zero = parse(thread, u8"0e100", sizeof(u8"0e100") - 1);
  Arcadia_BigReal_multiply3(thread, y, y, zero);
  Arcadia_RuntimeUTF8String* zeroProduct = Arcadia_BigReal_toScientificString(thread, y);
  Arcadia_Tests_assertEqualBytes(thread, u8"0", sizeof(u8"0") - 1,
                                zeroProduct->bytes, zeroProduct->numberOfBytes);


#define Additive(a, b, expected, subtract) \
  testAdditive(thread, u8##a, sizeof(u8##a) - 1, u8##b, sizeof(u8##b) - 1, \
               u8##expected, sizeof(u8##expected) - 1, subtract)
  Additive("1", "0.05", "0.95", true);
  Additive("0.95", "0.05", "0.90", true);
  Additive("0.05", "1", "-0.95", true);
  Additive("0.95", "0.05", "1", false);
  Additive("0.05", "0.95", "1", false);
  Additive("-0.95", "-0.05", "-1", false);
  Additive("-0.95", "0.05", "-1", true);
  Additive("1", "-0.05", "1.05", true);
  Additive("-1", "0.05", "-0.95", false);
  Additive("1.2", "-1.20", "0", false);
  Additive("-1.2", "-1.20", "0", true);
  Additive("99999999999999999999", "1", "1e20", false);
  Additive("1e20", "1", "99999999999999999999", true);
  Additive("1e123456789012345678901", "2e123456789012345678900",
           "12e123456789012345678900", false);
  Additive("1e-123456789012345678900", "2e-123456789012345678901",
           "8e-123456789012345678901", true);
  Additive("0", "1e123456789012345678901", "-1e123456789012345678901", true);
  Additive("1e123456789012345678901", "0", "1e123456789012345678901", false);
  Additive("0", "0", "0", true);
#undef Additive

  Arcadia_BigReal* same = parse(thread, u8"0.5", sizeof(u8"0.5") - 1);
  Arcadia_BigReal_add3(thread, same, same, same);
  Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, same, parse(thread, u8"1", 1)));
  Arcadia_BigReal_subtract3(thread, same, same, same);
  Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, same, parse(thread, u8"0", 1)));

  Arcadia_BigReal* high = parse(thread, u8"1e4097", sizeof(u8"1e4097") - 1);
  Arcadia_BigReal* low = parse(thread, u8"1", 1);
  testAdditiveLimit(thread, high, low, false);
  testAdditiveLimit(thread, low, high, true);
  high = parse(thread, u8"1e123456789012345678901", sizeof(u8"1e123456789012345678901") - 1);
  testAdditiveLimit(thread, high, low, true);

#define Invalid(input) testInvalid(thread, u8##input, sizeof(u8##input) - 1)
  Invalid("");
  Invalid("+");
  Invalid(".");
  Invalid("e2");
  Invalid("1e");
  Invalid("1e+");
  Invalid("1.2.3");
  Invalid("1e2e3");
  Invalid("1a");
#undef Invalid
  testInvalid(thread, NULL, 0);
}


static void
testAlignmentBoundary
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigReal* high = parse(thread, u8"1e4096", sizeof(u8"1e4096") - 1);
  Arcadia_BigReal* low = parse(thread, u8"1", 1);
  Arcadia_BigReal* result = Arcadia_BigReal_create(thread);

  // 10^4096 + 1 consists of two ones separated by 4095 zeroes.
  Arcadia_BigReal_add3(thread, result, high, low);
  Arcadia_RuntimeUTF8String* sum = Arcadia_BigReal_toScientificString(thread, result);
  Arcadia_Tests_assertEqualSize(thread, 4097, sum->numberOfBytes);
  Arcadia_Tests_assertTrue(thread, sum->bytes[0] == '1' && sum->bytes[4096] == '1');
  for (Arcadia_SizeValue i = 1; i < 4096; ++i) {
    Arcadia_Tests_assertTrue(thread, sum->bytes[i] == '0');
  }

  // 10^4096 - 1 consists of 4096 nines.
  Arcadia_BigReal_subtract3(thread, result, high, low);
  Arcadia_RuntimeUTF8String* difference = Arcadia_BigReal_toScientificString(thread, result);
  Arcadia_Tests_assertEqualSize(thread, 4096, difference->numberOfBytes);
  for (Arcadia_SizeValue i = 0; i < 4096; ++i) {
    Arcadia_Tests_assertTrue(thread, difference->bytes[i] == '9');
  }
}

static void
testNullArguments
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigReal* a = parse(thread, u8"1.25", sizeof(u8"1.25") - 1);
  Arcadia_BigReal* b = parse(thread, u8"0.05", sizeof(u8"0.05") - 1);
  Arcadia_BigReal* result = parse(thread, u8"7.5", sizeof(u8"7.5") - 1);
  Arcadia_BigReal* expected = parse(thread, u8"7.5", sizeof(u8"7.5") - 1);
  for (Arcadia_Natural8Value operation = 0; operation < 2; ++operation) {
    for (Arcadia_Natural8Value argument = 0; argument < 3; ++argument) {
      Arcadia_JumpTarget target;
      Arcadia_Thread_pushJumpTarget(thread, &target);
      if (Arcadia_JumpTarget_save(&target)) {
        if (operation) {
          Arcadia_BigReal_subtract3(thread, argument == 0 ? NULL : result,
                                    argument == 1 ? NULL : a, argument == 2 ? NULL : b);
        } else {
          Arcadia_BigReal_add3(thread, argument == 0 ? NULL : result,
                               argument == 1 ? NULL : a, argument == 2 ? NULL : b);
        }
        Arcadia_Thread_popJumpTarget(thread);
        Arcadia_Tests_assertTrue(thread, false);
      } else {
        Arcadia_Status status = Arcadia_Thread_getStatus(thread);
        Arcadia_Thread_popJumpTarget(thread);
        Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
        Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
        Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, result, expected));
        Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, a, parse(thread, u8"1.25", 4)));
        Arcadia_Tests_assertTrue(thread, Arcadia_BigReal_isEqualTo(thread, b, parse(thread, u8"0.05", 4)));
      }
    }
  }
}

static int
runBigRealOperations
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testBigRealOperations) ? EXIT_SUCCESS : EXIT_FAILURE;
}


static int
runAlignmentBoundary
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testAlignmentBoundary) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNullArguments
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNullArguments) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "BigRealOperations", &runBigRealOperations },
    { "AlignmentBoundary", &runAlignmentBoundary },
    { "NullArguments", &runNullArguments },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
