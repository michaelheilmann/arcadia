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

#define ARCADIA_ENGINE_PRIVATE (1)
#include "Arcadia/Ring1/Include.h"
#include <stddef.h>
#include "Arcadia/Engine/SceneManager.h"
#include "Arcadia/Collections/Include.h"
#include "Arcadia/Engine/Engine.h"
#include "Arcadia/Engine/Scene.h"
#include "Arcadia/Ring1/Include.h"

static Arcadia_Value
pdlGet
  (
    Arcadia_Thread* t,
    Arcadia_SizeValue b,
    Arcadia_SizeValue i
  )
{
  return Arcadia_ValueStack_getValue(t, Arcadia_ValueStack_getSize(t)-b-i-1);
}

static void
pdlPut
  (
    Arcadia_Thread* t,
    Arcadia_SizeValue b,
    Arcadia_SizeValue i,
    Arcadia_Value v
  )
{
  Arcadia_ValueStack_setValue(t, Arcadia_ValueStack_getSize(t)-b-i-1, &v);
}

static void
pdlRequire
  (
    Arcadia_Thread* t,
    Arcadia_BooleanValue b
  )
{
  if (!b) { Arcadia_Thread_setStatus(t, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(t); }
}

static Arcadia_Value
pdlBoxObjectReference
  (
    Arcadia_ObjectReferenceValue object
  )
{
  return object ? Arcadia_Value_makeObjectReferenceValue(object) : Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Object*
pdlAsObjectReference
  (
    Arcadia_Thread* thread,
    Arcadia_Value v,
    Arcadia_TypeDescriptor* type
  )
{
  if (Arcadia_Value_isVoidValue(&v)) return NULL;
  pdlRequire(thread, Arcadia_Value_isObjectReferenceValue(&v) && Arcadia_Value_getObjectReferenceValue(&v));
  return (Arcadia_Object*)Arcadia_Value_getObjectReferenceValueChecked(thread, v, type);
}

static Arcadia_BooleanValue
pdlAsBoolean
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isBooleanValue(&v));
  return Arcadia_Value_getBooleanValue(&v);
}

static Arcadia_SizeValue
pdlAsSize
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isSizeValue(&v));
  return Arcadia_Value_getSizeValue(&v);
}

static void
Arcadia_Engine_SceneManager_construct
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self,
    Arcadia_Engine* p0
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_getType(thread)));
  extern void Arcadia_Engine_SceneManager_initializeNative(Arcadia_Thread* thread, Arcadia_Engine_SceneManager* self, Arcadia_Engine* p0);
  Arcadia_Engine_SceneManager_initializeNative(thread, (Arcadia_Engine_SceneManager*)self, (Arcadia_Engine*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_getType(thread)));
  goto pdlReturn;
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

static Arcadia_Engine_Scene*
Arcadia_Engine_SceneManager_getScene_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 4, pdlBoxObjectReference(self));
  pdlPut(thread, base, 1, pdlGet(thread, base, 4));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_SceneManager_getType(thread))) {
  pdlPut(thread, base, 0, pdlBoxObjectReference(((Arcadia_Engine_SceneManager*)Arcadia_Value_getObjectReferenceValue(&receiver))->scene));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 5, pdlGet(thread, base, 0));
  pdlPut(thread, base, 0, pdlGet(thread, base, 5));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Scene*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_Scene* result = (Arcadia_Engine_Scene*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Scene_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Scene*
Arcadia_Engine_SceneManager_getScene
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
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
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_SceneManager_getType(thread)));
  Arcadia_Engine_Scene* result = Arcadia_Engine_SceneManager_getScene_impl(thread, self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static void
Arcadia_Engine_SceneManager_setScene_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self,
    Arcadia_Engine_Scene* p0
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Scene*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Scene_getType(thread)));
  extern void Arcadia_Engine_SceneManager_setSceneNative(Arcadia_Thread* thread, Arcadia_Engine_SceneManager* self, Arcadia_Engine_Scene* p0);
  Arcadia_Engine_SceneManager_setSceneNative(thread, (Arcadia_Engine_SceneManager*)self, (Arcadia_Engine_Scene*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Scene_getType(thread)));
  goto pdlReturn;
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_SceneManager_setScene
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self,
    Arcadia_Engine_Scene* p0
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
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_SceneManager_getType(thread)));
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneManager_setScene_impl(thread, self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_SceneManager_pushScene_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self,
    Arcadia_Engine_Scene* p0
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Scene*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Scene_getType(thread)));
  extern void Arcadia_Engine_SceneManager_pushSceneNative(Arcadia_Thread* thread, Arcadia_Engine_SceneManager* self, Arcadia_Engine_Scene* p0);
  Arcadia_Engine_SceneManager_pushSceneNative(thread, (Arcadia_Engine_SceneManager*)self, (Arcadia_Engine_Scene*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Scene_getType(thread)));
  goto pdlReturn;
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_SceneManager_pushScene
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self,
    Arcadia_Engine_Scene* p0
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
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_SceneManager_getType(thread)));
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneManager_pushScene_impl(thread, self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_SceneManager_popScene_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 5; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 4, pdlBoxObjectReference(self));
  extern void Arcadia_Engine_SceneManager_popSceneNative(Arcadia_Thread* thread, Arcadia_Engine_SceneManager* self);
  Arcadia_Engine_SceneManager_popSceneNative(thread, (Arcadia_Engine_SceneManager*)self);
  goto pdlReturn;
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_SceneManager_popScene
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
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
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_SceneManager_getType(thread)));
  Arcadia_Engine_SceneManager_popScene_impl(thread, self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_SceneManager_popToRootScene_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 5; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 4, pdlBoxObjectReference(self));
  extern void Arcadia_Engine_SceneManager_popToRootSceneNative(Arcadia_Thread* thread, Arcadia_Engine_SceneManager* self);
  Arcadia_Engine_SceneManager_popToRootSceneNative(thread, (Arcadia_Engine_SceneManager*)self);
  goto pdlReturn;
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_SceneManager_popToRootScene
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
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
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_SceneManager_getType(thread)));
  Arcadia_Engine_SceneManager_popToRootScene_impl(thread, self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static Arcadia_SizeValue
Arcadia_Engine_SceneManager_getSceneCount_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (!Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 5; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 4, pdlBoxObjectReference(self));
  extern Arcadia_SizeValue Arcadia_Engine_SceneManager_getSceneCountNative(Arcadia_Thread* thread, Arcadia_Engine_SceneManager* self);
  pdlPut(thread, base, 0, Arcadia_Value_makeSizeValue(Arcadia_Engine_SceneManager_getSceneCountNative(thread, (Arcadia_Engine_SceneManager*)self)));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_SizeValue)pdlAsSize(thread, pdlGet(thread, base, 0)));
  Arcadia_SizeValue result = (Arcadia_SizeValue)pdlAsSize(thread, pdlGet(thread, base, 0));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_SizeValue
Arcadia_Engine_SceneManager_getSceneCount
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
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
  Arcadia_Value selfValue = pdlBoxObjectReference(self);
  Arcadia_ValueStack_pushValue(thread, &selfValue);
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_SceneManager_getType(thread)));
  Arcadia_SizeValue result = Arcadia_Engine_SceneManager_getSceneCount_impl(thread, self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_SceneManager);
  if (_numberOfArguments != 1) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->engine = (Arcadia_Engine*){0};
  self->scene = (Arcadia_Engine_Scene*){0};
  self->history = (Arcadia_ArrayList*){0};
  self->transitioning = (Arcadia_BooleanValue){0};
  self->sceneChangedEvent = (Arcadia_Signal*){0};
  Arcadia_Object_setType(thread, (Arcadia_Object*)self, _type);
  { Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_Engine_SceneManager_construct(thread, self, (Arcadia_Engine*)pdlAsObjectReference(thread, args[0], _Arcadia_Engine_getType(thread)));
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_SceneManager);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManager* self
  )
{
  if (self->engine) Arcadia_Object_visit(thread, (Arcadia_Object*)self->engine);
  if (self->scene) Arcadia_Object_visit(thread, (Arcadia_Object*)self->scene);
  if (self->history) Arcadia_Object_visit(thread, (Arcadia_Object*)self->history);
  if (self->sceneChangedEvent) Arcadia_Object_visit(thread, (Arcadia_Object*)self->sceneChangedEvent);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneManagerDispatch* self
  )
{
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)initializeDispatchImpl,
};

static Arcadia_Value
fieldGet_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_Engine_SceneManager*)object)->engine);
}

static void
fieldSet_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_Engine_SceneManager*)object)->engine = (Arcadia_Engine*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_Engine_SceneManager*)object)->scene);
}

static void
fieldSet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_Engine_SceneManager*)object)->scene = (Arcadia_Engine_Scene*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_Engine_SceneManager*)object)->history);
}

static void
fieldSet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_Engine_SceneManager*)object)->history = (Arcadia_ArrayList*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return Arcadia_Value_makeBooleanValue(((Arcadia_Engine_SceneManager*)object)->transitioning);
}

static void
fieldSet_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_Engine_SceneManager*)object)->transitioning = (Arcadia_BooleanValue)pdlAsBoolean(thread, value);
}

static Arcadia_Value
fieldGet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_Engine_SceneManager*)object)->sceneChangedEvent);
}

static void
fieldSet_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value value
  )
{
  (void)thread;
  ((Arcadia_Engine_SceneManager*)object)->sceneChangedEvent = (Arcadia_Signal*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
boxedMethodAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  return pdlBoxObjectReference(Arcadia_Engine_SceneManager_getScene(thread, (Arcadia_Engine_SceneManager*)object));
}

static Arcadia_Value
boxedMethodAdapter_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  Arcadia_Engine_SceneManager_setScene(thread, (Arcadia_Engine_SceneManager*)object, (Arcadia_Engine_Scene*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])));
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  Arcadia_Engine_SceneManager_pushScene(thread, (Arcadia_Engine_SceneManager*)object, (Arcadia_Engine_Scene*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])));
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_SceneManager_popScene(thread, (Arcadia_Engine_SceneManager*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_SceneManager_popToRootScene(thread, (Arcadia_Engine_SceneManager*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_SizeValue
methodAdapter_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  return Arcadia_Engine_SceneManager_getSceneCount(thread, (Arcadia_Engine_SceneManager*)object);
}

static Arcadia_Value
boxedMethodAdapter_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  return Arcadia_Value_makeSizeValue(Arcadia_Engine_SceneManager_getSceneCount(thread, (Arcadia_Engine_SceneManager*)object));
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[11] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_FieldSpecification fields[5] = { 0 };
    Arcadia_MethodSpecification methods[6] = { 0 };
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"engine", sizeof(u8"engine") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_Engine_getRegisteredType(thread);
    fields[0].offset = offsetof(Arcadia_Engine_SceneManager, engine);
    fields[0].storageSize = sizeof(((Arcadia_Engine_SceneManager*)0)->engine);
    fields[0].get = &fieldGet_0;
    fields[0].set = &fieldSet_0;
    fields[1].name = Arcadia_Names_getOrCreateName(thread, u8"scene", sizeof(u8"scene") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[1].name;
    fields[1].valueType = _Arcadia_Engine_Scene_getRegisteredType(thread);
    fields[1].offset = offsetof(Arcadia_Engine_SceneManager, scene);
    fields[1].storageSize = sizeof(((Arcadia_Engine_SceneManager*)0)->scene);
    fields[1].get = &fieldGet_1;
    fields[1].set = &fieldSet_1;
    fields[2].name = Arcadia_Names_getOrCreateName(thread, u8"history", sizeof(u8"history") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[2].name;
    fields[2].valueType = _Arcadia_ArrayList_getRegisteredType(thread);
    fields[2].offset = offsetof(Arcadia_Engine_SceneManager, history);
    fields[2].storageSize = sizeof(((Arcadia_Engine_SceneManager*)0)->history);
    fields[2].get = &fieldGet_2;
    fields[2].set = &fieldSet_2;
    fields[3].name = Arcadia_Names_getOrCreateName(thread, u8"transitioning", sizeof(u8"transitioning") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[3].name;
    fields[3].valueType = _Arcadia_BooleanValue_getType(thread);
    fields[3].offset = offsetof(Arcadia_Engine_SceneManager, transitioning);
    fields[3].storageSize = sizeof(((Arcadia_Engine_SceneManager*)0)->transitioning);
    fields[3].get = &fieldGet_3;
    fields[3].set = &fieldSet_3;
    fields[4].name = Arcadia_Names_getOrCreateName(thread, u8"sceneChangedEvent", sizeof(u8"sceneChangedEvent") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[4].name;
    fields[4].valueType = _Arcadia_Signal_getRegisteredType(thread);
    fields[4].offset = offsetof(Arcadia_Engine_SceneManager, sceneChangedEvent);
    fields[4].storageSize = sizeof(((Arcadia_Engine_SceneManager*)0)->sceneChangedEvent);
    fields[4].get = &fieldGet_4;
    fields[4].set = &fieldSet_4;
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"getScene", sizeof(u8"getScene") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[0].name;
    methods[0].returnType = _Arcadia_Engine_Scene_getRegisteredType(thread);
    methods[0].numberOfParameters = 0;
    methods[0].isVirtual = Arcadia_BooleanValue_False;
    methods[0].invoke = &boxedMethodAdapter_0;
    Arcadia_TypeDescriptorValue parameterTypes_1[1] = { _Arcadia_Engine_Scene_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_1[1] = { 0 };
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"setScene", sizeof(u8"setScene") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[1].name;
    methods[1].returnType = NULL;
    methods[1].numberOfParameters = 1;
    methods[1].parameterTypes = parameterTypes_1;
    methods[1].parameterQualifiers = parameterQualifiers_1;
    methods[1].isVirtual = Arcadia_BooleanValue_False;
    methods[1].invoke = &boxedMethodAdapter_1;
    Arcadia_TypeDescriptorValue parameterTypes_2[1] = { _Arcadia_Engine_Scene_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_2[1] = { 0 };
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"pushScene", sizeof(u8"pushScene") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[2].name;
    methods[2].returnType = NULL;
    methods[2].numberOfParameters = 1;
    methods[2].parameterTypes = parameterTypes_2;
    methods[2].parameterQualifiers = parameterQualifiers_2;
    methods[2].isVirtual = Arcadia_BooleanValue_False;
    methods[2].invoke = &boxedMethodAdapter_2;
    methods[3].name = Arcadia_Names_getOrCreateName(thread, u8"popScene", sizeof(u8"popScene") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[3].name;
    methods[3].returnType = NULL;
    methods[3].numberOfParameters = 0;
    methods[3].isVirtual = Arcadia_BooleanValue_False;
    methods[3].invoke = &boxedMethodAdapter_3;
    methods[4].name = Arcadia_Names_getOrCreateName(thread, u8"popToRootScene", sizeof(u8"popToRootScene") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[4].name;
    methods[4].returnType = NULL;
    methods[4].numberOfParameters = 0;
    methods[4].isVirtual = Arcadia_BooleanValue_False;
    methods[4].invoke = &boxedMethodAdapter_4;
    methods[5].name = Arcadia_Names_getOrCreateName(thread, u8"getSceneCount", sizeof(u8"getSceneCount") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[5].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[5].name;
    methods[5].returnType = _Arcadia_SizeValue_getType(thread);
    methods[5].numberOfParameters = 0;
    methods[5].isVirtual = Arcadia_BooleanValue_False;
    methods[5].invokeSizeValue0 = &methodAdapter_5;
    methods[5].invoke = &boxedMethodAdapter_5;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 5, methods, 6);
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) {
      Arcadia_Process_unlockObject(process, (void*)lockedNames[--lockedCount]);
    }
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    while (lockedCount) {
      Arcadia_Process_unlockObject(process, (void*)lockedNames[--lockedCount]);
    }
    Arcadia_Thread_jump(thread);
  }
}

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
  .publishMembers = &publishMembersImpl,
};

Arcadia_defineObjectType(u8"Arcadia.Engine.SceneManager", Arcadia_Engine_SceneManager,
                         u8"Arcadia.Object", Arcadia_Object,
                         &typeOperations);

Arcadia_Engine_SceneManager*
Arcadia_Engine_SceneManager_create
  (
    Arcadia_Thread* thread,
    Arcadia_Engine* p0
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
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
  { Arcadia_Value value = pdlBoxObjectReference(p0); Arcadia_ValueStack_pushValue(thread, &value); }
  Arcadia_ValueStack_pushNatural8Value(thread, 1);
  Arcadia_Engine_SceneManager* result = _Arcadia_EndCreate0(thread, _Arcadia_Engine_SceneManager_getType(thread), argumentsBase);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
