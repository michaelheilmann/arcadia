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

#include "Arcadia/Testing/Include.h"
#include "Arcadia/Engine/UI/Include.h"

static Arcadia_SizeValue changes, commits, cancellations, values;

static void
onChanged(Arcadia_Thread* thread)
{
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getNatural8Value(thread, 0) == 2);
  ++changes;
}

static void
onCommitted(Arcadia_Thread* thread)
{
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getNatural8Value(thread, 0) == 2);
  ++commits;
}

static void
onCancelled(Arcadia_Thread* thread)
{
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getNatural8Value(thread, 0) == 2);
  ++cancellations;
}

static void
onValueChanged(Arcadia_Thread* thread)
{
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getNatural8Value(thread, 0) == 2);
  ++values;
}

static void
test(Arcadia_Thread* thread)
{
  Arcadia_Engine_UI_TextInputNode* node = Arcadia_Engine_UI_TextInputNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)node);
  changes = commits = cancellations = values = 0;
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getChangedSignal(thread, node), (Arcadia_Object*)node, &onChanged);
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getCommittedSignal(thread, node), (Arcadia_Object*)node, &onCommitted);
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getCancelledSignal(thread, node), (Arcadia_Object*)node, &onCancelled);
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getValueChangedSignal(thread, node), (Arcadia_Object*)node, &onValueChanged);
  // Explicit UTF-8 bytes avoid dependence on the compiler's source encoding.
  static const Arcadia_Natural8Value bytes[] = { 0x61, 0xc3, 0xa9 };
  Arcadia_Value value = Arcadia_Value_makeRuntimeUTF8StringValue(Arcadia_RuntimeUTF8String_create(thread, bytes, sizeof(bytes)));
  Arcadia_ValueStack_pushValue(thread, &value);
  Arcadia_String* text = Arcadia_String_create(thread, value);
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  Arcadia_Tests_assertEqualBytes(thread, bytes, sizeof(bytes), Arcadia_String_getBytes(thread, text), Arcadia_String_getNumberOfBytes(thread, text));
  Arcadia_Tests_assertEqualSize(thread, 2, Arcadia_String_getNumberOfCodePoints(thread, text));
  Arcadia_Engine_Input_TextInputEvent* event = Arcadia_Engine_Input_TextInputEvent_create(thread, 0, text);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)event);
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)node, event));
  Arcadia_Engine_UI_TextEditState* editor = Arcadia_Engine_UI_TextInputNode_getEditor(thread, node);
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_TextInputNode_insertText(thread, node, text));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_HitTestable_hitTest(thread, (Arcadia_Object*)node, 0, 0));
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_HitTestable_hitTest(thread, (Arcadia_Object*)node, 160, 0));
  Arcadia_Engine_UI_Focusable_focus(thread, (Arcadia_Object*)node);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)node, event));
  Arcadia_Tests_assertEqualSize(thread, 2, Arcadia_Engine_UI_TextEditState_getCaret(thread, editor));
  Arcadia_String* actual = Arcadia_Engine_UI_TextEditState_getText(thread, editor);
  Arcadia_Tests_assertEqualBytes(thread, bytes, sizeof(bytes), Arcadia_String_getBytes(thread, actual), Arcadia_String_getNumberOfBytes(thread, actual));
  Arcadia_Engine_UI_TextEditState_setSelection(thread, editor, 0, 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)node, event));
  Arcadia_Tests_assertEqualSize(thread, 2, Arcadia_Engine_UI_TextEditState_getCaret(thread, editor));
  Arcadia_String* newline = Arcadia_String_createFromCxxString(thread, "\n");
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)newline);
  Arcadia_Engine_Input_TextInputEvent* invalid = Arcadia_Engine_Input_TextInputEvent_create(thread, 0, newline);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)invalid);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)node, invalid));
  Arcadia_Tests_assertEqualSize(thread, 2, Arcadia_Engine_UI_TextEditState_getCaret(thread, editor));
  Arcadia_ValueStack_popValues(thread, 2);
  Arcadia_Engine_UI_TextInputNode_setReadOnly(thread, node, true);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)node, event));
  Arcadia_Tests_assertEqualSize(thread, 2, Arcadia_Engine_UI_TextEditState_getCaret(thread, editor));
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_TextInputNode_insertText(thread, node, text));
  Arcadia_Engine_UI_TextInputNode_setReadOnly(thread, node, false);
  Arcadia_Engine_UI_TextInputNode_setEnabled(thread, node, false);
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)node, event));
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_Focusable_isFocused(thread, (Arcadia_Object*)node));
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_HitTestable_hitTest(thread, (Arcadia_Object*)node, 0, 0));
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_TextInputNode_insertText(thread, node, text));
  Arcadia_Engine_UI_TextInputNode_setEnabled(thread, node, true);
  Arcadia_Engine_UI_Focusable_focus(thread, (Arcadia_Object*)node);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Tests_assertEqualSize(thread, 2, Arcadia_Engine_UI_TextEditState_getCaret(thread, editor));
  Arcadia_Engine_UI_Focusable_blur(thread, (Arcadia_Object*)node);
  Arcadia_Tests_assertFalse(thread, Arcadia_Engine_UI_TextInputNode_insertText(thread, node, text));
  Arcadia_Tests_assertTrue(thread, changes == 1 && commits == 0 && cancellations == 0 && values == 0);
  Arcadia_Engine_UI_Focusable_focus(thread, (Arcadia_Object*)node);
  Arcadia_Engine_Input_KeyboardKeyEvent* key = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread, 0,
    Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_Return);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)key);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)node, key));
  Arcadia_Tests_assertTrue(thread, commits == 1 && changes == 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInputNode_insertText(thread, node, text));
  key->key = Arcadia_Engine_Input_KeyboardKey_Escape;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)node, key));
  Arcadia_Tests_assertTrue(thread, commits == 1 && changes == 3 && cancellations == 1 && values == 0);
  Arcadia_ValueStack_popValues(thread, 4);
}

static Arcadia_SizeValue sliderNotifications;

static void
onNumericToSlider(Arcadia_Thread* thread)
{
  Arcadia_Engine_UI_SliderNode* slider = (Arcadia_Engine_UI_SliderNode*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 2, _Arcadia_Engine_UI_SliderNode_getType(thread));
  Arcadia_Engine_UI_TextInputNode* input = (Arcadia_Engine_UI_TextInputNode*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_Engine_UI_TextInputNode_getType(thread));
  Arcadia_Value value = Arcadia_Engine_UI_TextInputNode_getNumericValue(thread, input);
  Arcadia_Engine_UI_SliderNode_setValue(thread, slider, Arcadia_Value_getReal64Value(&value));
}

static void
onSliderToNumeric(Arcadia_Thread* thread)
{
  Arcadia_Engine_UI_TextInputNode* input = (Arcadia_Engine_UI_TextInputNode*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 2, _Arcadia_Engine_UI_TextInputNode_getType(thread));
  Arcadia_Engine_UI_SliderNode* slider = (Arcadia_Engine_UI_SliderNode*)Arcadia_ValueStack_getObjectReferenceValueChecked(thread, 1, _Arcadia_Engine_UI_SliderNode_getType(thread));
  ++sliderNotifications;
  Arcadia_Engine_UI_TextInputNode_setNumericValue(thread, input, Arcadia_Value_makeReal64Value(Arcadia_Engine_UI_SliderNode_getValue(thread, slider)));
}

static void
testSynchronization(Arcadia_Thread* thread)
{
  Arcadia_Engine* engine = Arcadia_Engine_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)engine);
  engine->visualsNodeFactory = (Arcadia_Engine_NodeFactory*)Arcadia_Engine_Visuals_NodeFactory_create(thread);
  Arcadia_ADL_Context* context = Arcadia_ADL_Context_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)context);
  Arcadia_ADL_Definitions* definitions = Arcadia_ADL_Definitions_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definitions);
  Arcadia_String* record = Arcadia_String_createFromCxxString(thread,
    "{ type: \"UI.NumericInput\", name: \"Tests.SynchronizedInput\", left: 0, bottom: 0, width: 100, height: 32, numberType: \"Real64\", value: 0.25, minimum: 0, maximum: 1, step: 0.125, precision: 2 }");
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)record);
  Arcadia_ADL_Definition* definition = Arcadia_ADL_Context_readFromString(thread, context, definitions, record, false);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definition);
  Arcadia_Engine_UI_TextInputNode* input = (Arcadia_Engine_UI_TextInputNode*)Arcadia_Engine_UI_createNodeFromDefinition(thread, NULL, definition);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)input);
  Arcadia_Engine_UI_SliderNode* slider = Arcadia_Engine_UI_SliderNode_create(thread, NULL, 0, 0, 100, 32, 0, 1, 0.25, 0);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)slider);
  values = commits = sliderNotifications = 0;
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getValueChangedSignal(thread, input), (Arcadia_Object*)input, &onValueChanged);
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getCommittedSignal(thread, input), (Arcadia_Object*)input, &onCommitted);
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_TextInputNode_getValueChangedSignal(thread, input), (Arcadia_Object*)slider, &onNumericToSlider);
  Arcadia_Signal_connect(thread, Arcadia_Engine_UI_SliderNode_getChangedSignal(thread, slider), (Arcadia_Object*)input, &onSliderToNumeric);
  Arcadia_Engine_UI_SliderNode_setValue(thread, slider, 0.5);
  Arcadia_Value value = Arcadia_Engine_UI_TextInputNode_getNumericValue(thread, input);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_getReal64Value(&value) == 0.5 && values == 1 && sliderNotifications == 1);
  Arcadia_Engine_UI_TextInputNode_setNumericValue(thread, input, Arcadia_Value_makeReal64Value(0.375));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_SliderNode_getValue(thread, slider) == 0.375 && values == 2 && sliderNotifications == 2);
  Arcadia_Engine_UI_Focusable_focus(thread, (Arcadia_Object*)input);
  Arcadia_Engine_UI_TextEditState* editor = Arcadia_Engine_UI_TextInputNode_getEditor(thread, input);
  Arcadia_Engine_UI_TextEditState_moveEnd(thread, editor, false);
  Arcadia_Engine_UI_TextEditState_moveHome(thread, editor, true);
  Arcadia_String* text = Arcadia_String_createFromCxxString(thread, "0.625");
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInputNode_insertText(thread, input, text));
  Arcadia_Tests_assertTrue(thread, values == 2 && sliderNotifications == 2);
  Arcadia_Engine_UI_TextInputNode_setNumericValue(thread, input, Arcadia_Value_makeReal64Value(0.375));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextEditState_isDirty(thread, editor));
  Arcadia_Engine_Input_KeyboardKeyEvent* key = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread, 0,
    Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_Return);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)key);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)input, key));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_SliderNode_getValue(thread, slider) == 0.625 && values == 3 && sliderNotifications == 3 && commits == 1);
  Arcadia_ValueStack_popValues(thread, 9);
}

static void
testFocusTraversal(Arcadia_Thread* thread)
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  // Each safeExecute callback owns its own process and engine. CanvasNode
  // requires the visuals node factory even without a graphics backend.
  Arcadia_Engine* engine = Arcadia_Engine_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)engine);
  if (!engine->visualsNodeFactory)
    engine->visualsNodeFactory = (Arcadia_Engine_NodeFactory*)Arcadia_Engine_Visuals_NodeFactory_create(thread);
  Arcadia_Engine_UI_CanvasNode* canvas = Arcadia_Engine_UI_CanvasNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)canvas);
  Arcadia_Engine_UI_LayoutPanelNode* outer = Arcadia_Engine_UI_LayoutPanelNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)outer);
  Arcadia_Engine_UI_LayoutPanelNode* row = Arcadia_Engine_UI_LayoutPanelNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)row);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)canvas, (Arcadia_Object*)outer);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)outer, (Arcadia_Object*)row);
  Arcadia_Engine_UI_TextInputNode* first = Arcadia_Engine_UI_TextInputNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)first);
  Arcadia_Engine_UI_TextInputNode* disabled = Arcadia_Engine_UI_TextInputNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)disabled);
  Arcadia_Engine_UI_TextInputNode* second = Arcadia_Engine_UI_TextInputNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)second);
  Arcadia_Engine_UI_TextInputNode* third = Arcadia_Engine_UI_TextInputNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)third);
  Arcadia_Engine_UI_TextInputNode_setEnabled(thread, disabled, false);
  Arcadia_Engine_UI_TextInputNode_setReadOnly(thread, second, true);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)row, (Arcadia_Object*)first);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)row, (Arcadia_Object*)disabled);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)row, (Arcadia_Object*)second);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)outer, (Arcadia_Object*)third);
  Arcadia_Engine_Input_KeyboardKeyEvent* key = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread, 0,
    Arcadia_Engine_Input_KeyboardKeyAction_Released, Arcadia_Engine_Input_KeyboardKey_Tabulator);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)key);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, first->focused && !disabled->focused && !second->focused && !third->focused);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, !first->focused && !disabled->focused && second->focused && !third->focused);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, !second->focused && third->focused);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, first->focused && !third->focused);
  Arcadia_String* text = Arcadia_String_createFromCxxString(thread, "abcd");
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  Arcadia_Engine_UI_TextEditState_setText(thread, first->editor, text);
  key->action = Arcadia_Engine_Input_KeyboardKeyAction_Pressed;
  key->key = Arcadia_Engine_Input_KeyboardKey_LeftShift;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  key->key = Arcadia_Engine_Input_KeyboardKey_LeftArrow;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, first->editor->anchor == 4 && first->editor->caret == 3);
  key->key = Arcadia_Engine_Input_KeyboardKey_Home;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, first->editor->anchor == 4 && first->editor->caret == 0);
  key->key = Arcadia_Engine_Input_KeyboardKey_Tabulator;
  key->action = Arcadia_Engine_Input_KeyboardKeyAction_Released;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, !first->focused && third->focused);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, second->focused && !third->focused && !disabled->focused);
  key->key = Arcadia_Engine_Input_KeyboardKey_LeftShift;
  Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key);
  Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
}

int
Arcadia_Engine_UI_Tests_textInputNode(void)
{
  Arcadia_BooleanValue success = true;
  if (!Arcadia_Tests_safeExecute(&test)) {
    Arcadia_logf(Arcadia_LogFlags_Error, "TextInputNode: editing and signals failed\n");
    success = false;
  }
  if (!Arcadia_Tests_safeExecute(&testSynchronization)) {
    Arcadia_logf(Arcadia_LogFlags_Error, "TextInputNode: slider synchronization failed\n");
    success = false;
  }
  if (!Arcadia_Tests_safeExecute(&testFocusTraversal)) {
    Arcadia_logf(Arcadia_LogFlags_Error, "TextInputNode: focus traversal failed\n");
    success = false;
  }
  return success ? EXIT_SUCCESS : EXIT_FAILURE;
}
