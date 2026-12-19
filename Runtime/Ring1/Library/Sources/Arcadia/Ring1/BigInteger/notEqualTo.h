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

#if !defined(ARCADIA_RING1_BIGINTEGER_NOTEQUALTO_H_INCLUDED)
#define ARCADIA_RING1_BIGINTEGER_NOTEQUALTO_H_INCLUDED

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

// Get if this BigInteger is not equal to another BigInteger.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualTo
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_BigInteger* other
  );

// Get if this BigInteger is not equual to the an Integer16.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer16Value other
  );

// Get if this BigInteger is not equal to the an Integer32.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer32Value other
  );

// Get if this BigInteger is not equal to the an Integer64.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer64Value other
  );

// Get if this BigInteger is not equal to the a Integer8.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToInteger8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Integer8Value other
  );

// Get if this BigInteger is not equal to the a Natural16.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural16
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural16Value other
  );

// Get if this BigInteger is not equal to the a Natural32.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural32Value other
  );

// Get if this BigInteger is not equal to the a Natural64.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural64Value other
  );

// Get if this BigInteger is not equal to the a Natural8.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToNatural8
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Natural8Value other
  );


// Compare this BigInteger with a Size without allocation.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToSize
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_SizeValue other
  );

// Exact comparison with a real, without allocating a temporary BigInteger.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToReal32
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real32Value other
  );

// Exact comparison with a real, without allocating a temporary BigInteger.
Arcadia_BooleanValue
Arcadia_BigInteger_notEqualToReal64
  (
    Arcadia_Thread* thread,
    Arcadia_BigInteger* self,
    Arcadia_Real64Value other
  );

#endif // ARCADIA_RING1_BIGINTEGER_NOTEQUALTO_H_INCLUDED
