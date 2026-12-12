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

static void
testSizeHash
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_SizeValue values[] = { 0, 1, 42, Arcadia_SizeValue_Maximum };
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
    Arcadia_Value value = Arcadia_Value_makeSizeValue(values[i]);
    Arcadia_Value same = Arcadia_Value_makeSizeValue(values[i]);
    Arcadia_Value natural = Arcadia_Value_makeNatural64Value((Arcadia_Natural64Value)values[i]);
    Arcadia_Tests_assertEqualSize(thread, values[i], Arcadia_Value_getHash(thread, &value));
    Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &value), Arcadia_Value_getHash(thread, &same));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &value, &natural));
    Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &value), Arcadia_Value_getHash(thread, &natural));
    if (values[i] <= Arcadia_Natural16Value_Maximum) {
      Arcadia_Value narrow = Arcadia_Value_makeNatural16Value((Arcadia_Natural16Value)values[i]);
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &value, &narrow));
      Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &value), Arcadia_Value_getHash(thread, &narrow));
    }
    if (values[i] <= Arcadia_Natural32Value_Maximum) {
      Arcadia_Value narrow = Arcadia_Value_makeNatural32Value((Arcadia_Natural32Value)values[i]);
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &value, &narrow));
      Arcadia_Tests_assertEqualSize(thread, Arcadia_Value_getHash(thread, &value), Arcadia_Value_getHash(thread, &narrow));
    }
    Arcadia_Tests_assertEqualSize(thread, base, Arcadia_ValueStack_getSize(thread));
  }
}

static int
runSizeHash
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testSizeHash) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "SizeHash", &runSizeHash },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
