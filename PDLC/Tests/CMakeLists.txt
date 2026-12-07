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
include("${CMAKE_CURRENT_LIST_DIR}/GeneratedSources.cmake")
add_subdirectory(Support)

add_subdirectory(LineMap)
add_subdirectory(Diagnostics)
add_subdirectory(LexicalAnalysis)
add_subdirectory(SyntacticalAnalysis)
add_subdirectory(SemanticalAnalysis)
add_subdirectory(AST)
add_subdirectory(Backend)
add_subdirectory(ResourceModels)
add_subdirectory(CrossModules)
