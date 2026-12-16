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

#include "Arcadia/PDLC/Backend/InterfaceSymbolWriter.h"

#include "Arcadia/PDLC/Include.h"
#include "Arcadia/PDLC/AST/Include.h"
#include "Arcadia/PDLC/Backend/SymbolInfo.h"
#include "Arcadia/PDLC/Backend/Implementation.h"
#include "Arcadia/PDLC/Backend/ModuleSymbolInfo.h"
#include <assert.h>
#include <string.h>

static const char* COPYRIGHT =
  "// Arcadia\n"
  "// Copyright (C) 2024-2026 Michael Heilmann\n"
  "//\n"
  "// This program is free software: you can redistribute it and/or modify it under\n"
  "// the terms of the GNU Affero General Public License as published by the Free\n"
  "// Software Foundation, either version 3 of the License, or (at your option) any\n"
  "// later version.\n"
  "//\n"
  "// This program is distributed in the hope that it will be useful, but WITHOUT\n"
  "// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS\n"
  "// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more\n"
  "// details.\n"
  "//\n"
  "// You should have received a copy of the GNU Affero General Public License\n"
  "// along with this program. If not, see <https://www.gnu.org/licenses/>.\n"
  ;

static void
onWriteInterfaceSourceFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  );

static void
onWriteInterfaceHeaderFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  );

static void
collectDependency
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* consumer,
    Arcadia_PDLC_Symbol* symbol,
    Arcadia_List* paths
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);
  Arcadia_PDLC_Backend_SymbolInfo* info = Arcadia_PDLC_Backend_Implementation_getOrCreateInfo(thread, implementation, symbol);
  Arcadia_FilePath* path = Arcadia_PDLC_Backend_SymbolInfo_getDependencyHeaderFilePath(thread, info, consumer);
  if (!path) return;
  Arcadia_ValueStack_pushObjectReferenceValue(thread, path);
  Arcadia_String* name = Arcadia_PDLC_Backend_Implementation_pathToCxxPath(thread, implementation, path);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, name);
  Arcadia_SizeValue length = Arcadia_String_getNumberOfBytes(thread, name);
  Arcadia_SizeValue index = 0;
  for (; index < Arcadia_Collection_getSize(thread, (Arcadia_Collection*)paths); ++index) {
    Arcadia_String* previous = Arcadia_List_getObjectReferenceValueAt(thread, paths, index);
    Arcadia_SizeValue previousLength = Arcadia_String_getNumberOfBytes(thread, previous);
    int comparison = memcmp(Arcadia_String_getBytes(thread, name), Arcadia_String_getBytes(thread, previous), length < previousLength ? length : previousLength);
    if (!comparison && length == previousLength) {
      Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
      return;
    }
    if (comparison < 0 || (!comparison && length < previousLength)) break;
  }
  Arcadia_List_insertObjectReferenceValueAt(thread, paths, index, name);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
}

static void
onWriteDependencies
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* output,
    Arcadia_BooleanValue header
  )
{
  Arcadia_List* paths = (Arcadia_List*)Arcadia_ArrayList_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, paths);
  Arcadia_PDLC_Backend_SymbolInfo* consumer = Arcadia_PDLC_Backend_SymbolInfo_getModule(thread, symbolInfo);
  Arcadia_PDLC_InterfaceSymbol* interfaceSymbol = (void*)symbolInfo->symbol;
  if (header) {
    for (Arcadia_SizeValue i = 0; i < Arcadia_Collection_getSize(thread, (void*)interfaceSymbol->operations); ++i) {
      Arcadia_PDLC_MethodSymbol* operation = Arcadia_List_getObjectReferenceValueAt(thread, interfaceSymbol->operations, i);
      if (operation->returnValueType->kind == Arcadia_PDLC_SymbolKind_Enumeration) collectDependency(thread, context, consumer, operation->returnValueType, paths);
      for (Arcadia_SizeValue j = 0; j < Arcadia_Collection_getSize(thread, (void*)operation->parameters); ++j) {
        Arcadia_PDLC_VariableSymbol* parameter = Arcadia_List_getObjectReferenceValueAt(thread, operation->parameters, j);
        if (parameter->type->kind == Arcadia_PDLC_SymbolKind_Enumeration) collectDependency(thread, context, consumer, parameter->type, paths);
      }
    }
  } else {
    for (Arcadia_SizeValue i = 0; i < Arcadia_Collection_getSize(thread, (void*)interfaceSymbol->operations); ++i) {
      Arcadia_PDLC_MethodSymbol* operation = Arcadia_List_getObjectReferenceValueAt(thread, interfaceSymbol->operations, i);
      if (operation->returnValueType->kind != Arcadia_PDLC_SymbolKind_PrimitiveType && operation->returnValueType != symbolInfo->symbol) collectDependency(thread, context, consumer, operation->returnValueType, paths);
      for (Arcadia_SizeValue j = 0; j < Arcadia_Collection_getSize(thread, (void*)operation->parameters); ++j) {
        Arcadia_PDLC_VariableSymbol* parameter = Arcadia_List_getObjectReferenceValueAt(thread, operation->parameters, j);
        if (parameter->type->kind != Arcadia_PDLC_SymbolKind_PrimitiveType && parameter->type != symbolInfo->symbol) collectDependency(thread, context, consumer, parameter->type, paths);
      }
    }
    for (Arcadia_SizeValue i = 0; i < Arcadia_Collection_getSize(thread, (void*)interfaceSymbol->extendedInterfaceSymbols); ++i) {
      collectDependency(thread, context, consumer, Arcadia_List_getObjectReferenceValueAt(thread, interfaceSymbol->extendedInterfaceSymbols, i), paths);
    }
  }
  for (Arcadia_SizeValue i = 0; i < Arcadia_Collection_getSize(thread, (void*)paths); ++i) {
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "#include \"");
    Arcadia_StringBuilder_insertBackString(thread, output, Arcadia_List_getObjectReferenceValueAt(thread, paths, i));
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "\"\n");
  }
  Arcadia_ValueStack_popValues(thread, 1);
}

static void
onWriteSourceFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  );

static Arcadia_BooleanValue
isVoidType
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Symbol* type
  );

static void
onWriteReturnType
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  );

static void
onWriteTypeName
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Symbol* type,
    Arcadia_StringBuilder* stringBuilder
  );

static void
onWriteArgumentList
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  );

static void
onWriteHeaderFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  );

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self
  );

static void
destructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self
  );

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriterDispatch* self
  );

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self
  );

static void
Arcadia_PDLC_Backend_InterfaceSymbolWriter_writeImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_CXXFileType fileType,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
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

Arcadia_defineObjectType(u8"Arcadia.PDLC.Backend.InterfaceSymbolWriter", Arcadia_PDLC_Backend_InterfaceSymbolWriter,
                         u8"Arcadia.PDLC.Backend.SymbolWriter", Arcadia_PDLC_Backend_SymbolWriter,
                         &_typeOperations);

static Arcadia_BooleanValue
isVoidType
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Symbol* type
  )
{
  return type && Arcadia_String_isEqualTo_pn(thread, type->name, u8"Arcadia.Void", sizeof(u8"Arcadia.Void") - 1);
}

static void
onWriteReturnType
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  if (isVoidType(thread, operation->returnValueType)) {
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"void");
  } else {
    onWriteTypeName(thread, self, context, operation->returnValueType, stringBuilder);
  }
}

static void
onWriteClassTypeForwardDeclaration
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Symbol* type,
    Arcadia_StringBuilder* stringBuilder
  )
{
  if (type && Arcadia_PDLC_SymbolKind_Class == type->kind) {
    Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);
    Arcadia_PDLC_Backend_SymbolInfo* typeInfo = Arcadia_PDLC_Backend_Implementation_getOrCreateInfo(thread, implementation, type);
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"typedef struct ");
    Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, typeInfo));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8" ");
    Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, typeInfo));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8";\n");
  }
}

static void
onWriteClassTypeForwardDeclarations
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_InterfaceSymbol* interfaceSymbol,
    Arcadia_StringBuilder* stringBuilder
  )
{
  Arcadia_List* operations = interfaceSymbol->operations;
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operations); i < n; ++i) {
    Arcadia_PDLC_MethodSymbol* operation = (Arcadia_PDLC_MethodSymbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operations, i, _Arcadia_PDLC_MethodSymbol_getType(thread));
    onWriteClassTypeForwardDeclaration(thread, context, operation->returnValueType, stringBuilder);
    for (Arcadia_SizeValue j = 0, m = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters); j < m; ++j) {
      Arcadia_PDLC_Symbol* parameter = (Arcadia_PDLC_Symbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operation->parameters, j, _Arcadia_PDLC_Symbol_getType(thread));
      onWriteClassTypeForwardDeclaration(thread, context, ((Arcadia_PDLC_VariableSymbol*)parameter)->type, stringBuilder);
    }
  }
}

static void
onWriteTypeName
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Symbol* type,
    Arcadia_StringBuilder* stringBuilder
  )
{
  if (!type) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);
  switch (type->kind) {
    case Arcadia_PDLC_SymbolKind_PrimitiveType: {
      Arcadia_PDLC_Backend_SymbolInfo* typeInfo = Arcadia_PDLC_Backend_Implementation_getOrCreateInfo(thread, implementation, type);
      Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, typeInfo));
      if (!Arcadia_String_isEqualTo_pn(thread, type->name, u8"Arcadia.Value", sizeof(u8"Arcadia.Value") - 1)) {
        Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"Value");
      }
    } break;
    case Arcadia_PDLC_SymbolKind_Interface: {
      Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"Arcadia_Object*");
    } break;
    case Arcadia_PDLC_SymbolKind_Class: {
      Arcadia_PDLC_Backend_Implementation_writeTypeName(thread, implementation, type, stringBuilder);
    } break;
    default: {
      Arcadia_PDLC_Backend_Implementation_writeTypeName(thread, implementation, type, stringBuilder);
    } break;
  }
}

/// Write the parameter list of @c operation, enclosed in parenthesis, to @c stringBuilder.
static void
onWriteParameterList
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"Arcadia_Thread* thread, Arcadia_Object* self");
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters); i < n; ++i) {
    Arcadia_PDLC_Symbol* parameter = (Arcadia_PDLC_Symbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operation->parameters, i, _Arcadia_PDLC_Symbol_getType(thread));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8", ");
    onWriteTypeName(thread, self, context, ((Arcadia_PDLC_VariableSymbol*)parameter)->type, stringBuilder);
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8" ");
    Arcadia_StringBuilder_insertBackString(thread, stringBuilder, parameter->name);
  }
}

/// Write the parameter list of @c operation in the multi-line declaration layout,
/// from the opening parenthesis through the closing parenthesis.
static void
onWriteParameterListMultiline
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n  (\n    Arcadia_Thread* thread,\n    Arcadia_Object* self");
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters); i < n; ++i) {
    Arcadia_PDLC_Symbol* parameter = (Arcadia_PDLC_Symbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operation->parameters, i, _Arcadia_PDLC_Symbol_getType(thread));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, ",\n    ");
    onWriteTypeName(thread, self, context, ((Arcadia_PDLC_VariableSymbol*)parameter)->type, stringBuilder);
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, " ");
    Arcadia_StringBuilder_insertBackString(thread, stringBuilder, parameter->name);
  }
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n  )");
}

/// Write the argument list passed from an interface operation wrapper to the dispatch operation,
/// excluding the leading @c thread argument.
static void
onWriteArgumentList
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"self");
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters); i < n; ++i) {
    Arcadia_PDLC_Symbol* parameter = (Arcadia_PDLC_Symbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operation->parameters, i, _Arcadia_PDLC_Symbol_getType(thread));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8", ");
    Arcadia_StringBuilder_insertBackString(thread, stringBuilder, parameter->name);
  }
}

/// Write the signature of a single interface operation to @c stringBuilder.
static void
onWriteOperationSignature
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  onWriteReturnType(thread, self, context, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8" (*");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, ((Arcadia_PDLC_Symbol*)operation)->name);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8")(");
  onWriteParameterList(thread, self, context, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8");\n"); // keep single-line structure as-is for dispatch struct per plan? plan says "dispatch struct function-pointer members stay single-line"; keep as-is.
}

/// Write the prototype of a single interface operation to @c stringBuilder.
static void
onWriteOperationPrototype
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* interfaceSymbolInfo,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  onWriteReturnType(thread, self, context, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, interfaceSymbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, ((Arcadia_PDLC_Symbol*)operation)->name);
  onWriteParameterListMultiline(thread, self, context, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, ";\n\n");
}

/// Write the definition of a single interface operation wrapper to @c stringBuilder.
static void
onWriteOperationDefinition
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* interfaceSymbolInfo,
    Arcadia_PDLC_MethodSymbol* operation,
    Arcadia_StringBuilder* stringBuilder
  )
{
  onWriteReturnType(thread, self, context, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, interfaceSymbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, ((Arcadia_PDLC_Symbol*)operation)->name);
  onWriteParameterListMultiline(thread, self, context, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n{\n");
  if (isVoidType(thread, operation->returnValueType)) {
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"  Arcadia_InterfaceCall(");
  } else {
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8"  Arcadia_InterfaceCallWithReturn(");
  }
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, interfaceSymbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8", ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, ((Arcadia_PDLC_Symbol*)operation)->name);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8", ");
  onWriteArgumentList(thread, operation, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, u8");\n}\n");
}

static void
writeIndex
  (
    Arcadia_Thread* thread,
    Arcadia_StringBuilder* output,
    Arcadia_SizeValue index
  )
{
  Arcadia_String* value = Arcadia_String_createFromSize(thread, index);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, value);
  Arcadia_StringBuilder_insertBackString(thread, output, value);
  Arcadia_ValueStack_popValues(thread, 1);
}

static Arcadia_BooleanValue
isGeneralValue
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Symbol* type
  )
{
  return Arcadia_String_isEqualTo_pn(thread, type->name, u8"Arcadia.Value", sizeof(u8"Arcadia.Value") - 1);
}

static void
writeTypeIdentity
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Symbol* type,
    Arcadia_StringBuilder* output
  )
{
  if (isVoidType(thread, type)) {
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "NULL");
    return;
  }
  Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);
  Arcadia_PDLC_Backend_SymbolInfo* info = Arcadia_PDLC_Backend_Implementation_getOrCreateInfo(thread, implementation, type);
  Arcadia_StringBuilder_insertBackCxxString(thread, output, "_");
  Arcadia_StringBuilder_insertBackString(thread, output, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, info));
  if (type->kind == Arcadia_PDLC_SymbolKind_PrimitiveType && !isGeneralValue(thread, type)) {
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "Value");
  }
  // Referenced class/interface descriptors require registration, not linking.
  Arcadia_StringBuilder_insertBackCxxString
    (
      thread, output,
      type->kind == Arcadia_PDLC_SymbolKind_Class || type->kind == Arcadia_PDLC_SymbolKind_Interface
        ? "_getRegisteredType(thread)" : "_getType(thread)"
    );
}

// The runtime has already checked exact assignability. The suffix is the
// primitive's unqualified PDL name, shared with the Arcadia_Value API.
static void
writePrimitiveSuffix
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Symbol* type,
    Arcadia_StringBuilder* output
  )
{
  static char const* suffixes[] = { "Boolean", "Integer8", "Integer16", "Integer32", "Integer64",
    "Natural8", "Natural16", "Natural32", "Natural64", "Real32", "Real64", "Size" };
  for (size_t i = 0; i < sizeof(suffixes) / sizeof(suffixes[0]); ++i) {
    char const* bytes = Arcadia_String_getBytes(thread, type->name);
    size_t length = Arcadia_String_getNumberOfBytes(thread, type->name);
    if (length == 8 + strlen(suffixes[i]) && !memcmp(bytes, "Arcadia.", 8) &&
        !memcmp(bytes + 8, suffixes[i], length - 8)) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, suffixes[i]);
      return;
    }
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
  Arcadia_Thread_jump(thread);
}

static Arcadia_BooleanValue
supportsInterfaceAdapter
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_MethodSymbol* operation
  )
{
  for (Arcadia_SizeValue i = 0; i < Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters); ++i) {
    Arcadia_PDLC_VariableSymbol* p = Arcadia_List_getObjectReferenceValueAt(thread, operation->parameters, i);
    if (p->isReference || p->isOutput || p->recordFields || isVoidType(thread, p->type)) return Arcadia_BooleanValue_False;
  }
  return Arcadia_BooleanValue_True;
}

static void
writeInterfaceMetadata
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* info,
    Arcadia_StringBuilder* output
  )
{
  Arcadia_List* operations = ((Arcadia_PDLC_InterfaceSymbol*)info->symbol)->operations;
  Arcadia_SizeValue count = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operations);
  for (Arcadia_SizeValue i = 0; i < count; ++i) {
    Arcadia_PDLC_MethodSymbol* operation = Arcadia_List_getObjectReferenceValueAt(thread, operations, i);
    if (!supportsInterfaceAdapter(thread, operation)) continue;
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "static Arcadia_Value\ninterfaceAdapter_");
    writeIndex(thread, output, i);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "\n  (\n    Arcadia_Thread* thread,\n    Arcadia_Object* object,\n    Arcadia_Value const* args\n  )\n{\n  (void)args;\n");
    Arcadia_SizeValue n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters);
    // Convert arguments into typed locals before dispatch. Enum conversions
    // must round-trip through the actual C enum representation.
    for (Arcadia_SizeValue j = 0; j < n; ++j) {
      Arcadia_PDLC_VariableSymbol* p = Arcadia_List_getObjectReferenceValueAt(thread, operation->parameters, j);
      Arcadia_PDLC_Symbol* type = p->type;
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "  ");
      onWriteTypeName(thread, self, context, type, output);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, " p");
      writeIndex(thread, output, j);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, " = ");
      if (isGeneralValue(thread, type)) {
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "args[");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "]");
      } else if (type->kind == Arcadia_PDLC_SymbolKind_Class || type->kind == Arcadia_PDLC_SymbolKind_Interface) {
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "(");
        onWriteTypeName(thread, self, context, type, output);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, ")(Arcadia_Value_isVoidValue(&args[");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "]))");
      } else if (type->kind == Arcadia_PDLC_SymbolKind_Enumeration) {
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "(");
        onWriteTypeName(thread, self, context, type, output);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, ")Arcadia_Value_getEnumerationValue(&args[");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "]).value");
      } else {
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "Arcadia_Value_get");
        writePrimitiveSuffix(thread, type, output);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "Value(&args[");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "])");
      }
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ";\n");
      if (type->kind == Arcadia_PDLC_SymbolKind_Enumeration) {
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "  if ((Arcadia_Integer64Value)p");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, " != Arcadia_Value_getEnumerationValue(&args[");
        writeIndex(thread, output, j);
        Arcadia_StringBuilder_insertBackCxxString(thread, output, "]).value) {\n    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);\n    Arcadia_Thread_jump(thread);\n  }\n");
      }
    }
    Arcadia_PDLC_Symbol* result = operation->returnValueType;
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "  ");
    if (!isVoidType(thread, result)) {
      onWriteTypeName(thread, self, context, result, output);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, " result = ");
    }
    Arcadia_StringBuilder_insertBackString(thread, output, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, info));
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "_");
    Arcadia_StringBuilder_insertBackString(thread, output, ((Arcadia_PDLC_Symbol*)operation)->name);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "(thread, object");
    for (Arcadia_SizeValue j = 0; j < n; ++j) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ", p");
      writeIndex(thread, output, j);
    }
    Arcadia_StringBuilder_insertBackCxxString(thread, output, ");\n");
    if (isVoidType(thread, result)) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);\n");
    } else if (isGeneralValue(thread, result)) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "  return result;\n");
    } else if (result->kind == Arcadia_PDLC_SymbolKind_Class || result->kind == Arcadia_PDLC_SymbolKind_Interface) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "  return result ? Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)result) : Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);\n");
    } else if (result->kind == Arcadia_PDLC_SymbolKind_Enumeration) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "  Arcadia_Integer64Value numeric = (Arcadia_Integer64Value)result;\n  if (numeric < Arcadia_Integer32Value_Minimum || numeric > Arcadia_Integer32Value_Maximum) {\n    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);\n    Arcadia_Thread_jump(thread);\n  }\n  return Arcadia_Value_makeEnumerationValue(Arcadia_EnumerationValue_make(");
      writeTypeIdentity(thread, context, result, output);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ", (Arcadia_Integer32Value)numeric));\n");
    } else {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "  return Arcadia_Value_make");
      writePrimitiveSuffix(thread, result, output);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "Value(result);\n");
    }
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "}\n\n");
  }
  Arcadia_StringBuilder_insertBackCxxString(thread, output, "static void\npublishInterfaceMembers\n  (\n    Arcadia_Thread* thread,\n    Arcadia_TypeDescriptorValue owner\n  )\n{\n");
  if (!count) {
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, NULL, 0);\n}\n\n");
    return;
  }
  Arcadia_StringBuilder_insertBackCxxString(thread, output, "  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);\n  Arcadia_Name* volatile names[");
  writeIndex(thread, output, count);
  Arcadia_StringBuilder_insertBackCxxString(thread, output, "];\n  volatile size_t lockedCount = 0;\n  Arcadia_JumpTarget jump;\n  Arcadia_Thread_pushJumpTarget(thread, &jump);\n  if (Arcadia_JumpTarget_save(&jump)) {\n    Arcadia_MethodSpecification methods[");
  writeIndex(thread, output, count);
  Arcadia_StringBuilder_insertBackCxxString(thread, output, "] = { 0 };\n");
  for (Arcadia_SizeValue i = 0; i < count; ++i) {
    Arcadia_PDLC_MethodSymbol* operation = Arcadia_List_getObjectReferenceValueAt(thread, operations, i);
    Arcadia_SizeValue n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operation->parameters);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "    methods[");
    writeIndex(thread, output, i);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "].name = Arcadia_Names_getOrCreateName(thread, u8\"");
    Arcadia_StringBuilder_insertBackString(thread, output, ((Arcadia_PDLC_Symbol*)operation)->name);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "\", sizeof(u8\"");
    Arcadia_StringBuilder_insertBackString(thread, output, ((Arcadia_PDLC_Symbol*)operation)->name);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "\") - 1);\n    { Arcadia_Status status = Arcadia_Process_lockObject(process, methods[");
    writeIndex(thread, output, i);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "].name);\n      if (status) { Arcadia_Thread_setStatus(thread, status); Arcadia_Thread_jump(thread); }\n      names[lockedCount++] = methods[");
    writeIndex(thread, output, i);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "].name;\n    }\n    methods[");
    writeIndex(thread, output, i);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "].returnType = ");
    writeTypeIdentity(thread, context, operation->returnValueType, output);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, ";\n    methods[");
    writeIndex(thread, output, i);
    Arcadia_StringBuilder_insertBackCxxString(thread, output, "].isVirtual = Arcadia_BooleanValue_True;\n");
    if (n) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "    Arcadia_TypeDescriptorValue parameterTypes_");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "[] = { ");
      for (Arcadia_SizeValue j = 0; j < n; ++j) {
        if (j) Arcadia_StringBuilder_insertBackCxxString(thread, output, ", ");
        Arcadia_PDLC_VariableSymbol* p = Arcadia_List_getObjectReferenceValueAt(thread, operation->parameters, j);
        writeTypeIdentity(thread, context, p->type, output);
      }
      Arcadia_StringBuilder_insertBackCxxString(thread, output, " };\n    Arcadia_Natural8Value qualifiers_");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "[] = { ");
      for (Arcadia_SizeValue j = 0; j < n; ++j) {
        if (j) Arcadia_StringBuilder_insertBackCxxString(thread, output, ", ");
        Arcadia_PDLC_VariableSymbol* p = Arcadia_List_getObjectReferenceValueAt(thread, operation->parameters, j);
        writeIndex(thread, output, (p->isReference ? Arcadia_ParameterQualifier_Reference : 0) | (p->isOutput ? Arcadia_ParameterQualifier_Output : 0) | (p->isReadOnly ? Arcadia_ParameterQualifier_ReadOnly : 0));
      }
      Arcadia_StringBuilder_insertBackCxxString(thread, output, " };\n    methods[");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "].numberOfParameters = ");
      writeIndex(thread, output, n);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ";\n    methods[");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "].parameterTypes = parameterTypes_");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ";\n    methods[");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "].parameterQualifiers = qualifiers_");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ";\n");
    }
    if (supportsInterfaceAdapter(thread, operation)) {
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "    methods[");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, "].invoke = &interfaceAdapter_");
      writeIndex(thread, output, i);
      Arcadia_StringBuilder_insertBackCxxString(thread, output, ";\n");
    }
  }
  Arcadia_StringBuilder_insertBackCxxString(thread, output, "    Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, methods, ");
  writeIndex(thread, output, count);
  Arcadia_StringBuilder_insertBackCxxString(thread, output, ");\n    Arcadia_Thread_popJumpTarget(thread);\n    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);\n  } else {\n    Arcadia_Thread_popJumpTarget(thread);\n    while (lockedCount) Arcadia_Process_unlockObject(process, names[--lockedCount]);\n    Arcadia_Thread_jump(thread);\n  }\n}\n\n");
}

static void
onWriteInterfaceSourceFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  )
{
  Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);
  //
  writeInterfaceMetadata(thread, self, context, symbolInfo, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "Arcadia_defineInterfaceTypeWithMembers(u8\"");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, symbolInfo->symbol->name);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\", ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, symbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, ", &publishInterfaceMembers\n");
  //
  // The extended interface types, followed by the mandatory NULL terminator.
  Arcadia_List* extendedInterfaceSymbols = ((Arcadia_PDLC_InterfaceSymbol*)symbolInfo->symbol)->extendedInterfaceSymbols;
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)extendedInterfaceSymbols); i < n; ++i) {
    Arcadia_PDLC_Symbol* extendedInterfaceSymbol = (Arcadia_PDLC_Symbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, extendedInterfaceSymbols, i, _Arcadia_PDLC_Symbol_getType(thread));
    Arcadia_PDLC_Backend_SymbolInfo* extendedInterfaceSymbolInfo =
      Arcadia_PDLC_Backend_Implementation_getOrCreateInfo(thread, implementation, extendedInterfaceSymbol);
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "                         ,\n                         _");
    Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, extendedInterfaceSymbolInfo));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_getRegisteredType(thread)");
  }
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n                         , NULL\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "                         )\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");

  Arcadia_List* operations = ((Arcadia_PDLC_InterfaceSymbol*)symbolInfo->symbol)->operations;
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operations); i < n; ++i) {
    if (i) {
      Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
    }
    Arcadia_PDLC_MethodSymbol* operation = (Arcadia_PDLC_MethodSymbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operations, i, _Arcadia_PDLC_MethodSymbol_getType(thread));
    onWriteOperationDefinition(thread, self, context, symbolInfo, operation, stringBuilder);
  }
}

static void
onWriteInterfaceHeaderFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  )
{
  Arcadia_PDLC_Symbol* interfaceSymbol = symbolInfo->symbol;
  //
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "Arcadia_declareInterfaceType(u8\"");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, interfaceSymbol->name);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\", ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, symbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, ")\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  //
  // The dispatch of the interface type. The leading "Arcadia.InterfaceDispatch" is mandatory. The
  // operations of an interface type are independent of the operations of the interface types it
  // extends, so no ancestor dispatch is embedded here.
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "struct ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxName(thread, symbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "Dispatch {\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "  Arcadia_InterfaceDispatch parent;\n");
  Arcadia_List* operations = ((Arcadia_PDLC_InterfaceSymbol*)interfaceSymbol)->operations;
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operations); i < n; ++i) {
    Arcadia_PDLC_MethodSymbol* operation = (Arcadia_PDLC_MethodSymbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operations, i, _Arcadia_PDLC_MethodSymbol_getType(thread));
    Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "  ");
    onWriteOperationSignature(thread, self, context, operation, stringBuilder);
  }
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "};\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  //
  // The operations as they are invoked on a value of the interface type.
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)operations); i < n; ++i) {
    Arcadia_PDLC_MethodSymbol* operation = (Arcadia_PDLC_MethodSymbol*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, operations, i, _Arcadia_PDLC_MethodSymbol_getType(thread));
    onWriteOperationPrototype(thread, self, context, symbolInfo, operation, stringBuilder);
  }
}

static void
onWriteSourceFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  )
{
  if (symbolInfo->symbol->completer) {
    Arcadia_PDLC_Completer_complete(thread, symbolInfo->symbol->completer, context, symbolInfo->symbol);
  }

  Arcadia_StringBuilder_clear(thread, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, COPYRIGHT);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");

  Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);

  Arcadia_PDLC_Backend_SymbolInfo* moduleSymbolInfo = Arcadia_PDLC_Backend_SymbolInfo_getModule(thread, symbolInfo);
  Arcadia_String* upperCaseName = Arcadia_PDLC_Backend_SymbolInfo_getCxxNameUpperCase(thread, moduleSymbolInfo);
  assert(NULL != upperCaseName);
  Arcadia_FilePath* includePath = Arcadia_PDLC_Backend_SymbolInfo_getCxxHeaderFilePath(thread, symbolInfo);
  assert(NULL != includePath);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#define ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, upperCaseName);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_PRIVATE (1)");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#include \"");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_Implementation_pathToCxxPath(thread, implementation, includePath));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\"");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");

  onWriteDependencies(thread, context, symbolInfo, stringBuilder, Arcadia_BooleanValue_False);
  onWriteInterfaceSourceFile(thread, self, context, symbolInfo, stringBuilder);
}

static void
onWriteHeaderFile
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  )
{
  if (symbolInfo->symbol->completer) {
    Arcadia_PDLC_Completer_complete(thread, symbolInfo->symbol->completer, context, symbolInfo->symbol);
  }

  Arcadia_PDLC_Backend_Implementation* implementation = Arcadia_PDLC_Backend_Implementation_getInstance(thread, context);

  Arcadia_StringBuilder_clear(thread, stringBuilder);
  Arcadia_PDLC_Backend_SymbolInfo* moduleSymbolInfo = Arcadia_PDLC_Backend_SymbolInfo_getModule(thread, symbolInfo);
  Arcadia_FilePath* includePath = NULL;
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, COPYRIGHT);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#if !defined(");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxNameUpperCase(thread, symbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_H_INCLUDED)");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#define ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxNameUpperCase(thread, symbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_H_INCLUDED");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#if !defined(");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxNameUpperCase(thread, moduleSymbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_PRIVATE");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, ") || 1 != ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxNameUpperCase(thread, moduleSymbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_PRIVATE");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "  ");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#error(\"do not include `");
  includePath = Arcadia_PDLC_Backend_SymbolInfo_getCxxHeaderFilePath(thread, symbolInfo);
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder,  Arcadia_PDLC_Backend_Implementation_pathToCxxPath(thread, implementation, includePath));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "` directly, include `");
  includePath = Arcadia_PDLC_Backend_SymbolInfo_getCxxHeaderFilePath(thread, moduleSymbolInfo);
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_Implementation_pathToCxxPath(thread, implementation, includePath));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "` instead\")\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#endif\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#include \"Arcadia/Ring1/Include.h\"\n");
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");

  onWriteDependencies(thread, context, symbolInfo, stringBuilder, Arcadia_BooleanValue_True);
  onWriteClassTypeForwardDeclarations(thread, context, (Arcadia_PDLC_InterfaceSymbol*)symbolInfo->symbol, stringBuilder);
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "\n");

  onWriteInterfaceHeaderFile(thread, self, context, symbolInfo, stringBuilder);

  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "#endif // ");
  Arcadia_StringBuilder_insertBackString(thread, stringBuilder, Arcadia_PDLC_Backend_SymbolInfo_getCxxNameUpperCase(thread, symbolInfo));
  Arcadia_StringBuilder_insertBackCxxString(thread, stringBuilder, "_H_INCLUDED\n");
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self
  )
{
  Arcadia_EnterConstructor(Arcadia_PDLC_Backend_InterfaceSymbolWriter);
  {
    Arcadia_ValueStack_pushNatural8Value(thread, 0);
    Arcadia_superTypeConstructor(thread, _type, self);
  }
  if (0 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_LeaveConstructor(Arcadia_PDLC_Backend_InterfaceSymbolWriter);
}

static void
destructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self
  )
{/*Intentionally empty.*/}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriterDispatch* self
  )
{
  ((Arcadia_PDLC_Backend_SymbolWriterDispatch*)self)->write = (void (*)(Arcadia_Thread*, Arcadia_PDLC_Backend_SymbolWriter*, Arcadia_PDLC_Context*, Arcadia_PDLC_Backend_CXXFileType, Arcadia_PDLC_Backend_SymbolInfo*,Arcadia_StringBuilder*)) & Arcadia_PDLC_Backend_InterfaceSymbolWriter_writeImpl;
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self
  )
{/*Intentionally empty.*/}

static void
Arcadia_PDLC_Backend_InterfaceSymbolWriter_writeImpl
  (
    Arcadia_Thread* thread,
    Arcadia_PDLC_Backend_InterfaceSymbolWriter* self,
    Arcadia_PDLC_Context* context,
    Arcadia_PDLC_Backend_CXXFileType fileType,
    Arcadia_PDLC_Backend_SymbolInfo* symbolInfo,
    Arcadia_StringBuilder* stringBuilder
  )
{
  switch (fileType) {
    case Arcadia_PDLC_Backend_CXXFileType_C: {
      onWriteSourceFile(thread, self, context, symbolInfo, stringBuilder);
    } break;
    case Arcadia_PDLC_Backend_CXXFileType_H: {
      onWriteHeaderFile(thread, self, context, symbolInfo, stringBuilder);
    } break;
  };
}

Arcadia_PDLC_Backend_InterfaceSymbolWriter*
Arcadia_PDLC_Backend_InterfaceSymbolWriter_create
  (
    Arcadia_Thread* thread
  )
{
  _Arcadia_BeginCreate(Arcadia_PDLC_Backend_InterfaceSymbolWriter);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  _Arcadia_EndCreate(Arcadia_PDLC_Backend_InterfaceSymbolWriter);
}
