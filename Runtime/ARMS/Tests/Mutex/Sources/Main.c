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
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
