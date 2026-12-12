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

set(this ${MyProjectName}.CAS)
BeginProduct(${this} library)
SetFolder(${this} "Tools/CAS")
OnHeaderFile(${this} Arcadia/CAS/Include.h)
OnHeaderFile(${this} Arcadia/CAS/Expression.h)
OnSourceFile(${this} Arcadia/CAS/Expression.c)
OnModuleDependency(${this} ${MyProjectName}.Ring1 PUBLIC)
OnHeaderFile(${this} Arcadia/CAS/Matrix.h)
OnSourceFile(${this} Arcadia/CAS/Matrix.c)
OnModuleDependency(${this} ${MyProjectName}.Collections PRIVATE)
OnHeaderFile(${this} Arcadia/CAS/Emitter.h)
OnSourceFile(${this} Arcadia/CAS/Emitter.c)
OnHeaderFile(${this} Arcadia/CAS/Simplify.h)
OnSourceFile(${this} Arcadia/CAS/Simplify.c)
EndProduct(${this})
