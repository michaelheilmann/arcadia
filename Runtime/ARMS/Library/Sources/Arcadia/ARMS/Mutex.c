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

#include "Arcadia/ARMS/Mutex.h"
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  #define WIN32_LEAN_AND_MEAN
  #include <Windows.h>
  typedef HANDLE NativeMutex;
#else
  #include <pthread.h>
  #include <errno.h>
  typedef pthread_mutex_t NativeMutex;
#endif

// Native cleanup must succeed for valid resources, even in release builds.
static void
requireSuccess
  (
    bool succeeded
  )
{
  assert(succeeded);
  if (!succeeded) {
    abort();
  }
}

Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_initialize
  (
    Arcadia_ARMS_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_ARMS_Status_ArgumentValueInvalid;
  }
  if (mutex->pimpl) {
    return Arcadia_ARMS_Status_OperationInvalid;
  }
  NativeMutex* impl = malloc(sizeof(NativeMutex));
  if (!impl) {
    return Arcadia_ARMS_Status_AllocationFailed;
  }
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  *impl = CreateMutexW(NULL, FALSE, NULL);
  if (!*impl) {
    free(impl);
    return Arcadia_ARMS_Status_EnvironmentFailed;
  }
#else
  pthread_mutexattr_t attr;
  if (pthread_mutexattr_init(&attr)) {
    free(impl);
    return Arcadia_ARMS_Status_EnvironmentFailed;
  }
  int result = pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
  if (!result) {
    result = pthread_mutex_init(impl, &attr);
  }
  requireSuccess(0 == pthread_mutexattr_destroy(&attr));
  if (result) {
    free(impl);
    return Arcadia_ARMS_Status_EnvironmentFailed;
  }
#endif
  mutex->pimpl = impl;
  return Arcadia_ARMS_Status_Success;
}

Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_uninitialize
  (
    Arcadia_ARMS_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_ARMS_Status_ArgumentValueInvalid;
  }
  if (!mutex->pimpl) {
    return Arcadia_ARMS_Status_OperationInvalid;
  }
  NativeMutex* impl = mutex->pimpl;
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  requireSuccess(0 != CloseHandle(*impl));
#else
  requireSuccess(0 == pthread_mutex_destroy(impl));
#endif
  free(impl);
  mutex->pimpl = NULL;
  return Arcadia_ARMS_Status_Success;
}

Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_lock
  (
    Arcadia_ARMS_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_ARMS_Status_ArgumentValueInvalid;
  }
  if (!mutex->pimpl) {
    return Arcadia_ARMS_Status_OperationInvalid;
  }
  NativeMutex* impl = mutex->pimpl;
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  DWORD result = WaitForSingleObject(*impl, INFINITE);
  if (result == WAIT_ABANDONED) {
    return Arcadia_ARMS_Status_MutexAbandoned;
  }
  if (result != WAIT_OBJECT_0) {
    return Arcadia_ARMS_Status_EnvironmentFailed;
  }
#else
  int result = pthread_mutex_lock(impl);
  if (result) {
    return result == EAGAIN ? Arcadia_ARMS_Status_OperationInvalid : Arcadia_ARMS_Status_EnvironmentFailed;
  }
#endif
  return Arcadia_ARMS_Status_Success;
}

Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_unlock
  (
    Arcadia_ARMS_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_ARMS_Status_ArgumentValueInvalid;
  }
  if (!mutex->pimpl) {
    return Arcadia_ARMS_Status_OperationInvalid;
  }
  NativeMutex* impl = mutex->pimpl;
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  if (!ReleaseMutex(*impl)) {
    if (GetLastError() == ERROR_NOT_OWNER) {
      return Arcadia_ARMS_Status_OperationInvalid;
    }
    requireSuccess(false);
  }
#else
  int result = pthread_mutex_unlock(impl);
  if (result) {
    if (result == EPERM) {
      return Arcadia_ARMS_Status_OperationInvalid;
    }
    requireSuccess(false);
  }
#endif
  return Arcadia_ARMS_Status_Success;
}
