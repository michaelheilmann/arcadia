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

#define ARCADIA_ENGINE_UI_PRIVATE (1)
#include "Arcadia/Engine/UI/Nodes/TextInputNode.h"
#include "Arcadia/Engine/UI/Include.h"

static void
constructImpl(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  Arcadia_EnterConstructor(Arcadia_Engine_UI_TextInputNode);
  if (_numberOfArguments != 0) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->editor = NULL;
  self->changed = self->committed = self->cancelled = self->valueChanged = NULL;
  self->numeric = NULL;
  self->step = self->precision = Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
  self->enabled = true;
  self->readOnly = false;
  self->focused = false;
  self->shiftSides = 0;
  self->label = NULL;
  self->decorations = NULL;
  self->caretModel = NULL;
  self->backendContext = NULL;
  self->scrollX = 0.f;
  self->dragging = false;
  Arcadia_Engine_UI_WidgetNode_setInitialBounds(thread, (Arcadia_Engine_UI_WidgetNode*)self, 0, 0, 160, 32);
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    // The derived visitor is not yet active. Root each allocated member.
    self->editor = Arcadia_Engine_UI_TextEditState_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self->editor);
    self->changed = Arcadia_Signal_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self->changed);
    self->committed = Arcadia_Signal_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self->committed);
    self->cancelled = Arcadia_Signal_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self->cancelled);
    self->valueChanged = Arcadia_Signal_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self->valueChanged);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_LeaveConstructor(Arcadia_Engine_UI_TextInputNode);
}

static void
visitImpl(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  if (self->editor) {
    Arcadia_Object_visit(thread, (Arcadia_Object*)self->editor);
  }
  if (self->changed) Arcadia_Object_visit(thread, (Arcadia_Object*)self->changed);
  if (self->committed) Arcadia_Object_visit(thread, (Arcadia_Object*)self->committed);
  if (self->cancelled) Arcadia_Object_visit(thread, (Arcadia_Object*)self->cancelled);
  if (self->valueChanged) Arcadia_Object_visit(thread, (Arcadia_Object*)self->valueChanged);
  if (self->numeric) Arcadia_Object_visit(thread, (Arcadia_Object*)self->numeric);
  if (self->label) Arcadia_Object_visit(thread, (Arcadia_Object*)self->label);
  if (self->decorations) Arcadia_Object_visit(thread, (Arcadia_Object*)self->decorations);
  if (self->caretModel) Arcadia_Object_visit(thread, (Arcadia_Object*)self->caretModel);
  if (self->backendContext) Arcadia_Object_visit(thread, (Arcadia_Object*)self->backendContext);
}

static void
focusImpl(Arcadia_Thread* thread, Arcadia_Object* object)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  self->focused = self->enabled;
}

static void
blurImpl(Arcadia_Thread* thread, Arcadia_Object* object)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  self->focused = false;
  self->shiftSides = 0;
  self->dragging = false;
}

static Arcadia_BooleanValue
isFocusedImpl(Arcadia_Thread* thread, Arcadia_Object* object)
{
  return ((Arcadia_Engine_UI_TextInputNode*)object)->focused;
}

static Arcadia_BooleanValue
hitTestImpl(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Integer32Value x, Arcadia_Integer32Value y)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  Arcadia_Engine_UI_WidgetNode* widget = (Arcadia_Engine_UI_WidgetNode*)self;
  return self->enabled && x >= widget->left && y >= widget->bottom &&
         (Arcadia_Integer64Value)x < (Arcadia_Integer64Value)widget->left + widget->width &&
         (Arcadia_Integer64Value)y < (Arcadia_Integer64Value)widget->bottom + widget->height;
}

static void
emit(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_Signal* signal)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)signal);
    Arcadia_ValueStack_pushNatural8Value(thread, 0);
    Arcadia_Signal_emit(thread, signal, (Arcadia_Object*)self);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
}

// Snapshot the draft before operations that may normalize its representation.
// Emit only after the operation has updated both committed and draft state.
static void
acceptNumeric(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self,
    Arcadia_BooleanValue stepping, Arcadia_BooleanValue increase)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self);
    Arcadia_String* before = Arcadia_Engine_UI_TextEditState_getText(thread, self->editor);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)before);
    Arcadia_Engine_UI_NumericEditStateResult result = stepping
      ? Arcadia_Engine_UI_NumericEditState_step(thread, self->numeric, self->step, increase)
      : Arcadia_Engine_UI_NumericEditState_commit(thread, self->numeric);
    if (result != Arcadia_Engine_UI_NumericEditStateResult_Rejected &&
        (!stepping || result == Arcadia_Engine_UI_NumericEditStateResult_Changed)) {
      if (Arcadia_StringBuilder_compareTo(thread, self->editor->draft, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)before))) {
        emit(thread, self, self->changed);
      }
      if (result == Arcadia_Engine_UI_NumericEditStateResult_Changed) emit(thread, self, self->valueChanged);
      emit(thread, self, self->committed);
    }
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
}

static Arcadia_BooleanValue
keyImpl(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Engine_Input_KeyboardKeyEvent* event)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  if (!self->enabled || !self->focused) {
    return false;
  }
  Arcadia_Engine_Input_KeyboardKey key = Arcadia_Engine_Input_KeyboardKeyEvent_getKey(thread, event);
  Arcadia_BooleanValue pressed = Arcadia_Engine_Input_KeyboardKeyEvent_getAction(thread, event) == Arcadia_Engine_Input_KeyboardKeyAction_Pressed;
  if (key == Arcadia_Engine_Input_KeyboardKey_LeftShift || key == Arcadia_Engine_Input_KeyboardKey_RightShift) {
    Arcadia_Natural8Value side = key == Arcadia_Engine_Input_KeyboardKey_LeftShift ? 1 : 2;
    if (pressed) {
      self->shiftSides |= side;
    } else {
      self->shiftSides &= ~side;
    }
    return true;
  }
  Arcadia_BooleanValue extend = self->shiftSides != 0;
  switch (key) {
    case Arcadia_Engine_Input_KeyboardKey_Left:
      if (pressed) Arcadia_Engine_UI_TextEditState_moveLeft(thread, self->editor, extend);
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Right:
      if (pressed) Arcadia_Engine_UI_TextEditState_moveRight(thread, self->editor, extend);
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Home:
      if (pressed) Arcadia_Engine_UI_TextEditState_moveHome(thread, self->editor, extend);
      return true;
    case Arcadia_Engine_Input_KeyboardKey_End:
      if (pressed) Arcadia_Engine_UI_TextEditState_moveEnd(thread, self->editor, extend);
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Backspace:
      if (pressed && !self->readOnly && Arcadia_Engine_UI_TextEditState_backspace(thread, self->editor)) emit(thread, self, self->changed);
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Delete:
      if (pressed && !self->readOnly && Arcadia_Engine_UI_TextEditState_deleteForward(thread, self->editor)) emit(thread, self, self->changed);
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Up:
    case Arcadia_Engine_Input_KeyboardKey_Down:
      if (!self->numeric || Arcadia_Value_isVoidValue(&self->step)) return false;
      if (pressed && !self->readOnly) {
        acceptNumeric(thread, self, true, key == Arcadia_Engine_Input_KeyboardKey_Up);
      }
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Return:
      if (pressed && !self->readOnly) {
        if (self->numeric) acceptNumeric(thread, self, false, false);
        else {
          Arcadia_Engine_UI_TextEditState_commit(thread, self->editor);
          emit(thread, self, self->committed);
        }
      }
      return true;
    case Arcadia_Engine_Input_KeyboardKey_Escape:
      if (pressed && !self->readOnly) {
        Arcadia_BooleanValue changed = self->numeric
          ? Arcadia_Engine_UI_NumericEditState_cancel(thread, self->numeric)
          : Arcadia_Engine_UI_TextEditState_cancel(thread, self->editor);
        if (changed) emit(thread, self, self->changed);
        emit(thread, self, self->cancelled);
      }
      return true;
    default:
      return false;
  }
}

// A focused editor owns committed text events even when the draft cannot
// change (read-only, identical replacement, or prohibited line separator).
static Arcadia_BooleanValue
textInputImpl(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Engine_Input_TextInputEvent* event)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  if (!self->enabled || !self->focused) return false;
  if (self->readOnly) return true;
  Arcadia_String* text = Arcadia_Engine_Input_TextInputEvent_getText(thread, event);
  Arcadia_Natural8Value const* bytes = Arcadia_String_getBytes(thread, text);
  Arcadia_SizeValue n = Arcadia_String_getNumberOfBytes(thread, text);
  for (Arcadia_SizeValue i = 0; i < n; ++i) {
    if (!bytes[i] || bytes[i] == 10 || bytes[i] == 13 ||
        (n - i >= 2 && bytes[i] == 0xc2 && bytes[i+1] == 0x85) ||
        (n - i >= 3 && bytes[i] == 0xe2 && bytes[i+1] == 0x80 &&
         (bytes[i+2] == 0xa8 || bytes[i+2] == 0xa9))) return true;
  }
  Arcadia_Engine_UI_TextInputNode_insertText(thread, self, text);
  return true;
}

static void
initTextInput(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputDispatch* self)
{
  self->handleTextInputEvent = &textInputImpl;
}

static void
initFocus(Arcadia_Thread* thread, Arcadia_Engine_UI_FocusableDispatch* self)
{
  self->focus = &focusImpl;
  self->blur = &blurImpl;
  self->isFocused = &isFocusedImpl;
}

static void
initHit(Arcadia_Thread* thread, Arcadia_Engine_UI_HitTestableDispatch* self)
{
  self->hitTest = &hitTestImpl;
}

static void
initKeyboard(Arcadia_Thread* thread, Arcadia_Engine_UI_KeyboardInputDispatch* self)
{
  self->handleKeyboardKeyEvent = &keyImpl;
}


/* The label owns the atlas and model. The input supplies its own clipped
 * single-line geometry, with a pen independent of the clipping rectangle. */
static void
syncLabel(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    if (!self->label || Arcadia_StringBuilder_compareTo(thread, self->editor->draft,
        Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)self->label->text)) != 0) {
      Arcadia_String* text = Arcadia_Engine_UI_TextEditState_getText(thread, self->editor);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
      if (!self->label) {
        Arcadia_String* left = Arcadia_String_createFromCxxString(thread, "Left");
        Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)left);
        Arcadia_String* center = Arcadia_String_createFromCxxString(thread, "Center");
        Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)center);
        self->label = Arcadia_Engine_UI_LabelNode_create(thread, self->backendContext, text,
          0, 0, 160, 32, left, center, 255, 255, 255, 255);
      } else {
        Arcadia_Engine_UI_LabelNode_setText(thread, self->label, text);
      }
    }
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
}

static Arcadia_Real32Value
advanceTo(Arcadia_Engine_UI_TextInputNode* self, Arcadia_SizeValue position)
{
  Arcadia_Real32Value x = 0.f;
  if (self->label) {
    for (Arcadia_SizeValue i = 0; i < position && i < self->label->numberOfGlyphs; ++i) {
      x += self->label->glyphs[i].glyphInformation.advanceX;
    }
  }
  return x;
}

static void
updateScroll(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  Arcadia_Real32Value width = (Arcadia_Real32Value)self->parent.width - 8.f;
  if (width < 1.f) width = 1.f;
  Arcadia_Real32Value caret = advanceTo(self, Arcadia_Engine_UI_TextEditState_getCaret(thread, self->editor));
  Arcadia_Real32Value total = advanceTo(self, self->label->numberOfGlyphs);
  if (caret < self->scrollX) self->scrollX = caret;
  if (caret > self->scrollX + width - 1.f) self->scrollX = caret - width + 1.f;
  if (self->scrollX > total - width + 1.f) self->scrollX = total - width + 1.f;
  if (self->scrollX < 0.f) self->scrollX = 0.f;
}


/* Vertex-colored models use a separate pass from the glyph atlas, so the
 * selection lies behind text and the caret remains visible above text. */
static Arcadia_Engine_Visuals_ModelNode*
createDecorationModel(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_ADL_Definitions* definitions = Arcadia_ADL_Definitions_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definitions);
    Arcadia_String* names[7];
    char const* literals[7] = { "UI.TextInput.Color", "UI.TextInput.Fill", "UI.TextInput.Pixel",
      "UI.TextInput.Texture", "UI.TextInput.Mesh", "UI.TextInput.Material", "UI.TextInput.Model" };
    for (Arcadia_SizeValue i = 0; i < 7; ++i) {
      names[i] = Arcadia_String_createFromCxxString(thread, literals[i]);
      Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)names[i]);
    }
    Arcadia_ADL_ColorDefinition* color = Arcadia_ADL_ColorDefinition_create(thread, definitions, names[0], 255, 255, 255);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)color);
    Arcadia_ADL_PixelBufferOperations_FillOperationDefinition* fill = Arcadia_ADL_PixelBufferOperations_FillOperationDefinition_create(thread, definitions, names[1], names[0]);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)fill);
    Arcadia_ADL_PixelBufferDefinition* pixel = Arcadia_ADL_PixelBufferDefinition_create(thread, definitions, names[2], 1, 1);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)pixel);
    Arcadia_List_insertBackObjectReferenceValue(thread, pixel->operations, (Arcadia_Object*)Arcadia_ADL_Reference_create(thread, definitions, names[1]));
    Arcadia_ADL_TextureDefinition* texture = Arcadia_ADL_TextureDefinition_create(thread, definitions, names[3], names[2],
      Arcadia_ADL_TextureFilter_None, Arcadia_ADL_TextureFilter_None, Arcadia_ADL_TextureAddressMode_None, Arcadia_ADL_TextureAddressMode_None);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)texture);
    Arcadia_Real32Value positions[36] = { 0.f };
    Arcadia_Real32Value colors[48] = { 0.f };
    Arcadia_Real32Value uvs[24] = { 0.f };
    Arcadia_RuntimeByteArray* positionsBytes = Arcadia_RuntimeByteArray_create(thread, (Arcadia_Natural8Value const*)positions, sizeof(positions));
    Arcadia_ValueStack_pushRuntimeByteArrayValue(thread, positionsBytes);
    Arcadia_RuntimeByteArray* colorsBytes = Arcadia_RuntimeByteArray_create(thread, (Arcadia_Natural8Value const*)colors, sizeof(colors));
    Arcadia_ValueStack_pushRuntimeByteArrayValue(thread, colorsBytes);
    Arcadia_RuntimeByteArray* uvBytes = Arcadia_RuntimeByteArray_create(thread, (Arcadia_Natural8Value const*)uvs, sizeof(uvs));
    Arcadia_ValueStack_pushRuntimeByteArrayValue(thread, uvBytes);
    Arcadia_ADL_MeshDefinition* mesh = Arcadia_ADL_MeshDefinition_create(thread, definitions, names[4], 12,
      positionsBytes, colorsBytes, uvBytes, names[0]);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)mesh);
    Arcadia_ADL_MaterialDefinition* material = Arcadia_ADL_MaterialDefinition_create(thread, definitions, names[5],
      Arcadia_ADL_MaterialType_BlinnPhong, Arcadia_ADL_AmbientColorSource_Vertex, names[3],
      Arcadia_ADL_BlendFunction_None, Arcadia_ADL_BlendFunction_None);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)material);
    Arcadia_ADL_ModelDefinition* model = Arcadia_ADL_ModelDefinition_create(thread, definitions, names[6], names[4], names[5]);
    Arcadia_Engine_UI_TextUtilities_insertDefinition(thread, definitions, (Arcadia_ADL_Definition*)model);
    Arcadia_ADL_Definitions_link(thread, definitions);
    Arcadia_Engine* engine = Arcadia_Engine_getOrCreate(thread);
    Arcadia_Engine_Visuals_ModelNode* result = Arcadia_Engine_Visuals_NodeFactory_createModelNode(thread,
      (Arcadia_Engine_Visuals_NodeFactory*)engine->visualsNodeFactory, self->backendContext, model);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
    return result;
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
  return NULL;
}

static void
writeDecorationQuad(Arcadia_Real32Value* vertices, Arcadia_Real32Value left, Arcadia_Real32Value bottom,
                    Arcadia_Real32Value right, Arcadia_Real32Value top,
                    Arcadia_Real32Value red, Arcadia_Real32Value green, Arcadia_Real32Value blue)
{
  Arcadia_Real32Value const points[6][2] = {
    {left, bottom}, {right, bottom}, {left, top},
    {right, bottom}, {right, top}, {left, top}
  };
  if (right <= left || top <= bottom) return;
  for (Arcadia_SizeValue i = 0; i < 6; ++i) {
    vertices[i * 9 + 0] = points[i][0];
    vertices[i * 9 + 1] = points[i][1];
    vertices[i * 9 + 3] = red;
    vertices[i * 9 + 4] = green;
    vertices[i * 9 + 5] = blue;
    vertices[i * 9 + 6] = 1.f;
  }
}

static Arcadia_Real32Value*
clearDecoration(Arcadia_Thread* thread, Arcadia_Engine_Visuals_ModelNode* model)
{
  Arcadia_Media_VertexBuffer* buffer = Arcadia_Engine_Visuals_MeshNode_getVertexBuffer(thread, model->mesh);
  Arcadia_Real32Value* vertices = (Arcadia_Real32Value*)Arcadia_ByteArray_getMutableBytes(thread, Arcadia_Media_VertexBuffer_getVertexBytes(thread, buffer));
  for (Arcadia_SizeValue i = 0; i < Arcadia_Media_VertexBuffer_getNumberOfVertices(thread, buffer) * 9; ++i) vertices[i] = 0.f;
  model->mesh->dirtyFlags |= 1;
  return vertices;
}

static Arcadia_Real32Value
clipX(Arcadia_Real32Value x, Arcadia_Real32Value left, Arcadia_Real32Value right)
{
  return x < left ? left : x > right ? right : x;
}

static void
renderDecorations(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_Engine_Visuals_EnterPassNode* pass, Arcadia_BooleanValue caretOnly)
{
  Arcadia_Engine_UI_WidgetNode* widget = &self->parent;
  Arcadia_Real32Value left = (Arcadia_Real32Value)widget->left;
  Arcadia_Real32Value bottom = (Arcadia_Real32Value)widget->bottom;
  Arcadia_Real32Value right = left + widget->width;
  Arcadia_Real32Value top = bottom + widget->height;
  Arcadia_Real32Value innerLeft = left + 4.f, innerRight = right - 4.f;
  Arcadia_Real32Value pen = innerLeft - (Arcadia_Integer32Value)self->scrollX;
  Arcadia_Real32Value a = clipX(pen + advanceTo(self, Arcadia_Engine_UI_TextEditState_getAnchor(thread, self->editor)), innerLeft, innerRight);
  Arcadia_Real32Value c = clipX(pen + advanceTo(self, Arcadia_Engine_UI_TextEditState_getCaret(thread, self->editor)), innerLeft, innerRight);
  if (caretOnly) {
    if (!self->focused || !self->enabled) return;
    if (!self->caretModel) self->caretModel = createDecorationModel(thread, self);
    Arcadia_Real32Value* vertices = clearDecoration(thread, self->caretModel);
    writeDecorationQuad(vertices, c, bottom + 3.f, clipX(c + 1.f, innerLeft, innerRight), top - 3.f, 1.f, 1.f, 1.f);
    Arcadia_Engine_Visuals_Node_render(thread, (Arcadia_Engine_Visuals_Node*)self->caretModel, pass);
  } else {
    if (!self->decorations) self->decorations = createDecorationModel(thread, self);
    Arcadia_Real32Value* vertices = clearDecoration(thread, self->decorations);
    Arcadia_Real32Value shade = !self->enabled ? 0.12f : self->readOnly ? 0.20f : 0.16f;
    if (self->focused && self->enabled) {
      writeDecorationQuad(vertices, left, bottom, right, top, 0.21f, 0.25f, 0.34f);
    } else {
      writeDecorationQuad(vertices, left, bottom, right, top, shade, shade, shade);
    }
    if (self->focused && self->enabled && a != c) {
      writeDecorationQuad(vertices + 54, a < c ? a : c, bottom + 2.f, a < c ? c : a, top - 2.f, 0.18f, 0.36f, 0.62f);
    }
    Arcadia_Engine_Visuals_Node_render(thread, (Arcadia_Engine_Visuals_Node*)self->decorations, pass);
  }
}

static void
renderImpl(Arcadia_Thread* thread, Arcadia_Engine_UI_WidgetNode* widget,
           Arcadia_Engine_Visuals_EnterPassNode* pass)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)widget;
  if (widget->width <= 8 || widget->height <= 4) return;
  syncLabel(thread, self);
  updateScroll(thread, self);
  Arcadia_Engine_UI_LabelNode* label = self->label;
  renderDecorations(thread, self, pass, false);
  if (!label->modelNode || !label->numberOfGlyphs) {
    renderDecorations(thread, self, pass, true);
    return;
  }
  Arcadia_Media_VertexBuffer* buffer = Arcadia_Engine_Visuals_MeshNode_getVertexBuffer(thread, label->modelNode->mesh);
  Arcadia_Real32Value* vertices = (Arcadia_Real32Value*)Arcadia_ByteArray_getMutableBytes(thread, Arcadia_Media_VertexBuffer_getVertexBytes(thread, buffer));
  Arcadia_SizeValue capacity = Arcadia_Media_VertexBuffer_getNumberOfVertices(thread, buffer);
  for (Arcadia_SizeValue i = 0; i < capacity * 9; ++i) vertices[i] = 0.f;
  Arcadia_Engine_Text_GlyphPlacement* placements = Arcadia_Memory_allocateUnmanaged(thread, label->numberOfGlyphs * sizeof(Arcadia_Engine_Text_GlyphPlacement));
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Engine_UI_TextUtilities_copyGlyphPlacements(placements, label->glyphs, label->numberOfGlyphs);
    Arcadia_Integer32Value left = widget->left + 4;
    Arcadia_Integer32Value bottom = widget->bottom + 2;
    Arcadia_Integer32Value baseline = bottom + (widget->height - 4 + label->lineTop - label->lineBottom) / 2 - label->lineTop;
    Arcadia_Real32Value shade = self->enabled ? 1.f : 0.5f;
    Arcadia_Engine_Text_writeGlyphQuads(thread, placements, label->numberOfGlyphs,
      left - (Arcadia_Integer32Value)self->scrollX, baseline, true,
      left, bottom, widget->width - 8, widget->height - 4,
      (Arcadia_Real32Value)label->fontAtlasWidth, (Arcadia_Real32Value)label->fontAtlasHeight,
      shade, shade, shade, 1.f, vertices, capacity, 9);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Memory_deallocateUnmanaged(thread, placements);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Memory_deallocateUnmanaged(thread, placements);
    Arcadia_Thread_jump(thread);
  }
  label->modelNode->mesh->dirtyFlags |= 1;
  Arcadia_Engine_Visuals_Node_render(thread, (Arcadia_Engine_Visuals_Node*)label->modelNode, pass);
  renderDecorations(thread, self, pass, true);
}

static void
renderInterface(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Engine_Visuals_EnterPassNode* pass)
{
  renderImpl(thread, (Arcadia_Engine_UI_WidgetNode*)object, pass);
}

static void
setBackend(Arcadia_Thread* thread, Arcadia_Engine_Node* node, Arcadia_Engine_Visuals_BackendContext* backend)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)node;
  if (self->label) Arcadia_Engine_Node_setVisualsBackendContext(thread, (Arcadia_Engine_Node*)self->label, backend);
  if (self->decorations) Arcadia_Engine_Node_setVisualsBackendContext(thread, (Arcadia_Engine_Node*)self->decorations, backend);
  if (self->caretModel) Arcadia_Engine_Node_setVisualsBackendContext(thread, (Arcadia_Engine_Node*)self->caretModel, backend);
  self->backendContext = backend;
}

static void
initDispatch(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNodeDispatch* self)
{
  ((Arcadia_Engine_UI_WidgetNodeDispatch*)self)->render = &renderImpl;
  ((Arcadia_Engine_NodeDispatch*)self)->setVisualsBackendContext = &setBackend;
}

static void
initRender(Arcadia_Thread* thread, Arcadia_Engine_UI_RenderableDispatch* self)
{
  self->render = &renderInterface;
}

static Arcadia_SizeValue
positionAt(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_Integer32Value x)
{
  syncLabel(thread, self);
  updateScroll(thread, self);
  Arcadia_Real32Value local = (Arcadia_Real32Value)x - self->parent.left - 4.f + self->scrollX;
  Arcadia_Real32Value pen = 0.f;
  for (Arcadia_SizeValue i = 0; i < self->label->numberOfGlyphs; ++i) {
    Arcadia_Real32Value advance = self->label->glyphs[i].glyphInformation.advanceX;
    if (local < pen + advance * 0.5f) return i;
    pen += advance;
  }
  return self->label->numberOfGlyphs;
}

static Arcadia_BooleanValue
mouseButton(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Engine_Input_MouseButtonEvent* event)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  if (!self->enabled || event->button != 0) return false;
  if (event->action == Arcadia_Engine_Input_MouseButtonAction_Pressed) {
    Arcadia_SizeValue caret = positionAt(thread, self, event->x);
    Arcadia_SizeValue anchor = self->shiftSides ? Arcadia_Engine_UI_TextEditState_getAnchor(thread, self->editor) : caret;
    Arcadia_Engine_UI_TextEditState_setSelection(thread, self->editor, anchor, caret);
    self->dragging = true;
    return true;
  }
  if (event->action == Arcadia_Engine_Input_MouseButtonAction_Released && self->dragging) {
    self->dragging = false;
    Arcadia_SizeValue caret = positionAt(thread, self, event->x);
    Arcadia_Engine_UI_TextEditState_setSelection(thread, self->editor,
      Arcadia_Engine_UI_TextEditState_getAnchor(thread, self->editor), caret);
    return true;
  }
  return false;
}

static Arcadia_BooleanValue
mousePointer(Arcadia_Thread* thread, Arcadia_Object* object, Arcadia_Engine_Input_MousePointerEvent* event)
{
  Arcadia_Engine_UI_TextInputNode* self = (Arcadia_Engine_UI_TextInputNode*)object;
  if (!self->enabled || !self->dragging) return false;
  Arcadia_SizeValue caret = positionAt(thread, self, event->x);
  Arcadia_Engine_UI_TextEditState_setSelection(thread, self->editor,
    Arcadia_Engine_UI_TextEditState_getAnchor(thread, self->editor), caret);
  return true;
}

static void
initPointer(Arcadia_Thread* thread, Arcadia_Engine_UI_PointerInputDispatch* self)
{
  self->handleMouseButtonEvent = &mouseButton;
  self->handleMousePointerEvent = &mousePointer;
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visitImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&initDispatch,
};

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
};

Arcadia_defineObjectTypeWithInterfaces
  (
    u8"Arcadia.Engine.UI.TextInputNode", Arcadia_Engine_UI_TextInputNode,
    u8"Arcadia.Engine.UI.WidgetNode", Arcadia_Engine_UI_WidgetNode, &typeOperations,
    {
      .interfaceType = _Arcadia_Engine_UI_Focusable_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_FocusableDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initFocus
    },
    {
      .interfaceType = _Arcadia_Engine_UI_HitTestable_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_HitTestableDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initHit
    },
    {
      .interfaceType = _Arcadia_Engine_UI_TextInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_TextInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initTextInput
    },
    {
      .interfaceType = _Arcadia_Engine_UI_KeyboardInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_KeyboardInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initKeyboard
    },
    {
      .interfaceType = _Arcadia_Engine_UI_Renderable_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_RenderableDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initRender
    },
    {
      .interfaceType = _Arcadia_Engine_UI_PointerInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_PointerInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initPointer
    }
  )

Arcadia_Engine_UI_TextInputNode*
Arcadia_Engine_UI_TextInputNode_create(Arcadia_Thread* thread)
{
  _Arcadia_BeginCreate(Arcadia_Engine_UI_TextInputNode);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  _Arcadia_EndCreate(Arcadia_Engine_UI_TextInputNode);
}

Arcadia_Engine_UI_TextEditState*
Arcadia_Engine_UI_TextInputNode_getEditor(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  return self->editor;
}

void
Arcadia_Engine_UI_TextInputNode_setEnabled(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_BooleanValue enabled)
{
  self->enabled = enabled;
  if (!enabled) {
    blurImpl(thread, (Arcadia_Object*)self);
  }
}

void
Arcadia_Engine_UI_TextInputNode_setReadOnly(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_BooleanValue readOnly)
{
  self->readOnly = readOnly;
}

Arcadia_BooleanValue
Arcadia_Engine_UI_TextInputNode_insertText(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_String* text)
{
  if (!self->enabled || !self->focused || self->readOnly) return false;
  Arcadia_BooleanValue changed = Arcadia_Engine_UI_TextEditState_insertText(thread, self->editor, text);
  if (changed) emit(thread, self, self->changed);
  return changed;
}

static void
initializeDefinitionBounds(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self,
    Arcadia_ADL_Definition* source, Arcadia_Engine_Visuals_BackendContext* backend,
    Arcadia_Integer32Value left, Arcadia_Integer32Value bottom, Arcadia_Natural32Value width, Arcadia_Natural32Value height,
    Arcadia_BooleanValue enabled, Arcadia_BooleanValue readOnly)
{
  if (width > Arcadia_Integer32Value_Maximum || height > Arcadia_Integer32Value_Maximum) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_Engine_UI_WidgetNode_setInitialBounds(thread, &self->parent, left, bottom, (Arcadia_Integer32Value)width, (Arcadia_Integer32Value)height);
  self->parent.name = source->name;
  self->backendContext = backend;
  self->enabled = enabled;
  self->readOnly = readOnly;
}

Arcadia_Engine_UI_TextInputNode*
Arcadia_Engine_UI_TextInputNode_createFromDefinition(Arcadia_Thread* thread, Arcadia_Engine_Visuals_BackendContext* backend,
    Arcadia_ADL_UI_TextInputDefinition* source)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)source);
    if (backend) Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)backend);
    Arcadia_Engine_UI_TextInputNode* self = Arcadia_Engine_UI_TextInputNode_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self);
    initializeDefinitionBounds(thread, self, (Arcadia_ADL_Definition*)source, backend, source->left, source->bottom, source->width, source->height, source->enabled, source->readOnly);
    Arcadia_Engine_UI_TextEditState_setText(thread, self->editor, source->text);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
    return self;
  }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  Arcadia_Thread_jump(thread);
  return NULL;
}

Arcadia_Engine_UI_TextInputNode*
Arcadia_Engine_UI_TextInputNode_createFromNumericDefinition(Arcadia_Thread* thread, Arcadia_Engine_Visuals_BackendContext* backend,
    Arcadia_ADL_UI_NumericInputDefinition* source)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)source);
    if (backend) Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)backend);
    Arcadia_Engine_UI_TextInputNode* self = Arcadia_Engine_UI_TextInputNode_create(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self);
    initializeDefinitionBounds(thread, self, (Arcadia_ADL_Definition*)source, backend, source->left, source->bottom, source->width, source->height, source->enabled, source->readOnly);
    self->numeric = Arcadia_Engine_UI_NumericEditState_create(thread);
    self->editor = Arcadia_Engine_UI_NumericEditState_getEditor(thread, self->numeric);
    Arcadia_Engine_UI_NumericEditState_setValue(thread, self->numeric, source->value);
    Arcadia_Engine_UI_NumericEditState_setBounds(thread, self->numeric, source->minimum, source->maximum);
    self->step = source->step;
    Arcadia_Engine_UI_NumericEditState_setPrecision(thread, self->numeric, source->precision);
    self->precision = source->precision;
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
    return self;
  }
  Arcadia_Thread_popJumpTarget(thread);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
  Arcadia_Thread_jump(thread);
  return NULL;
}

Arcadia_Signal*
Arcadia_Engine_UI_TextInputNode_getChangedSignal(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  return self->changed;
}

Arcadia_Signal*
Arcadia_Engine_UI_TextInputNode_getCommittedSignal(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  return self->committed;
}

Arcadia_Signal*
Arcadia_Engine_UI_TextInputNode_getCancelledSignal(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  return self->cancelled;
}

Arcadia_Signal*
Arcadia_Engine_UI_TextInputNode_getValueChangedSignal(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  return self->valueChanged;
}

Arcadia_Value
Arcadia_Engine_UI_TextInputNode_getNumericValue(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self)
{
  if (!self->numeric) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  return Arcadia_Engine_UI_NumericEditState_getValue(thread, self->numeric);
}

void
Arcadia_Engine_UI_TextInputNode_setNumericValue(Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_Value value)
{
  Arcadia_Value old = Arcadia_Engine_UI_TextInputNode_getNumericValue(thread, self);
  if (Arcadia_Value_isInteger64Value(&old) && Arcadia_Value_isInteger64Value(&value)) {
    if (Arcadia_Value_getInteger64Value(&old) == Arcadia_Value_getInteger64Value(&value)) return;
  } else if (Arcadia_Value_isReal64Value(&old) && Arcadia_Value_isReal64Value(&value)) {
    if (Arcadia_Value_getReal64Value(&old) == Arcadia_Value_getReal64Value(&value)) return;
  } else {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)self);
    Arcadia_String* before = Arcadia_Engine_UI_TextEditState_getText(thread, self->editor);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)before);
    Arcadia_Engine_UI_NumericEditState_setValue(thread, self->numeric, value);
    if (Arcadia_StringBuilder_compareTo(thread, self->editor->draft, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)before))) {
      emit(thread, self, self->changed);
    }
    emit(thread, self, self->valueChanged);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    Arcadia_Thread_jump(thread);
  }
}
