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

#define ARCADIA_FILESYSTEM_MODULE (1)
#include "Arcadia/FileSystem/Linux/createTemporaryFile.h"

#include "Arcadia/FileSystem/Include.h"

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux || \
    Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Cygwin

  #include <stdint.h> // SIZE_MAX
  #include <stdlib.h> // getenv, malloc, free
  #include <string.h> // memcpy, strlen
  #include <sys/stat.h> // stat
  #include <errno.h> // errno
  #include <linux/limits.h> // PATH_MAX
  #include <pwd.h> // struct passwd
  #include <sys/types.h>
  #include <fcntl.h>
  #include <unistd.h> // getcwd, STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO

#endif

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Linux || \
    Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Cygwin

Arcadia_FilePath*
Arcadia_DefaultFileSystem_getTemporaryDirectory
  (
    Arcadia_Thread* thread,
    Arcadia_DefaultFileSystem* self
  )
{
  const char* directory = getenv("TMPDIR");
  if (!directory || !directory[0]) {
    directory = "/tmp";
  }
  return Arcadia_FilePath_parseUnix(thread, Arcadia_String_createFromCxxString(thread, directory));
}

Arcadia_FilePath*
Arcadia_DefaultFileSystem_createTemporaryFileInDirectory
  (
    Arcadia_Thread* thread,
    Arcadia_DefaultFileSystem* self,
    Arcadia_FilePath* directory
  )
{
  static const char suffix[] = "/Arcadia.XXXXXX";
  Arcadia_String* native = Arcadia_FilePath_toNative(thread, directory, Arcadia_BooleanValue_True);
  const char* bytes = (const char*)Arcadia_String_getBytes(thread, native);
  size_t length = strlen(bytes);
  if (!length) {
    bytes = ".";
    length = 1;
  }
  if (length > SIZE_MAX - sizeof(suffix)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }
  char* path = malloc(length + sizeof(suffix));
  if (!path) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }
  memcpy(path, bytes, length);
  memcpy(path + length, suffix, sizeof(suffix));
  int fileDescriptor = mkstemp(path);
  if (-1 == fileDescriptor) {
    free(path);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  if (-1 == close(fileDescriptor)) {
    unlink(path);
    free(path);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FilePath* result = Arcadia_FilePath_parseUnix(thread, Arcadia_String_createFromCxxString(thread, path));
    Arcadia_Thread_popJumpTarget(thread);
    free(path);
    return result;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    unlink(path);
    free(path);
    Arcadia_Thread_jump(thread);
  }
}

#endif
