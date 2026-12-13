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

// We use integers for testing.
// Append range [1,7]. Assert the range was added. Assert getSize returns 7. Assert isEmpty returns false.
// Clear the list. Assert getSize returns 0. Assert isEmpty returns true.
static void
mapTest1
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Map* m = (Arcadia_Map*)Arcadia_HashMap_create(thread, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  Arcadia_Value k, v;
  Arcadia_Value_setObjectReferenceValue(&k, (Arcadia_ObjectReferenceValue)Arcadia_String_create_pn(thread, Arcadia_RuntimeByteArray_create(thread, u8"siteAddress", sizeof(u8"siteAddress") - 1)));
  Arcadia_Value_setObjectReferenceValue(&v, (Arcadia_ObjectReferenceValue)Arcadia_String_create_pn(thread, Arcadia_RuntimeByteArray_create(thread, u8"https://michaelheilmann.com", sizeof(u8"https://michaelheilmann.com") - 1)));
  Arcadia_Map_set(thread, m, k, v, NULL, NULL);
  Arcadia_Value k2, v2;
  Arcadia_Value_setObjectReferenceValue(&k2, (Arcadia_ObjectReferenceValue)Arcadia_String_create_pn(thread, Arcadia_RuntimeByteArray_create(thread, u8"siteAddress", sizeof(u8"siteAddress") - 1)));
  v2 = Arcadia_Map_get(thread, m, k2);
}

static void
growthTest
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_HashMap* map = Arcadia_HashMap_create(thread, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)map);
  Arcadia_Map* m = (Arcadia_Map*)map;
  Arcadia_SizeValue initialCapacity = map->capacity;
  Arcadia_Tests_assertTrue(thread, initialCapacity == 8);
  for (Arcadia_Integer32Value i = 0; i < 65; ++i) {
    Arcadia_Value key = Arcadia_Value_makeInteger32Value(i * 9);
    Arcadia_Value value = Arcadia_Value_makeInteger32Value(i + 1);
    Arcadia_Value oldKey, oldValue;
    Arcadia_SizeValue previousCapacity = map->capacity;
    Arcadia_Map_set(thread, m, key, value, &oldKey, &oldValue);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isVoidValue(&oldKey));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isVoidValue(&oldValue));
    Arcadia_Tests_assertTrue(thread, map->size == (Arcadia_SizeValue)i + 1);
    Arcadia_Tests_assertTrue(thread, map->capacity == (map->size > previousCapacity ? previousCapacity * 2 : previousCapacity));
    for (Arcadia_Integer32Value j = 0; j <= i; ++j) {
      Arcadia_Value actual = Arcadia_Map_get(thread, m, Arcadia_Value_makeInteger32Value(j * 9));
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&actual));
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&actual) == j + 1);
    }
    if (map->size == map->capacity) {
      Arcadia_Map_set(thread, m, key, value, &oldKey, &oldValue);
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldKey));
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldKey) == i * 9);
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldValue));
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldValue) == i + 1);
      Arcadia_Tests_assertTrue(thread, map->capacity == map->size);
      Arcadia_Tests_assertTrue(thread, map->size == (Arcadia_SizeValue)i + 1);
    }
  }
  Arcadia_Value key = Arcadia_Value_makeInteger32Value(9);
  Arcadia_Value oldKey, oldValue;
  Arcadia_Map_set(thread, m, key, Arcadia_Value_makeInteger32Value(999), &oldKey, &oldValue);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldValue));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldValue) == 2);
  Arcadia_Map_remove(thread, m, key, &oldKey, &oldValue);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldKey));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldKey) == 9);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&oldValue));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&oldValue) == 999);
  Arcadia_Tests_assertTrue(thread, map->size == 64);
  Arcadia_Value actual = Arcadia_Map_get(thread, m, key);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isVoidValue(&actual));
  for (Arcadia_Integer32Value i = 0; i < 65; ++i) {
    if (i == 1) {
      continue;
    }
    actual = Arcadia_Map_get(thread, m, Arcadia_Value_makeInteger32Value(i * 9));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&actual));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&actual) == i + 1);
  }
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
  if (!Arcadia_Tests_safeExecute(&mapTest1)) {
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
  Arcadia_HashMap* collection = Arcadia_HashMap_create(thread, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)collection);
  Arcadia_Map* self = (Arcadia_Map*)collection;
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
    Arcadia_Map_set(thread, self, keys[i], Arcadia_Value_makeInteger32Value(7), NULL, NULL);
    Arcadia_Tests_assertEqualSize(thread, 1, collection->size);
    for (size_t j = 0; j < sizeof(keys) / sizeof(keys[0]); ++j) {
      Arcadia_Value actual = Arcadia_Map_get(thread, self, keys[j]);
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&actual));
      Arcadia_Tests_assertEqualInteger64(thread, 7, Arcadia_Value_getInteger32Value(&actual));
    }
  }
  Arcadia_Value largeKey = Arcadia_Value_makeBigIntegerValue(large);
  Arcadia_Value realKey = Arcadia_Value_makeReal64Value(1267650600228229401496703205376.0);
  Arcadia_Map_set(thread, self, largeKey, Arcadia_Value_makeInteger32Value(8), NULL, NULL);
  Arcadia_Value actual = Arcadia_Map_get(thread, self, realKey);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&actual));
  Arcadia_Tests_assertEqualInteger64(thread, 8, Arcadia_Value_getInteger32Value(&actual));
  Arcadia_Tests_assertEqualSize(thread, 2, collection->size);
  Arcadia_Map_remove(thread, self, realKey, NULL, NULL);
  Arcadia_Tests_assertEqualSize(thread, 1, collection->size);
  Arcadia_Map_remove(thread, self, keys[0], NULL, NULL);
  Arcadia_Tests_assertEqualSize(thread, 0, collection->size);
  // NaN payload and precision do not affect key equality.
  Arcadia_Value nan32 = Arcadia_Value_makeReal32Value(0);
  Arcadia_Value nan64 = Arcadia_Value_makeReal64Value(0);
  Arcadia_Natural32Value bits32 = UINT32_C(0x7fc00001);
  Arcadia_Natural64Value bits64 = UINT64_C(0xfff8000000000002);
  memcpy(&nan32.real32Value, &bits32, sizeof(bits32));
  memcpy(&nan64.real64Value, &bits64, sizeof(bits64));
  Arcadia_Map_set(thread, self, nan32, Arcadia_Value_makeInteger32Value(9), NULL, NULL);
  Arcadia_Value nanResult = Arcadia_Map_get(thread, self, nan64);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&nanResult));
  Arcadia_Tests_assertEqualInteger64(thread, 9, Arcadia_Value_getInteger32Value(&nanResult));
  Arcadia_Map_set(thread, self, nan64, Arcadia_Value_makeInteger32Value(10), NULL, NULL);
  Arcadia_Tests_assertEqualSize(thread, 1, collection->size);
  Arcadia_Map_remove(thread, self, nan32, NULL, NULL);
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
  Arcadia_HashMap* collection = Arcadia_HashMap_create(thread, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)collection);
  Arcadia_Map* self = (Arcadia_Map*)collection;
  for (Arcadia_Integer32Value i = 0; i < 128; ++i) {
    Arcadia_Map_set(thread, self, Arcadia_Value_makeInteger32Value(i), Arcadia_Value_makeInteger32Value(1), NULL, NULL);
  }
  for (int mixed = 0; mixed < 2; ++mixed) {
    for (int sample = 0; sample < 7; ++sample) {
      volatile Arcadia_SizeValue checksum = 0;
      clock_t start = clock();
      for (size_t i = 0; i < 100000; ++i) {
        Arcadia_Value key = mixed ? Arcadia_Value_makeReal64Value((Arcadia_Real64Value)(i % 128))
                                  : Arcadia_Value_makeInteger32Value((Arcadia_Integer32Value)(i % 128));
        Arcadia_Value result = Arcadia_Map_get(thread, self, key);
        checksum += Arcadia_Value_isInteger32Value(&result);
      }
      clock_t end = clock();
      Arcadia_Tests_assertTrue(thread, start != (clock_t)-1 && end != (clock_t)-1);
      Arcadia_Tests_assertEqualSize(thread, 100000, checksum);
      printf("HashMap lookup %s sample %d: %.3f ns/op (clock time)\n", mixed ? "mixed" : "same type", sample + 1,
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
    { "MapTests", &runTests },
    { "Growth", &runGrowth },
    { "NumericKeys", &runNumericKeys },
    { "NumericBenchmark", &runNumericBenchmark },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
