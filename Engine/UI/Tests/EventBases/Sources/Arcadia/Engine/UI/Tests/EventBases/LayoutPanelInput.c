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

#include "Arcadia/Engine/UI/Tests/EventBases/LayoutPanelInput.h"
#include "Arcadia/Engine/UI/Include.h"

typedef struct InputProbe InputProbe;
typedef struct InputProbeDispatch InputProbeDispatch;

struct InputProbe {
  Arcadia_Engine_UI_WidgetNode _parent;
  Arcadia_BooleanValue focused;
  Arcadia_Natural32Value pointerCalls, buttonCalls, keyboardCalls;
  Arcadia_Natural32Value textCalls;
  Arcadia_BooleanValue consumeText, failText;
  // Borrowed callback fixture: the canvas is rooted by the caller.
  Arcadia_Engine_UI_CanvasNode* dismissPopup;
  Arcadia_Object* removeFrom;
};

struct InputProbeDispatch { Arcadia_Engine_UI_WidgetNodeDispatch _parent; };

Arcadia_declareObjectType(u8"Tests.UILayoutInputProbe", InputProbe,
                          u8"Arcadia.Engine.UI.WidgetNode")

static void
constructImpl
  (
    Arcadia_Thread* thread,
    InputProbe* self
  )
{
  Arcadia_EnterConstructor(InputProbe);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  self->focused = Arcadia_BooleanValue_False;
  self->pointerCalls = self->buttonCalls = self->keyboardCalls = 0;
  self->textCalls = 0;
  self->consumeText = Arcadia_BooleanValue_True;
  self->failText = Arcadia_BooleanValue_False;
  self->dismissPopup = NULL;
  self->removeFrom = NULL;
  Arcadia_LeaveConstructor(InputProbe);
}

static Arcadia_BooleanValue
hitTestImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Integer32Value x,
    Arcadia_Integer32Value y
  )
{
  Arcadia_Engine_UI_WidgetNode* widget = (Arcadia_Engine_UI_WidgetNode*)object;
  return x >= widget->left && x < widget->left + widget->width &&
         y >= widget->bottom && y < widget->bottom + widget->height;
}

static void
focusImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{ ((InputProbe*)object)->focused = Arcadia_BooleanValue_True; }

static void
blurImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{ ((InputProbe*)object)->focused = Arcadia_BooleanValue_False; }

static Arcadia_BooleanValue
isFocusedImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object
  )
{ return ((InputProbe*)object)->focused; }

static Arcadia_BooleanValue
handleKeyboardImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Engine_Input_KeyboardKeyEvent* event
  )
{
  ((InputProbe*)object)->keyboardCalls++;
  return Arcadia_BooleanValue_True;
}

static Arcadia_BooleanValue
handlePointerImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Engine_Input_MousePointerEvent* event
  )
{
  ((InputProbe*)object)->pointerCalls++;
  return Arcadia_BooleanValue_True;
}

static Arcadia_BooleanValue
handleButtonImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Engine_Input_MouseButtonEvent* event
  )
{
  ((InputProbe*)object)->buttonCalls++;
  return Arcadia_BooleanValue_True;
}

static void
initializeFocusableDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_UI_FocusableDispatch* self
  )
{
  self->focus = &focusImpl;
  self->blur = &blurImpl;
  self->isFocused = &isFocusedImpl;
}

static void
initializeHitTestableDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_UI_HitTestableDispatch* self
  )
{ self->hitTest = &hitTestImpl; }

static void
initializeKeyboardInputDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_UI_KeyboardInputDispatch* self
  )
{ self->handleKeyboardKeyEvent = &handleKeyboardImpl; }

static void
initializePointerInputDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_UI_PointerInputDispatch* self
  )
{
  self->handleMousePointerEvent = &handlePointerImpl;
  self->handleMouseButtonEvent = &handleButtonImpl;
}

static Arcadia_BooleanValue
handleTextImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Object* object,
    Arcadia_Engine_Input_TextInputEvent* event
  )
{
  InputProbe* self = (InputProbe*)object;
  ++self->textCalls;
  if (self->removeFrom) {
    Arcadia_Engine_UI_Container_removeChild(thread, self->removeFrom, object);
  }
  if (self->dismissPopup) {
    Arcadia_Engine_UI_CanvasNode_hidePopup(thread, self->dismissPopup);
  }
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread,
    Arcadia_Engine_Input_TextInputEvent_getText(thread, event), "\xc3\xa4\xe2\x82\xac\xf0\x9f\x98\x80", 9));
  if (self->failText) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_OperationFailed);
    Arcadia_Thread_jump(thread);
  }
  return self->consumeText;
}

static void
initializeTextInputDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_Engine_UI_TextInputDispatch* self
  )
{
  self->handleTextInputEvent = &handleTextImpl;
}

static const Arcadia_ObjectType_Operations objectOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
};

static const Arcadia_TypeDescriptor_Operations typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &objectOperations,
};

Arcadia_defineObjectTypeWithInterfaces
  (
    u8"Tests.UILayoutInputProbe", InputProbe,
    u8"Arcadia.Engine.UI.WidgetNode", Arcadia_Engine_UI_WidgetNode, &typeOperations,
    { .interfaceType = _Arcadia_Engine_UI_Focusable_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_FocusableDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initializeFocusableDispatchImpl },
    { .interfaceType = _Arcadia_Engine_UI_HitTestable_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_HitTestableDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initializeHitTestableDispatchImpl },
    { .interfaceType = _Arcadia_Engine_UI_TextInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_TextInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initializeTextInputDispatchImpl },
    { .interfaceType = _Arcadia_Engine_UI_KeyboardInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_KeyboardInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initializeKeyboardInputDispatchImpl },
    { .interfaceType = _Arcadia_Engine_UI_PointerInput_getRegisteredType(thread),
      .dispatchSize = sizeof(Arcadia_Engine_UI_PointerInputDispatch),
      .initializeDispatch = (Arcadia_InterfaceDispatch_InitializeCallbackFunction*)&initializePointerInputDispatchImpl }
  )

static InputProbe*
createProbe
  (
    Arcadia_Thread* thread
  )
{
  _Arcadia_BeginCreate(InputProbe);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  _Arcadia_EndCreate(InputProbe);
}

static void
testInput
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  for (unsigned i = 0; i < 300; ++i) Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_Engine_UI_LayoutPanelNode* panel = Arcadia_Engine_UI_LayoutPanelNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)panel);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)panel, 0, 0, 100, 100);
  Arcadia_Engine_UI_StackLayout* layout = Arcadia_Engine_UI_StackLayout_create(thread, Arcadia_BooleanValue_True, 0);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)layout);
  Arcadia_Engine_UI_StackLayout_setAlignment(thread, layout,
    Arcadia_Engine_UI_LayoutAlignment_Start, Arcadia_Engine_UI_LayoutAlignment_Center);
  Arcadia_Engine_UI_LayoutPanelNode_setLayout(thread, panel, (Arcadia_Object*)layout);
  Arcadia_ValueStack_popValues(thread, 1);
  InputProbe* first = createProbe(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)first);
  Arcadia_Engine_UI_WidgetNode_setSize(thread, (Arcadia_Engine_UI_WidgetNode*)first, 20, 20);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)panel, (Arcadia_Object*)first);
  Arcadia_ValueStack_popValues(thread, 1);
  InputProbe* second = createProbe(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)second);
  Arcadia_Engine_UI_WidgetNode_setSize(thread, (Arcadia_Engine_UI_WidgetNode*)second, 20, 20);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)panel, (Arcadia_Object*)second);
  Arcadia_ValueStack_popValues(thread, 1);

  Arcadia_Engine_UI_LayoutPanelNode_updateLayout(thread, panel);
  Arcadia_Tests_assertTrue(thread, !panel->layoutDirty && panel->hasArranged);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)first)->left == 40 &&
    ((Arcadia_Engine_UI_WidgetNode*)first)->bottom == 80);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)second)->left == 40 &&
    ((Arcadia_Engine_UI_WidgetNode*)second)->bottom == 60);
  panel->lastCanvasHeight = 100.f;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_HitTestable_hitTest(thread, (Arcadia_Object*)panel, 50, 90));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_HitTestable_hitTest(thread, (Arcadia_Object*)panel, 120, 90));

  Arcadia_Engine_Input_MousePointerEvent* motion = Arcadia_Engine_Input_MousePointerEvent_create(thread,
    1, Arcadia_Engine_Input_MousePointerAction_Moved, 50, 10);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)motion);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_PointerInput_handleMousePointerEvent(thread, (Arcadia_Object*)panel, motion));
  Arcadia_Tests_assertTrue(thread, panel->hoveredChild == (Arcadia_Object*)first && first->pointerCalls == 1);
  Arcadia_Engine_Input_MouseButtonEvent* press = Arcadia_Engine_Input_MouseButtonEvent_create(thread,
    2, Arcadia_Engine_Input_MouseButtonAction_Pressed, 0, 50, 10);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)press);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_PointerInput_handleMouseButtonEvent(thread, (Arcadia_Object*)panel, press));
  Arcadia_Tests_assertTrue(thread, panel->pressedChild == (Arcadia_Object*)first && first->buttonCalls == 1 && first->focused);

  Arcadia_Engine_Input_KeyboardKeyEvent* key = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    3, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)key);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)panel, key));
  Arcadia_Tests_assertTrue(thread, first->keyboardCalls == 1);

  Arcadia_Engine_Input_MouseButtonEvent* release = Arcadia_Engine_Input_MouseButtonEvent_create(thread,
    4, Arcadia_Engine_Input_MouseButtonAction_Released, 0, 10, 10);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)release);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_PointerInput_handleMouseButtonEvent(thread, (Arcadia_Object*)panel, release));
  Arcadia_Tests_assertTrue(thread, panel->pressedChild == NULL && first->buttonCalls == 2 && second->buttonCalls == 0);

  Arcadia_Engine_Input_KeyboardKeyEvent* tab = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    5, Arcadia_Engine_Input_KeyboardKeyAction_Released, Arcadia_Engine_Input_KeyboardKey_Tabulator);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)tab);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)panel, tab));
  Arcadia_Tests_assertTrue(thread, second->focused && !first->focused && panel->focusedChild == (Arcadia_Object*)second);

  // A hidden child keeps its layout slot but cannot receive pointer or focus input.
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)second,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Hidden);
  Arcadia_Tests_assertTrue(thread, panel->layoutDirty && !second->focused && panel->focusedChild == NULL);
  Arcadia_Engine_UI_LayoutPanelNode_updateLayout(thread, panel);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)second)->bottom == 60);
  Arcadia_Engine_UI_WidgetNode_measure(thread, (Arcadia_Engine_UI_WidgetNode*)panel, 100, 100);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)panel)->desiredHeight == 40);
  Arcadia_Engine_Input_MousePointerEvent* hiddenMotion = Arcadia_Engine_Input_MousePointerEvent_create(thread,
    6, Arcadia_Engine_Input_MousePointerAction_Moved, 50, 30);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)hiddenMotion);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_PointerInput_handleMousePointerEvent(thread,
    (Arcadia_Object*)panel, hiddenMotion));
  Arcadia_Tests_assertTrue(thread, second->pointerCalls == 0 && panel->hoveredChild == NULL);
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)panel, tab));
  Arcadia_Tests_assertTrue(thread, first->focused && !second->focused);

  // Collapsed children do not contribute to measurement, but remain owned.
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)first,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Collapsed);
  Arcadia_Tests_assertTrue(thread, !first->focused && panel->focusedChild == NULL);
  Arcadia_Engine_UI_LayoutPanelNode_updateLayout(thread, panel);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)panel)->desiredHeight == 20);
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)second,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Collapsed);
  Arcadia_Engine_UI_LayoutPanelNode_updateLayout(thread, panel);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)panel)->desiredWidth == 0 &&
    ((Arcadia_Engine_UI_WidgetNode*)panel)->desiredHeight == 0);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_Container_getChildCount(thread, (Arcadia_Object*)panel) == 2);

  // Invalid enum values must not change the slot or leak value-stack entries.
  Arcadia_SizeValue visibilityDepth = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget visibilityJump;
  Arcadia_Thread_pushJumpTarget(thread, &visibilityJump);
  if (Arcadia_JumpTarget_save(&visibilityJump)) {
    Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)first,
      (Arcadia_Engine_UI_StackLayoutSlotVisibility)99);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_Thread_getStatus(thread) == Arcadia_Status_ArgumentValueInvalid);
    Arcadia_Thread_setStatus(thread, 0);
  }
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == visibilityDepth);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_LayoutPanelNode_getChildLayoutSlots(thread, panel)[0].visibility ==
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Collapsed);
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)first,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Visible);
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)second,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Visible);
  Arcadia_Engine_UI_LayoutPanelNode_updateLayout(thread, panel);
  Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_UI_WidgetNode*)first)->bottom == 80 &&
    ((Arcadia_Engine_UI_WidgetNode*)second)->bottom == 60);

  // Removal disconnects the geometry observer and clears retained interaction targets.
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)second);
  Arcadia_Engine_UI_Container_removeChild(thread, (Arcadia_Object*)panel, (Arcadia_Object*)second);
  Arcadia_Tests_assertTrue(thread, !second->focused && panel->focusedChild == NULL && panel->layoutDirty);
  Arcadia_Engine_UI_LayoutPanelNode_updateLayout(thread, panel);
  Arcadia_Tests_assertTrue(thread, !panel->layoutDirty);
  Arcadia_Engine_UI_WidgetNode_setSize(thread, (Arcadia_Engine_UI_WidgetNode*)second, 60, 25);
  Arcadia_Tests_assertTrue(thread, !panel->layoutDirty);
  Arcadia_ValueStack_popValues(thread, 1);

  Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_Container_getChildCount(thread, (Arcadia_Object*)panel) == 1);
  Arcadia_ValueStack_popValues(thread, 306);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base);
}

int
Arcadia_Engine_UI_Tests_layoutPanelInput
  (
    void
  )
{ return Arcadia_Tests_safeExecute(testInput) ? EXIT_SUCCESS : EXIT_FAILURE; }

static Arcadia_BooleanValue
captureKeyboard
  (
    Arcadia_Thread* thread,
    Arcadia_Object* owner,
    Arcadia_Engine_Input_KeyboardKeyEvent* event
  )
{
  Arcadia_Engine_UI_CanvasNode* canvas = (Arcadia_Engine_UI_CanvasNode*)owner;
  if (event->action == Arcadia_Engine_Input_KeyboardKeyAction_Pressed) {
    Arcadia_Engine_UI_CanvasNode_suppressKeyboardRelease(thread, canvas, event->key);
    Arcadia_Engine_UI_CanvasNode_endInputCapture(thread, canvas, owner);
  }
  return Arcadia_BooleanValue_True;
}

static Arcadia_BooleanValue
captureMouse
  (
    Arcadia_Thread* thread,
    Arcadia_Object* owner,
    Arcadia_Engine_Input_MouseButtonEvent* event
  )
{
  return Arcadia_BooleanValue_True;
}

static void
click
  (
    Arcadia_Thread* thread,
    Arcadia_Object* target,
    Arcadia_Integer32Value x,
    Arcadia_Integer32Value y
  )
{
  Arcadia_Engine_Input_MouseButtonEvent* press = Arcadia_Engine_Input_MouseButtonEvent_create(thread,
    1, Arcadia_Engine_Input_MouseButtonAction_Pressed, 0, x, y);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)press);
  Arcadia_Engine_UI_PointerInput_handleMouseButtonEvent(thread, target, press);
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_Engine_Input_MouseButtonEvent* release = Arcadia_Engine_Input_MouseButtonEvent_create(thread,
    2, Arcadia_Engine_Input_MouseButtonAction_Released, 0, x, y);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)release);
  Arcadia_Engine_UI_PointerInput_handleMouseButtonEvent(thread, target, release);
  Arcadia_ValueStack_popValues(thread, 1);
}

static void
testTextRouting
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  for (unsigned i = 0; i < 300; ++i) Arcadia_ValueStack_pushNatural8Value(thread, 77);
  Arcadia_Engine* engine = Arcadia_Engine_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)engine);
  engine->visualsNodeFactory = (Arcadia_Engine_NodeFactory*)Arcadia_Engine_Visuals_NodeFactory_create(thread);
  Arcadia_Engine_UI_CanvasNode* canvas = Arcadia_Engine_UI_CanvasNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)canvas);
  Arcadia_Engine_UI_CanvasNode_setVisualsCanvasSize(thread, canvas, 100, 100);
  Arcadia_Engine_UI_LayoutPanelNode* panel = Arcadia_Engine_UI_LayoutPanelNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)panel);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)panel, 0, 0, 100, 100);
  panel->lastCanvasHeight = 100.f;
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)canvas, (Arcadia_Object*)panel);

  Arcadia_Engine_UI_ScrollPanelNode* scroll = Arcadia_Engine_UI_ScrollPanelNode_create(thread, 0, 0, 100, 100);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)scroll);
  scroll->lastCanvasHeight = 100.f;
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)panel, (Arcadia_Object*)scroll);

  InputProbe* first = createProbe(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)first);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)first, 0, 0, 40, 40);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)scroll, (Arcadia_Object*)first);
  InputProbe* second = createProbe(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)second);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)second, 50, 0, 40, 40);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)scroll, (Arcadia_Object*)second);

  Arcadia_String* payload = Arcadia_String_createFromCxxString(thread, "\xc3\xa4\xe2\x82\xac\xf0\x9f\x98\x80");
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)payload);
  Arcadia_Engine_Input_TextInputEvent* event = Arcadia_Engine_Input_TextInputEvent_create(thread, 3, payload);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)event);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, NULL, event));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)payload, event));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  click(thread, (Arcadia_Object*)canvas, 10, 90);
  Arcadia_Tests_assertTrue(thread, canvas->focusedChild == (Arcadia_Object*)panel &&
    panel->focusedChild == (Arcadia_Object*)scroll && scroll->focusedChild == (Arcadia_Object*)first);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 1 && second->textCalls == 0 && first->keyboardCalls == 0);
  click(thread, (Arcadia_Object*)canvas, 60, 90);
  Arcadia_Tests_assertTrue(thread, scroll->focusedChild == (Arcadia_Object*)second);
  second->consumeText = Arcadia_BooleanValue_False;
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 1 && second->textCalls == 1);
  second->consumeText = Arcadia_BooleanValue_True;

  Arcadia_Engine_Input_KeyboardKeyEvent* key = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    4, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)key);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, second->keyboardCalls == 1 && second->textCalls == 1);

  Arcadia_SizeValue depth = Arcadia_ValueStack_getSize(thread);
  second->failText = Arcadia_BooleanValue_True;
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, false);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_Thread_getStatus(thread) == Arcadia_Status_OperationFailed);
    Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == depth);
    Arcadia_Thread_setStatus(thread, 0);
  }
  second->failText = Arcadia_BooleanValue_False;
  Arcadia_Tests_assertTrue(thread, second->textCalls == 2);
  Arcadia_Engine_UI_Container_removeChild(thread, (Arcadia_Object*)scroll, (Arcadia_Object*)second);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  click(thread, (Arcadia_Object*)canvas, 10, 90);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 2 && second->textCalls == 2);

  // The modal overlay owns text even if its focused child declines it or
  // dismisses the overlay during the callback.
  Arcadia_Engine_UI_LayoutPanelNode* popup = Arcadia_Engine_UI_LayoutPanelNode_create(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)popup);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)popup, 0, 0, 100, 100);
  popup->lastCanvasHeight = 100.f;
  InputProbe* popupProbe = createProbe(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)popupProbe);
  Arcadia_Engine_UI_WidgetNode_setBounds(thread, (Arcadia_Engine_UI_WidgetNode*)popupProbe, 0, 0, 40, 40);
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)popup, (Arcadia_Object*)popupProbe);
  Arcadia_Engine_UI_CanvasNode_showPopup(thread, canvas, (Arcadia_Object*)popup);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, popupProbe->textCalls == 0 && first->textCalls == 2);
  click(thread, (Arcadia_Object*)canvas, 10, 90);
  popupProbe->consumeText = Arcadia_BooleanValue_False;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, popupProbe->textCalls == 1 && first->textCalls == 2);
  popupProbe->dismissPopup = canvas;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, !canvas->popup && popupProbe->textCalls == 2 && first->textCalls == 2);
  click(thread, (Arcadia_Object*)canvas, 10, 90);

  // Capture is exclusive. A key may end capture before its text arrives.
  Arcadia_Engine_UI_CanvasNode_beginInputCapture(thread, canvas, (Arcadia_Object*)canvas, &captureKeyboard, &captureMouse);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, key));
  Arcadia_Tests_assertTrue(thread, !canvas->captureOwner);
  Arcadia_Engine_Input_TextInputEvent* captured = Arcadia_Engine_Input_TextInputEvent_createForKeyPress(thread, 5, payload, key);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)captured);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, captured));
  // A repeat is a distinct press object, even with the same key code.
  Arcadia_Engine_Input_KeyboardKeyEvent* repeat = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    5, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)repeat);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, repeat));
  Arcadia_Engine_Input_TextInputEvent* repeated = Arcadia_Engine_Input_TextInputEvent_createForKeyPress(thread, 5, payload, repeat);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)repeated);
  Arcadia_Engine_Input_KeyboardKeyEvent* release = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    6, Arcadia_Engine_Input_KeyboardKeyAction_Released, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)release);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, release));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, captured));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 2 && first->keyboardCalls == 0);
  // Both outstanding commits survive collection and must be suppressed,
  // even when delivered in reverse order after a second capture.
  Arcadia_Engine_Input_KeyboardKeyEvent* next = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    7, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)next);
  Arcadia_Engine_UI_CanvasNode_beginInputCapture(thread, canvas, (Arcadia_Object*)canvas, &captureKeyboard, &captureMouse);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, next));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, release));
  Arcadia_Engine_Input_TextInputEvent* nextText = Arcadia_Engine_Input_TextInputEvent_createForKeyPress(thread, 8, payload, next);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)nextText);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, nextText));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, repeated));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, captured));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 2 && first->keyboardCalls == 0);
  Arcadia_ValueStack_popValues(thread, 2);
  // A new physical press of the same key after release is not suppressed.
  Arcadia_Engine_Input_KeyboardKeyEvent* fresh = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    9, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)fresh);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_KeyboardInput_handleKeyboardKeyEvent(thread, (Arcadia_Object*)canvas, fresh));
  Arcadia_Tests_assertTrue(thread, first->keyboardCalls == 1);
  Arcadia_Engine_Input_TextInputEvent* freshText = Arcadia_Engine_Input_TextInputEvent_createForKeyPress(thread, 10, payload, fresh);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)freshText);
  // Restore a second focus target. Ordinary commits follow focus at dispatch;
  // suppressed commits never fall through to the new target.
  Arcadia_Engine_UI_Container_addChild(thread, (Arcadia_Object*)scroll, (Arcadia_Object*)second);
  click(thread, (Arcadia_Object*)canvas, 60, 90);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, repeated));
  Arcadia_Tests_assertTrue(thread, second->textCalls == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, freshText));
  Arcadia_Tests_assertTrue(thread, second->textCalls == 3);
  Arcadia_ValueStack_popValues(thread, 2);
  Arcadia_Engine_UI_Container_removeChild(thread, (Arcadia_Object*)scroll, (Arcadia_Object*)second);
  click(thread, (Arcadia_Object*)canvas, 10, 90);
  // An unrelated standalone commit still reaches the restored focus.
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 3);

  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)scroll,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Hidden);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)scroll,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Visible);
  click(thread, (Arcadia_Object*)canvas, 10, 90);
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)scroll,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Collapsed);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Engine_UI_LayoutPanelNode_setChildVisibility(thread, panel, (Arcadia_Object*)scroll,
    Arcadia_Engine_UI_StackLayoutSlotVisibility_Visible);
  click(thread, (Arcadia_Object*)canvas, 10, 90);
  first->removeFrom = (Arcadia_Object*)scroll;
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, scroll->focusedChild == NULL && first->textCalls == 4);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Engine_UI_Container_removeChild(thread, (Arcadia_Object*)panel, (Arcadia_Object*)scroll);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_UI_TextInput_route(thread, (Arcadia_Object*)canvas, event));
  Arcadia_Tests_assertTrue(thread, first->textCalls == 4 && second->textCalls == 3);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base + 315);
  Arcadia_ValueStack_popValues(thread, 315);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base);
}

int
Arcadia_Engine_UI_Tests_textInputRouting
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(testTextRouting) ? EXIT_SUCCESS : EXIT_FAILURE;
}
