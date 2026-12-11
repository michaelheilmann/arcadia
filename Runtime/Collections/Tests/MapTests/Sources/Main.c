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
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
