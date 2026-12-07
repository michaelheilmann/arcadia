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

set(this ${MyProjectName}.Media)

if (NOT TARGET ${this})
  BeginProduct(${this} library)

  SetFolder(${this} "Media")

  OnConfigurationFile(${this} ${CMAKE_CURRENT_BINARY_DIR}/Sources/Arcadia/Media/Configure.h ${CMAKE_CURRENT_SOURCE_DIR}/Sources/Arcadia/Media/Configure.h.i)

  OnSourceFile(${this} Arcadia/Media/Geometry.c)
  OnSourceFile(${this} Arcadia/Media/Geometry.pdl)
  OnHeaderFile(${this} Arcadia/Media/Geometry.h)

  OnSourceFile(${this} Arcadia/Media/Include.c)
  OnHeaderFile(${this} Arcadia/Media/Include.h)
  OnHeaderFile(${this} Arcadia/Media/PixelValuesNatural8.h)
  OnHeaderFile(${this} Arcadia/Media/ColorPaletteNatural8.h)

  OnSourceFile(${this} Arcadia/Media/PixelBuffer.c)
  OnHeaderFile(${this} Arcadia/Media/PixelBuffer.h)
  OnSourceFile(${this} Arcadia/Media/PixelBufferComposite.c)
  OnHeaderFile(${this} Arcadia/Media/PixelBufferComposite.h)
  OnSourceFile(${this} Arcadia/Media/PixelBuffer.pdl)
  OnSourceFile(${this} Arcadia/Media/PixelFormat.c)
  OnHeaderFile(${this} Arcadia/Media/PixelFormat.h)
  OnSourceFile(${this} Arcadia/Media/PixelFormat.pdl)
  OnSourceFile(${this} Arcadia/Media/PixelFormatRuntime.c)
  OnSourceFile(${this} Arcadia/Media/PixelFormat/checkedCount.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelFormat/checkedCount.h)
  OnSourceFile(${this} Arcadia/Media/PixelFormat/getNumberOfBytes.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelFormat/getNumberOfBytes.h)
  OnSourceFile(${this} Arcadia/Media/PixelFormat/getNumberOfComponents.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelFormat/getNumberOfComponents.h)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperation.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelBufferOperation.h)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperation.pdl)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperations/CheckerboardFill.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelBufferOperations/CheckerboardFill.h)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperations/CheckerboardFill.pdl)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperations/Fill.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelBufferOperations/Fill.h)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperations/Fill.pdl)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperations/FillRuntime.c)
  OnSourceFile(${this} Arcadia/Media/PixelBufferOperations/requireDefinition.c.g)
  OnHeaderFile(${this} Arcadia/Media/PixelBufferOperations/requireDefinition.h)

  OnSourceFile(${this} Arcadia/Media/SampleBuffer.c)
  OnHeaderFile(${this} Arcadia/Media/SampleBuffer.h)
  OnSourceFile(${this} Arcadia/Media/SampleBuffer.pdl)
  OnSourceFile(${this} Arcadia/Media/SampleFormat.c)
  OnHeaderFile(${this} Arcadia/Media/SampleFormat.h)
  OnSourceFile(${this} Arcadia/Media/SampleFormat.pdl)
  OnSourceFile(${this} Arcadia/Media/SampleFormatRuntime.c)
  OnSourceFile(${this} Arcadia/Media/SampleFormat/getNumberOfBytes.c.g)
  OnHeaderFile(${this} Arcadia/Media/SampleFormat/getNumberOfBytes.h)
  OnSourceFile(${this} Arcadia/Media/SampleFormat/checkedByteCount.c.g)
  OnHeaderFile(${this} Arcadia/Media/SampleFormat/checkedByteCount.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Buffer.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/Buffer.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Buffer.pdl)
  OnSourceFile(${this} Arcadia/Media/DSP.c)
  OnHeaderFile(${this} Arcadia/Media/DSP.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Affine.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/Affine.h)
  OnSourceFile(${this} Arcadia/Media/DSP/BrownNoise.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/BrownNoise.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Gain.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/Gain.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Graph.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/Graph.h)
  OnSourceFile(${this} Arcadia/Media/DSP/LowPass.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/LowPass.h)
  OnSourceFile(${this} Arcadia/Media/DSP/SineWave.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/SineWave.h)
  OnSourceFile(${this} Arcadia/Media/DSP/SawtoothWave.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/SawtoothWave.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Mix.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/Mix.h)
  OnSourceFile(${this} Arcadia/Media/DSP/Multiply.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/Multiply.h)
  OnSourceFile(${this} Arcadia/Media/DSP/WhiteNoise.c)
  OnHeaderFile(${this} Arcadia/Media/DSP/WhiteNoise.h)

  OnSourceFile(${this} Arcadia/Media/Quantization.c)
  OnHeaderFile(${this} Arcadia/Media/Quantization.h)

  OnSourceFile(${this} Arcadia/Media/VertexBuffer.c)
  OnHeaderFile(${this} Arcadia/Media/VertexBuffer.h)

  OnSourceFile(${this} Arcadia/Media/VertexDescriptorBuilder.c.g)
  OnHeaderFile(${this} Arcadia/Media/VertexDescriptorBuilder.h)
  OnSourceFile(${this} Arcadia/Media/VertexDescriptorBuilder.pdl)
  OnSourceFile(${this} Arcadia/Media/VertexDescriptorBuilderRuntime.c)
  OnSourceFile(${this} Arcadia/Media/createVertexElements.c.g)
  OnHeaderFile(${this} Arcadia/Media/createVertexElements.h)
  OnSourceFile(${this} Arcadia/Media/vertexElementCount.c.g)
  OnHeaderFile(${this} Arcadia/Media/vertexElementCount.h)
  OnSourceFile(${this} Arcadia/Media/vertexElementEndAt.c.g)
  OnHeaderFile(${this} Arcadia/Media/vertexElementEndAt.h)
  OnSourceFile(${this} Arcadia/Media/createVertexDescriptor.c.g)
  OnHeaderFile(${this} Arcadia/Media/createVertexDescriptor.h)

  OnSourceFile(${this} Arcadia/Media/VertexDescriptor.c)
  OnHeaderFile(${this} Arcadia/Media/VertexDescriptor.h)
  OnSourceFile(${this} Arcadia/Media/VertexDescriptor.pdl)
  OnSourceFile(${this} Arcadia/Media/VertexDescriptor.module.c)
  OnHeaderFile(${this} Arcadia/Media/VertexDescriptor.module.h)

  OnSourceFile(${this} Arcadia/Media/VertexElementDescriptor.c)
  OnHeaderFile(${this} Arcadia/Media/VertexElementDescriptor.h)

  OnSourceFile(${this} Arcadia/Media/VertexElementSemantics.c)
  OnHeaderFile(${this} Arcadia/Media/VertexElementSemantics.h)
  OnSourceFile(${this} Arcadia/Media/VertexElementSemantics.pdl)
  OnSourceFile(${this} Arcadia/Media/VertexElementSyntactics.c)
  OnHeaderFile(${this} Arcadia/Media/VertexElementSyntactics.h)
  OnSourceFile(${this} Arcadia/Media/VertexElementSyntactics.pdl)

list(APPEND ${this}.Libraries ${MyProjectName}.ADL)
  list(APPEND ${this}.Libraries ${MyProjectName}.Collections)

  OnModuleDependency(${this} ${MyProjectName}.Math)

  EndProduct(${this})

endif()
