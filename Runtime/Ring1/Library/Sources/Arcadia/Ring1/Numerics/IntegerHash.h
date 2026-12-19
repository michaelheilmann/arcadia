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

#if !defined(ARCADIA_RING1_NUMERICS_INTEGERHASH_H_INCLUDED)
#define ARCADIA_RING1_NUMERICS_INTEGERHASH_H_INCLUDED

#if !defined(ARCADIA_RING1_MODULE)
  #error("do not include directly, include the Ring1 aggregate header instead")
#endif

#include "Arcadia/Ring1/Include.h"

static inline Arcadia_Natural64Value
_Arcadia_integerHashMixLimp
  (
    Arcadia_Natural64Value hash,
    Arcadia_BigInteger_Limp limp
  )
{
  return (hash ^ limp) * UINT64_C(1099511628211);
}

static inline Arcadia_SizeValue
_Arcadia_integerHashFinish
  (
    Arcadia_Natural64Value hash,
    Arcadia_BooleanValue large,
    Arcadia_BooleanValue negative
  )
{
  if (large && sizeof(Arcadia_SizeValue) == 4) {
    hash ^= hash >> 32;
  }
  Arcadia_SizeValue result = (Arcadia_SizeValue)hash;
  return negative ? (Arcadia_SizeValue)0 - result : result;
}

#endif // ARCADIA_RING1_NUMERICS_INTEGERHASH_H_INCLUDED
