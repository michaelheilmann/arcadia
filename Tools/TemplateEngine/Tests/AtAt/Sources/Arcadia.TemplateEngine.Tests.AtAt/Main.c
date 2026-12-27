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

#include <stdlib.h>
#include <string.h>

#include "Arcadia/Ring2/Include.h"
#include "Arcadia.TemplateEngine/Context.h"
#include "Arcadia.TemplateEngine/DependenciesContext.h"
#include "Arcadia.TemplateEngine/Environment.h"
#include "Arcadia.TemplateEngine/FileContext.h"
#include "Arcadia.TemplateEngine/Scanner/Scanner.h"

static void
atAtTest
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Context* context = Context_create(thread);

  context->sourceFilePath = Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"1.t"));
  context->targetFilePath = Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"1.txt"));
  context->dependenciesFilePath = Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"1.txt.dependencies"));

  context->stack = (Arcadia_Stack*)Arcadia_ArrayStack_create(thread);
  context->targetBuffer = Arcadia_ByteArrayBuilder_create(thread);
  context->target = (Arcadia_Unicode_Encoder*)Arcadia_Unicode_UTF8Encoder_create(thread);
  context->temporaryBuffer = Arcadia_ByteArrayBuilder_create(thread);
  context->temporary = (Arcadia_Unicode_Encoder*)Arcadia_Unicode_UTF8Encoder_create(thread);

  Context_onRun(thread, context);

  Arcadia_FileSystem_setFileContents(thread, fileSystem, context->targetFilePath, context->targetBuffer);
}

static int
runTests
  (
    void
  )
{
  if (!Arcadia_Tests_safeExecute(&atAtTest)) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

static void
scannerWordsTest
  (
    Arcadia_Thread* thread
  )
{
  static const char input[] = u8"<@ notable _ 001 -9223372036854775808 void var procedure return if else while for in break continue and or not true false { } [ ] : + - * % . .. < <= > >= = == != / /* @> */ // @>\r\n tail @>";
  static const struct {
    Arcadia_TemplateEngine_WordType type;
    const char* text;
  } expected[] = {
    { Arcadia_TemplateEngine_WordType_StartOfDirective, NULL },
    { Arcadia_TemplateEngine_WordType_Name, u8"notable" },
    { Arcadia_TemplateEngine_WordType_Name, u8"_" },
    { Arcadia_TemplateEngine_WordType_IntegerLiteral, u8"001" },
    { Arcadia_TemplateEngine_WordType_Minus, NULL },
    { Arcadia_TemplateEngine_WordType_IntegerLiteral, u8"9223372036854775808" },
    { Arcadia_TemplateEngine_WordType_VoidLiteral, u8"void" },
    { Arcadia_TemplateEngine_WordType_Var, u8"var" },
    { Arcadia_TemplateEngine_WordType_Procedure, u8"procedure" },
    { Arcadia_TemplateEngine_WordType_Return, u8"return" },
    { Arcadia_TemplateEngine_WordType_If, u8"if" },
    { Arcadia_TemplateEngine_WordType_Else, u8"else" },
    { Arcadia_TemplateEngine_WordType_While, u8"while" },
    { Arcadia_TemplateEngine_WordType_For, u8"for" },
    { Arcadia_TemplateEngine_WordType_In, u8"in" },
    { Arcadia_TemplateEngine_WordType_Break, u8"break" },
    { Arcadia_TemplateEngine_WordType_Continue, u8"continue" },
    { Arcadia_TemplateEngine_WordType_And, u8"and" },
    { Arcadia_TemplateEngine_WordType_Or, u8"or" },
    { Arcadia_TemplateEngine_WordType_Not, u8"not" },
    { Arcadia_TemplateEngine_WordType_BooleanLiteral, u8"true" },
    { Arcadia_TemplateEngine_WordType_BooleanLiteral, u8"false" },
    { Arcadia_TemplateEngine_WordType_LeftCurlyBracket, NULL },
    { Arcadia_TemplateEngine_WordType_RightCurlyBracket, NULL },
    { Arcadia_TemplateEngine_WordType_LeftSquareBracket, NULL },
    { Arcadia_TemplateEngine_WordType_RightSquareBracket, NULL },
    { Arcadia_TemplateEngine_WordType_Colon, NULL },
    { Arcadia_TemplateEngine_WordType_Plus, NULL },
    { Arcadia_TemplateEngine_WordType_Minus, NULL },
    { Arcadia_TemplateEngine_WordType_Asterisk, NULL },
    { Arcadia_TemplateEngine_WordType_Percent, NULL },
    { Arcadia_TemplateEngine_WordType_Period, NULL },
    { Arcadia_TemplateEngine_WordType_Concatenate, NULL },
    { Arcadia_TemplateEngine_WordType_LessThan, NULL },
    { Arcadia_TemplateEngine_WordType_LessThanOrEqual, NULL },
    { Arcadia_TemplateEngine_WordType_GreaterThan, NULL },
    { Arcadia_TemplateEngine_WordType_GreaterThanOrEqual, NULL },
    { Arcadia_TemplateEngine_WordType_Assign, NULL },
    { Arcadia_TemplateEngine_WordType_EqualTo, NULL },
    { Arcadia_TemplateEngine_WordType_NotEqualTo, NULL },
    { Arcadia_TemplateEngine_WordType_Solidus, NULL },
    { Arcadia_TemplateEngine_WordType_Name, u8"tail" },
    { Arcadia_TemplateEngine_WordType_EndOfDirective, NULL },
    { Arcadia_TemplateEngine_WordType_EndOfInput, NULL },
  };
  Context* context = Context_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)context);
  Arcadia_ByteArray* bytes = Arcadia_ByteArray_createByteArray(thread, Arcadia_RuntimeByteArray_create(thread, (const uint8_t*)input, sizeof(input) - 1));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)bytes);
  Arcadia_UnicodeCodePointReader* reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread, (Arcadia_ByteReader*)Arcadia_ByteArray_ByteReader_create(thread, bytes));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)reader);
  Arcadia_TemplateEngine_Scanner* scanner = Arcadia_TemplateEngine_Scanner_create(thread, context->diagnostics, Arcadia_String_createFromCxxString(thread, u8"scanner"), 0, reader);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)scanner);
  for (Arcadia_SizeValue i = 0; i < sizeof(expected) / sizeof(expected[0]); ++i) {
    Arcadia_Languages_Scanner_step(thread, (Arcadia_Languages_Scanner*)scanner);
    Arcadia_Tests_assertEqualInteger64(thread, expected[i].type, scanner->wordType);
    if (expected[i].text) {
      Arcadia_String* text = Arcadia_Languages_Scanner_getWordText(thread, (Arcadia_Languages_Scanner*)scanner);
      Arcadia_Tests_assertEqualBytes(thread, expected[i].text, strlen(expected[i].text), Arcadia_String_getBytes(thread, text), Arcadia_String_getNumberOfBytes(thread, text));
    }
  }
  Arcadia_ValueStack_popValues(thread, 4);
}

static void
scannerStringsTest
  (
    Arcadia_Thread* thread
  )
{
  static const char input[] = "\"\\b\\f\\n\\r\\t\\v\\0\\u{41}\\u{1f3EE}\\u{10FFFF}\\u{0}\\u{000041}\\\"\\\\\"";
  static const unsigned char expected[] = {
    8, 12, 10, 13, 9, 11, 0, 'A', 0xf0, 0x9f, 0x8f, 0xae,
    0xf4, 0x8f, 0xbf, 0xbf, 0, 'A', '"', '\\'
  };
  Context* context = Context_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)context);
  Arcadia_ByteArray* bytes = Arcadia_ByteArray_createByteArray(thread, Arcadia_RuntimeByteArray_create(thread, (const uint8_t*)input, sizeof(input) - 1));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)bytes);
  Arcadia_UnicodeCodePointReader* reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread, (Arcadia_ByteReader*)Arcadia_ByteArray_ByteReader_create(thread, bytes));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)reader);
  Arcadia_TemplateEngine_Scanner* scanner = Arcadia_TemplateEngine_Scanner_create(thread, context->diagnostics, Arcadia_String_createFromCxxString(thread, u8"scanner"), 0, reader);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)scanner);
  Arcadia_TemplateEngine_Scanner_setTemplateInput(thread, scanner, Arcadia_BooleanValue_False);
  Arcadia_Languages_Scanner_step(thread, (Arcadia_Languages_Scanner*)scanner);
  Arcadia_Tests_assertEqualInteger64(thread, Arcadia_TemplateEngine_WordType_StringLiteral, scanner->wordType);
  Arcadia_String* text = Arcadia_Languages_Scanner_getWordText(thread, (Arcadia_Languages_Scanner*)scanner);
  Arcadia_Tests_assertEqualBytes(thread, expected, sizeof(expected), Arcadia_String_getBytes(thread, text), Arcadia_String_getNumberOfBytes(thread, text));
  Arcadia_Tests_assertEqualInteger64(thread, 0, scanner->startOffset);
  Arcadia_Tests_assertEqualInteger64(thread, sizeof(input) - 1, scanner->endOffset);
  Arcadia_Languages_Scanner_step(thread, (Arcadia_Languages_Scanner*)scanner);
  Arcadia_Tests_assertEqualInteger64(thread, Arcadia_TemplateEngine_WordType_EndOfInput, scanner->wordType);
  Arcadia_ValueStack_popValues(thread, 4);
}

static int
runScannerStringsTest
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&scannerStringsTest) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runScannerWordsTest
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&scannerWordsTest) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
scannerModesTest
  (
    Arcadia_Thread* thread
  )
{
  static const char input[] = "\xc3\xa9\r\nA@> <@ \" @> <@ \" /* @> */ @><@ @>Z\n\r\xf0\x9f\x8f\xae";
  static const struct {
    Arcadia_TemplateEngine_WordType type;
    const char* text;
    Arcadia_SizeValue start, end;
  } expected[] = {
    { Arcadia_TemplateEngine_WordType_Text, "\xc3\xa9\r\nA@> ", 0, 8 },
    { Arcadia_TemplateEngine_WordType_StartOfDirective, NULL, 8, 10 },
    { Arcadia_TemplateEngine_WordType_StringLiteral, " @> <@ ", 11, 20 },
    { Arcadia_TemplateEngine_WordType_EndOfDirective, NULL, 30, 32 },
    { Arcadia_TemplateEngine_WordType_StartOfDirective, NULL, 32, 34 },
    { Arcadia_TemplateEngine_WordType_EndOfDirective, NULL, 35, 37 },
    { Arcadia_TemplateEngine_WordType_Text, "Z\n\r\xf0\x9f\x8f\xae", 37, 44 },
    { Arcadia_TemplateEngine_WordType_EndOfInput, NULL, 44, 44 },
  };
  Context* context = Context_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)context);
  Arcadia_ByteArray* bytes = Arcadia_ByteArray_createByteArray(thread, Arcadia_RuntimeByteArray_create(thread, (const uint8_t*)input, sizeof(input) - 1));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)bytes);
  // The byte array is not subject to host text-file newline translation.
  Arcadia_Languages_LineMap* lineMap = Arcadia_Languages_LineMap_create(thread, bytes);
  Arcadia_Tests_assertEqualInteger64(thread, 1, Arcadia_Languages_LineMap_getLine(thread, lineMap, 0));
  Arcadia_Tests_assertEqualInteger64(thread, 2, Arcadia_Languages_LineMap_getLine(thread, lineMap, 4));
  Arcadia_Tests_assertEqualInteger64(thread, 2, Arcadia_Languages_LineMap_getLine(thread, lineMap, 37));
  Arcadia_Tests_assertEqualInteger64(thread, 3, Arcadia_Languages_LineMap_getLine(thread, lineMap, 40));
  Arcadia_Tests_assertEqualInteger64(thread, 3, Arcadia_Languages_LineMap_getLine(thread, lineMap, 44));
  Arcadia_UnicodeCodePointReader* reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread, (Arcadia_ByteReader*)Arcadia_ByteArray_ByteReader_create(thread, bytes));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)reader);
  Arcadia_TemplateEngine_Scanner* scanner = Arcadia_TemplateEngine_Scanner_create(thread, context->diagnostics, Arcadia_String_createFromCxxString(thread, u8"scanner"), 0, reader);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)scanner);
  for (Arcadia_SizeValue i = 0; i < sizeof(expected) / sizeof(expected[0]); ++i) {
    Arcadia_Languages_Scanner_step(thread, (Arcadia_Languages_Scanner*)scanner);
    Arcadia_Tests_assertEqualInteger64(thread, expected[i].type, scanner->wordType);
    Arcadia_Tests_assertEqualInteger64(thread, expected[i].start, scanner->startOffset);
    Arcadia_Tests_assertEqualInteger64(thread, expected[i].end, scanner->endOffset);
    if (expected[i].text) {
      Arcadia_String* text = Arcadia_Languages_Scanner_getWordText(thread, (Arcadia_Languages_Scanner*)scanner);
      Arcadia_Tests_assertEqualBytes(thread, expected[i].text, strlen(expected[i].text), Arcadia_String_getBytes(thread, text), Arcadia_String_getNumberOfBytes(thread, text));
    }
  }
  Arcadia_ValueStack_popValues(thread, 4);
}

static int
runScannerModesTest
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&scannerModesTest) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "AtAt", &runTests },
    { "ScannerWords", &runScannerWordsTest },
    { "ScannerStrings", &runScannerStringsTest },
    { "ScannerModes", &runScannerModesTest },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
