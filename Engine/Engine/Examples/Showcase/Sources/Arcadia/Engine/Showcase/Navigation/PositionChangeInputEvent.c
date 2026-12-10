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

#include "Arcadia/Engine/Showcase/Navigation/PositionChangeInputEvent.h"

static void
Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent* self
  );

static void
Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Showcase_Navigation_PositionChangeInputEventDispatch* self
  );

static const Arcadia_ObjectType_Operations _Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_constructImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_initializeDispatchImpl,
};

static const Arcadia_TypeDescriptor_Operations _Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.Engine.Showcase.Navigation.PositionChangeInputEvent", Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent,
                         u8"Arcadia.Engine.Event", Arcadia_Engine_Event,
                         &_Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_typeOperations);

static void
Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent);
  if (2 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  {
    Arcadia_Value timestamp = Arcadia_ValueStack_getValue(thread, 2);
    Arcadia_ValueStack_pushValue(thread, &timestamp);
    Arcadia_ValueStack_pushNatural8Value(thread, 1);
    Arcadia_superTypeConstructor(thread, _type, self);
  }
  //
  self->translation = (Arcadia_Math_Vector3Real32*)Arcadia_Object_clone(thread, Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_Math_Vector3Real32_getType(thread)));
  //
  Arcadia_LeaveConstructor(Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent);
}

static void
Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Showcase_Navigation_PositionChangeInputEventDispatch* self
  )
{/*Intentionally empty.*/}

Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent*
Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent_create
  (
    Arcadia_Thread* thread,
    Arcadia_Natural64Value timestamp,
    Arcadia_Math_Vector3Real32* translation
  )
{
  _Arcadia_BeginCreate(Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent);
  Arcadia_ValueStack_pushNatural64Value(thread, timestamp);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, translation);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  _Arcadia_EndCreate(Arcadia_Engine_Showcase_Navigation_PositionChangeInputEvent);
}
