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

#include "Arcadia/Engine/Tests/InputEvents/Cases.h"
#include "Arcadia/Engine/Include.h"

static void
expectFailure
  (
    Arcadia_Thread* thread,
    Arcadia_Value* args,
    Arcadia_Natural8Value count,
    Arcadia_Status expected
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    for (Arcadia_Natural8Value i = 0; i < count; ++i) {
      Arcadia_ValueStack_pushValue(thread, &args[i]);
    }
    Arcadia_ValueStack_pushNatural8Value(thread, count);
    _Arcadia_EndCreate0(thread, _Arcadia_Engine_Input_TextInputEvent_getType(thread), base);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_BooleanValue_False);
  } else {
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Tests_assertTrue(thread, Arcadia_Thread_getStatus(thread) == expected);
    Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base);
    Arcadia_Thread_setStatus(thread, 0);
  }
}

static void
test
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  for (Arcadia_SizeValue i = 0; i < 300; ++i) {
    Arcadia_ValueStack_pushNatural8Value(thread, 0);
  }
  // A, U+00E4, U+20AC and U+1F600 in one committed string.
  static char const bytes[] = "A\xc3\xa4\xe2\x82\xac\xf0\x9f\x98\x80";
  Arcadia_Natural64Value timestamps[] = { 0, 1, Arcadia_Natural64Value_Maximum };
  for (Arcadia_SizeValue i = 0; i < sizeof(timestamps) / sizeof(timestamps[0]); ++i) {
    Arcadia_String* text = Arcadia_String_createFromCxxString(thread, bytes);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
    Arcadia_WeakReference* weak = Arcadia_WeakReference_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)text));
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)weak);
    Arcadia_Engine_Input_TextInputEvent* event = Arcadia_Engine_Input_TextInputEvent_create(thread, timestamps[i], text);
    // Replace the independent string root with the weak observer, then replace
    // the old observer slot with the event: only the event retains the text.
    Arcadia_Value weakValue = Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)weak);
    Arcadia_Value eventValue = Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)event);
    Arcadia_ValueStack_setValue(thread, 1, &weakValue);
    Arcadia_ValueStack_setValue(thread, 0, &eventValue);
    Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
    Arcadia_Value observed = Arcadia_WeakReference_getValue(thread, weak);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isObjectReferenceValue(&observed));
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_getObjectReferenceValue(&observed) == (Arcadia_Object*)text);
    Arcadia_Tests_assertTrue(thread, Arcadia_Engine_Input_TextInputEvent_getText(thread, event) == text);
    Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_Input_TextInputEvent_getOriginatingKeyPress(thread, event));
    Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, text, bytes, sizeof(bytes) - 1));
    Arcadia_Tests_assertTrue(thread, ((Arcadia_Engine_Event*)event)->timestamp == timestamps[i]);
    Arcadia_Tests_assertTrue(thread, Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)event, _Arcadia_Engine_Event_getType(thread)));
    Arcadia_Tests_assertTrue(thread, !Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)event, _Arcadia_Engine_Input_KeyboardKeyEvent_getType(thread)));
    Arcadia_ValueStack_popValues(thread, 1);
    Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
    observed = Arcadia_WeakReference_getValue(thread, weak);
    Arcadia_Tests_assertTrue(thread, Arcadia_Value_isVoidValue(&observed));
    Arcadia_ValueStack_popValues(thread, 1);
  }

  Arcadia_String* empty = Arcadia_String_createEmpty(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)empty);
  Arcadia_Value args[] = {
    Arcadia_Value_makeNatural64Value(0),
    Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)empty),
    Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void),
  };
  expectFailure(thread, args, 0, Arcadia_Status_NumberOfArgumentsInvalid);
  expectFailure(thread, args, 1, Arcadia_Status_NumberOfArgumentsInvalid);
  expectFailure(thread, args, 3, Arcadia_Status_ArgumentValueInvalid);
  expectFailure(thread, args, 2, Arcadia_Status_ArgumentValueInvalid);
  args[1] = Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
  expectFailure(thread, args, 2, Arcadia_Status_ArgumentValueInvalid);
  args[1] = Arcadia_Value_makeNatural32Value(1);
  expectFailure(thread, args, 2, Arcadia_Status_ArgumentTypeInvalid);
  args[0] = Arcadia_Value_makeNatural32Value(1);
  expectFailure(thread, args, 2, Arcadia_Status_ArgumentTypeInvalid);
  Arcadia_ValueStack_popValues(thread, 1);
  static const Arcadia_Natural8Value malformed[][4] = {
    { 0xc0, 0x80, 0, 0 }, { 0xed, 0xa0, 0x80, 0 },
    { 0xe2, 0x82, 0, 0 }, { 0xf4, 0x90, 0x80, 0x80 },
  };
  static const Arcadia_SizeValue lengths[] = { 2, 3, 2, 4 };
  for (Arcadia_SizeValue i = 0; i < sizeof(lengths) / sizeof(lengths[0]); ++i) {
    Arcadia_JumpTarget jump;
    Arcadia_Thread_pushJumpTarget(thread, &jump);
    if (Arcadia_JumpTarget_save(&jump)) {
      Arcadia_RuntimeUTF8String_create(thread, malformed[i], lengths[i]);
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertTrue(thread, false);
    } else {
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_Tests_assertTrue(thread, Arcadia_Thread_getStatus(thread) == Arcadia_Status_EncodingInvalid);
      Arcadia_Thread_setStatus(thread, 0);
    }
  }
  Arcadia_String* text = Arcadia_String_createFromCxxString(thread, bytes);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)text);
  Arcadia_Engine_Input_KeyboardKeyEvent* press = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    9, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)press);
  Arcadia_WeakReference* weak = Arcadia_WeakReference_create(thread, Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)press));
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)weak);
  Arcadia_Engine_Input_TextInputEvent* event = Arcadia_Engine_Input_TextInputEvent_createForKeyPress(thread, 10, text, press);
  Arcadia_Value weakValue = Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)weak);
  Arcadia_Value eventValue = Arcadia_Value_makeObjectReferenceValue((Arcadia_Object*)event);
  Arcadia_ValueStack_setValue(thread, 2, &weakValue);
  Arcadia_ValueStack_setValue(thread, 1, &eventValue);
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Value observed = Arcadia_WeakReference_getValue(thread, weak);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isObjectReferenceValue(&observed));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_Input_TextInputEvent_getOriginatingKeyPress(thread, event) == (Arcadia_Engine_Input_KeyboardKeyEvent*)Arcadia_Value_getObjectReferenceValue(&observed));
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, Arcadia_Engine_Input_TextInputEvent_getText(thread, event), bytes, sizeof(bytes) - 1));
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  observed = Arcadia_WeakReference_getValue(thread, weak);
  Arcadia_Tests_assertTrue(thread, Arcadia_Value_isVoidValue(&observed));
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base + 300);
  Arcadia_ValueStack_popValues(thread, 300);

  // The FIFO queue is the only strong root for the three event objects.
  Arcadia_Engine* engine = Arcadia_Engine_getOrCreate(thread);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)engine);
  Arcadia_String* queuedText = Arcadia_String_createFromCxxString(thread, bytes);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)queuedText);
  Arcadia_Engine_Input_KeyboardKeyEvent* queuedPress = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    20, Arcadia_Engine_Input_KeyboardKeyAction_Pressed, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)queuedPress);
  Arcadia_Engine_Input_TextInputEvent* queuedCommit = Arcadia_Engine_Input_TextInputEvent_createForKeyPress(thread, 21, queuedText, queuedPress);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)queuedCommit);
  Arcadia_Engine_Input_KeyboardKeyEvent* queuedRelease = Arcadia_Engine_Input_KeyboardKeyEvent_create(thread,
    22, Arcadia_Engine_Input_KeyboardKeyAction_Released, Arcadia_Engine_Input_KeyboardKey_A);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)queuedRelease);
  Arcadia_Engine_enqueEvent(thread, engine, (Arcadia_Engine_Event*)queuedPress);
  Arcadia_Engine_enqueEvent(thread, engine, (Arcadia_Engine_Event*)queuedCommit);
  Arcadia_Engine_enqueEvent(thread, engine, (Arcadia_Engine_Event*)queuedRelease);
  Arcadia_ValueStack_popValues(thread, 4);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_dequeEvent(thread, engine) == (Arcadia_Engine_Event*)queuedPress);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Engine_Event* dequeued = Arcadia_Engine_dequeEvent(thread, engine);
  Arcadia_Tests_assertTrue(thread, dequeued == (Arcadia_Engine_Event*)queuedCommit);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)dequeued);
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_Input_TextInputEvent_getOriginatingKeyPress(thread, queuedCommit) == queuedPress);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread,
    Arcadia_Engine_Input_TextInputEvent_getText(thread, queuedCommit), bytes, sizeof(bytes) - 1));
  Arcadia_Tests_assertTrue(thread, Arcadia_Engine_dequeEvent(thread, engine) == (Arcadia_Engine_Event*)queuedRelease);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Engine_dequeEvent(thread, engine));
  Arcadia_ValueStack_popValues(thread, 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base);
}

int
Arcadia_Engine_Tests_InputEvents_textInputEvent
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(test) ? EXIT_SUCCESS : EXIT_FAILURE;
}
