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

function(Arcadia_readVersion path)
  if(NOT EXISTS "${path}" OR IS_DIRECTORY "${path}")
    message(FATAL_ERROR "Missing Arcadia VERSION file: ${path}")
  endif()
  file(READ "${path}" contents HEX)
  # Validate bytes before parsing, including the optional LF or CRLF terminator.
  if(NOT contents MATCHES "^(30|3[1-9](3[0-9])*)2e(30|3[1-9](3[0-9])*)2e(30|3[1-9](3[0-9])*)(0d0a|0a)?$")
    message(FATAL_ERROR "Invalid Arcadia VERSION file: ${path} (expected MAJOR.MINOR.PATCH)")
  endif()
  file(READ "${path}" version)
  string(REGEX REPLACE "[\r\n]+$" "" version "${version}")
  string(REPLACE "." ";" components "${version}")
  list(GET components 0 major)
  list(GET components 1 minor)
  list(GET components 2 patch)
  set(Arcadia_VERSION "${version}" PARENT_SCOPE)
  set(Arcadia_VERSION_MAJOR "${major}" PARENT_SCOPE)
  set(Arcadia_VERSION_MINOR "${minor}" PARENT_SCOPE)
  set(Arcadia_VERSION_PATCH "${patch}" PARENT_SCOPE)
endfunction()
