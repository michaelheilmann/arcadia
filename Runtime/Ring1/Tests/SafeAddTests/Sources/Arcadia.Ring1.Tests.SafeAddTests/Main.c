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

#include "Arcadia/Ring1/Include.h"

static void
safeAddNatural8Tests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural8Value u, v;

  // 0 + 0 = (0, 0)
  Arcadia_safeAddFullNatural8Value(thread, 0, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 0 = (MAX, 0)
  Arcadia_safeAddFullNatural8Value(thread, Arcadia_Natural8Value_Maximum, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural8Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // 0 + MAX = (MAX, 0)
  Arcadia_safeAddFullNatural8Value(thread, 0, Arcadia_Natural8Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural8Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 1 = (0, 1)
  Arcadia_safeAddFullNatural8Value(thread, Arcadia_Natural8Value_Maximum, 1, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 1 + MAX = (0, 1)
  Arcadia_safeAddFullNatural8Value(thread, 1, Arcadia_Natural8Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 2 = (1, 1)
  Arcadia_safeAddFullNatural8Value(thread, Arcadia_Natural8Value_Maximum, 2, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 2 + MAX = (1, 1)
  Arcadia_safeAddFullNatural8Value(thread, 2, Arcadia_Natural8Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 37 = (36, 1)
  Arcadia_safeAddFullNatural8Value(thread, Arcadia_Natural8Value_Maximum, 37, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 37 + MAX = (36, 1)
  Arcadia_safeAddFullNatural8Value(thread, 37, Arcadia_Natural8Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + MAX = (MAX - 1,1)
  Arcadia_safeAddFullNatural8Value(thread, Arcadia_Natural8Value_Maximum, Arcadia_Natural8Value_Maximum, &v, &u);
  Arcadia_Tests_assertEqualNatural64(thread, Arcadia_Natural8Value_Maximum - 1, u);
  Arcadia_Tests_assertEqualNatural64(thread, 1, v);
}

static void
safeAddNatural16Tests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural16Value u, v;

  // 0 + 0 = (0, 0)
  Arcadia_safeAddFullNatural16Value(thread, 0, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 0 = (MAX, 0)
  Arcadia_safeAddFullNatural16Value(thread, Arcadia_Natural16Value_Maximum, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural16Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // 0 + MAX = (MAX, 0)
  Arcadia_safeAddFullNatural16Value(thread, 0, Arcadia_Natural16Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural16Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 1 = (0, 1)
  Arcadia_safeAddFullNatural16Value(thread, Arcadia_Natural16Value_Maximum, 1, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 1 + MAX = (0, 1)
  Arcadia_safeAddFullNatural16Value(thread, 1, Arcadia_Natural16Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 2 = (1, 1)
  Arcadia_safeAddFullNatural16Value(thread, Arcadia_Natural16Value_Maximum, 2, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 2 + MAX = (1, 1)
  Arcadia_safeAddFullNatural16Value(thread, 2, Arcadia_Natural16Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 37 = (36, 1)
  Arcadia_safeAddFullNatural16Value(thread, Arcadia_Natural16Value_Maximum, 37, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 37 + MAX = (36, 1)
  Arcadia_safeAddFullNatural16Value(thread, 37, Arcadia_Natural16Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + MAX = (MAX - 1, 1)
  Arcadia_safeAddFullNatural16Value(thread, Arcadia_Natural16Value_Maximum, Arcadia_Natural16Value_Maximum, &v, &u);
  Arcadia_Tests_assertEqualNatural64(thread, Arcadia_Natural16Value_Maximum - 1, u);
  Arcadia_Tests_assertEqualNatural64(thread, 1, v);
}

static void
safeAddNatural32Tests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural32Value u, v;

  // 0 + 0 = (0, 0)
  Arcadia_safeAddFullNatural32Value(thread, 0, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 0 = (MAX, 0)
  Arcadia_safeAddFullNatural32Value(thread, Arcadia_Natural32Value_Maximum, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural32Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // 0 + MAX = (MAX, 0)
  Arcadia_safeAddFullNatural32Value(thread, 0, Arcadia_Natural32Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural32Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 1 = (0, 1)
  Arcadia_safeAddFullNatural32Value(thread, Arcadia_Natural32Value_Maximum, 1, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 1 + MAX = (0, 1)
  Arcadia_safeAddFullNatural32Value(thread, 1, Arcadia_Natural32Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 2 = (1, 1)
  Arcadia_safeAddFullNatural32Value(thread, Arcadia_Natural32Value_Maximum, 2, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 2 + MAX = (1, 1)
  Arcadia_safeAddFullNatural32Value(thread, 2, Arcadia_Natural32Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 37 = (36, 1)
  Arcadia_safeAddFullNatural32Value(thread, Arcadia_Natural32Value_Maximum, 37, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 37 + MAX = (36, 1)
  Arcadia_safeAddFullNatural32Value(thread, 37, Arcadia_Natural32Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + MAX = (MAX - 1, 1)
  Arcadia_safeAddFullNatural32Value(thread, Arcadia_Natural32Value_Maximum, Arcadia_Natural32Value_Maximum, &v, &u);
  Arcadia_Tests_assertEqualNatural64(thread, Arcadia_Natural32Value_Maximum - 1, u);
  Arcadia_Tests_assertEqualNatural64(thread, 1, v);
}

static void
safeAddNatural64Tests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural64Value u, v;

  // 0 + 0 = (0, 0)
  Arcadia_safeAddFullNatural64Value(thread, 0, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 0 = (MAX, 0)
  Arcadia_safeAddFullNatural64Value(thread, Arcadia_Natural64Value_Maximum, 0, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural64Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // 0 + MAX = (MAX, 0)
  Arcadia_safeAddFullNatural64Value(thread, 0, Arcadia_Natural64Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == Arcadia_Natural64Value_Maximum);
  Arcadia_Tests_assertTrue(thread, v == 0);

  // MAX + 1 = (0, 1)
  Arcadia_safeAddFullNatural64Value(thread, Arcadia_Natural64Value_Maximum, 1, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 1 + MAX = (0, 1)
  Arcadia_safeAddFullNatural64Value(thread, 1, Arcadia_Natural64Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 0);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 2 = (1, 1)
  Arcadia_safeAddFullNatural64Value(thread, Arcadia_Natural64Value_Maximum, 2, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 2 + MAX = (1, 1)
  Arcadia_safeAddFullNatural64Value(thread, 2, Arcadia_Natural64Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 1);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + 37 = (36, 1)
  Arcadia_safeAddFullNatural64Value(thread, Arcadia_Natural64Value_Maximum, 37, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // 37 + MAX = (36, 1)
  Arcadia_safeAddFullNatural64Value(thread, 37, Arcadia_Natural64Value_Maximum, &v, &u);
  Arcadia_Tests_assertTrue(thread, u == 36);
  Arcadia_Tests_assertTrue(thread, v == 1);

  // MAX + MAX = (MAX - 1, 1)
  Arcadia_safeAddFullNatural64Value(thread, Arcadia_Natural64Value_Maximum, Arcadia_Natural64Value_Maximum, &v, &u);
  Arcadia_Tests_assertEqualNatural64(thread, Arcadia_Natural64Value_Maximum - 1, u);
  Arcadia_Tests_assertEqualNatural64(thread, 1, v);
}

#undef Define

static int
runNatural16
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&safeAddNatural16Tests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural32
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&safeAddNatural32Tests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural64
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&safeAddNatural64Tests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNatural8
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&safeAddNatural8Tests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
checkedArithmeticTests
  (
    Arcadia_Thread* thread
  )
{
  {
    Arcadia_Integer8Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger8Value(Arcadia_Integer8Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger8Value(Arcadia_Integer8Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer8Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger8Value(Arcadia_Integer8Value_Maximum, Arcadia_Integer8Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger8Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger8Value(Arcadia_Integer8Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger8Value(Arcadia_Integer8Value_Minimum, Arcadia_Integer8Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger8Value(-1, Arcadia_Integer8Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer8Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger8Value(Arcadia_Integer8Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer8Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger8Value(Arcadia_Integer8Value_Minimum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer8Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger8Value(Arcadia_Integer8Value_Minimum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer8Value_Minimum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger8Value(Arcadia_Integer8Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer8Value_Maximum - 1);
  }
  {
    Arcadia_Integer16Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger16Value(Arcadia_Integer16Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger16Value(Arcadia_Integer16Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer16Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger16Value(Arcadia_Integer16Value_Maximum, Arcadia_Integer16Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger16Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger16Value(Arcadia_Integer16Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger16Value(Arcadia_Integer16Value_Minimum, Arcadia_Integer16Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger16Value(-1, Arcadia_Integer16Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer16Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger16Value(Arcadia_Integer16Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer16Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger16Value(Arcadia_Integer16Value_Minimum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer16Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger16Value(Arcadia_Integer16Value_Minimum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer16Value_Minimum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger16Value(Arcadia_Integer16Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer16Value_Maximum - 1);
  }
  {
    Arcadia_Integer32Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger32Value(Arcadia_Integer32Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger32Value(Arcadia_Integer32Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer32Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger32Value(Arcadia_Integer32Value_Maximum, Arcadia_Integer32Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger32Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger32Value(Arcadia_Integer32Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger32Value(Arcadia_Integer32Value_Minimum, Arcadia_Integer32Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger32Value(-1, Arcadia_Integer32Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer32Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger32Value(Arcadia_Integer32Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer32Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger32Value(Arcadia_Integer32Value_Minimum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer32Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger32Value(Arcadia_Integer32Value_Minimum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer32Value_Minimum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger32Value(Arcadia_Integer32Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer32Value_Maximum - 1);
  }
  {
    Arcadia_Integer64Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger64Value(Arcadia_Integer64Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger64Value(Arcadia_Integer64Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer64Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger64Value(Arcadia_Integer64Value_Maximum, Arcadia_Integer64Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger64Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractInteger64Value(Arcadia_Integer64Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger64Value(Arcadia_Integer64Value_Minimum, Arcadia_Integer64Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractInteger64Value(-1, Arcadia_Integer64Value_Minimum, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer64Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger64Value(Arcadia_Integer64Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer64Value_Maximum);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddInteger64Value(Arcadia_Integer64Value_Minimum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer64Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger64Value(Arcadia_Integer64Value_Minimum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer64Value_Minimum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddInteger64Value(Arcadia_Integer64Value_Maximum, -1, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Integer64Value_Maximum - 1);
  }
  {
    Arcadia_Natural8Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractNatural8Value(Arcadia_Natural8Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural8Value(Arcadia_Natural8Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural8Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural8Value(Arcadia_Natural8Value_Maximum, Arcadia_Natural8Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural8Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddNatural8Value(Arcadia_Natural8Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural8Value(Arcadia_Natural8Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural8Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural8Value(0, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
  }
  {
    Arcadia_Natural16Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractNatural16Value(Arcadia_Natural16Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural16Value(Arcadia_Natural16Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural16Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural16Value(Arcadia_Natural16Value_Maximum, Arcadia_Natural16Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural16Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddNatural16Value(Arcadia_Natural16Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural16Value(Arcadia_Natural16Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural16Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural16Value(0, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
  }
  {
    Arcadia_Natural32Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractNatural32Value(Arcadia_Natural32Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural32Value(Arcadia_Natural32Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural32Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural32Value(Arcadia_Natural32Value_Maximum, Arcadia_Natural32Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural32Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddNatural32Value(Arcadia_Natural32Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural32Value(Arcadia_Natural32Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural32Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural32Value(0, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
  }
  {
    Arcadia_Natural64Value result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractNatural64Value(Arcadia_Natural64Value_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural64Value(Arcadia_Natural64Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural64Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural64Value(Arcadia_Natural64Value_Maximum, Arcadia_Natural64Value_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractNatural64Value(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddNatural64Value(Arcadia_Natural64Value_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural64Value(Arcadia_Natural64Value_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_Natural64Value_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddNatural64Value(0, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
  }
  {
    Arcadia_SizeValue result = 42;
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeSubtractSizeValue(Arcadia_SizeValue_Minimum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 42);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractSizeValue(Arcadia_SizeValue_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_SizeValue_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractSizeValue(Arcadia_SizeValue_Maximum, Arcadia_SizeValue_Maximum, &result));
    Arcadia_Tests_assertTrue(thread, result == 0);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeSubtractSizeValue(1, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_safeAddSizeValue(Arcadia_SizeValue_Maximum, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddSizeValue(Arcadia_SizeValue_Maximum, 0, &result));
    Arcadia_Tests_assertTrue(thread, result == Arcadia_SizeValue_Maximum);
    Arcadia_Tests_assertTrue(thread, Arcadia_safeAddSizeValue(0, 1, &result));
    Arcadia_Tests_assertTrue(thread, result == 1);
  }
}

static int
runCheckedArithmetic
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&checkedArithmeticTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "CheckedArithmetic", &runCheckedArithmetic },
    { "Natural16", &runNatural16 },
    { "Natural32", &runNatural32 },
    { "Natural64", &runNatural64 },
    { "Natural8", &runNatural8 },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
