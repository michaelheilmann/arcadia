# Arcadia
# Copyright (C) 2024-2026 Michael Heilmann
#
# This program is free software: you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation, either version 3 of the License, or (at your option) any
# later version.
#
# This program is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
# FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more
# details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 4.5.1)

set(this ${MyProjectName}.Engine.Examples.Showcase)

if (NOT TARGET ${this})
  #message(STATUS "${this}: ${MyProjectName}.Visuals.Implementation.OpenGL4.Enabled = ${${MyProjectName}.Visuals.Implementation.OpenGL4.Enabled}")
  set(${this}.Enabled FALSE)

  # This example requires at least one rendering backend.
  if (${${MyProjectName}.Engine.Visuals.Implementation.OpenGL4.Enabled})
    set(${this}.Enabled TRUE)
  endif()
  if (${${MyProjectName}.Engine.Visuals.Implementation.Direct3D12.Enabled})
    set(${this}.Enabled TRUE)
  endif()
  if (${${MyProjectName}.Engine.Visuals.Implementation.Vulkan.Enabled})
    set(${this}.Enabled TRUE)
  endif()

  BeginProduct(${this} executable)

  SetFolder(${this} "Engine/Examples")

  set(${this}.Windows.ResourceFile ${CMAKE_CURRENT_SOURCE_DIR}/Resources.rc)

  OnConfigurationFile(${this} ${CMAKE_CURRENT_BINARY_DIR}/Sources/Arcadia/Engine/Showcase/Configure.h ${CMAKE_CURRENT_SOURCE_DIR}/Sources/Arcadia/Engine/Showcase/Configure.h.i)

  OnSourceFile(${this} Arcadia/Engine/Showcase/Main.c)

  OnSourceFile(${this} Arcadia/Engine/Showcase/Navigation/Viewer3D.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Navigation/Viewer3D.h)
  OnSourceFile(${this} Arcadia/Engine/Showcase/Navigation/OrientationChangeInputEvent.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Navigation/OrientationChangeInputEvent.h)
  OnSourceFile(${this} Arcadia/Engine/Showcase/Navigation/PositionChangeInputEvent.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Navigation/PositionChangeInputEvent.h)

  OnSourceFile(${this} Arcadia/Engine/Showcase/Scenes/ArcadiaLogoScene.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Scenes/ArcadiaLogoScene.h)
  OnSourceFile(${this} Arcadia/Engine/Showcase/Scenes/MainScene.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Scenes/MainScene.h)
  OnSourceFile(${this} Arcadia/Engine/Showcase/Scenes/DemonstrationScene.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Scenes/DemonstrationScene.h)

  OnSourceFile(${this} Arcadia/Engine/Showcase/AssetUtilities.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/AssetUtilities.h)

  OnSourceFile(${this} Arcadia/Engine/Showcase/Screenshot.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Screenshot.h)

  OnSourceFile(${this} Arcadia/Engine/Showcase/Application.c)
  OnHeaderFile(${this} Arcadia/Engine/Showcase/Application.h)

  OnAssetsDirectory(${this} ${CMAKE_CURRENT_SOURCE_DIR}/Assets ${CMAKE_CURRENT_BINARY_DIR}/Assets)

  OnModuleDependency(${this} ${MyProjectName}.Engine PRIVATE)
  OnModuleDependency(${this} ${MyProjectName}.Engine.UI PRIVATE)
  OnModuleDependency(${this} ${MyProjectName}.ADL PRIVATE)
  OnModuleDependency(${this} ${MyProjectName}.DDL PRIVATE)
  OnModuleDependency(${this} ${MyProjectName}.Engine.Audials.Implementation PRIVATE)
  OnModuleDependency(${this} ${MyProjectName}.Engine.Visuals.Implementation PRIVATE)

  EndProduct(${this})

endif()
