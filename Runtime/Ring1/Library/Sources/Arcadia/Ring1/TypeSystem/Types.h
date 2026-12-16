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

#if !defined(ARCADIA_RING1_TYPES_H_INCLUDED)
#define ARCADIA_RING1_TYPES_H_INCLUDED

#if !defined(ARCADIA_RING1_MODULE)
  #error("do not include directly, include `Arcadia/Ring1/Include.h` instead")
#endif

#include "Arcadia/Ring1/TypeSystem/Type.h"
#include "Arcadia/Ring1/Value.h"

typedef struct Arcadia_Object Arcadia_Object;
typedef struct Arcadia_ObjectDispatch Arcadia_ObjectDispatch;

/// @brief Type of a construct callback function for values of Arcadia.Object or derived type.
/// Each object type has its construct callback function.
/// For an object dispatch of type A1 <: A2 <: ... <: An the callback functions are invoked from the top mpost to the bottom most type.
typedef void (Arcadia_Object_ConstructCallbackFunction)(Arcadia_Thread* thread, Arcadia_Object* self);

/// @brief Type of a destruct callback function for values of Arcadia.Object or derived type.
/// Each object type may have its own destruct callback function.
/// For an object of type A1 <: A2 <: ... <: An the callback functions are invoked from the bottom most to the top most type.
/// @warning Such a function MAY set the by-thread status variable. Such a function MAY NOT jump.
typedef void (Arcadia_Object_DestructCallbackFunction)(Arcadia_Thread* thread, Arcadia_Object* self);

/// @brief Type of a visti callback function for object types.
/// Each object type may have its own visit callback function.
/// For an object of type A1 <: A2 <: ... <: An the callback functions are invoked from the bottom most to the top most type.
/// @warning Such a function MAY set the by-thread status variable. Such a function MAY NOT jump.
typedef void (Arcadia_Object_VisitCallbackFunction)(Arcadia_Thread* thread, Arcadia_Object* self);

/// The type of an initializer function for object type dispatches.
/// Each object type may have its initialize function for object type dispatches.
/// For an object dispatch of type A1 <: A2 <: ... <: An the callback functions are invoked from the top mpost to the bottom most type.
typedef void (Arcadia_ObjectDispatch_InitializeCallbackFunction)(Arcadia_Thread* thread, Arcadia_ObjectDispatch* self);

/// @brief The leading, mandatory part of the dispatch of an interface type implementation.
/// @note This is part of the dispatch size of every interface type.
typedef struct Arcadia_InterfaceDispatch {
  /// The type of the object the operation is invoked on.
  Arcadia_TypeDescriptor* objectType;

  /// The interface type this dispatch was registered for.
  /// This is the interface type a dispatch is obtained for.
  /// @see Arcadia_ObjectType_getInterfaceDispatch
  Arcadia_TypeDescriptor* interfaceType;
} Arcadia_InterfaceDispatch;

/// @brief The type of a dispatch initializer for an interface type.
typedef void (Arcadia_InterfaceDispatch_InitializeCallbackFunction)(Arcadia_Thread* thread, Arcadia_InterfaceDispatch* self);


/// The descriptor family is native and independent of Arcadia_Object.
typedef struct Arcadia_Descriptor Arcadia_Descriptor;

typedef enum Arcadia_DescriptorKind {
  Arcadia_DescriptorKind_Type = 0,
  Arcadia_DescriptorKind_Field = 1,
  Arcadia_DescriptorKind_Method = 2
} Arcadia_DescriptorKind;

/// All three descriptor kinds share this native representation prefix.
Arcadia_DescriptorKind
Arcadia_Descriptor_getKind
  (
    Arcadia_Thread* thread,
    Arcadia_Descriptor const* self
  );

/// The caller must register referenced type identities before publishing members.
/// Names are interned Arcadia_Name values; the publisher retains their lifetime.
/// storageSize is the C storage width, not necessarily the size of valueType:
/// object-reference fields, for example, occupy a pointer-sized slot.
/// Adapters receive a validated, rooted receiver. A setter receives a
/// validated, rooted value by copy and must validate before modifying storage.
typedef Arcadia_Value
Arcadia_Field_GetCallbackFunction(Arcadia_Thread* thread, Arcadia_Object* object);

typedef void
Arcadia_Field_SetCallbackFunction(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Value value);

typedef struct Arcadia_FieldSpecification {
  Arcadia_Name* name;
  Arcadia_TypeDescriptorValue valueType;
  size_t offset;
  size_t storageSize;
  Arcadia_BooleanValue isReadOnly;
  Arcadia_Field_GetCallbackFunction* get;
  Arcadia_Field_SetCallbackFunction* set;
} Arcadia_FieldSpecification;

/// A type-correct native adapter for zero-argument instance methods whose
/// return type is Arcadia.SizeValue. The receiver is guaranteed to be an
/// instance of the declaring type before the adapter is called.
typedef Arcadia_SizeValue
Arcadia_Method_InvokeSizeValue0CallbackFunction
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  );

/// Exact-signature adapter for one SizeValue parameter and SizeValue result.
typedef Arcadia_SizeValue
Arcadia_Method_InvokeSizeValue1CallbackFunction
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_SizeValue argument
  );

/// Boxed adapter for a previously validated argument array. The adapter calls
/// a correctly typed native entry point and returns a boxed result (Void for
/// a void method). Arguments are stable and rooted for the duration of the call.
typedef Arcadia_Value
Arcadia_Method_InvokeCallbackFunction
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* arguments
  );

typedef enum Arcadia_ParameterQualifier {
  Arcadia_ParameterQualifier_None = 0,
  Arcadia_ParameterQualifier_Reference = 1,
  Arcadia_ParameterQualifier_ReadOnly = 2,
  Arcadia_ParameterQualifier_Output = 4
} Arcadia_ParameterQualifier;

/// A NULL returnType represents Arcadia.Void. Parameter types are resolved
/// runtime identities; all invocation adapters are optional. Interface adapters
/// invoke the declaring interface's typed dispatch entry point. Class adapters
/// preserve virtual/nonvirtual dispatch. Native reference/output signatures
/// may be described without providing an invocation adapter.
typedef struct Arcadia_MethodSpecification {
  Arcadia_Name* name;
  Arcadia_TypeDescriptorValue returnType;
  size_t numberOfParameters;
  Arcadia_TypeDescriptorValue const* parameterTypes;
  Arcadia_Method_InvokeSizeValue0CallbackFunction* invokeSizeValue0;
  Arcadia_Method_InvokeSizeValue1CallbackFunction* invokeSizeValue1;
  Arcadia_BooleanValue isVirtual;
  /// Optional array of numberOfParameters bitmasks; NULL means all unqualified.
  Arcadia_Natural8Value const* parameterQualifiers;
  Arcadia_Method_InvokeCallbackFunction* invoke;
} Arcadia_MethodSpecification;

/// Called while linking an already registered type. Referenced type identities
/// must be registered before publication; their metadata need not be linked.
/// A failed publication can be retried.
typedef void
Arcadia_TypeDescriptor_PublishMembersCallbackFunction
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  );

/// Lifecycle state of a type. Only registered identities have a descriptor.
/// Linking completes the available metadata; a type without a metadata
/// provider has no declared-member collections even after linking.
typedef enum Arcadia_TypeState {
  Arcadia_TypeState_Unregistered,
  Arcadia_TypeState_Registering,
  Arcadia_TypeState_Registered,
  Arcadia_TypeState_Linking,
  Arcadia_TypeState_Linked
} Arcadia_TypeState;

/// Static storage for a type definition. pendingState is authoritative only
/// before registration; afterwards the registered descriptor owns the state.
typedef struct Arcadia_TypeRegistration {
  Arcadia_TypeDescriptorValue descriptor;
  Arcadia_TypeState pendingState;
} Arcadia_TypeRegistration;

/// The callback resolves structural dependencies and returns the identity
/// produced by a registry registrar. It must not publish metadata.
typedef Arcadia_TypeDescriptorValue
Arcadia_TypeRegistration_RegisterCallbackFunction
  (
    Arcadia_Thread* thread
  );

/// Obtain an identity without linking its metadata.
Arcadia_TypeDescriptorValue
Arcadia_TypeRegistration_ensureRegistered
  (
    Arcadia_Thread* thread,
    Arcadia_TypeRegistration* registration,
    Arcadia_TypeRegistration_RegisterCallbackFunction* registerType,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* publishMembers
  );

/// Obtain a registered and linked descriptor. Use ensureRegistered when
/// only the identity is required, including during metadata publication.
Arcadia_TypeDescriptorValue
Arcadia_TypeRegistration_getType
  (
    Arcadia_Thread* thread,
    Arcadia_TypeRegistration* registration,
    Arcadia_TypeRegistration_RegisterCallbackFunction* registerType,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* publishMembers
  );

/// Clear a static registration record when its registry is destroyed.
void
Arcadia_TypeRegistration_reset
  (
    Arcadia_TypeRegistration* registration
  );

/// Inspect the state of a registered descriptor.
Arcadia_TypeState
Arcadia_TypeDescriptor_getState
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  );

/// Link the structural dependencies and available metadata of an identity.
/// Raises NotInitialized on a recursive explicit request to complete linking.
/// A failure leaves the identity registered and its metadata retryable.
void
Arcadia_TypeDescriptor_ensureLinked
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  );

/// Publish both immutable declared-member collections in one transaction.
/// Interface owners may publish methods only; adapters must dispatch through
/// the declaring interface, not through class-name lookup.
/// A type can publish at most once. All input records are copied.
/// During ensureMembers the collections remain invisible until the callback returns successfully.
/// Ring1 type registration and publication are single-threaded operations:
/// callers must serialize these operations with registry readers. Descriptors
/// remain valid until teardown of their owning runtime type registry.
void
Arcadia_TypeDescriptor_publishMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_FieldSpecification const* fields,
    size_t numberOfFields,
    Arcadia_MethodSpecification const* methods,
    size_t numberOfMethods
  );

/// True only after both field and method metadata have been published.
Arcadia_BooleanValue
Arcadia_TypeDescriptor_hasPublishedMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  );

/// Compatibility API for explicit native publication callbacks. The descriptor
/// owns the linking state; inProgress mirrors the active callback for legacy
/// callers. The callback must publish both collections in one transaction.
void
Arcadia_TypeDescriptor_ensureMembers
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_TypeDescriptor_PublishMembersCallbackFunction* callback,
    Arcadia_BooleanValue* inProgress
  );

/// Declared-only lookup. Returns NULL for absent members.
/// Raises NotInitialized when the owner has not published metadata.
Arcadia_FieldDescriptor const*
Arcadia_TypeDescriptor_getDeclaredField
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  );

Arcadia_MethodDescriptor const*
Arcadia_TypeDescriptor_getDeclaredMethod
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  );

/// Object inheritance lookup returns the descriptor from its declaring owner.
Arcadia_FieldDescriptor const*
Arcadia_TypeDescriptor_getField
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  );

/// Interface lookup returns the nearest declaration on each inheritance path.
/// Distinct surviving declarations are ambiguous (ArgumentValueInvalid);
/// a shared declaration reached by multiple paths is not ambiguous.
Arcadia_MethodDescriptor const*
Arcadia_TypeDescriptor_getMethod
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner,
    Arcadia_Name* name
  );

Arcadia_Name*
Arcadia_FieldDescriptor_getName
  (
    Arcadia_FieldDescriptor const* self
  );

Arcadia_TypeDescriptorValue
Arcadia_FieldDescriptor_getDeclaringType
  (
    Arcadia_FieldDescriptor const* self
  );

Arcadia_TypeDescriptorValue
Arcadia_FieldDescriptor_getValueType
  (
    Arcadia_FieldDescriptor const* self
  );
size_t
Arcadia_FieldDescriptor_getOffset
  (
    Arcadia_FieldDescriptor const* self
  );

/// Get the number of bytes reserved for this field in the declaring C layout.
size_t
Arcadia_FieldDescriptor_getStorageSize
  (
    Arcadia_FieldDescriptor const* self
  );

Arcadia_Name*
Arcadia_MethodDescriptor_getName
  (
    Arcadia_MethodDescriptor const* self
  );

Arcadia_TypeDescriptorValue
Arcadia_MethodDescriptor_getDeclaringType
  (
    Arcadia_MethodDescriptor const* self
  );

Arcadia_TypeDescriptorValue
Arcadia_MethodDescriptor_getReturnType
  (
    Arcadia_MethodDescriptor const* self
  );
size_t
Arcadia_MethodDescriptor_getNumberOfParameters
  (
    Arcadia_MethodDescriptor const* self
  );

Arcadia_TypeDescriptorValue
Arcadia_MethodDescriptor_getParameterType
  (
    Arcadia_MethodDescriptor const* self,
    size_t index
  );

/// Get the parameter qualifier bitmask. Raises ArgumentValueInvalid for an invalid index.
Arcadia_Natural8Value
Arcadia_MethodDescriptor_getParameterQualifiers
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    size_t index
  );

/// Read or write a boxed field without implicit conversions. The caller must
/// root the receiver and input across entry, and the result before allocations.
/// Unsupported native storage requires typed adapters. A read-only field
/// rejects writes, including writes through the specialized accessors.
Arcadia_Value
Arcadia_FieldDescriptor_getValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  );

void
Arcadia_FieldDescriptor_setValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_Value value
  );

/// Read a SizeValue field from an object of its declaring type or a subtype.
/// Only fields with exact Arcadia.Size type and native sizeof(Arcadia_SizeValue)
/// storage are supported. No implicit conversions. The caller must root the
/// receiver before entry; writes respect read-only metadata.
Arcadia_SizeValue
Arcadia_FieldDescriptor_getSizeValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  );

/// Write a SizeValue field. Object-reference fields use distinct accessors
/// and are not accepted by this API.
void
Arcadia_FieldDescriptor_setSizeValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_SizeValue value
  );

/// Read a native object-reference field. The field's declared value type
/// must be an object type and its C storage width must be pointer-sized.
/// The caller must root a returned reference across subsequent allocations.
Arcadia_Object*
Arcadia_FieldDescriptor_getObjectReferenceValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object
  );

/// Assign a compatible object reference or NULL using ordinary C reference
/// storage semantics. The containing object's visit callback must trace
/// the field. This API does not introduce GC write barriers.
void
Arcadia_FieldDescriptor_setObjectReferenceValue
  (
    Arcadia_Thread* thread,
    Arcadia_FieldDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_Object* value
  );

/// Invoke with boxed arguments, without implicit conversions. The caller must
/// keep the receiver and arguments rooted until entry and provide a stable
/// argument array outside the relocatable value stack. The returned value must
/// be rooted by the caller before subsequent allocations. External reference
/// and output qualifiers are descriptive metadata only: boxed invocation
/// deliberately raises NotImplemented for these signatures. Managed object
/// references and ordinary return values remain supported.
Arcadia_Value
Arcadia_MethodDescriptor_invoke
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    Arcadia_Object* object,
    size_t numberOfArguments,
    Arcadia_Value const* arguments
  );

/// Invoke a no-argument instance method returning Arcadia.SizeValue.
/// The runtime receiver selects the most-derived published override.
/// The caller must root the receiver across a callback that can allocate or
/// trigger a runtime jump. Missing adapters raise NotImplemented.
Arcadia_SizeValue
Arcadia_MethodDescriptor_invokeSizeValue0
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    Arcadia_Object* object
  );

/// Invoke a method with one SizeValue parameter and a SizeValue result.
Arcadia_SizeValue
Arcadia_MethodDescriptor_invokeSizeValue1
  (
    Arcadia_Thread* thread,
    Arcadia_MethodDescriptor const* self,
    Arcadia_Object* object,
    Arcadia_SizeValue argument
  );

/// Type operations for object types.
typedef struct Arcadia_ObjectType_Operations {
  Arcadia_Object_ConstructCallbackFunction* construct;
  Arcadia_Object_DestructCallbackFunction* destruct;
  Arcadia_Object_VisitCallbackFunction* visit;
  Arcadia_ObjectDispatch_InitializeCallbackFunction* initializeDispatch;
} Arcadia_ObjectType_Operations;

#define Arcadia_ObjectType_Operations_Initializer \
  .construct = NULL, \
  .destruct = NULL, \
  .visit = NULL, \
  .initializeDispatch = NULL

/// Type operations for all types.
typedef struct Arcadia_TypeDescriptor_Operations {

  Arcadia_TypeDescriptor_PublishMembersCallbackFunction* publishMembers;

  /// Pointer to the object type operations if the type is an object type.
  /// The null pointer otherwise.
  Arcadia_ObjectType_Operations const* objectTypeOperations;

#define Operation(Name) \
  Arcadia_ForeignProcedure* Name;

#include "Arcadia/Ring1/Object/TypeFunctions.i"

#undef Operation

} Arcadia_TypeDescriptor_Operations;

#define Arcadia_TypeDescriptor_Operations_Initializer \
  .objectTypeOperations = NULL, \
  .add = NULL, \
  .and = NULL, \
  .concatenate = NULL, \
  .divide = NULL, \
  .getHash = NULL, \
  .isEqualTo = NULL, \
  .isGreaterThan = NULL, \
  .isGreaterThanOrEqualTo = NULL, \
  .isIdenticalTo = NULL, \
  .isLowerThan = NULL, \
  .isLowerThanOrEqualTo = NULL, \
  .isNotEqualTo = NULL, \
  .multiply = NULL, \
  .negate = NULL, \
  .not = NULL, \
  .or = NULL, \
  .subtract = NULL, \
  .toString = NULL

/// @brief Type of a type destructing callback function.
/// Invoked when the type is destructing.
typedef void (Arcadia_TypeDescriptor_DestructingCallbackFunction)(void* context);

static inline void
Arcadia_TypeDescriptor_visit
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue self
  )
{/*Intentionally empty.*/}

/// @brief Get the size, in Bytes, of a value of this type.
/// @param self A pointer to this type.
/// @return The size, in Bytes, of a value of this type.
Arcadia_SizeValue
Arcadia_EnumerationType_getValueSize
  (
    Arcadia_Thread* thread,
    Arcadia_EnumerationType* self
  );

/// @brief Get the size, in Bytes, of a value of this type.
/// @param self A pointer to this type.
/// @return The size, in Bytes, of a value of this type.
Arcadia_SizeValue
Arcadia_ObjectType_getValueSize
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self
  );

/// @brief Get the parent object type of this type.
/// @param self A pointer to this type.
/// @return A pointer to the parent object type of this type if any. The null pointer otherwise.
Arcadia_TypeDescriptorValue
Arcadia_ObjectType_getParentObjectType
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self
  );

/// @brief Get the visit object callback function of this type.
/// @param self A pointer to this type.
/// @return A pointer to the visit callback function of this type if any. The null pointer otherwise.
Arcadia_Object_VisitCallbackFunction*
Arcadia_TypeDescriptor_getVisitObjectCallbackFunction
  (
    Arcadia_TypeDescriptorValue self
  );

/// @brief Get the destruct object callback function of this type.
/// @param self A pointer to this type.
/// @return A pointer to the destruct callback function of this type if any. The null pointer otherwise.
Arcadia_Object_DestructCallbackFunction*
Arcadia_TypeDescriptor_getDestructObjectCallbackFunction
  (
    Arcadia_TypeDescriptorValue self
  );

/// @brief Get if this type has child types.
/// @param self A pointer to this type.
/// @return #Arcadia_BooleanValue_True if this type has child types. #Arcadia_BooleanValue_False otherwise.
///
/// @details
/// A child type of a type is one of:
/// - For an object type: an object type having it as parent object type.
/// - For an interface type: an interface type extending it, or an object type implementing it
///   (directly, through an implemented sub-interface, or through an ancestor object type).
///
/// @note
/// This is used to destruct type nodes in dependency order, so that a type never is destructed
/// before a type it depends on. A type depending on another type is a child of that other type.
Arcadia_BooleanValue
Arcadia_TypeDescriptor_hasChildren
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue self
  );

/// @brief Get if this type is a descendant type of another type.
/// @param self A pointer to this type.
/// @param other A pointer to the other type.
/// @return #Arcadia_BooleanValue_True if this type is a descendant type of the other type. #Arcadia_BooleanValue_False otherwise.
///
/// @details
/// This is the subtype relation, which is defined for three combinations of kinds:
/// - An object type is a descendant of an ancestor object type.
/// - An interface type is a descendant of an interface type it extends, directly or indirectly.
/// - An object type is a descendant of an interface type it implements, directly or indirectly.
///   Implementations of ancestor object types are inherited, so an object type implements every
///   interface type implemented by any of its ancestor object types.
///   An interface type is implemented if any interface type it implements is a descendant of it.
///   A type never is a descendant of a type of another kind, except as described above.
///   In particular an interface type never is a descendant of an object type.
///
/// @warning
/// A #Arcadia_BooleanValue_True result does NOT imply that a value of this type may be accessed
/// as a value of the other type by casting a pointer. That only is the case if both types are
/// object types. If @a other is an interface type, the result states that this type implements
/// @a other, and an interface dispatch must be used to invoke operations on it.
Arcadia_BooleanValue
Arcadia_TypeDescriptor_isDescendantType
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue self,
    Arcadia_TypeDescriptorValue other
  );

/// True if a value of source type can be assigned to target without conversion.
/// Both descriptors must be registered type identities. Nullability is a value-level policy.
Arcadia_BooleanValue
Arcadia_TypeDescriptor_isAssignableFrom
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue target,
    Arcadia_TypeDescriptorValue source
  );

/* Arcadia_Status_ArgumentValueInvalid, Arcadia_Status_AllocationFailed, Arcadia_Status_TypeExists */
Arcadia_TypeDescriptorValue
Arcadia_registerEnumerationType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    size_t valueSize,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  );

/* Arcadia_Status_ArgumentValueInvalid, Arcadia_Status_AllocationFailed, Arcadia_Status_TypeExists */
// Interfaces cannot have type operations.
/// @param dispatchSize The size, in Bytes, of the dispatch of this interface type.
///                     Must be greater than or equal to <code>sizeof(Arcadia_InterfaceDispatch)</code>,
///                     because the leading part of an interface dispatch always is an #Arcadia_InterfaceDispatch.
///                     The dispatch of an interface type is independent of the dispatches of the
///                     interface types it extends, so this is not required to be greater than or equal
///                     to their dispatch sizes.
/// @note An interface type may be implemented by an object type. An object type which implements an
///       interface type also implements each interface type that interface type extends. Ancestor
///       interface implementation records are added automatically when they are not specified
///       explicitly.
///       @see Arcadia_ObjectType_getInterfaceDispatch
Arcadia_TypeDescriptorValue
Arcadia_registerInterfaceType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    size_t dispatchSize,
    size_t numberOfExtendedInterfaces,
    Arcadia_TypeDescriptorValue const* extendedInterfaces,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  );

/* Arcadia_Status_ArgumentValueInvalid, Arcadia_Status_AllocationFailed, Arcadia_Status_TypeExists */
Arcadia_TypeDescriptorValue
Arcadia_registerInternalType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  );

/// @brief A specification of an interface type implemented by an object type.
///
/// @details
/// The implemented interface types of an object type are closed automatically under the interface
/// types those interface types extend. Each implemented interface type has a dispatch of its own,
/// and the dispatches of unrelated interface types have no relationship to each other. A synthesized
/// ancestor dispatch has no initializer of its own; if it is not inherited from an ancestor object
/// type, its operation slots are zero until an explicit specification for that interface is provided.
/// @see Arcadia_registerObjectTypeWithInterfaces
typedef struct Arcadia_ObjectType_InterfaceSpecification {
  /// The implemented interface type.
  Arcadia_TypeDescriptorValue interfaceType;

  /// The size, in Bytes, of the dispatch for @a interfaceType.
  /// Must be greater than or equal to the dispatch size of @a interfaceType.
  size_t dispatchSize;

  /// A pointer to the dispatch initializer for @a interfaceType or null.
  Arcadia_InterfaceDispatch_InitializeCallbackFunction* initializeDispatch;
  } Arcadia_ObjectType_InterfaceSpecification;

/// @brief Get the dispatch of an interface type for an object type.
///
/// @param self A pointer to the object type.
/// @param interfaceType A pointer to the interface type.
/// @return The pointer to the dispatch of @a interfaceType for @a self,
///         or the null pointer if @a self does not implement @a interfaceType.
///
/// @details
/// Implementations of ancestor object types are inherited, so the dispatch of an
/// implementation on an ancestor object type is returned if @a self does not implement
/// @a interfaceType itself.
///
/// Only an implementation of @a interfaceType itself matches. The dispatch of an interface type is
/// an independent dispatch which never is a dispatch of one of its ancestors. An object type which
/// implements a derived interface type implements its ancestors as well, with dispatch records of
/// their own.
///
/// @note The returned dispatch begins with an #Arcadia_InterfaceDispatch.
///       Its <code>objectType</code> member is the type the implementation was registered for,
///       which is @a self if the implementation was registered for @a self, and an ancestor of
///       @a self otherwise. Its <code>interfaceType</code> member is @a interfaceType.
///
/// @warning This is not a cast from an object value to an interface value; use this dispatch instead.
void*
Arcadia_ObjectType_getInterfaceDispatch
  (
    Arcadia_Thread* thread,
    Arcadia_ObjectType* self,
    Arcadia_InterfaceType* interfaceType
  );

/* Arcadia_Status_ArgumentValueInvalid, Arcadia_Status_AllocationFailed, Arcadia_Status_TypeExists */
/// @brief Register an object type.
/// @note This is equivalent to <code>Arcadia_registerObjectTypeWithInterfaces</code> with no implemented interface types.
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
  );

/// @brief Register an object type which implements interface types.
/// @note An object type inherits the interface types implemented by its ancestor object types.
///       An inherited implementation is overridden by an implementation of the same interface type on this type.
/// @note The dispatch of an implemented interface type is initialized with a copy of the dispatch of
///       that interface type on the nearest ancestor object type, if any, before the dispatch
///       initializer of the interface specification is invoked. So an object type which overrides
///       only some of the operations of an inherited interface implementation does not have to
///       repeat the operations it does not override. An interface implementation which is not
///       inherited is initialized with all zero members, and the dispatch initializer has to set
///       every operation.
/* Arcadia_Status_ArgumentValueInvalid, Arcadia_Status_AllocationFailed, Arcadia_Status_TypeExists */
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
  );

/* Arcadia_Status_ArgumentValueInvalid, Arcadia_Status_AllocationFailed, Arcadia_Status_TypeExists */
Arcadia_TypeDescriptorValue
Arcadia_registerScalarType
  (
    Arcadia_Thread* thread,
    Arcadia_Name* name,
    Arcadia_TypeDescriptor_Operations const* typeOperations,
    Arcadia_TypeDescriptor_DestructingCallbackFunction* typeDestructing
  );

Arcadia_ObjectDispatch*
Arcadia_ObjectType_getDispatch
  (
    Arcadia_ObjectType* type
  );

Arcadia_TypeDescriptor_Operations const*
Arcadia_TypeDescriptor_getOperations
  (
    Arcadia_TypeDescriptorValue type
  );

/// @brief Get the "Arcadia.Memory" type.
/// @param thread A pointer to the Arcadia_Thread object.
/// @return The "Arcadia.Memory" type.
Arcadia_TypeDescriptorValue
_Arcadia_Memory_getType
  (
    Arcadia_Thread* thread
  );

/// Get the registry-owned unrestricted Arcadia.Value assignment target.
/// This is not a new value tag and is not the runtime type of a boxed value.
Arcadia_TypeDescriptorValue
_Arcadia_Value_getType
  (
    Arcadia_Thread* thread
  );

/// @brief Get the native runtime type of the descriptor family.
Arcadia_TypeDescriptorValue
_Arcadia_Descriptor_getType
  (
    Arcadia_Thread* thread
  );

/// @brief Get the native runtime type of field-descriptor values.
Arcadia_TypeDescriptorValue
_Arcadia_FieldDescriptor_getType
  (
    Arcadia_Thread* thread
  );

/// @brief Get the native runtime type of method-descriptor values.
Arcadia_TypeDescriptorValue
_Arcadia_MethodDescriptor_getType
  (
    Arcadia_Thread* thread
  );

/// @brief Get the "Arcadia.TypeDescriptor" type.
/// @param thread A pointer to the Arcadia_Thread object.
/// @return The "Arcadia.TypeDescriptor" type.
Arcadia_TypeDescriptorValue
_Arcadia_TypeDescriptor_getType
  (
    Arcadia_Thread* thread
  );


/// @brief Get the "Arcadia.Atom" type.
/// @param thread A pointer to the Arcadia_Thread object.
/// @return The "Arcadia.Atom" type.
Arcadia_TypeDescriptorValue
_Arcadia_AtomValue_getType
  (
    Arcadia_Thread* thread
  );

/// R(untime) ex(tension) macro.
/// @brief Declare an interface type.
/// @param _cilName A UTF8 string literal for the Common Intermediate Language name of the type.
/// @param _cName The C name of the type.
/// @note The dispatch of an interface type is declared by the definition of the dispatch structure
///       of the interface type, which must have a leading @c Arcadia.InterfaceDispatch.
#define Arcadia_declareInterfaceType(_cilName, _cName) \
  typedef struct _cName##Dispatch _cName##Dispatch; \
  Arcadia_TypeDescriptorValue \
  _##_cName##_getRegisteredType \
    ( \
      Arcadia_Thread* thread \
    ); \
  Arcadia_TypeDescriptorValue \
  _##_cName##_getType \
    ( \
      Arcadia_Thread* thread \
    );

/// Shared implementation of object and interface definition getters.
/// Registration-only access is available through _getRegisteredType.
#define Arcadia_defineTypeRegistration(_cName, _publishMembers) \
  static Arcadia_TypeRegistration g_##_cName##_registration = { 0 }; \
   \
  static Arcadia_TypeDescriptorValue \
  _##_cName##_registerType \
    ( \
      Arcadia_Thread* thread \
    ); \
   \
  static void \
  _##_cName##_typeDestructing \
    ( \
      void* context \
    ) \
  { \
    (void)context; \
    Arcadia_TypeRegistration_reset(&g_##_cName##_registration); \
  } \
   \
  Arcadia_TypeDescriptorValue \
  _##_cName##_getRegisteredType \
    ( \
      Arcadia_Thread* thread \
    ) \
  { \
    return Arcadia_TypeRegistration_ensureRegistered \
      ( \
        thread, &g_##_cName##_registration, \
        &_##_cName##_registerType, _publishMembers \
      ); \
  } \
   \
  Arcadia_TypeDescriptorValue \
  _##_cName##_getType \
    ( \
      Arcadia_Thread* thread \
    ) \
  { \
    return Arcadia_TypeRegistration_getType \
      ( \
        thread, &g_##_cName##_registration, \
        &_##_cName##_registerType, _publishMembers \
      ); \
  }

/// R(untime) ex(tension) macro.
/// @brief Define an interface type.
/// @param _cilName A UTF8 string literal for the Common Intermediate Language name of the type.
/// @param _cName The C name of the type.
/// @param ... The calls of the @c _getRegisteredType functions of the extended interface types, followed by
///        @c NULL. Pass only @c NULL if the interface type extends no interface type.
/// @note The dispatch size of the interface type is the size of the dispatch structure of the
///       interface type.
#define Arcadia_defineInterfaceType(_cilName, _cName, ...) \
  Arcadia_defineInterfaceTypeWithMembers(_cilName, _cName, NULL, __VA_ARGS__)

/// Define an interface with transactional declared-operation metadata.
#define Arcadia_defineInterfaceTypeWithMembers(_cilName, _cName, _publishMembers, ...) \
  Arcadia_defineTypeRegistration(_cName, _publishMembers) \
   \
  static Arcadia_TypeDescriptorValue \
  _##_cName##_registerType \
    ( \
      Arcadia_Thread* thread \
    ) \
  { \
    Arcadia_TypeDescriptorValue extends[] = { __VA_ARGS__ }; \
    size_t numberOfExtends = 0; \
    while (extends[numberOfExtends]) { \
      ++numberOfExtends; \
    } \
    return Arcadia_registerInterfaceType \
      ( \
        thread, \
        Arcadia_Names_getOrCreateName(thread, _cilName, sizeof(_cilName) - 1), \
        sizeof(_cName##Dispatch), \
        numberOfExtends, \
        extends, \
        &_##_cName##_typeDestructing \
      ); \
  }

/// R(untime) ex(tension) macro.
/// @brief Define an object type which implements interface types.
/// @param _cilName A UTF8 string literal for the Common Intermediate Language name of the type.
/// @param _cName The C name of the type.
/// @param _cilParentName A UTF8 string literal for the Common Intermediate Language name of the
///        parent type.
/// @param _cParentName The C name of the parent type.
/// @param _cTypeOperations A pointer to the type operations of the type.
/// @param ... A comma separated list of brace enclosed initializers of
///        @c Arcadia_ObjectType_InterfaceSpecification, one for each implemented interface type.
///        Resolve interface identities using @c _getRegisteredType. Do not enclose
///        the list in a further pair of braces.
/// @note The type is declared by @c Arcadia_declareObjectType. Ancestor interface implementation
///       records are added automatically when an implemented interface type extends other interface
///       types.
#define Arcadia_defineObjectTypeWithInterfaces(_cilName, _cName, _cilParentName, _cParentName, _cTypeOperations, ...) \
  Arcadia_defineTypeRegistration(_cName, (_cTypeOperations)->publishMembers) \
   \
  static Arcadia_TypeDescriptorValue \
  _##_cName##_registerType \
    ( \
      Arcadia_Thread* thread \
    ) \
  { \
    Arcadia_TypeDescriptorValue parentType = _##_cParentName##_getRegisteredType(thread); \
    Arcadia_ObjectType_InterfaceSpecification interfaceSpecifications[] = { \
      __VA_ARGS__, \
      { NULL, 0, NULL } \
    }; \
    size_t numberOfInterfaceSpecifications = 0; \
    while (interfaceSpecifications[numberOfInterfaceSpecifications].interfaceType) { \
      ++numberOfInterfaceSpecifications; \
    } \
    return Arcadia_registerObjectTypeWithInterfaces \
      ( \
        thread, \
        Arcadia_Names_getOrCreateName(thread, _cilName, sizeof(_cilName) - 1), \
        sizeof(_cName), \
        parentType, \
        sizeof(_cName##Dispatch), \
        _cTypeOperations, \
        interfaceSpecifications, \
        numberOfInterfaceSpecifications, \
        &_##_cName##_typeDestructing \
      ); \
  }

#endif // ARCADIA_RING1_TYPES_H_INCLUDED
