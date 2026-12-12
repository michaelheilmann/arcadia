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

set(this ${MyProjectName}.Math.Tests.VectorTests)

# Create test executable.
BeginProduct(${this} test)

SetFolder(${this} "Math")

OnSourceFile(${this} Arcadia.Math.Tests.VectorTests/Main.c)
OnSourceFile(${this} Arcadia.Math.Tests.VectorTests/Vector2.c)
OnHeaderFile(${this} Arcadia.Math.Tests.VectorTests/Vector2.h)
OnSourceFile(${this} Arcadia.Math.Tests.VectorTests/ComponentMultiply.c)
OnHeaderFile(${this} Arcadia.Math.Tests.VectorTests/ComponentMultiply.h)
OnSourceFile(${this} Arcadia.Math.Tests.VectorTests/NormalizeOrZero.c)
OnHeaderFile(${this} Arcadia.Math.Tests.VectorTests/NormalizeOrZero.h)
OnSourceFile(${this} Arcadia.Math.Tests.VectorTests/NativeValues.c)
OnHeaderFile(${this} Arcadia.Math.Tests.VectorTests/NativeValues.h)
OnInlayFile(${this} Arcadia.Math.Tests.VectorTests/NativeValues.i)

OnModuleDependency(${this} ${MyProjectName}.Math PRIVATE)

OnModuleDependency(${this} ${MyProjectName}.Testing PRIVATE)
EndProduct(${this})
