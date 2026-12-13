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
#include <stdio.h>
#include <time.h>

#include "Arcadia/Collections/Include.h"

// Add a string object x with string "x".
// Add a string object y with string "y".
static void
setTest1
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Set* v = (Arcadia_Set*)Arcadia_HashSet_create(thread);
  Arcadia_Value a = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"x")),
                b = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"x"));
  Arcadia_Set_add(thread, v, a, NULL);
  Arcadia_Set_add(thread, v, b, NULL);
}

static void
growthTest
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_HashSet* set = Arcadia_HashSet_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)set);
  Arcadia_Set* s = (Arcadia_Set*)set;
  for (Arcadia_Integer32Value i = 0; i < 65; ++i) {
    Arcadia_Value value = Arcadia_Value_makeInteger32Value(i * 9);
    Arcadia_Value oldValue;
    Arcadia_SizeValue capacity = set->capacity;
    Arcadia_Set_add(thread, s, value, &oldValue);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isVoidValue(&oldValue));
    Arcadia_Tests_assertTrue(thread, set->size == (Arcadia_SizeValue)i + 1);
    Arcadia_Tests_assertTrue(thread, set->capacity == (set->size > capacity ? capacity * 2 : capacity));
    for (Arcadia_Integer32Value j = 0; j <= i; ++j) {
      Arcadia_Tests_assertTrue(thread, Arcadia_Set_contains(thread, s, Arcadia_Value_makeInteger32Value(j * 9)));
    }
    capacity = set->capacity;
    Arcadia_Set_add(thread, s, value, &oldValue);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldValue));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldValue) == i * 9);
    Arcadia_Tests_assertTrue(thread, set->capacity == capacity && set->size == (Arcadia_SizeValue)i + 1);
  }
  Arcadia_Value oldValue;
  Arcadia_Value value = Arcadia_Value_makeInteger32Value(9);
  Arcadia_Set_remove(thread, s, value, &oldValue);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldValue));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldValue) == 9);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Set_contains(thread, s, value));
  Arcadia_Tests_assertTrue(thread, set->size == 64);
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runGrowth
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&growthTest) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTests
  (
    void
  )
{
  if (!Arcadia_Tests_safeExecute(&setTest1)) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

static void
testNumericKeys
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_HashSet* collection = Arcadia_HashSet_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)collection);
  Arcadia_Set* self = (Arcadia_Set*)collection;
  Arcadia_BigInteger* small = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, small);
  Arcadia_BigInteger_setNatural64(thread, small, 42);
  Arcadia_BigInteger* large = Arcadia_BigInteger_create(thread);
  Arcadia_ValueStack_pushBigIntegerValue(thread, large);
  Arcadia_BigInteger_setPowerOfTwoNatural8(thread, large, 100);
  Arcadia_Value keys[] = {
    Arcadia_Value_makeInteger8Value(42),
    Arcadia_Value_makeInteger16Value(42),
    Arcadia_Value_makeInteger32Value(42),
    Arcadia_Value_makeInteger64Value(42),
    Arcadia_Value_makeNatural8Value(42),
    Arcadia_Value_makeNatural16Value(42),
    Arcadia_Value_makeNatural32Value(42),
    Arcadia_Value_makeNatural64Value(42),
    Arcadia_Value_makeSizeValue(42),
    Arcadia_Value_makeReal32Value(42),
    Arcadia_Value_makeReal64Value(42),
    Arcadia_Value_makeBigIntegerValue(small),
  };
  for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i) {
    Arcadia_Set_add(thread, self, keys[i], NULL);
    Arcadia_Tests_assertEqualSize(thread, 1, collection->size);
    for (size_t j = 0; j < sizeof(keys) / sizeof(keys[0]); ++j) {
      Arcadia_Tests_assertTrue(thread, Arcadia_Set_contains(thread, self, keys[j]));
    }
  }
  Arcadia_Value largeKey = Arcadia_Value_makeBigIntegerValue(large);
  Arcadia_Value realKey = Arcadia_Value_makeReal64Value(1267650600228229401496703205376.0);
  Arcadia_Set_add(thread, self, largeKey, NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_Set_contains(thread, self, realKey));
  Arcadia_Tests_assertEqualSize(thread, 2, collection->size);
  Arcadia_Set_remove(thread, self, realKey, NULL);
  Arcadia_Tests_assertEqualSize(thread, 1, collection->size);
  Arcadia_Set_remove(thread, self, keys[0], NULL);
  Arcadia_Tests_assertEqualSize(thread, 0, collection->size);
  // NaN payload and precision do not affect key equality.
  Arcadia_Value nan32 = Arcadia_Value_makeReal32Value(0);
  Arcadia_Value nan64 = Arcadia_Value_makeReal64Value(0);
  Arcadia_Natural32Value bits32 = UINT32_C(0x7fc00001);
  Arcadia_Natural64Value bits64 = UINT64_C(0xfff8000000000002);
  memcpy(&nan32.real32Value, &bits32, sizeof(bits32));
  memcpy(&nan64.real64Value, &bits64, sizeof(bits64));
  Arcadia_Set_add(thread, self, nan32, NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_Set_contains(thread, self, nan64));
  Arcadia_Set_add(thread, self, nan64, NULL);
  Arcadia_Tests_assertEqualSize(thread, 1, collection->size);
  Arcadia_Set_remove(thread, self, nan32, NULL);
  Arcadia_Tests_assertEqualSize(thread, 0, collection->size);
  Arcadia_Tests_assertEqualSize(thread, base + 3, Arcadia_ValueStack_getSize(thread));
  Arcadia_ValueStack_popValues(thread, 3);
}

static int
runNumericKeys
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNumericKeys) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
benchmarkNumericKeys
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_HashSet* collection = Arcadia_HashSet_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)collection);
  Arcadia_Set* self = (Arcadia_Set*)collection;
  for (Arcadia_Integer32Value i = 0; i < 128; ++i) {
    Arcadia_Set_add(thread, self, Arcadia_Value_makeInteger32Value(i), NULL);
  }
  for (int mixed = 0; mixed < 2; ++mixed) {
    for (int sample = 0; sample < 7; ++sample) {
      volatile Arcadia_SizeValue checksum = 0;
      clock_t start = clock();
      for (size_t i = 0; i < 100000; ++i) {
        Arcadia_Value key = mixed ? Arcadia_Value_makeReal64Value((Arcadia_Real64Value)(i % 128))
                                  : Arcadia_Value_makeInteger32Value((Arcadia_Integer32Value)(i % 128));
        checksum += Arcadia_Set_contains(thread, self, key);
      }
      clock_t end = clock();
      Arcadia_Tests_assertTrue(thread, start != (clock_t)-1 && end != (clock_t)-1);
      Arcadia_Tests_assertEqualSize(thread, 100000, checksum);
      printf("HashSet contains %s sample %d: %.3f ns/op (clock time)\n", mixed ? "mixed" : "same type", sample + 1,
             (double)(end - start) * 1e9 / CLOCKS_PER_SEC / 100000);
    }
  }
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runNumericBenchmark
  (
    void
  )
{
  if (!getenv("ARCADIA_NUMERIC_BENCHMARK")) {
    puts("Set ARCADIA_NUMERIC_BENCHMARK=1 to enable measurements.");
    return Arcadia_Testing_Skip;
  }
  return Arcadia_Tests_safeExecute(&benchmarkNumericKeys) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "Growth", &runGrowth },
    { "NumericKeys", &runNumericKeys },
    { "NumericBenchmark", &runNumericBenchmark },
    { "SetTests", &runTests },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
