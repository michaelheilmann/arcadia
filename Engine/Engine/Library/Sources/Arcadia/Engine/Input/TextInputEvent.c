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

#include "Arcadia/Engine/Include.h"

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_TextInputEvent* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Input_TextInputEvent);
  if (_numberOfArguments != 2 && _numberOfArguments != 3) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  self->text = NULL;
  self->originatingKeyPress = NULL;
  Arcadia_Natural64Value timestamp = Arcadia_ValueStack_getNatural64Value(thread, _numberOfArguments);
  Arcadia_Value value = Arcadia_ValueStack_getValue(thread, _numberOfArguments - 1);
  if (Arcadia_Value_isVoidValue(&value)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  if (!Arcadia_Value_isObjectReferenceValue(&value)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Object* object = Arcadia_Value_getObjectReferenceValue(&value);
  if (!object) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  if (!Arcadia_Object_isInstanceOf(thread, object, _Arcadia_String_getType(thread))) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_String* text = (Arcadia_String*)object;
  if (!Arcadia_String_getNumberOfBytes(thread, text)) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Engine_Input_KeyboardKeyEvent* origin = NULL;
  if (_numberOfArguments == 3) {
    Arcadia_Value originValue = Arcadia_ValueStack_getValue(thread, 1);
    if (!Arcadia_Value_isObjectReferenceValue(&originValue) ||
        !Arcadia_Value_getObjectReferenceValue(&originValue) ||
        !Arcadia_Object_isInstanceOf(thread, Arcadia_Value_getObjectReferenceValue(&originValue),
                                     _Arcadia_Engine_Input_KeyboardKeyEvent_getType(thread))) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
      Arcadia_Thread_jump(thread);
    }
    origin = (Arcadia_Engine_Input_KeyboardKeyEvent*)Arcadia_Value_getObjectReferenceValue(&originValue);
    if (origin->action != Arcadia_Engine_Input_KeyboardKeyAction_Pressed) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
      Arcadia_Thread_jump(thread);
    }
  }
  // Original arguments retain text and origin during superclass initialization.
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self);
  Arcadia_ValueStack_pushNatural64Value(thread, timestamp);
  Arcadia_ValueStack_pushNatural8Value(thread, 1);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->text = text;
  self->originatingKeyPress = origin;
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_LeaveConstructor(Arcadia_Engine_Input_TextInputEvent);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_TextInputEvent* self
  )
{
  if (self->text) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->text);
  }
  if (self->originatingKeyPress) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->originatingKeyPress);
  }
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visitImpl,
};

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
};

Arcadia_defineObjectType(u8"Arcadia.Engine.Input.TextInputEvent", Arcadia_Engine_Input_TextInputEvent,
                         u8"Arcadia.Engine.Event", Arcadia_Engine_Event,
                         &typeOperations);

Arcadia_String*
Arcadia_Engine_Input_TextInputEvent_getText
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_TextInputEvent* self
  )
{
  return self->text;
}

Arcadia_Engine_Input_KeyboardKeyEvent*
Arcadia_Engine_Input_TextInputEvent_getOriginatingKeyPress
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Input_TextInputEvent* self
  )
{
  return self->originatingKeyPress;
}

static Arcadia_Engine_Input_TextInputEvent*
create
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value timestamp,
    Arcadia_String* text,
    Arcadia_BooleanValue withOrigin,
    Arcadia_Engine_Input_KeyboardKeyEvent* origin
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushNatural64Value(thread, timestamp);
  if (text) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  } else {
    Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  }
  if (withOrigin) {
    if (origin) {
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)origin);
    } else {
      Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    }
  }
  Arcadia_ValueStack_pushNatural8Value(thread, withOrigin ? 3 : 2);
  Arcadia_Engine_Input_TextInputEvent* result =
    _Arcadia_EndCreate0(thread, _Arcadia_Engine_Input_TextInputEvent_getType(thread), base);
  Arcadia_Thread_popJumpTarget(thread);
  return result;
}

Arcadia_Engine_Input_TextInputEvent*
Arcadia_Engine_Input_TextInputEvent_create
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value timestamp,
    Arcadia_String* text
  )
{
  return create(thread, timestamp, text, Arcadia_BooleanValue_False, NULL);
}

Arcadia_Engine_Input_TextInputEvent*
Arcadia_Engine_Input_TextInputEvent_createForKeyPress
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value timestamp,
    Arcadia_String* text,
    Arcadia_Engine_Input_KeyboardKeyEvent* originatingKeyPress
  )
{
  return create(thread, timestamp, text, Arcadia_BooleanValue_True, originatingKeyPress);
}
