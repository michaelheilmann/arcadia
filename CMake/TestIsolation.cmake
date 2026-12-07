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

include_guard(GLOBAL)

function(Arcadia_workspacePath output root id)
  string(LENGTH "${id}" length)
  if(NOT IS_ABSOLUTE "${root}" OR NOT length EQUAL 14 OR NOT id MATCHES "^w-[0-9a-f]+$")
    message(FATAL_ERROR "Invalid private workspace metadata")
  endif()
  set(${output} "${root}/${id}" PARENT_SCOPE)
endfunction()

function(Arcadia_prepareWorkspace root id owner fixture destination caseName)
  Arcadia_workspacePath(directory "${root}" "${id}")
  if(fixture)
    if(NOT IS_DIRECTORY "${fixture}")
      message(FATAL_ERROR "Missing pristine fixture directory: ${fixture}")
    endif()
    string(REPLACE "\\" "/" destination "${destination}")
    if(IS_ABSOLUTE "${destination}" OR "${destination}" MATCHES "(^|/)\\.\\.(/|$)|:")
      message(FATAL_ERROR "Fixture destination must remain inside the private workspace")
    endif()
  endif()
  file(MAKE_DIRECTORY "${root}")
  file(LOCK "${root}/allocation.lock" GUARD FUNCTION TIMEOUT 30)
  if(EXISTS "${directory}" OR IS_SYMLINK "${directory}"
      OR EXISTS "${directory}.owner" OR IS_SYMLINK "${directory}.owner")
    message(FATAL_ERROR "Private workspace collision: ${directory}")
  endif()
  file(WRITE "${directory}.owner" "${owner}")
  file(MAKE_DIRECTORY "${directory}")
  message(STATUS "Arcadia test workspace: ${directory} (${caseName})")
  if(fixture)
    file(COPY "${fixture}/" DESTINATION "${directory}/${destination}")
  endif()
endfunction()

function(Arcadia_removeWorkspace root id owner caseName keep)
  Arcadia_workspacePath(directory "${root}" "${id}")
  if(NOT IS_DIRECTORY "${root}")
    return()
  endif()
  file(LOCK "${root}/allocation.lock" GUARD FUNCTION TIMEOUT 30)
  if(NOT EXISTS "${directory}.owner" OR IS_SYMLINK "${directory}.owner"
      OR IS_DIRECTORY "${directory}.owner")
    return()
  endif()
  file(READ "${directory}.owner" actualOwner)
  if(NOT "${actualOwner}" STREQUAL "${owner}")
    return()
  endif()
  if(IS_SYMLINK "${directory}" OR (EXISTS "${directory}" AND NOT IS_DIRECTORY "${directory}"))
    message(FATAL_ERROR "Invalid private workspace for cleanup: ${directory}")
  endif()
  if(keep AND IS_DIRECTORY "${directory}")
    foreach(attempt RANGE 1 32)
      string(RANDOM LENGTH 12 ALPHABET 0123456789abcdef suffix)
      set(saved "${root}/saved-${suffix}")
      if(NOT EXISTS "${saved}" AND NOT IS_SYMLINK "${saved}"
          AND NOT EXISTS "${saved}.case" AND NOT IS_SYMLINK "${saved}.case")
        file(RENAME "${directory}" "${saved}" NO_REPLACE RESULT result)
        if(NOT "${result}" STREQUAL "0")
          message(FATAL_ERROR "Unable to retain workspace: ${result}")
        endif()
        file(WRITE "${saved}.case" "${caseName}\n")
        message(STATUS "Retained Arcadia test workspace: ${saved}")
        break()
      endif()
    endforeach()
  else()
    file(REMOVE_RECURSE "${directory}")
  endif()
  if(EXISTS "${directory}" OR IS_SYMLINK "${directory}")
    message(FATAL_ERROR "Unable to release workspace: ${directory}")
  endif()
  file(REMOVE "${directory}.owner")
endfunction()
