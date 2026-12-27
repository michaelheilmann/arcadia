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

#if !defined(ARCADIA_TEMPLATEENGINE_SCANNER_WORDTYPE_H_INCLUDED)
#define ARCADIA_TEMPLATEENGINE_SCANNER_WORDTYPE_H_INCLUDED

#include "Arcadia/Ring2/Include.h"

Arcadia_declareEnumerationType(u8"Arcadia.TemplateEngine.WordType", Arcadia_TemplateEngine_WordType);

enum Arcadia_TemplateEngine_WordType {
  Arcadia_TemplateEngine_WordType_StartOfInput,
  Arcadia_TemplateEngine_WordType_EndOfInput,
  Arcadia_TemplateEngine_WordType_Error,

  Arcadia_TemplateEngine_WordType_AtLiteral,
  Arcadia_TemplateEngine_WordType_Name,
  Arcadia_TemplateEngine_WordType_StringLiteral,

  Arcadia_TemplateEngine_WordType_Comma,

  Arcadia_TemplateEngine_WordType_LeftCurlyBracket,
  Arcadia_TemplateEngine_WordType_LeftParenthesis,

  Arcadia_TemplateEngine_WordType_RightCurlyBracket,
  Arcadia_TemplateEngine_WordType_RightParenthesis,

  Arcadia_TemplateEngine_WordType_StartOfDirective,
  Arcadia_TemplateEngine_WordType_Text,
  Arcadia_TemplateEngine_WordType_EndOfDirective,
  Arcadia_TemplateEngine_WordType_Semicolon,

  Arcadia_TemplateEngine_WordType_IntegerLiteral,
  Arcadia_TemplateEngine_WordType_BooleanLiteral,
  Arcadia_TemplateEngine_WordType_VoidLiteral,
  Arcadia_TemplateEngine_WordType_Period,
  Arcadia_TemplateEngine_WordType_Colon,
  Arcadia_TemplateEngine_WordType_LeftSquareBracket,
  Arcadia_TemplateEngine_WordType_RightSquareBracket,
  Arcadia_TemplateEngine_WordType_Plus,
  Arcadia_TemplateEngine_WordType_Minus,
  Arcadia_TemplateEngine_WordType_Asterisk,
  Arcadia_TemplateEngine_WordType_Solidus,
  Arcadia_TemplateEngine_WordType_Percent,
  Arcadia_TemplateEngine_WordType_Concatenate,
  Arcadia_TemplateEngine_WordType_LessThan,
  Arcadia_TemplateEngine_WordType_LessThanOrEqual,
  Arcadia_TemplateEngine_WordType_GreaterThan,
  Arcadia_TemplateEngine_WordType_GreaterThanOrEqual,
  Arcadia_TemplateEngine_WordType_EqualTo,
  Arcadia_TemplateEngine_WordType_NotEqualTo,
  Arcadia_TemplateEngine_WordType_Assign,
  Arcadia_TemplateEngine_WordType_Var,
  Arcadia_TemplateEngine_WordType_Procedure,
  Arcadia_TemplateEngine_WordType_Return,
  Arcadia_TemplateEngine_WordType_If,
  Arcadia_TemplateEngine_WordType_Else,
  Arcadia_TemplateEngine_WordType_While,
  Arcadia_TemplateEngine_WordType_For,
  Arcadia_TemplateEngine_WordType_In,
  Arcadia_TemplateEngine_WordType_Break,
  Arcadia_TemplateEngine_WordType_Continue,
  Arcadia_TemplateEngine_WordType_And,
  Arcadia_TemplateEngine_WordType_Or,
  Arcadia_TemplateEngine_WordType_Not,

};

#endif // ARCADIA_TEMPLATEENGINE_SCANNER_WORDTYPE_H_INCLUDED
