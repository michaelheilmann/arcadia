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
#include "Arcadia/FileSystem/Windows/createTemporaryFile.h"

#include "Arcadia/FileSystem/FilePath.h"

#include <stdlib.h> // malloc, free

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Windows

  #define WIN32_LEAN_AND_MEAN
  #include <Windows.h>
  #include <Shlobj.h>

#endif

#if Arcadia_Configuration_OperatingSystem == Arcadia_Configuration_OperatingSystem_Windows

static Arcadia_FilePath*
parseWidePath
  (
    Arcadia_Thread* thread,
    const WCHAR* path
  )
{
  int length = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, path, -1, NULL, 0, NULL, NULL);
  if (!length) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  char* bytes = malloc(length);
  if (!bytes) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, path, -1, bytes, length, NULL, NULL)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_FilePath* result = Arcadia_FilePath_parseWindows(thread, Arcadia_String_createFromCxxString(thread, bytes));
    Arcadia_Thread_popJumpTarget(thread);
    free(bytes);
    return result;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    free(bytes);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_FilePath*
Arcadia_DefaultFileSystem_getTemporaryDirectory
  (
    Arcadia_Thread* thread,
    Arcadia_DefaultFileSystem* self
  )
{
  DWORD required = GetTempPathW(0, NULL);
  if (!required) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  WCHAR* path = malloc(sizeof(WCHAR) * required);
  if (!path) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    DWORD length = GetTempPathW(required, path);
    if (!length || length >= required) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_FilePath* result = parseWidePath(thread, path);
    Arcadia_Thread_popJumpTarget(thread);
    free(path);
    return result;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    free(path);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_FilePath*
Arcadia_DefaultFileSystem_createTemporaryFileInDirectory
  (
    Arcadia_Thread* thread,
    Arcadia_DefaultFileSystem* self,
    Arcadia_FilePath* directory
  )
{
  Arcadia_String* native = Arcadia_FilePath_toNative(thread, directory, Arcadia_BooleanValue_True);
  const char* bytes = (const char*)Arcadia_String_getBytes(thread, native);
  if (!bytes[0]) {
    bytes = ".";
  }
  // GetTempFileNameW requires a directory no longer than MAX_PATH - 14.
  WCHAR wideDirectory[MAX_PATH + 1];
  int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes, -1, wideDirectory, MAX_PATH + 1);
  if (!length || length - 1 > MAX_PATH - 14) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  WCHAR path[MAX_PATH + 1];
  if (!GetTempFileNameW(wideDirectory, L"Arc", 0, path)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FilePath* result = parseWidePath(thread, path);
    Arcadia_Thread_popJumpTarget(thread);
    return result;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    DeleteFileW(path);
    Arcadia_Thread_jump(thread);
  }
}

#endif
