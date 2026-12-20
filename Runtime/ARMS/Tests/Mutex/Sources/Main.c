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

#include "Arcadia/ARMS/Include.h"
#include "Arcadia/Testing/Include.h"
#include <stdlib.h>
#include <stdbool.h>

#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  #define WIN32_LEAN_AND_MEAN
  #include <Windows.h>
  #include <process.h>
#else
  #include <pthread.h>
  #include <errno.h>
  #include <time.h>
#endif

static int
lifecycle
  (
    void
  )
{
  Arcadia_ARMS_Mutex mutex = { 0 };
  for (int i = 0; i < 32; ++i) {
    if (Arcadia_ARMS_Mutex_initialize(&mutex) != Arcadia_ARMS_Status_Success ||
        Arcadia_ARMS_Mutex_lock(&mutex) != Arcadia_ARMS_Status_Success ||
        Arcadia_ARMS_Mutex_lock(&mutex) != Arcadia_ARMS_Status_Success ||
        Arcadia_ARMS_Mutex_unlock(&mutex) != Arcadia_ARMS_Status_Success ||
        Arcadia_ARMS_Mutex_unlock(&mutex) != Arcadia_ARMS_Status_Success ||
        Arcadia_ARMS_Mutex_uninitialize(&mutex) != Arcadia_ARMS_Status_Success ||
        mutex.pimpl) {
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}

static int
invalidState
  (
    void
  )
{
  Arcadia_ARMS_Mutex mutex = { 0 };
  if (Arcadia_ARMS_Mutex_initialize(NULL) != Arcadia_ARMS_Status_ArgumentValueInvalid ||
      Arcadia_ARMS_Mutex_lock(NULL) != Arcadia_ARMS_Status_ArgumentValueInvalid ||
      Arcadia_ARMS_Mutex_unlock(NULL) != Arcadia_ARMS_Status_ArgumentValueInvalid ||
      Arcadia_ARMS_Mutex_uninitialize(NULL) != Arcadia_ARMS_Status_ArgumentValueInvalid ||
      Arcadia_ARMS_Mutex_lock(&mutex) != Arcadia_ARMS_Status_OperationInvalid ||
      Arcadia_ARMS_Mutex_unlock(&mutex) != Arcadia_ARMS_Status_OperationInvalid ||
      Arcadia_ARMS_Mutex_uninitialize(&mutex) != Arcadia_ARMS_Status_OperationInvalid ||
      Arcadia_ARMS_Mutex_initialize(&mutex) != Arcadia_ARMS_Status_Success ||
      Arcadia_ARMS_Mutex_initialize(&mutex) != Arcadia_ARMS_Status_OperationInvalid ||
      Arcadia_ARMS_Mutex_unlock(&mutex) != Arcadia_ARMS_Status_OperationInvalid ||
      Arcadia_ARMS_Mutex_uninitialize(&mutex) != Arcadia_ARMS_Status_Success) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

// A separate native synchronization channel observes the worker without relying on the mutex under test.
typedef struct Event {
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  HANDLE handle;
#else
  pthread_mutex_t mutex;
  pthread_cond_t condition;
  bool signaled;
#endif
} Event;

static void
eventInitialize
  (
    Event* event
  )
{
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  event->handle = CreateEventW(NULL, TRUE, FALSE, NULL);
  if (!event->handle) {
    exit(EXIT_FAILURE);
  }
#else
  if (pthread_mutex_init(&event->mutex, NULL) || pthread_cond_init(&event->condition, NULL)) {
    exit(EXIT_FAILURE);
  }
  event->signaled = false;
#endif
}

static void
eventSignal
  (
    Event* event
  )
{
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  if (!SetEvent(event->handle)) {
    exit(EXIT_FAILURE);
  }
#else
  if (pthread_mutex_lock(&event->mutex)) {
    exit(EXIT_FAILURE);
  }
  event->signaled = true;
  if (pthread_cond_signal(&event->condition) || pthread_mutex_unlock(&event->mutex)) {
    exit(EXIT_FAILURE);
  }
#endif
}

static bool
eventWait
  (
    Event* event,
    unsigned milliseconds
  )
{
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  DWORD result = WaitForSingleObject(event->handle, milliseconds);
  if (result != WAIT_OBJECT_0 && result != WAIT_TIMEOUT) {
    exit(EXIT_FAILURE);
  }
  return result == WAIT_OBJECT_0;
#else
  struct timespec deadline;
  if (timespec_get(&deadline, TIME_UTC) != TIME_UTC) {
    exit(EXIT_FAILURE);
  }
  deadline.tv_sec += milliseconds / 1000;
  deadline.tv_nsec += (long)(milliseconds % 1000) * 1000000L;
  if (deadline.tv_nsec >= 1000000000L) {
    ++deadline.tv_sec;
    deadline.tv_nsec -= 1000000000L;
  }
  if (pthread_mutex_lock(&event->mutex)) {
    exit(EXIT_FAILURE);
  }
  while (!event->signaled) {
    int result = pthread_cond_timedwait(&event->condition, &event->mutex, &deadline);
    if (result == ETIMEDOUT) {
      break;
    }
    if (result) {
      exit(EXIT_FAILURE);
    }
  }
  bool signaled = event->signaled;
  if (pthread_mutex_unlock(&event->mutex)) {
    exit(EXIT_FAILURE);
  }
  return signaled;
#endif
}

static void
eventUninitialize
  (
    Event* event
  )
{
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  if (!CloseHandle(event->handle)) {
    exit(EXIT_FAILURE);
  }
#else
  if (pthread_cond_destroy(&event->condition) || pthread_mutex_destroy(&event->mutex)) {
    exit(EXIT_FAILURE);
  }
#endif
}

typedef struct Worker {
  Arcadia_ARMS_Mutex* mutex;
  Event ready;
  Event finished;
  Arcadia_ARMS_Status nonOwnerStatus;
  Arcadia_ARMS_Status lockStatus;
  Arcadia_ARMS_Status unlockStatus;
} Worker;

#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
static unsigned __stdcall
#else
static void*
#endif
workerMain
  (
    void* context
  )
{
  Worker* worker = context;
  worker->nonOwnerStatus = Arcadia_ARMS_Mutex_unlock(worker->mutex);
  eventSignal(&worker->ready);
  worker->lockStatus = Arcadia_ARMS_Mutex_lock(worker->mutex);
  if (worker->lockStatus == Arcadia_ARMS_Status_Success ||
      worker->lockStatus == Arcadia_ARMS_Status_MutexAbandoned) {
    worker->unlockStatus = Arcadia_ARMS_Mutex_unlock(worker->mutex);
  }
  eventSignal(&worker->finished);
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  return 0;
#else
  return NULL;
#endif
}

static int
crossThreadExclusion
  (
    void
  )
{
  Arcadia_ARMS_Mutex mutex = { 0 };
  if (Arcadia_ARMS_Mutex_initialize(&mutex) ||
      Arcadia_ARMS_Mutex_lock(&mutex) ||
      Arcadia_ARMS_Mutex_lock(&mutex)) {
    return EXIT_FAILURE;
  }
  Worker worker = { .mutex = &mutex };
  eventInitialize(&worker.ready);
  eventInitialize(&worker.finished);
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  HANDLE thread = (HANDLE)_beginthreadex(NULL, 0, &workerMain, &worker, 0, NULL);
  if (!thread) {
    exit(EXIT_FAILURE);
  }
#else
  pthread_t thread;
  if (pthread_create(&thread, NULL, &workerMain, &worker)) {
    exit(EXIT_FAILURE);
  }
#endif
  // The worker has reached the acquisition boundary while the owner holds two levels.
  if (!eventWait(&worker.ready, 3000)) {
    exit(EXIT_FAILURE);
  }
  bool premature = eventWait(&worker.finished, 150);
  if (Arcadia_ARMS_Mutex_unlock(&mutex)) {
    exit(EXIT_FAILURE);
  }
  // Releasing only one recursive level must not admit another thread.
  premature = eventWait(&worker.finished, 150) || premature;
  if (Arcadia_ARMS_Mutex_unlock(&mutex)) {
    exit(EXIT_FAILURE);
  }
  if (!eventWait(&worker.finished, 3000)) {
    exit(EXIT_FAILURE);
  }
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
  if (WaitForSingleObject(thread, 3000) != WAIT_OBJECT_0 || !CloseHandle(thread)) {
    exit(EXIT_FAILURE);
  }
#else
  if (pthread_join(thread, NULL)) {
    exit(EXIT_FAILURE);
  }
#endif
  eventUninitialize(&worker.finished);
  eventUninitialize(&worker.ready);
  if (Arcadia_ARMS_Mutex_uninitialize(&mutex)) {
    return EXIT_FAILURE;
  }
  return !premature &&
         worker.nonOwnerStatus == Arcadia_ARMS_Status_OperationInvalid &&
         worker.lockStatus == Arcadia_ARMS_Status_Success &&
         worker.unlockStatus == Arcadia_ARMS_Status_Success ? EXIT_SUCCESS : EXIT_FAILURE;
}

#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
static unsigned __stdcall
abandonMutex
  (
    void* context
  )
{
  // Deliberately terminate the owning thread without releasing its acquisition.
  return Arcadia_ARMS_Mutex_lock(context) == Arcadia_ARMS_Status_Success ? 0 : 1;
}

static int
windowsAbandonment
  (
    void
  )
{
  Arcadia_ARMS_Mutex mutex = { 0 };
  if (Arcadia_ARMS_Mutex_initialize(&mutex)) {
    return EXIT_FAILURE;
  }
  HANDLE thread = (HANDLE)_beginthreadex(NULL, 0, &abandonMutex, &mutex, 0, NULL);
  DWORD result;
  if (!thread || WaitForSingleObject(thread, 3000) != WAIT_OBJECT_0 ||
      !GetExitCodeThread(thread, &result) || !CloseHandle(thread) || result) {
    exit(EXIT_FAILURE);
  }
  if (Arcadia_ARMS_Mutex_lock(&mutex) != Arcadia_ARMS_Status_MutexAbandoned ||
      Arcadia_ARMS_Mutex_unlock(&mutex) != Arcadia_ARMS_Status_Success ||
      Arcadia_ARMS_Mutex_lock(&mutex) != Arcadia_ARMS_Status_Success ||
      Arcadia_ARMS_Mutex_unlock(&mutex) != Arcadia_ARMS_Status_Success ||
      Arcadia_ARMS_Mutex_uninitialize(&mutex) != Arcadia_ARMS_Status_Success) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
#endif

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "Lifecycle", &lifecycle },
    { "InvalidState", &invalidState },
    { "CrossThreadExclusion", &crossThreadExclusion },
#if Arcadia_ARMS_Configuration_OperatingSystem_Windows == Arcadia_ARMS_Configuration_OperatingSystem
    { "WindowsAbandonment", &windowsAbandonment },
#endif
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
