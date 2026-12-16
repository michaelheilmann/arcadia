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
#include "Arcadia/Engine/Visuals/NodeFactory.h"
#include "Arcadia/ADL/Include.h"
#include "Arcadia/Engine/NodeFactory.h"
#include "Arcadia/Engine/Visuals/BackendContext.h"
#include "Arcadia/Engine/Visuals/Nodes/CameraNode.h"
#include "Arcadia/Engine/Visuals/Nodes/EnterPassNode.h"
#include "Arcadia/Engine/Visuals/Nodes/FrameBufferNode.h"
#include "Arcadia/Engine/Visuals/Nodes/MaterialNode.h"
#include "Arcadia/Engine/Visuals/Nodes/MeshNode.h"
#include "Arcadia/Engine/Visuals/Nodes/ModelNode.h"
#include "Arcadia/Engine/Visuals/Nodes/PixelBufferNode.h"
#include "Arcadia/Engine/Visuals/Nodes/TextureNode.h"
#include "Arcadia/Engine/Visuals/Nodes/ViewportNode.h"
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
Arcadia_Engine_Visuals_NodeFactory_construct
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self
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

static Arcadia_Engine_Visuals_CameraNode*
Arcadia_Engine_Visuals_NodeFactory_createCameraNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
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
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  extern Arcadia_Engine_Visuals_CameraNode* Arcadia_Engine_Visuals_NodeFactory_createCameraNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createCameraNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_CameraNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_CameraNode_getType(thread)));
  Arcadia_Engine_Visuals_CameraNode* result = (Arcadia_Engine_Visuals_CameraNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_CameraNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_CameraNode*
Arcadia_Engine_Visuals_NodeFactory_createCameraNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createCameraNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_CameraNode* result = dispatch->createCameraNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_FrameBufferNode*
Arcadia_Engine_Visuals_NodeFactory_createFrameBufferNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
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
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  extern Arcadia_Engine_Visuals_FrameBufferNode* Arcadia_Engine_Visuals_NodeFactory_createFrameBufferNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createFrameBufferNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_FrameBufferNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_FrameBufferNode_getType(thread)));
  Arcadia_Engine_Visuals_FrameBufferNode* result = (Arcadia_Engine_Visuals_FrameBufferNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_FrameBufferNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_FrameBufferNode*
Arcadia_Engine_Visuals_NodeFactory_createFrameBufferNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createFrameBufferNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_FrameBufferNode* result = dispatch->createFrameBufferNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_EnterPassNode*
Arcadia_Engine_Visuals_NodeFactory_createEnterPassNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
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
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  extern Arcadia_Engine_Visuals_EnterPassNode* Arcadia_Engine_Visuals_NodeFactory_createEnterPassNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createEnterPassNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_EnterPassNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_EnterPassNode_getType(thread)));
  Arcadia_Engine_Visuals_EnterPassNode* result = (Arcadia_Engine_Visuals_EnterPassNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_EnterPassNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_EnterPassNode*
Arcadia_Engine_Visuals_NodeFactory_createEnterPassNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createEnterPassNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_EnterPassNode* result = dispatch->createEnterPassNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_MaterialNode*
Arcadia_Engine_Visuals_NodeFactory_createMaterialNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_MaterialDefinition* p1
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
  pdlPut(thread, base, 6, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  (void)((Arcadia_ADL_MaterialDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_MaterialDefinition_getType(thread)));
  extern Arcadia_Engine_Visuals_MaterialNode* Arcadia_Engine_Visuals_NodeFactory_createMaterialNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0, Arcadia_ADL_MaterialDefinition* p1);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createMaterialNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)), (Arcadia_ADL_MaterialDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_MaterialDefinition_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_MaterialNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_MaterialNode_getType(thread)));
  Arcadia_Engine_Visuals_MaterialNode* result = (Arcadia_Engine_Visuals_MaterialNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_MaterialNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_MaterialNode*
Arcadia_Engine_Visuals_NodeFactory_createMaterialNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_MaterialDefinition* p1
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createMaterialNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  pdlRequire(thread, !p1 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p1, _Arcadia_ADL_MaterialDefinition_getType(thread)));
  Arcadia_Engine_Visuals_MaterialNode* result = dispatch->createMaterialNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0, p1);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_MeshNode*
Arcadia_Engine_Visuals_NodeFactory_createMeshNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_Media_Geometry* p1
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
  pdlPut(thread, base, 6, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  (void)((Arcadia_Media_Geometry*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_Media_Geometry_getType(thread)));
  extern Arcadia_Engine_Visuals_MeshNode* Arcadia_Engine_Visuals_NodeFactory_createMeshNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0, Arcadia_Media_Geometry* p1);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createMeshNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)), (Arcadia_Media_Geometry*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_Media_Geometry_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_MeshNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_MeshNode_getType(thread)));
  Arcadia_Engine_Visuals_MeshNode* result = (Arcadia_Engine_Visuals_MeshNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_MeshNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_MeshNode*
Arcadia_Engine_Visuals_NodeFactory_createMeshNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_Media_Geometry* p1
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createMeshNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  pdlRequire(thread, !p1 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p1, _Arcadia_Media_Geometry_getType(thread)));
  Arcadia_Engine_Visuals_MeshNode* result = dispatch->createMeshNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0, p1);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_ModelNode*
Arcadia_Engine_Visuals_NodeFactory_createModelNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_ModelDefinition* p1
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
  pdlPut(thread, base, 6, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  (void)((Arcadia_ADL_ModelDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_ModelDefinition_getType(thread)));
  extern Arcadia_Engine_Visuals_ModelNode* Arcadia_Engine_Visuals_NodeFactory_createModelNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0, Arcadia_ADL_ModelDefinition* p1);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createModelNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)), (Arcadia_ADL_ModelDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_ModelDefinition_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_ModelNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_ModelNode_getType(thread)));
  Arcadia_Engine_Visuals_ModelNode* result = (Arcadia_Engine_Visuals_ModelNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_ModelNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_ModelNode*
Arcadia_Engine_Visuals_NodeFactory_createModelNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_ModelDefinition* p1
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createModelNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  pdlRequire(thread, !p1 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p1, _Arcadia_ADL_ModelDefinition_getType(thread)));
  Arcadia_Engine_Visuals_ModelNode* result = dispatch->createModelNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0, p1);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_PixelBufferNode*
Arcadia_Engine_Visuals_NodeFactory_createPixelBufferNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_PixelBufferDefinition* p1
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
  pdlPut(thread, base, 6, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  (void)((Arcadia_ADL_PixelBufferDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_PixelBufferDefinition_getType(thread)));
  extern Arcadia_Engine_Visuals_PixelBufferNode* Arcadia_Engine_Visuals_NodeFactory_createPixelBufferNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0, Arcadia_ADL_PixelBufferDefinition* p1);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createPixelBufferNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)), (Arcadia_ADL_PixelBufferDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_PixelBufferDefinition_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_PixelBufferNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_PixelBufferNode_getType(thread)));
  Arcadia_Engine_Visuals_PixelBufferNode* result = (Arcadia_Engine_Visuals_PixelBufferNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_PixelBufferNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_PixelBufferNode*
Arcadia_Engine_Visuals_NodeFactory_createPixelBufferNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_PixelBufferDefinition* p1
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createPixelBufferNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  pdlRequire(thread, !p1 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p1, _Arcadia_ADL_PixelBufferDefinition_getType(thread)));
  Arcadia_Engine_Visuals_PixelBufferNode* result = dispatch->createPixelBufferNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0, p1);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_TextureNode*
Arcadia_Engine_Visuals_NodeFactory_createTextureNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_TextureDefinition* p1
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
  pdlPut(thread, base, 6, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  pdlPut(thread, base, 5, pdlBoxObjectReference(p1));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  (void)((Arcadia_ADL_TextureDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_TextureDefinition_getType(thread)));
  extern Arcadia_Engine_Visuals_TextureNode* Arcadia_Engine_Visuals_NodeFactory_createTextureNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0, Arcadia_ADL_TextureDefinition* p1);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createTextureNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)), (Arcadia_ADL_TextureDefinition*)pdlAsObjectReference(thread, pdlGet(thread, base, 5), _Arcadia_ADL_TextureDefinition_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_TextureNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_TextureNode_getType(thread)));
  Arcadia_Engine_Visuals_TextureNode* result = (Arcadia_Engine_Visuals_TextureNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_TextureNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_TextureNode*
Arcadia_Engine_Visuals_NodeFactory_createTextureNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0,
    Arcadia_ADL_TextureDefinition* p1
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createTextureNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  pdlRequire(thread, !p1 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p1, _Arcadia_ADL_TextureDefinition_getType(thread)));
  Arcadia_Engine_Visuals_TextureNode* result = dispatch->createTextureNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0, p1);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static Arcadia_Engine_Visuals_ViewportNode*
Arcadia_Engine_Visuals_NodeFactory_createViewportNode_impl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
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
  for (Arcadia_SizeValue i = 0; i < 6; ++i) Arcadia_ValueStack_pushVoidValue(thread, Arcadia_VoidValue_Void);
  pdlPut(thread, base, 5, pdlBoxObjectReference(self));
  pdlPut(thread, base, 4, pdlBoxObjectReference(p0));
  (void)((Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  extern Arcadia_Engine_Visuals_ViewportNode* Arcadia_Engine_Visuals_NodeFactory_createViewportNodeNative(Arcadia_Thread* thread, Arcadia_Engine_Visuals_NodeFactory* self, Arcadia_Engine_Visuals_BackendContext* p0);
  pdlPut(thread, base, 0, pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createViewportNodeNative(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, (Arcadia_Engine_Visuals_BackendContext*)pdlAsObjectReference(thread, pdlGet(thread, base, 4), _Arcadia_Engine_Visuals_BackendContext_getType(thread)))));
  goto pdlReturn;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread);
pdlReturn:;
  (void)((Arcadia_Engine_Visuals_ViewportNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_ViewportNode_getType(thread)));
  Arcadia_Engine_Visuals_ViewportNode* result = (Arcadia_Engine_Visuals_ViewportNode*)pdlAsObjectReference(thread, pdlGet(thread, base, 0), _Arcadia_Engine_Visuals_ViewportNode_getType(thread));
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread)-base);
  return result;
}

Arcadia_Engine_Visuals_ViewportNode*
Arcadia_Engine_Visuals_NodeFactory_createViewportNode
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self,
    Arcadia_Engine_Visuals_BackendContext* p0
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
  pdlRequire(thread, self && Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)self, _Arcadia_Engine_Visuals_NodeFactory_getType(thread)));
  Arcadia_Engine_Visuals_NodeFactoryDispatch* dispatch = (Arcadia_Engine_Visuals_NodeFactoryDispatch*)Arcadia_ObjectType_getDispatch(Arcadia_Object_getType(thread, (Arcadia_Object*)self));
  if (!dispatch->createViewportNode) { Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationInvalid); Arcadia_Thread_jump(thread); }
  pdlRequire(thread, !p0 || Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)p0, _Arcadia_Engine_Visuals_BackendContext_getType(thread)));
  Arcadia_Engine_Visuals_ViewportNode* result = dispatch->createViewportNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)self, p0);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self
  )
{
  Arcadia_EnterConstructor(Arcadia_Engine_Visuals_NodeFactory);
  if (_numberOfArguments != 0) { Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid); Arcadia_Thread_jump(thread); }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  Arcadia_Object_setType(thread, (Arcadia_Object*)self, _type);
  { Arcadia_Value args[1];
    Arcadia_Engine_Visuals_NodeFactory_construct(thread, self);
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_Visuals_NodeFactory);
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactory* self
  )
{
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_Visuals_NodeFactoryDispatch* self
  )
{
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createCameraNode = Arcadia_Engine_Visuals_NodeFactory_createCameraNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createFrameBufferNode = Arcadia_Engine_Visuals_NodeFactory_createFrameBufferNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createEnterPassNode = Arcadia_Engine_Visuals_NodeFactory_createEnterPassNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createMaterialNode = Arcadia_Engine_Visuals_NodeFactory_createMaterialNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createMeshNode = Arcadia_Engine_Visuals_NodeFactory_createMeshNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createModelNode = Arcadia_Engine_Visuals_NodeFactory_createModelNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createPixelBufferNode = Arcadia_Engine_Visuals_NodeFactory_createPixelBufferNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createTextureNode = Arcadia_Engine_Visuals_NodeFactory_createTextureNode_impl;
  ((Arcadia_Engine_Visuals_NodeFactoryDispatch*)self)->createViewportNode = Arcadia_Engine_Visuals_NodeFactory_createViewportNode_impl;
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)initializeDispatchImpl,
};

static Arcadia_Value
boxedMethodAdapter_0
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createCameraNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]))));
}

static Arcadia_Value
boxedMethodAdapter_1
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createFrameBufferNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]))));
}

static Arcadia_Value
boxedMethodAdapter_2
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createEnterPassNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]))));
}

static Arcadia_Value
boxedMethodAdapter_3
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createMaterialNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])), (Arcadia_ADL_MaterialDefinition*)(Arcadia_Value_isVoidValue(&args[1]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[1]))));
}

static Arcadia_Value
boxedMethodAdapter_4
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createMeshNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])), (Arcadia_Media_Geometry*)(Arcadia_Value_isVoidValue(&args[1]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[1]))));
}

static Arcadia_Value
boxedMethodAdapter_5
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createModelNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])), (Arcadia_ADL_ModelDefinition*)(Arcadia_Value_isVoidValue(&args[1]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[1]))));
}

static Arcadia_Value
boxedMethodAdapter_6
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createPixelBufferNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])), (Arcadia_ADL_PixelBufferDefinition*)(Arcadia_Value_isVoidValue(&args[1]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[1]))));
}

static Arcadia_Value
boxedMethodAdapter_7
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createTextureNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0])), (Arcadia_ADL_TextureDefinition*)(Arcadia_Value_isVoidValue(&args[1]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[1]))));
}

static Arcadia_Value
boxedMethodAdapter_8
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Value const* args
  )
{
  return pdlBoxObjectReference(Arcadia_Engine_Visuals_NodeFactory_createViewportNode(thread, (Arcadia_Engine_Visuals_NodeFactory*)object, (Arcadia_Engine_Visuals_BackendContext*)(Arcadia_Value_isVoidValue(&args[0]) ? NULL : Arcadia_Value_getObjectReferenceValue(&args[0]))));
}

static void
publishMembersImpl
  (
    Arcadia_Thread* thread,
    Arcadia_TypeDescriptorValue owner
  )
{
  Arcadia_Name* volatile lockedNames[9] = { 0 };
  volatile Arcadia_SizeValue lockedCount = 0;
  Arcadia_Process* process = Arcadia_Thread_getProcess(thread);
  Arcadia_JumpTarget jumpTarget;
  Arcadia_Thread_pushJumpTarget(thread, &jumpTarget);
  if (Arcadia_JumpTarget_save(&jumpTarget)) {
    Arcadia_Status lockStatus;
    Arcadia_MethodSpecification methods[9] = { 0 };
    Arcadia_TypeDescriptorValue parameterTypes_0[1] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_0[1] = { 0 };
    methods[0].name = Arcadia_Names_getOrCreateName(thread, u8"createCameraNode", sizeof(u8"createCameraNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[0].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[0].name;
    methods[0].returnType = _Arcadia_Engine_Visuals_CameraNode_getRegisteredType(thread);
    methods[0].numberOfParameters = 1;
    methods[0].parameterTypes = parameterTypes_0;
    methods[0].parameterQualifiers = parameterQualifiers_0;
    methods[0].isVirtual = Arcadia_BooleanValue_True;
    methods[0].invoke = &boxedMethodAdapter_0;
    Arcadia_TypeDescriptorValue parameterTypes_1[1] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_1[1] = { 0 };
    methods[1].name = Arcadia_Names_getOrCreateName(thread, u8"createFrameBufferNode", sizeof(u8"createFrameBufferNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[1].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[1].name;
    methods[1].returnType = _Arcadia_Engine_Visuals_FrameBufferNode_getRegisteredType(thread);
    methods[1].numberOfParameters = 1;
    methods[1].parameterTypes = parameterTypes_1;
    methods[1].parameterQualifiers = parameterQualifiers_1;
    methods[1].isVirtual = Arcadia_BooleanValue_True;
    methods[1].invoke = &boxedMethodAdapter_1;
    Arcadia_TypeDescriptorValue parameterTypes_2[1] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_2[1] = { 0 };
    methods[2].name = Arcadia_Names_getOrCreateName(thread, u8"createEnterPassNode", sizeof(u8"createEnterPassNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[2].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[2].name;
    methods[2].returnType = _Arcadia_Engine_Visuals_EnterPassNode_getRegisteredType(thread);
    methods[2].numberOfParameters = 1;
    methods[2].parameterTypes = parameterTypes_2;
    methods[2].parameterQualifiers = parameterQualifiers_2;
    methods[2].isVirtual = Arcadia_BooleanValue_True;
    methods[2].invoke = &boxedMethodAdapter_2;
    Arcadia_TypeDescriptorValue parameterTypes_3[2] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread), _Arcadia_ADL_MaterialDefinition_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_3[2] = { 0, 0 };
    methods[3].name = Arcadia_Names_getOrCreateName(thread, u8"createMaterialNode", sizeof(u8"createMaterialNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[3].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[3].name;
    methods[3].returnType = _Arcadia_Engine_Visuals_MaterialNode_getRegisteredType(thread);
    methods[3].numberOfParameters = 2;
    methods[3].parameterTypes = parameterTypes_3;
    methods[3].parameterQualifiers = parameterQualifiers_3;
    methods[3].isVirtual = Arcadia_BooleanValue_True;
    methods[3].invoke = &boxedMethodAdapter_3;
    Arcadia_TypeDescriptorValue parameterTypes_4[2] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread), _Arcadia_Media_Geometry_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_4[2] = { 0, 0 };
    methods[4].name = Arcadia_Names_getOrCreateName(thread, u8"createMeshNode", sizeof(u8"createMeshNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[4].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[4].name;
    methods[4].returnType = _Arcadia_Engine_Visuals_MeshNode_getRegisteredType(thread);
    methods[4].numberOfParameters = 2;
    methods[4].parameterTypes = parameterTypes_4;
    methods[4].parameterQualifiers = parameterQualifiers_4;
    methods[4].isVirtual = Arcadia_BooleanValue_True;
    methods[4].invoke = &boxedMethodAdapter_4;
    Arcadia_TypeDescriptorValue parameterTypes_5[2] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread), _Arcadia_ADL_ModelDefinition_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_5[2] = { 0, 0 };
    methods[5].name = Arcadia_Names_getOrCreateName(thread, u8"createModelNode", sizeof(u8"createModelNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[5].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[5].name;
    methods[5].returnType = _Arcadia_Engine_Visuals_ModelNode_getRegisteredType(thread);
    methods[5].numberOfParameters = 2;
    methods[5].parameterTypes = parameterTypes_5;
    methods[5].parameterQualifiers = parameterQualifiers_5;
    methods[5].isVirtual = Arcadia_BooleanValue_True;
    methods[5].invoke = &boxedMethodAdapter_5;
    Arcadia_TypeDescriptorValue parameterTypes_6[2] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread), _Arcadia_ADL_PixelBufferDefinition_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_6[2] = { 0, 0 };
    methods[6].name = Arcadia_Names_getOrCreateName(thread, u8"createPixelBufferNode", sizeof(u8"createPixelBufferNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[6].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[6].name;
    methods[6].returnType = _Arcadia_Engine_Visuals_PixelBufferNode_getRegisteredType(thread);
    methods[6].numberOfParameters = 2;
    methods[6].parameterTypes = parameterTypes_6;
    methods[6].parameterQualifiers = parameterQualifiers_6;
    methods[6].isVirtual = Arcadia_BooleanValue_True;
    methods[6].invoke = &boxedMethodAdapter_6;
    Arcadia_TypeDescriptorValue parameterTypes_7[2] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread), _Arcadia_ADL_TextureDefinition_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_7[2] = { 0, 0 };
    methods[7].name = Arcadia_Names_getOrCreateName(thread, u8"createTextureNode", sizeof(u8"createTextureNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[7].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[7].name;
    methods[7].returnType = _Arcadia_Engine_Visuals_TextureNode_getRegisteredType(thread);
    methods[7].numberOfParameters = 2;
    methods[7].parameterTypes = parameterTypes_7;
    methods[7].parameterQualifiers = parameterQualifiers_7;
    methods[7].isVirtual = Arcadia_BooleanValue_True;
    methods[7].invoke = &boxedMethodAdapter_7;
    Arcadia_TypeDescriptorValue parameterTypes_8[1] = { _Arcadia_Engine_Visuals_BackendContext_getRegisteredType(thread) };
    Arcadia_Natural8Value parameterQualifiers_8[1] = { 0 };
    methods[8].name = Arcadia_Names_getOrCreateName(thread, u8"createViewportNode", sizeof(u8"createViewportNode") - 1);
    lockStatus = Arcadia_Process_lockObject(process, methods[8].name);
    if (lockStatus) {
      Arcadia_Thread_setStatus(thread, lockStatus);
      Arcadia_Thread_jump(thread);
    }
    lockedNames[lockedCount++] = methods[8].name;
    methods[8].returnType = _Arcadia_Engine_Visuals_ViewportNode_getRegisteredType(thread);
    methods[8].numberOfParameters = 1;
    methods[8].parameterTypes = parameterTypes_8;
    methods[8].parameterQualifiers = parameterQualifiers_8;
    methods[8].isVirtual = Arcadia_BooleanValue_True;
    methods[8].invoke = &boxedMethodAdapter_8;
    Arcadia_TypeDescriptor_publishMembers(thread, owner, NULL, 0, methods, 9);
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

Arcadia_defineObjectType(u8"Arcadia.Engine.Visuals.NodeFactory", Arcadia_Engine_Visuals_NodeFactory,
                         u8"Arcadia.Engine.NodeFactory", Arcadia_Engine_NodeFactory,
                         &typeOperations);

Arcadia_Engine_Visuals_NodeFactory*
Arcadia_Engine_Visuals_NodeFactory_create
  (
    Arcadia_Thread* thread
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
  Arcadia_SizeValue argumentsBase = Arcadia_ValueStack_getSize(thread);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_Engine_Visuals_NodeFactory* result = _Arcadia_EndCreate0(thread, _Arcadia_Engine_Visuals_NodeFactory_getType(thread), argumentsBase);
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  return result;
}
