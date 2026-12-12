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

set(this ${MyProjectName}.CAS.Tests)
BeginProduct(${this} test)
SetFolder(${this} "Tools/CAS")
OnSourceFile(${this} Arcadia.CAS.Tests/Main.c)
OnModuleDependency(${this} ${MyProjectName}.CAS PRIVATE)
OnModuleDependency(${this} ${MyProjectName}.Testing PRIVATE)
EndProduct(${this})

# Generate each fixture during the ordinary build, not during CTest.
set(generatedRoot "${CMAKE_CURRENT_BINARY_DIR}/Sources/Generated/$<CONFIG>")
set(generatedSources)
function(generate name operation rows columns)
  set(output "${generatedRoot}/${name}.c")
  add_custom_command(
    OUTPUT "${output}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${generatedRoot}"
    COMMAND $<TARGET_FILE:${MyProjectName}.CAS.CLI>
      "--operation=\"${operation}\"" "--rows=${rows}" "--columns=${columns}" ${ARGN}
      "--output=\"${output}\""
    DEPENDS ${MyProjectName}.CAS.CLI "${CMAKE_CURRENT_LIST_FILE}"
    VERBATIM
  )
  set(generatedSources ${generatedSources} "${output}" PARENT_SCOPE)
endfunction()

generate(ProductA multiply 2 4 --inner=3)
generate(ProductB multiply 4 3 --inner=2)
generate(MatrixVector matrix-vector 2 3)
generate(Determinant determinant 3 3)
generate(Adjugate adjugate 2 2)
generate(Identity identity 2 2)
generate(Zero zero 2 3)
generate(Add add 2 3)
generate(Subtract subtract 2 3)
generate(Scale scale 2 3)
generate(Transpose transpose 2 3)
generate(Dot dot 3 1)
generate(VectorMultiply vector-multiply 3 1)
generate(VectorDivide vector-divide 3 1)
generate(Cofactor cofactor 2 2)
generate(VectorZero vector-zero 3 1)
generate(VectorAdd vector-add 3 1)
generate(VectorSubtract vector-subtract 3 1)
generate(VectorScale vector-scale 3 1)
generate(Position matrix-position 4 4)
generate(Direction matrix-direction 4 4)

set(this ${MyProjectName}.CAS.Tests.GeneratedCode)
BeginProduct(${this} test)
SetFolder(${this} "Tools/CAS")
OnSourceFile(${this} Arcadia.CAS.Tests.GeneratedCode/Main.c)
list(APPEND ${this}.SourceFiles ${generatedSources})
OnModuleDependency(${this} ${MyProjectName}.Ring1 PRIVATE)
OnModuleDependency(${this} ${MyProjectName}.Testing PRIVATE)
EndProduct(${this})

set(this ${MyProjectName}.CAS.Tests.CLI)
BeginProduct(${this} test)
SetFolder(${this} "Tools/CAS")
set(${this}.TestScript "${CMAKE_CURRENT_SOURCE_DIR}/CLI.cmake")
set(${this}.TestDependencies ${MyProjectName}.CAS.CLI)
set(${this}.TestArguments
  "-DCLI=$<TARGET_FILE:${MyProjectName}.CAS.CLI>"
  "-DWORK_ROOT=${CMAKE_CURRENT_BINARY_DIR}/CLI/$<CONFIG>"
)
EndProduct(${this})
