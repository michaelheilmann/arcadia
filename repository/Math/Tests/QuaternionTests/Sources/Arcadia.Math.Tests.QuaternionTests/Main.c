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
#include <math.h>
#include <float.h>

#include "Arcadia/Math/Include.h"

static void
test1
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Real32Value axisValues[] = { 0.f, 2.f, 0.f };
  Arcadia_Math_QuaternionReal32* p = Arcadia_Math_QuaternionReal32_create(thread, 0.f, 0.f, 0.f, 0.f);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)p);
  Arcadia_Math_Vector3Real32* axis = Arcadia_Math_Vector3Real32_createWithValues(thread, axisValues);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)axis);
  Arcadia_Math_Matrix4Real32* a = Arcadia_Math_Matrix4Real32_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)a);
  Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, p, axis, 90.f);
  Arcadia_Tests_assertTrue(thread, fabs(p->elements[1] - sqrt(0.5)) < 1.e-6);
  Arcadia_Tests_assertTrue(thread, fabs(p->elements[3] - sqrt(0.5)) < 1.e-6);
  Arcadia_Real32Value angle = -1.f;
  Arcadia_Math_QuaternionReal32_toAxisAngle(thread, p, axis, &angle);
  Arcadia_Tests_assertTrue(thread, fabs(angle - 90.f) < 1.e-4);
  Arcadia_Tests_assertTrue(thread, fabs(axis->elements[1] - 1.f) < 1.e-6);
  // A scaled, sign-reversed quaternion must represent the same rotation.
  for (Arcadia_SizeValue i = 0; i < 4; ++i) {
    p->elements[i] *= -4.f;
  }
  Arcadia_Math_QuaternionReal32_toAxisAngle(thread, p, axis, &angle);
  Arcadia_Tests_assertTrue(thread, fabs(angle - 90.f) < 1.e-4);
  Arcadia_Tests_assertTrue(thread, fabs(axis->elements[1] - 1.f) < 1.e-6);
  Arcadia_Math_QuaternionReal32_toRotationMatrix(thread, p, a);
  axis->elements[0] = 1.f;
  axis->elements[1] = 0.f;
  axis->elements[2] = 0.f;
  Arcadia_Math_QuaternionReal32_transformVector(thread, p, axis);
  for (Arcadia_SizeValue i = 0; i < 3; ++i) {
    Arcadia_Tests_assertTrue(thread, fabs(axis->elements[i] - a->elements[i][0]) < 1.e-6);
  }
  Arcadia_Tests_assertTrue(thread, fabs(axis->elements[2] + 1.f) < 1.e-6);
  Arcadia_Tests_assertTrue(thread, p->elements[3] < -2.f);
  p->elements[0] = 0.f;
  p->elements[1] = 0.f;
  p->elements[2] = 0.f;
  p->elements[3] = -FLT_MIN;
  Arcadia_Math_QuaternionReal32_toAxisAngle(thread, p, axis, &angle);
  Arcadia_Tests_assertTrue(thread, angle == 0.f && axis->elements[0] == 1.f && axis->elements[1] == 0.f && axis->elements[2] == 0.f);
  p->elements[3] = 0.f;
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (Arcadia_JumpTarget_save(&target)) {
    Arcadia_Math_QuaternionReal32_toAxisAngle(thread, p, axis, &angle);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, 0);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_setStatus(thread, 0);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
  }
  Arcadia_Tests_assertTrue(thread, angle == 0.f && axis->elements[0] == 1.f);
  Arcadia_ValueStack_popValues(thread, 3);
}

static void
testRoundTrip
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Real32Value values[] = { -2.f, 3.f, 6.f };
  Arcadia_Math_Vector3Real32* axis = Arcadia_Math_Vector3Real32_createWithValues(thread, values);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)axis);
  Arcadia_Math_QuaternionReal32* q = Arcadia_Math_QuaternionReal32_create(thread, 0.f, 0.f, 0.f, 1.f);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)q);
  Arcadia_Math_QuaternionReal32* r = Arcadia_Math_QuaternionReal32_create(thread, 0.f, 0.f, 0.f, 1.f);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)r);
  Arcadia_Math_Matrix4Real32* m = Arcadia_Math_Matrix4Real32_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)m);
  Arcadia_Real32Value angles[] = { 0.f, 0.001f, 37.f, -75.f, 180.f, -180.f, 270.f, 720.f };
  for (Arcadia_SizeValue i = 0; i < sizeof(angles) / sizeof(angles[0]); ++i) {
    for (Arcadia_SizeValue j = 0; j < 3; ++j) {
      axis->elements[j] = values[j];
    }
    Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, q, axis, angles[i]);
    Arcadia_Real32Value angle = -1.f;
    Arcadia_Math_QuaternionReal32_toAxisAngle(thread, q, axis, &angle);
    Arcadia_Tests_assertTrue(thread, angle >= 0.f && angle <= 180.f);
    Arcadia_Tests_assertTrue(thread, fabs(Arcadia_Math_Vector3Real32_getLength(thread, axis) - 1.f) < 1.e-6);
    if (fabs(angles[i]) == 180.f) {
      Arcadia_Tests_assertTrue(thread, angle == 180.f && axis->elements[0] > 0.f && q->elements[3] == 0.f);
    }
    Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, r, axis, angle);
    Arcadia_Real64Value dot = 0.;
    for (Arcadia_SizeValue j = 0; j < 4; ++j) {
      dot += (Arcadia_Real64Value)q->elements[j] * r->elements[j];
    }
    Arcadia_Tests_assertTrue(thread, fabs(fabs(dot) - 1.) < 1.e-6);
    Arcadia_Math_QuaternionReal32_toRotationMatrix(thread, q, m);
    for (Arcadia_SizeValue j = 0; j < 3; ++j) {
      for (Arcadia_SizeValue k = 0; k < 3; ++k) {
        axis->elements[k] = j == k ? 1.f : 0.f;
      }
      Arcadia_Math_QuaternionReal32_transformVector(thread, r, axis);
      for (Arcadia_SizeValue k = 0; k < 3; ++k) {
        Arcadia_Tests_assertTrue(thread, fabs(axis->elements[k] - m->elements[k][j]) < 2.e-6);
      }
    }
  }
  Arcadia_Real32Value scales[] = { FLT_MIN, FLT_MAX };
  for (Arcadia_SizeValue i = 0; i < 2; ++i) {
    q->elements[0] = 0.f;
    q->elements[1] = scales[i];
    q->elements[2] = 0.f;
    q->elements[3] = scales[i];
    Arcadia_Real32Value angle = -1.f;
    Arcadia_Math_QuaternionReal32_toAxisAngle(thread, q, axis, &angle);
    Arcadia_Tests_assertTrue(thread, fabs(angle - 90.f) < 1.e-4 && axis->elements[1] == 1.f);
    Arcadia_Math_QuaternionReal32_toRotationMatrix(thread, q, m);
    Arcadia_Tests_assertTrue(thread, fabs(m->elements[2][0] + 1.f) < 1.e-6);
    axis->elements[0] = scales[i];
    axis->elements[1] = 0.f;
    axis->elements[2] = 0.f;
    Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, r, axis, 90.f);
    Arcadia_Tests_assertTrue(thread, fabs(r->elements[0] - sqrt(0.5)) < 1.e-6);
  }
  Arcadia_ValueStack_popValues(thread, 4);
}

static void
testInvalid
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Math_QuaternionReal32* q = Arcadia_Math_QuaternionReal32_create(thread, 0.f, 0.f, 0.f, 1.f);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)q);
  Arcadia_Real32Value values[] = { 0.f, 0.f, 0.f };
  Arcadia_Math_Vector3Real32* axis = Arcadia_Math_Vector3Real32_createWithValues(thread, values);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)axis);
  Arcadia_Math_Matrix4Real32* m = Arcadia_Math_Matrix4Real32_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)m);
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  for (Arcadia_SizeValue i = 0; i < 16; ++i) {
    q->elements[0] = i == 9 ? NAN : 0.f;
    q->elements[1] = 0.f;
    q->elements[2] = i == 15 ? (Arcadia_Real32Value)sin(3.14159265358979323846 / 8.) : 0.f;
    q->elements[3] = i == 10 ? INFINITY : i == 11 ? 0.f : i == 15 ? (Arcadia_Real32Value)cos(3.14159265358979323846 / 8.) : 1.f;
    axis->elements[0] = i == 3 || i == 15 ? FLT_MAX : i == 4 ? NAN : 0.f;
    axis->elements[1] = i == 15 ? -FLT_MAX : 0.f;
    axis->elements[2] = i == 12 ? INFINITY : 0.f;
    Arcadia_Real32Value angle = -7.f;
    m->elements[0][0] = 42.f;
    Arcadia_JumpTarget target;
    Arcadia_Thread_pushJumpTarget(thread, &target);
    if (Arcadia_JumpTarget_save(&target)) {
      switch (i) {
        case 0: Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, NULL, axis, 90.f); break;
        case 1: Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, q, NULL, 90.f); break;
        case 2: Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, q, axis, 90.f); break;
        case 3: Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, q, axis, INFINITY); break;
        case 4: Arcadia_Math_QuaternionReal32_setFromAxisAngle(thread, q, axis, 90.f); break;
        case 5: Arcadia_Math_QuaternionReal32_toAxisAngle(thread, NULL, axis, &angle); break;
        case 6: Arcadia_Math_QuaternionReal32_toAxisAngle(thread, q, NULL, &angle); break;
        case 7: Arcadia_Math_QuaternionReal32_toAxisAngle(thread, q, axis, NULL); break;
        case 8: Arcadia_Math_QuaternionReal32_toRotationMatrix(thread, q, NULL); break;
        case 9: Arcadia_Math_QuaternionReal32_toAxisAngle(thread, q, axis, &angle); break;
        case 10: Arcadia_Math_QuaternionReal32_toRotationMatrix(thread, q, m); break;
        case 11: Arcadia_Math_QuaternionReal32_transformVector(thread, q, axis); break;
        case 12: Arcadia_Math_QuaternionReal32_transformVector(thread, q, axis); break;
        case 13: Arcadia_Math_QuaternionReal32_transformVector(thread, q, NULL); break;
        case 14: Arcadia_Math_QuaternionReal32_toRotationMatrix(thread, NULL, m); break;
        case 15: Arcadia_Math_QuaternionReal32_transformVector(thread, q, axis); break;
      }
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertTrue(thread, 0);
    } else {
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_setStatus(thread, 0);
      Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    }
    Arcadia_Tests_assertEqualSize(thread, depth, Arcadia_ValueStack_getSize(thread));
    Arcadia_Tests_assertTrue(thread, m->elements[0][0] == 42.f);
    if (i <= 4) {
      Arcadia_Tests_assertTrue(thread, q->elements[0] == 0.f && q->elements[1] == 0.f && q->elements[2] == 0.f && q->elements[3] == 1.f);
    }
    if (i == 15) {
      Arcadia_Tests_assertTrue(thread, axis->elements[0] == FLT_MAX && axis->elements[1] == -FLT_MAX && axis->elements[2] == 0.f);
    }
  }
  Arcadia_ValueStack_popValues(thread, 3);
}

static int
runRoundTrip
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testRoundTrip) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runInvalid
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testInvalid) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTests
  (
    void
  )
{
  if (!Arcadia_Tests_safeExecute(&test1)) {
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
    { "QuaternionTests", &runTests },
    { "RoundTrip", &runRoundTrip },
    { "InvalidRotation", &runInvalid },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
