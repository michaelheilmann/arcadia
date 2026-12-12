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

set(MyTool ${MyProjectName}.PDLC.CLI)

if (NOT TARGET ${MyTool})

  BeginProduct(${MyTool} executable)

  SetFolder(${MyTool} "PDLC")

  OnConfigurationFile(${MyTool} ${CMAKE_CURRENT_BINARY_DIR}/Sources/Arcadia/PDLC/CLI/Configure.h ${CMAKE_CURRENT_SOURCE_DIR}/Sources/Arcadia/PDLC/CLI/Configure.h.i)

  OnSourceFile(${MyTool} Arcadia/PDLC/CLI/Main.c)
  OnSourceFile(${MyTool} Arcadia/PDLC/CLI/HelpSystem.c)
  OnHeaderFile(${MyTool} Arcadia/PDLC/CLI/HelpSystem.h)

  OnModuleDependency(${MyTool} ${MyProjectName}.PDLC PRIVATE)
  OnModuleDependency(${MyTool} ${MyProjectName}.DDL PRIVATE)
  OnModuleDependency(${MyTool} ${MyProjectName}.DDLS PRIVATE)

  EndProduct(${MyTool})

  set(COMMAND_LINE "--mil2c --configuration=\\\"${CMAKE_CURRENT_SOURCE_DIR}/../../Modules.pdl\\\"")
  set_target_properties(${MyTool} PROPERTIES VS_DEBUGGER_COMMAND_ARGUMENTS "${COMMAND_LINE}")

endif()
