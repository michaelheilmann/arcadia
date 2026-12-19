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

#if !defined(ARCADIA_ARMS_MUTEX_H_INCLUDED)
#define ARCADIA_ARMS_MUTEX_H_INCLUDED

#include "Arcadia/ARMS/StatusType.h"

/// Zero-initialize before first use. Do not copy initialized mutexes.
/// Initialization and destruction require exclusive access to the mutex.
/// Destruction requires no owner or waiter.
typedef struct Arcadia_ARMS_Mutex {
  void* pimpl;
} Arcadia_ARMS_Mutex;

/// Fallible. On failure, initially zero storage remains uninitialized.
Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_initialize
  (
    Arcadia_ARMS_Mutex* mutex
  );

/// Conditionally infallible. Requires an initialized, unlocked mutex with no concurrent users.
/// Unexpected native destruction failure terminates the process.
Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_uninitialize
  (
    Arcadia_ARMS_Mutex* mutex
  );

/// Fallible. Success and MutexAbandoned grant ownership; other results do not.
Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_lock
  (
    Arcadia_ARMS_Mutex* mutex
  );

/// Conditionally infallible. Requires ownership by the calling thread.
/// Unexpected native release failure terminates the process.
Arcadia_ARMS_Status
Arcadia_ARMS_Mutex_unlock
  (
    Arcadia_ARMS_Mutex* mutex
  );

#endif // ARCADIA_ARMS_MUTEX_H_INCLUDED
