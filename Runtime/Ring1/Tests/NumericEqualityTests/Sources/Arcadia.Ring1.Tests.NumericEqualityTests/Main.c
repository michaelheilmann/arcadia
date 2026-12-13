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
#include "Arcadia/Ring1/Include.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

static void
checkPair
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
  Arcadia_TypeDescriptorValue type = Arcadia_Value_getTypeDescriptor(thread, a);
  Arcadia_TypeDescriptor_Operations const* operations = Arcadia_TypeDescriptor_getOperations(type);
  Arcadia_ValueStack_pushValue(thread, a);
  Arcadia_ValueStack_pushValue(thread, b);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  operations->isEqualTo(thread);
  Arcadia_Tests_assertEqualSize(thread, base + 1, Arcadia_ValueStack_getSize(thread));
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getBooleanValue(thread, 0) == equal);
  Arcadia_ValueStack_popValues(thread, 1);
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

static Arcadia_Value
real32Bits
  (
    Arcadia_Natural32Value bits
  )
{
  Arcadia_Value value = Arcadia_Value_makeReal32Value(0);
  memcpy(&value.real32Value, &bits, sizeof(bits));
  return value;
}

static Arcadia_Value
real64Bits
  (
    Arcadia_Natural64Value bits
  )
{
  Arcadia_Value value = Arcadia_Value_makeReal64Value(0);
  memcpy(&value.real64Value, &bits, sizeof(bits));
  return value;
}

static void
testNumericEquality
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_BigInteger* big[6];
  for (size_t i = 0; i < sizeof(big) / sizeof(big[0]); ++i) {
    big[i] = Arcadia_BigInteger_create(thread);
    Arcadia_ValueStack_pushBigIntegerValue(thread, big[i]);
  }
  Arcadia_BigInteger_setNatural64(thread, big[0], 0);
  Arcadia_BigInteger_setNatural64(thread, big[1], 42);
  Arcadia_BigInteger_setInteger64(thread, big[2], -42);
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, big[3], 100);
  Arcadia_BigInteger_setNatural64(thread, big[4], UINT64_C(9007199254740993));
  Arcadia_BigInteger_setNatural64(thread, big[5], 42);
  // Group numbers are independent expected equivalence classes.
  struct {
    Arcadia_Value value;
    int group;
  } cases[] = {
    { Arcadia_Value_makeInteger8Value(0), 0 },
    { Arcadia_Value_makeInteger16Value(0), 0 },
    { Arcadia_Value_makeInteger32Value(0), 0 },
    { Arcadia_Value_makeInteger64Value(0), 0 },
    { Arcadia_Value_makeNatural8Value(0), 0 },
    { Arcadia_Value_makeNatural16Value(0), 0 },
    { Arcadia_Value_makeNatural32Value(0), 0 },
    { Arcadia_Value_makeNatural64Value(0), 0 },
    { Arcadia_Value_makeSizeValue(0), 0 },
    { Arcadia_Value_makeReal32Value(0), 0 },
    { Arcadia_Value_makeReal64Value(0), 0 },
    { Arcadia_Value_makeBigIntegerValue(big[0]), 0 },
    { Arcadia_Value_makeInteger8Value(42), 1 },
    { Arcadia_Value_makeInteger16Value(42), 1 },
    { Arcadia_Value_makeInteger32Value(42), 1 },
    { Arcadia_Value_makeInteger64Value(42), 1 },
    { Arcadia_Value_makeNatural8Value(42), 1 },
    { Arcadia_Value_makeNatural16Value(42), 1 },
    { Arcadia_Value_makeNatural32Value(42), 1 },
    { Arcadia_Value_makeNatural64Value(42), 1 },
    { Arcadia_Value_makeSizeValue(42), 1 },
    { Arcadia_Value_makeReal32Value(42), 1 },
    { Arcadia_Value_makeReal64Value(42), 1 },
    { Arcadia_Value_makeBigIntegerValue(big[1]), 1 },
    { Arcadia_Value_makeInteger8Value(-42), 2 },
    { Arcadia_Value_makeInteger16Value(-42), 2 },
    { Arcadia_Value_makeInteger32Value(-42), 2 },
    { Arcadia_Value_makeInteger64Value(-42), 2 },
    { Arcadia_Value_makeReal32Value(-42), 2 },
    { Arcadia_Value_makeReal64Value(-42), 2 },
    { Arcadia_Value_makeBigIntegerValue(big[2]), 2 },
    { Arcadia_Value_makeBigIntegerValue(big[3]), 3 },
    { real32Bits(UINT32_C(0x71800000)), 3 },
    { real64Bits(UINT64_C(0x4630000000000000)), 3 },
    { Arcadia_Value_makeBigIntegerValue(big[4]), 4 },
    { Arcadia_Value_makeNatural64Value(UINT64_C(9007199254740993)), 4 },
    { Arcadia_Value_makeInteger64Value(INT64_C(9007199254740992)), 5 },
    { Arcadia_Value_makeReal64Value(9007199254740992.0), 5 },
    { Arcadia_Value_makeBigIntegerValue(big[5]), 1 },
    { real32Bits(UINT32_C(0x80000000)), 0 },
    { real64Bits(UINT64_C(0x8000000000000000)), 0 },
    { real32Bits(UINT32_C(0x7f800001)), 6 },
    { real64Bits(UINT64_C(0xfff8000000000001)), 6 },
    { real32Bits(UINT32_C(0x7f800000)), 7 },
    { real64Bits(UINT64_C(0x7ff0000000000000)), 7 },
    { real32Bits(UINT32_C(0xff800000)), 8 },
    { real64Bits(UINT64_C(0xfff0000000000000)), 8 },
    { Arcadia_Value_makeReal32Value(42.5f), 9 },
    { Arcadia_Value_makeReal64Value(42.5), 9 },
    { Arcadia_Value_makeBooleanValue(false), 10 },
    { Arcadia_Value_makeBooleanValue(true), 11 },
    { Arcadia_Value_makeInteger32Value(1), 12 },
  };
  enum { count = sizeof(cases) / sizeof(cases[0]) };
  Arcadia_BooleanValue equal[count][count];
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < count; ++j) {
      checkPair(thread, &cases[i].value, &cases[j].value, cases[i].group == cases[j].group);
      equal[i][j] = Arcadia_Value_isEqualTo(thread, &cases[i].value, &cases[j].value);
    }
  }
  for (size_t i = 0; i < count; ++i) {
    Arcadia_Tests_assertTrue(thread, equal[i][i]);
    for (size_t j = 0; j < count; ++j) {
      Arcadia_Tests_assertTrue(thread, equal[i][j] == equal[j][i]);
      for (size_t k = 0; k < count; ++k) {
        if (equal[i][j] && equal[j][k]) {
          Arcadia_Tests_assertTrue(thread, equal[i][k]);
        }
      }
    }
  }
  Arcadia_Tests_assertEqualSize(thread, base + 6, Arcadia_ValueStack_getSize(thread));
  Arcadia_ValueStack_popValues(thread, 6);
}

static int
runNumericEquality
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNumericEquality) ? EXIT_SUCCESS : EXIT_FAILURE;
}

// Optional clock() benchmark. Keep setup outside timed loops and consume results.
static void
benchmarkNumericEquality
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_BigInteger* big = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, big);
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, big, 100);
  Arcadia_Value a[] = {
    Arcadia_Value_makeInteger32Value(42),
    Arcadia_Value_makeInteger64Value(42),
    Arcadia_Value_makeBigIntegerValue(big),
  };
  Arcadia_Value b[] = {
    Arcadia_Value_makeInteger32Value(42),
    Arcadia_Value_makeReal64Value(42.0),
    real64Bits(UINT64_C(0x4630000000000000)),
  };
  char const* names[] = { "Integer32/Integer32", "Integer64/Real64", "BigInteger/Real64" };
  for (size_t j = 0; j < sizeof(a) / sizeof(a[0]); ++j) {
    for (int sample = 0; sample < 7; ++sample) {
      volatile Arcadia_SizeValue checksum = 0;
      clock_t start = clock();
      for (size_t i = 0; i < 100000; ++i) {
        checksum += Arcadia_Value_isEqualTo(thread, &a[j], &b[j]);
      }
      clock_t end = clock();
      Arcadia_Tests_assertTrue(thread, start != (clock_t)-1 && end != (clock_t)-1);
      Arcadia_Tests_assertEqualSize(thread, 100000, checksum);
      printf("%s equality sample %d: %.3f ns/op (clock time)\n", names[j], sample + 1,
             (double)(end - start) * 1e9 / CLOCKS_PER_SEC / 100000);
      start = clock();
      for (size_t i = 0; i < 100000; ++i) {
        checksum ^= Arcadia_Value_getHash(thread, &b[j]);
      }
      end = clock();
      Arcadia_Tests_assertTrue(thread, start != (clock_t)-1 && end != (clock_t)-1);
      printf("%s right hash sample %d: %.3f ns/op (clock time)\n", names[j], sample + 1,
             (double)(end - start) * 1e9 / CLOCKS_PER_SEC / 100000);
    }
  }
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runBenchmark
  (
    void
  )
{
  if (!getenv("ARCADIA_NUMERIC_BENCHMARK")) {
    puts("Set ARCADIA_NUMERIC_BENCHMARK=1 to enable measurements.");
    return Arcadia_Testing_Skip;
  }
  return Arcadia_Tests_safeExecute(&benchmarkNumericEquality) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "NumericEquality", &runNumericEquality },
    { "Benchmark", &runBenchmark },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
