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
#include "Arcadia/Engine/Scene.h"
#include "Arcadia/Engine/Engine.h"
#include "Arcadia/Engine/Input/KeyboardKeyEvent.h"
#include "Arcadia/Engine/Input/MouseButtonEvent.h"
#include "Arcadia/Engine/Input/MousePointerEvent.h"
#include "Arcadia/Engine/SceneManager.h"
#include "Arcadia/Engine/createSceneQuitRequestSignal.h"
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

static Arcadia_Integer32Value
pdlAsInteger32
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isInteger32Value(&v));
  return Arcadia_Value_getInteger32Value(&v);
}

static Arcadia_Real64Value
pdlAsReal64
  (
    Arcadia_Thread* t,
    Arcadia_Value v
  )
{
  pdlRequire(t, Arcadia_Value_isReal64Value(&v));
  return Arcadia_Value_getReal64Value(&v);
}

static void
Arcadia_Engine_Scene_construct
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine* p0,
    Arcadia_Engine_SceneManager* p1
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
  for (Arcadia_SizeValue i = 0; i < 8; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 6, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  (void)((Arcadia_Engine*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_getType(thread)));
  (void)((Arcadia_Engine_SceneManager*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_Engine_SceneManager_getType(thread)));
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    { Arcadia_Value v = pdlGet(thread, base, 5); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    args[1] = Arcadia_ValueStack_getValue(thread, 0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_createSceneQuitRequestSignal(thread, (Arcadia_Engine*)pdlAsObjectReference(thread, args[0], _Arcadia_Engine_getType(thread)), (Arcadia_Engine_SceneManager*)pdlAsObjectReference(thread, args[1], _Arcadia_Engine_SceneManager_getType(thread)))));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 7, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 6));
  pdlPut(thread, base, 2, pdlGet(thread, base, 7));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Scene_getType(thread))) {
      ((Arcadia_Engine_Scene*)Arcadia_Value_getObjectReferenceValue(&receiver))->applicationQuitRequestSignal = (Arcadia_Signal*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_Signal_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 6));
  pdlPut(thread, base, 2, pdlGet(thread, base, 4));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Scene_getType(thread))) {
      ((Arcadia_Engine_Scene*)Arcadia_Value_getObjectReferenceValue(&receiver))->engine = (Arcadia_Engine*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_Engine_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
  pdlPut(thread, base, 1, pdlGet(thread, base, 6));
  pdlPut(thread, base, 2, pdlGet(thread, base, 5));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Scene_getType(thread))) {
      ((Arcadia_Engine_Scene*)Arcadia_Value_getObjectReferenceValue(&receiver))->sceneManager = (Arcadia_Engine_SceneManager*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_Engine_SceneManager_getType(thread));
    }
    else { Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentTypeInvalid); Arcadia_Thread_jump(thread); }
  }
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

static void
Arcadia_Engine_Scene_updateAudials_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value p0,
    Arcadia_Integer32Value p1,
    Arcadia_Integer32Value p2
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
  for (Arcadia_SizeValue i = 0; i < 8; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 7, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, Arcadia_Value_makeReal64Value(p0));
  pdlPut(thread, base, 5, Arcadia_Value_makeInteger32Value(p1));
  pdlPut(thread, base, 6, Arcadia_Value_makeInteger32Value(p2));
  (void)((Arcadia_Real64Value)pdlAsReal64(thread, pdlGet(thread, base, 4)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 5)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 6)));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_updateAudials
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value p0,
    Arcadia_Integer32Value p1,
    Arcadia_Integer32Value p2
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->updateAudials) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->updateAudials(thread, (Arcadia_Engine_Scene*)self, p0, p1, p2);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_updateLogics_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value p0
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
  pdlPut(thread, base, 4, Arcadia_Value_makeReal64Value(p0));
  (void)((Arcadia_Real64Value)pdlAsReal64(thread, pdlGet(thread, base, 4)));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_updateLogics
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->updateLogics) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->updateLogics(thread, (Arcadia_Engine_Scene*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_updateVisuals_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value p0,
    Arcadia_Integer32Value p1,
    Arcadia_Integer32Value p2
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
  for (Arcadia_SizeValue i = 0; i < 8; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 7, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, Arcadia_Value_makeReal64Value(p0));
  pdlPut(thread, base, 5, Arcadia_Value_makeInteger32Value(p1));
  pdlPut(thread, base, 6, Arcadia_Value_makeInteger32Value(p2));
  (void)((Arcadia_Real64Value)pdlAsReal64(thread, pdlGet(thread, base, 4)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 5)));
  (void)((Arcadia_Integer32Value)pdlAsInteger32(thread, pdlGet(thread, base, 6)));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_updateVisuals
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Real64Value p0,
    Arcadia_Integer32Value p1,
    Arcadia_Integer32Value p2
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->updateVisuals) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->updateVisuals(thread, (Arcadia_Engine_Scene*)self, p0, p1, p2);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_handleKeyboardKeyEvent_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_KeyboardKeyEvent* p0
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
  (void)((Arcadia_Engine_Input_KeyboardKeyEvent*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Input_KeyboardKeyEvent_getType(thread)));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_handleKeyboardKeyEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_KeyboardKeyEvent* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->handleKeyboardKeyEvent) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Input_KeyboardKeyEvent_getType(thread)));
  dispatch->handleKeyboardKeyEvent(thread, (Arcadia_Engine_Scene*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_handleMouseButtonEvent_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_MouseButtonEvent* p0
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
  (void)((Arcadia_Engine_Input_MouseButtonEvent*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Input_MouseButtonEvent_getType(thread)));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_handleMouseButtonEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_MouseButtonEvent* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->handleMouseButtonEvent) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Input_MouseButtonEvent_getType(thread)));
  dispatch->handleMouseButtonEvent(thread, (Arcadia_Engine_Scene*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_handleMousePointerEvent_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_MousePointerEvent* p0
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
  (void)((Arcadia_Engine_Input_MousePointerEvent*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Input_MousePointerEvent_getType(thread)));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_handleMousePointerEvent
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self,
    Arcadia_Engine_Input_MousePointerEvent* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->handleMousePointerEvent) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Input_MousePointerEvent_getType(thread)));
  dispatch->handleMousePointerEvent(thread, (Arcadia_Engine_Scene*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_enter_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_enter
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->enter) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->enter(thread, (Arcadia_Engine_Scene*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_suspend_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_suspend
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->suspend) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->suspend(thread, (Arcadia_Engine_Scene*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_resume_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_resume
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->resume) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->resume(thread, (Arcadia_Engine_Scene*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
Arcadia_Engine_Scene_leave_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

void
Arcadia_Engine_Scene_leave
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Scene_getType(thread)));
  Arcadia_Engine_SceneDispatch* dispatch = (Arcadia_Engine_SceneDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->leave) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->leave(thread, (Arcadia_Engine_Scene*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Scene);
  if (_numberOfArguments != 2) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->engine = (Arcadia_Engine*){0};
  self->sceneManager = (Arcadia_Engine_SceneManager*){0};
  self->applicationQuitRequestSignal = (Arcadia_Signal*){0};
  Arcadia_Object_setType(thread, (Arcadia_Object*)self, _type);
  { Arcadia_Value args[3];
    args[0] = Arcadia_ValueStack_getValue(thread, 2);
    args[1] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_Engine_Scene_construct(thread, self, (Arcadia_Engine*)pdlAsObjectReference(thread, args[0], _Arcadia_Engine_getType(thread)), (Arcadia_Engine_SceneManager*)pdlAsObjectReference(thread, args[1], _Arcadia_Engine_SceneManager_getType(thread)));
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_Scene);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Scene* self
  )
{
  if (self->engine) Arcadia_Object_visit(thread, (Arcadia_Object*)self->engine);
  if (self->sceneManager) Arcadia_Object_visit(thread, (Arcadia_Object*)self->sceneManager);
  if (self->applicationQuitRequestSignal) Arcadia_Object_visit(thread, (Arcadia_Object*)self->applicationQuitRequestSignal);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_SceneDispatch* self
  )
{
  ((Arcadia_Engine_SceneDispatch*)self)->updateAudials = Arcadia_Engine_Scene_updateAudials_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->updateLogics = Arcadia_Engine_Scene_updateLogics_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->updateVisuals = Arcadia_Engine_Scene_updateVisuals_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->handleKeyboardKeyEvent = Arcadia_Engine_Scene_handleKeyboardKeyEvent_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->handleMouseButtonEvent = Arcadia_Engine_Scene_handleMouseButtonEvent_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->handleMousePointerEvent = Arcadia_Engine_Scene_handleMousePointerEvent_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->enter = Arcadia_Engine_Scene_enter_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->suspend = Arcadia_Engine_Scene_suspend_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->resume = Arcadia_Engine_Scene_resume_impl;
  ((Arcadia_Engine_SceneDispatch*)self)->leave = Arcadia_Engine_Scene_leave_impl;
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
  return pdlBoxObjectReference(((Arcadia_Engine_Scene*)object)->engine);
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
  ((Arcadia_Engine_Scene*)object)->engine = (Arcadia_Engine*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_Engine_Scene*)object)->sceneManager);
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
  ((Arcadia_Engine_Scene*)object)->sceneManager = (Arcadia_Engine_SceneManager*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
fieldGet_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{
  (void)thread;
  return pdlBoxObjectReference(((Arcadia_Engine_Scene*)object)->applicationQuitRequestSignal);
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
  ((Arcadia_Engine_Scene*)object)->applicationQuitRequestSignal = (Arcadia_Signal*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static Arcadia_Value
boxedMethodAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  Arcadia_Engine_Scene_updateAudials(thread, (Arcadia_Engine_Scene*)object, (Arcadia_Real64Value)pdlAsReal64(thread, args[0]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[1]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[2]));
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  Arcadia_Engine_Scene_updateLogics(thread, (Arcadia_Engine_Scene*)object, (Arcadia_Real64Value)pdlAsReal64(thread, args[0]));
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
  Arcadia_Engine_Scene_updateVisuals(thread, (Arcadia_Engine_Scene*)object, (Arcadia_Real64Value)pdlAsReal64(thread, args[0]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[1]), (Arcadia_Integer32Value)pdlAsInteger32(thread, args[2]));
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
  Arcadia_Engine_Scene_handleKeyboardKeyEvent(thread, (Arcadia_Engine_Scene*)object, (Arcadia_Engine_Input_KeyboardKeyEvent*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])));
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
  Arcadia_Engine_Scene_handleMouseButtonEvent(thread, (Arcadia_Engine_Scene*)object, (Arcadia_Engine_Input_MouseButtonEvent*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])));
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  Arcadia_Engine_Scene_handleMousePointerEvent(thread, (Arcadia_Engine_Scene*)object, (Arcadia_Engine_Input_MousePointerEvent*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])));
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_6
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_Scene_enter(thread, (Arcadia_Engine_Scene*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_7
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_Scene_suspend(thread, (Arcadia_Engine_Scene*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_8
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_Scene_resume(thread, (Arcadia_Engine_Scene*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static Arcadia_Value
boxedMethodAdapter_9
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  (void)args;
  Arcadia_Engine_Scene_leave(thread, (Arcadia_Engine_Scene*)object);
  return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[13] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_FieldSpecification fields[3] = { 0 };
    Arcadia_MethodSpecification methods[10] = { 0 };
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"engine", sizeof(u8"engine") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_Engine_getRegisteredType(thread);
    fields[0].offset = offsetof(Arcadia_Engine_Scene, engine);
    fields[0].storageSize = sizeof(((Arcadia_Engine_Scene*)0)->engine);
    fields[0].get = &fieldGet_0;
    fields[0].set = &fieldSet_0;
    fields[1].name = Arcadia_Names_getOrCreateName(thread, u8"sceneManager", sizeof(u8"sceneManager") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[1].name;
    fields[1].valueType = _Arcadia_Engine_SceneManager_getRegisteredType(thread);
    fields[1].offset = offsetof(Arcadia_Engine_Scene, sceneManager);
    fields[1].storageSize = sizeof(((Arcadia_Engine_Scene*)0)->sceneManager);
    fields[1].get = &fieldGet_1;
    fields[1].set = &fieldSet_1;
    fields[2].name = Arcadia_Names_getOrCreateName(thread, u8"applicationQuitRequestSignal", sizeof(u8"applicationQuitRequestSignal") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[2].name;
    fields[2].valueType = _Arcadia_Signal_getRegisteredType(thread);
    fields[2].offset = offsetof(Arcadia_Engine_Scene, applicationQuitRequestSignal);
    fields[2].storageSize = sizeof(((Arcadia_Engine_Scene*)0)->applicationQuitRequestSignal);
    fields[2].get = &fieldGet_2;
    fields[2].set = &fieldSet_2;
    Arcadia_TypeDescriptorValue parameterTypes_0[3] = { _Arcadia_Real64Value_getType(thread), _Arcadia_Integer32Value_getType(thread), _Arcadia_Integer32Value_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_0[3] = { 0, 0, 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"updateAudials", sizeof(u8"updateAudials") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[0].name;
    methods[0].returnType = NULL;
    methods[0].numberOfParameters = 3;
    methods[0].parameterTypes = parameterTypes_0;
    methods[0].parameterQualifiers = parameterQualifiers_0;
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[0].invoke = &boxedMethodAdapter_0;
    Arcadia_TypeDescriptorValue parameterTypes_1[1] = { _Arcadia_Real64Value_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_1[1] = { 0 };
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"updateLogics", sizeof(u8"updateLogics") - 1);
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
    methods[1].isVirtual = Arcadia_BooleanValue_True;
    methods[1].invoke = &boxedMethodAdapter_1;
    Arcadia_TypeDescriptorValue parameterTypes_2[3] = { _Arcadia_Real64Value_getType(thread), _Arcadia_Integer32Value_getType(thread), _Arcadia_Integer32Value_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_2[3] = { 0, 0, 0 };
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"updateVisuals", sizeof(u8"updateVisuals") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[2].name;
    methods[2].returnType = NULL;
    methods[2].numberOfParameters = 3;
    methods[2].parameterTypes = parameterTypes_2;
    methods[2].parameterQualifiers = parameterQualifiers_2;
    methods[2].isVirtual = Arcadia_BooleanValue_True;
    methods[2].invoke = &boxedMethodAdapter_2;
    Arcadia_TypeDescriptorValue parameterTypes_3[1] = { _Arcadia_Engine_Input_KeyboardKeyEvent_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_3[1] = { 0 };
    methods[3].name = Arcadia_Names_getOrCreateName(thread, u8"handleKeyboardKeyEvent", sizeof(u8"handleKeyboardKeyEvent") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[3].name;
    methods[3].returnType = NULL;
    methods[3].numberOfParameters = 1;
    methods[3].parameterTypes = parameterTypes_3;
    methods[3].parameterQualifiers = parameterQualifiers_3;
    methods[3].isVirtual = Arcadia_BooleanValue_True;
    methods[3].invoke = &boxedMethodAdapter_3;
    Arcadia_TypeDescriptorValue parameterTypes_4[1] = { _Arcadia_Engine_Input_MouseButtonEvent_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_4[1] = { 0 };
    methods[4].name = Arcadia_Names_getOrCreateName(thread, u8"handleMouseButtonEvent", sizeof(u8"handleMouseButtonEvent") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[4].name;
    methods[4].returnType = NULL;
    methods[4].numberOfParameters = 1;
    methods[4].parameterTypes = parameterTypes_4;
    methods[4].parameterQualifiers = parameterQualifiers_4;
    methods[4].isVirtual = Arcadia_BooleanValue_True;
    methods[4].invoke = &boxedMethodAdapter_4;
    Arcadia_TypeDescriptorValue parameterTypes_5[1] = { _Arcadia_Engine_Input_MousePointerEvent_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_5[1] = { 0 };
    methods[5].name = Arcadia_Names_getOrCreateName(thread, u8"handleMousePointerEvent", sizeof(u8"handleMousePointerEvent") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[5].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[5].name;
    methods[5].returnType = NULL;
    methods[5].numberOfParameters = 1;
    methods[5].parameterTypes = parameterTypes_5;
    methods[5].parameterQualifiers = parameterQualifiers_5;
    methods[5].isVirtual = Arcadia_BooleanValue_True;
    methods[5].invoke = &boxedMethodAdapter_5;
    methods[6].name = Arcadia_Names_getOrCreateName(thread, u8"enter", sizeof(u8"enter") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[6].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[6].name;
    methods[6].returnType = NULL;
    methods[6].numberOfParameters = 0;
    methods[6].isVirtual = Arcadia_BooleanValue_True;
    methods[6].invoke = &boxedMethodAdapter_6;
    methods[7].name = Arcadia_Names_getOrCreateName(thread, u8"suspend", sizeof(u8"suspend") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[7].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[7].name;
    methods[7].returnType = NULL;
    methods[7].numberOfParameters = 0;
    methods[7].isVirtual = Arcadia_BooleanValue_True;
    methods[7].invoke = &boxedMethodAdapter_7;
    methods[8].name = Arcadia_Names_getOrCreateName(thread, u8"resume", sizeof(u8"resume") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[8].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[8].name;
    methods[8].returnType = NULL;
    methods[8].numberOfParameters = 0;
    methods[8].isVirtual = Arcadia_BooleanValue_True;
    methods[8].invoke = &boxedMethodAdapter_8;
    methods[9].name = Arcadia_Names_getOrCreateName(thread, u8"leave", sizeof(u8"leave") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[9].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[9].name;
    methods[9].returnType = NULL;
    methods[9].numberOfParameters = 0;
    methods[9].isVirtual = Arcadia_BooleanValue_True;
    methods[9].invoke = &boxedMethodAdapter_9;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 3, methods, 10);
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

Arcadia_defineObjectType(u8"Arcadia.Engine.Scene", Arcadia_Engine_Scene,
                         u8"Arcadia.Object", Arcadia_Object,
                         &typeOperations);
