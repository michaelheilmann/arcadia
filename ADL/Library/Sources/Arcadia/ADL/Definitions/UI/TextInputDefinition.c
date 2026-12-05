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

#define ARCADIA_ADL_PRIVATE (1)
#include "Arcadia/ADL/Definitions/UI/TextInputDefinition.h"

static void
constructImpl(Arcadia_Thread* thread, Arcadia_ADL_UI_TextInputDefinition* self)
{
  Arcadia_EnterConstructor(Arcadia_ADL_UI_TextInputDefinition);
  if (_numberOfArguments != 9) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Value definitions = Arcadia_ValueStack_getValue(thread, 9);
  Arcadia_Value name = Arcadia_ValueStack_getValue(thread, 8);
  Arcadia_ValueStack_pushValue(thread, &definitions);
  Arcadia_ValueStack_pushValue(thread, &name);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->left = Arcadia_ValueStack_getInteger32Value(thread, 7);
  self->bottom = Arcadia_ValueStack_getInteger32Value(thread, 6);
  self->width = Arcadia_ValueStack_getNatural32Value(thread, 5);
  self->height = Arcadia_ValueStack_getNatural32Value(thread, 4);
  self->text = (Arcadia_String*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 3, _Arcadia_String_getType(thread));
  self->enabled = Arcadia_ValueStack_getBooleanValue(thread, 2);
  self->readOnly = Arcadia_ValueStack_getBooleanValue(thread, 1);
  Arcadia_Natural8Value const* bytes = Arcadia_String_getBytes(thread, self->text);
  Arcadia_SizeValue n = Arcadia_String_getNumberOfBytes(thread, self->text);
  for (Arcadia_SizeValue i = 0; i < n; ++i) {
    if (!bytes[i] || bytes[i] == 10 || bytes[i] == 13 ||
        (n - i >= 2 && bytes[i] == 0xc2 && bytes[i+1] == 0x85) ||
        (n - i >= 3 && bytes[i] == 0xe2 && bytes[i+1] == 0x80 && (bytes[i+2] == 0xa8 || bytes[i+2] == 0xa9))) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
      Arcadia_Thread_jump(thread);
    }
  }
  Arcadia_LeaveConstructor(Arcadia_ADL_UI_TextInputDefinition);
}

static void
visitImpl(Arcadia_Thread* thread, Arcadia_ADL_UI_TextInputDefinition* self)
{
  if (self->text) Arcadia_Object_visit(thread, (Arcadia_Object*)self->text);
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

Arcadia_defineObjectType(u8"Arcadia.ADL.UI.TextInputDefinition", Arcadia_ADL_UI_TextInputDefinition, u8"Arcadia.ADL.Definition", Arcadia_ADL_Definition, &typeOperations);

Arcadia_ADL_UI_TextInputDefinition*
Arcadia_ADL_UI_TextInputDefinition_create(Arcadia_Thread* thread, Arcadia_ADL_Definitions* definitions, Arcadia_String* name,
    Arcadia_Integer32Value left,
    Arcadia_Integer32Value bottom,
    Arcadia_Natural32Value width,
    Arcadia_Natural32Value height,
    Arcadia_String* text,
    Arcadia_BooleanValue enabled,
    Arcadia_BooleanValue readOnly)
{
  _Arcadia_BeginCreate(Arcadia_ADL_UI_TextInputDefinition);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definitions);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_ValueStack_pushInteger32Value(thread, left);
  Arcadia_ValueStack_pushInteger32Value(thread, bottom);
  Arcadia_ValueStack_pushNatural32Value(thread, width);
  Arcadia_ValueStack_pushNatural32Value(thread, height);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  Arcadia_ValueStack_pushBooleanValue(thread, enabled);
  Arcadia_ValueStack_pushBooleanValue(thread, readOnly);
  Arcadia_ValueStack_pushNatural8Value(thread, 9);
  _Arcadia_EndCreate(Arcadia_ADL_UI_TextInputDefinition);
}
