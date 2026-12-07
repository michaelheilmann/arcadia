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
include("${ISOLATION_MODULE}")
string(RANDOM LENGTH 24 ALPHABET 0123456789abcdef unique)
set(root "${BUILD_ROOT}/isolation-check-${unique}")
set(inputs "${root}/Inputs")
file(MAKE_DIRECTORY "${inputs}/Nested")
file(WRITE "${inputs}/Nested/Type.pdl" "pristine")
file(WRITE "${inputs}/Blocked" "file, not directory")
set(firstRun w-000000000001)
set(secondRun w-000000000002)
set(debug "${root}/Debug/case")
set(release "${root}/Release/case")
Arcadia_prepareWorkspace("${debug}" "${firstRun}" owner1 "${inputs}" Assets First)
file(WRITE "${debug}/${firstRun}/Assets/Nested/Type.pdl" "mutated")
file(WRITE "${debug}/${firstRun}/Assets/Nested/Generated.h" "stale")
Arcadia_prepareWorkspace("${debug}" "${secondRun}" owner2 "${inputs}" Assets Second)
Arcadia_prepareWorkspace("${release}" "${firstRun}" owner1 "${inputs}" Assets First)
foreach(directory IN ITEMS "${debug}/${secondRun}" "${release}/${firstRun}")
  file(READ "${directory}/Assets/Nested/Type.pdl" contents)
  if(NOT contents STREQUAL "pristine" OR EXISTS "${directory}/Assets/Nested/Generated.h"
      OR IS_DIRECTORY "${directory}/Assets/Blocked")
    message(FATAL_ERROR "Fixture copy was stale or changed directory/file topology")
  endif()
endforeach()
file(READ "${inputs}/Nested/Type.pdl" contents)
if(NOT contents STREQUAL "pristine")
  message(FATAL_ERROR "Source fixture was modified")
endif()
Arcadia_removeWorkspace("${debug}" "${secondRun}" foreign Second FALSE)
if(NOT IS_DIRECTORY "${debug}/${secondRun}")
  message(FATAL_ERROR "Foreign owner removed a workspace")
endif()
Arcadia_removeWorkspace("${debug}" "${secondRun}" owner2 Second FALSE)
if(EXISTS "${debug}/${secondRun}" OR NOT EXISTS "${debug}/${firstRun}" OR NOT EXISTS "${release}/${firstRun}")
  message(FATAL_ERROR "Cleanup affected another workspace")
endif()
file(REMOVE_RECURSE "${root}")
message(STATUS "Case/configuration/invocation isolation, cleanup and pristine-copy checks passed")
