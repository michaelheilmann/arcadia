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

#if !defined(ARCADIA_RING1_BIGINTEGER_EQUALTO_H_INCLUDED)
#define ARCADIA_RING1_BIGINTEGER_EQUALTO_H_INCLUDED

#if !defined(ARCADIA_RING1_MODULE)
  #error("do not include directly, include `Arcadia/Ring1/Include.h` instead")
#endif

#include "Arcadia/Ring1/Boolean.h"
#include "Arcadia/Ring1/Integer16.h"
#include "Arcadia/Ring1/Integer32.h"
#include "Arcadia/Ring1/Integer64.h"
#include "Arcadia/Ring1/Integer8.h"
#include "Arcadia/Ring1/Natural16.h"
#include "Arcadia/Ring1/Natural32.h"
#include "Arcadia/Ring1/Natural64.h"
#include "Arcadia/Ring1/Natural8.h"
#include "Arcadia/Ring1/Real32.h"
#include "Arcadia/Ring1/Real64.h"
#include "Arcadia/Ring1/Size.h"

typedef struct Arcadia_BigInteger Arcadia_BigInteger;
typedef Arcadia_BigInteger* Arcadia_BigIntegerValue;

// Get if this BigInteger is equal to another BigInteger.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualTo
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_BigInteger* other
  );

// Get if this BigInteger is equal to an Integer16.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer16Value other
  );

// Get if this BigInteger is equal to an Integer32.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer32Value other
  );

// Get if this BigInteger is equal to an Integer64.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer64Value other
  );

// Get if this BigInteger is equal to an Integer8.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToInteger8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer8Value other
  );

// Get if this BigInteger is equal to a Natural16.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural16Value other
  );

// Get if this BigInteger is equal to a Natural32.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural32Value other
  );

// Get if this BigInteger is equal to a Natural64.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural64Value other
  );

// Get if this BigInteger is equal to a Natural8.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToNatural8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural8Value other
  );


// Compare this BigInteger with a Size without allocation.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToSize
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_SizeValue other
  );

// Exact comparison with a real, without allocating a temporary BigInteger.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToReal32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real32Value other
  );

// Exact comparison with a real, without allocating a temporary BigInteger.
Arcadia_BooleanValue
Arcadia_BigInteger_isEqualToReal64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real64Value other
  );

#endif // ARCADIA_RING1_BIGINTEGER_EQUALTO_H_INCLUDED
