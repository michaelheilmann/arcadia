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

#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Arcadia.Ring1.Tests.ObjectTypeTests/MyObjectA.h"
#include "Arcadia.Ring1.Tests.ObjectTypeTests/MyObjectB.h"

static void
test
  (
    Arcadia_Thread* thread
  )
{
  // Register the descriptor's own type before creating the object.
  Arcadia_TypeDescriptorValue descriptorType = _Arcadia_TypeDescriptor_getType(thread);
  Arcadia_MyObjectB* o = Arcadia_MyObjectB_create(thread);
  Arcadia_TypeDescriptorValue t = Arcadia_Object_getType(thread, (Arcadia_Object*)o);
  if (t != _Arcadia_MyObjectB_getType(thread) ||
      Arcadia_TypeDescriptor_getKind(thread, t) != Arcadia_TypeKind_Object) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    return;
  }

  Arcadia_Value objectValue = Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)o);
  if (Arcadia_Value_getTypeDescriptor(thread, &objectValue) != t) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    return;
  }

  // The numeric tag is part of the stable first-class value representation.
  if (Arcadia_ValueTag_TypeDescriptor != 19) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    return;
  }

  Arcadia_Value selfDescriptorValue = Arcadia_Value_makeTypeDescriptorValue(descriptorType);
  if (Arcadia_Value_getTypeDescriptor(thread, &selfDescriptorValue) != descriptorType ||
      Arcadia_Value_getTypeDescriptorValue(&selfDescriptorValue) != descriptorType) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    return;
  }

  Arcadia_Value descriptorValue = Arcadia_Value_makeTypeDescriptorValue(t);
  if (Arcadia_Value_getTag(&descriptorValue) != Arcadia_ValueTag_TypeDescriptor ||
      !Arcadia_Value_isTypeDescriptorValue(&descriptorValue) ||
      Arcadia_Value_getTypeDescriptorValue(&descriptorValue) != t ||
      Arcadia_Value_getTypeDescriptor(thread, &descriptorValue) != descriptorType) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    return;
  }

  // Boxing preserves the identity-based equality and hash contract.
  Arcadia_Value sameDescriptorValue = Arcadia_Value_makeTypeDescriptorValue(t);
  Arcadia_Value differentDescriptorValue = Arcadia_Value_makeTypeDescriptorValue(descriptorType);
  if (!Arcadia_Value_isEqualTo(thread, &descriptorValue, &sameDescriptorValue) ||
      Arcadia_Value_isEqualTo(thread, &descriptorValue, &differentDescriptorValue) ||
      Arcadia_Value_getHash(thread, &descriptorValue) != Arcadia_Value_getHash(thread, &sameDescriptorValue) ||
      !Arcadia_Value_isInstanceOf(thread, &descriptorValue, descriptorType)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    return;
  }
}

static void
registrationConstruct
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self
  )
{
  // Not invoked by this registration-only test.
}

static void
registrationDestruct
  (
    void* context
  )
{
  // The test keeps no descriptor cache.
}

static void
registrationFailDispatch
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectDispatch* dispatch
  )
{
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
  Arcadia_Thread_jump(thread);
}

static const Arcadia_ObjectType_Operations failingObjectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = &registrationConstruct,
  .initializeDispatch = &registrationFailDispatch,
};

static const Arcadia_ObjectType_Operations workingObjectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = &registrationConstruct,
};

static const Arcadia_TypeDescriptor_Operations failingRegistrationOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &failingObjectOperations,
};

static const Arcadia_TypeDescriptor_Operations workingRegistrationOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &workingObjectOperations,
};

static void
testRegistrationRollback
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Name* name = Arcadia_Names_getOrCreateName
    (
      thread,
      u8"Arcadia.Tests.ObjectTypeTests.Rollback",
      sizeof(u8"Arcadia.Tests.ObjectTypeTests.Rollback") - 1
    );
  Arcadia_TypeDescriptorValue parent = _Arcadia_Object_getType(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_registerObjectType
      (
        thread, name, sizeof(Arcadia_Object), parent,
        sizeof(Arcadia_ObjectDispatch), &failingRegistrationOperations,
        &registrationDestruct
      );
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_OperationFailed, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  // A failed initializer must not publish the name or retain a dangling entry.
  Arcadia_TypeDescriptorValue type = Arcadia_registerObjectType
    (
      thread, name, sizeof(Arcadia_Object), parent,
      sizeof(Arcadia_ObjectDispatch), &workingRegistrationOperations,
      &registrationDestruct
    );
  Arcadia_Tests_assertTrue(thread, type == Arcadia_getTypeDescriptorByName(thread, name));
}

static Arcadia_SizeValue metadataPublicationAttempts = 0;

static void
publishMetadataAfterFailure
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++metadataPublicationAttempts;
  if (1 == metadataPublicationAttempts) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, NULL, 0);
}

static Arcadia_SizeValue metadataIncompleteAttempts = 0;
static Arcadia_BooleanValue* metadataIncompleteGuard = NULL;

static void
publishMetadataAfterIncomplete
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++metadataIncompleteAttempts;
  // Recursive resolution of the same identity must not invoke this callback
  // a second time while publication is already in progress.
  Arcadia_TypeDescriptor_ensureMembers
    (
      thread, owner, &publishMetadataAfterIncomplete, metadataIncompleteGuard
    );
  Arcadia_Tests_assertTrue
    (
      thread, *metadataIncompleteGuard == Arcadia_BooleanValue_True
    );
  if (1 == metadataIncompleteAttempts) {
    // Returning without publishing is an error, not a successful no-op.
    return;
  }
  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, NULL, 0);
}

typedef struct MetadataCycleObject {
  Arcadia_Object _parent;
  Arcadia_Object* other;
} MetadataCycleObject;

static Arcadia_SizeValue metadataPostPublicationAttempts = 0;

static void
publishMetadataThenFail
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++metadataPostPublicationAttempts;
  Arcadia_Name* fieldName = Arcadia_Names_getOrCreateName
    (
      thread, u8"other", sizeof(u8"other") - 1
    );
  Arcadia_Name* methodName = Arcadia_Names_getOrCreateName
    (
      thread, u8"acceptOther", sizeof(u8"acceptOther") - 1
    );
  Arcadia_FieldSpecification field = {
    .name = fieldName,
    .valueType = owner,
    .offset = offsetof(MetadataCycleObject, other),
    .storageSize = sizeof(Arcadia_Object*)
  };
  Arcadia_TypeDescriptorValue parameterTypes[] = { owner };
  Arcadia_MethodSpecification method = {
    .name = methodName,
    .returnType = owner,
    .numberOfParameters = 1,
    .parameterTypes = parameterTypes,
    .isVirtual = Arcadia_BooleanValue_False
  };
  Arcadia_TypeDescriptor_publishMembers(thread, owner, &field, 1, &method, 1);
  // Even complete collections remain inaccessible until the callback commits.
  Arcadia_Tests_assertTrue(thread, !Arcadia_TypeDescriptor_hasPublishedMembers(thread, owner));
  for (size_t i = 0; i < 4; ++i) {
    Arcadia_JumpTarget jumpTarget;
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      switch (i) {
        case 0: Arcadia_TypeDescriptor_getDeclaredField(thread, owner, fieldName); break;
        case 1: Arcadia_TypeDescriptor_getDeclaredMethod(thread, owner, methodName); break;
        case 2: Arcadia_TypeDescriptor_getField(thread, owner, fieldName); break;
        case 3: Arcadia_TypeDescriptor_getMethod(thread, owner, methodName); break;
      }
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
      Arcadia_Thread_jump(thread);
    } else {
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
      Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_NotInitialized, status);
    }
  }
  if (1 == metadataPostPublicationAttempts) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
}

static void
testMetadataFailureAndCycles
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_TypeDescriptorValue parent = _Arcadia_Object_getType(thread);
  Arcadia_Name* failureName = Arcadia_Names_getOrCreateName
    (
      thread, u8"Arcadia.Tests.MetadataFailure", sizeof(u8"Arcadia.Tests.MetadataFailure") - 1
    );
  Arcadia_TypeDescriptorValue failureType = Arcadia_registerObjectType
    (
      thread, failureName, sizeof(Arcadia_Object), parent,
      sizeof(Arcadia_ObjectDispatch), &workingRegistrationOperations,
      &registrationDestruct
    );
  Arcadia_BooleanValue publishing = Arcadia_BooleanValue_False;
  metadataPublicationAttempts = 0;
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_ensureMembers
      (
        thread, failureType, &publishMetadataAfterFailure, &publishing
      );
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_OperationFailed, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  Arcadia_Tests_assertTrue(thread, publishing == Arcadia_BooleanValue_False);
  Arcadia_Tests_assertTrue
    (
      thread, !Arcadia_TypeDescriptor_hasPublishedMembers(thread, failureType)
    );
  Arcadia_TypeDescriptor_ensureMembers
    (
      thread, failureType, &publishMetadataAfterFailure, &publishing
    );
  Arcadia_Tests_assertTrue(thread, metadataPublicationAttempts == 2);
  Arcadia_Tests_assertTrue
    (
      thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, failureType)
    );

  // A callback that returns without publishing must report NotInitialized,
  // clear the recursion guard, and allow a successful second attempt.
  Arcadia_Name* incompleteName = Arcadia_Names_getOrCreateName
    (
      thread,
      u8"Arcadia.Tests.MetadataIncomplete",
      sizeof(u8"Arcadia.Tests.MetadataIncomplete") - 1
    );
  Arcadia_TypeDescriptorValue incompleteType = Arcadia_registerObjectType
    (
      thread, incompleteName, sizeof(Arcadia_Object), parent,
      sizeof(Arcadia_ObjectDispatch), &workingRegistrationOperations,
      &registrationDestruct
    );
  metadataIncompleteAttempts = 0;
  publishing = Arcadia_BooleanValue_False;
  metadataIncompleteGuard = &publishing;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_ensureMembers
      (
        thread, incompleteType, &publishMetadataAfterIncomplete, &publishing
      );
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_NotInitialized, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  Arcadia_Tests_assertEqualSize(thread, 1, metadataIncompleteAttempts);
  Arcadia_Tests_assertTrue(thread, publishing == Arcadia_BooleanValue_False);
  Arcadia_Tests_assertTrue
    (
      thread, !Arcadia_TypeDescriptor_hasPublishedMembers(thread, incompleteType)
    );
  Arcadia_TypeDescriptor_ensureMembers
    (
      thread, incompleteType, &publishMetadataAfterIncomplete, &publishing
    );
  Arcadia_Tests_assertEqualSize(thread, 2, metadataIncompleteAttempts);
  Arcadia_Tests_assertTrue(thread, publishing == Arcadia_BooleanValue_False);
  Arcadia_Tests_assertTrue
    (
      thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, incompleteType)
    );
  metadataIncompleteGuard = NULL;

  // Failure after the publication store must also roll back both
  // collections. A second attempt must publish normally.
  Arcadia_Name* postPublicationName = Arcadia_Names_getOrCreateName
    (
      thread,
      u8"Arcadia.Tests.MetadataPostPublicationFailure",
      sizeof(u8"Arcadia.Tests.MetadataPostPublicationFailure") - 1
    );
  Arcadia_TypeDescriptorValue postPublicationType = Arcadia_registerObjectType
    (
      thread, postPublicationName, sizeof(MetadataCycleObject), parent,
      sizeof(Arcadia_ObjectDispatch), &workingRegistrationOperations,
      &registrationDestruct
    );
  metadataPostPublicationAttempts = 0;
  publishing = Arcadia_BooleanValue_False;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_ensureMembers
      (
        thread, postPublicationType, &publishMetadataThenFail, &publishing
      );
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_OperationFailed, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  Arcadia_Tests_assertTrue(thread, publishing == Arcadia_BooleanValue_False);
  Arcadia_Tests_assertTrue
    (
      thread, !Arcadia_TypeDescriptor_hasPublishedMembers(thread, postPublicationType)
    );
  Arcadia_TypeDescriptor_ensureMembers
    (
      thread, postPublicationType, &publishMetadataThenFail, &publishing
    );
  Arcadia_Tests_assertEqualSize(thread, 2, metadataPostPublicationAttempts);
  Arcadia_Tests_assertTrue
    (
      thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, postPublicationType)
    );
  Arcadia_Name* retainedFieldName = Arcadia_Names_getOrCreateName
    (
      thread, u8"other", sizeof(u8"other") - 1
    );
  Arcadia_Name* retainedMethodName = Arcadia_Names_getOrCreateName
    (
      thread, u8"acceptOther", sizeof(u8"acceptOther") - 1
    );
  Arcadia_FieldDescriptor const* retainedField = Arcadia_TypeDescriptor_getDeclaredField
    (
      thread, postPublicationType, retainedFieldName
    );
  Arcadia_MethodDescriptor const* retainedMethod = Arcadia_TypeDescriptor_getDeclaredMethod
    (
      thread, postPublicationType, retainedMethodName
    );
  Arcadia_Tests_assertTrue(thread, retainedField != NULL && retainedMethod != NULL);
  Arcadia_Tests_assertTrue
    (
      thread, Arcadia_FieldDescriptor_getValueType(retainedField) == postPublicationType
    );
  Arcadia_Tests_assertEqualSize
    (
      thread, offsetof(MetadataCycleObject, other), Arcadia_FieldDescriptor_getOffset(retainedField)
    );
  Arcadia_Tests_assertEqualSize
    (
      thread, sizeof(Arcadia_Object*), Arcadia_FieldDescriptor_getStorageSize(retainedField)
    );
  Arcadia_Tests_assertTrue
    (
      thread, Arcadia_MethodDescriptor_getReturnType(retainedMethod) == postPublicationType
    );
  Arcadia_Tests_assertEqualSize
    (
      thread, 1, Arcadia_MethodDescriptor_getNumberOfParameters(retainedMethod)
    );
  Arcadia_Tests_assertTrue
    (
      thread, Arcadia_MethodDescriptor_getParameterType(retainedMethod, 0) == postPublicationType
    );
  // A subsequent ensure must preserve the stable published descriptor identity.
  Arcadia_TypeDescriptor_ensureMembers
    (
      thread, postPublicationType, &publishMetadataThenFail, &publishing
    );
  Arcadia_Tests_assertEqualSize(thread, 2, metadataPostPublicationAttempts);
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_getDeclaredField(thread, postPublicationType, retainedFieldName) == retainedField
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_getDeclaredMethod(thread, postPublicationType, retainedMethodName) == retainedMethod
    );

  // Identity registration precedes both publications, so the metadata
  // references form a cycle without recursive registration.
  Arcadia_Name* firstName = Arcadia_Names_getOrCreateName
    (
      thread, u8"Arcadia.Tests.MetadataCycleA", sizeof(u8"Arcadia.Tests.MetadataCycleA") - 1
    );
  Arcadia_Name* secondName = Arcadia_Names_getOrCreateName
    (
      thread, u8"Arcadia.Tests.MetadataCycleB", sizeof(u8"Arcadia.Tests.MetadataCycleB") - 1
    );
  Arcadia_TypeDescriptorValue first = Arcadia_registerObjectType
    (
      thread, firstName, sizeof(MetadataCycleObject), parent,
      sizeof(Arcadia_ObjectDispatch), &workingRegistrationOperations,
      &registrationDestruct
    );
  Arcadia_TypeDescriptorValue second = Arcadia_registerObjectType
    (
      thread, secondName, sizeof(MetadataCycleObject), parent,
      sizeof(Arcadia_ObjectDispatch), &workingRegistrationOperations,
      &registrationDestruct
    );
  Arcadia_Name* member = Arcadia_Names_getOrCreateName
    (
      thread, u8"other", sizeof(u8"other") - 1
    );
  Arcadia_FieldSpecification firstField = {
    .name = member,
    .valueType = second,
    .offset = offsetof(MetadataCycleObject, other),
    .storageSize = sizeof(Arcadia_Object*)
  };
  Arcadia_FieldSpecification secondField = firstField;
  secondField.valueType = first;
  Arcadia_TypeDescriptor_publishMembers(thread, first, &firstField, 1, NULL, 0);
  Arcadia_TypeDescriptor_publishMembers(thread, second, &secondField, 1, NULL, 0);
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_FieldDescriptor_getValueType
        (
          Arcadia_TypeDescriptor_getDeclaredField(thread, first, member)
        ) == second
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_FieldDescriptor_getValueType
        (
          Arcadia_TypeDescriptor_getDeclaredField(thread, second, member)
        ) == first
    );
}

static int
runMetadataFailureAndCycles
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMetadataFailureAndCycles)
    ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testDescriptorMetadata
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_TypeDescriptorValue valueType = _Arcadia_SizeValue_getType(thread);
  Arcadia_TypeDescriptorValue owner = _Arcadia_MyObjectA_getType(thread);
  Arcadia_TypeDescriptorValue derived = _Arcadia_MyObjectB_getType(thread);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isAssignableFrom(thread, owner, derived));
  Arcadia_Tests_assertTrue(thread, !Arcadia_TypeDescriptor_isAssignableFrom(thread, derived, owner));
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isAssignableFrom(thread, valueType, valueType));
  Arcadia_Tests_assertTrue(thread, !Arcadia_TypeDescriptor_isAssignableFrom(thread, valueType, _Arcadia_Natural64Value_getType(thread)));
  Arcadia_Value scalar = Arcadia_Value_makeSizeValue(7);
  Arcadia_Value absent = Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isAssignableTo(thread, &scalar, valueType));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Value_isAssignableTo(thread, &scalar, owner));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isAssignableTo(thread, &absent, owner));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Value_isAssignableTo(thread, &absent, valueType));
  Arcadia_TypeDescriptorValue anyType = _Arcadia_Value_getType(thread);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isAssignableFrom(thread, anyType, valueType));
  Arcadia_Tests_assertTrue(thread, !Arcadia_TypeDescriptor_isAssignableFrom(thread, valueType, anyType));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isAssignableTo(thread, &scalar, anyType));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isAssignableTo(thread, &absent, anyType));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getTypeDescriptor(thread, &scalar) == valueType);
  Arcadia_Name* fieldName = Arcadia_Names_getOrCreateName
    (
      thread, u8"member", sizeof(u8"member") - 1
    );
  Arcadia_Name* methodName = Arcadia_Names_getOrCreateName
    (
      thread, u8"measure", sizeof(u8"measure") - 1
    );
  Arcadia_FieldSpecification fields[] = {
    {
      .name = fieldName,
      .valueType = valueType,
      .offset = offsetof(Arcadia_MyObjectA, member),
      .storageSize = sizeof(Arcadia_SizeValue)
    },
    {
      .name = fieldName,
      .valueType = valueType,
      .offset = offsetof(Arcadia_MyObjectA, member),
      .storageSize = sizeof(Arcadia_SizeValue)
    }
  };
  Arcadia_TypeDescriptorValue parameters[] = { valueType };
  Arcadia_Name* referenceName = Arcadia_Names_getOrCreateName
    (
      thread, u8"reference", sizeof(u8"reference") - 1
    );
  Arcadia_FieldSpecification referenceSpecification = {
    .name = referenceName,
    .valueType = derived,
    .offset = offsetof(Arcadia_MyObjectA, reference),
    .storageSize = sizeof(Arcadia_Object*)
  };
  Arcadia_MethodSpecification methods[] = {
    { .name = methodName, .returnType = valueType, .numberOfParameters = 1, .parameterTypes = parameters }
  };

  // A failed publication must not consume the one permitted publication.
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 2, methods, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  // Reject invalid byte spans before publication, including overflowing sizes.
  Arcadia_FieldSpecification malformed = fields[0];
  for (size_t i = 0; i < 4; ++i) {
    malformed = fields[0];
    switch (i) {
      case 0: {
        malformed.storageSize = 0;
      } break;
      case 1: {
        malformed.storageSize = sizeof(Arcadia_MyObjectA);
      } break;
      case 2: {
        malformed.offset = sizeof(Arcadia_MyObjectA);
      } break;
      case 3: {
        malformed.storageSize = (size_t)-1;
      } break;
    }
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      Arcadia_TypeDescriptor_publishMembers(thread, owner, &malformed, 1, methods, 1);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
      Arcadia_Thread_jump(thread);
    } else {
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    }
  }

  // Publish scalar and object-reference descriptors as one immutable collection.
  Arcadia_Name* readOnlyName = Arcadia_Names_getOrCreateName(thread, u8"readOnlyMember", sizeof(u8"readOnlyMember") - 1);
  Arcadia_FieldSpecification readOnlySpecification = fields[0];
  readOnlySpecification.name = readOnlyName;
  readOnlySpecification.isReadOnly = Arcadia_BooleanValue_True;
  Arcadia_FieldSpecification publishedFields[] = { fields[0], referenceSpecification, readOnlySpecification };
  Arcadia_TypeDescriptor_publishMembers(thread, owner, publishedFields, 3, methods, 1);
  Arcadia_TypeDescriptor_publishMembers(thread, derived, NULL, 0, NULL, 0);

  Arcadia_FieldDescriptor const* field = Arcadia_TypeDescriptor_getDeclaredField(thread, owner, fieldName);
  Arcadia_MethodDescriptor const* method = Arcadia_TypeDescriptor_getDeclaredMethod(thread, owner, methodName);
  Arcadia_Tests_assertTrue(thread, field != NULL && method != NULL);

  // Distinct tagged values preserve the native, type-owned descriptor identity.
  Arcadia_Value fieldValue = Arcadia_Value_makeFieldDescriptorValue(field);
  Arcadia_Value methodValue = Arcadia_Value_makeMethodDescriptorValue(method);
  Arcadia_Value fieldCopy = Arcadia_Value_makeFieldDescriptorValue(field);
  Arcadia_Value methodCopy = Arcadia_Value_makeMethodDescriptorValue(method);
  Arcadia_Value typeValue = Arcadia_Value_makeTypeDescriptorValue(owner);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isAssignableTo(thread, &fieldValue, _Arcadia_Descriptor_getType(thread)));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isAssignableTo(thread, &methodValue, _Arcadia_Descriptor_getType(thread)));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Value_isAssignableTo(thread, &fieldValue, owner));

  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isFieldDescriptorValue(&fieldValue));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isMethodDescriptorValue(&methodValue));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getFieldDescriptorValue(&fieldValue) == field);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getMethodDescriptorValue(&methodValue) == method);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &fieldValue, &fieldCopy));
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isEqualTo(thread, &methodValue, &methodCopy));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Value_isEqualTo(thread, &fieldValue, &methodValue));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Value_isEqualTo(thread, &typeValue, &fieldValue));

  Arcadia_Tests_assertEqualSize
    (
      thread,
      Arcadia_Value_getHash(thread, &fieldValue),
      Arcadia_Value_getHash(thread, &fieldCopy)
    );
  Arcadia_Tests_assertEqualSize
    (
      thread,
      Arcadia_Value_getHash(thread, &methodValue),
      Arcadia_Value_getHash(thread, &methodCopy)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Value_getTypeDescriptor(thread, &fieldValue) == _Arcadia_FieldDescriptor_getType(thread)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Value_getTypeDescriptor(thread, &methodValue) == _Arcadia_MethodDescriptor_getType(thread)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Value_isInstanceOf(thread, &fieldValue, _Arcadia_Descriptor_getType(thread))
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Value_isInstanceOf(thread, &methodValue, _Arcadia_Descriptor_getType(thread))
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Value_isInstanceOf(thread, &typeValue, _Arcadia_Descriptor_getType(thread))
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      !Arcadia_Value_isInstanceOf(thread, &fieldValue, _Arcadia_MethodDescriptor_getType(thread))
    );
  Arcadia_Value_visit(thread, &fieldValue);
  Arcadia_Value_visit(thread, &methodValue);
  Arcadia_TypeDescriptorValue descriptorType = _Arcadia_Descriptor_getType(thread);
  Arcadia_TypeDescriptorValue typeDescriptorType = _Arcadia_TypeDescriptor_getType(thread);
  Arcadia_TypeDescriptorValue fieldDescriptorType = _Arcadia_FieldDescriptor_getType(thread);
  Arcadia_TypeDescriptorValue methodDescriptorType = _Arcadia_MethodDescriptor_getType(thread);

  // Descriptor inheritance is independent of ordinary object inheritance.
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_isDescendantType(thread, typeDescriptorType, descriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_isDescendantType(thread, fieldDescriptorType, descriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_isDescendantType(thread, methodDescriptorType, descriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_isDescendantType(thread, descriptorType, descriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      !Arcadia_TypeDescriptor_isDescendantType(thread, descriptorType, fieldDescriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      !Arcadia_TypeDescriptor_isDescendantType(thread, fieldDescriptorType, methodDescriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      !Arcadia_TypeDescriptor_isDescendantType(thread, methodDescriptorType, typeDescriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_isDescendantType(thread, derived, owner)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      !Arcadia_TypeDescriptor_isDescendantType(thread, owner, descriptorType)
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      !Arcadia_TypeDescriptor_isDescendantType(thread, fieldDescriptorType, owner)
    );

  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Descriptor_getKind(thread, (Arcadia_Descriptor const*)owner) == Arcadia_DescriptorKind_Type
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Descriptor_getKind(thread, (Arcadia_Descriptor const*)field) == Arcadia_DescriptorKind_Field
    );
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_Descriptor_getKind(thread, (Arcadia_Descriptor const*)method) == Arcadia_DescriptorKind_Method
    );
  Arcadia_Tests_assertTrue(thread, Arcadia_FieldDescriptor_getDeclaringType(field) == owner);
  Arcadia_Tests_assertTrue(thread, Arcadia_FieldDescriptor_getValueType(field) == valueType);
  Arcadia_Tests_assertTrue(thread, Arcadia_FieldDescriptor_getName(field) == fieldName);
  Arcadia_Tests_assertEqualSize
    (
      thread,
      offsetof(Arcadia_MyObjectA, member),
      Arcadia_FieldDescriptor_getOffset(field)
    );
  Arcadia_Tests_assertEqualSize
    (
      thread,
      sizeof(Arcadia_SizeValue),
      Arcadia_FieldDescriptor_getStorageSize(field)
    );
  // Reflective writes use the same C slot as direct native field access.
  Arcadia_MyObjectA* instance = Arcadia_MyObjectA_create(thread);
  Arcadia_Object_lock(thread, (Arcadia_Object*)instance);
  Arcadia_FieldDescriptor_setSizeValue(thread, field, (Arcadia_Object*)instance, 17);
  Arcadia_Tests_assertEqualSize(thread, 17, instance->member);
  instance->member = 29;
  Arcadia_Tests_assertEqualSize
    (
      thread,
      29,
      Arcadia_FieldDescriptor_getSizeValue(thread, field, (Arcadia_Object*)instance)
    );
  Arcadia_Object_unlock(thread, (Arcadia_Object*)instance);
  // An inherited field is addressed using its declaring type's offset.
  Arcadia_MyObjectB* subtypeInstance = Arcadia_MyObjectB_create(thread);
  Arcadia_Object_lock(thread, (Arcadia_Object*)subtypeInstance);
  Arcadia_FieldDescriptor_setSizeValue(thread, field, (Arcadia_Object*)subtypeInstance, 47);
  Arcadia_Tests_assertEqualSize(thread, 47, ((Arcadia_MyObjectA*)subtypeInstance)->member);
  Arcadia_Tests_assertEqualSize
    (
      thread,
      47,
      Arcadia_FieldDescriptor_getSizeValue(thread, field, (Arcadia_Object*)subtypeInstance)
    );
  Arcadia_FieldDescriptor_setValue(thread, field, (Arcadia_Object*)subtypeInstance, Arcadia_Value_makeSizeValue(51));
  Arcadia_Value boxedField = Arcadia_FieldDescriptor_getValue(thread, field, (Arcadia_Object*)subtypeInstance);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isSizeValue(&boxedField));
  Arcadia_Tests_assertEqualSize(thread, 51, Arcadia_Value_getSizeValue(&boxedField));
  Arcadia_FieldDescriptor const* readOnlyField = Arcadia_TypeDescriptor_getField(thread, derived, readOnlyName);
  Arcadia_Tests_assertTrue(thread, readOnlyField != NULL);
  Arcadia_Value readOnlyValue = Arcadia_FieldDescriptor_getValue(thread, readOnlyField, (Arcadia_Object*)subtypeInstance);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isSizeValue(&readOnlyValue) && Arcadia_Value_getSizeValue(&readOnlyValue) == 51);
  Arcadia_SizeValue stackDepth = Arcadia_ValueStack_getSize(thread);
  for (size_t i = 0; i < 3; ++i) {
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      switch (i) {
        case 0:
          Arcadia_FieldDescriptor_setValue(thread, field, (Arcadia_Object*)subtypeInstance, Arcadia_Value_makeBooleanValue(false));
          break;
        case 1:
          Arcadia_FieldDescriptor_setValue(thread, readOnlyField, (Arcadia_Object*)subtypeInstance, Arcadia_Value_makeSizeValue(99));
          break;
        case 2:
          Arcadia_FieldDescriptor_setSizeValue(thread, readOnlyField, (Arcadia_Object*)subtypeInstance, 99);
          break;
      }
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
      Arcadia_Thread_jump(thread);
    } else {
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertEqualStatus(thread, i == 0 ? Arcadia_Status_ArgumentTypeInvalid : Arcadia_Status_ArgumentValueInvalid, status);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
      Arcadia_Tests_assertEqualSize(thread, stackDepth, Arcadia_ValueStack_getSize(thread));
      Arcadia_Tests_assertEqualSize(thread, 51, ((Arcadia_MyObjectA*)subtypeInstance)->member);
    }
  }
  Arcadia_Object_unlock(thread, (Arcadia_Object*)subtypeInstance);

  Arcadia_FieldDescriptor const* referenceField =
    Arcadia_TypeDescriptor_getDeclaredField(thread, owner, referenceName);
  Arcadia_Tests_assertTrue(thread, referenceField != NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_FieldDescriptor_getValueType(referenceField) == derived);
  Arcadia_Tests_assertEqualSize
    (
      thread, sizeof(Arcadia_Object*), Arcadia_FieldDescriptor_getStorageSize(referenceField)
    );

  // Keep both the container and target rooted throughout these assertions.
  Arcadia_Object_lock(thread, (Arcadia_Object*)instance);
  Arcadia_Object_lock(thread, (Arcadia_Object*)subtypeInstance);
  Arcadia_FieldDescriptor_setObjectReferenceValue
    (
      thread, referenceField, (Arcadia_Object*)instance, (Arcadia_Object*)subtypeInstance
    );
  Arcadia_Tests_assertTrue(thread, instance->reference == (Arcadia_Object*)subtypeInstance);
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_FieldDescriptor_getObjectReferenceValue(thread, referenceField, (Arcadia_Object*)instance)
      == (Arcadia_Object*)subtypeInstance
    );

  // A target of the wrong runtime type must leave the old pointer unchanged.
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FieldDescriptor_setObjectReferenceValue
      (
        thread, referenceField, (Arcadia_Object*)instance, (Arcadia_Object*)instance
      );
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentTypeInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  Arcadia_Tests_assertTrue(thread, instance->reference == (Arcadia_Object*)subtypeInstance);

  // Scalar fields must not be reinterpreted as reference storage.
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FieldDescriptor_getObjectReferenceValue(thread, field, (Arcadia_Object*)instance);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentTypeInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  Arcadia_FieldDescriptor_setObjectReferenceValue
    (
      thread, referenceField, (Arcadia_Object*)instance, NULL
    );
  Arcadia_Tests_assertTrue(thread, instance->reference == NULL);
  Arcadia_Object_unlock(thread, (Arcadia_Object*)subtypeInstance);
  Arcadia_Object_unlock(thread, (Arcadia_Object*)instance);

  // Reject invalid receivers instead of producing a raw C pointer.
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_FieldDescriptor_getSizeValue(thread, field, NULL);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getDeclaringType(method) == owner);
  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getName(method) == methodName);
  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getReturnType(method) == valueType);
  Arcadia_Tests_assertEqualSize(thread, 1, Arcadia_MethodDescriptor_getNumberOfParameters(method));
  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getParameterType(method, 0) == valueType);

  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getDeclaredField(thread, derived, fieldName) == NULL);
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_getDeclaredMethod(thread, derived, methodName) == NULL
    );
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getField(thread, derived, fieldName) == field);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getMethod(thread, derived, methodName) == method);

  // Published member addresses must remain unchanged when republishing is rejected.
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 1, methods, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_Exists, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getDeclaredField(thread, owner, fieldName) == field);
  Arcadia_Tests_assertTrue
    (
      thread,
      Arcadia_TypeDescriptor_getDeclaredMethod(thread, owner, methodName) == method
    );
}

static void
testLateParentShadowing
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_TypeDescriptorValue valueType = _Arcadia_SizeValue_getType(thread);
  Arcadia_TypeDescriptorValue parent = _Arcadia_MyObjectA_getType(thread);
  Arcadia_TypeDescriptorValue child = _Arcadia_MyObjectB_getType(thread);
  Arcadia_Name* name = Arcadia_Names_getOrCreateName
    (
      thread, u8"conflictingField", sizeof(u8"conflictingField") - 1
    );
  Arcadia_FieldSpecification spec = {
    .name = name,
    .valueType = valueType,
    .offset = offsetof(Arcadia_MyObjectA, member),
    .storageSize = sizeof(Arcadia_SizeValue)
  };

  Arcadia_TypeDescriptor_publishMembers(thread, child, &spec, 1, NULL, 0);
  Arcadia_FieldDescriptor const* childField = Arcadia_TypeDescriptor_getDeclaredField(thread, child, name);

  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, parent, &spec, 1, NULL, 0);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  Arcadia_TypeDescriptor_publishMembers(thread, parent, NULL, 0, NULL, 0);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getDeclaredField(thread, parent, name) == NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getField(thread, child, name) == childField);
}

static int
runLateParentShadowing
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testLateParentShadowing) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static void
testMethodPublicationOrder
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_TypeDescriptorValue parent = _Arcadia_MyObjectA_getType(thread);
  Arcadia_TypeDescriptorValue child = _Arcadia_MyObjectB_getType(thread);
  Arcadia_TypeDescriptorValue valueType = _Arcadia_SizeValue_getType(thread);
  Arcadia_Name* name = Arcadia_Names_getOrCreateName
    (
      thread, u8"overrideMethod", sizeof(u8"overrideMethod") - 1
    );
  Arcadia_TypeDescriptorValue parameterTypes[] = { valueType };
  Arcadia_MethodSpecification specification = {
    .name = name,
    .returnType = valueType,
    .numberOfParameters = 1,
    .parameterTypes = parameterTypes,
    .isVirtual = Arcadia_BooleanValue_True
  };

  Arcadia_Natural8Value qualifiers[] = { Arcadia_ParameterQualifier_Reference | Arcadia_ParameterQualifier_Output };
  specification.parameterQualifiers = qualifiers;

  // Publishing a child does not require retrofitting every legacy ancestor.
  Arcadia_TypeDescriptor_publishMembers(thread, child, NULL, 0, &specification, 1);
  Arcadia_MethodDescriptor const* childMethod = Arcadia_TypeDescriptor_getDeclaredMethod(thread, child, name);
  Arcadia_Tests_assertTrue(thread, childMethod != NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getParameterQualifiers(thread, childMethod, 0) == qualifiers[0]);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getMethod(thread, child, name) == childMethod);

  Arcadia_JumpTarget jumpTarget;
  // A late parent with a different signature must be rejected.
  Arcadia_MethodSpecification incompatible = {
    .name = name,
    .returnType = valueType,
    .numberOfParameters = 0,
    .parameterTypes = NULL
  };
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, parent, NULL, 0, &incompatible, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  // A qualifier-only mismatch is an incompatible override, even with identical types.
  Arcadia_MethodSpecification unqualified = specification;
  unqualified.parameterQualifiers = NULL;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, parent, NULL, 0, &unqualified, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }
  Arcadia_TypeDescriptor_publishMembers(thread, parent, NULL, 0, &specification, 1);
  Arcadia_MethodDescriptor const* parentMethod = Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, name);
  Arcadia_Tests_assertTrue(thread, parentMethod != NULL && childMethod != NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getMethod(thread, child, name) == childMethod);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getMethod(thread, parent, name) == parentMethod);

  // The signature remains inspectable, but external writable locations are
  // intentionally not part of boxed reflection.
  Arcadia_MyObjectB* instance = Arcadia_MyObjectB_create(thread);
  Arcadia_Object_lock(thread, (Arcadia_Object*)instance);
  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  Arcadia_Value argument = Arcadia_Value_makeSizeValue(7);
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_MethodDescriptor_invoke(thread, parentMethod, (Arcadia_Object*)instance, 1, &argument);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_NotImplemented, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualSize(thread, depth, Arcadia_ValueStack_getSize(thread));
  }
  Arcadia_Object_unlock(thread, (Arcadia_Object*)instance);
}

static Arcadia_SizeValue
invokeBaseMeasurement
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  return 11;
}

static Arcadia_SizeValue
invokeDerivedMeasurement
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  return 37;
}

static Arcadia_SizeValue
invokeOneSizeValue
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_SizeValue argument
  )
{
  return argument + 11;
}

static Arcadia_Value
invokeBadResult
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* arguments
  )
{
  (void)thread;
  (void)object;
  (void)arguments;
  return Arcadia_Value_makeBooleanValue(false);
}

static Arcadia_Value
invokeJumpingAdapter
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* arguments
  )
{
  (void)arguments;
  Arcadia_ValueStack_pushObjectReferenceValue(thread, object);
  Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
  Arcadia_Thread_jump(thread);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static void
testMethodParentFirst
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_TypeDescriptorValue parent = _Arcadia_MyObjectA_getType(thread);
  Arcadia_TypeDescriptorValue child = _Arcadia_MyObjectB_getType(thread);
  Arcadia_TypeDescriptorValue valueType = _Arcadia_SizeValue_getType(thread);
  Arcadia_Name* name = Arcadia_Names_getOrCreateName
    (
      thread, u8"parentFirstMethod", sizeof(u8"parentFirstMethod") - 1
    );
  Arcadia_TypeDescriptorValue parameters[] = { valueType };
  Arcadia_MethodSpecification method = {
    .name = name,
    .returnType = valueType,
    .numberOfParameters = 1,
    .parameterTypes = parameters,
    .isVirtual = Arcadia_BooleanValue_True
  };
  Arcadia_Name* invocationName = Arcadia_Names_getOrCreateName
    (
      thread,
      u8"measureWithoutArguments",
      sizeof(u8"measureWithoutArguments") - 1
    );
  Arcadia_MethodSpecification baseInvocation = {
    .name = invocationName,
    .returnType = valueType,
    .numberOfParameters = 0,
    .parameterTypes = NULL,
    .invokeSizeValue0 = &invokeBaseMeasurement,
    .isVirtual = Arcadia_BooleanValue_True
  };
  // A callable adapter is valid only for an exact zero-argument SizeValue signature.
  Arcadia_MethodSpecification invalidAdapter = method;
  invalidAdapter.invokeSizeValue0 = &invokeBaseMeasurement;
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, parent, NULL, 0, &invalidAdapter, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  Arcadia_Name* nonvirtualName = Arcadia_Names_getOrCreateName
    (
      thread, u8"measureNonvirtual", sizeof(u8"measureNonvirtual") - 1
    );
  Arcadia_MethodSpecification nonvirtualInvocation = baseInvocation;
  nonvirtualInvocation.name = nonvirtualName;
  nonvirtualInvocation.isVirtual = Arcadia_BooleanValue_False;
  Arcadia_Name* oneArgumentName = Arcadia_Names_getOrCreateName
    (
      thread, u8"measureWithArgument", sizeof(u8"measureWithArgument") - 1
    );
  Arcadia_MethodSpecification oneArgumentInvocation = {
    .name = oneArgumentName,
    .returnType = valueType,
    .numberOfParameters = 1,
    .parameterTypes = parameters,
    .invokeSizeValue1 = &invokeOneSizeValue,
    .isVirtual = Arcadia_BooleanValue_False
  };
  Arcadia_Name* badResultName = Arcadia_Names_getOrCreateName(thread, u8"badResult", sizeof(u8"badResult") - 1);
  Arcadia_Name* jumpingName = Arcadia_Names_getOrCreateName(thread, u8"jumpingAdapter", sizeof(u8"jumpingAdapter") - 1);
  Arcadia_MethodSpecification badResult = {
    .name = badResultName, .returnType = valueType, .invoke = &invokeBadResult
  };
  Arcadia_MethodSpecification jumping = {
    .name = jumpingName, .returnType = valueType, .invoke = &invokeJumpingAdapter
  };
  Arcadia_MethodSpecification parentMethods[] = {
    method, baseInvocation, nonvirtualInvocation, oneArgumentInvocation, badResult, jumping
  };
  Arcadia_TypeDescriptor_publishMembers(thread, parent, NULL, 0, parentMethods, 6);
  Arcadia_MethodDescriptor const* inherited = Arcadia_TypeDescriptor_getMethod(thread, parent, name);
  Arcadia_Tests_assertTrue(thread, inherited != NULL);

  Arcadia_MethodSpecification incompatible = {
    .name = name,
    .returnType = valueType,
    .numberOfParameters = 0,
    .parameterTypes = NULL
  };
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, child, NULL, 0, &incompatible, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  // A nonvirtual member cannot be overridden by publishing the same name.
  Arcadia_MethodSpecification forbiddenOverride = nonvirtualInvocation;
  forbiddenOverride.isVirtual = Arcadia_BooleanValue_True;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_publishMembers(thread, child, NULL, 0, &forbiddenOverride, 1);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentValueInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  // A failed override must not consume the child's publication opportunity.
  Arcadia_MethodSpecification childInvocation = baseInvocation;
  childInvocation.invokeSizeValue0 = &invokeDerivedMeasurement;
  Arcadia_MethodSpecification childMethods[] = { method, childInvocation };
  Arcadia_TypeDescriptor_publishMembers(thread, child, NULL, 0, childMethods, 2);
  Arcadia_MethodDescriptor const* overridden = Arcadia_TypeDescriptor_getMethod(thread, child, name);
  Arcadia_Tests_assertTrue(thread, overridden != NULL && overridden != inherited);
  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getDeclaringType(overridden) == child);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, name) == inherited);
  Arcadia_MethodDescriptor const* baseMethod =
    Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, invocationName);
  Arcadia_MethodDescriptor const* childMethod =
    Arcadia_TypeDescriptor_getDeclaredMethod(thread, child, invocationName);
  Arcadia_Tests_assertTrue(thread, baseMethod != NULL && childMethod != NULL);
  Arcadia_MethodDescriptor const* nonvirtualMethod =
    Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, nonvirtualName);
  Arcadia_Tests_assertTrue(thread, nonvirtualMethod != NULL);

  Arcadia_MyObjectA* baseObject = Arcadia_MyObjectA_create(thread);
  Arcadia_Object_lock(thread, (Arcadia_Object*)baseObject);
  Arcadia_MyObjectB* derivedObject = Arcadia_MyObjectB_create(thread);
  Arcadia_Object_lock(thread, (Arcadia_Object*)derivedObject);

  Arcadia_Tests_assertEqualSize
    (
      thread,
      11,
      Arcadia_MethodDescriptor_invokeSizeValue0(thread, baseMethod, (Arcadia_Object*)baseObject)
    );
  // A nonvirtual member binds to its declaring implementation even when
  // the receiver's runtime type is derived.
  Arcadia_Tests_assertEqualSize
    (
      thread,
      11,
      Arcadia_MethodDescriptor_invokeSizeValue0
        (
          thread, nonvirtualMethod, (Arcadia_Object*)derivedObject
        )
    );
  Arcadia_MethodDescriptor const* oneArgumentMethod =
    Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, oneArgumentName);
  Arcadia_Tests_assertTrue(thread, oneArgumentMethod != NULL);
  Arcadia_Tests_assertEqualSize
    (
      thread, 16,
      Arcadia_MethodDescriptor_invokeSizeValue1
        (
          thread, oneArgumentMethod, (Arcadia_Object*)derivedObject, 5
        )
    );
  Arcadia_Value boxedInvocation = Arcadia_MethodDescriptor_invoke(thread, baseMethod, (Arcadia_Object*)derivedObject, 0, NULL);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isSizeValue(&boxedInvocation));
  Arcadia_Tests_assertEqualSize(thread, 37, Arcadia_Value_getSizeValue(&boxedInvocation));
  Arcadia_MethodDescriptor const* failureMethods[] = {
    Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, badResultName),
    Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, jumpingName)
  };
  Arcadia_SizeValue invocationDepth = Arcadia_ValueStack_getSize(thread);
  for (size_t i = 0; i < 2; ++i) {
    Arcadia_Tests_assertTrue(thread, failureMethods[i] != NULL);
    Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
    if (Arcadia_JumpTarget_save(&jumpTarget)) {
      Arcadia_MethodDescriptor_invoke(thread, failureMethods[i], (Arcadia_Object*)derivedObject, 0, NULL);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
      Arcadia_Thread_jump(thread);
    } else {
      Arcadia_Status status = Arcadia_Thread_getStatus(thread);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertEqualStatus(thread, i == 0 ? Arcadia_Status_ArgumentTypeInvalid : Arcadia_Status_ArgumentValueInvalid, status);
      Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
      Arcadia_Tests_assertEqualSize(thread, invocationDepth, Arcadia_ValueStack_getSize(thread));
    }
  }
  // Calling through a base declaration must use the derived adapter.
  Arcadia_Tests_assertEqualSize
    (
      thread,
      37,
      Arcadia_MethodDescriptor_invokeSizeValue0(thread, baseMethod, (Arcadia_Object*)derivedObject)
    );
  Arcadia_Tests_assertEqualSize
    (
      thread,
      37,
      Arcadia_MethodDescriptor_invokeSizeValue0(thread, childMethod, (Arcadia_Object*)derivedObject)
    );

  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_MethodDescriptor_invokeSizeValue0
      (
        thread, childMethod, (Arcadia_Object*)baseObject
      );
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_TestFailed);
    Arcadia_Thread_jump(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_ArgumentTypeInvalid, status);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
  }

  Arcadia_Object_unlock(thread, (Arcadia_Object*)derivedObject);
  Arcadia_Object_unlock(thread, (Arcadia_Object*)baseObject);
}

Arcadia_declareObjectType(u8"Tests.LifecycleParent", LifecycleParent,
                          u8"Arcadia.Object");
Arcadia_declareObjectType(u8"Tests.LifecycleChild", LifecycleChild,
                          u8"Tests.LifecycleParent");

struct LifecycleParent { Arcadia_Object _parent; };
struct LifecycleParentDispatch { Arcadia_ObjectDispatch _parent; };
struct LifecycleChild { LifecycleParent _parent; };
struct LifecycleChildDispatch { LifecycleParentDispatch _parent; };

static Arcadia_SizeValue lifecycleParentPublications;
static Arcadia_SizeValue lifecycleChildPublications;
static Arcadia_BooleanValue lifecycleFailChild;

static void
publishLifecycleParent
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++lifecycleParentPublications;
  // A metadata reference needs the child's identity, not its metadata.
  Arcadia_TypeDescriptorValue child = _LifecycleChild_getRegisteredType(thread);
  Arcadia_MethodSpecification method = {
    .name = Arcadia_Names_getOrCreateName(thread, u8"derived", sizeof(u8"derived") - 1),
    .returnType = child,
    .isVirtual = Arcadia_BooleanValue_True
  };
  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, &method, 1);
}

static void
publishLifecycleChild
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++lifecycleChildPublications;
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, owner) == Arcadia_TypeState_Linking);
  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, NULL, 0);
  Arcadia_Tests_assertFalse(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, owner));

  // Identity access is permitted, but explicit recursive linking cannot
  // promise that the staged metadata is complete.
  Arcadia_Tests_assertTrue(thread, _LifecycleChild_getRegisteredType(thread) == owner);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    _LifecycleChild_getType(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_NotInitialized, status);
  }

  if (lifecycleFailChild) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
}

static const Arcadia_TypeDescriptor_Operations lifecycleParentOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &workingObjectOperations,
  .publishMembers = &publishLifecycleParent,
};

static const Arcadia_TypeDescriptor_Operations lifecycleChildOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &workingObjectOperations,
  .publishMembers = &publishLifecycleChild,
};

Arcadia_defineObjectType(u8"Tests.LifecycleParent", LifecycleParent,
                         u8"Arcadia.Object", Arcadia_Object,
                         &lifecycleParentOperations);
Arcadia_defineObjectType(u8"Tests.LifecycleChild", LifecycleChild,
                         u8"Tests.LifecycleParent", LifecycleParent,
                         &lifecycleChildOperations);

static void
resetLifecycleObjectFixture
  (
    void
  )
{
  lifecycleParentPublications = 0;
  lifecycleChildPublications = 0;
  lifecycleFailChild = Arcadia_BooleanValue_False;
}

static void
verifyLifecycleObjectIdentities
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue parent,
    Arcadia_TypeDescriptorValue child
  )
{
  Arcadia_Tests_assertTrue(thread, Arcadia_ObjectType_getParentObjectType(thread, child) == parent);
  Arcadia_Tests_assertTrue(thread, Arcadia_ObjectType_getDispatch(child)->type == child);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isDescendantType(thread, child, parent));
  Arcadia_Name* name = Arcadia_Names_getOrCreateName(thread, u8"derived", sizeof(u8"derived") - 1);
  Arcadia_MethodDescriptor const* method = Arcadia_TypeDescriptor_getDeclaredMethod(thread, parent, name);
  Arcadia_Tests_assertTrue(thread, method && Arcadia_MethodDescriptor_getReturnType(method) == child);
}

static void
testReentrantDerivedRegistration
  (
    Arcadia_Thread* thread
  )
{
  resetLifecycleObjectFixture();
  Arcadia_TypeDescriptorValue child = _LifecycleChild_getType(thread);
  Arcadia_TypeDescriptorValue parent = _LifecycleParent_getRegisteredType(thread);
  verifyLifecycleObjectIdentities(thread, parent, child);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, parent) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, child) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, child));
  Arcadia_Tests_assertTrue(thread, _LifecycleChild_getType(thread) == child);
  Arcadia_Tests_assertTrue(thread, _LifecycleParent_getType(thread) == parent);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleParentPublications);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleChildPublications);
}

static void
testReentrantParentRegistration
  (
    Arcadia_Thread* thread
  )
{
  resetLifecycleObjectFixture();
  Arcadia_TypeDescriptorValue parent = _LifecycleParent_getType(thread);
  Arcadia_TypeDescriptorValue child = _LifecycleChild_getRegisteredType(thread);
  verifyLifecycleObjectIdentities(thread, parent, child);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, child) == Arcadia_TypeState_Registered);
  Arcadia_Tests_assertFalse(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, child));
  Arcadia_Tests_assertEqualSize(thread, 0, lifecycleChildPublications);
  Arcadia_TypeDescriptor_ensureLinked(thread, child);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, child) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleParentPublications);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleChildPublications);
}

static void
testTypeLifecycleLinkRetry
  (
    Arcadia_Thread* thread
  )
{
  resetLifecycleObjectFixture();
  Arcadia_TypeDescriptorValue child = _LifecycleChild_getRegisteredType(thread);
  Arcadia_TypeDescriptorValue parent = _LifecycleParent_getRegisteredType(thread);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, parent) == Arcadia_TypeState_Registered);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, child) == Arcadia_TypeState_Registered);
  Arcadia_Tests_assertEqualSize(thread, 0, lifecycleParentPublications);
  Arcadia_Tests_assertEqualSize(thread, 0, lifecycleChildPublications);

  lifecycleFailChild = Arcadia_BooleanValue_True;
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_TypeDescriptor_ensureLinked(thread, child);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_OperationFailed, status);
  }
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, parent) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, child) == Arcadia_TypeState_Registered);
  Arcadia_Tests_assertFalse(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, child));
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleParentPublications);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleChildPublications);

  lifecycleFailChild = Arcadia_BooleanValue_False;
  // The ordinary getter must resume linking after a failed publication.
  Arcadia_Tests_assertTrue(thread, _LifecycleChild_getType(thread) == child);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, child) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, child));
  verifyLifecycleObjectIdentities(thread, parent, child);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleParentPublications);
  Arcadia_Tests_assertEqualSize(thread, 2, lifecycleChildPublications);
}

Arcadia_declareInterfaceType(u8"Tests.LifecycleInterface", LifecycleInterface);
Arcadia_declareInterfaceType(u8"Tests.LifecycleDerivedInterface", LifecycleDerivedInterface);
Arcadia_declareObjectType(u8"Tests.LifecycleImplementer", LifecycleImplementer,
                          u8"Arcadia.Object");

struct LifecycleInterfaceDispatch { Arcadia_InterfaceDispatch parent; };
struct LifecycleDerivedInterfaceDispatch { Arcadia_InterfaceDispatch parent; };
struct LifecycleImplementer { Arcadia_Object _parent; };
struct LifecycleImplementerDispatch { Arcadia_ObjectDispatch _parent; };

static Arcadia_SizeValue lifecycleInterfacePublications;
static Arcadia_SizeValue lifecycleDerivedInterfacePublications;

static void
publishLifecycleInterface
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++lifecycleInterfacePublications;
  Arcadia_TypeDescriptorValue derived = _LifecycleDerivedInterface_getRegisteredType(thread);
  Arcadia_TypeDescriptorValue implementer = _LifecycleImplementer_getRegisteredType(thread);
  Arcadia_MethodSpecification method = {
    .name = Arcadia_Names_getOrCreateName(thread, u8"convert", sizeof(u8"convert") - 1),
    .returnType = derived,
    .numberOfParameters = 1,
    .parameterTypes = &implementer,
    .isVirtual = Arcadia_BooleanValue_True
  };
  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, &method, 1);
}

static void
publishLifecycleDerivedInterface
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  ++lifecycleDerivedInterfacePublications;
  Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, NULL, 0);
}

Arcadia_defineInterfaceTypeWithMembers(u8"Tests.LifecycleInterface", LifecycleInterface,
                                       &publishLifecycleInterface, NULL)
Arcadia_defineInterfaceTypeWithMembers(u8"Tests.LifecycleDerivedInterface", LifecycleDerivedInterface,
                                       &publishLifecycleDerivedInterface,
                                       _LifecycleInterface_getRegisteredType(thread), NULL)
Arcadia_defineObjectTypeWithInterfaces(u8"Tests.LifecycleImplementer", LifecycleImplementer,
                                       u8"Arcadia.Object", Arcadia_Object,
                                       &workingRegistrationOperations,
  { .interfaceType = _LifecycleInterface_getRegisteredType(thread),
    .dispatchSize = sizeof(LifecycleInterfaceDispatch),
    .initializeDispatch = NULL })

static void
verifyLifecycleInterfaceIdentities
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue base,
    Arcadia_TypeDescriptorValue derived,
    Arcadia_TypeDescriptorValue implementer
  )
{
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isDescendantType(thread, derived, base));
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isDescendantType(thread, implementer, base));
  Arcadia_InterfaceDispatch* dispatch = Arcadia_ObjectType_getInterfaceDispatch(thread, implementer, base);
  Arcadia_Tests_assertTrue(thread, dispatch && dispatch->objectType == implementer && dispatch->interfaceType == base);
  Arcadia_Name* name = Arcadia_Names_getOrCreateName(thread, u8"convert", sizeof(u8"convert") - 1);
  Arcadia_MethodDescriptor const* method = Arcadia_TypeDescriptor_getDeclaredMethod(thread, base, name);
  Arcadia_Tests_assertTrue(thread, method && Arcadia_MethodDescriptor_getReturnType(method) == derived);
  Arcadia_Tests_assertTrue(thread, Arcadia_MethodDescriptor_getParameterType(method, 0) == implementer);
}

static void
testReentrantImplementerRegistration
  (
    Arcadia_Thread* thread
  )
{
  lifecycleInterfacePublications = lifecycleDerivedInterfacePublications = 0;
  Arcadia_TypeDescriptorValue implementer = _LifecycleImplementer_getType(thread);
  Arcadia_TypeDescriptorValue base = _LifecycleInterface_getRegisteredType(thread);
  Arcadia_TypeDescriptorValue derived = _LifecycleDerivedInterface_getRegisteredType(thread);
  verifyLifecycleInterfaceIdentities(thread, base, derived, implementer);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, implementer) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertFalse(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, implementer));
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, derived) == Arcadia_TypeState_Registered);
  Arcadia_Tests_assertEqualSize(thread, 0, lifecycleDerivedInterfacePublications);
  Arcadia_Tests_assertTrue(thread, _LifecycleDerivedInterface_getType(thread) == derived);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleInterfacePublications);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleDerivedInterfacePublications);
}

static void
testReentrantDerivedInterfaceRegistration
  (
    Arcadia_Thread* thread
  )
{
  lifecycleInterfacePublications = lifecycleDerivedInterfacePublications = 0;
  Arcadia_TypeDescriptorValue derived = _LifecycleDerivedInterface_getType(thread);
  Arcadia_TypeDescriptorValue base = _LifecycleInterface_getRegisteredType(thread);
  Arcadia_TypeDescriptorValue implementer = _LifecycleImplementer_getRegisteredType(thread);
  verifyLifecycleInterfaceIdentities(thread, base, derived, implementer);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_hasPublishedMembers(thread, derived));
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, implementer) == Arcadia_TypeState_Registered);
  Arcadia_Tests_assertTrue(thread, _LifecycleImplementer_getType(thread) == implementer);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleInterfacePublications);
  Arcadia_Tests_assertEqualSize(thread, 1, lifecycleDerivedInterfacePublications);
}

Arcadia_declareInterfaceType(u8"Tests.LifecycleCycleA", LifecycleCycleA);
Arcadia_declareInterfaceType(u8"Tests.LifecycleCycleB", LifecycleCycleB);

struct LifecycleCycleADispatch { Arcadia_InterfaceDispatch parent; };
struct LifecycleCycleBDispatch { Arcadia_InterfaceDispatch parent; };

static Arcadia_BooleanValue lifecycleStructuralCycle;

Arcadia_defineInterfaceType(u8"Tests.LifecycleCycleA", LifecycleCycleA,
                            _LifecycleCycleB_getRegisteredType(thread), NULL)
Arcadia_defineInterfaceType(u8"Tests.LifecycleCycleB", LifecycleCycleB,
                            lifecycleStructuralCycle ? _LifecycleCycleA_getRegisteredType(thread) : NULL, NULL)

static void
testTypeLifecycleStructuralCycle
  (
    Arcadia_Thread* thread
  )
{
  lifecycleStructuralCycle = Arcadia_BooleanValue_True;
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    _LifecycleCycleA_getType(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, Arcadia_Status_Success);
    Arcadia_Tests_assertEqualStatus(thread, Arcadia_Status_OperationInvalid, status);
  }

  // Both registration records must have unwound so a valid dependency
  // graph can register and link on retry.
  lifecycleStructuralCycle = Arcadia_BooleanValue_False;
  Arcadia_TypeDescriptorValue a = _LifecycleCycleA_getType(thread);
  Arcadia_TypeDescriptorValue b = _LifecycleCycleB_getRegisteredType(thread);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_isDescendantType(thread, a, b));
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, a) == Arcadia_TypeState_Linked);
  Arcadia_Tests_assertTrue(thread, Arcadia_TypeDescriptor_getState(thread, b) == Arcadia_TypeState_Linked);
}

static int
runReentrantDerivedRegistration
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testReentrantDerivedRegistration) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runReentrantParentRegistration
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testReentrantParentRegistration) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTypeLifecycleLinkRetry
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testTypeLifecycleLinkRetry) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runReentrantImplementerRegistration
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testReentrantImplementerRegistration) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runReentrantDerivedInterfaceRegistration
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testReentrantDerivedInterfaceRegistration) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTypeLifecycleStructuralCycle
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testTypeLifecycleStructuralCycle) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runMethodParentFirst
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMethodParentFirst) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runMethodPublicationOrder
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testMethodPublicationOrder) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDescriptorMetadata
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(&testDescriptorMetadata) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runTests
  (
    void
  )
{
  if (!Arcadia_Tests_safeExecute(&test)) {
    return EXIT_FAILURE;
  }
  if (!Arcadia_Tests_safeExecute(&testRegistrationRollback)) {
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
    { "ObjectTypeTests", &runTests },
    { "DescriptorMetadata", &runDescriptorMetadata },
    { "LateParentShadowing", &runLateParentShadowing },
    { "MethodPublicationOrder", &runMethodPublicationOrder },
    { "MethodParentFirst", &runMethodParentFirst },
    { "MetadataFailureAndCycles", &runMetadataFailureAndCycles },
    { "ReentrantDerivedRegistration", &runReentrantDerivedRegistration },
    { "ReentrantParentRegistration", &runReentrantParentRegistration },
    { "TypeLifecycleLinkRetry", &runTypeLifecycleLinkRetry },
    { "ReentrantImplementerRegistration", &runReentrantImplementerRegistration },
    { "ReentrantDerivedInterfaceRegistration", &runReentrantDerivedInterfaceRegistration },
    { "TypeLifecycleStructuralCycle", &runTypeLifecycleStructuralCycle },
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
