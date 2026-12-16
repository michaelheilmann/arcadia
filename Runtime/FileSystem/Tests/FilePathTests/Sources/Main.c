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
#include <string.h>
#include "Arcadia/FileSystem/Include.h"

static void
checkNormalized
  (
    Arcadia_Thread* thread,
    char const* p,
    char const* q
  )
{
  Arcadia_String* filePathStringSource = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, p, strlen(p))));
  Arcadia_FilePath* filePath = Arcadia_FilePath_parseNative(thread, filePathStringSource);
  Arcadia_String* filePathStringTarget = Arcadia_FilePath_toNative(thread, filePath, Arcadia_BooleanValue_False);

  if (Arcadia_String_getNumberOfBytes(thread, filePathStringTarget) != strlen(q)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  }
  if (memcmp(Arcadia_String_getBytes(thread, filePathStringTarget), q, strlen(q))) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  }
}

static void
normalizationTests
  (
    Arcadia_Thread* thread
  )
{
  checkNormalized(thread, u8"a/..", ".");
  checkNormalized(thread, u8"a/b/../..", ".");
  checkNormalized(thread, u8".", ".");
  checkNormalized(thread, u8"./", ".");
}

static void
regressionTest1
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_String* u = Arcadia_String_createFromCxxString(thread, u8"./../../x/y");
  Arcadia_FilePath* v = Arcadia_FilePath_parseGeneric(thread, u);
  Arcadia_String* w = Arcadia_FilePath_toGeneric(thread, v);

  Arcadia_Value t = Arcadia_Value_makeObjectReferenceValue(w);
  Arcadia_Tests_assertTrue(thread, Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)u, &t));
}

static void
assertNativeConversionFails
  (
    Arcadia_Thread* thread,
    Arcadia_FilePath* path,
    Arcadia_BooleanValue appendZeroTerminator
  )
{
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FilePath_toNative(thread, path, appendZeroTerminator);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertTrue(thread, status == Arcadia_Status_ConversionFailed);
  }
}

static void
nativeNulConversionTests
  (
    Arcadia_Thread* thread
  )
{
  static const char inputs[][3] = {
    { 0, 'a', 'b' },
    { 'a', 0, 'b' },
    { 'a', 'b', 0 },
  };
  for (size_t i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
    Arcadia_String* input = Arcadia_String_create(thread, Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, inputs[i], sizeof(inputs[i]))));
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)input);
    Arcadia_FilePath* path = Arcadia_FilePath_parseGeneric(thread, input);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)path);
    Arcadia_String* generic = Arcadia_FilePath_toGeneric(thread, path);
    Arcadia_Tests_assertTrue(thread, Arcadia_String_getNumberOfBytes(thread, generic) == sizeof(inputs[i]));
    Arcadia_Tests_assertTrue(thread, !memcmp(Arcadia_String_getBytes(thread, generic), inputs[i], sizeof(inputs[i])));
    assertNativeConversionFails(thread, path, Arcadia_BooleanValue_False);
    assertNativeConversionFails(thread, path, Arcadia_BooleanValue_True);
    Arcadia_ValueStack_popValues(thread, 1);

    path = Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"a.txt"));
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)path);
    Arcadia_FilePath_addOrReplaceExtension(thread, path, input);
    generic = Arcadia_FilePath_toGeneric(thread, path);
    char expected[] = { 'a', '.', inputs[i][0], inputs[i][1], inputs[i][2] };
    Arcadia_Tests_assertTrue(thread, Arcadia_String_getNumberOfBytes(thread, generic) == sizeof(expected));
    Arcadia_Tests_assertTrue(thread, !memcmp(Arcadia_String_getBytes(thread, generic), expected, sizeof(expected)));
    assertNativeConversionFails(thread, path, Arcadia_BooleanValue_False);
    assertNativeConversionFails(thread, path, Arcadia_BooleanValue_True);
    Arcadia_ValueStack_popValues(thread, 2);
  }

  Arcadia_FilePath* path = Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"a.txt"));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)path);
  Arcadia_String* native = Arcadia_FilePath_toNative(thread, path, Arcadia_BooleanValue_False);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_getNumberOfBytes(thread, native) == 5);
  Arcadia_Tests_assertTrue(thread, !memcmp(Arcadia_String_getBytes(thread, native), "a.txt", 5));
  native = Arcadia_FilePath_toNative(thread, path, Arcadia_BooleanValue_True);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_getNumberOfBytes(thread, native) == 6);
  Arcadia_Tests_assertTrue(thread, !memcmp(Arcadia_String_getBytes(thread, native), "a.txt", 6));
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runNativeNulConversion
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&nativeNulConversionTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runNormalization
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&normalizationTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runParentTraversal
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&regressionTest1) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "Normalization", &runNormalization },
    { "ParentTraversal", &runParentTraversal },
    { "NativeNulConversion", &runNativeNulConversion },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
