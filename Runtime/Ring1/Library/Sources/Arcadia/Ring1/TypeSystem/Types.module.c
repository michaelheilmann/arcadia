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

#define ARCADIA_RING1_MODULE (1)
#include "Arcadia/Ring1/TypeSystem/Types.module.h"

#include "Arcadia/Ring1/Include.h"
#include "Arcadia/Ring1/TypeSystem/Names.module.h"
#include "Arcadia/Ring1/Atoms.module.h"

#include "Arcadia/Ring1/TypeSystem/EnumerationTypeNode.module.h"
#include "Arcadia/Ring1/TypeSystem/InterfaceTypeNode.module.h"
#include "Arcadia/Ring1/TypeSystem/InternalTypeNode.module.h"
#include "Arcadia/Ring1/TypeSystem/ObjectTypeNode.module.h"
#include "Arcadia/Ring1/TypeSystem/ScalarTypeNode.module.h"

#include <assert.h>
#include <string.h>
#include <limits.h>

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

static uint32_t g_referenceCount = 0;
static TypeNodes* g_typeNodes = NULL;

// Special runtime descriptor identities share one native descriptor family.
static TypeNode* g_valueType = NULL;
static TypeNode* g_descriptorType = NULL;
static TypeNode* g_fieldDescriptorType = NULL;
static TypeNode* g_methodDescriptorType = NULL;
static TypeNode* g_typeType = NULL;

// Descriptor storage is independent of the managed Arcadia_Object hierarchy.
// Member descriptors are address-stable for the declaring type's lifetime.
struct Arcadia_FieldDescriptor {
  Arcadia_Descriptor descriptor;
  Arcadia_Name* name;
  Arcadia_TypeDescriptorValue declaringType;
  Arcadia_TypeDescriptorValue valueType;
  size_t offset;
  size_t storageSize;
  Arcadia_BooleanValue isReadOnly;
  Arcadia_Field_GetCallbackFunction* get;
  Arcadia_Field_SetCallbackFunction* set;
};

struct Arcadia_MethodDescriptor {
  Arcadia_Descriptor descriptor;
  Arcadia_Name* name;
  Arcadia_TypeDescriptorValue declaringType;
  Arcadia_TypeDescriptorValue returnType;
  size_t numberOfParameters;
  Arcadia_TypeDescriptorValue* parameterTypes;
  Arcadia_Natural8Value* parameterQualifiers;
  Arcadia_Method_InvokeSizeValue0CallbackFunction* invokeSizeValue0;
  Arcadia_Method_InvokeSizeValue1CallbackFunction* invokeSizeValue1;
  Arcadia_BooleanValue isVirtual;
  Arcadia_Method_InvokeCallbackFunction* invoke;
};

struct Arcadia_MemberMetadata {
  size_t numberOfFields;
  Arcadia_FieldDescriptor* fields;
  size_t numberOfMethods;
  Arcadia_MethodDescriptor* methods;
};

static void
destroyMemberMetadata
  (
    Arcadia_Process* process,
    Arcadia_MemberMetadata* metadata
  )
{
  if (!metadata) {
    return;
  }
  for (size_t i = 0; metadata->fields && i < metadata->numberOfFields; ++i) {
    if (metadata->fields[i].name) {
      Arcadia_Process_unlockObject(process, metadata->fields[i].name);
    }
  }
  for (size_t i = 0; metadata->methods && i < metadata->numberOfMethods; ++i) {
    if (metadata->methods[i].name) {
      Arcadia_Process_unlockObject(process, metadata->methods[i].name);
    }
    free(metadata->methods[i].parameterTypes);
    free(metadata->methods[i].parameterQualifiers);
  }
  free(metadata->fields);
  free(metadata->methods);
  free(metadata);
}

static void
raiseInvalidMemberSpecification
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
  Arcadia_Thread_jump(thread);
}

Arcadia_DescriptorKind
Arcadia_Descriptor_getKind
  (
    Arcadia_Thread* thread,
    Arcadia_Descriptor const* self
  )
{
  if (!self) {
    raiseInvalidMemberSpecification(thread);
  }
  return self->kind;
}

Arcadia_Name*
Arcadia_FieldDescriptor_getName
  (
    Arcadia_FieldDescriptor const* self
  )
{
  return self->name;
}

Arcadia_TypeDescriptorValue
Arcadia_FieldDescriptor_getDeclaringType
  (
    Arcadia_FieldDescriptor const* self
  )
{
  return self->declaringType;
}

Arcadia_TypeDescriptorValue
Arcadia_FieldDescriptor_getValueType
  (
    Arcadia_FieldDescriptor const* self
  )
{
  return self->valueType;
}

size_t
Arcadia_FieldDescriptor_getOffset
  (
    Arcadia_FieldDescriptor const* self
  )
{
  return self->offset;
}

size_t
Arcadia_FieldDescriptor_getStorageSize
  (
    Arcadia_FieldDescriptor const* self
  )
{
  return self->storageSize;
}

Arcadia_Name*
Arcadia_MethodDescriptor_getName
  (
    Arcadia_MethodDescriptor const* self
  )
{
  return self->name;
}

Arcadia_TypeDescriptorValue
Arcadia_MethodDescriptor_getDeclaringType
  (
    Arcadia_MethodDescriptor const* self
  )
{
  return self->declaringType;
}

Arcadia_TypeDescriptorValue
Arcadia_MethodDescriptor_getReturnType
  (
    Arcadia_MethodDescriptor const* self
  )
{
  return self->returnType;
}

size_t
Arcadia_MethodDescriptor_getNumberOfParameters
  (
    Arcadia_MethodDescriptor const* self
  )
{
  return self->numberOfParameters;
}

Arcadia_TypeDescriptorValue
Arcadia_MethodDescriptor_getParameterType
  (
    Arcadia_MethodDescriptor const* self,
    size_t index
  )
{
  return index < self->numberOfParameters ? self->parameterTypes[index] : NULL;
}

Arcadia_Natural8Value
Arcadia_MethodDescriptor_getParameterQualifiers
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    size_t index
  )
{
  if (!self || index >= self->numberOfParameters) {
    raiseInvalidMemberSpecification(thread);
  }
  return self->parameterQualifiers ? self->parameterQualifiers[index] : 0;
}

static Arcadia_BooleanValue
isRegisteredTypeNode
  (
    TypeNode const* needle
  );

static void
raiseInvalidFieldType
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
  Arcadia_Thread_jump(thread);
}

static void*
getFieldAddress
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (self->descriptor.kind != Arcadia_DescriptorKind_Field) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_TypeDescriptorValue actualType = Arcadia_Object_getType(thread, object);
  if (!Arcadia_TypeDescriptor_isAssignableFrom(thread, self->declaringType, actualType)) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_SizeValue objectSize = Arcadia_ObjectType_getValueSize(thread, (Arcadia_ObjectType*)actualType);
  if (self->offset > objectSize || self->storageSize > objectSize - self->offset) {
    raiseInvalidMemberSpecification(thread);
  }
  return (void*)((unsigned char*)object + self->offset);
}

// Offset-based fallback is restricted to known native representations.
// Enumeration storage is never inferred from its size.
static Arcadia_Value
readField
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    void* address
  )
{
  if (self->get) {
    return self->get(thread, object);
  }
  if (self->valueType == _Arcadia_Value_getType(thread) && self->storageSize == sizeof(Arcadia_Value)) {
    Arcadia_Value value;
    memcpy(&value, address, sizeof(value));
    return value;
  }
  if ((Arcadia_TypeDescriptor_isObjectKind(thread, self->valueType) ||
       Arcadia_TypeDescriptor_isInterfaceKind(thread, self->valueType)) &&
      self->storageSize == sizeof(Arcadia_Object*)) {
    Arcadia_Object* value;
    memcpy(&value, address, sizeof(value));
    return value ? Arcadia_Value_makeObjectReferenceValue(value) : Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
  }
  if (self->valueType == _Arcadia_BooleanValue_getType(thread) && self->storageSize == sizeof(Arcadia_BooleanValue)) {
    Arcadia_BooleanValue value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeBooleanValue(value);
  }
  if (self->valueType == _Arcadia_Integer8Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer8Value)) {
    Arcadia_Integer8Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeInteger8Value(value);
  }
  if (self->valueType == _Arcadia_Integer16Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer16Value)) {
    Arcadia_Integer16Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeInteger16Value(value);
  }
  if (self->valueType == _Arcadia_Integer32Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer32Value)) {
    Arcadia_Integer32Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeInteger32Value(value);
  }
  if (self->valueType == _Arcadia_Integer64Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer64Value)) {
    Arcadia_Integer64Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeInteger64Value(value);
  }
  if (self->valueType == _Arcadia_Natural8Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural8Value)) {
    Arcadia_Natural8Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeNatural8Value(value);
  }
  if (self->valueType == _Arcadia_Natural16Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural16Value)) {
    Arcadia_Natural16Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeNatural16Value(value);
  }
  if (self->valueType == _Arcadia_Natural32Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural32Value)) {
    Arcadia_Natural32Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeNatural32Value(value);
  }
  if (self->valueType == _Arcadia_Natural64Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural64Value)) {
    Arcadia_Natural64Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeNatural64Value(value);
  }
  if (self->valueType == _Arcadia_Real32Value_getType(thread) && self->storageSize == sizeof(Arcadia_Real32Value)) {
    Arcadia_Real32Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeReal32Value(value);
  }
  if (self->valueType == _Arcadia_Real64Value_getType(thread) && self->storageSize == sizeof(Arcadia_Real64Value)) {
    Arcadia_Real64Value value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeReal64Value(value);
  }
  if (self->valueType == _Arcadia_SizeValue_getType(thread) && self->storageSize == sizeof(Arcadia_SizeValue)) {
    Arcadia_SizeValue value;
    memcpy(&value, address, sizeof(value));
    return Arcadia_Value_makeSizeValue(value);
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
  Arcadia_Thread_jump(thread);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static void
writeField
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    void* address,
    Arcadia_Value value
  )
{
  if (self->set) {
    self->set(thread, object, value);
    return;
  }
  if (self->get) {
    // An adapter-backed representation cannot silently fall back to raw storage.
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
    Arcadia_Thread_jump(thread);
  }
  if (self->valueType == _Arcadia_Value_getType(thread) && self->storageSize == sizeof(Arcadia_Value)) {
    memcpy(address, &value, sizeof(value));
    return;
  }
  if ((Arcadia_TypeDescriptor_isObjectKind(thread, self->valueType) ||
       Arcadia_TypeDescriptor_isInterfaceKind(thread, self->valueType)) &&
      self->storageSize == sizeof(Arcadia_Object*)) {
    Arcadia_Object* typed = Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_BooleanValue_getType(thread) && self->storageSize == sizeof(Arcadia_BooleanValue)) {
    Arcadia_BooleanValue typed = Arcadia_Value_getBooleanValue(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Integer8Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer8Value)) {
    Arcadia_Integer8Value typed = Arcadia_Value_getInteger8Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Integer16Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer16Value)) {
    Arcadia_Integer16Value typed = Arcadia_Value_getInteger16Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Integer32Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer32Value)) {
    Arcadia_Integer32Value typed = Arcadia_Value_getInteger32Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Integer64Value_getType(thread) && self->storageSize == sizeof(Arcadia_Integer64Value)) {
    Arcadia_Integer64Value typed = Arcadia_Value_getInteger64Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Natural8Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural8Value)) {
    Arcadia_Natural8Value typed = Arcadia_Value_getNatural8Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Natural16Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural16Value)) {
    Arcadia_Natural16Value typed = Arcadia_Value_getNatural16Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Natural32Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural32Value)) {
    Arcadia_Natural32Value typed = Arcadia_Value_getNatural32Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Natural64Value_getType(thread) && self->storageSize == sizeof(Arcadia_Natural64Value)) {
    Arcadia_Natural64Value typed = Arcadia_Value_getNatural64Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Real32Value_getType(thread) && self->storageSize == sizeof(Arcadia_Real32Value)) {
    Arcadia_Real32Value typed = Arcadia_Value_getReal32Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_Real64Value_getType(thread) && self->storageSize == sizeof(Arcadia_Real64Value)) {
    Arcadia_Real64Value typed = Arcadia_Value_getReal64Value(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  if (self->valueType == _Arcadia_SizeValue_getType(thread) && self->storageSize == sizeof(Arcadia_SizeValue)) {
    Arcadia_SizeValue typed = Arcadia_Value_getSizeValue(&value);
    memcpy(address, &typed, sizeof(typed));
    return;
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
  Arcadia_Thread_jump(thread);
}

Arcadia_Value
Arcadia_FieldDescriptor_getValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (!Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  Arcadia_ValueStack_pushObjectReferenceValue(thread, object);
  void* address = getFieldAddress(thread, self, object);
  Arcadia_Value result = readField(thread, self, object, address);
  Arcadia_ValueStack_pushValue(thread, &result);
  if (!Arcadia_Value_isAssignableTo(thread, &result, self->valueType)) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

void
Arcadia_FieldDescriptor_setValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (!Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  Arcadia_ValueStack_pushObjectReferenceValue(thread, object);
  Arcadia_ValueStack_pushValue(thread, &value);
  void* address = getFieldAddress(thread, self, object);
  if (self->isReadOnly) {
    raiseInvalidMemberSpecification(thread);
  }
  if (!Arcadia_Value_isAssignableTo(thread, &value, self->valueType)) {
    raiseInvalidFieldType(thread);
  }
  writeField(thread, self, object, address, value);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
}

Arcadia_SizeValue
Arcadia_FieldDescriptor_getSizeValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (self->valueType != _Arcadia_SizeValue_getType(thread) || self->storageSize != sizeof(Arcadia_SizeValue)) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_Value value = Arcadia_FieldDescriptor_getValue(thread, self, object);
  return Arcadia_Value_getSizeValue(&value);
}

void
Arcadia_FieldDescriptor_setSizeValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_SizeValue value
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (self->valueType != _Arcadia_SizeValue_getType(thread) || self->storageSize != sizeof(Arcadia_SizeValue)) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_FieldDescriptor_setValue(thread, self, object, Arcadia_Value_makeSizeValue(value));
}

Arcadia_Object*
Arcadia_FieldDescriptor_getObjectReferenceValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (!Arcadia_TypeDescriptor_isObjectKind(thread, self->valueType) || self->storageSize != sizeof(Arcadia_Object*)) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_Value value = Arcadia_FieldDescriptor_getValue(thread, self, object);
  return Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value);
}

void
Arcadia_FieldDescriptor_setObjectReferenceValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_Object* value
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (!Arcadia_TypeDescriptor_isObjectKind(thread, self->valueType) || self->storageSize != sizeof(Arcadia_Object*)) {
    raiseInvalidFieldType(thread);
  }
  Arcadia_FieldDescriptor_setValue(thread, self, object, value ? Arcadia_Value_makeObjectReferenceValue(value)
                                                              : Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
}

Arcadia_SizeValue
Arcadia_MethodDescriptor_invokeSizeValue0
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    Arcadia_Object* object
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (self->descriptor.kind != Arcadia_DescriptorKind_Method ||
      self->numberOfParameters != 0 ||
      self->returnType != _Arcadia_SizeValue_getType(thread)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }

  Arcadia_TypeDescriptorValue actualType = Arcadia_Object_getType(thread, object);
  if (!Arcadia_TypeDescriptor_isAssignableFrom(thread, self->declaringType, actualType)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }

  // Resolve the most-derived published declaration, not the static descriptor
  // held by the caller. Call through an exact-signature native adapter.
  Arcadia_MethodDescriptor const* method = self->isVirtual && ((TypeNode*)self->declaringType)->kind != Arcadia_TypeKind_Interface
    ? Arcadia_TypeDescriptor_getMethod(thread, actualType, self->name)
    : self;
  if (!method || method->returnType != self->returnType ||
      method->numberOfParameters != 0 || !method->invokeSizeValue0) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
    Arcadia_Thread_jump(thread);
  }
  return method->invokeSizeValue0(thread, object);
}

Arcadia_SizeValue
Arcadia_MethodDescriptor_invokeSizeValue1
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_SizeValue argument
  )
{
  if (!self || !object) {
    raiseInvalidMemberSpecification(thread);
  }
  if (self->descriptor.kind != Arcadia_DescriptorKind_Method ||
      self->numberOfParameters != 1 ||
      self->returnType != _Arcadia_SizeValue_getType(thread) ||
      self->parameterTypes[0] != _Arcadia_SizeValue_getType(thread) ||
      (self->parameterQualifiers && self->parameterQualifiers[0])) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_TypeDescriptorValue actualType = Arcadia_Object_getType(thread, object);
  if (!Arcadia_TypeDescriptor_isAssignableFrom(thread, self->declaringType, actualType)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_MethodDescriptor const* method = self->isVirtual && ((TypeNode*)self->declaringType)->kind != Arcadia_TypeKind_Interface
    ? Arcadia_TypeDescriptor_getMethod(thread, actualType, self->name)
    : self;
  if (!method || method->returnType != self->returnType ||
      method->numberOfParameters != 1 ||
      method->parameterTypes[0] != _Arcadia_SizeValue_getType(thread) ||
      (method->parameterQualifiers && method->parameterQualifiers[0]) ||
      !method->invokeSizeValue1) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
    Arcadia_Thread_jump(thread);
  }
  return method->invokeSizeValue1(thread, object, argument);
}

Arcadia_Value
Arcadia_MethodDescriptor_invoke
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    Arcadia_Object* object,
    size_t numberOfArguments,
    Arcadia_Value const* arguments
  )
{
  if (!self || !object || (numberOfArguments && !arguments)) {
    raiseInvalidMemberSpecification(thread);
  }
  if (self->descriptor.kind != Arcadia_DescriptorKind_Method) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  if (numberOfArguments != self->numberOfParameters) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }

  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (!Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushObjectReferenceValue(thread, object);
  for (size_t i = 0; i < numberOfArguments; ++i) {
    Arcadia_ValueStack_pushValue(thread, &arguments[i]);
  }
  Arcadia_TypeDescriptorValue actualType = Arcadia_Object_getType(thread, object);
  if (!Arcadia_TypeDescriptor_isAssignableFrom(thread, self->declaringType, actualType)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  for (size_t i = 0; i < numberOfArguments; ++i) {
    Arcadia_Natural8Value qualifiers = Arcadia_MethodDescriptor_getParameterQualifiers(thread, self, i);
    if (qualifiers & (Arcadia_ParameterQualifier_Reference | Arcadia_ParameterQualifier_Output)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
      Arcadia_Thread_jump(thread);
    }
    if (!Arcadia_Value_isAssignableTo(thread, &arguments[i], self->parameterTypes[i])) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
      Arcadia_Thread_jump(thread);
    }
  }

  Arcadia_MethodDescriptor const* method = self->isVirtual && ((TypeNode*)self->declaringType)->kind != Arcadia_TypeKind_Interface
    ? Arcadia_TypeDescriptor_getMethod(thread, actualType, self->name)
    : self;
  if (!method || method->returnType != self->returnType ||
      method->numberOfParameters != numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
    Arcadia_Thread_jump(thread);
  }
  for (size_t i = 0; i < numberOfArguments; ++i) {
    if (method->parameterTypes[i] != self->parameterTypes[i] ||
        Arcadia_MethodDescriptor_getParameterQualifiers(thread, method, i) !=
        Arcadia_MethodDescriptor_getParameterQualifiers(thread, self, i)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
      Arcadia_Thread_jump(thread);
    }
  }

  Arcadia_Value result;
  if (method->invoke) {
    result = (*method->invoke)(thread, object, arguments);
  } else if (method->invokeSizeValue0 && !numberOfArguments) {
    result = Arcadia_Value_makeSizeValue((*method->invokeSizeValue0)(thread, object));
  } else if (method->invokeSizeValue1 && numberOfArguments == 1) {
    result = Arcadia_Value_makeSizeValue
      (
        (*method->invokeSizeValue1)(thread, object, Arcadia_Value_getSizeValue(&arguments[0]))
      );
  } else {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotImplemented);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushValue(thread, &result);
  if (self->returnType ? !Arcadia_Value_isAssignableTo(thread, &result, self->returnType)
                       : !Arcadia_Value_isVoidValue(&result)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_BooleanValue
hasMatchingMethodSignature
  (
    Arcadia_MethodDescriptor const* existing,
    Arcadia_MethodSpecification const* specification
  )
{
  if (existing->returnType != specification->returnType ||
      existing->numberOfParameters != specification->numberOfParameters ||
      !existing->isVirtual || !specification->isVirtual) {
    return Arcadia_BooleanValue_False;
  }
  for (size_t i = 0; i < existing->numberOfParameters; ++i) {
    if (existing->parameterTypes[i] != specification->parameterTypes[i] ||
        (existing->parameterQualifiers ? existing->parameterQualifiers[i] : 0) !=
        (specification->parameterQualifiers ? specification->parameterQualifiers[i] : 0)) {
      return Arcadia_BooleanValue_False;
    }
  }
  return Arcadia_BooleanValue_True;
}

static Arcadia_FieldDescriptor const*
findDeclaredField
  (
    TypeNode const* node,
    Arcadia_Name* name
  )
{
  if (!node->members) {
    return NULL;
  }
  for (size_t i = 0; i < node->members->numberOfFields; ++i) {
    if (node->members->fields[i].name == name) {
      return &node->members->fields[i];
    }
  }
  return NULL;
}

static Arcadia_MethodDescriptor const*
findDeclaredMethod
  (
    TypeNode const* node,
    Arcadia_Name* name
  )
{
  if (!node->members) {
    return NULL;
  }
  for (size_t i = 0; i < node->members->numberOfMethods; ++i) {
    if (node->members->methods[i].name == name) {
      return &node->members->methods[i];
    }
  }
  return NULL;
}

static void
validateMemberLookup
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  )
{
  if (!owner || !name) {
    raiseInvalidMemberSpecification(thread);
  }
  if (!isRegisteredTypeNode((TypeNode*)owner)) {
    raiseInvalidMemberSpecification(thread);
  }
  if (!((TypeNode*)owner)->members || ((TypeNode*)owner)->state == Arcadia_TypeState_Linking) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotInitialized);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_FieldDescriptor const*
Arcadia_TypeDescriptor_getDeclaredField
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  )
{
  validateMemberLookup(thread, owner, name);
  return findDeclaredField((TypeNode*)owner, name);
}

Arcadia_MethodDescriptor const*
Arcadia_TypeDescriptor_getDeclaredMethod
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  )
{
  validateMemberLookup(thread, owner, name);
  return findDeclaredMethod((TypeNode*)owner, name);
}

Arcadia_FieldDescriptor const*
Arcadia_TypeDescriptor_getField
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  )
{
  validateMemberLookup(thread, owner, name);
  for (TypeNode* node = (TypeNode*)owner; node; ) {
    if (node->state == Arcadia_TypeState_Linking) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_NotInitialized);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_FieldDescriptor const* result = findDeclaredField(node, name);
    if (result) {
      return result;
    }
    if (node->kind != Arcadia_TypeKind_Object) {
      break;
    }
    node = ((ObjectTypeNode*)node)->parentObjectType;
  }
  return NULL;
}

// Walk each interface inheritance path. A repeated descriptor in a diamond
// is the same declaration; independent declarations are never silently merged.
static Arcadia_MethodDescriptor const*
findInterfaceMethod
  (
    Arcadia_Thread* thread,
    TypeNode* node,
    Arcadia_Name* name
  )
{
  if (!node->members || node->state == Arcadia_TypeState_Linking) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotInitialized);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_MethodDescriptor const* declared = findDeclaredMethod(node, name);
  if (declared) {
    return declared;
  }
  InterfaceTypeNode* interfaceNode = (InterfaceTypeNode*)node;
  Arcadia_MethodDescriptor const* result = NULL;
  for (size_t i = 0; i < interfaceNode->extends.size; ++i) {
    Arcadia_MethodDescriptor const* candidate = findInterfaceMethod(thread, interfaceNode->extends.elements[i], name);
    if (candidate) {
      if (result && result != candidate) {
        raiseInvalidMemberSpecification(thread);
      }
      result = candidate;
    }
  }
  return result;
}

Arcadia_MethodDescriptor const*
Arcadia_TypeDescriptor_getMethod
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  )
{
  validateMemberLookup(thread, owner, name);
  if (((TypeNode*)owner)->kind == Arcadia_TypeKind_Interface) {
    return findInterfaceMethod(thread, (TypeNode*)owner, name);
  }
  for (TypeNode* node = (TypeNode*)owner; node; ) {
    if (node->state == Arcadia_TypeState_Linking) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_NotInitialized);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_MethodDescriptor const* result = findDeclaredMethod(node, name);
    if (result) {
      return result;
    }
    if (node->kind != Arcadia_TypeKind_Object) {
      break;
    }
    node = ((ObjectTypeNode*)node)->parentObjectType;
  }
  return NULL;
}

static Arcadia_BooleanValue
isRegisteredTypeNode
  (
    TypeNode const* needle
  )
{
  if (!g_typeNodes) {
    return Arcadia_BooleanValue_False;
  }
  for (size_t i = 0; i < g_typeNodes->capacity; ++i) {
    for (TypeNode* node = g_typeNodes->buckets[i]; node; node = node->next) {
      if (node == needle) {
        return Arcadia_BooleanValue_True;
      }
    }
  }
  return Arcadia_BooleanValue_False;
}

void
Arcadia_TypeDescriptor_publishMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_FieldSpecification const* fields,
    size_t numberOfFields,
    Arcadia_MethodSpecification const* methods,
    size_t numberOfMethods
  )
{
  if (!owner || !isRegisteredTypeNode((TypeNode*)owner) ||
      (((TypeNode*)owner)->kind != Arcadia_TypeKind_Object &&
       ((TypeNode*)owner)->kind != Arcadia_TypeKind_Interface) ||
      (((TypeNode*)owner)->kind == Arcadia_TypeKind_Interface && numberOfFields) ||
      (numberOfFields && !fields) || (numberOfMethods && !methods) ||
      numberOfFields > SIZE_MAX / sizeof(Arcadia_FieldDescriptor) ||
      numberOfMethods > SIZE_MAX / sizeof(Arcadia_MethodDescriptor)) {
    raiseInvalidMemberSpecification(thread);
  }
  TypeNode* node = (TypeNode*)owner;
  if (node->members) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Exists);
    Arcadia_Thread_jump(thread);
  }
  ObjectTypeNode* objectNode = node->kind == Arcadia_TypeKind_Object ? (ObjectTypeNode*)node : NULL;
  // Validate every specification before any resource acquisition.
  for (size_t i = 0; i < numberOfFields; ++i) {
    if (!fields[i].name || !isRegisteredTypeNode((TypeNode*)fields[i].valueType) ||
        (fields[i].isReadOnly && fields[i].set) ||
        fields[i].storageSize == 0 ||
        fields[i].offset > objectNode->valueSize ||
        fields[i].storageSize > objectNode->valueSize - fields[i].offset) {
      raiseInvalidMemberSpecification(thread);
    }
    for (size_t j = 0; j < i; ++j) {
      if (fields[i].name == fields[j].name) {
        raiseInvalidMemberSpecification(thread);
      }
    }
    for (ObjectTypeNode* parent = (ObjectTypeNode*)objectNode->parentObjectType;
         parent; parent = (ObjectTypeNode*)parent->parentObjectType) {
      if (findDeclaredField((TypeNode*)parent, fields[i].name)) {
        raiseInvalidMemberSpecification(thread);
      }
    }
    // Parents can publish after their children. Reject that order's shadowing, too.
    for (size_t bucket = 0; bucket < g_typeNodes->capacity; ++bucket) {
      for (TypeNode* descendant = g_typeNodes->buckets[bucket]; descendant; descendant = descendant->next) {
        if (descendant != node && descendant->kind == Arcadia_TypeKind_Object &&
            findDeclaredField(descendant, fields[i].name) &&
            Arcadia_TypeDescriptor_isDescendantType(thread, descendant, owner)) {
          raiseInvalidMemberSpecification(thread);
        }
      }
    }
  }
  for (size_t i = 0; i < numberOfMethods; ++i) {
    if (!methods[i].name ||
        (methods[i].returnType && !isRegisteredTypeNode((TypeNode*)methods[i].returnType)) ||
        (methods[i].numberOfParameters && !methods[i].parameterTypes) ||
        methods[i].numberOfParameters > SIZE_MAX / sizeof(Arcadia_TypeDescriptorValue)) {
      raiseInvalidMemberSpecification(thread);
    }
    if (methods[i].invokeSizeValue0 &&
        (methods[i].numberOfParameters != 0 ||
         methods[i].returnType != _Arcadia_SizeValue_getType(thread))) {
      raiseInvalidMemberSpecification(thread);
    }
    if (methods[i].invokeSizeValue1 &&
        (methods[i].numberOfParameters != 1 ||
         methods[i].returnType != _Arcadia_SizeValue_getType(thread) ||
         methods[i].parameterTypes[0] != _Arcadia_SizeValue_getType(thread) ||
         (methods[i].parameterQualifiers && methods[i].parameterQualifiers[0]))) {
      raiseInvalidMemberSpecification(thread);
    }
    for (size_t j = 0; j < i; ++j) {
      if (methods[i].name == methods[j].name) {
        // Overload identity will require signature-qualified lookup.
        raiseInvalidMemberSpecification(thread);
      }
    }
    for (size_t j = 0; j < methods[i].numberOfParameters; ++j) {
      Arcadia_Natural8Value qualifiers = methods[i].parameterQualifiers ? methods[i].parameterQualifiers[j] : 0;
      if ((qualifiers & ~(Arcadia_ParameterQualifier_Reference | Arcadia_ParameterQualifier_ReadOnly | Arcadia_ParameterQualifier_Output)) ||
          ((qualifiers & Arcadia_ParameterQualifier_Output) &&
           (!(qualifiers & Arcadia_ParameterQualifier_Reference) || (qualifiers & Arcadia_ParameterQualifier_ReadOnly))) ||
          !isRegisteredTypeNode((TypeNode*)methods[i].parameterTypes[j])) {
        raiseInvalidMemberSpecification(thread);
      }
    }
    // Interface declarations own independent dispatch slots, even if names
    // coincide with ancestor operations. Do not apply class override rules.
    if (!objectNode) {
      continue;
    }
    // An override must preserve the complete signature, including its return type.
    // Check both orders: an ancestor may publish before or after a descendant.
    for (ObjectTypeNode* parent = (ObjectTypeNode*)objectNode->parentObjectType;
         parent; parent = (ObjectTypeNode*)parent->parentObjectType) {
      Arcadia_MethodDescriptor const* inherited = findDeclaredMethod((TypeNode*)parent, methods[i].name);
      if (inherited && !hasMatchingMethodSignature(inherited, &methods[i])) {
        raiseInvalidMemberSpecification(thread);
      }
    }
    for (size_t bucket = 0; bucket < g_typeNodes->capacity; ++bucket) {
      for (TypeNode* descendant = g_typeNodes->buckets[bucket]; descendant; descendant = descendant->next) {
        if (descendant != node && descendant->kind == Arcadia_TypeKind_Object &&
            Arcadia_TypeDescriptor_isDescendantType(thread, descendant, owner)) {
          Arcadia_MethodDescriptor const* existing = findDeclaredMethod(descendant, methods[i].name);
          if (existing && !hasMatchingMethodSignature(existing, &methods[i])) {
            raiseInvalidMemberSpecification(thread);
          }
        }
      }
    }
  }

  Arcadia_MemberMetadata* metadata = calloc(1, sizeof(*metadata));
  if (!metadata) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }
  metadata->numberOfFields = numberOfFields;
  metadata->numberOfMethods = numberOfMethods;
  if (numberOfFields) {
    metadata->fields = calloc(numberOfFields, sizeof(*metadata->fields));
  }
  if (numberOfMethods) {
    metadata->methods = calloc(numberOfMethods, sizeof(*metadata->methods));
  }
  if ((numberOfFields && !metadata->fields) || (numberOfMethods && !metadata->methods)) {
    destroyMemberMetadata(Arcadia_Thread_getProcess(thread), metadata);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }

  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  // No descriptor is observable while constructing the temporary metadata.
  for (size_t i = 0; i < numberOfFields; ++i) {
    Arcadia_FieldDescriptor* field = &metadata->fields[i];
    field->descriptor.kind = Arcadia_DescriptorKind_Field;
    field->declaringType = owner;
    field->valueType = fields[i].valueType;
    field->offset = fields[i].offset;
    field->storageSize = fields[i].storageSize;
    field->isReadOnly = fields[i].isReadOnly;
    field->get = fields[i].get;
    field->set = fields[i].set;
    Arcadia_Status status = Arcadia_Process_lockObject(process, fields[i].name);
    if (status) {
      destroyMemberMetadata(process, metadata);
      Arcadia_Thread_setStatus(thread, status);
      Arcadia_Thread_jump(thread);
    }
    field->name = fields[i].name;
  }
  for (size_t i = 0; i < numberOfMethods; ++i) {
    Arcadia_MethodDescriptor* method = &metadata->methods[i];
    method->descriptor.kind = Arcadia_DescriptorKind_Method;
    method->declaringType = owner;
    method->returnType = methods[i].returnType;
    method->numberOfParameters = methods[i].numberOfParameters;
    method->invokeSizeValue0 = methods[i].invokeSizeValue0;
    method->invokeSizeValue1 = methods[i].invokeSizeValue1;
    method->isVirtual = methods[i].isVirtual;
    method->invoke = methods[i].invoke;
    if (method->numberOfParameters) {
      method->parameterTypes = malloc(method->numberOfParameters * sizeof(*method->parameterTypes));
      if (!method->parameterTypes) {
        destroyMemberMetadata(process, metadata);
        Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
        Arcadia_Thread_jump(thread);
      }
      memcpy(method->parameterTypes, methods[i].parameterTypes,
             method->numberOfParameters * sizeof(*method->parameterTypes));
      if (methods[i].parameterQualifiers) {
        method->parameterQualifiers = malloc(method->numberOfParameters * sizeof(*method->parameterQualifiers));
        if (!method->parameterQualifiers) {
          destroyMemberMetadata(process, metadata);
          Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
          Arcadia_Thread_jump(thread);
        }
        memcpy(method->parameterQualifiers, methods[i].parameterQualifiers,
               method->numberOfParameters * sizeof(*method->parameterQualifiers));
      }
    }
    Arcadia_Status status = Arcadia_Process_lockObject(process, methods[i].name);
    if (status) {
      destroyMemberMetadata(process, metadata);
      Arcadia_Thread_setStatus(thread, status);
      Arcadia_Thread_jump(thread);
    }
    method->name = methods[i].name;
  }
  // Inside an ensure callback this store stages the validated collections.
  // Public readers cannot observe them until the callback succeeds.
  node->members = metadata;
  if (node->state != Arcadia_TypeState_Linking) {
    node->state = Arcadia_TypeState_Linked;
  }
}

Arcadia_BooleanValue
Arcadia_TypeDescriptor_hasPublishedMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  if (!owner || !isRegisteredTypeNode((TypeNode*)owner)) {
    raiseInvalidMemberSpecification(thread);
  }
  TypeNode* node = (TypeNode*)owner;
  return node->members && node->state == Arcadia_TypeState_Linked
    ? Arcadia_BooleanValue_True
    : Arcadia_BooleanValue_False;
}

static void
ensureLinked
  (
    Arcadia_Thread* thread,
    TypeNode* node
  );

static void
linkType
  (
    Arcadia_Thread* thread,
    TypeNode* node,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* callback,
    Arcadia_BooleanValue* inProgress,
    Arcadia_BooleanValue linkDependencies
  )
{
  // Metadata is staged until this entire link operation succeeds.
  node->state = Arcadia_TypeState_Linking;
  if (inProgress) {
    *inProgress = Arcadia_BooleanValue_True;
  }
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    if (linkDependencies) {
      if (node->kind == Arcadia_TypeKind_Object) {
        ObjectTypeNode* objectNode = (ObjectTypeNode*)node;
        if (objectNode->parentObjectType) {
          ensureLinked(thread, objectNode->parentObjectType);
        }
        for (size_t i = 0; i < objectNode->interfaceImplementations.size; ++i) {
          ensureLinked(thread, objectNode->interfaceImplementations.elements[i].interfaceType);
        }
      } else if (node->kind == Arcadia_TypeKind_Interface) {
        InterfaceTypeNode* interfaceNode = (InterfaceTypeNode*)node;
        for (size_t i = 0; i < interfaceNode->extends.size; ++i) {
          ensureLinked(thread, interfaceNode->extends.elements[i]);
        }
      }
    }
    if (callback) {
      (*callback)(thread, node);
      if (!node->members) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_NotInitialized);
        Arcadia_Thread_jump(thread);
      }
    }
    Arcadia_Thread_popJumpTarget(thread);
    node->state = Arcadia_TypeState_Linked;
    if (inProgress) {
      *inProgress = Arcadia_BooleanValue_False;
    }
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    // Keep the registered identity; only this type's staged metadata is lost.
    Arcadia_MemberMetadata* metadata = node->members;
    node->members = NULL;
    destroyMemberMetadata(Arcadia_Thread_getProcess(thread), metadata);
    node->state = Arcadia_TypeState_Registered;
    if (inProgress) {
      *inProgress = Arcadia_BooleanValue_False;
    }
    Arcadia_Thread_jump(thread);
  }
}

static void
ensureLinked
  (
    Arcadia_Thread* thread,
    TypeNode* node
  )
{
  if (node->state == Arcadia_TypeState_Linked) {
    return;
  }
  if (node->state == Arcadia_TypeState_Linking) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NotInitialized);
    Arcadia_Thread_jump(thread);
  }
  if (node->state != Arcadia_TypeState_Registered) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid);
    Arcadia_Thread_jump(thread);
  }
  linkType(thread, node, node->publishMembers, NULL, Arcadia_BooleanValue_True);
}

Arcadia_TypeState
Arcadia_TypeDescriptor_getState
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  if (!owner || !isRegisteredTypeNode((TypeNode*)owner)) {
    raiseInvalidMemberSpecification(thread);
  }
  return ((TypeNode*)owner)->state;
}

void
Arcadia_TypeDescriptor_ensureLinked
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  if (!owner || !isRegisteredTypeNode((TypeNode*)owner)) {
    raiseInvalidMemberSpecification(thread);
  }
  ensureLinked(thread, (TypeNode*)owner);
}

void
Arcadia_TypeDescriptor_ensureMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* callback,
    Arcadia_BooleanValue* inProgress
  )
{
  if (!owner || !isRegisteredTypeNode((TypeNode*)owner) || !callback || !inProgress) {
    raiseInvalidMemberSpecification(thread);
  }
  TypeNode* node = (TypeNode*)owner;
  if (node->members || node->state == Arcadia_TypeState_Linking) {
    return;
  }
  linkType(thread, node, callback, inProgress, Arcadia_BooleanValue_False);
}

void
Arcadia_TypeRegistration_reset
  (
    Arcadia_TypeRegistration* registration
  )
{
  registration->descriptor = NULL;
  registration->pendingState = Arcadia_TypeState_Unregistered;
}

Arcadia_TypeDescriptorValue
Arcadia_TypeRegistration_ensureRegistered
  (
    Arcadia_Thread* thread,
    Arcadia_TypeRegistration* registration,
    Arcadia_TypeRegistration_RegisterCallbackFunction* registerType,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* publishMembers
  )
{
  if (!registration || !registerType) {
    raiseInvalidMemberSpecification(thread);
  }
  if (registration->descriptor) {
    return registration->descriptor;
  }
  if (registration->pendingState != Arcadia_TypeState_Unregistered) {
    // A structural cycle cannot be resolved to a usable type identity.
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid);
    Arcadia_Thread_jump(thread);
  }

  registration->pendingState = Arcadia_TypeState_Registering;
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptorValue descriptor = (*registerType)(thread);
    if (!descriptor || !isRegisteredTypeNode((TypeNode*)descriptor)) {
      raiseInvalidMemberSpecification(thread);
    }
    ((TypeNode*)descriptor)->publishMembers = publishMembers;
    registration->descriptor = descriptor;
    // From here on, only the registered descriptor owns lifecycle state.
    registration->pendingState = Arcadia_TypeState_Unregistered;
    Arcadia_Thread_popJumpTarget(thread);
    return descriptor;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_TypeRegistration_reset(registration);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_TypeDescriptorValue
Arcadia_TypeRegistration_getType
  (
    Arcadia_Thread* thread,
    Arcadia_TypeRegistration* registration,
    Arcadia_TypeRegistration_RegisterCallbackFunction* registerType,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* publishMembers
  )
{
  Arcadia_TypeDescriptorValue descriptor =
    Arcadia_TypeRegistration_ensureRegistered(thread, registration, registerType, publishMembers);
  ensureLinked(thread, (TypeNode*)descriptor);
  return descriptor;
}

static Arcadia_BooleanValue
InterfaceTypeNode_isDescendantOf
  (
    InterfaceTypeNode* self,
    InterfaceTypeNode* other
  );
static Arcadia_BooleanValue
ObjectTypeNode_implementsInterface
  (
    ObjectTypeNode* self,
    InterfaceTypeNode* other
  );
static Arcadia_BooleanValue
InterfaceSpecifications_contains
  (
    Arcadia_ObjectType_InterfaceSpecification const* interfaceSpecifications,
    Arcadia_SizeValue numberOfInterfaceSpecifications,
    Arcadia_TypeDescriptorValue interfaceType
  );
static void
InterfaceSpecifications_append
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType_InterfaceSpecification** interfaceSpecifications,
    Arcadia_SizeValue* numberOfInterfaceSpecifications,
    Arcadia_SizeValue* capacityOfInterfaceSpecifications,
    Arcadia_TypeDescriptorValue interfaceType
  );
static void
InterfaceSpecifications_appendAncestors
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType_InterfaceSpecification** interfaceSpecifications,
    Arcadia_SizeValue* numberOfInterfaceSpecifications,
    Arcadia_SizeValue* capacityOfInterfaceSpecifications,
    InterfaceTypeNode* interfaceTypeNode
  );
static Arcadia_BooleanValue
InterfaceTypeNode_isDescendantOf
  (
    InterfaceTypeNode* self,
    InterfaceTypeNode* other
  )
{
  if (self == other) {
    return Arcadia_BooleanValue_True;
  }
  for (Arcadia_SizeValue i = 0, n = self->extends.size; i < n; ++i) {
    if (InterfaceTypeNode_isDescendantOf((InterfaceTypeNode*)self->extends.elements[i], other)) {
      return Arcadia_BooleanValue_True;
    }
  }
  return Arcadia_BooleanValue_False;
}

static Arcadia_BooleanValue
ObjectTypeNode_implementsInterface
  (
    ObjectTypeNode* self,
    InterfaceTypeNode* other
  )
{
  for (ObjectTypeNode* x = self; NULL != x; x = (ObjectTypeNode*)x->parentObjectType) {
    for (Arcadia_SizeValue i = 0, n = x->interfaceImplementations.size; i < n; ++i) {
      if (InterfaceTypeNode_isDescendantOf
            (
              (InterfaceTypeNode*)x->interfaceImplementations.elements[i].interfaceType,
              other
            )
          )
      {
        return Arcadia_BooleanValue_True;
      }
    }
  }
  return Arcadia_BooleanValue_False;
}

static Arcadia_BooleanValue
InterfaceSpecifications_contains
  (
    Arcadia_ObjectType_InterfaceSpecification const* interfaceSpecifications,
    Arcadia_SizeValue numberOfInterfaceSpecifications,
    Arcadia_TypeDescriptorValue interfaceType
  )
{
  for (Arcadia_SizeValue i = 0; i < numberOfInterfaceSpecifications; ++i) {
    if (interfaceSpecifications[i].interfaceType == interfaceType) {
      return Arcadia_BooleanValue_True;
    }
  }
  return Arcadia_BooleanValue_False;
}

static void
InterfaceSpecifications_append
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType_InterfaceSpecification** interfaceSpecifications,
    Arcadia_SizeValue* numberOfInterfaceSpecifications,
    Arcadia_SizeValue* capacityOfInterfaceSpecifications,
    Arcadia_TypeDescriptorValue interfaceType
  )
{
  if (InterfaceSpecifications_contains(*interfaceSpecifications, *numberOfInterfaceSpecifications, interfaceType)) {
    return;
  }
  if (*numberOfInterfaceSpecifications == *capacityOfInterfaceSpecifications) {
    if (*capacityOfInterfaceSpecifications > SIZE_MAX / 2) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_SizeValue newCapacity = *capacityOfInterfaceSpecifications ? (*capacityOfInterfaceSpecifications * 2) : 1;
    if (newCapacity > SIZE_MAX / sizeof(Arcadia_ObjectType_InterfaceSpecification)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_ObjectType_InterfaceSpecification* newInterfaceSpecifications =
      realloc(*interfaceSpecifications, sizeof(Arcadia_ObjectType_InterfaceSpecification) * newCapacity);
    if (!newInterfaceSpecifications) {
      // The caller owns the old array and releases it during transaction rollback.
      Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
      Arcadia_Thread_jump(thread);
    }
    *interfaceSpecifications = newInterfaceSpecifications;
    *capacityOfInterfaceSpecifications = newCapacity;
  }
  (*interfaceSpecifications)[*numberOfInterfaceSpecifications].interfaceType = interfaceType;
  (*interfaceSpecifications)[*numberOfInterfaceSpecifications].dispatchSize =
    ((InterfaceTypeNode*)interfaceType)->dispatchSize;
  (*interfaceSpecifications)[*numberOfInterfaceSpecifications].initializeDispatch = NULL;
  ++*numberOfInterfaceSpecifications;
}

static void
InterfaceSpecifications_appendAncestors
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType_InterfaceSpecification** interfaceSpecifications,
    Arcadia_SizeValue* numberOfInterfaceSpecifications,
    Arcadia_SizeValue* capacityOfInterfaceSpecifications,
    InterfaceTypeNode* interfaceTypeNode
  )
{
  for (Arcadia_SizeValue i = 0, n = interfaceTypeNode->extends.size; i < n; ++i) {
    InterfaceTypeNode* ancestorInterfaceTypeNode = (InterfaceTypeNode*)interfaceTypeNode->extends.elements[i];
    InterfaceSpecifications_append
      (
        thread,
        interfaceSpecifications,
        numberOfInterfaceSpecifications,
        capacityOfInterfaceSpecifications,
        (Arcadia_TypeDescriptorValue)ancestorInterfaceTypeNode
      );
    InterfaceSpecifications_appendAncestors
      (
        thread,
        interfaceSpecifications,
        numberOfInterfaceSpecifications,
        capacityOfInterfaceSpecifications,
        ancestorInterfaceTypeNode
      );
  }
}

void*
Arcadia_ObjectType_getInterfaceDispatch
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self,
    Arcadia_InterfaceType* interfaceType
  )
{
  if (!Arcadia_TypeDescriptor_isInterfaceKind(thread, interfaceType)) {
    return NULL;
  }
  InterfaceTypeNode* requested = (InterfaceTypeNode*)interfaceType;
  // The object type chain is walked from the most derived to the least derived object type,
  // so an implementation of a subtype overrides an inherited implementation of a supertype.
  for (ObjectTypeNode* x = (ObjectTypeNode*)self; NULL != x; x = (ObjectTypeNode*)x->parentObjectType) {
    // Only an implementation of the requested interface type itself is used. The dispatch of a
    // derived interface type is an independent dispatch which never is a dispatch of one of its
    // ancestors, so an object type which implements a derived interface type implements its
    // ancestors as well, with a dispatch of their own.
    for (Arcadia_SizeValue i = 0, n = x->interfaceImplementations.size; i < n; ++i) {
      if (x->interfaceImplementations.elements[i].interfaceType == (TypeNode*)requested) {
        return x->interfaceImplementations.elements[i].dispatch;
      }
    }
  }
  return NULL;
}

static TypeNodes*
TypeNodes_create
  (
    Arcadia_Process* process
  )
{
  TypeNodes* typeNodes = NULL;
  typeNodes = Arcadia_Memory_allocateUnmanaged(Arcadia_Process_getThread(process), sizeof(TypeNodes));

  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(Arcadia_Process_getThread(process), &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    typeNodes->buckets = Arcadia_Memory_allocateUnmanaged(Arcadia_Process_getThread(process), sizeof(TypeNode*) * 8);
    for (size_t i = 0, n = 8; i < n; ++i) {
      typeNodes->buckets[i] = NULL;
    }
    typeNodes->size = 0;
    typeNodes->capacity = 8;
    Arcadia_Thread_popJumpTarget(Arcadia_Process_getThread(process));
  } else {
    Arcadia_Thread_popJumpTarget(Arcadia_Process_getThread(process));
    Arcadia_Memory_deallocateUnmanaged(Arcadia_Process_getThread(process), typeNodes);
    Arcadia_Thread_jump(Arcadia_Process_getThread(process));
  }
  return typeNodes;
}

static void
TypeNodes_destroy
  (
    Arcadia_Process* process,
    TypeNodes* typeNodes
  )
{
  while (typeNodes->size) {
    for (size_t i = 0, n = typeNodes->capacity; i < n; ++i) {
      // At each iteration, remove the leaves of the type tree.
      TypeNode** previous = &typeNodes->buckets[i];
      TypeNode* current = typeNodes->buckets[i];
      while (current) {
        if (!Arcadia_TypeDescriptor_hasChildren(Arcadia_Process_getThread(process), current)) {
          TypeNode* node = current;
          *previous = current->next;
          current = current->next;
          destroyMemberMetadata(process, node->members);
          node->members = NULL;
          node->typeDestructing(NULL);
          Arcadia_Process_unlockObject(process, node);
          typeNodes->size--;
        } else {
          previous = &current->next;
          current = current->next;
        }
      }
    }
  }
  // Entries are managed by ARMS; the bucket array and container are unmanaged.
  Arcadia_Memory_deallocateUnmanaged(Arcadia_Process_getThread(process), typeNodes->buckets);
  Arcadia_Memory_deallocateUnmanaged(Arcadia_Process_getThread(process), typeNodes);
}

Arcadia_SizeValue
Arcadia_EnumerationType_getValueSize
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self
  )
{
  return ((EnumerationTypeNode*)self)->valueSize;
}

Arcadia_SizeValue
Arcadia_ObjectType_getValueSize
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self
  )
{
  return ((ObjectTypeNode*)self)->valueSize;
}

Arcadia_TypeDescriptorValue
Arcadia_ObjectType_getParentObjectType
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self
  )
{
  return ((ObjectTypeNode*)self)->parentObjectType;
}

Arcadia_Object_VisitCallbackFunction*
Arcadia_TypeDescriptor_getVisitObjectCallbackFunction
  (
    Arcadia_TypeDescriptorValue self
  )
{
  TypeNode const* typeNode = (TypeNode const*)self;
  if (!typeNode->typeOperations->objectTypeOperations) {
    return NULL;
  }
  return typeNode->typeOperations->objectTypeOperations->visit;
}

Arcadia_Object_DestructCallbackFunction*
Arcadia_TypeDescriptor_getDestructObjectCallbackFunction
  (
    Arcadia_TypeDescriptorValue self
  )
{
  TypeNode const* typeNode = (TypeNode const*)self;
  if (!typeNode->typeOperations->objectTypeOperations) {
    return NULL;
  }
  return typeNode->typeOperations->objectTypeOperations->destruct;
}

Arcadia_BooleanValue
Arcadia_TypeDescriptor_hasChildren
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue self
  )
{
  for (size_t i = 0, n = g_typeNodes->capacity; i < n; ++i) {
    TypeNode* typeNode = g_typeNodes->buckets[i];
    while (typeNode) {
      if (Arcadia_TypeDescriptor_isObjectKind(thread, self)) {
        if (Arcadia_TypeDescriptor_isObjectKind(thread, typeNode)) {
          ObjectTypeNode* objectTypeNode = (ObjectTypeNode*)typeNode;
          if (Arcadia_ObjectType_getParentObjectType(thread, objectTypeNode) == (TypeNode const*)self) {
            return Arcadia_BooleanValue_True;
          }
        }
      } else if (Arcadia_TypeDescriptor_isInterfaceKind(thread, self)) {
        if (Arcadia_TypeDescriptor_isInterfaceKind(thread, typeNode)) {
          InterfaceTypeNode* interfaceTypeNode = (InterfaceTypeNode*)typeNode;
          for (Arcadia_SizeValue j = 0, m = interfaceTypeNode->extends.size; j < m; ++j) {
            if (interfaceTypeNode->extends.elements[j] == self) {
              return Arcadia_BooleanValue_True;
            }
          }
        } else if (Arcadia_TypeDescriptor_isObjectKind(thread, typeNode)) {
          // An object type which implements this interface type holds a lock on it.
          // It must be destructed before this interface type is destructed.
          if (ObjectTypeNode_implementsInterface((ObjectTypeNode*)typeNode, (InterfaceTypeNode*)self)) {
            return Arcadia_BooleanValue_True;
          }
        }
      }
      typeNode = typeNode->next;
    }
  }
  return Arcadia_BooleanValue_False;
}

Arcadia_TypeDescriptorValue
Arcadia_registerEnumerationType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    size_t valueSize,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  )
{
  size_t hash = Arcadia_Name_getHash(thread, name);
  size_t index = hash % g_typeNodes->capacity;
  for (TypeNode* typeNode = g_typeNodes->buckets[index]; NULL != typeNode; typeNode = typeNode->next) {
    if (typeNode->name == name) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeExists);
      Arcadia_Thread_jump(thread);
    }
  }
  TypeNode* typeNode = (TypeNode*)EnumerationTypeNode_allocate(thread);
  typeNode->descriptor.kind = Arcadia_DescriptorKind_Type;
  typeNode->kind = Arcadia_TypeKind_Enumeration;
  typeNode->name = name;
  typeNode->typeOperations = typeOperations;
  ((EnumerationTypeNode*)typeNode)->valueSize = valueSize;
  typeNode->typeDestructing = typeDestructing;

  assert(NULL != typeNode->typeOperations);

  // Establish registry ownership before publishing the identity.
  if (Arcadia_Process_lockObject(Arcadia_Thread_getProcess(thread), typeNode)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }

  typeNode->state = Arcadia_TypeState_Registered;
  typeNode->next = g_typeNodes->buckets[index];
  g_typeNodes->buckets[index] = typeNode;
  g_typeNodes->size++;

  return typeNode;
}

// Release only dependencies whose locks were successfully acquired.
// Clearing the record also makes the later ARMS finalizer harmless.
static void
InterfaceTypeNode_rollbackRegistration
  (
    InterfaceTypeNode* node
  )
{
  for (Arcadia_SizeValue i = 0; i < node->extends.size; ++i) {
    Arcadia_ARMS_unlock(node->extends.elements[i]);
  }
  free(node->extends.elements);
  node->extends.elements = NULL;
  node->extends.size = 0;
}

Arcadia_TypeDescriptorValue
Arcadia_registerInterfaceType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    size_t dispatchSize,
    size_t numberOfExtendedInterfaces,
    Arcadia_TypeDescriptorValue const* extendedInterfaces,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  )
{
  size_t hash = Arcadia_Name_getHash(thread, name);
  assert(NULL != g_typeNodes);
  size_t index = hash % g_typeNodes->capacity;
  for (TypeNode* existing = g_typeNodes->buckets[index]; NULL != existing; existing = existing->next) {
    if (existing->name == name) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeExists);
      Arcadia_Thread_jump(thread);
    }
  }
  if (dispatchSize < sizeof(Arcadia_InterfaceDispatch) ||
      (numberOfExtendedInterfaces && !extendedInterfaces) ||
      numberOfExtendedInterfaces > SIZE_MAX / sizeof(TypeNode*)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }

  TypeNode* typeNode = (TypeNode*)InterfaceTypeNode_allocate(thread);
  InterfaceTypeNode* node = (InterfaceTypeNode*)typeNode;
  typeNode->descriptor.kind = Arcadia_DescriptorKind_Type;
  typeNode->kind = Arcadia_TypeKind_Interface;
  typeNode->name = name;
  typeNode->typeOperations = NULL;
  typeNode->typeDestructing = typeDestructing;
  node->dispatchSize = dispatchSize;

  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  if (Arcadia_Process_lockObject(process, typeNode)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }

  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    if (numberOfExtendedInterfaces) {
      node->extends.elements = malloc(sizeof(TypeNode*) * numberOfExtendedInterfaces);
      if (!node->extends.elements) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
        Arcadia_Thread_jump(thread);
      }
      for (Arcadia_SizeValue i = 0; i < numberOfExtendedInterfaces; ++i) {
        Arcadia_TypeDescriptorValue extended = extendedInterfaces[i];
        if (!extended || !Arcadia_TypeDescriptor_isInterfaceKind(thread, extended)) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
          Arcadia_Thread_jump(thread);
        }
        if (Arcadia_Process_lockObject(process, extended)) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
          Arcadia_Thread_jump(thread);
        }
        node->extends.elements[i] = (TypeNode*)extended;
        ++node->extends.size;
      }
    }

    // All operations that can fail have completed; publish exactly once.
    typeNode->state = Arcadia_TypeState_Registered;
    typeNode->next = g_typeNodes->buckets[index];
    g_typeNodes->buckets[index] = typeNode;
    ++g_typeNodes->size;
    Arcadia_Thread_popJumpTarget(thread);
    return typeNode;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    InterfaceTypeNode_rollbackRegistration(node);
    Arcadia_Process_unlockObject(process, typeNode);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_TypeDescriptorValue
Arcadia_registerInternalType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  )
{
  size_t hash = Arcadia_Name_getHash(thread, name);
  assert(NULL != g_typeNodes);
  size_t index = hash % g_typeNodes->capacity;
  for (TypeNode* typeNode = g_typeNodes->buckets[index]; NULL != typeNode; typeNode = typeNode->next) {
    if (typeNode->name == name) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeExists);
      Arcadia_Thread_jump(thread);
    }
  }
  TypeNode* typeNode = (TypeNode*)InternalTypeNode_allocate(thread);
  typeNode->descriptor.kind = Arcadia_DescriptorKind_Type;
  typeNode->kind = Arcadia_TypeKind_Internal;
  typeNode->name = name;
  typeNode->typeOperations = typeOperations;
  ((InternalTypeNode*)typeNode)->valueSize = 0;
  typeNode->typeDestructing = typeDestructing;

  //assert(NULL != typeNode->typeOperations);
  //assert(NULL == typeNode->typeOperations->objectTypeOperations);

  // Establish registry ownership before publishing the identity.
  if (Arcadia_Process_lockObject(Arcadia_Thread_getProcess(thread), typeNode)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }

  typeNode->state = Arcadia_TypeState_Registered;
  typeNode->next = g_typeNodes->buckets[index];
  g_typeNodes->buckets[index] = typeNode;
  g_typeNodes->size++;

  return typeNode;
}

Arcadia_TypeDescriptorValue
Arcadia_registerObjectType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    size_t valueSize,
    Arcadia_TypeDescriptorValue parentObjectType,
    size_t dispatchSize,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  )
{
  return Arcadia_registerObjectTypeWithInterfaces
    (
      thread,
      name,
      valueSize,
      parentObjectType,
      dispatchSize,
      typeOperations,
      NULL,
      0,
      typeDestructing
    );
}

// An unpublished object-type node can be finalized by ARMS later. Reset every
// owned member after rollback so its finalizer does not release anything twice.
static void
ObjectTypeNode_rollbackRegistration
  (
    ObjectTypeNode* node
  )
{
  if (node->parentObjectType) {
    Arcadia_ARMS_unlock(node->parentObjectType);
    node->parentObjectType = NULL;
  }
  for (Arcadia_SizeValue i = 0; i < node->interfaceImplementations.size; ++i) {
    ObjectTypeNode_InterfaceImplementation* implementation = &node->interfaceImplementations.elements[i];
    if (implementation->interfaceType) {
      Arcadia_ARMS_unlock(implementation->interfaceType);
      implementation->interfaceType = NULL;
    }
    free(implementation->dispatch);
    implementation->dispatch = NULL;
  }
  free(node->interfaceImplementations.elements);
  node->interfaceImplementations.elements = NULL;
  node->interfaceImplementations.size = 0;
  free(node->dispatch);
  node->dispatch = NULL;
}

// Keep mutable transaction bookkeeping outside the setjmp stack frame.
typedef struct ObjectTypeRegistrationTransaction {
  ObjectTypeNode* node;
  Arcadia_ObjectType_InterfaceSpecification* expandedInterfaces;
  Arcadia_BooleanValue nodeLocked;
} ObjectTypeRegistrationTransaction;

Arcadia_TypeDescriptorValue
Arcadia_registerObjectTypeWithInterfaces
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    size_t valueSize,
    Arcadia_TypeDescriptorValue parentObjectType,
    size_t dispatchSize,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_ObjectType_InterfaceSpecification const* interfaceSpecifications,
    size_t numberOfInterfaceSpecifications,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  )
{
  size_t hash = Arcadia_Name_getHash(thread, name);
  size_t index = hash % g_typeNodes->capacity;
  for (TypeNode* existing = g_typeNodes->buckets[index]; NULL != existing; existing = existing->next) {
    if (existing->name == name) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeExists);
      Arcadia_Thread_jump(thread);
    }
  }
  if (!typeOperations || !typeOperations->objectTypeOperations ||
      (parentObjectType && !Arcadia_TypeDescriptor_isObjectKind(thread, parentObjectType)) ||
      (numberOfInterfaceSpecifications && !interfaceSpecifications) ||
      numberOfInterfaceSpecifications > SIZE_MAX / sizeof(Arcadia_ObjectType_InterfaceSpecification)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }

  ObjectTypeNode* parent = (ObjectTypeNode*)parentObjectType;
  if (parent && dispatchSize < parent->dispatchSize) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }

  ObjectTypeRegistrationTransaction* transaction = calloc(1, sizeof(ObjectTypeRegistrationTransaction));
  if (!transaction) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_ObjectType_InterfaceSpecification const* effectiveInterfaces = interfaceSpecifications;
    Arcadia_SizeValue count = numberOfInterfaceSpecifications;
    Arcadia_SizeValue capacity = count;

    if (count) {
      transaction->expandedInterfaces = malloc(sizeof(*transaction->expandedInterfaces) * count);
      if (!transaction->expandedInterfaces) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
        Arcadia_Thread_jump(thread);
      }
      memcpy
        (
          transaction->expandedInterfaces,
          interfaceSpecifications,
          sizeof(*transaction->expandedInterfaces) * count
        );
      for (Arcadia_SizeValue i = 0; i < count; ++i) {
        Arcadia_TypeDescriptorValue interfaceType = transaction->expandedInterfaces[i].interfaceType;
        if (!interfaceType || !Arcadia_TypeDescriptor_isInterfaceKind(thread, interfaceType) ||
            transaction->expandedInterfaces[i].dispatchSize < ((InterfaceTypeNode*)interfaceType)->dispatchSize) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
          Arcadia_Thread_jump(thread);
        }
      }
      // This also adds independent ancestor-interface dispatch specifications.
      for (Arcadia_SizeValue i = 0; i < count; ++i) {
        InterfaceSpecifications_appendAncestors
          (
            thread,
            &transaction->expandedInterfaces,
            &count,
            &capacity,
            (InterfaceTypeNode*)transaction->expandedInterfaces[i].interfaceType
          );
      }
      effectiveInterfaces = transaction->expandedInterfaces;
    }

    transaction->node = ObjectTypeNode_allocate(thread);
    ObjectTypeNode* node = transaction->node;
    TypeNode* typeNode = (TypeNode*)node;
    typeNode->descriptor.kind = Arcadia_DescriptorKind_Type;
    typeNode->kind = Arcadia_TypeKind_Object;
    typeNode->name = name;
    typeNode->typeOperations = typeOperations;
    typeNode->publishMembers = typeOperations->publishMembers;
    typeNode->typeDestructing = typeDestructing;
    node->valueSize = valueSize;
    node->dispatchSize = dispatchSize;

    // Root the unfinished node across all allocations and user dispatch callbacks.
    if (Arcadia_Process_lockObject(process, typeNode)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
      Arcadia_Thread_jump(thread);
    }
    transaction->nodeLocked = Arcadia_BooleanValue_True;

    if (parent) {
      if (Arcadia_Process_lockObject(process, parent)) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
        Arcadia_Thread_jump(thread);
      }
      node->parentObjectType = (TypeNode*)parent;
    }

    if (count) {
      if (count > SIZE_MAX / sizeof(ObjectTypeNode_InterfaceImplementation)) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
        Arcadia_Thread_jump(thread);
      }
      node->interfaceImplementations.elements = calloc(count, sizeof(ObjectTypeNode_InterfaceImplementation));
      if (!node->interfaceImplementations.elements) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
        Arcadia_Thread_jump(thread);
      }
      for (Arcadia_SizeValue i = 0; i < count; ++i) {
        Arcadia_TypeDescriptorValue interfaceType = effectiveInterfaces[i].interfaceType;
        InterfaceTypeNode* interfaceNode = (InterfaceTypeNode*)interfaceType;
        ObjectTypeNode_InterfaceImplementation* implementation = &node->interfaceImplementations.elements[i];
        size_t interfaceDispatchSize = effectiveInterfaces[i].dispatchSize;
        implementation->dispatchSize = interfaceDispatchSize;
        implementation->dispatch = malloc(interfaceDispatchSize ? interfaceDispatchSize : 1);
        if (!implementation->dispatch) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
          Arcadia_Thread_jump(thread);
        }
        node->interfaceImplementations.size = i + 1;
        memset(implementation->dispatch, 0, interfaceDispatchSize);
        if (parent) {
          void* inherited = Arcadia_ObjectType_getInterfaceDispatch
            (
              thread,
              (Arcadia_ObjectType*)parent,
              (Arcadia_InterfaceType*)interfaceType
            );
          if (inherited) {
            memcpy(implementation->dispatch, inherited, interfaceNode->dispatchSize);
          }
        }
        if (effectiveInterfaces[i].initializeDispatch) {
          (*effectiveInterfaces[i].initializeDispatch)(thread, (Arcadia_InterfaceDispatch*)implementation->dispatch);
        }
        ((Arcadia_InterfaceDispatch*)implementation->dispatch)->objectType = typeNode;
        ((Arcadia_InterfaceDispatch*)implementation->dispatch)->interfaceType = interfaceType;
        if (Arcadia_Process_lockObject(process, interfaceType)) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
          Arcadia_Thread_jump(thread);
        }
        implementation->interfaceType = (TypeNode*)interfaceType;
      }
    }

    node->dispatch = malloc(dispatchSize ? dispatchSize : 1);
    if (!node->dispatch) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
      Arcadia_Thread_jump(thread);
    }
    memset(node->dispatch, 0, dispatchSize);
    if (parent && parent->dispatch) {
      memcpy(node->dispatch, parent->dispatch, parent->dispatchSize);
    }
    if (typeOperations->objectTypeOperations->initializeDispatch && dispatchSize >= sizeof(Arcadia_ObjectDispatch)) {
      (*typeOperations->objectTypeOperations->initializeDispatch)(thread, node->dispatch);
    }
    if (dispatchSize >= sizeof(Arcadia_ObjectDispatch)) {
      ((Arcadia_ObjectDispatch*)node->dispatch)->type = typeNode;
    }

    assert(NULL != typeNode->typeOperations->objectTypeOperations->construct);
    // User dispatch callbacks may have registered a type with this name.
    for (TypeNode* existing = g_typeNodes->buckets[index]; NULL != existing; existing = existing->next) {
      if (existing->name == name) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeExists);
        Arcadia_Thread_jump(thread);
      }
    }
    // No failure-capable work follows publication.
    typeNode->state = Arcadia_TypeState_Registered;
    typeNode->next = g_typeNodes->buckets[index];
    g_typeNodes->buckets[index] = typeNode;
    ++g_typeNodes->size;
    Arcadia_Thread_popJumpTarget(thread);
    free(transaction->expandedInterfaces);
    free(transaction);
    return typeNode;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    if (transaction->node) {
      ObjectTypeNode_rollbackRegistration(transaction->node);
      if (transaction->nodeLocked) {
        Arcadia_Process_unlockObject(process, transaction->node);
      }
    }
    free(transaction->expandedInterfaces);
    free(transaction);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_TypeDescriptorValue
Arcadia_registerScalarType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  )
{
  size_t hash = Arcadia_Name_getHash(thread, name);
  size_t index = hash % g_typeNodes->capacity;
  for (TypeNode* typeNode = g_typeNodes->buckets[index]; NULL != typeNode; typeNode = typeNode->next) {
    if (typeNode->name == name) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeExists);
      Arcadia_Thread_jump(thread);
    }
  }
  TypeNode* typeNode = (TypeNode*)ScalarTypeNode_allocate(thread);
  typeNode->descriptor.kind = Arcadia_DescriptorKind_Type;
  typeNode->kind = Arcadia_TypeKind_Scalar;
  typeNode->name = name;
  typeNode->typeOperations = typeOperations;
  ((ScalarTypeNode*)typeNode)->valueSize = 0;
  typeNode->typeDestructing = typeDestructing;

  assert(NULL != typeNode->typeOperations);
  assert(NULL == typeNode->typeOperations->objectTypeOperations);

  // Establish registry ownership before publishing the identity.
  if (Arcadia_Process_lockObject(Arcadia_Thread_getProcess(thread), typeNode)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_AllocationFailed);
    Arcadia_Thread_jump(thread);
  }

  typeNode->state = Arcadia_TypeState_Registered;
  typeNode->next = g_typeNodes->buckets[index];
  g_typeNodes->buckets[index] = typeNode;
  g_typeNodes->size++;

  return typeNode;
}

Arcadia_BooleanValue
Arcadia_TypeDescriptor_isDescendantType
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue self,
    Arcadia_TypeDescriptorValue other
  )
{
  TypeNode* a = (TypeNode*)self;
  TypeNode* b = (TypeNode*)other;

  // Native descriptor types have a separate conceptual hierarchy. They must
  // not participate in Arcadia_Object's inheritance or interface dispatch.
  if (g_descriptorType && b == g_descriptorType) {
    return a == g_descriptorType ||
           (g_typeType && a == g_typeType) ||
           (g_fieldDescriptorType && a == g_fieldDescriptorType) ||
           (g_methodDescriptorType && a == g_methodDescriptorType);
  }

  if (a->kind == b->kind) {
    if (a->kind == Arcadia_TypeKind_Object) {
      ObjectTypeNode* x = (ObjectTypeNode*)a,
                    * y = (ObjectTypeNode*)b;
      do {
        if (x == y) {
          return Arcadia_BooleanValue_True;
        }
        x = (ObjectTypeNode*)x->parentObjectType;
      } while (NULL != x);
      return Arcadia_BooleanValue_False;
    } else if (a->kind == Arcadia_TypeKind_Interface) {
      return InterfaceTypeNode_isDescendantOf((InterfaceTypeNode*)a, (InterfaceTypeNode*)b);
    } else {
      return a == b;
    }
  } else if (a->kind == Arcadia_TypeKind_Object && b->kind == Arcadia_TypeKind_Interface) {
    return ObjectTypeNode_implementsInterface((ObjectTypeNode*)a, (InterfaceTypeNode*)b);
  } else {
    return Arcadia_BooleanValue_False;
  }
}

Arcadia_BooleanValue
Arcadia_TypeDescriptor_isAssignableFrom
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue target,
    Arcadia_TypeDescriptorValue source
  )
{
  if (!isRegisteredTypeNode((TypeNode*)target) || !isRegisteredTypeNode((TypeNode*)source)) {
    raiseInvalidMemberSpecification(thread);
  }
  return target == g_valueType || Arcadia_TypeDescriptor_isDescendantType(thread, source, target);
}

Arcadia_TypeDescriptorValue
Arcadia_getTypeDescriptorByName
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name
  )
{
  size_t hash = Arcadia_Name_getHash(thread, name);
  size_t index = hash % g_typeNodes->capacity;
  for (TypeNode* typeNode = g_typeNodes->buckets[index]; NULL != typeNode; typeNode = typeNode->next) {
    if (typeNode->name == name) {
      return typeNode;
    }
  }
  Arcadia_logf(Arcadia_LogFlags_Error, "type `%.*s` not found\n", Arcadia_Name_getNumberOfBytes(thread, name) > INT_MAX ? INT_MAX : Arcadia_Name_getNumberOfBytes(thread, name), name);
  Arcadia_Thread_setStatus(thread, Arcadia_Status_TypeNotExists);
  Arcadia_Thread_jump(thread);
}

Arcadia_ObjectDispatch*
Arcadia_ObjectType_getDispatch
  (
    Arcadia_ObjectType* type
  )
{
  assert(NULL != type);
  ObjectTypeNode* typeNode = (ObjectTypeNode*)type;
  assert(NULL != typeNode->dispatch);
  return typeNode->dispatch;
}

Arcadia_TypeDescriptor_Operations const*
Arcadia_TypeDescriptor_getOperations
  (
    Arcadia_TypeDescriptorValue type
  )
{
  TypeNode* typeNode = (TypeNode*)type;
  return typeNode->typeOperations;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

static TypeNode* g_memoryType = NULL;

static void
memoryTypeDestructing
  (
    void* context
  )
{ g_memoryType = NULL; }

Arcadia_TypeDescriptorValue
_Arcadia_Memory_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_memoryType) {
    g_memoryType = Arcadia_registerInternalType(thread, Arcadia_Names_getOrCreateName(thread, u8"Arcadia.Memory", sizeof(u8"Arcadia.Memory") - 1), NULL, &memoryTypeDestructing);
  }
  return g_memoryType;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

// The descriptor kinds have separate native runtime type identities. They are
// never Arcadia_Object instances; no per-descriptor managed wrapper is created.
static void
descriptorTypeDestructing
  (
    void* context
  )
{
  g_descriptorType = NULL;
}

static void
fieldDescriptorTypeDestructing
  (
    void* context
  )
{
  g_fieldDescriptorType = NULL;
}

static void
methodDescriptorTypeDestructing
  (
    void* context
  )
{
  g_methodDescriptorType = NULL;
}

static void
valueTypeDestructing
  (
    void* context
  )
{
  g_valueType = NULL;
}

Arcadia_TypeDescriptorValue
_Arcadia_Value_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_valueType) {
    g_valueType = Arcadia_registerInternalType
      (
        thread,
        Arcadia_Names_getOrCreateName(thread, u8"Arcadia.Value", sizeof(u8"Arcadia.Value") - 1),
        NULL,
        &valueTypeDestructing
      );
  }
  return g_valueType;
}

Arcadia_TypeDescriptorValue
_Arcadia_Descriptor_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_descriptorType) {
    Arcadia_Name* name = Arcadia_Names_getOrCreateName
      (
        thread,
        u8"Arcadia.Descriptor",
        sizeof(u8"Arcadia.Descriptor") - 1
      );
    g_descriptorType = Arcadia_registerInternalType
      (
        thread, name, NULL, &descriptorTypeDestructing
      );
  }
  return g_descriptorType;
}

Arcadia_TypeDescriptorValue
_Arcadia_FieldDescriptor_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_fieldDescriptorType) {
    Arcadia_Name* name = Arcadia_Names_getOrCreateName
      (
        thread,
        u8"Arcadia.FieldDescriptor",
        sizeof(u8"Arcadia.FieldDescriptor") - 1
      );
    g_fieldDescriptorType = Arcadia_registerInternalType
      (
        thread, name, NULL, &fieldDescriptorTypeDestructing
      );
  }
  return g_fieldDescriptorType;
}

Arcadia_TypeDescriptorValue
_Arcadia_MethodDescriptor_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_methodDescriptorType) {
    Arcadia_Name* name = Arcadia_Names_getOrCreateName
      (
        thread,
        u8"Arcadia.MethodDescriptor",
        sizeof(u8"Arcadia.MethodDescriptor") - 1
      );
    g_methodDescriptorType = Arcadia_registerInternalType
      (
        thread, name, NULL, &methodDescriptorTypeDestructing
      );
  }
  return g_methodDescriptorType;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

static void
typeTypeDestructing
  (
    void* context
  )
{
  g_typeType = NULL;
}

Arcadia_TypeDescriptorValue
_Arcadia_TypeDescriptor_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_typeType) {
    g_typeType = Arcadia_registerInternalType(thread, Arcadia_Names_getOrCreateName(thread, u8"Arcadia.TypeDescriptor", sizeof(u8"Arcadia.TypeDescriptor") - 1), NULL, &typeTypeDestructing);
  }
  return g_typeType;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

static TypeNode* g_atomType = NULL;

static void
atomTypeDestructing
  (
    void* context
  )
{
  g_atomType = NULL;
}

Arcadia_TypeDescriptorValue
_Arcadia_AtomValue_getType
  (
    Arcadia_Thread* thread
  )
{
  if (!g_atomType) {
    g_atomType = Arcadia_registerInternalType(thread, Arcadia_Names_getOrCreateName(thread, u8"Arcadia.Atom", sizeof(u8"Arcadia.Atom") - 1), NULL, &atomTypeDestructing);
  }
  return g_atomType;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

Arcadia_DefineModule("Arcadia.Types", Arcadia_Types);

static void
_Arcadia_Types_onPreMark
  (
    Arcadia_Thread* thread,
    bool purgeCache
  )
{/*Intentionally empty.*/}

static void
_Arcadia_Types_onFinalize
  (
    Arcadia_Thread* thread,
    size_t* destroyed
  )
{
  *destroyed = 0;
}

static void
startupDependencies
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_Names_getModule(process)->onStartUp(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Atoms_getModule(process)->onStartUp(thread);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Names_getModule(process)->onShutDown(thread);
    Arcadia_Thread_jump(thread);
  }
}

static void
shutdownDependencies
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_Atoms_getModule(process)->onShutDown(thread);
  Arcadia_Names_getModule(process)->onShutDown(thread);
}

static void
_Arcadia_Types_onStartUp
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  if (g_referenceCount == UINT32_MAX) {
    Arcadia_logf(Arcadia_LogFlags_Error, "corrupted reference counter\n");
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid);
    Arcadia_Thread_jump(thread);
  }
  if (g_referenceCount == 0) {
    startupDependencies(thread);
    g_typeNodes = TypeNodes_create(process);
    if (!g_typeNodes) {
      shutdownDependencies(thread);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_JumpTarget jumpTarget;
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      Arcadia_Process_addArenaPreMarkCallback(process, &_Arcadia_Types_onPreMark);
      Arcadia_Process_addArenaVisitCallback(process, &_Arcadia_Types_onVisit);
      Arcadia_Process_addArenaFinalizeCallback(process, &_Arcadia_Types_onFinalize);
      Arcadia_Thread_popJumpTarget(thread);
    } else {
      Arcadia_Thread_popJumpTarget(Arcadia_Process_getThread(process));
      Arcadia_Process_removeArenaFinalizeCallback(process, &_Arcadia_Types_onFinalize);
      Arcadia_Process_removeArenaVisitCallback(process, &_Arcadia_Types_onVisit);
      Arcadia_Process_removeArenaPreMarkCallback(process, &_Arcadia_Types_onPreMark);
      TypeNodes_destroy(process, g_typeNodes);
      g_typeNodes = NULL;
      Arcadia_Status status = Arcadia_Process_runARMS(process, true);
      if (status) {
        /*Intentionally empty.*/
      }
      shutdownDependencies(thread);
      Arcadia_Thread_jump(thread);
    }
  }
  g_referenceCount++;
}

static void
_Arcadia_Types_onShutDown
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  if (g_referenceCount == 0) {
    Arcadia_logf(Arcadia_LogFlags_Error, "corrupted reference counter\n");
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid);
    Arcadia_Thread_jump(thread);
  }
  g_referenceCount--;
  if (0 == g_referenceCount) {
    Arcadia_Status status;
    status = Arcadia_Process_runARMS(process, true);
    if (status) {
      /* Intentionally empty.*/
    }
    status = Arcadia_Process_runARMS(process, true);
    if (status) {
      /* Intentionally empty.*/
    }
    TypeNodes_destroy(process, g_typeNodes);
    g_typeNodes = NULL;
    Arcadia_Process_removeArenaFinalizeCallback(process, &_Arcadia_Types_onFinalize);
    Arcadia_Process_removeArenaVisitCallback(process, &_Arcadia_Types_onVisit);
    Arcadia_Process_removeArenaPreMarkCallback(process, &_Arcadia_Types_onPreMark);
    shutdownDependencies(thread);
  }
}

static void
_Arcadia_Types_onVisit
  (
    Arcadia_Thread* thread
  )
{/*Intentionally empty.*/}
