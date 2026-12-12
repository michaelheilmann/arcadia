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

#include <stdlib.h>

#include "Arcadia/CAS/Include.h"
#include "Arcadia/Ring2/Include.h"
#include "Arcadia/FileSystem/Include.h"

static void
invalid
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
  Arcadia_Thread_jump(thread);
}

#define Equal(value, literal) Arcadia_String_isEqualTo_pn(thread, value, u8##literal, sizeof(u8##literal) - 1)

static Arcadia_SizeValue
parseDimension
  (
    Arcadia_Thread* thread,
    Arcadia_String* value
  )
{
  Arcadia_SizeValue result = 0;
  Arcadia_SizeValue n = Arcadia_String_getNumberOfBytes(thread, value);
  for (Arcadia_SizeValue i = 0; i < n; ++i) {
    Arcadia_Natural8Value ch = Arcadia_String_getByteAt(thread, value, i);
    if (ch < '0' || ch > '9' || result > (65536 - (ch - '0')) / 10) {
      invalid(thread);
    }
    result = result * 10 + (ch - '0');
  }
  if (!result) {
    invalid(thread);
  }
  return result;
}

static void
writeOutput
  (
    Arcadia_Thread* thread,
    Arcadia_String* text,
    Arcadia_String* pathname
  )
{
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  Arcadia_FileSystem* fs = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fs);
  Arcadia_FileHandle* handle = Arcadia_FileSystem_createFileHandle(thread, fs);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)handle);
  if (pathname) {
    Arcadia_FilePath* path = Arcadia_FilePath_parseNative(thread, pathname);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)path);
    Arcadia_FileHandle_openForWriting(thread, handle, path);
    Arcadia_ValueStack_popValues(thread, 1);
  } else {
    Arcadia_FileHandle_openStandardOutput(thread, handle);
  }
  Arcadia_FileHandle_writeString(thread, handle, text);
  Arcadia_FileHandle_close(thread, handle);
  Arcadia_ValueStack_popValues(thread, 3);
}

static void
run
  (
    Arcadia_Thread* thread,
    int argc,
    char** argv
  )
{
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_String* operation = NULL;
  Arcadia_String* pathname = NULL;
  Arcadia_SizeValue rows = 0, columns = 0, inner = 0;
  Arcadia_BooleanValue help = false;
  for (int i = 1; i < argc; ++i) {
    Arcadia_String* text = Arcadia_String_createFromCxxString(thread, argv[i]);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
    Arcadia_ByteReader* bytes = (Arcadia_ByteReader*)Arcadia_String_ByteReader_create(thread, text);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)bytes);
    Arcadia_UnicodeCodePointReader* reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread, bytes);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)reader);
    Arcadia_CommandLineArgument* arg = Arcadia_CommandLine_parseArgument(thread, reader);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)arg);
    if (arg->syntacticalError) {
      invalid(thread);
    }
    if (Equal(arg->name, "help")) {
      if (help || arg->value) {
        invalid(thread);
      }
      help = true;
      continue;
    }
    if (!arg->value) {
      invalid(thread);
    }
    if (Equal(arg->name, "operation") && !operation) {
      operation = arg->value;
    } else if (Equal(arg->name, "output") && !pathname) {
      pathname = arg->value;
      if (!Arcadia_String_getNumberOfBytes(thread, pathname)) {
        invalid(thread);
      }
    } else if (Equal(arg->name, "rows") && !rows) {
      rows = parseDimension(thread, arg->value);
    } else if (Equal(arg->name, "columns") && !columns) {
      columns = parseDimension(thread, arg->value);
    } else if (Equal(arg->name, "inner") && !inner) {
      inner = parseDimension(thread, arg->value);
    } else {
      invalid(thread);
    }
  }
  if (help) {
    if (argc != 2) {
      invalid(thread);
    }
    writeOutput(thread, Arcadia_String_createFromCxxString(thread,
      u8"Arcadia.CAS.CLI --operation=\\\"name\\\" --rows=N --columns=N [--inner=N] [--output=\\\"path\\\"]\n"
      u8"Operations: multiply, add, subtract, scale, transpose, zero, identity,\n"
      u8"adjugate, cofactor, determinant, matrix-vector, dot, vector-multiply, vector-divide,\n"
      u8"vector-zero, vector-add, vector-subtract, vector-scale, matrix-position, matrix-direction.\n"
      u8"Position/direction require square dimensions >= 2.\n"
      u8"Only multiply requires --inner. Vector-only operations require columns=1.\n"
      u8"Without --output, generated C is written to standard output.\n"), NULL);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
    return;
  }
  if (!operation || !rows || !columns) {
    invalid(thread);
  }
  Arcadia_String* result = NULL;
  if (Equal(operation, "multiply")) {
    if (!inner) {
      invalid(thread);
    }
    result = Arcadia_CAS_emitMatrixProductFunction(thread, rows, inner, columns);
  } else {
    if (inner) {
      invalid(thread);
    }
    Arcadia_CAS_FunctionKind kind;
    if (Equal(operation, "add")) {
      kind = Arcadia_CAS_FunctionKind_Add;
    } else if (Equal(operation, "subtract")) {
      kind = Arcadia_CAS_FunctionKind_Subtract;
    } else if (Equal(operation, "scale")) {
      kind = Arcadia_CAS_FunctionKind_Scale;
    } else if (Equal(operation, "transpose")) {
      kind = Arcadia_CAS_FunctionKind_Transpose;
    } else if (Equal(operation, "zero")) {
      kind = Arcadia_CAS_FunctionKind_Zero;
    } else if (Equal(operation, "identity")) {
      kind = Arcadia_CAS_FunctionKind_Identity;
    } else if (Equal(operation, "adjugate")) {
      kind = Arcadia_CAS_FunctionKind_Adjugate;
    } else if (Equal(operation, "cofactor")) {
      kind = Arcadia_CAS_FunctionKind_Cofactor;
    } else if (Equal(operation, "determinant")) {
      kind = Arcadia_CAS_FunctionKind_Determinant;
    } else if (Equal(operation, "matrix-vector")) {
      kind = Arcadia_CAS_FunctionKind_MatrixVector;
    } else if (Equal(operation, "dot")) {
      kind = Arcadia_CAS_FunctionKind_Dot;
    } else if (Equal(operation, "vector-multiply")) {
      kind = Arcadia_CAS_FunctionKind_VectorMultiply;
    } else if (Equal(operation, "vector-divide")) {
      kind = Arcadia_CAS_FunctionKind_VectorDivide;
    } else if (Equal(operation, "vector-zero")) {
      kind = Arcadia_CAS_FunctionKind_VectorZero;
    } else if (Equal(operation, "vector-add")) {
      kind = Arcadia_CAS_FunctionKind_VectorAdd;
    } else if (Equal(operation, "vector-subtract")) {
      kind = Arcadia_CAS_FunctionKind_VectorSubtract;
    } else if (Equal(operation, "vector-scale")) {
      kind = Arcadia_CAS_FunctionKind_VectorScale;
    } else if (Equal(operation, "matrix-position")) {
      kind = Arcadia_CAS_FunctionKind_MatrixPosition;
    } else if (Equal(operation, "matrix-direction")) {
      kind = Arcadia_CAS_FunctionKind_MatrixDirection;
    } else {
      invalid(thread);
      return;
    }
    result = Arcadia_CAS_emitFunction(thread, kind, rows, columns);
  }
  writeOutput(thread, result, pathname);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
}

#undef Equal

int
main
  (
    int argc,
    char** argv
  )
{
  Arcadia_Process* process = NULL;
  if (Arcadia_Process_get(&process)) {
    return EXIT_FAILURE;
  }
  Arcadia_Thread* thread = Arcadia_Process_getThread(process);
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget target;
  Arcadia_Thread_pushJumpTarget(thread, &target);
  if (Arcadia_JumpTarget_save(&target)) {
    run(thread, argc, argv);
  }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - depth);
  Arcadia_Status status = Arcadia_Thread_getStatus(thread);
  Arcadia_Process_relinquish(process);
  return status ? EXIT_FAILURE : EXIT_SUCCESS;
}
