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

if (NOT MyProjectIsDefined)
  if (NOT DEFINED MyProjectName)
    set(MyProjectName "Arcadia")
  endif()
  project(${MyProjectName})
  set(REPOSITORY_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
  include(${CMAKE_CURRENT_SOURCE_DIR}/CMake/all.cmake)
endif()

set(CPACK_PACKAGE_NAME "Arcadia")

set(CPACK_PACKAGE_VENDOR "Michael Heilmann")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Arcadia executable files")
set(CPACK_PACKAGE_CONTACT "contact@michaelheilmann.com")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://michaelheilmann.com/")

include("${CMAKE_CURRENT_SOURCE_DIR}/CMake/ReadVersion.cmake")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
Arcadia_readVersion("${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
set(CPACK_PACKAGE_VERSION "${Arcadia_VERSION}")
set(CPACK_PACKAGE_VERSION_MAJOR "${Arcadia_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${Arcadia_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${Arcadia_VERSION_PATCH}")

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(CPACK_INSTRUCTIONSETARCHITECTURE "x64")
elseif (CMAKE_SIZEOF_VOID_P EQUAL 4)
  set(CPACK_INSTRUCTIONSETARCHITECTURE "x86")
endif()

set(CPACK_PACKAGE_FILE_NAME ${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CMAKE_SYSTEM_NAME}-${CPACK_INSTRUCTIONSETARCHITECTURE})

# Prepend custom modules directory to module path.
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/CMake/Modules/")

# Detect the operating system.
Arcadia_DetectOperatingSystem(operatingSystem)

# Detect the instruction set architecture.
Arcadia_DetectInstructionSetArchitecture(instructionSetArchitecture)

# For windows, we need to define our dependencies directory.
if (operatingSystem STREQUAL Arcadia_OperatingSystem_Windows)
  # TODO: Make this an option.
  set(MyDependenciesDirectory "${CMAKE_CURRENT_BINARY_DIR}/.Dependencies")
  set(MyDependenciesGitHubReleasePrefix "https://github.com/michaelheilmann/arcadia-dependencies/releases/download/arcadia-dependencies-v1.0.67")

  # Install only the prebuilt dependencies for the configured target architecture.
  if(instructionSetArchitecture STREQUAL Arcadia_InstructionSetArchitecture_X64)
    set(MyDependenciesArchitecture "x64")
  elseif(instructionSetArchitecture STREQUAL Arcadia_InstructionSetArchitecture_X86)
    set(MyDependenciesArchitecture "x86")
  else()
    message(FATAL_ERROR "Unsupported instruction set architecture for Arcadia dependencies")
  endif()

  # Custom target that downloads and extracts the prebuilt dependencies.
  # Takes over the job of the `install-dependencies.ps1` script.
  # Build it explicitly, e.g. `cmake --target Arcadia.InstallDependencies`.
  add_custom_target(Arcadia.InstallDependencies
    COMMAND ${CMAKE_COMMAND}
            -D "MyDependenciesDirectory=${MyDependenciesDirectory}"
            -D "MyDependenciesGitHubReleasePrefix=${MyDependenciesGitHubReleasePrefix}"
            -D "MyDependenciesArchitecture=${MyDependenciesArchitecture}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/CMake/download-dependencies.cmake"
    COMMENT "Downloading and extracting the Arcadia dependencies ..."
    VERBATIM)
endif()

# Product version regression.
set(this ${MyProjectName}.Version.Tests)
BeginProduct(${this} test)
set(${this}.TestScript "${CMAKE_CURRENT_SOURCE_DIR}/CMake/TestVersion.cmake")
set(${this}.TestArguments "-DTEST_DIRECTORY=${CMAKE_CURRENT_BINARY_DIR}/Testing/Version")
EndProduct(${this})

# The runtime.
add_subdirectory(Runtime/ARMS)
add_subdirectory(Runtime/Ring1)
add_subdirectory(Runtime/Testing)
add_subdirectory(Runtime/Ring2)
add_subdirectory(Runtime/Collections)
add_subdirectory(Runtime/FileSystem)
add_subdirectory(Runtime/Print)
add_subdirectory(Runtime/Logging)

# Reusable networking infrastructure.
add_subdirectory(Network)

# The languages.
add_subdirectory(Languages)

# Data Definition Language and Data Definition Language Schema.
add_subdirectory(DDL)
add_subdirectory(DDLS)

# The Program Definition Language Compiler.
add_subdirectory(PDLC)
add_subdirectory(PDLC.CLI)

# Template Engine.
add_subdirectory(Tools/TemplateEngine)
add_subdirectory(Tools/PixelBufferGenerator)
add_subdirectory(Tools/Sanitizer)
add_subdirectory(Tools/CAS)

# Documentation.
add_subdirectory(Documentation)
add_dependencies(${MyProjectName}.Website.Generate ${MyProjectName}.CAS.BuildDocs)

# Games.
add_subdirectory(Games)

# Asset definition language.
add_subdirectory(ADL)

# Audials, Hapticals, Visuals.
add_subdirectory(VPL)
add_subdirectory(Media)
add_subdirectory(PixelBufferIO)
add_subdirectory(SampleBufferIO)
add_subdirectory(FontIO)
add_subdirectory(Engine/Text)
add_subdirectory(Engine/Engine)
add_subdirectory(Engine/UI)
add_subdirectory(Engine/Audials.Implementation)

# Software to be ported.
add_subdirectory(repository)

include(CMakePackageConfigHelpers)


# Generate a configuration file from the template.
configure_package_config_file(
  "CMake/ArcadiaConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/ArcadiaConfig.cmake"
  INSTALL_DESTINATION
  "."
)

# Install generated configuration file.
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/ArcadiaConfig.cmake"
  DESTINATION "."
)

# Export the targets.
install(EXPORT ArcadiaTargets FILE ArcadiaTargets.cmake
        DESTINATION "CMake" NAMESPACE Arcadia::)

include(CPack)
