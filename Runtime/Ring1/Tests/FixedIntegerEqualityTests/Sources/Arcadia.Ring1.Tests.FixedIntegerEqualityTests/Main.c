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
testFixedIntegerEquality
  (
    Arcadia_Thread* thread
  )
{
  // Expected equality is determined independently by mathematical sign and magnitude.
  struct {
    Arcadia_Value value;
    Arcadia_BooleanValue negative;
    Arcadia_Natural64Value magnitude;
  } cases[] = {
    { Arcadia_Value_makeInteger8Value(0), false, 0 },
    { Arcadia_Value_makeInteger8Value(1), false, 1 },
    { Arcadia_Value_makeInteger8Value(42), false, 42 },
    { Arcadia_Value_makeInteger8Value(127), false, 127 },
    { Arcadia_Value_makeInteger16Value(0), false, 0 },
    { Arcadia_Value_makeInteger16Value(1), false, 1 },
    { Arcadia_Value_makeInteger16Value(42), false, 42 },
    { Arcadia_Value_makeInteger16Value(127), false, 127 },
    { Arcadia_Value_makeInteger32Value(0), false, 0 },
    { Arcadia_Value_makeInteger32Value(1), false, 1 },
    { Arcadia_Value_makeInteger32Value(42), false, 42 },
    { Arcadia_Value_makeInteger32Value(127), false, 127 },
    { Arcadia_Value_makeInteger64Value(0), false, 0 },
    { Arcadia_Value_makeInteger64Value(1), false, 1 },
    { Arcadia_Value_makeInteger64Value(42), false, 42 },
    { Arcadia_Value_makeInteger64Value(127), false, 127 },
    { Arcadia_Value_makeNatural8Value(0), false, 0 },
    { Arcadia_Value_makeNatural8Value(1), false, 1 },
    { Arcadia_Value_makeNatural8Value(42), false, 42 },
    { Arcadia_Value_makeNatural8Value(127), false, 127 },
    { Arcadia_Value_makeNatural16Value(0), false, 0 },
    { Arcadia_Value_makeNatural16Value(1), false, 1 },
    { Arcadia_Value_makeNatural16Value(42), false, 42 },
    { Arcadia_Value_makeNatural16Value(127), false, 127 },
    { Arcadia_Value_makeNatural32Value(0), false, 0 },
    { Arcadia_Value_makeNatural32Value(1), false, 1 },
    { Arcadia_Value_makeNatural32Value(42), false, 42 },
    { Arcadia_Value_makeNatural32Value(127), false, 127 },
    { Arcadia_Value_makeNatural64Value(0), false, 0 },
    { Arcadia_Value_makeNatural64Value(1), false, 1 },
    { Arcadia_Value_makeNatural64Value(42), false, 42 },
    { Arcadia_Value_makeNatural64Value(127), false, 127 },
    { Arcadia_Value_makeSizeValue(0), false, 0 },
    { Arcadia_Value_makeSizeValue(1), false, 1 },
    { Arcadia_Value_makeSizeValue(42), false, 42 },
    { Arcadia_Value_makeSizeValue(127), false, 127 },
    { Arcadia_Value_makeInteger8Value(-1), true, 1 },
    { Arcadia_Value_makeInteger8Value(INT8_MIN), true, UINT64_C(1) << 7 },
    { Arcadia_Value_makeInteger8Value(INT8_MAX), false, INT8_MAX },
    { Arcadia_Value_makeInteger16Value(-1), true, 1 },
    { Arcadia_Value_makeInteger16Value(INT16_MIN), true, UINT64_C(1) << 15 },
    { Arcadia_Value_makeInteger16Value(INT16_MAX), false, INT16_MAX },
    { Arcadia_Value_makeInteger32Value(-1), true, 1 },
    { Arcadia_Value_makeInteger32Value(INT32_MIN), true, UINT64_C(1) << 31 },
    { Arcadia_Value_makeInteger32Value(INT32_MAX), false, INT32_MAX },
    { Arcadia_Value_makeInteger64Value(-1), true, 1 },
    { Arcadia_Value_makeInteger64Value(INT64_MIN), true, UINT64_C(1) << 63 },
    { Arcadia_Value_makeInteger64Value(INT64_MAX), false, INT64_MAX },
    { Arcadia_Value_makeNatural8Value(UINT8_MAX), false, UINT8_MAX },
    { Arcadia_Value_makeNatural16Value(UINT16_MAX), false, UINT16_MAX },
    { Arcadia_Value_makeNatural32Value(UINT32_MAX), false, UINT32_MAX },
    { Arcadia_Value_makeNatural64Value(UINT64_MAX), false, UINT64_MAX },
    { Arcadia_Value_makeSizeValue(SIZE_MAX), false, SIZE_MAX },
    { Arcadia_Value_makeInteger32Value(256), false, 256 },
    { Arcadia_Value_makeNatural32Value(65536), false, 65536 },
    { Arcadia_Value_makeNatural64Value(UINT64_C(4294967296)), false, UINT64_C(4294967296) },
    { Arcadia_Value_makeNatural64Value(UINT64_C(1) << 63), false, UINT64_C(1) << 63 },
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
    for (size_t j = 0; j < sizeof(cases) / sizeof(cases[0]); ++j) {
      Arcadia_BooleanValue equal = cases[i].negative == cases[j].negative && cases[i].magnitude == cases[j].magnitude;
      checkPair(thread, &cases[i].value, &cases[j].value, equal);
    }
  }
  Arcadia_Value integer = Arcadia_Value_makeInteger32Value(1);
  Arcadia_Value boolean = Arcadia_Value_makeBooleanValue(true);
  checkPair(thread, &integer, &boolean, false);
}

static int
runFixedIntegerEquality
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testFixedIntegerEquality) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "FixedIntegerEquality", &runFixedIntegerEquality },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
