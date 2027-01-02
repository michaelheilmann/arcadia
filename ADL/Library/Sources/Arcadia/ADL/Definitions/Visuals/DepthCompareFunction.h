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

#if !defined(ARCADIA_ADL_DEFINITIONS_VISUALS_DEPTHCOMPAREFUNCTION_H_INCLUDED)
#define ARCADIA_ADL_DEFINITIONS_VISUALS_DEPTHCOMPAREFUNCTION_H_INCLUDED

#if !defined(ARCADIA_ADL_PRIVATE) || 1 != ARCADIA_ADL_PRIVATE
  #error("do not include `Arcadia/ADL/Definitions/Visuals/DepthCompareFunction.h` directly, include `Arcadia/ADL/Include.h` instead")
#endif

#include "Arcadia/Ring1/Include.h"

Arcadia_declareEnumerationType("Arcadia.ADL.DepthCompareFunction",
                               Arcadia_ADL_DepthCompareFunction);

enum Arcadia_ADL_DepthCompareFunction {

  Arcadia_ADL_DepthCompareFunction_Always = 0,

  Arcadia_ADL_DepthCompareFunction_Never = 1,

  Arcadia_ADL_DepthCompareFunction_Equal = 2,

  Arcadia_ADL_DepthCompareFunction_NotEqual = 3,

  Arcadia_ADL_DepthCompareFunction_LessThan = 4,

  Arcadia_ADL_DepthCompareFunction_LessThanOrEqualTo = 5,

  Arcadia_ADL_DepthCompareFunction_GreaterThan = 6,

  Arcadia_ADL_DepthCompareFunction_GreaterThanOrEqualTo = 7,

};

#endif // ARCADIA_ADL_DEFINITIONS_VISUALS_DEPTHCOMPAREFUNCTION_H_INCLUDED
