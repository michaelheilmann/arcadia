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

#include "Arcadia.Ring2.Tests.ListTests/removeAt.h"
#include "Arcadia/Collections/Include.h"

// We use integers for testing.
// Append range [1,7]. Assert the range was added. Assert getSize returns 7. Assert isEmpty returns false.
// Clear the list. Assert getSize returns 0. Assert isEmpty returns true.
static void
listTest1
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_List* l = (Arcadia_List*)Arcadia_ArrayList_create(thread);

  for (Arcadia_Integer32Value i = 1, n = 7; i <= n; ++i) {
    Arcadia_List_insertBackInteger32Value(thread, l, i);
    Arcadia_Tests_assertTrue(thread, i == Arcadia_Collection_getSize(thread, (Arcadia_Collection*)l));
  }
  Arcadia_Tests_assertTrue(thread, 7 == Arcadia_Collection_getSize(thread, (Arcadia_Collection*)l));
  Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False == Arcadia_Collection_isEmpty(thread, (Arcadia_Collection*)l));
  for (Arcadia_Integer32Value i = 1, n = 7; i <= n; ++i) {
    Arcadia_Tests_assertTrue(thread, i == Arcadia_List_getInteger32ValueAt(thread, l, i - 1));
  }
  Arcadia_Collection_clear(thread, (Arcadia_Collection*)l);
  Arcadia_Tests_assertTrue(thread, Arcadia_SizeValue_Literal(0) == Arcadia_Collection_getSize(thread, (Arcadia_Collection*)l));
  Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_True == Arcadia_Collection_isEmpty(thread, (Arcadia_Collection*)l));
}

static int
runAppendAndClear
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&listTest1) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
growthTest
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_ArrayList* list = Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)list);
  Arcadia_List* l = (Arcadia_List*)list;
  Arcadia_Tests_assertTrue(thread, list->capacity == 8);
  for (Arcadia_Integer32Value i = 0; i < 65; ++i) {
    Arcadia_SizeValue previousCapacity = list->capacity;
    Arcadia_List_insertBackInteger32Value(thread, l, i);
    Arcadia_Tests_assertTrue(thread, list->size == (Arcadia_SizeValue)i + 1);
    Arcadia_Tests_assertTrue(thread, list->capacity == (list->size > previousCapacity ? previousCapacity * 2 : previousCapacity));
    for (Arcadia_Integer32Value j = 0; j <= i; ++j) {
      Arcadia_Tests_assertTrue(thread, Arcadia_List_getInteger32ValueAt(thread, l, j) == j);
    }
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

static void
stackGrowthTest
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_ArrayStack* stack = Arcadia_ArrayStack_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)stack);
  Arcadia_Stack* s = (Arcadia_Stack*)stack;
  for (Arcadia_Integer32Value i = 0; i < 65; ++i) {
    Arcadia_SizeValue capacity = stack->capacity;
    Arcadia_Stack_push(thread, s, Arcadia_Value_makeInteger32Value(i));
    Arcadia_Tests_assertTrue(thread, stack->size == (Arcadia_SizeValue)i + 1);
    Arcadia_Tests_assertTrue(thread, stack->capacity == (stack->size > capacity ? capacity * 2 : capacity));
  }
  for (Arcadia_Integer32Value i = 64; i >= 0; --i) {
    Arcadia_Value value = Arcadia_Stack_peek(thread, s);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isInteger32Value(&value));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_getInteger32Value(&value) == i);
    Arcadia_Stack_pop(thread, s);
  }
  Arcadia_Tests_assertTrue(thread, stack->size == 0);
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runStackGrowth
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&stackGrowthTest) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runRemoveAt
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&Arcadia_Collections_Tests_ListTests_removeAt) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "StackGrowth", &runStackGrowth },
    { "AppendAndClear", &runAppendAndClear },
    { "RemoveAt", &runRemoveAt },
    { "Growth", &runGrowth },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
