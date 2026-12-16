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

#define ARCADIA_FILESYSTEM_MODULE (1)
#include "Arcadia/FileSystem/Include.h"
#include "Arcadia/FileSystem/Implementation/DefaultFileHandle.h"
#undef ARCADIA_FILESYSTEM_MODULE
#include "Arcadia/Ring2/Include.h"

#include <stdlib.h>
#include <string.h>

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux || \
    Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Cygwin
  #include <errno.h>
  #include <fcntl.h>
  #include <unistd.h>
#endif

static void
assertFileContents
  (
    Arcadia_Thread* thread,
    Arcadia_FileSystem* fileSystem,
    Arcadia_FilePath* filePath,
    char const* expected
  )
{
  Arcadia_ByteArrayBuilder* received = Arcadia_FileSystem_getFileContents(thread, fileSystem, filePath);
  Arcadia_Tests_assertTrue(thread, Arcadia_ByteArrayBuilder_isEqualTo_pn(thread, received, expected, strlen(expected)));
}

static void
setAndAssertFileContents
  (
    Arcadia_Thread* thread,
    Arcadia_FileSystem* fileSystem,
    Arcadia_FilePath* filePath,
    char const* expected
  )
{
  Arcadia_ByteArrayBuilder* contents = Arcadia_ByteArrayBuilder_create(thread);
  Arcadia_ByteArrayBuilder_insertBackBytes(thread, contents, expected, strlen(expected));
  Arcadia_FileSystem_setFileContents(thread, fileSystem, filePath, contents);
  assertFileContents(thread, fileSystem, filePath, expected);
}

static void
fileContentsTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  Arcadia_FilePath* filePath = Arcadia_FileSystem_createTemporaryFile(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)filePath);

  setAndAssertFileContents(thread, fileSystem, filePath, "");
  setAndAssertFileContents(thread, fileSystem, filePath, "Hello, World!\n");

  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, filePath);
  Arcadia_ValueStack_popValues(thread, 2);
}

static Arcadia_FilePath*
parsePath
  (
    Arcadia_Thread* thread,
    const char* text
  )
{
  return Arcadia_FilePath_parseNative(thread, Arcadia_String_createFromCxxString(thread, text));
}

static void
assertCreationFails
  (
    Arcadia_Thread* thread,
    Arcadia_FileSystem* fileSystem,
    Arcadia_FilePath* directory,
    Arcadia_Status expected
  )
{
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FilePath* path = Arcadia_FileSystem_createTemporaryFileInDirectory(thread, fileSystem, directory);
    Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, path);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertTrue(thread, status == expected);
  }
}

static void
temporaryFileSelectionTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  Arcadia_FilePath* directory = parsePath(thread, "explicit-temp");
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)directory);
  Arcadia_FileSystem_createDirectoryFile(thread, fileSystem, directory);
  Arcadia_FilePath* first = Arcadia_FileSystem_createTemporaryFileInDirectory(thread, fileSystem, directory);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)first);
  Arcadia_FilePath* second = Arcadia_FileSystem_createTemporaryFileInDirectory(thread, fileSystem, directory);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)second);
  Arcadia_Tests_assertTrue(thread, Arcadia_FileSystem_regularFileExists(thread, fileSystem, first));
  Arcadia_Tests_assertTrue(thread, Arcadia_FileSystem_regularFileExists(thread, fileSystem, second));
  Arcadia_Tests_assertTrue(thread, !Arcadia_FilePath_isEqualTo(thread, first, second));
  Arcadia_FilePath* parent = Arcadia_FilePath_getParent(thread, first);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)parent);
  Arcadia_Tests_assertTrue(thread, parent && Arcadia_FilePath_isEqualTo(thread, parent, directory));
  Arcadia_ValueStack_popValues(thread, 1);
  parent = Arcadia_FilePath_getParent(thread, second);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)parent);
  Arcadia_Tests_assertTrue(thread, parent && Arcadia_FilePath_isEqualTo(thread, parent, directory));
  Arcadia_ValueStack_popValues(thread, 1);
  assertFileContents(thread, fileSystem, first, "");
  assertFileContents(thread, fileSystem, second, "");
  setAndAssertFileContents(thread, fileSystem, first, "first");
  assertFileContents(thread, fileSystem, second, "");
  assertCreationFails(thread, fileSystem, first, Arcadia_Status_OperationFailed);
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, first);
  Arcadia_Tests_assertTrue(thread, !Arcadia_FileSystem_regularFileExists(thread, fileSystem, first));
  assertCreationFails(thread, fileSystem, first, Arcadia_Status_OperationFailed);
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, second);
  Arcadia_FileSystem_deleteDirectoryFile(thread, fileSystem, directory);
  Arcadia_ValueStack_popValues(thread, 4);
}

static void
temporaryDirectoryDiscoveryTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  Arcadia_FilePath* directory = Arcadia_FileSystem_getTemporaryDirectory(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)directory);
  Arcadia_FilePath* file = Arcadia_FileSystem_createTemporaryFile(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)file);
  Arcadia_FilePath* parent = Arcadia_FilePath_getParent(thread, file);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)parent);
  Arcadia_Tests_assertTrue(thread, parent && Arcadia_FilePath_isEqualTo(thread, parent, directory));
  assertFileContents(thread, fileSystem, file, "");
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, file);
  Arcadia_ValueStack_popValues(thread, 4);
}

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux
static void
temporaryDirectoryEnvironmentTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  // Only discovery is exercised with a missing directory or the shared /tmp.
  // Never create a file outside the isolated workspace.
  const char* values[] = { "missing-temp-directory", "", NULL };
  const char* expected[] = { "missing-temp-directory", "/tmp", "/tmp" };
  const char* original = getenv("TMPDIR");
  char* saved = original ? strdup(original) : NULL;
  Arcadia_Tests_assertTrue(thread, !original || saved);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
      Arcadia_Tests_assertTrue(thread, 0 == (values[i] ? setenv("TMPDIR", values[i], 1) : unsetenv("TMPDIR")));
      Arcadia_FilePath* directory = Arcadia_FileSystem_getTemporaryDirectory(thread, fileSystem);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)directory);
      Arcadia_String* native = Arcadia_FilePath_toNative(thread, directory, Arcadia_BooleanValue_False);
      Arcadia_Tests_assertTrue(thread, Arcadia_String_getNumberOfBytes(thread, native) == strlen(expected[i]));
      Arcadia_Tests_assertTrue(thread, !memcmp(Arcadia_String_getBytes(thread, native), expected[i], strlen(expected[i])));
      if (!i) {
        Arcadia_Tests_assertTrue(thread, !Arcadia_FileSystem_directoryFileExists(thread, fileSystem, directory));
        assertCreationFails(thread, fileSystem, directory, Arcadia_Status_OperationFailed);
      }
      Arcadia_ValueStack_popValues(thread, 1);
    }
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    if (saved) {
      setenv("TMPDIR", saved, 1);
    } else {
      unsetenv("TMPDIR");
    }
    free(saved);
    Arcadia_Thread_jump(thread);
  }
  int restored = saved ? setenv("TMPDIR", saved, 1) : unsetenv("TMPDIR");
  free(saved);
  Arcadia_Tests_assertTrue(thread, restored == 0);
  Arcadia_ValueStack_popValues(thread, 1);
}

static int
runTemporaryDirectoryEnvironment
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&temporaryDirectoryEnvironmentTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}
#endif

static int
runTemporaryFileSelection
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&temporaryFileSelectionTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTemporaryDirectoryDiscovery
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&temporaryDirectoryDiscoveryTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
assertClosed
  (
    Arcadia_Thread* thread,
    Arcadia_FileHandle* handle
  )
{
  Arcadia_Tests_assertTrue(thread, Arcadia_FileHandle_isClosed(thread, handle));
  Arcadia_Tests_assertTrue(thread, !Arcadia_FileHandle_isOpened(thread, handle));
  Arcadia_Tests_assertTrue(thread, !Arcadia_FileHandle_isOpenedForReading(thread, handle));
  Arcadia_Tests_assertTrue(thread, !Arcadia_FileHandle_isOpenedForWriting(thread, handle));
}

static void
fileHandleTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  Arcadia_FilePath* missing = Arcadia_FileSystem_createTemporaryFile(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)missing);
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, missing);
  Arcadia_FilePath* existing = Arcadia_FileSystem_createTemporaryFile(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)existing);
  Arcadia_FileHandle* handle = Arcadia_FileSystem_createFileHandle(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)handle);
  assertClosed(thread, handle);
  Arcadia_FileHandle_openForWriting(thread, handle, existing);
  Arcadia_Tests_assertTrue(thread, Arcadia_FileHandle_isOpenedForWriting(thread, handle));
  Arcadia_FileHandle_openForReading(thread, handle, existing);
  Arcadia_Tests_assertTrue(thread, Arcadia_FileHandle_isOpened(thread, handle));
  Arcadia_Tests_assertTrue(thread, Arcadia_FileHandle_isOpenedForReading(thread, handle));
  Arcadia_Tests_assertTrue(thread, !Arcadia_FileHandle_isOpenedForWriting(thread, handle));

  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FileHandle_openForReading(thread, handle, missing);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_Status_OperationFailed == Arcadia_Thread_getStatus(thread));
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  assertClosed(thread, handle);
  Arcadia_FileHandle_openForReading(thread, handle, existing);
  Arcadia_Tests_assertTrue(thread, Arcadia_FileHandle_isOpened(thread, handle));
  Arcadia_FileHandle_close(thread, handle);
  Arcadia_FileHandle_close(thread, handle);
  assertClosed(thread, handle);
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, existing);
  Arcadia_ValueStack_popValues(thread, 4);
}

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux || \
    Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Cygwin

static void
descriptorTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  Arcadia_FilePath* path = Arcadia_FileSystem_createTemporaryFile(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)path);
  Arcadia_FileHandle* handle = Arcadia_FileSystem_createFileHandle(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)handle);
  for (int fd = 0; fd <= 2; ++fd) {
    // Preserve the process stream even when an Arcadia operation jumps.
    int saved = fcntl(fd, F_DUPFD, 3);
    Arcadia_Tests_assertTrue(thread, saved != -1);
    Arcadia_JumpTarget jumpTarget;
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      if (fd == STDIN_FILENO) {
        Arcadia_FileHandle_openStandardInput(thread, handle);
      } else if (fd == STDOUT_FILENO) {
        Arcadia_FileHandle_openStandardOutput(thread, handle);
      } else {
        Arcadia_FileHandle_openStandardError(thread, handle);
      }
      Arcadia_FileHandle_close(thread, handle);
      Arcadia_Tests_assertTrue(thread, fcntl(fd, F_GETFD) != -1);
      Arcadia_Tests_assertTrue(thread, close(fd) == 0);
      Arcadia_FileHandle_openForReading(thread, handle, path);
      Arcadia_Tests_assertTrue(thread, fcntl(fd, F_GETFD) != -1);
      Arcadia_Tests_assertTrue(thread, Arcadia_FileHandle_isOpenedForReading(thread, handle));
      Arcadia_FileHandle_close(thread, handle);
      Arcadia_Tests_assertTrue(thread, fcntl(fd, F_GETFD) == -1 && errno == EBADF);
      Arcadia_Thread_popJumpTarget(thread);
    } else {
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_FileHandle_close(thread, handle);
      dup2(saved, fd);
      close(saved);
      Arcadia_Thread_jump(thread);
    }
    int restored = dup2(saved, fd);
    close(saved);
    Arcadia_Tests_assertTrue(thread, restored == fd);
  }
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, path);
  Arcadia_ValueStack_popValues(thread, 3);
}

static int
runDescriptorTests
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&descriptorTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

#endif

static void
handleDestructionTests
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fileSystem);
  Arcadia_FilePath* path = Arcadia_FileSystem_createTemporaryFile(thread, fileSystem);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)path);
  for (int destroy = 0; destroy <= 1; ++destroy) {
    Arcadia_FileHandle* handle = Arcadia_FileSystem_createFileHandle(thread, fileSystem);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)handle);
    Arcadia_FileHandle_openForReading(thread, handle, path);
#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Windows
    HANDLE nativeHandle = ((Arcadia_DefaultFileHandle*)handle)->fd;
    DWORD flags;
    Arcadia_Tests_assertTrue(thread, GetHandleInformation(nativeHandle, &flags));
#else
    int nativeHandle = ((Arcadia_DefaultFileHandle*)handle)->fd;
    Arcadia_Tests_assertTrue(thread, fcntl(nativeHandle, F_GETFD) != -1);
#endif
    if (!destroy) {
      Arcadia_FileHandle_close(thread, handle);
    }
    Arcadia_ValueStack_popValues(thread, 1);
    if (destroy) {
      Arcadia_Tests_assertTrue(thread, Arcadia_Status_Success == Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), true));
    }
#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Windows
    Arcadia_Tests_assertTrue(thread, !GetHandleInformation(nativeHandle, &flags) && GetLastError() == ERROR_INVALID_HANDLE);
#else
    Arcadia_Tests_assertTrue(thread, fcntl(nativeHandle, F_GETFD) == -1 && errno == EBADF);
#endif
  }
  for (int stream = 0; stream <= 2; ++stream) {
    for (int destroy = 0; destroy <= 1; ++destroy) {
      Arcadia_FileHandle* handle = Arcadia_FileSystem_createFileHandle(thread, fileSystem);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)handle);
      if (stream == 0) {
        Arcadia_FileHandle_openStandardInput(thread, handle);
      } else if (stream == 1) {
        Arcadia_FileHandle_openStandardOutput(thread, handle);
      } else {
        Arcadia_FileHandle_openStandardError(thread, handle);
      }
#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Windows
      HANDLE nativeHandle = ((Arcadia_DefaultFileHandle*)handle)->fd;
      DWORD flags;
      if (!nativeHandle || nativeHandle == INVALID_HANDLE_VALUE) {
        Arcadia_FileHandle_close(thread, handle);
        Arcadia_ValueStack_popValues(thread, 1);
        continue;
      }
      Arcadia_Tests_assertTrue(thread, GetHandleInformation(nativeHandle, &flags));
#else
      int nativeHandle = ((Arcadia_DefaultFileHandle*)handle)->fd;
      Arcadia_Tests_assertTrue(thread, fcntl(nativeHandle, F_GETFD) != -1);
#endif
      if (!destroy) {
        Arcadia_FileHandle_close(thread, handle);
      }
      Arcadia_ValueStack_popValues(thread, 1);
      if (destroy) {
        Arcadia_Tests_assertTrue(thread, Arcadia_Status_Success == Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), true));
      }
#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Windows
      Arcadia_Tests_assertTrue(thread, GetHandleInformation(nativeHandle, &flags));
#else
      Arcadia_Tests_assertTrue(thread, fcntl(nativeHandle, F_GETFD) != -1);
#endif
    }
  }
  Arcadia_FileSystem_deleteRegularFile(thread, fileSystem, path);
  Arcadia_ValueStack_popValues(thread, 2);
}

static int
runHandleDestructionTests
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&handleDestructionTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runFileHandleTests
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&fileHandleTests) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTests
  (
    void
  )
{
  if (!Arcadia_Tests_safeExecute(&fileContentsTests)) {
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
    { "FileContentsTests", &runTests },
    { "TemporaryFileSelection", &runTemporaryFileSelection },
    { "TemporaryDirectoryDiscovery", &runTemporaryDirectoryDiscovery },
#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux
    { "TemporaryDirectoryEnvironment", &runTemporaryDirectoryEnvironment },
#endif
    { "FileHandleLifecycle", &runFileHandleTests },
    { "FileHandleDestruction", &runHandleDestructionTests },
#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux || \
    Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Cygwin
    { "FileDescriptorOwnership", &runDescriptorTests },
#endif
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
