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

#include "Arcadia/Ring1/Concurrency/Mutex.h"
#include <stdnoreturn.h>
#include <stdlib.h>

static noreturn void
unreachable
  (
    void
  )
{
  abort();
}

static Arcadia_Concurrency_Mutex_Result
mapStatus
  (
    Arcadia_ARMS_Status status
  )
{
  switch (status) {
    case Arcadia_ARMS_Status_Success:
      return Arcadia_Concurrency_Mutex_Result_Success;
    case Arcadia_ARMS_Status_ArgumentValueInvalid:
      return Arcadia_Concurrency_Mutex_Result_ArgumentInvalid;
    case Arcadia_ARMS_Status_AllocationFailed:
      return Arcadia_Concurrency_Mutex_Result_AllocationFailed;
    default:
      return Arcadia_Concurrency_Mutex_Result_EnvironmentFailed;
  }
}

Arcadia_Concurrency_Mutex_Result
Arcadia_Concurrency_Mutex_initialize
  (
    Arcadia_Concurrency_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_Concurrency_Mutex_Result_ArgumentInvalid;
  }
  if (mutex->pimpl) {
    return Arcadia_Concurrency_Mutex_Result_Initialized;
  }
  Arcadia_ARMS_Mutex impl = { mutex->pimpl };
  Arcadia_ARMS_Status status = Arcadia_ARMS_Mutex_initialize(&impl);
  mutex->pimpl = impl.pimpl;
  return mapStatus(status);
}

Arcadia_Concurrency_Mutex_Result
Arcadia_Concurrency_Mutex_uninitialize
  (
    Arcadia_Concurrency_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_Concurrency_Mutex_Result_ArgumentInvalid;
  }
  if (!mutex->pimpl) {
    return Arcadia_Concurrency_Mutex_Result_Success;
  }
  Arcadia_ARMS_Mutex impl = { mutex->pimpl };
  Arcadia_ARMS_Status status = Arcadia_ARMS_Mutex_uninitialize(&impl);
  mutex->pimpl = impl.pimpl;
  return mapStatus(status);
}

Arcadia_Concurrency_Mutex_Result
Arcadia_Concurrency_Mutex_lock
  (
    Arcadia_Concurrency_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_Concurrency_Mutex_Result_ArgumentInvalid;
  }
  Arcadia_ARMS_Mutex impl = { mutex->pimpl };
  Arcadia_ARMS_Status status = Arcadia_ARMS_Mutex_lock(&impl);
  if (status == Arcadia_ARMS_Status_MutexAbandoned) {
    Arcadia_ARMS_Status releaseStatus = Arcadia_ARMS_Mutex_unlock(&impl);
    if (releaseStatus != Arcadia_ARMS_Status_Success) {
      unreachable();
    }
  }
  return mapStatus(status);
}

Arcadia_Concurrency_Mutex_Result
Arcadia_Concurrency_Mutex_unlock
  (
    Arcadia_Concurrency_Mutex* mutex
  )
{
  if (!mutex) {
    return Arcadia_Concurrency_Mutex_Result_ArgumentInvalid;
  }
  Arcadia_ARMS_Mutex impl = { mutex->pimpl };
  Arcadia_ARMS_Status status = Arcadia_ARMS_Mutex_unlock(&impl);
  return mapStatus(status);
}
