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

set(this ${MyProjectName}.FontIO.Tests.CreateAtlasBitmapFontTests)

# Create test executable.
BeginProduct(${this} test)

SetFolder(${this} "FontIO")

OnSourceFile(${this} Arcadia.FontIO.Tests.CreateAtlasBitmapFontTests/Main.c)

OnModuleDependency(${this} ${MyProjectName}.FontIO PRIVATE)

OnModuleDependency(${this} ${MyProjectName}.Testing PRIVATE)
set(${this}.TestArguments "${ARCADIA_FONT_TEST_FILE}")
EndProduct(${this})
