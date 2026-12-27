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

#include "Arcadia.TemplateEngine/FileContext.h"

#include <stdio.h> // @todo Remove references to `stdio.h`.

#include "Arcadia.TemplateEngine/Parser/Parser.h"
#include "Arcadia.TemplateEngine/Parser/Tree.h"
#include "Arcadia.TemplateEngine/Context.h"
#include "Arcadia.TemplateEngine/Environment.h"

static Arcadia_Value
evalValue
  (
    Arcadia_Thread* thread,
    FileContext* context,
    Directives_Tree* ast
  );

static Arcadia_Value
evalInvocation
  (
    Arcadia_Thread* thread,
    FileContext* context,
    Directives_Tree* ast
  )
{
  Arcadia_Value name = Arcadia_Value_makeObjectReferenceValue((Arcadia_ObjectReferenceValue)ast->invokeExpr.target);
  Arcadia_Value procedure = Environment_get(thread, context->environment, name, Arcadia_BooleanValue_True);
  if (!Arcadia_Value_isForeignProcedureValue(&procedure)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue oldStackSize = Arcadia_ValueStack_getSize(thread);
  Arcadia_SizeValue numberOfArguments = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)ast->invokeExpr.arguments);
  if (numberOfArguments > Arcadia_Natural8Value_Maximum - 1) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < numberOfArguments; ++i) {
    Directives_Tree* argument = (Directives_Tree*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, ast->invokeExpr.arguments, i, _Directives_Tree_getType(thread));
    Arcadia_Value value = evalValue(thread, context, argument);
    Arcadia_ValueStack_pushValue(thread, &value);
  }
  Arcadia_ValueStack_pushNatural8Value(thread, numberOfArguments);
  (*Arcadia_Value_getForeignProcedureValue(&procedure))(thread);
  if (oldStackSize > Arcadia_ValueStack_getSize(thread) || Arcadia_ValueStack_getSize(thread) - oldStackSize != 1) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_StackCorruption);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Value result = Arcadia_ValueStack_getValue(thread, 0);
  Arcadia_ValueStack_popValues(thread, 1);
  return result;
}

static Arcadia_Value
evalValue
  (
    Arcadia_Thread* thread,
    FileContext* context,
    Directives_Tree* ast
  )
{
  switch (ast->type) {
    case Arcadia_TemplateEngine_TreeType_StringLiteralExpr: {
      return Arcadia_Value_makeObjectReferenceValue((Arcadia_ObjectReferenceValue)ast->stringLiteralExpr.string);
    } break;
    case Arcadia_TemplateEngine_TreeType_NameExpr: {
      Arcadia_Value name = Arcadia_Value_makeObjectReferenceValue((Arcadia_ObjectReferenceValue)ast->nameExpr.name);
      Arcadia_Value value = Environment_get(thread, context->environment, name, Arcadia_BooleanValue_True);
      if (Arcadia_Value_isVoidValue(&value)) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
        Arcadia_Thread_jump(thread);
      }
      return value;
    } break;
    case Arcadia_TemplateEngine_TreeType_InvokeExpr: {
      if (Arcadia_String_isEqualTo_pn(thread, ast->invokeExpr.target, u8"emit", sizeof(u8"emit") - 1) ||
          Arcadia_String_isEqualTo_pn(thread, ast->invokeExpr.target, u8"include", sizeof(u8"include") - 1)) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
        Arcadia_Thread_jump(thread);
      }
      return evalInvocation(thread, context, ast);
    } break;
    default: {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
      Arcadia_Thread_jump(thread);
    } break;
  }
}

static Arcadia_String*
toOutputString
  (
    Arcadia_Thread* thread,
    Arcadia_Value value
  )
{
  if (Arcadia_Value_isInteger16Value(&value)) {
    return Arcadia_String_createFromInteger16(thread, Arcadia_Value_getInteger16Value(&value));
  } else if (Arcadia_Value_isInteger32Value(&value)) {
    return Arcadia_String_createFromInteger32(thread, Arcadia_Value_getInteger32Value(&value));
  } else if (Arcadia_Value_isInteger64Value(&value)) {
    return Arcadia_String_createFromInteger64(thread, Arcadia_Value_getInteger64Value(&value));
  } else if (Arcadia_Value_isInteger8Value(&value)) {
    return Arcadia_String_createFromInteger8(thread, Arcadia_Value_getInteger8Value(&value));
  } else if (Arcadia_Value_isObjectReferenceValue(&value)) {
    Arcadia_Object* object = Arcadia_Value_getObjectReferenceValue(&value);
    if (Arcadia_Object_isInstanceOf(thread, object, _Arcadia_String_getType(thread))) {
      return (Arcadia_String*)object;
    }
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
  Arcadia_Thread_jump(thread);
}

static void
eval
  (
    Arcadia_Thread* thread,
    FileContext* context,
    Directives_Tree* ast
  )
{
  if (ast->type == Arcadia_TemplateEngine_TreeType_Text) {
    Arcadia_Unicode_Encoder_encodeString(thread, context->context->target, ast->text.text, context->context->targetBuffer);
    return;
  }
  if (ast->type != Arcadia_TemplateEngine_TreeType_InvokeExpr) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue count = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)ast->invokeExpr.arguments);
  if (Arcadia_String_isEqualTo_pn(thread, ast->invokeExpr.target, u8"emit", sizeof(u8"emit") - 1)) {
    if (count != 1) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
      Arcadia_Thread_jump(thread);
    }
    Directives_Tree* argument = (Directives_Tree*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, ast->invokeExpr.arguments, 0, _Directives_Tree_getType(thread));
    Arcadia_String* output = toOutputString(thread, evalValue(thread, context, argument));
    Arcadia_ByteArrayBuilder_insertBackBytes(thread, context->context->targetBuffer, Arcadia_String_getBytes(thread, output), Arcadia_String_getNumberOfBytes(thread, output));
  } else if (Arcadia_String_isEqualTo_pn(thread, ast->invokeExpr.target, u8"include", sizeof(u8"include") - 1)) {
    if (count != 1) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
      Arcadia_Thread_jump(thread);
    }
    Directives_Tree* argument = (Directives_Tree*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, ast->invokeExpr.arguments, 0, _Directives_Tree_getType(thread));
    Arcadia_Value value = evalValue(thread, context, argument);
    Arcadia_String* path = toOutputString(thread, value);
    Arcadia_FilePath* filePath = Arcadia_FilePath_parseGeneric(thread, path);
    Arcadia_Stack_push(thread, context->context->stack, Arcadia_Value_makeObjectReferenceValue((Arcadia_ObjectReferenceValue)filePath));
    Context_onRunInner(thread, context->context, context->includedFilePath);
  } else {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
}

static Directives_Tree*
parseDirective
  (
    Arcadia_Thread* thread,
    FileContext* context
  )
{
  Arcadia_Value treeValue = Arcadia_Languages_Parser_run(thread, (Arcadia_Languages_Parser*)context->parser);
  return Arcadia_Value_getObjectReferenceValueChecked(thread, treeValue, _Directives_Tree_getType(thread));
}

static void
FileContext_destruct
  (
    Arcadia_Thread* thread,
    FileContext* self
  );

static void
FileContext_visit
  (
    Arcadia_Thread* thread,
    FileContext* self
  );

static void
FileContext_constructImpl
  (
    Arcadia_Thread* thread,
    FileContext* self
  );

static void
FileContext_initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    FileContextDispatch* self
  );

static const Arcadia_ObjectType_Operations _objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&FileContext_constructImpl,
  .destruct = (Arcadia_Object_DestructCallbackFunction*)&FileContext_destruct,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&FileContext_visit,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&FileContext_initializeDispatchImpl,
};

static const Arcadia_TypeDescriptor_Operations _typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.TemplateEngine.FileContext", FileContext,
                         u8"Arcadia.Object", Arcadia_Object,
                         &_typeOperations);

static void
FileContext_destruct
  (
    Arcadia_Thread* thread,
    FileContext* self
  )
{/*Intentionally empty.*/}

static void
FileContext_visit
  (
    Arcadia_Thread* thread,
    FileContext* self
  )
{
  if (self->fileBytes) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->fileBytes);
  }
  if (self->context) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->context);
  }
  if (self->includedFilePath) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->includedFilePath);
  }
  if (self->reader) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->reader);
  }
  if (self->environment) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->environment);
  }
  if (self->includingFilePath) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->includingFilePath);
  }
  if (self->parser) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->parser);
  }
  if (self->scanner) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->scanner);
  }
}

static void
FileContext_constructImpl
  (
    Arcadia_Thread* thread,
    FileContext* self
  )
{
  Arcadia_EnterConstructor(FileContext);
  {
    Arcadia_ValueStack_pushNatural8Value(thread, 0);
    Arcadia_superTypeConstructor(thread, _type, self);
  }
  if (4 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }

  self->context = (Context*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 4, _Context_getType(thread));
  self->environment = (Environment*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 3, _Environment_getType(thread));

  self->includingFilePath = (Arcadia_FilePath*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 2, _Arcadia_FilePath_getType(thread));;
  self->includedFilePath = (Arcadia_FilePath*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_FilePath_getType(thread));

  self->fileBytes = NULL;
  self->reader = NULL;

  self->parser = NULL;
  self->scanner = NULL;

  Arcadia_LeaveConstructor(FileContext);
}

static void
FileContext_initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    FileContextDispatch* self
  )
{ }

FileContext*
FileContext_create
  (
    Arcadia_Thread* thread,
    Context* context,
    Environment* environment,
    Arcadia_FilePath* includingFilePath,
    Arcadia_FilePath* includedFilePath
  )
{
  _Arcadia_BeginCreate(FileContext);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)context);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)environment);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)includingFilePath);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_ObjectReferenceValue)includedFilePath);
  Arcadia_ValueStack_pushNatural8Value(thread, 4);
  _Arcadia_EndCreate(FileContext);
}

void
FileContext_execute
  (
    Arcadia_Thread* thread,
    FileContext* context
  )
{
  Arcadia_FileSystem* fileSystem = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ByteArrayBuilder* sourceByteBuffer = NULL;

  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    sourceByteBuffer = Arcadia_FileSystem_getFileContents(thread, fileSystem, context->includedFilePath);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);

    Arcadia_String* ps = Arcadia_FilePath_toGeneric(thread, context->includedFilePath);
    Arcadia_StringBuilder* sb = Arcadia_StringBuilder_create(thread);
    Arcadia_Value v = Arcadia_Value_makeObjectReferenceValue((Arcadia_ObjectReferenceValue)ps);
    Arcadia_StringBuilder_insertBackCxxString(thread, sb, u8"failed to read file `");
    Arcadia_StringBuilder_insertBack(thread, sb, v);
    Arcadia_StringBuilder_insertBackCxxString(thread, sb, u8"`\n");

    Arcadia_Log_error(thread, context->context->consoleLog, Arcadia_String_create(thread, Arcadia_Value_makeObjectReferenceValue(sb)));

    Arcadia_Thread_jump(thread);
  }
  context->fileBytes = Arcadia_ByteArray_createByteArray(thread, Arcadia_RuntimeByteArray_create(thread, Arcadia_ByteArrayBuilder_getBytes(thread, sourceByteBuffer), Arcadia_ByteArrayBuilder_getNumberOfBytes(thread, sourceByteBuffer)));
  context->reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread, (Arcadia_ByteReader*)Arcadia_ByteArray_ByteReader_create(thread, context->fileBytes));
  if (!context->parser) {
    context->parser = Arcadia_TemplateEngine_Parser_create(thread, context->context->diagnostics, Arcadia_FilePath_toGeneric(thread, context->includedFilePath), 0, context->reader);
  }
  if (!context->scanner) {
    context->scanner = (Arcadia_TemplateEngine_Scanner*)context->parser->scanner;
  }
  Arcadia_TemplateEngine_Parser_setPosition(thread, context->parser, Arcadia_FilePath_toGeneric(thread, context->includedFilePath), 1);
  Arcadia_Languages_Parser_setInput(thread, (Arcadia_Languages_Parser*)context->parser, context->reader);
  context->scanner->inputFile = Arcadia_Languages_InputFile_create(thread, Arcadia_FilePath_toGeneric(thread, context->includedFilePath), context->includedFilePath);
  // Diagnostics must refer to the exact bytes parsed, not a later file read.
  context->scanner->inputFile->contents = context->fileBytes;
  Directives_Tree* fileAST = (Directives_Tree*)Arcadia_Value_getObjectReferenceValueChecked(thread, Arcadia_Languages_Parser_run(thread, (Arcadia_Languages_Parser*)context->parser), _Directives_Tree_getType(thread));
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)fileAST->file.children); i < n; ++i) {
    Directives_Tree* ast = (Directives_Tree*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, fileAST->file.children, i, _Directives_Tree_getType(thread));
    eval(thread, context, ast);
  }
}
