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
#include "Arcadia/Engine/Visuals/BackendContext.h"
#include "Arcadia/Engine/BackendContext.h"
#include "Arcadia/Engine/Visuals/BlendFunction.h"
#include "Arcadia/Engine/Visuals/ColorSource.h"
#include "Arcadia/Engine/Visuals/Resources/ConstantBufferResource.h"
#include "Arcadia/Engine/Visuals/DepthCompareFunction.h"
#include "Arcadia/Engine/Visuals/Resources/EnterPassResource.h"
#include "Arcadia/Engine/Visuals/Resources/FrameBufferResource.h"
#include "Arcadia/Engine/Visuals/Icon.h"
#include "Arcadia/Engine/Visuals/Resources/MaterialResource.h"
#include "Arcadia/Engine/Visuals/Resources/ModelResource.h"
#include "Arcadia/Engine/Visuals/Resources/ProgramResource.h"
#include "Arcadia/Engine/Visuals/Resources/TextureResource.h"
#include "Arcadia/Engine/Visuals/Resources/VertexBufferResource.h"
#include "Arcadia/Engine/Visuals/Window.h"
#include "Arcadia/Engine/Visuals/createVisualsWindowsList.h"
#include "Arcadia/Collections/Include.h"
#include "Arcadia/Media/Include.h"
#include "Arcadia/VPL/Include.h"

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

static void
Arcadia_Engine_Visuals_BackendContext_construct
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    Arcadia_Value args[1];
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_createVisualsWindowsList(thread)));
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 5, pdlGet(thread, base, 0));
  pdlPut(thread, base, 1, pdlGet(thread, base, 4));
  pdlPut(thread, base, 2, pdlGet(thread, base, 5));
  { Arcadia_Value receiver = pdlGet(thread, base, 1);
    if (Arcadia_Value_isInstanceOf(thread, &receiver, _Arcadia_Engine_Visuals_BackendContext_getType(thread))) {
      ((Arcadia_Engine_Visuals_BackendContext*)Arcadia_Value_getObjectReferenceValue(&receiver))->windows = (Arcadia_List*)pdlAsObjectReference(thread, pdlGet(thread, base, 2), _Arcadia_List_getType(thread));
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

Arcadia_Engine_Visuals_Icon*
Arcadia_Engine_Visuals_BackendContext_createIcon
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self,
    Arcadia_Media_PixelBuffer* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createIcon) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Media_PixelBuffer_getType(thread)));
  Arcadia_Engine_Visuals_Icon* result = dispatch->createIcon(thread, (Arcadia_Engine_Visuals_BackendContext*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_Window*
Arcadia_Engine_Visuals_BackendContext_createWindow
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createWindow) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_Window* result = dispatch->createWindow(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_List*
Arcadia_Engine_Visuals_BackendContext_getDisplayDevices
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getDisplayDevices) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_List* result = dispatch->getDisplayDevices(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_ConstantBufferResource*
Arcadia_Engine_Visuals_BackendContext_createConstantBufferResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createConstantBufferResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_ConstantBufferResource* result = dispatch->createConstantBufferResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_FrameBufferResource*
Arcadia_Engine_Visuals_BackendContext_createFrameBufferResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createFrameBufferResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_FrameBufferResource* result = dispatch->createFrameBufferResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_EnterPassResource*
Arcadia_Engine_Visuals_BackendContext_createEnterPassResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createEnterPassResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_EnterPassResource* result = dispatch->createEnterPassResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_MaterialResource*
Arcadia_Engine_Visuals_BackendContext_createMaterialResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self,
    Arcadia_BooleanValue p0,
    Arcadia_Engine_Visuals_BlendFunction p1,
    Arcadia_Engine_Visuals_BlendFunction p2,
    Arcadia_BooleanValue p3,
    Arcadia_BooleanValue p4,
    Arcadia_Engine_Visuals_DepthCompareFunction p5,
    Arcadia_Engine_Visuals_ColorSource p6,
    Arcadia_Engine_Visuals_TextureResource* p7,
    Arcadia_Engine_Visuals_ProgramResource* p8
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
  { Arcadia_Value value = pdlBoxObjectReference(p7); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p8); Arcadia_ValueStack_pushValue(thread, &value); }
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createMaterialResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p7 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p7, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  pdlRequire(thread, !p8 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p8, _Arcadia_Engine_Visuals_ProgramResource_getType(thread)));
  Arcadia_Engine_Visuals_MaterialResource* result = dispatch->createMaterialResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self, p0, p1, p2, p3, p4, p5, p6, p7, p8);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_ModelResource*
Arcadia_Engine_Visuals_BackendContext_createModelResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self,
    Arcadia_Engine_Visuals_ConstantBufferResource* p0,
    Arcadia_Engine_Visuals_VertexBufferResource* p1,
    Arcadia_Engine_Visuals_MaterialResource* p2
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
  { Arcadia_Value value = pdlBoxObjectReference(p1); Arcadia_ValueStack_pushValue(thread, &value); }
  { Arcadia_Value value = pdlBoxObjectReference(p2); Arcadia_ValueStack_pushValue(thread, &value); }
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createModelResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_ConstantBufferResource_getType(thread)));
  pdlRequire(thread, !p1 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p1, _Arcadia_Engine_Visuals_VertexBufferResource_getType(thread)));
  pdlRequire(thread, !p2 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p2, _Arcadia_Engine_Visuals_MaterialResource_getType(thread)));
  Arcadia_Engine_Visuals_ModelResource* result = dispatch->createModelResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self, p0, p1, p2);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_ProgramResource*
Arcadia_Engine_Visuals_BackendContext_createProgramResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self,
    Arcadia_VPL_VerifiedModule* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createProgramResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_VPL_VerifiedModule_getType(thread)));
  Arcadia_Engine_Visuals_ProgramResource* result = dispatch->createProgramResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_TextureResource*
Arcadia_Engine_Visuals_BackendContext_createTextureResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createTextureResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_TextureResource* result = dispatch->createTextureResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_VertexBufferResource*
Arcadia_Engine_Visuals_BackendContext_createVertexBufferResource
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_BackendContextDispatch* dispatch = (Arcadia_Engine_Visuals_BackendContextDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createVertexBufferResource) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_VertexBufferResource* result = dispatch->createVertexBufferResource(thread, (Arcadia_Engine_Visuals_BackendContext*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Visuals_BackendContext);
  if (_numberOfArguments != 0) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->windows = (Arcadia_List*){0};
  Arcadia_Object_setType(thread, (Arcadia_Object*)self, _type);
  { Arcadia_Value args[1];
    Arcadia_Engine_Visuals_BackendContext_construct(thread, self);
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_Visuals_BackendContext);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContext* self
  )
{
  if (self->windows) Arcadia_Object_visit(thread, (Arcadia_Object*)self->windows);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_BackendContextDispatch* self
  )
{
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createIcon = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createWindow = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->getDisplayDevices = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createConstantBufferResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createFrameBufferResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createEnterPassResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createMaterialResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createModelResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createProgramResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createTextureResource = NULL;
  ((Arcadia_Engine_Visuals_BackendContextDispatch*)self)->createVertexBufferResource = NULL;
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
  return pdlBoxObjectReference(((Arcadia_Engine_Visuals_BackendContext*)object)->windows);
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
  ((Arcadia_Engine_Visuals_BackendContext*)object)->windows = (Arcadia_List*)(Arcadia_Value_isVoidValue(&value) ? NULL : Arcadia_Value_getObjectReferenceValue(&value));
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[12] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_FieldSpecification fields[1] = { 0 };
    Arcadia_MethodSpecification methods[11] = { 0 };
    fields[0].name = Arcadia_Names_getOrCreateName(thread, u8"windows", sizeof(u8"windows") - 1);
    lockStatus = Arcadia_Process_lockObject(process, fields[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = fields[0].name;
    fields[0].valueType = _Arcadia_List_getRegisteredType(thread);
    fields[0].offset = offsetof(Arcadia_Engine_Visuals_BackendContext, windows);
    fields[0].storageSize = sizeof(((Arcadia_Engine_Visuals_BackendContext*)0)->windows);
    fields[0].get = &fieldGet_0;
    fields[0].set = &fieldSet_0;
    Arcadia_TypeDescriptorValue parameterTypes_0[1] = { _Arcadia_Media_PixelBuffer_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_0[1] = { 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"createIcon", sizeof(u8"createIcon") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[0].name;
    methods[0].returnType = _Arcadia_Engine_Visuals_Icon_getRegisteredType(thread);
    methods[0].numberOfParameters = 1;
    methods[0].parameterTypes = parameterTypes_0;
    methods[0].parameterQualifiers = parameterQualifiers_0;
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"createWindow", sizeof(u8"createWindow") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[1].name;
    methods[1].returnType = _Arcadia_Engine_Visuals_Window_getRegisteredType(thread);
    methods[1].numberOfParameters = 0;
    methods[1].isVirtual = Arcadia_BooleanValue_True;
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"getDisplayDevices", sizeof(u8"getDisplayDevices") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[2].name;
    methods[2].returnType = _Arcadia_List_getRegisteredType(thread);
    methods[2].numberOfParameters = 0;
    methods[2].isVirtual = Arcadia_BooleanValue_True;
    methods[3].name = Arcadia_Names_getOrCreateName(thread, u8"createConstantBufferResource", sizeof(u8"createConstantBufferResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[3].name;
    methods[3].returnType = _Arcadia_Engine_Visuals_ConstantBufferResource_getRegisteredType(thread);
    methods[3].numberOfParameters = 0;
    methods[3].isVirtual = Arcadia_BooleanValue_True;
    methods[4].name = Arcadia_Names_getOrCreateName(thread, u8"createFrameBufferResource", sizeof(u8"createFrameBufferResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[4].name;
    methods[4].returnType = _Arcadia_Engine_Visuals_FrameBufferResource_getRegisteredType(thread);
    methods[4].numberOfParameters = 0;
    methods[4].isVirtual = Arcadia_BooleanValue_True;
    methods[5].name = Arcadia_Names_getOrCreateName(thread, u8"createEnterPassResource", sizeof(u8"createEnterPassResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[5].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[5].name;
    methods[5].returnType = _Arcadia_Engine_Visuals_EnterPassResource_getRegisteredType(thread);
    methods[5].numberOfParameters = 0;
    methods[5].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_6[9] = { _Arcadia_BooleanValue_getType(thread), _Arcadia_Engine_Visuals_BlendFunction_getType(thread), _Arcadia_Engine_Visuals_BlendFunction_getType(thread), _Arcadia_BooleanValue_getType(thread), _Arcadia_BooleanValue_getType(thread), _Arcadia_Engine_Visuals_DepthCompareFunction_getType(thread), _Arcadia_Engine_Visuals_ColorSource_getType(thread), _Arcadia_Engine_Visuals_TextureResource_getRegisteredType(thread), _Arcadia_Engine_Visuals_ProgramResource_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_6[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    methods[6].name = Arcadia_Names_getOrCreateName(thread, u8"createMaterialResource", sizeof(u8"createMaterialResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[6].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[6].name;
    methods[6].returnType = _Arcadia_Engine_Visuals_MaterialResource_getRegisteredType(thread);
    methods[6].numberOfParameters = 9;
    methods[6].parameterTypes = parameterTypes_6;
    methods[6].parameterQualifiers = parameterQualifiers_6;
    methods[6].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_7[3] = { _Arcadia_Engine_Visuals_ConstantBufferResource_getRegisteredType(thread), _Arcadia_Engine_Visuals_VertexBufferResource_getRegisteredType(thread), _Arcadia_Engine_Visuals_MaterialResource_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_7[3] = { 0, 0, 0 };
    methods[7].name = Arcadia_Names_getOrCreateName(thread, u8"createModelResource", sizeof(u8"createModelResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[7].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[7].name;
    methods[7].returnType = _Arcadia_Engine_Visuals_ModelResource_getRegisteredType(thread);
    methods[7].numberOfParameters = 3;
    methods[7].parameterTypes = parameterTypes_7;
    methods[7].parameterQualifiers = parameterQualifiers_7;
    methods[7].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_8[1] = { _Arcadia_VPL_VerifiedModule_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_8[1] = { 0 };
    methods[8].name = Arcadia_Names_getOrCreateName(thread, u8"createProgramResource", sizeof(u8"createProgramResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[8].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[8].name;
    methods[8].returnType = _Arcadia_Engine_Visuals_ProgramResource_getRegisteredType(thread);
    methods[8].numberOfParameters = 1;
    methods[8].parameterTypes = parameterTypes_8;
    methods[8].parameterQualifiers = parameterQualifiers_8;
    methods[8].isVirtual = Arcadia_BooleanValue_True;
    methods[9].name = Arcadia_Names_getOrCreateName(thread, u8"createTextureResource", sizeof(u8"createTextureResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[9].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[9].name;
    methods[9].returnType = _Arcadia_Engine_Visuals_TextureResource_getRegisteredType(thread);
    methods[9].numberOfParameters = 0;
    methods[9].isVirtual = Arcadia_BooleanValue_True;
    methods[10].name = Arcadia_Names_getOrCreateName(thread, u8"createVertexBufferResource", sizeof(u8"createVertexBufferResource") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[10].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[10].name;
    methods[10].returnType = _Arcadia_Engine_Visuals_VertexBufferResource_getRegisteredType(thread);
    methods[10].numberOfParameters = 0;
    methods[10].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, fields, 1, methods, 11);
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

Arcadia_defineObjectType(u8"Arcadia.Engine.Visuals.BackendContext", Arcadia_Engine_Visuals_BackendContext,
                         u8"Arcadia.Engine.BackendContext", Arcadia_Engine_BackendContext,
                         &typeOperations);
