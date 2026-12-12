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

set(this ${MyProjectName}.VPL)

if (NOT TARGET ${this})

  BeginProduct(${this} library)

  SetFolder(${this} "VPL")

  OnConfigurationFile(${this} ${CMAKE_CURRENT_BINARY_DIR}/Sources/Arcadia/VPL/Configure.h ${CMAKE_CURRENT_SOURCE_DIR}/Sources/Arcadia/VPL/Configure.h.i)

  OnHeaderFile(${this} Arcadia/VPL/Text.h)
  OnHeaderFile(${this} Arcadia/VPL/TextInternal.h)
  OnSourceFile(${this} Arcadia/VPL/TextInternal.c)
  OnSourceFile(${this} Arcadia/VPL/TextScanner.c)
  OnSourceFile(${this} Arcadia/VPL/TextReader.c)
  OnSourceFile(${this} Arcadia/VPL/TextWriter.c)
  OnHeaderFile(${this} Arcadia/VPL/VerifiedModule.h)
  OnSourceFile(${this} Arcadia/VPL/VerifiedModule.c)
  OnHeaderFile(${this} Arcadia/VPL/Programs.h)
  OnSourceFile(${this} Arcadia/VPL/Programs.c)
  OnHeaderFile(${this} Arcadia/VPL/BuiltinPrograms.h GENERATED PRIVATE)
  OnInlayFile(${this} Arcadia/VPL/BuiltinPrograms.h.i PRIVATE)
  OnHeaderFile(${this} Arcadia/VPL/GLSL/ProgramArtifact.h)
  OnSourceFile(${this} Arcadia/VPL/GLSL/ProgramArtifact.c)
  OnHeaderFile(${this} Arcadia/VPL/GLSL/BackendInternal.h)
  OnSourceFile(${this} Arcadia/VPL/GLSL/Backend.c)
  OnSourceFile(${this} Arcadia/VPL/GLSL/NameResolver.c)
  OnSourceFile(${this} Arcadia/VPL/GLSL/Printer.c)
  OnSourceFile(${this} Arcadia/VPL/IR/ScalarType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ScalarType.h)
  OnSourceFile(${this} Arcadia/VPL/Include.c)
  OnHeaderFile(${this} Arcadia/VPL/Include.h)

  OnSourceFile(${this} Arcadia/VPL/IR/ArrayType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ArrayType.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ArrayUniform.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ArrayUniform.h)
  OnSourceFile(${this} Arcadia/VPL/IR/BinaryInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/BinaryInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Block.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Block.h)
  OnSourceFile(${this} Arcadia/VPL/IR/BranchTerminator.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/BranchTerminator.h)
  OnSourceFile(${this} Arcadia/VPL/IR/CallInstruction.c)
  OnSourceFile(${this} Arcadia/VPL/IR/CopyInstruction.c)
  OnSourceFile(${this} Arcadia/VPL/IR/Verifier.c)
  OnSourceFile(${this} Arcadia/VPL/IR/OutputVerification.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/OutputVerification.h)
  OnHeaderFile(${this} Arcadia/VPL/IR/Verifier.h)
  OnSourceFile(${this} Arcadia/VPL/Diagnostics/VerificationDiagnostic.c)
  OnHeaderFile(${this} Arcadia/VPL/Diagnostics/VerificationDiagnostic.h)
  OnHeaderFile(${this} Arcadia/VPL/IR/CopyInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/DiscardTerminator.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/DiscardTerminator.h)
  OnHeaderFile(${this} Arcadia/VPL/IR/CallInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ConditionalBranchTerminator.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ConditionalBranchTerminator.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ConstantValue.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ConstantValue.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ConstructInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ConstructInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/DeclareLocalInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/DeclareLocalInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Field.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Field.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Function.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Function.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Include.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Include.h)
  OnSourceFile(${this} Arcadia/VPL/IR/IndexInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/IndexInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Instruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Instruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/LoadInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/LoadInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/MatrixType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/MatrixType.h)
  OnSourceFile(${this} Arcadia/VPL/IR/MemberInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/MemberInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Module.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Module.h)
  OnSourceFile(${this} Arcadia/VPL/IR/RecordType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/RecordType.h)
  OnSourceFile(${this} Arcadia/VPL/IR/RecordUniform.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/RecordUniform.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ReferenceValue.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ObjectArguments.h)
  OnHeaderFile(${this} Arcadia/VPL/IR/MemberReferenceValue.h)
  OnSourceFile(${this} Arcadia/VPL/IR/MemberReferenceValue.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/IndexReferenceValue.h)
  OnSourceFile(${this} Arcadia/VPL/IR/IndexReferenceValue.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ReferenceValue.h)
  OnSourceFile(${this} Arcadia/VPL/IR/RegisterValue.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/RegisterValue.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ReturnTerminator.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ReturnTerminator.h)
  OnSourceFile(${this} Arcadia/VPL/IR/SamplerType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/SamplerType.h)
  OnSourceFile(${this} Arcadia/VPL/IR/ScalarUniform.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/ScalarUniform.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Stage.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Stage.h)
  OnSourceFile(${this} Arcadia/VPL/IR/StageIO.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/StageIO.h)
  OnSourceFile(${this} Arcadia/VPL/IR/StoreInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/StoreInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/SwizzleInstruction.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/SwizzleInstruction.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Terminator.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Terminator.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Type.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Type.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Uniform.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Uniform.h)
  OnSourceFile(${this} Arcadia/VPL/IR/Value.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/Value.h)
  OnSourceFile(${this} Arcadia/VPL/IR/VectorType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/VectorType.h)
  OnSourceFile(${this} Arcadia/VPL/IR/VoidType.c)
  OnHeaderFile(${this} Arcadia/VPL/IR/VoidType.h)

  OnSourceFile(${this} Arcadia/VPL/Diagnostics/Include.c)
  OnHeaderFile(${this} Arcadia/VPL/Diagnostics/Include.h)

  OnSourceFile(${this} Arcadia/VPL/GLSL/Include.c)
  OnHeaderFile(${this} Arcadia/VPL/GLSL/Include.h)

  OnSourceFile(${this} Arcadia/VPL/Context.c)
  OnHeaderFile(${this} Arcadia/VPL/Context.h)

  OnModuleDependency(${this} ${MyProjectName}.Languages)

  OnModuleDependency(${this} ${MyProjectName}.Ring2 PRIVATE)

  EndProduct(${this})

  set(programDirectory "${CMAKE_CURRENT_SOURCE_DIR}/Assets/Programs")
  set(programFiles
    "${programDirectory}/mesh-ambient-color.vpl"
    "${programDirectory}/vertex-ambient-color.vpl"
    "${programDirectory}/texture-ambient-color.vpl"
    "${programDirectory}/texture-vertex-ambient-color.vpl")
  add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/Sources/Arcadia/VPL/BuiltinPrograms.h"
    COMMAND "${CMAKE_COMMAND}"
      "-DINPUT_DIRECTORY=${programDirectory}"
      "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/Sources/Arcadia/VPL/BuiltinPrograms.h"
      "-DTEMPLATE_FILE=${CMAKE_CURRENT_SOURCE_DIR}/Sources/Arcadia/VPL/BuiltinPrograms.h.i"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/EmbedPrograms.cmake"
    DEPENDS ${programFiles} "${CMAKE_CURRENT_SOURCE_DIR}/EmbedPrograms.cmake"
      "${CMAKE_CURRENT_SOURCE_DIR}/Sources/Arcadia/VPL/BuiltinPrograms.h.i"
    COMMENT "Embedding canonical VPL material sources"
    VERBATIM)
  set_source_files_properties(${programFiles} PROPERTIES HEADER_FILE_ONLY TRUE)
  target_sources(${this} PRIVATE ${programFiles} "${CMAKE_CURRENT_SOURCE_DIR}/EmbedPrograms.cmake")
  source_group("Programs" FILES ${programFiles})

endif()
