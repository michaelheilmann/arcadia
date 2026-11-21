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
#include "Arcadia/ADL/Definitions/UI/NumericInputDefinition.h"
#include <math.h>

static void
constructImpl(Arcadia_Thread* thread, Arcadia_ADL_UI_NumericInputDefinition* self)
{
  Arcadia_EnterConstructor(Arcadia_ADL_UI_NumericInputDefinition);
  if (_numberOfArguments != 13) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Value definitions = Arcadia_ValueStack_getValue(thread, 13);
  Arcadia_Value name = Arcadia_ValueStack_getValue(thread, 12);
  Arcadia_ValueStack_pushValue(thread, &definitions);
  Arcadia_ValueStack_pushValue(thread, &name);
  Arcadia_ValueStack_pushNatural8Value(thread, 2);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->left = Arcadia_ValueStack_getInteger32Value(thread, 11);
  self->bottom = Arcadia_ValueStack_getInteger32Value(thread, 10);
  self->width = Arcadia_ValueStack_getNatural32Value(thread, 9);
  self->height = Arcadia_ValueStack_getNatural32Value(thread, 8);
  self->value = Arcadia_ValueStack_getValue(thread, 7);
  self->minimum = Arcadia_ValueStack_getValue(thread, 6);
  self->maximum = Arcadia_ValueStack_getValue(thread, 5);
  self->step = Arcadia_ValueStack_getValue(thread, 4);
  self->precision = Arcadia_ValueStack_getValue(thread, 3);
  self->enabled = Arcadia_ValueStack_getBooleanValue(thread, 2);
  self->readOnly = Arcadia_ValueStack_getBooleanValue(thread, 1);
  Arcadia_BooleanValue valid = false;
  if (Arcadia_Value_isInteger64Value(&self->value)) {
    Arcadia_Integer64Value v = Arcadia_Value_getInteger64Value(&self->value);
    valid = Arcadia_Value_isVoidValue(&self->precision) &&
      (Arcadia_Value_isVoidValue(&self->minimum) || (Arcadia_Value_isInteger64Value(&self->minimum) && v >= Arcadia_Value_getInteger64Value(&self->minimum))) &&
      (Arcadia_Value_isVoidValue(&self->maximum) || (Arcadia_Value_isInteger64Value(&self->maximum) && v <= Arcadia_Value_getInteger64Value(&self->maximum))) &&
      (Arcadia_Value_isVoidValue(&self->step) || (Arcadia_Value_isInteger64Value(&self->step) && Arcadia_Value_getInteger64Value(&self->step) > 0));
  } else if (Arcadia_Value_isReal64Value(&self->value)) {
    Arcadia_Real64Value v = Arcadia_Value_getReal64Value(&self->value);
    valid = isfinite(v) &&
      (Arcadia_Value_isVoidValue(&self->precision) || Arcadia_Value_isNatural32Value(&self->precision)) &&
      (Arcadia_Value_isVoidValue(&self->minimum) || (Arcadia_Value_isReal64Value(&self->minimum) && isfinite(Arcadia_Value_getReal64Value(&self->minimum)) && v >= Arcadia_Value_getReal64Value(&self->minimum))) &&
      (Arcadia_Value_isVoidValue(&self->maximum) || (Arcadia_Value_isReal64Value(&self->maximum) && isfinite(Arcadia_Value_getReal64Value(&self->maximum)) && v <= Arcadia_Value_getReal64Value(&self->maximum))) &&
      (Arcadia_Value_isVoidValue(&self->step) || (Arcadia_Value_isReal64Value(&self->step) && isfinite(Arcadia_Value_getReal64Value(&self->step)) && Arcadia_Value_getReal64Value(&self->step) > 0));
  }
  if (!valid) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_LeaveConstructor(Arcadia_ADL_UI_NumericInputDefinition);
}


static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,

};

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
};

Arcadia_defineObjectType(u8"Arcadia.ADL.UI.NumericInputDefinition", Arcadia_ADL_UI_NumericInputDefinition, u8"Arcadia.ADL.Definition", Arcadia_ADL_Definition, &typeOperations);

Arcadia_ADL_UI_NumericInputDefinition*
Arcadia_ADL_UI_NumericInputDefinition_create(Arcadia_Thread* thread, Arcadia_ADL_Definitions* definitions, Arcadia_String* name,
    Arcadia_Integer32Value left,
    Arcadia_Integer32Value bottom,
    Arcadia_Natural32Value width,
    Arcadia_Natural32Value height,
    Arcadia_Value value,
    Arcadia_Value minimum,
    Arcadia_Value maximum,
    Arcadia_Value step,
    Arcadia_Value precision,
    Arcadia_BooleanValue enabled,
    Arcadia_BooleanValue readOnly)
{
  _Arcadia_BeginCreate(Arcadia_ADL_UI_NumericInputDefinition);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definitions);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)name);
  Arcadia_ValueStack_pushInteger32Value(thread, left);
  Arcadia_ValueStack_pushInteger32Value(thread, bottom);
  Arcadia_ValueStack_pushNatural32Value(thread, width);
  Arcadia_ValueStack_pushNatural32Value(thread, height);
  Arcadia_ValueStack_pushValue(thread, &value);
  Arcadia_ValueStack_pushValue(thread, &minimum);
  Arcadia_ValueStack_pushValue(thread, &maximum);
  Arcadia_ValueStack_pushValue(thread, &step);
  Arcadia_ValueStack_pushValue(thread, &precision);
  Arcadia_ValueStack_pushBooleanValue(thread, enabled);
  Arcadia_ValueStack_pushBooleanValue(thread, readOnly);
  Arcadia_ValueStack_pushNatural8Value(thread, 13);
  _Arcadia_EndCreate(Arcadia_ADL_UI_NumericInputDefinition);
}
