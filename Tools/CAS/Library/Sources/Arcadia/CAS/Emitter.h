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

#if !defined(ARCADIA_CAS_EMITTER_H_INCLUDED)
#define ARCADIA_CAS_EMITTER_H_INCLUDED

#if !defined(ARCADIA_CAS_PRIVATE) || 1 != ARCADIA_CAS_PRIVATE
  #error("do not include `Arcadia/CAS/Emitter.h` directly, include `Arcadia/CAS/Include.h` instead")
#endif

#include "Arcadia/CAS/Expression.h"

// Emit a C expression. Names must be ASCII identifier spellings.
// The caller supplies identifiers valid in its C scope and roots the expression.
// Preserve grouping without algebraic reassociation.

Arcadia_String*
Arcadia_CAS_emitExpression
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
  );

#endif // ARCADIA_CAS_EMITTER_H_INCLUDED
