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
#include "Arcadia.Ring1.Tests.RealTypes/realTypes.h"

static int
runReal32
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_RealTypes_real32) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runReal64
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Ring1_Tests_RealTypes_real64) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static Arcadia_Value
real32FromBits
  (
    Arcadia_Natural32Value bits
  )
{
  Arcadia_Value value = Arcadia_Value_makeReal32Value(0);
  memcpy(&value.real32Value, &bits, sizeof(bits));
  return value;
}

static Arcadia_Value
real64FromBits
  (
    Arcadia_Natural64Value bits
  )
{
  Arcadia_Value value = Arcadia_Value_makeReal64Value(0);
  memcpy(&value.real64Value, &bits, sizeof(bits));
  return value;
}

static void
checkRealPair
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
testRealValueSemantics
  (
    Arcadia_Thread* thread
  )
{
  // Group numbers are independent expected equivalence classes.
  struct {
    Arcadia_Value value;
    int group;
  } cases[] = {
    { real32FromBits(UINT32_C(0x00000000)), 0 },
    { real32FromBits(UINT32_C(0x80000000)), 0 },
    { real64FromBits(UINT64_C(0x0000000000000000)), 0 },
    { real64FromBits(UINT64_C(0x8000000000000000)), 0 },
    { Arcadia_Value_makeReal32Value(1.5f), 1 },
    { Arcadia_Value_makeReal64Value(1.5), 1 },
    { Arcadia_Value_makeReal32Value(-1.5f), 2 },
    { Arcadia_Value_makeReal64Value(-1.5), 2 },
    { real32FromBits(UINT32_C(0x7f800000)), 3 },
    { real64FromBits(UINT64_C(0x7ff0000000000000)), 3 },
    { real32FromBits(UINT32_C(0xff800000)), 4 },
    { real64FromBits(UINT64_C(0xfff0000000000000)), 4 },
    { real32FromBits(UINT32_C(0x7fc00001)), 5 },
    { real32FromBits(UINT32_C(0xff800001)), 5 },
    { real64FromBits(UINT64_C(0x7ff8000000000001)), 5 },
    { real64FromBits(UINT64_C(0xfff0000000000001)), 5 },
    { real64FromBits(UINT64_C(0x7ff0000000000002)), 5 },
    { real32FromBits(UINT32_C(0x00000001)), 6 },
    { real64FromBits(UINT64_C(0x36a0000000000000)), 6 },
    { real64FromBits(UINT64_C(0x0000000000000001)), 7 },
    { Arcadia_Value_makeReal32Value(42.0f), 8 },
    { Arcadia_Value_makeReal64Value(42.0), 8 },
    { Arcadia_Value_makeReal32Value(-42.0f), 9 },
    { Arcadia_Value_makeReal64Value(-42.0), 9 },
    { Arcadia_Value_makeReal32Value(16777216.0f), 10 },
    { Arcadia_Value_makeReal64Value(16777216.0), 10 },
    { Arcadia_Value_makeReal64Value(16777217.0), 11 },
    { Arcadia_Value_makeReal64Value(18446744073709551616.0), 12 },
    { Arcadia_Value_makeReal32Value(18446744073709551616.0f), 12 },
    { Arcadia_Value_makeReal64Value(4294967295.0), 13 },
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
    for (size_t j = 0; j < sizeof(cases) / sizeof(cases[0]); ++j) {
      checkRealPair(thread, &cases[i].value, &cases[j].value, cases[i].group == cases[j].group);
    }
  }
  Arcadia_Value integers[] = {
    Arcadia_Value_makeInteger8Value(42),
    Arcadia_Value_makeInteger16Value(42),
    Arcadia_Value_makeInteger32Value(42),
    Arcadia_Value_makeNatural8Value(42),
    Arcadia_Value_makeNatural16Value(42),
    Arcadia_Value_makeNatural32Value(42),
  };
  for (size_t i = 0; i < sizeof(integers) / sizeof(integers[0]); ++i) {
    checkRealPair(thread, &cases[20].value, &integers[i], true);
    checkRealPair(thread, &cases[21].value, &integers[i], true);
    checkRealPair(thread, &cases[13].value, &integers[i], false);
  }
  Arcadia_Value negative = Arcadia_Value_makeInteger32Value(-42);
  checkRealPair(thread, &cases[22].value, &negative, true);
  checkRealPair(thread, &cases[23].value, &negative, true);
  Arcadia_Value rounded = Arcadia_Value_makeInteger32Value(16777217);
  checkRealPair(thread, &cases[24].value, &rounded, false);
  Arcadia_Value maximum = Arcadia_Value_makeNatural32Value(UINT32_MAX);
  checkRealPair(thread, &cases[29].value, &maximum, true);
  Arcadia_Tests_assertEqualSize(thread, 0, Arcadia_Value_getHash(thread, &cases[0].value));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getHash(thread, &cases[4].value) != Arcadia_Value_getHash(thread, &cases[6].value));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getHash(thread, &cases[8].value) != Arcadia_Value_getHash(thread, &cases[10].value));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getHash(thread, &cases[8].value) != Arcadia_Value_getHash(thread, &cases[12].value));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getHash(thread, &cases[10].value) != Arcadia_Value_getHash(thread, &cases[12].value));
  Arcadia_Tests_assertEqualNatural64(thread, UINT32_C(0xff800001), Arcadia_Real32Value_getBits(thread, cases[13].value.real32Value));
  Arcadia_Tests_assertEqualNatural64(thread, UINT64_C(0xfff0000000000001), Arcadia_Real64Value_getBits(thread, cases[15].value.real64Value));
}

static int
runRealValueSemantics
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testRealValueSemantics) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testIntegerRealEquality
  (
    Arcadia_Thread* thread
  )
{
  // All nine integer types against both real types, in both operand directions.
  Arcadia_Value integers[] = {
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
  Arcadia_Value reals[] = {
    Arcadia_Value_makeReal32Value(42.0f),
    Arcadia_Value_makeReal64Value(42.0),
    Arcadia_Value_makeReal32Value(42.5f),
    Arcadia_Value_makeReal64Value(42.5),
    real32FromBits(UINT32_C(0xff800001)),
    real64FromBits(UINT64_C(0x7ff0000000000001)),
    real32FromBits(UINT32_C(0x7f800000)),
    real64FromBits(UINT64_C(0xfff0000000000000)),
    real32FromBits(UINT32_C(0x00000001)),
    real64FromBits(UINT64_C(0x0000000000000001)),
  };
  for (size_t i = 0; i < sizeof(integers) / sizeof(integers[0]); ++i) {
    for (size_t j = 0; j < sizeof(reals) / sizeof(reals[0]); ++j) {
      checkRealPair(thread, &integers[i], &reals[j], j < 2);
      checkRealPair(thread, &reals[j], &integers[i], j < 2);
    }
  }
  struct {
    Arcadia_Value integer;
    Arcadia_Value real;
    Arcadia_BooleanValue equal;
  } boundaries[] = {
    { Arcadia_Value_makeInteger8Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeInteger8Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeInteger16Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeInteger16Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeInteger32Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeInteger32Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeInteger64Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeInteger64Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeNatural8Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeNatural8Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeNatural16Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeNatural16Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeNatural32Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeNatural32Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeNatural64Value(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeNatural64Value(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeSizeValue(0), real32FromBits(UINT32_C(0x80000000)), true },
    { Arcadia_Value_makeSizeValue(0), real64FromBits(UINT64_C(0x8000000000000000)), true },
    { Arcadia_Value_makeInteger32Value(16777216), Arcadia_Value_makeReal32Value(16777216.0f), true },
    { Arcadia_Value_makeInteger32Value(16777217), Arcadia_Value_makeReal32Value(16777216.0f), false },
    { Arcadia_Value_makeNatural32Value(UINT32_MAX), Arcadia_Value_makeReal64Value(4294967295.0), true },
    { Arcadia_Value_makeNatural32Value(UINT32_MAX), Arcadia_Value_makeReal32Value(4294967296.0f), false },
    { Arcadia_Value_makeInteger64Value(INT64_C(9007199254740992)), Arcadia_Value_makeReal64Value(9007199254740992.0), true },
    { Arcadia_Value_makeInteger64Value(INT64_C(9007199254740993)), Arcadia_Value_makeReal64Value(9007199254740992.0), false },
    { Arcadia_Value_makeInteger64Value(INT64_MIN), Arcadia_Value_makeReal64Value(-9223372036854775808.0), true },
    { Arcadia_Value_makeInteger64Value(INT64_MIN), Arcadia_Value_makeReal32Value(-9223372036854775808.0f), true },
    { Arcadia_Value_makeInteger64Value(INT64_MAX), Arcadia_Value_makeReal64Value(9223372036854775808.0), false },
    { Arcadia_Value_makeNatural64Value(UINT64_C(1) << 63), Arcadia_Value_makeReal64Value(9223372036854775808.0), true },
    { Arcadia_Value_makeNatural64Value(UINT64_C(1) << 63), Arcadia_Value_makeReal64Value(-9223372036854775808.0), false },
    { Arcadia_Value_makeNatural64Value(UINT64_MAX), Arcadia_Value_makeReal64Value(18446744073709551616.0), false },
    { Arcadia_Value_makeNatural64Value(UINT64_MAX - UINT64_C(2047)), real64FromBits(UINT64_C(0x43efffffffffffff)), true },
    { Arcadia_Value_makeNatural64Value(UINT64_MAX), real64FromBits(UINT64_C(0x43efffffffffffff)), false },
    { Arcadia_Value_makeInteger64Value(-42), Arcadia_Value_makeReal32Value(-42.0f), true },
    { Arcadia_Value_makeInteger64Value(-42), Arcadia_Value_makeReal64Value(-42.5), false },
    { Arcadia_Value_makeNatural64Value(42), Arcadia_Value_makeReal64Value(-42.0), false },
    { Arcadia_Value_makeNatural64Value(0), Arcadia_Value_makeReal64Value(18446744073709551616.0), false },
    { Arcadia_Value_makeSizeValue(SIZE_MAX), Arcadia_Value_makeReal64Value(18446744073709551616.0), false },
#if SIZE_MAX == UINT32_MAX
    { Arcadia_Value_makeSizeValue(SIZE_MAX), Arcadia_Value_makeReal64Value(4294967295.0), true },
    { Arcadia_Value_makeSizeValue(SIZE_MAX), Arcadia_Value_makeReal64Value(4294967296.0), false },
#else
    { Arcadia_Value_makeSizeValue((Arcadia_SizeValue)(UINT64_MAX - UINT64_C(2047))), real64FromBits(UINT64_C(0x43efffffffffffff)), true },
    { Arcadia_Value_makeSizeValue(SIZE_MAX), real64FromBits(UINT64_C(0x43efffffffffffff)), false },
#endif
  };
  for (size_t i = 0; i < sizeof(boundaries) / sizeof(boundaries[0]); ++i) {
    checkRealPair(thread, &boundaries[i].integer, &boundaries[i].real, boundaries[i].equal);
    checkRealPair(thread, &boundaries[i].real, &boundaries[i].integer, boundaries[i].equal);
  }
}

static int
runIntegerRealEquality
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testIntegerRealEquality) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "Real32", &runReal32 },
    { "Real64", &runReal64 },
    { "RealValueSemantics", &runRealValueSemantics },
    { "IntegerRealEquality", &runIntegerRealEquality },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
