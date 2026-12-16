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
#include "Arcadia/Engine/Visuals/Resources/TextureResource.h"
#include "Arcadia/Engine/Visuals/BackendContext.h"
#include "Arcadia/Engine/Visuals/Resource.h"
#include "Arcadia/Engine/Visuals/TextureAddressMode.h"
#include "Arcadia/Engine/Visuals/TextureFilter.h"
#include "Arcadia/Media/Include.h"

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
Arcadia_Engine_Visuals_TextureResource_construct
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Engine_Visuals_BackendContext* p0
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
  for (Arcadia_SizeValue i = 0; i < 7; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  pdlPut(thread, base, 1, pdlGet(thread, base, 5));
  {
    Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
    { Arcadia_Value v = pdlGet(thread, base, 4); Arcadia_ValueStack_pushValue(thread, &v); }
    Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 0);
    Arcadia_Value receiver = pdlGet(thread, base, 1);
    pdlRequire(thread, Arcadia_Value_isObjectReferenceValue(&receiver) && Arcadia_Value_getObjectReferenceValue(&receiver) == (Arcadia_Object*)self);
    Arcadia_ValueStack_pushValue(thread, &args[0]);
    Arcadia_ValueStack_pushNatural8Value(thread, 1);
    Arcadia_TypeDescriptor_getOperations(_Arcadia_Engine_Visuals_Resource_getType(thread))->objectTypeOperations->construct(thread, (Arcadia_Object*)self);
    Arcadia_Object_setType(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread));
  pdlPut(thread, base, 0, receiver);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - argumentsBase);
  }
  pdlPut(thread, base, 6, pdlGet(thread, base, 0));
pdlReturn:;
  pdlPut(thread, base, 0, Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void));
  { Arcadia_Value v = pdlGet(thread, base, 0); pdlRequire(thread, Arcadia_Value_isVoidValue(&v)); }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return;
}

Arcadia_Engine_Visuals_TextureAddressMode
Arcadia_Engine_Visuals_TextureResource_getAddressModeU
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getAddressModeU) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_TextureAddressMode result = dispatch->getAddressModeU(thread, (Arcadia_Engine_Visuals_TextureResource*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_TextureAddressMode
Arcadia_Engine_Visuals_TextureResource_getAddressModeV
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getAddressModeV) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_TextureAddressMode result = dispatch->getAddressModeV(thread, (Arcadia_Engine_Visuals_TextureResource*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Integer32Value
Arcadia_Engine_Visuals_TextureResource_getHeight
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getHeight) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Integer32Value result = dispatch->getHeight(thread, (Arcadia_Engine_Visuals_TextureResource*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_TextureFilter
Arcadia_Engine_Visuals_TextureResource_getMagnificationFilter
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getMagnificationFilter) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_TextureFilter result = dispatch->getMagnificationFilter(thread, (Arcadia_Engine_Visuals_TextureResource*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Engine_Visuals_TextureFilter
Arcadia_Engine_Visuals_TextureResource_getMinificationFilter
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getMinificationFilter) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Engine_Visuals_TextureFilter result = dispatch->getMinificationFilter(thread, (Arcadia_Engine_Visuals_TextureResource*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

Arcadia_Integer32Value
Arcadia_Engine_Visuals_TextureResource_getWidth
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->getWidth) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_Integer32Value result = dispatch->getWidth(thread, (Arcadia_Engine_Visuals_TextureResource*)self);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

void
Arcadia_Engine_Visuals_TextureResource_setAddressModeU
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Engine_Visuals_TextureAddressMode p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setAddressModeU) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->setAddressModeU(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

void
Arcadia_Engine_Visuals_TextureResource_setAddressModeV
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Engine_Visuals_TextureAddressMode p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setAddressModeV) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->setAddressModeV(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

void
Arcadia_Engine_Visuals_TextureResource_setHeight
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Integer32Value p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setHeight) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->setHeight(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

void
Arcadia_Engine_Visuals_TextureResource_setMagnificationFilter
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Engine_Visuals_TextureFilter p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setMagnificationFilter) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->setMagnificationFilter(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

void
Arcadia_Engine_Visuals_TextureResource_setMinificationFilter
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Engine_Visuals_TextureFilter p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setMinificationFilter) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->setMinificationFilter(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

void
Arcadia_Engine_Visuals_TextureResource_setWidth
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
    Arcadia_Integer32Value p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setWidth) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  dispatch->setWidth(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

void
Arcadia_Engine_Visuals_TextureResource_setPixelBuffer
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self,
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_TextureResource_getType(thread)));
  Arcadia_Engine_Visuals_TextureResourceDispatch* dispatch = (Arcadia_Engine_Visuals_TextureResourceDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->setPixelBuffer) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Media_PixelBuffer_getType(thread)));
  dispatch->setPixelBuffer(thread, (Arcadia_Engine_Visuals_TextureResource*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return;
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Visuals_TextureResource);
  if (_numberOfArguments != 1) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  { Arcadia_Value args[2];
    args[0] = Arcadia_ValueStack_getValue(thread, 1);
    Arcadia_Engine_Visuals_TextureResource_construct(thread, self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, args[0], _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_Visuals_TextureResource);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResource* self
  )
{
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_TextureResourceDispatch* self
  )
{
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->getAddressModeU = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->getAddressModeV = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->getHeight = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->getMagnificationFilter = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->getMinificationFilter = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->getWidth = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setAddressModeU = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setAddressModeV = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setHeight = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setMagnificationFilter = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setMinificationFilter = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setWidth = NULL;
  ((Arcadia_Engine_Visuals_TextureResourceDispatch*)self)->setPixelBuffer = NULL;
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)initializeDispatchImpl,
};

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
    Arcadia_MethodSpecification methods[13] = { 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"getAddressModeU", sizeof(u8"getAddressModeU") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[0].name;
    methods[0].returnType = _Arcadia_Engine_Visuals_TextureAddressMode_getType(thread);
    methods[0].numberOfParameters = 0;
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"getAddressModeV", sizeof(u8"getAddressModeV") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[1].name;
    methods[1].returnType = _Arcadia_Engine_Visuals_TextureAddressMode_getType(thread);
    methods[1].numberOfParameters = 0;
    methods[1].isVirtual = Arcadia_BooleanValue_True;
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"getHeight", sizeof(u8"getHeight") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[2].name;
    methods[2].returnType = _Arcadia_Integer32Value_getType(thread);
    methods[2].numberOfParameters = 0;
    methods[2].isVirtual = Arcadia_BooleanValue_True;
    methods[3].name = Arcadia_Names_getOrCreateName(thread, u8"getMagnificationFilter", sizeof(u8"getMagnificationFilter") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[3].name;
    methods[3].returnType = _Arcadia_Engine_Visuals_TextureFilter_getType(thread);
    methods[3].numberOfParameters = 0;
    methods[3].isVirtual = Arcadia_BooleanValue_True;
    methods[4].name = Arcadia_Names_getOrCreateName(thread, u8"getMinificationFilter", sizeof(u8"getMinificationFilter") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[4].name;
    methods[4].returnType = _Arcadia_Engine_Visuals_TextureFilter_getType(thread);
    methods[4].numberOfParameters = 0;
    methods[4].isVirtual = Arcadia_BooleanValue_True;
    methods[5].name = Arcadia_Names_getOrCreateName(thread, u8"getWidth", sizeof(u8"getWidth") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[5].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[5].name;
    methods[5].returnType = _Arcadia_Integer32Value_getType(thread);
    methods[5].numberOfParameters = 0;
    methods[5].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_6[1] = { _Arcadia_Engine_Visuals_TextureAddressMode_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_6[1] = { 0 };
    methods[6].name = Arcadia_Names_getOrCreateName(thread, u8"setAddressModeU", sizeof(u8"setAddressModeU") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[6].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[6].name;
    methods[6].returnType = NULL;
    methods[6].numberOfParameters = 1;
    methods[6].parameterTypes = parameterTypes_6;
    methods[6].parameterQualifiers = parameterQualifiers_6;
    methods[6].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_7[1] = { _Arcadia_Engine_Visuals_TextureAddressMode_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_7[1] = { 0 };
    methods[7].name = Arcadia_Names_getOrCreateName(thread, u8"setAddressModeV", sizeof(u8"setAddressModeV") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[7].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[7].name;
    methods[7].returnType = NULL;
    methods[7].numberOfParameters = 1;
    methods[7].parameterTypes = parameterTypes_7;
    methods[7].parameterQualifiers = parameterQualifiers_7;
    methods[7].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_8[1] = { _Arcadia_Integer32Value_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_8[1] = { 0 };
    methods[8].name = Arcadia_Names_getOrCreateName(thread, u8"setHeight", sizeof(u8"setHeight") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[8].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[8].name;
    methods[8].returnType = NULL;
    methods[8].numberOfParameters = 1;
    methods[8].parameterTypes = parameterTypes_8;
    methods[8].parameterQualifiers = parameterQualifiers_8;
    methods[8].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_9[1] = { _Arcadia_Engine_Visuals_TextureFilter_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_9[1] = { 0 };
    methods[9].name = Arcadia_Names_getOrCreateName(thread, u8"setMagnificationFilter", sizeof(u8"setMagnificationFilter") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[9].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[9].name;
    methods[9].returnType = NULL;
    methods[9].numberOfParameters = 1;
    methods[9].parameterTypes = parameterTypes_9;
    methods[9].parameterQualifiers = parameterQualifiers_9;
    methods[9].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_10[1] = { _Arcadia_Engine_Visuals_TextureFilter_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_10[1] = { 0 };
    methods[10].name = Arcadia_Names_getOrCreateName(thread, u8"setMinificationFilter", sizeof(u8"setMinificationFilter") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[10].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[10].name;
    methods[10].returnType = NULL;
    methods[10].numberOfParameters = 1;
    methods[10].parameterTypes = parameterTypes_10;
    methods[10].parameterQualifiers = parameterQualifiers_10;
    methods[10].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_11[1] = { _Arcadia_Integer32Value_getType(thread) };
    Arcadia_Natural8Value parameterQualifiers_11[1] = { 0 };
    methods[11].name = Arcadia_Names_getOrCreateName(thread, u8"setWidth", sizeof(u8"setWidth") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[11].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[11].name;
    methods[11].returnType = NULL;
    methods[11].numberOfParameters = 1;
    methods[11].parameterTypes = parameterTypes_11;
    methods[11].parameterQualifiers = parameterQualifiers_11;
    methods[11].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptorValue parameterTypes_12[1] = { _Arcadia_Media_PixelBuffer_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_12[1] = { 0 };
    methods[12].name = Arcadia_Names_getOrCreateName(thread, u8"setPixelBuffer", sizeof(u8"setPixelBuffer") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[12].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[12].name;
    methods[12].returnType = NULL;
    methods[12].numberOfParameters = 1;
    methods[12].parameterTypes = parameterTypes_12;
    methods[12].parameterQualifiers = parameterQualifiers_12;
    methods[12].isVirtual = Arcadia_BooleanValue_True;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, methods, 13);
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

Arcadia_defineObjectType(u8"Arcadia.Engine.Visuals.TextureResource", Arcadia_Engine_Visuals_TextureResource,
                         u8"Arcadia.Engine.Visuals.Resource", Arcadia_Engine_Visuals_Resource,
                         &typeOperations);
