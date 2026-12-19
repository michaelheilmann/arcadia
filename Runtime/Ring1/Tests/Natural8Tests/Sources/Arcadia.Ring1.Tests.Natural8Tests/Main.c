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
testNatural8Hash
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  for (Arcadia_Natural16Value i = 0; i <= Arcadia_Natural8Value_Maximum; ++i) {
    Arcadia_Value value = Arcadia_Value_makeNatural8Value((Arcadia_Natural8Value)i);
    Arcadia_Value peers[] = {
      Arcadia_Value_makeNatural8Value((Arcadia_Natural8Value)i),
      Arcadia_Value_makeNatural16Value(i),
      Arcadia_Value_makeNatural32Value(i),
      Arcadia_Value_makeNatural64Value(i),
    };
    Arcadia_SizeValue hash = Arcadia_Value_getHash(thread, &value);
    Arcadia_Tests_assertEqualSize(thread, (Arcadia_SizeValue)i, hash);
    for (size_t j = 0; j < sizeof(peers) / sizeof(peers[0]); ++j) {
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &value, &peers[j]));
      Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &peers[j], &value));
      Arcadia_Tests_assertEqualSize(thread, hash, Arcadia_Value_getHash(thread, &peers[j]));
    }
    Arcadia_Tests_assertEqualSize(thread, base, Arcadia_ValueStack_getSize(thread));
  }
}

static int
runNatural8Hash
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testNatural8Hash) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "Natural8Hash", &runNatural8Hash },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
