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

#include "Arcadia.TemplateEngine/Scanner/Scanner.h"

#include <string.h>

#include "Arcadia/Logging/Include.h"
#include "Arcadia.TemplateEngine/Diagnostics/InvalidEncodingDiagnostic.h"
#include "Arcadia.TemplateEngine/Diagnostics/UnclosedCommentDiagnostic.h"
#include "Arcadia.TemplateEngine/Diagnostics/UnclosedStringLiteralDiagnostic.h"
#include "Arcadia.TemplateEngine/Diagnostics/UnexpectedSymbolDiagnostic.h"
#include "Arcadia.TemplateEngine/Diagnostics/UnexpectedWordDiagnostic.h"

static void
Arcadia_TemplateEngine_Scanner_destruct
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
Arcadia_TemplateEngine_Scanner_visit
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
Arcadia_TemplateEngine_Scanner_constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
Arcadia_TemplateEngine_Scanner_initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_ScannerDispatch* self
  );

static Arcadia_Languages_Diagnostics*
Arcadia_TemplateEngine_Scanner_getDiagnosticsImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_UnicodeCodePointReader*
Arcadia_TemplateEngine_Scanner_getInputImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_Languages_StringTable*
Arcadia_TemplateEngine_Scanner_getStringTableImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_String*
Arcadia_TemplateEngine_Scanner_getWordTextImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_Integer32Value
Arcadia_TemplateEngine_Scanner_getWordTypeImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
Arcadia_TemplateEngine_Scanner_setInputImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_UnicodeCodePointReader* reader
  );

static void
Arcadia_TemplateEngine_Scanner_stepImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
Arcadia_TemplateEngine_Scanner_textStepImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
Arcadia_TemplateEngine_Scanner_directivesStepImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_BooleanValue
is
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_Natural32Value expectedCodePoint
  );

static void
scanInteger
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_BooleanValue
isLetter
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_BooleanValue
isDigit
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static Arcadia_BooleanValue
isUnderscore
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
scanName
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static void
scanString
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  );

static const Arcadia_ObjectType_Operations _objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&Arcadia_TemplateEngine_Scanner_constructImpl,
  .destruct = (Arcadia_Object_DestructCallbackFunction*)&Arcadia_TemplateEngine_Scanner_destruct,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&Arcadia_TemplateEngine_Scanner_visit,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&Arcadia_TemplateEngine_Scanner_initializeDispatchImpl,
};

static const Arcadia_TypeDescriptor_Operations _typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.TemplateEngine.Scanner", Arcadia_TemplateEngine_Scanner,
                         u8"Arcadia.Languages.Scanner", Arcadia_Languages_Scanner,
                         &_typeOperations);

static void
Arcadia_TemplateEngine_Scanner_destruct
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{/*Intentionally empty.*/}

static void
Arcadia_TemplateEngine_Scanner_visit
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  if (self->diagnostics) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->diagnostics);
  }
  if (self->stringTable) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->stringTable);
  }
  if (self->file) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->file);
  }
  if (self->inputFile) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->inputFile);
  }
  if (self->reader) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->reader);
  }
  if (self->temporary) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->temporary);
  }
  if (self->temporaryBuffer) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->temporaryBuffer);
  }
}

static void
Arcadia_TemplateEngine_Scanner_constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  Arcadia_EnterConstructor(Arcadia_TemplateEngine_Scanner);
  {
    Arcadia_ValueStack_pushNatural8Value(thread, 0);
    Arcadia_superTypeConstructor(thread, _type, self);
  }
  if (4 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }

  self->templateInput = Arcadia_BooleanValue_True;
  self->textMode = Arcadia_BooleanValue_True;
  self->inputFile = NULL;
  self->startOffset = self->endOffset = self->offset = 0;

  self->diagnostics = (Arcadia_Languages_Diagnostics*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 4, _Arcadia_Languages_Diagnostics_getType(thread));
  self->stringTable = Arcadia_Languages_StringTable_getOrCreate(thread);

  self->file = (Arcadia_String*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 3, _Arcadia_String_getType(thread));
  self->line = Arcadia_ValueStack_getNatural64Value(thread, 2);
  self->reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_UnicodeCodePointReader_getType(thread));

  self->temporaryBuffer = Arcadia_ByteArrayBuilder_create(thread);
  self->temporary = (Arcadia_Unicode_Encoder*)Arcadia_Unicode_UTF8Encoder_create(thread);
  self->wordType = Arcadia_TemplateEngine_WordType_StartOfInput;

  Arcadia_LeaveConstructor(Arcadia_TemplateEngine_Scanner);
}

static void
Arcadia_TemplateEngine_Scanner_initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_ScannerDispatch* self
  )
{
  ((Arcadia_Languages_ScannerDispatch*)self)->getDiagnostics = (Arcadia_Languages_Diagnostics * (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*)) & Arcadia_TemplateEngine_Scanner_getDiagnosticsImpl;
  ((Arcadia_Languages_ScannerDispatch*)self)->getInput = (Arcadia_UnicodeCodePointReader* (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*)) & Arcadia_TemplateEngine_Scanner_getInputImpl;
  ((Arcadia_Languages_ScannerDispatch*)self)->getStringTable = (Arcadia_Languages_StringTable * (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*)) & Arcadia_TemplateEngine_Scanner_getStringTableImpl;

  ((Arcadia_Languages_ScannerDispatch*)self)->getWordText = (Arcadia_String* (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*)) & Arcadia_TemplateEngine_Scanner_getWordTextImpl;
  ((Arcadia_Languages_ScannerDispatch*)self)->getWordType = (Arcadia_Integer32Value (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*)) & Arcadia_TemplateEngine_Scanner_getWordTypeImpl;

  ((Arcadia_Languages_ScannerDispatch*)self)->setInput = (void (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*, Arcadia_UnicodeCodePointReader*)) & Arcadia_TemplateEngine_Scanner_setInputImpl;
  ((Arcadia_Languages_ScannerDispatch*)self)->step = (void (*)(Arcadia_Thread*, Arcadia_Languages_Scanner*)) & Arcadia_TemplateEngine_Scanner_stepImpl;
}

static Arcadia_Languages_Diagnostics*
Arcadia_TemplateEngine_Scanner_getDiagnosticsImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{ return self->diagnostics; }

static Arcadia_UnicodeCodePointReader*
Arcadia_TemplateEngine_Scanner_getInputImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{ return self->reader; }

static Arcadia_Languages_StringTable*
Arcadia_TemplateEngine_Scanner_getStringTableImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{ return self->stringTable; }

static Arcadia_String*
Arcadia_TemplateEngine_Scanner_getWordTextImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  return Arcadia_String_create_pn(thread, Arcadia_RuntimeByteArray_create(thread,
    Arcadia_ByteArrayBuilder_getBytes(thread, self->temporaryBuffer),
    Arcadia_ByteArrayBuilder_getNumberOfBytes(thread, self->temporaryBuffer)));
}

static Arcadia_Integer32Value
Arcadia_TemplateEngine_Scanner_getWordTypeImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{ return self->wordType; }

static void
Arcadia_TemplateEngine_Scanner_setInputImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_UnicodeCodePointReader* reader
  )
{
  self->reader = reader;
  self->textMode = self->templateInput;
  self->startOffset = self->endOffset = self->offset = 0;
  self->inputFile = NULL;
  self->wordType = Arcadia_TemplateEngine_WordType_StartOfInput;
}

static void
lexicalError
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_SizeValue position,
    Arcadia_Languages_Diagnostic* diagnostic
  )
{
  diagnostic->inputFile = self->inputFile;
  diagnostic->inputPosition = Arcadia_Value_makeSizeValue(position);
  Arcadia_Languages_Diagnostics_add(thread, self->diagnostics, diagnostic);
  self->wordType = Arcadia_TemplateEngine_WordType_Error;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_LexicalError);
  Arcadia_Thread_jump(thread);
}

static void
invalidEncoding
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  lexicalError(thread, self, self->offset, (Arcadia_Languages_Diagnostic*)Arcadia_TemplateEngine_Diagnostics_InvalidEncodingDiagnostic_create(thread, Arcadia_Languages_DiagnosticType_Error));
}

static void
unexpectedSymbol
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_SizeValue position,
    Arcadia_Natural32Value symbol
  )
{
  lexicalError(thread, self, position, (Arcadia_Languages_Diagnostic*)Arcadia_TemplateEngine_Diagnostics_UnexpectedSymbolDiagnostic_create(thread, Arcadia_Languages_DiagnosticType_Error, symbol));
}

static void
advance
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  Arcadia_SizeValue start, length;
  Arcadia_UnicodeCodePointReader_getByteRange(thread, self->reader, &start, &length);
  self->offset = start + length;
  Arcadia_UnicodeCodePointReader_nextValue(thread, self->reader);
  if (Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    invalidEncoding(thread, self);
  }
}

static void
Arcadia_TemplateEngine_Scanner_textStepImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  // Deliver text one code point at a time to avoid consuming an opener
  // before the parser has received the preceding text.
  Arcadia_Natural32Value codePoint = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
  advance(thread, self);
  if (codePoint == '<' &&
      Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader) &&
      !Arcadia_UnicodeCodePointReader_hasError(thread, self->reader) &&
      Arcadia_UnicodeCodePointReader_getValue(thread, self->reader) == '@') {
    advance(thread, self);
    self->textMode = Arcadia_BooleanValue_False;
    self->wordType = Arcadia_TemplateEngine_WordType_StartOfDirective;
    return;
  }
  Arcadia_Unicode_Encoder_encodeCodePoints(thread, self->temporary, &codePoint, 1, self->temporaryBuffer);
  while (Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader) &&
         !Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    codePoint = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
    if (codePoint == '<') {
      break;
    }
    Arcadia_Unicode_Encoder_encodeCodePoints(thread, self->temporary, &codePoint, 1, self->temporaryBuffer);
    advance(thread, self);
  }
  self->wordType = Arcadia_TemplateEngine_WordType_Text;
}

static void
Arcadia_TemplateEngine_Scanner_directivesStepImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  Arcadia_Natural32Value current;
  for (;;) {
    self->startOffset = self->offset;
    if (Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
      invalidEncoding(thread, self);
    }
    if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader)) {
      self->wordType = Arcadia_TemplateEngine_WordType_EndOfInput;
      return;
    }
    current = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
    if (current == ' ' || current == '\t' || current == '\r' || current == '\n') {
      advance(thread, self);
      continue;
    }
    if (current != '/') {
      break;
    }
    advance(thread, self);
    if (is(thread, self, '/')) {
      advance(thread, self);
      while (Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader) &&
             !Arcadia_UnicodeCodePointReader_hasError(thread, self->reader) &&
             !is(thread, self, '\r') && !is(thread, self, '\n')) {
        advance(thread, self);
      }
    } else if (is(thread, self, '*')) {
      advance(thread, self);
      for (;;) {
        if (Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
          invalidEncoding(thread, self);
        }
        if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader)) {
          lexicalError(thread, self, self->offset, (Arcadia_Languages_Diagnostic*)Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic_create(thread, Arcadia_Languages_DiagnosticType_Error));
        }
        Arcadia_BooleanValue asterisk = is(thread, self, '*');
        advance(thread, self);
        if (asterisk && is(thread, self, '/')) {
          advance(thread, self);
          break;
        }
      }
    } else {
      self->wordType = Arcadia_TemplateEngine_WordType_Solidus;
      return;
    }
  }
  switch (current) {
    case '@': {
      advance(thread, self);
      if (!self->templateInput || !is(thread, self, '>')) {
        unexpectedSymbol(thread, self, self->startOffset, '@');
      }
      advance(thread, self);
      self->textMode = Arcadia_BooleanValue_True;
      self->wordType = Arcadia_TemplateEngine_WordType_EndOfDirective;
    } break;
    case '(': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_LeftParenthesis;
    } break;
    case ')': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_RightParenthesis;
    } break;
    case ';': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Semicolon;
    } break;
    case '"': {
      scanString(thread, self);
    } break;
    case ',': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Comma;
    } break;
    case '{': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_LeftCurlyBracket;
    } break;
    case '}': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_RightCurlyBracket;
    } break;
    case '[': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_LeftSquareBracket;
    } break;
    case ']': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_RightSquareBracket;
    } break;
    case ':': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Colon;
    } break;
    case '+': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Plus;
    } break;
    case '-': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Minus;
    } break;
    case '*': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Asterisk;
    } break;
    case '%': {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_Percent;
    } break;
    case '.': {
      advance(thread, self);
      if (is(thread, self, '.')) {
        advance(thread, self);
        self->wordType = Arcadia_TemplateEngine_WordType_Concatenate;
      } else {
        self->wordType = Arcadia_TemplateEngine_WordType_Period;
      }
    } break;
    case '<': {
      advance(thread, self);
      if (is(thread, self, '=')) {
        advance(thread, self);
        self->wordType = Arcadia_TemplateEngine_WordType_LessThanOrEqual;
      } else {
        self->wordType = Arcadia_TemplateEngine_WordType_LessThan;
      }
    } break;
    case '>': {
      advance(thread, self);
      if (is(thread, self, '=')) {
        advance(thread, self);
        self->wordType = Arcadia_TemplateEngine_WordType_GreaterThanOrEqual;
      } else {
        self->wordType = Arcadia_TemplateEngine_WordType_GreaterThan;
      }
    } break;
    case '=': {
      advance(thread, self);
      if (is(thread, self, '=')) {
        advance(thread, self);
        self->wordType = Arcadia_TemplateEngine_WordType_EqualTo;
      } else {
        self->wordType = Arcadia_TemplateEngine_WordType_Assign;
      }
    } break;
    case '!': {
      advance(thread, self);
      if (is(thread, self, '=')) {
        advance(thread, self);
        self->wordType = Arcadia_TemplateEngine_WordType_NotEqualTo;
      } else {
        unexpectedSymbol(thread, self, self->startOffset, '!');
      }
    } break;
    default: {
      if (isDigit(thread, self)) {
        scanInteger(thread, self);
      } else {
        scanName(thread, self);
      }
    } break;
  }
}

static void
Arcadia_TemplateEngine_Scanner_stepImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  Arcadia_ByteArrayBuilder_clear(thread, self->temporaryBuffer);
  if (self->wordType == Arcadia_TemplateEngine_WordType_Error || self->wordType == Arcadia_TemplateEngine_WordType_EndOfInput) {
    return;
  }
  self->startOffset = self->endOffset = self->offset;
  if (Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    invalidEncoding(thread, self);
  }
  if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader)) {
    self->wordType = Arcadia_TemplateEngine_WordType_EndOfInput;
    return;
  }
  if (!self->textMode) {
    Arcadia_TemplateEngine_Scanner_directivesStepImpl(thread, self);
  } else {
    Arcadia_TemplateEngine_Scanner_textStepImpl(thread, self);
  }
  self->endOffset = self->offset;
}

static Arcadia_BooleanValue
is
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_Natural32Value expectedCodePoint
  )
{
  if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader) ||
      Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    return Arcadia_BooleanValue_False;
  }
  Arcadia_Natural32Value currentCodePoint = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
  return expectedCodePoint == currentCodePoint;
}

static Arcadia_BooleanValue
isLetter
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader) ||
      Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    return Arcadia_BooleanValue_False;
  }
  Arcadia_Natural32Value current = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
  return ('A' <= current && current <= 'Z')
      || ('a' <= current && current <= 'z');
}

static Arcadia_BooleanValue
isDigit
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader) ||
      Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    return Arcadia_BooleanValue_False;
  }
  Arcadia_Natural32Value current = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
  return ('0' <= current && current <= '9');
}

static Arcadia_BooleanValue
isUnderscore
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  return is(thread, self, '_');
}

static void
scanName
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  Arcadia_ByteArrayBuilder_clear(thread, self->temporaryBuffer);
  if (!isUnderscore(thread, self) && !isLetter(thread, self)) {
    unexpectedSymbol(thread, self, self->offset, Arcadia_UnicodeCodePointReader_getValue(thread, self->reader));
  }
  do {
    Arcadia_Natural32Value targetCodePoint = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
    Arcadia_Unicode_Encoder_encodeCodePoints(thread, self->temporary, &targetCodePoint, 1, self->temporaryBuffer);
    advance(thread, self);
  } while (isUnderscore(thread, self) || isLetter(thread, self) || isDigit(thread, self));
  Arcadia_SizeValue length = Arcadia_ByteArrayBuilder_getNumberOfBytes(thread, self->temporaryBuffer);
  const void* bytes = Arcadia_ByteArrayBuilder_getBytes(thread, self->temporaryBuffer);
  if (length == 4 && !memcmp(bytes, u8"void", 4)) {
    self->wordType = Arcadia_TemplateEngine_WordType_VoidLiteral;
    return;
  }
  if (length == 3 && !memcmp(bytes, u8"var", 3)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Var;
    return;
  }
  if (length == 9 && !memcmp(bytes, u8"procedure", 9)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Procedure;
    return;
  }
  if (length == 6 && !memcmp(bytes, u8"return", 6)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Return;
    return;
  }
  if (length == 2 && !memcmp(bytes, u8"if", 2)) {
    self->wordType = Arcadia_TemplateEngine_WordType_If;
    return;
  }
  if (length == 4 && !memcmp(bytes, u8"else", 4)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Else;
    return;
  }
  if (length == 5 && !memcmp(bytes, u8"while", 5)) {
    self->wordType = Arcadia_TemplateEngine_WordType_While;
    return;
  }
  if (length == 3 && !memcmp(bytes, u8"for", 3)) {
    self->wordType = Arcadia_TemplateEngine_WordType_For;
    return;
  }
  if (length == 2 && !memcmp(bytes, u8"in", 2)) {
    self->wordType = Arcadia_TemplateEngine_WordType_In;
    return;
  }
  if (length == 5 && !memcmp(bytes, u8"break", 5)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Break;
    return;
  }
  if (length == 8 && !memcmp(bytes, u8"continue", 8)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Continue;
    return;
  }
  if (length == 3 && !memcmp(bytes, u8"and", 3)) {
    self->wordType = Arcadia_TemplateEngine_WordType_And;
    return;
  }
  if (length == 2 && !memcmp(bytes, u8"or", 2)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Or;
    return;
  }
  if (length == 3 && !memcmp(bytes, u8"not", 3)) {
    self->wordType = Arcadia_TemplateEngine_WordType_Not;
    return;
  }
  if (length == 4 && !memcmp(bytes, u8"true", 4)) {
    self->wordType = Arcadia_TemplateEngine_WordType_BooleanLiteral;
    return;
  }
  if (length == 5 && !memcmp(bytes, u8"false", 5)) {
    self->wordType = Arcadia_TemplateEngine_WordType_BooleanLiteral;
    return;
  }
  self->wordType = Arcadia_TemplateEngine_WordType_Name;
}

static void
scanInteger
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  do {
    Arcadia_Natural32Value codePoint = Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
    Arcadia_Unicode_Encoder_encodeCodePoints(thread, self->temporary, &codePoint, 1, self->temporaryBuffer);
    advance(thread, self);
  } while (isDigit(thread, self));
  self->wordType = Arcadia_TemplateEngine_WordType_IntegerLiteral;
}

static Arcadia_Natural32Value
stringSymbol
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  if (Arcadia_UnicodeCodePointReader_hasError(thread, self->reader)) {
    invalidEncoding(thread, self);
  }
  if (!Arcadia_UnicodeCodePointReader_hasValue(thread, self->reader)) {
    lexicalError(thread, self, self->offset, (Arcadia_Languages_Diagnostic*)Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic_create(thread, Arcadia_Languages_DiagnosticType_Error, Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext_EndOfInput));
  }
  return Arcadia_UnicodeCodePointReader_getValue(thread, self->reader);
}

static void
unexpectedStringSymbol
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_Natural32Value symbol
  )
{
  unexpectedSymbol(thread, self, self->offset, symbol);
}

static Arcadia_Natural32Value
scanUnicodeEscape
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  advance(thread, self);
  Arcadia_Natural32Value current = stringSymbol(thread, self);
  if (current != '{') {
    unexpectedStringSymbol(thread, self, current);
  }
  advance(thread, self);
  Arcadia_Natural32Value value = 0;
  Arcadia_SizeValue count = 0;
  for (;;) {
    current = stringSymbol(thread, self);
    if (current == '}') {
      break;
    }
    Arcadia_Natural32Value digit = 0;
    if ('0' <= current && current <= '9') {
      digit = current - '0';
    } else if ('a' <= current && current <= 'f') {
      digit = current - 'a' + 10;
    } else if ('A' <= current && current <= 'F') {
      digit = current - 'A' + 10;
    } else {
      unexpectedStringSymbol(thread, self, current);
    }
    if (count == 6) {
      unexpectedStringSymbol(thread, self, current);
    }
    value = value * 16 + digit;
    ++count;
    advance(thread, self);
  }
  if (!count || value > Arcadia_Unicode_CodePoint_Last ||
      (0xd800 <= value && value <= 0xdfff)) {
    unexpectedStringSymbol(thread, self, current);
  }
  return value;
}

static void
scanString
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self
  )
{
  Arcadia_ByteArrayBuilder_clear(thread, self->temporaryBuffer);
  if (!is(thread, self, '"')) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  advance(thread, self);
  for (;;) {
    Arcadia_Natural32Value current = stringSymbol(thread, self);
    if (current == '"') {
      advance(thread, self);
      self->wordType = Arcadia_TemplateEngine_WordType_StringLiteral;
      return;
    }
    if (current == '\r' || current == '\n') {
      lexicalError(thread, self, self->offset, (Arcadia_Languages_Diagnostic*)Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic_create(thread, Arcadia_Languages_DiagnosticType_Error, Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext_EndOfLine));
    }
    if (current <= 0x1f) {
      unexpectedStringSymbol(thread, self, current);
    }
    Arcadia_Natural32Value value = current;
    if (current == '\\') {
      advance(thread, self);
      current = stringSymbol(thread, self);
      switch (current) {
        case '\\': value = '\\'; break;
        case '"': value = '"'; break;
        case 'b': value = '\b'; break;
        case 'f': value = '\f'; break;
        case 'n': value = '\n'; break;
        case 'r': value = '\r'; break;
        case 't': value = '\t'; break;
        case 'v': value = '\v'; break;
        case '0': value = 0; break;
        case 'u': value = scanUnicodeEscape(thread, self); break;
        default: unexpectedStringSymbol(thread, self, current); break;
      }
    }
    Arcadia_Unicode_Encoder_encodeCodePoints(thread, self->temporary, &value, 1, self->temporaryBuffer);
    advance(thread, self);
  }
}

Arcadia_TemplateEngine_Scanner*
Arcadia_TemplateEngine_Scanner_create
  (
    Arcadia_Thread* thread,
    Arcadia_Languages_Diagnostics* diagnostics,
    Arcadia_String* file,
	  Arcadia_Natural64Value line,
    Arcadia_UnicodeCodePointReader* reader
  )
{
  _Arcadia_BeginCreate(Arcadia_TemplateEngine_Scanner);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)diagnostics);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)file);
  Arcadia_ValueStack_pushNatural64Value(thread, line);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)reader);
  Arcadia_ValueStack_pushNatural8Value(thread, 4);
  _Arcadia_EndCreate(Arcadia_TemplateEngine_Scanner);
}

void
Arcadia_TemplateEngine_Scanner_setPosition
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_String* file,
    Arcadia_Natural64Value line
  )
{
  self->file = file;
  self->line = line;
}

void
Arcadia_TemplateEngine_Scanner_setTemplateInput
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Scanner* self,
    Arcadia_BooleanValue templateInput
  )
{
  if (self->wordType != Arcadia_TemplateEngine_WordType_StartOfInput) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  self->templateInput = templateInput;
  self->textMode = templateInput;
}
