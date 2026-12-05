// Arcadia
// Copyright (C) 2024-2026 Michael Heilmann
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "Arcadia/Testing/Include.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Arcadia/FontIO/Include.h"

static const char* g_fontFilePath = NULL;

static Arcadia_BooleanValue
fileExists
  (
    char const* path
  )
{
  FILE* file = fopen(path, "rb");
  if (!file) {
    return Arcadia_BooleanValue_False;
  }
  fclose(file);
  return Arcadia_BooleanValue_True;
}

static void
test1
  (
    Arcadia_Thread* thread
  )
{
  static const Arcadia_Natural32Value g_codePoints[] = { 'A', 'B', 'C', 'a', 'b', 'g', '0', '1' };
  static const Arcadia_SizeValue g_numberOfCodePoints = sizeof(g_codePoints) / sizeof(Arcadia_Natural32Value);
  static const Arcadia_Integer32Value g_pixelSize = 16;

  Arcadia_String* path = Arcadia_String_createFromCxxString(thread, g_fontFilePath);
  Arcadia_FontIO_AtlasBitmapFont* atlasBitmapFont = Arcadia_FontIO_AtlasBitmapFont_create(thread, path, g_pixelSize);

  Arcadia_Media_PixelBuffer* initialAtlas = Arcadia_FontIO_AtlasBitmapFont_getAtlas(thread, atlasBitmapFont);
  Arcadia_SizeValue initialSize = Arcadia_Media_PixelBuffer_getLineStride(thread, initialAtlas) *
    Arcadia_Media_PixelBuffer_getNumberOfRows(thread, initialAtlas);
  Arcadia_Tests_assertEqualSize(thread, 128 * 128 * 4, initialSize);
  Arcadia_Natural8Value initialBytes[128 * 128 * 4];
  Arcadia_Memory_copy(thread, initialBytes, Arcadia_ByteArray_getBytes(thread,
    Arcadia_Media_PixelBuffer_getPixelBytes(thread, initialAtlas)), initialSize);
  // Availability does not imply fallback rendering.
  Arcadia_Tests_assertTrue(thread, Arcadia_FontIO_AtlasBitmapFont_hasGlyph(thread, atlasBitmapFont, 0x41));
  Arcadia_Tests_assertFalse(thread, Arcadia_FontIO_AtlasBitmapFont_hasGlyph(thread, atlasBitmapFont, 0x10FFFF));
  static const Arcadia_Natural32Value g_invalidScalars[] = { 0xD800, 0xDFFF, 0x110000, 0xFFFFFFFF };
  for (Arcadia_SizeValue i = 0; i < sizeof(g_invalidScalars) / sizeof(g_invalidScalars[0]); ++i) {
    Arcadia_JumpTarget jumpTarget;
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      Arcadia_FontIO_AtlasBitmapFont_hasGlyph(thread, atlasBitmapFont, g_invalidScalars[i]);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
    } else {
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
      Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    }
  }

  Arcadia_Tests_assertTrue(thread, initialAtlas == Arcadia_FontIO_AtlasBitmapFont_getAtlas(thread, atlasBitmapFont));
  Arcadia_Tests_assertEqualBytes(thread, initialBytes, initialSize, Arcadia_ByteArray_getBytes(thread,
    Arcadia_Media_PixelBuffer_getPixelBytes(thread, initialAtlas)), initialSize);

  // (1) Get the information of the glyphs. This renders and packs them into the atlas.
  Arcadia_FontIO_AtlasGlyphInformation glyphInformations[8];
  for (Arcadia_SizeValue i = 0; i < g_numberOfCodePoints; ++i) {
    Arcadia_FontIO_AtlasBitmapFont_getGlyphInformation(thread, atlasBitmapFont, g_codePoints[i], &glyphInformations[i]);
    Arcadia_Tests_assertTrue(thread, glyphInformations[i].glyphInformation.width > 0);
    Arcadia_Tests_assertTrue(thread, glyphInformations[i].glyphInformation.height > 0);
  }

  // (2) The atlas must be large enough to contain all glyph images ...
  Arcadia_Media_PixelBuffer* atlas = Arcadia_FontIO_AtlasBitmapFont_getAtlas(thread, atlasBitmapFont);
  Arcadia_Tests_assertTrue(thread, NULL != atlas);
  for (Arcadia_SizeValue i = 0; i < g_numberOfCodePoints; ++i) {
    Arcadia_Tests_assertTrue(thread, glyphInformations[i].x >= 0);
    Arcadia_Tests_assertTrue(thread, glyphInformations[i].y >= 0);
    Arcadia_Tests_assertTrue(thread, glyphInformations[i].x + glyphInformations[i].glyphInformation.width <= Arcadia_Media_PixelBuffer_getNumberOfColumns(thread, atlas));
    Arcadia_Tests_assertTrue(thread, glyphInformations[i].y + glyphInformations[i].glyphInformation.height <= Arcadia_Media_PixelBuffer_getNumberOfRows(thread, atlas));
  }

  // (3) ... and the glyph images must not overlap.
  {
    static const Arcadia_Natural8Value g_padding = 1;
    for (Arcadia_SizeValue i = 0; i < g_numberOfCodePoints; ++i) {
      for (Arcadia_SizeValue j = i + 1; j < g_numberOfCodePoints; ++j) {
        Arcadia_BooleanValue overlaps =
          glyphInformations[i].x + glyphInformations[i].glyphInformation.width + g_padding > glyphInformations[j].x &&
          glyphInformations[j].x + glyphInformations[j].glyphInformation.width + g_padding > glyphInformations[i].x &&
          glyphInformations[i].y + glyphInformations[i].glyphInformation.height + g_padding > glyphInformations[j].y &&
          glyphInformations[j].y + glyphInformations[j].glyphInformation.height + g_padding > glyphInformations[i].y;
        Arcadia_Tests_assertTrue(thread, !overlaps);
      }
    }
  }

  // (4) Each glyph image within the atlas must contain at least one covered pixel.
  {
    Arcadia_SizeValue lineStride = Arcadia_Media_PixelBuffer_getLineStride(thread, atlas);
    Arcadia_Natural8Value const* bytes = Arcadia_ByteArray_getBytes(thread,
      Arcadia_Media_PixelBuffer_getPixelBytes(thread, atlas));
    for (Arcadia_SizeValue i = 0; i < g_numberOfCodePoints; ++i) {
      Arcadia_BooleanValue covered = Arcadia_BooleanValue_False;
      for (Arcadia_Integer32Value y = 0; y < glyphInformations[i].glyphInformation.height && !covered; ++y) {
        for (Arcadia_Integer32Value x = 0; x < glyphInformations[i].glyphInformation.width && !covered; ++x) {
          if (bytes[(size_t)(glyphInformations[i].y + y) * lineStride + (size_t)(glyphInformations[i].x + x) * 4 + 3] > 0) {
            covered = Arcadia_BooleanValue_True;
          }
        }
      }
      Arcadia_Tests_assertTrue(thread, covered == Arcadia_BooleanValue_True);
    }
  }

  // (5) Requesting an already packed glyph must return the same position.
  {
    Arcadia_FontIO_AtlasGlyphInformation glyphInformation;
    Arcadia_FontIO_AtlasBitmapFont_getGlyphInformation(thread, atlasBitmapFont, g_codePoints[0], &glyphInformation);
    Arcadia_Tests_assertTrue(thread, glyphInformation.x == glyphInformations[0].x);
    Arcadia_Tests_assertTrue(thread, glyphInformation.y == glyphInformations[0].y);
  }

  Arcadia_FontIO_AtlasGlyphInformation missing, repeated;
  Arcadia_FontIO_AtlasBitmapFont_getMissingGlyphInformation(thread, atlasBitmapFont, &missing);
  Arcadia_Media_PixelBuffer* missingAtlas = Arcadia_FontIO_AtlasBitmapFont_getAtlas(thread, atlasBitmapFont);
  Arcadia_FontIO_AtlasBitmapFont_getMissingGlyphInformation(thread, atlasBitmapFont, &repeated);
  Arcadia_Tests_assertEqualInteger64(thread, missing.x, repeated.x);
  Arcadia_Tests_assertEqualInteger64(thread, missing.y, repeated.y);
  Arcadia_Tests_assertEqualInteger64(thread, missing.glyphInformation.advanceX, repeated.glyphInformation.advanceX);
  Arcadia_Tests_assertTrue(thread, missingAtlas == Arcadia_FontIO_AtlasBitmapFont_getAtlas(thread, atlasBitmapFont));
  Arcadia_Tests_assertFalse(thread, Arcadia_FontIO_AtlasBitmapFont_hasGlyph(thread, atlasBitmapFont, 0x10FFFF));
  Arcadia_FontIO_AtlasBitmapFont_getGlyphInformation(thread, atlasBitmapFont, 'A', &repeated);
  Arcadia_Tests_assertTrue(thread, missing.x != repeated.x || missing.y != repeated.y);

  // Strict retrieval must independently reject an unmapped scalar.
  {
    Arcadia_JumpTarget jumpTarget;
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      Arcadia_FontIO_AtlasGlyphInformation missingInformation;
      Arcadia_FontIO_AtlasBitmapFont_getGlyphInformation(thread, atlasBitmapFont, 0x10FFFF, &missingInformation);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
    } else {
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
      Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    }
  }
}

static int
runTests
  (
    void
  )
{
  if (!g_fontFilePath) {
    // Fall back to well-known system fonts.
    static char const* g_fallbacks[] = {
      "C:/Windows/Fonts/arial.ttf",
      "C:/Windows/Fonts/segoeui.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    };
    for (size_t i = 0; i < sizeof(g_fallbacks) / sizeof(char const*); ++i) {
      if (fileExists(g_fallbacks[i])) {
        g_fontFilePath = g_fallbacks[i];
        break;
      }
    }
  }
  if (!g_fontFilePath || !fileExists(g_fontFilePath)) {
    fprintf(stderr, "skip: font file unavailable: %s\n", g_fontFilePath ? g_fontFilePath : "no system fallback found");
    return Arcadia_Testing_Skip;
  }
  if (!Arcadia_Tests_safeExecute(&test1)) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "CreateAtlasBitmapFontTests", &runTests },
  };
  // Retain the optional leading font path before the runner's arguments.
  if (argc > 1 && argv[1] && strncmp(argv[1], "--", 2)) {
    g_fontFilePath = argv[1];
    for (int i = 1; i < argc; ++i) argv[i] = argv[i + 1];
    --argc;
  }
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
