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

#include "Arcadia/Games/Anima/GameScene.h"

static void
onButtonActivated
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_Natural8Value n = Arcadia_ValueStack_getNatural8Value(thread, 0);
  if (2 != n) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Games_Anima_GameScene* self = (Arcadia_Games_Anima_GameScene*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 2, _Arcadia_Games_Anima_GameScene_getType(thread));
  Arcadia_Engine_UI_ButtonNode* button = (Arcadia_Engine_UI_ButtonNode*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_Engine_UI_ButtonNode_getType(thread));
  Arcadia_Engine_SceneManager* manager = ((Arcadia_Engine_Scene*)self)->sceneManager;
  if (Arcadia_Engine_SceneManager_getScene(thread, manager) != (Arcadia_Engine_Scene*)self) return;
  if (button == self->optionsButton) {
    Arcadia_Games_Anima_MenuScene_openOptions(thread, self->menu);
  } else if (button == self->quitButton) {
    Arcadia_Engine_SceneManager_popToRootScene(thread, manager);
  }
}

static Arcadia_ADL_Definition*
getDefinition
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_GameScene* self,
    char const* name
  )
{
  Arcadia_ADL_Definition* definition = Arcadia_ADL_Definitions_getDefinitionOrNull(thread, self->menu->definitions,
    Arcadia_String_createFromCxxString(thread, name));
  if (!definition) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
    Arcadia_Thread_jump(thread);
  }
  return definition;
}

static void
ensureScene
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_GameScene* self
  )
{
  Arcadia_Engine* engine = ((Arcadia_Engine_Scene*)self)->engine;
  Arcadia_Engine_Visuals_BackendContext* context = (Arcadia_Engine_Visuals_BackendContext*)engine->visualsBackendContext;
  Arcadia_Engine_Visuals_NodeFactory* factory = (Arcadia_Engine_Visuals_NodeFactory*)engine->visualsNodeFactory;
  if (!self->camera) self->camera = Arcadia_Engine_Visuals_NodeFactory_createCameraNode(thread, factory, context);
  if (!self->pass) self->pass = Arcadia_Engine_Visuals_NodeFactory_createEnterPassNode(thread, factory, context);
  if (!self->viewport) {
    self->viewport = Arcadia_Engine_Visuals_NodeFactory_createViewportNode(thread, factory, context);
    Arcadia_Engine_Visuals_ViewportNode_setClearColor(thread, self->viewport, Arcadia_Math_Color4Real32_create4(thread, 0.06f, 0.08f, 0.09f, 1.f));
    Arcadia_Engine_Visuals_ViewportNode_setRelativeViewportRectangle(thread, self->viewport, 0.f, 0.f, 1.f, 1.f);
  }
  if (!self->cube) {
    self->cube = Arcadia_Engine_Visuals_NodeFactory_createModelNode(thread, factory, context,
      (Arcadia_ADL_ModelDefinition*)getDefinition(thread, self, u8"Anima.Game.Cube"));
  }
  if (!self->canvas) {
    self->canvas = Arcadia_Engine_UI_CanvasNode_create(thread);
    self->optionsButton = Arcadia_Engine_UI_ButtonNode_create(thread, context,
      (Arcadia_ADL_UI_ButtonDefinition*)getDefinition(thread, self, u8"Anima.Game.Options"));
    self->quitButton = Arcadia_Engine_UI_ButtonNode_create(thread, context,
      (Arcadia_ADL_UI_ButtonDefinition*)getDefinition(thread, self, u8"Anima.Game.Quit"));
    Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)self->canvas, (Arcadia_Object*)self->optionsButton);
    Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)self->canvas, (Arcadia_Object*)self->quitButton);
    Arcadia_Signal_connect(thread, Arcadia_Engine_UI_ButtonNode_getActivatedSignal(thread, self->optionsButton), (Arcadia_Object*)self, &onButtonActivated);
    Arcadia_Signal_connect(thread, Arcadia_Engine_UI_ButtonNode_getActivatedSignal(thread, self->quitButton), (Arcadia_Object*)self, &onButtonActivated);
  }
}

static void
updateVisualsImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* scene,
    Arcadia_Real64Value tick,
    Arcadia_Integer32Value width,
    Arcadia_Integer32Value height
  )
{
  Arcadia_Games_Anima_GameScene* self = (Arcadia_Games_Anima_GameScene*)scene;
  if (width <= 0 || height <= 0) return;
  ensureScene(thread, self);
  Arcadia_Math_Matrix4Real32* projection = Arcadia_Math_Matrix4Real32_create(thread);
  Arcadia_Math_Matrix4x4Real32_setPerspectiveProjection(thread, projection, 60.f, (Arcadia_Real32Value)width / (Arcadia_Real32Value)height, 0.1f, 100.f);
  Arcadia_Engine_Visuals_CameraNode_setViewToProjectionMatrix(thread, self->camera, projection);
  Arcadia_Math_Matrix4Real32* view = Arcadia_Math_Matrix4Real32_create(thread);
  Arcadia_Math_Matrix4x4Real32_setTranslation(thread, view, 0.f, 0.f, -5.f);
  Arcadia_Engine_Visuals_CameraNode_setWorldToViewMatrix(thread, self->camera, view);
  Arcadia_Engine_Visuals_ViewportNode_setCanvasSize(thread, self->viewport, width, height);
  Arcadia_Engine_Visuals_EnterPassNode_setViewportNode(thread, self->pass, self->viewport);
  Arcadia_Engine_Visuals_EnterPassNode_setCameraNode(thread, self->pass, self->camera);
  Arcadia_Engine_Visuals_renderScene(thread, self->pass, self->cube, (Arcadia_Engine_Visuals_BackendContext*)scene->engine->visualsBackendContext);
  Arcadia_Engine_UI_CanvasNode_setVisualsCanvasSize(thread, self->canvas, width, height);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)self->canvas, 0, 0, width, height);
  Arcadia_Engine_UI_CanvasNode_updateVisuals(thread, self->canvas, self->pass);
}

static void
handleMouseButtonEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* scene,
    Arcadia_Engine_Input_MouseButtonEvent* event
  )
{
  Arcadia_Games_Anima_GameScene* self = (Arcadia_Games_Anima_GameScene*)scene;
  ensureScene(thread, self);
  Arcadia_Engine_UI_PointerInput_handleMouseButtonEvent(thread, (Arcadia_Object*)self->canvas, event);
}

static void
handleMousePointerEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* scene,
    Arcadia_Engine_Input_MousePointerEvent* event
  )
{
  Arcadia_Games_Anima_GameScene* self = (Arcadia_Games_Anima_GameScene*)scene;
  ensureScene(thread, self);
  Arcadia_Engine_UI_PointerInput_handleMousePointerEvent(thread, (Arcadia_Object*)self->canvas, event);
}

static void
handleKeyboardKeyEventImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* scene,
    Arcadia_Engine_Input_KeyboardKeyEvent* event
  )
{
  Arcadia_Games_Anima_GameScene* self = (Arcadia_Games_Anima_GameScene*)scene;
  ensureScene(thread, self);
  Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)self->canvas, event);
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_GameScene* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Games_Anima_GameScene);
  if (2 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Games_Anima_MenuScene* menu = (Arcadia_Games_Anima_MenuScene*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 2, _Arcadia_Games_Anima_MenuScene_getType(thread));
  Arcadia_Integer64Value timestamp = Arcadia_ValueStack_getInteger64Value(thread, 1);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, ((Arcadia_Engine_Scene*)menu)->engine);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, ((Arcadia_Engine_Scene*)menu)->sceneManager);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->menu = menu;
  self->creationTimestamp = timestamp;
  self->camera = NULL;
  self->viewport = NULL;
  self->pass = NULL;
  self->cube = NULL;
  self->canvas = NULL;
  self->optionsButton = NULL;
  self->quitButton = NULL;
  Arcadia_LeaveConstructor(Arcadia_Games_Anima_GameScene);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_GameScene* self
  )
{
  if (self->menu) Arcadia_Object_visit(thread, (Arcadia_Object*)self->menu);
  if (self->camera) Arcadia_Object_visit(thread, (Arcadia_Object*)self->camera);
  if (self->viewport) Arcadia_Object_visit(thread, (Arcadia_Object*)self->viewport);
  if (self->pass) Arcadia_Object_visit(thread, (Arcadia_Object*)self->pass);
  if (self->cube) Arcadia_Object_visit(thread, (Arcadia_Object*)self->cube);
  if (self->canvas) Arcadia_Object_visit(thread, (Arcadia_Object*)self->canvas);
  if (self->optionsButton) Arcadia_Object_visit(thread, (Arcadia_Object*)self->optionsButton);
  if (self->quitButton) Arcadia_Object_visit(thread, (Arcadia_Object*)self->quitButton);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_GameSceneDispatch* self
  )
{
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)self;
  dispatch->updateVisuals = &updateVisualsImpl;
  dispatch->handleMouseButtonEvent = &handleMouseButtonEventImpl;
  dispatch->handleMousePointerEvent = &handleMousePointerEventImpl;
  dispatch->handleKeyboardKeyEvent = &handleKeyboardKeyEventImpl;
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

Arcadia_defineObjectType(u8"Arcadia.Games.Anima.GameScene", Arcadia_Games_Anima_GameScene,
                         u8"Arcadia.Engine.Scene", Arcadia_Engine_Scene, &typeOperations);

Arcadia_Games_Anima_GameScene*
Arcadia_Games_Anima_GameScene_create
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_MenuScene* menu,
    Arcadia_Integer64Value creationTimestamp
  )
{
  _Arcadia_BeginCreate(Arcadia_Games_Anima_GameScene);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, menu);
  Arcadia_ValueStack_pushInteger64Value(thread, creationTimestamp);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  _Arcadia_EndCreate(Arcadia_Games_Anima_GameScene);
}
