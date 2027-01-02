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

#if !defined(ARCADIA_ADL_DEFINITIONS_VISUALS_INCLUDE_H_INCLUDED)
#define ARCADIA_ADL_DEFINITIONS_VISUALS_INCLUDE_H_INCLUDED

#if !defined(ARCADIA_ADL_PRIVATE) || 1 != ARCADIA_ADL_PRIVATE
  #error("do not include directly, include `Arcadia/ADL/Include.h` instead")
#endif
#include "Arcadia/ADL/Definition.h"

#include "Arcadia/ADL/Definitions/Visuals/CheckerboardFillOperationDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/BlendFunction.h"
#include "Arcadia/ADL/Definitions/Visuals/DepthCompareFunction.h"
#include "Arcadia/ADL/Definitions/Visuals/CullMode.h"
#include "Arcadia/ADL/Definitions/Visuals/WindingMode.h"
#include "Arcadia/ADL/Definitions/Visuals/BoxMeshGenerator.h"
#include "Arcadia/ADL/Definitions/Visuals/ColorDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/TextureAddressMode.h"
#include "Arcadia/ADL/Definitions/Visuals/TextureFilter.h"
#include "Arcadia/ADL/Definitions/Visuals/FillOperationDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/MaterialDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/ModelDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/MeshDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/MeshGenerator.h"
#include "Arcadia/ADL/Definitions/Visuals/PixelBufferDefinition.h"
#include "Arcadia/ADL/Definitions/Visuals/PlaneMeshGenerator.h"
#include "Arcadia/ADL/Definitions/Visuals/SphereMeshGenerator.h"
#include "Arcadia/ADL/Definitions/Visuals/TextureDefinition.h"

#endif  // ARCADIA_ADL_DEFINITIONS_VISUALS_INCLUDE_H_INCLUDED
