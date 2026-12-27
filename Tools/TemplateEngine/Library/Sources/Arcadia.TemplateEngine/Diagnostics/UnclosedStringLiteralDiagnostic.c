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

#define ARCADIA_TEMPLATENGINE_PRIVATE (1)
#include "Arcadia.TemplateEngine/Diagnostics/UnclosedStringLiteralDiagnostic.h"

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  );

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticDispatch* self
  );

static void
destructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  );

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  );

static Arcadia_String*
getMessageImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  );

static const Arcadia_ObjectType_Operations _objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
  .destruct = (Arcadia_Object_DestructCallbackFunction*)&destructImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&initializeDispatchImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visitImpl,
};

static const Arcadia_TypeDescriptor_Operations _typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.TemplateEngine.Diagnostics.UnclosedStringLiteralDiagnostic", Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic,
                         u8"Arcadia.Languages.Diagnostic", Arcadia_Languages_Diagnostic,
                         &_typeOperations);

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  )
{
  Arcadia_EnterConstructor(Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic);
  if (2 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  {
    Arcadia_Value value = Arcadia_ValueStack_getValue(thread, 2);
    Arcadia_ValueStack_pushValue(thread,  &value);
    Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    Arcadia_ValueStack_pushNatural8Value(thread, 3);
    Arcadia_superTypeConstructor(thread, _type, self);
  }
  Arcadia_EnumerationValue value = Arcadia_ValueStack_getEnumerationValue(thread, 1);
  if (value.type != _Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext_getType(thread)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  self->context = (Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext)value.value;
  Arcadia_LeaveConstructor(Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticDispatch* self
  )
{
  ((Arcadia_Languages_DiagnosticDispatch*)self)->getMessage = (Arcadia_String* (*)(Arcadia_Thread*, Arcadia_Languages_Diagnostic*)) & getMessageImpl;
}

static void
destructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  )
{/*Intentionally empty.*/}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  )
{/*Intentionally empty.*/}

static Arcadia_String*
getMessageImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic* self
  )
{
  switch (self->context) {
    case Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext_EndOfLine:
      return Arcadia_String_createFromCxxString(thread, u8"lexical error: unclosed string literal, encountered end of line\n");
    case Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext_EndOfInput:
      return Arcadia_String_createFromCxxString(thread, u8"lexical error: unclosed string literal, encountered end of input\n");
    default:
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
      Arcadia_Thread_jump(thread);
  }
}

Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic*
Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic_create
  (
    Arcadia_Thread* thread,
    Arcadia_Languages_DiagnosticType type,
    Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext context
  )
{
  _Arcadia_BeginCreate(Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic);
  Arcadia_ValueStack_pushEnumerationValue(thread, Arcadia_EnumerationValue_make(_Arcadia_Languages_DiagnosticType_getType(thread), type));
  Arcadia_ValueStack_pushEnumerationValue(thread, Arcadia_EnumerationValue_make(_Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnosticContext_getType(thread), context));
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  _Arcadia_EndCreate(Arcadia_TemplateEngine_Diagnostics_UnclosedStringLiteralDiagnostic);
}
