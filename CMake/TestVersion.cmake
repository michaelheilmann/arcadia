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

cmake_minimum_required(VERSION 3.29)
if(NOT DEFINED TEST_DIRECTORY)
  message(FATAL_ERROR "Specify -DTEST_DIRECTORY=<private test directory>")
endif()
file(MAKE_DIRECTORY "${TEST_DIRECTORY}/CMake")
file(COPY "${CMAKE_CURRENT_LIST_DIR}/ReadVersion.cmake"
          "${CMAKE_CURRENT_LIST_DIR}/ResolveVersion.cmake"
     DESTINATION "${TEST_DIRECTORY}/CMake")
function(checkVersion name contents expected)
  # Write exact fixture bytes on every host; file(WRITE) uses native newlines.
  set(style LF)
  if(ARGC GREATER 3)
    set(style "${ARGV3}")
  endif()
  if(contents MATCHES "\n$")
    file(CONFIGURE OUTPUT "${TEST_DIRECTORY}/VERSION" CONTENT "${contents}"
      @ONLY NEWLINE_STYLE ${style})
  else()
    file(WRITE "${TEST_DIRECTORY}/VERSION" "${contents}")
  endif()
  set(expectedContents "${contents}")
  if(style STREQUAL "CRLF")
    string(REPLACE "\n" "\r\n" expectedContents "${expectedContents}")
  endif()
  string(HEX "${expectedContents}" expectedBytes)
  file(READ "${TEST_DIRECTORY}/VERSION" actualBytes HEX)
  if(NOT actualBytes STREQUAL expectedBytes)
    message(FATAL_ERROR "${name}: fixture bytes ${actualBytes}, expected ${expectedBytes}")
  endif()
  file(REMOVE "${TEST_DIRECTORY}/result")
  execute_process(COMMAND "${CMAKE_COMMAND}" "-DVERSION_OUTPUT=${TEST_DIRECTORY}/result"
    -P "${TEST_DIRECTORY}/CMake/ResolveVersion.cmake"
    RESULT_VARIABLE status ERROR_VARIABLE error)
  if("${expected}" STREQUAL "invalid")
    if(status EQUAL 0 OR EXISTS "${TEST_DIRECTORY}/result" OR NOT error MATCHES "Invalid Arcadia VERSION")
      message(FATAL_ERROR "${name}: expected validation failure: ${error}")
    endif()
  else()
    if(NOT status EQUAL 0)
      message(FATAL_ERROR "${name}: ${error}")
    endif()
    file(READ "${TEST_DIRECTORY}/result" actual HEX)
    string(HEX "${expected}\n" expectedOutput)
    if(NOT actual STREQUAL expectedOutput)
      message(FATAL_ERROR "${name}: unexpected version: ${actual}")
    endif()
  endif()
endfunction()
checkVersion(normal "0.1.0\n" "0.1.0")
checkVersion(repeat "0.1.0\n" "0.1.0")
checkVersion(crlf "12.34.56\n" "12.34.56" CRLF)
checkVersion(noNewline "1.2.3" "1.2.3")
checkVersion(empty "" invalid)
checkVersion(leadingZero "01.2.3" invalid)
checkVersion(negative "-1.2.3" invalid)
checkVersion(extra "1.2.3.4" invalid)
checkVersion(short "1.2" invalid)
checkVersion(metadata "1.2.3+abc" invalid)
checkVersion(space "1.2.3 " invalid)
checkVersion(multiline "1.2.3\n\n" invalid)
file(REMOVE "${TEST_DIRECTORY}/VERSION" "${TEST_DIRECTORY}/result")
execute_process(COMMAND "${CMAKE_COMMAND}" "-DVERSION_OUTPUT=${TEST_DIRECTORY}/result"
  -P "${TEST_DIRECTORY}/CMake/ResolveVersion.cmake"
  RESULT_VARIABLE status ERROR_VARIABLE error)
if(status EQUAL 0 OR EXISTS "${TEST_DIRECTORY}/result" OR NOT error MATCHES "Missing Arcadia VERSION")
  message(FATAL_ERROR "missing: expected validation failure: ${error}")
endif()
