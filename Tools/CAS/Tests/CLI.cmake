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

# CTest runs this script serially; use a fixed configuration-specific fixture
# and remove only the output owned by this invocation.
file(MAKE_DIRECTORY "${WORK_ROOT}")
set(output "${WORK_ROOT}/Zero.c")
file(REMOVE "${output}")

function(reject)
  execute_process(COMMAND "${CLI}" ${ARGN} RESULT_VARIABLE status OUTPUT_QUIET ERROR_QUIET)
  if(NOT status STREQUAL "1")
    message(FATAL_ERROR "Expected ordinary failure, got ${status}: ${ARGN}")
  endif()
endfunction()

execute_process(COMMAND "${CLI}" --help RESULT_VARIABLE status OUTPUT_VARIABLE help)
if(NOT status STREQUAL "0" OR NOT help MATCHES "Operations:")
  message(FATAL_ERROR "CLI help failed")
endif()
reject()
reject("--operation=\"multiply\"" --rows=2 --columns=4)
reject("--operation=\"zero\"" --rows=0 --columns=1)
reject("--operation=\"zero\"" --rows=65537 --columns=1)
reject("--operation=\"zero\"" --rows=2 --rows=2 --columns=1)
reject("--operation=\"unknown\"" --rows=1 --columns=1)
reject("--operation=\"identity\"" --rows=1 --columns=2)
reject("--operation=\"zero\"" --rows=1 --columns=1 --inner=1)
reject("--operation=\"zero\"" --rows=1x --columns=1)
reject("--operation=\"zero\"" --rows=1 --columns=1 --unknown)
reject("--operation=\"matrix-position\"" --rows=1 --columns=1)
reject("--operation=\"matrix-direction\"" --rows=3 --columns=4)
reject("--operation=\"vector-add\"" --rows=3 --columns=2)
execute_process(COMMAND "${CLI}" "--operation=\"zero\"" --rows=2 --columns=3
  RESULT_VARIABLE status OUTPUT_VARIABLE stdout)
execute_process(COMMAND "${CLI}" "--operation=\"zero\"" --rows=2 --columns=3
  "--output=\"${output}\"" RESULT_VARIABLE fileStatus)
if(NOT fileStatus STREQUAL "0" OR NOT EXISTS "${output}")
  message(FATAL_ERROR "CLI file output failed: ${fileStatus}")
endif()
file(READ "${output}" fileOutput)
string(REPLACE "\r\n" "\n" fileOutput "${fileOutput}")
if(NOT status STREQUAL "0" OR NOT stdout STREQUAL fileOutput)
  message(FATAL_ERROR "File/stdout mismatch")
endif()

file(REMOVE "${output}")
