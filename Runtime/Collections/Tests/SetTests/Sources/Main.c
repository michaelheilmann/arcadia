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

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "Growth", &runGrowth },
    { "SetTests", &runTests },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
