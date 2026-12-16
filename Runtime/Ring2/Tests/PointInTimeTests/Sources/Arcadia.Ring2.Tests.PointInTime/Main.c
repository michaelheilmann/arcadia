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
#include "Arcadia/Ring2/Include.h"
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

static void
testUtc
  (
    Arcadia_Thread* thread
  )
{
  static const struct {
    Arcadia_Integer64Value timestamp;
    int year, month, day, weekday, hour, minute, second;
  } fixtures[] = {
    { 0, 70, 0, 0, 4, 0, 0, 0 },
    { 946684799, 99, 11, 30, 5, 23, 59, 59 },
    { 946684800, 100, 0, 0, 6, 0, 0, 0 },
    { 951827696, 100, 1, 28, 2, 12, 34, 56 },
    { 951868800, 100, 2, 0, 3, 0, 0, 0 },
  };
  for (size_t i = 0; i < sizeof(fixtures) / sizeof(fixtures[0]); ++i) {
    Arcadia_PointInTime* point = Arcadia_PointInTime_create(thread, fixtures[i].timestamp);
    Arcadia_TimeSpecification spec = Arcadia_TimeSpecification_Utc;
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].year, Arcadia_PointInTime_getYear(thread, point, spec));
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].month, Arcadia_PointInTime_getMonth(thread, point, spec));
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].day, Arcadia_PointInTime_getDayOfMonth(thread, point, spec));
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].weekday, Arcadia_PointInTime_getDayOfWeek(thread, point, spec));
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].hour, Arcadia_PointInTime_getHour(thread, point, spec));
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].minute, Arcadia_PointInTime_getMinute(thread, point, spec));
    Arcadia_Tests_assertEqualInteger64(thread, fixtures[i].second, Arcadia_PointInTime_getSecond(thread, point, spec));
  }
  Arcadia_Tests_assertFalse(thread, isLeapYear(1900));
  Arcadia_Tests_assertTrue(thread, isLeapYear(2000));
  Arcadia_Tests_assertFalse(thread, isLeapYear(2100));
  Arcadia_Tests_assertTrue(thread, isLeapYear(2024));
  Arcadia_Tests_assertEqualInteger64(thread, 28, getDaysInMonth(1, 1900));
  Arcadia_Tests_assertEqualInteger64(thread, 29, getDaysInMonth(1, 2000));
}

static void
testLocal
  (
    Arcadia_Thread* thread
  )
{
  time_t timestamp = 951827696;
  struct tm* native = localtime(&timestamp);
  Arcadia_Tests_assertTrue(thread, native != NULL);
  struct tm expected = *native;
  Arcadia_PointInTime* point = Arcadia_PointInTime_create(thread, timestamp);
  Arcadia_TimeSpecification spec = Arcadia_TimeSpecification_LocalTime;
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_year, Arcadia_PointInTime_getYear(thread, point, spec));
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_mon, Arcadia_PointInTime_getMonth(thread, point, spec));
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_mday - 1, Arcadia_PointInTime_getDayOfMonth(thread, point, spec));
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_wday, Arcadia_PointInTime_getDayOfWeek(thread, point, spec));
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_hour, Arcadia_PointInTime_getHour(thread, point, spec));
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_min, Arcadia_PointInTime_getMinute(thread, point, spec));
  Arcadia_Tests_assertEqualInteger64(thread, expected.tm_sec, Arcadia_PointInTime_getSecond(thread, point, spec));
}

static void
expectFailure
  (
    Arcadia_Thread* thread,
    Arcadia_PointInTime* point,
    Arcadia_TimeSpecification spec,
    Arcadia_Status expected
  )
{
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (Arcadia_JumpTarget_save(&target)) {
    (void)Arcadia_PointInTime_getHour(thread, point, spec);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status actual = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, expected, actual);
  }
}

static void
testErrors
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_PointInTime* point = Arcadia_PointInTime_create(thread, 0);
  expectFailure(thread, point, (Arcadia_TimeSpecification)42, Arcadia_Status_ArgumentValueInvalid);
  point = Arcadia_PointInTime_create(thread, INT64_MAX);
  expectFailure(thread, point, Arcadia_TimeSpecification_Utc, Arcadia_Status_EnvironmentFailed);
  expectFailure(thread, point, Arcadia_TimeSpecification_LocalTime, Arcadia_Status_EnvironmentFailed);
}

static int
runUtc
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testUtc) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runLocal
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testLocal) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runErrors
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testErrors) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "UtcCalendar", &runUtc },
    { "LocalCalendar", &runLocal },
    { "ConversionErrors", &runErrors },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
