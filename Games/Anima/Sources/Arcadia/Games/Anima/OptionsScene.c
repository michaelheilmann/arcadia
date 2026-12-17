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

#include "Arcadia/Games/Anima/OptionsScene.h"

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_OptionsScene* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Games_Anima_OptionsScene);
  if (1 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Games_Anima_MenuScene* menu = (Arcadia_Games_Anima_MenuScene*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_Games_Anima_MenuScene_getType(thread));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, ((Arcadia_Engine_Scene*)menu)->engine);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, ((Arcadia_Engine_Scene*)menu)->sceneManager);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->menu = menu;
  Arcadia_LeaveConstructor(Arcadia_Games_Anima_OptionsScene);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_OptionsScene* self
  )
{
  if (self->menu) Arcadia_Object_visit(thread, (Arcadia_Object*)self->menu);
}

static void
enterImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
  )
{
  Arcadia_Games_Anima_MenuScene_beginOptions(thread, ((Arcadia_Games_Anima_OptionsScene*)self)->menu);
}

static void
leaveImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
  )
{
  Arcadia_Games_Anima_MenuScene_endOptions(thread, ((Arcadia_Games_Anima_OptionsScene*)self)->menu);
}

static void
updateVisualsImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value tick,
    Arcadia_Integer32Value width,
    Arcadia_Integer32Value height
  )
{
  Arcadia_Engine_Scene_updateVisuals(thread, (Arcadia_Engine_Scene*)((Arcadia_Games_Anima_OptionsScene*)self)->menu, tick, width, height);
}

static void
handleKeyboardKeyEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_KeyboardKeyEvent* event
  )
{
  Arcadia_Engine_Scene_handleKeyboardKeyEvent(thread, (Arcadia_Engine_Scene*)((Arcadia_Games_Anima_OptionsScene*)self)->menu, event);
}

static void
handleMouseButtonEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_MouseButtonEvent* event
  )
{
  Arcadia_Engine_Scene_handleMouseButtonEvent(thread, (Arcadia_Engine_Scene*)((Arcadia_Games_Anima_OptionsScene*)self)->menu, event);
}

static void
handleMousePointerEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_MousePointerEvent* event
  )
{
  Arcadia_Engine_Scene_handleMousePointerEvent(thread, (Arcadia_Engine_Scene*)((Arcadia_Games_Anima_OptionsScene*)self)->menu, event);
}

static Arcadia_BooleanValue
handleTextInputEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* self,
    Arcadia_Engine_Input_TextInputEvent* event
  )
{
  return Arcadia_Engine_Scene_handleTextInputEvent(thread, (Arcadia_Engine_Scene*)((Arcadia_Games_Anima_OptionsScene*)self)->menu, event);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_OptionsSceneDispatch* self
  )
{
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)self;
  dispatch->enter = &enterImpl;
  dispatch->leave = &leaveImpl;
  dispatch->updateVisuals = &updateVisualsImpl;
  dispatch->handleKeyboardKeyEvent = &handleKeyboardKeyEventImpl;
  dispatch->handleMouseButtonEvent = &handleMouseButtonEventImpl;
  dispatch->handleMousePointerEvent = &handleMousePointerEventImpl;
}

static void
initializeTextInputDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneTextInputDispatch* self
  )
{
  self->handleTextInputEvent = &handleTextInputEventImpl;
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&initializeDispatchImpl,
};

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
};

Arcadia_defineObjectTypeWithInterfaces
  (
    u8"Arcadia.Games.Anima.OptionsScene", Arcadia_Games_Anima_OptionsScene,
    u8"Arcadia.Engine.Scene", Arcadia_Engine_Scene, &typeOperations,
    { .interfaceType = _Arcadia_Engine_SceneTextInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_SceneTextInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initializeTextInputDispatchImpl }
  )

Arcadia_Games_Anima_OptionsScene*
Arcadia_Games_Anima_OptionsScene_create
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_MenuScene* menu
  )
{
  _Arcadia_BeginCreate(Arcadia_Games_Anima_OptionsScene);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, menu);
  Arcadia_ValueStack_pushNatural8Value(thread, 1);
  _Arcadia_EndCreate(Arcadia_Games_Anima_OptionsScene);
}
