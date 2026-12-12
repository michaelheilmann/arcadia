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

set(this ${MyProjectName}.Ring1.Tests.InterfaceTypeTests)

# Create test executable.
BeginProduct(${this} test)

SetFolder(${this} "Runtime/Ring1")

OnSourceFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/Main.c)

OnSourceFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/Helper.c)
OnHeaderFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/Helper.h)

OnSourceFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceTypes.c)
OnHeaderFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceTypes.h)

OnSourceFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceOperation.c)
OnHeaderFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceOperation.h)

OnSourceFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceOperationOverride.c)
OnHeaderFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceOperationOverride.h)

OnSourceFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceImplementationMustBeClosedUnderAncestors.c)
OnHeaderFile(${this} Arcadia.Ring1.Tests.InterfaceTypeTests/InterfaceImplementationMustBeClosedUnderAncestors.h)

OnModuleDependency(${this} ${MyProjectName}.Ring1 PRIVATE)

OnModuleDependency(${this} ${MyProjectName}.Testing PRIVATE)
EndProduct(${this})
