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
#include "Arcadia.TemplateEngine/Diagnostics/UnclosedCommentDiagnostic.h"

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  );

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnosticDispatch* self
  );

static void
destructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  );

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  );

static Arcadia_String*
getMessageImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  );

static const Arcadia_ObjectType_Operations _objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
  .destruct = (Arcadia_Object_DestructCallbackFunction*)&destructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&initializeDispatchImpl,
};

static const Arcadia_TypeDescriptor_Operations _typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.TemplateEngine.Diagnostics.UnclosedCommentDiagnostic", Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic,
                         u8"Arcadia.Languages.Diagnostic", Arcadia_Languages_Diagnostic,
                         &_typeOperations);

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  )
{
  Arcadia_EnterConstructor(Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic);
  if (1 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  {
    Arcadia_Value value = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_ValueStack_pushValue(thread,  &value);
    Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    Arcadia_ValueStack_pushNatural8Value(thread, 3);
    Arcadia_superTypeConstructor(thread, _type, self);
  }
  Arcadia_LeaveConstructor(Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnosticDispatch* self
  )
{
  ((Arcadia_Languages_DiagnosticDispatch*)self)->getMessage = (Arcadia_String* (*)(Arcadia_Thread*, Arcadia_Languages_Diagnostic*)) & getMessageImpl;
}

static void
destructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  )
{/*Intentionally empty.*/}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  )
{/*Intentionally empty.*/}

static Arcadia_String*
getMessageImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic* self
  )
{
  return Arcadia_String_createFromCxxString(thread, u8"lexical error: unclosed multiline comment, encountered end of input\n");
}

Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic*
Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic_create
  (
    Arcadia_Thread* thread,
    Arcadia_Languages_DiagnosticType type
  )
{
  _Arcadia_BeginCreate(Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic);
  Arcadia_ValueStack_pushEnumerationValue(thread, Arcadia_EnumerationValue_make(_Arcadia_Languages_DiagnosticType_getType(thread), type));
  Arcadia_ValueStack_pushNatural8Value(thread, 1);
  _Arcadia_EndCreate(Arcadia_TemplateEngine_Diagnostics_UnclosedCommentDiagnostic);
}
