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
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
// for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "Arcadia/Engine/Include.h"
#include "Arcadia/Collections/Include.h"

Arcadia_Signal*
Arcadia_Engine_createSceneManagerSignalImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine* engine
  )
{
  if (!engine) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  return Arcadia_Signal_create(thread);
}

Arcadia_BooleanValue
Arcadia_Engine_scenesAreIdenticalImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* left,
    Arcadia_Engine_Scene* right
  )
{
  return left == right;
}

void
Arcadia_Engine_emitSceneChangedImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Signal* signal,
    Arcadia_Engine_SceneManager* sender,
    Arcadia_Engine_Scene* oldScene,
    Arcadia_Engine_Scene* newScene
  )
{
  if (!signal || !sender) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    if (oldScene) Arcadia_ValueStack_pushObjectReferenceValue(thread, oldScene);
    else Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    if (newScene) Arcadia_ValueStack_pushObjectReferenceValue(thread, newScene);
    else Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
    Arcadia_ValueStack_pushNatural8Value(thread, 2);
    Arcadia_Signal_emit(thread, signal, (Arcadia_Object*)sender);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
}

// The generated constructor roots self and engine before invoking this boundary.
void
Arcadia_Engine_SceneManager_initializeNative
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self,
    Arcadia_Engine* engine
  )
{
  if (!engine) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid);
    Arcadia_Thread_jump(thread);
  }
  self->engine = engine;
  self->scene = NULL;
  self->transitioning = Arcadia_BooleanValue_False;
  self->sceneChangedEvent = Arcadia_Signal_create(thread);
  self->history = Arcadia_ArrayList_create(thread);
}

typedef enum NavigationOperation {
  NavigationOperation_Reset,
  NavigationOperation_Push,
  NavigationOperation_Pop,
  NavigationOperation_Root,
} NavigationOperation;

Arcadia_SizeValue
Arcadia_Engine_SceneManager_getSceneCountNative
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* manager
  )
{
  return Arcadia_Collection_getSize(thread, (Arcadia_Collection*)manager->history) + (manager->scene ? 1 : 0);
}

static Arcadia_Engine_Scene*
historyAt
  (
    Arcadia_Thread* thread,
    Arcadia_List* history,
    Arcadia_SizeValue index
  )
{
  return (Arcadia_Engine_Scene*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, history, index, _Arcadia_Engine_Scene_getType(thread));
}

static Arcadia_Engine_Scene*
rootedHistoryAt
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue historyBase,
    Arcadia_SizeValue index
  )
{
  return (Arcadia_Engine_Scene*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, Arcadia_ValueStack_getSize(thread) - historyBase - index - 1, _Arcadia_Engine_Scene_getType(thread));
}

static void
navigate
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* manager,
    Arcadia_Engine_Scene* scene,
    NavigationOperation operation
  )
{
  if (manager->transitioning) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_List* history = (Arcadia_List*)manager->history;
  Arcadia_SizeValue count = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)history);
  Arcadia_Engine_Scene* old = manager->scene;
  Arcadia_BooleanValue retained = false;
  if (operation == NavigationOperation_Push) {
    if (!scene || scene == old) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
      Arcadia_Thread_jump(thread);
    }
    for (Arcadia_SizeValue i = 0; i < count; ++i) {
      if (historyAt(thread, history, i) == scene) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
        Arcadia_Thread_jump(thread);
      }
    }
  } else if (operation == NavigationOperation_Pop || operation == NavigationOperation_Root) {
    if (!count) return;
    scene = historyAt(thread, history, operation == NavigationOperation_Pop ? count - 1 : 0);
    retained = true;
  } else {
    if (!count && old == scene) return;
    for (Arcadia_SizeValue i = 0; i < count; ++i) {
      if (historyAt(thread, history, i) == scene) retained = true;
    }
  }
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    if (old) Arcadia_ValueStack_pushObjectReferenceValue(thread, old);
    if (scene) Arcadia_ValueStack_pushObjectReferenceValue(thread, scene);
    // Keep removed scenes alive until all lifecycle callbacks finish.
    Arcadia_SizeValue historyBase = Arcadia_ValueStack_getSize(thread);
    for (Arcadia_SizeValue i = 0; i < count; ++i) {
      Arcadia_ValueStack_pushObjectReferenceValue(thread, historyAt(thread, history, i));
    }
    if (operation == NavigationOperation_Push) {
      if (old) Arcadia_List_insertBackObjectReferenceValue(thread, history, (Arcadia_Object*)old);
    } else if (operation == NavigationOperation_Pop) {
      Arcadia_List_removeAt(thread, history, count - 1, 1);
    } else if (count) {
      Arcadia_Collection_clear(thread, (Arcadia_Collection*)history);
    }
    manager->scene = scene;
    manager->transitioning = true;
    if (operation == NavigationOperation_Push) {
      if (old) Arcadia_Engine_Scene_suspend(thread, old);
      Arcadia_Engine_Scene_enter(thread, scene);
    } else {
      if (old && old != scene) Arcadia_Engine_Scene_leave(thread, old);
      if (operation == NavigationOperation_Reset || operation == NavigationOperation_Root) {
        Arcadia_SizeValue first = operation == NavigationOperation_Root ? 1 : 0;
        for (Arcadia_SizeValue i = count; i > first; --i) {
          Arcadia_Engine_Scene* removed = rootedHistoryAt(thread, historyBase, i - 1);
          if (removed != scene) Arcadia_Engine_Scene_leave(thread, removed);
        }
      }
      if (scene && old != scene) {
        if (retained) Arcadia_Engine_Scene_resume(thread, scene);
        else Arcadia_Engine_Scene_enter(thread, scene);
      }
    }
    manager->transitioning = false;
    if (old != scene) Arcadia_Engine_emitSceneChangedImpl(thread, manager->sceneChangedEvent, manager, old, scene);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    manager->transitioning = false;
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
}

void
Arcadia_Engine_SceneManager_setSceneNative
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* manager,
    Arcadia_Engine_Scene* scene
  )
{
  navigate(thread, manager, scene, NavigationOperation_Reset);
}

void
Arcadia_Engine_SceneManager_pushSceneNative
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* manager,
    Arcadia_Engine_Scene* scene
  )
{
  navigate(thread, manager, scene, NavigationOperation_Push);
}

void
Arcadia_Engine_SceneManager_popSceneNative
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* manager
  )
{
  navigate(thread, manager, NULL, NavigationOperation_Pop);
}

void
Arcadia_Engine_SceneManager_popToRootSceneNative
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* manager
  )
{
  navigate(thread, manager, NULL, NavigationOperation_Root);
}
