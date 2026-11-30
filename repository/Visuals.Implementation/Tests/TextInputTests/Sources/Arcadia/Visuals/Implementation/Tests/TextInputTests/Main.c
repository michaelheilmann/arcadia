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
#include "Arcadia/Visuals/Implementation/OpenGL4/WGL/TextInputDecoder.h"
#include "Arcadia/Visuals/Implementation/OpenGL4/TextInputPayload.h"
#include "Arcadia/Visuals/Implementation/Configure.h"
#include <stdlib.h>
#include <string.h>

#if Arcadia_Engine_Visuals_Implementation_Configuration_OpenGL4_Backend_Enabled && \
    Arcadia_Engine_Visuals_Implementation_Configuration_OperatingSystem == Arcadia_Engine_Visuals_Implementation_Configuration_OperatingSystem_Linux
  #define ARCADIA_TEST_GLX (1)
  #include "Arcadia/Visuals/Implementation/OpenGL4/GLX/TextInput.h"
  #include <X11/keysym.h>
  #include <locale.h>
#else
  #define ARCADIA_TEST_GLX (0)
#endif

static void
testDecoder
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_WGL_TextInputDecoder a, b;
  Arcadia_WGL_TextInputDecoder_reset(&a);
  Arcadia_WGL_TextInputDecoder_reset(&b);
  Arcadia_Natural32Value scalar = 0;
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0x61, 1, &scalar) == 1 && scalar == 0x61);
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0xe4, 3, &scalar) == 3 && scalar == 0xe4);
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0x20ac, 1, &scalar) == 1 && scalar == 0x20ac);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd83d, 2, &scalar));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&b, 0xde00, 2, &scalar));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0xde00, 2, &scalar) == 2 && scalar == 0x1f600);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd800, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0xdc00, 1, &scalar) == 1 && scalar == 0x10000);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xdbff, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0xdfff, 1, &scalar) == 1 && scalar == 0x10ffff);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd800, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0x61, 1, &scalar) == 1 && scalar == 0x61);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xdc00, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd800, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd83d, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0xde00, 2, &scalar) == 1 && scalar == 0x1f600);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd83d, 1, &scalar));
  Arcadia_WGL_TextInputDecoder_reset(&a);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xde00, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0x10000, 1, &scalar));
  for (Arcadia_Natural32Value i = 0; i < 0x20; ++i) {
    Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, i, 1, &scalar));
  }
  for (Arcadia_Natural32Value i = 0x7f; i <= 0x9f; ++i) {
    Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, i, 1, &scalar));
  }
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feed(&a, 0x20, 0, &scalar) == 1 && scalar == 0x20);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xd83d, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_feedScalar(&a, 0x1f600, 4, &scalar) == 4 && scalar == 0x1f600);
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feed(&a, 0xde00, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feedScalar(&a, 0xd800, 1, &scalar));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_feedScalar(&a, 0x110000, 1, &scalar));
}

static void
testOrigin
  (
    Arcadia_Thread* thread
  )
{
  // Metadata is corroboration only, after the queue/window ownership checks.
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_matchesOrigin(0x001e0001, 0x401e0003));
  Arcadia_Tests_assertTrue(thread, Arcadia_WGL_TextInputDecoder_matchesOrigin(0x011c0001, 0x011c0001));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_matchesOrigin(0x001e0001, 0x00300001));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_matchesOrigin(0x001c0001, 0x011c0001));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_matchesOrigin(0, 0));
  Arcadia_Tests_assertTrue(thread, !Arcadia_WGL_TextInputDecoder_matchesOrigin(0x001e0001, 0));
}

static void
testPayload
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  for (Arcadia_SizeValue i = 0; i < 300; ++i) {
    Arcadia_ValueStack_pushNatural8Value(thread, 77);
  }
  // Explicit length, no terminator required; embedded editing controls
  // disappear without losing the adjacent Unicode scalar values.
  char bytes[] = { 'A', '\0', '\t', '\r', (char)0xc3, (char)0xa4,
    (char)0xc2, (char)0x85, (char)0xe2, (char)0x82, (char)0xac,
    (char)0xf0, (char)0x9f, (char)0x98, (char)0x80 };
  static const char expected[] = "A\xc3\xa4\xe2\x82\xac\xf0\x9f\x98\x80";
  Arcadia_String* result = Arcadia_Visuals_TextInputPayload_create(thread, bytes, sizeof(bytes));
  Arcadia_Tests_assertTrue(thread, result != NULL);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)result);
  memset(bytes, 0, sizeof(bytes));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, result, expected, sizeof(expected) - 1));
  Arcadia_ValueStack_popValues(thread, 1);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, NULL, 0));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, "", 0));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, "\r\n\x7f\xc2\x85", 5));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, "\xc0\x80", 2));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, "\xed\xa0\x80", 3));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, "\xe2\x82", 2));
  Arcadia_Tests_assertTrue(thread, !Arcadia_Visuals_TextInputPayload_create(thread, "A\xf4\x90\x80\x80", 5));
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base + 300);
  Arcadia_ValueStack_popValues(thread, 300);
}

#if ARCADIA_TEST_GLX
typedef struct LookupFixture {
  const char* bytes;
  int size;
  Status status;
  int calls;
  int mode;
} LookupFixture;

static int
fakeLookup
  (
    XIC context,
    XKeyPressedEvent* event,
    char* buffer,
    int capacity,
    KeySym* symbol,
    Status* status
  )
{
  LookupFixture* fixture = (void*)context;
  ++fixture->calls;
  *symbol = XK_a;
  if (fixture->mode == 1) {
    *status = XBufferOverflow;
    return capacity; // Invalid overflow result: no progress possible.
  }
  if (fixture->mode == 2 && fixture->calls == 1) {
    *status = XBufferOverflow;
    return capacity + 1; // Force two growth steps.
  }
  if (fixture->size > capacity) {
    *status = XBufferOverflow;
    return fixture->size;
  }
  if (fixture->size > 0) {
    memcpy(buffer, fixture->bytes, (size_t)fixture->size);
  }
  *status = fixture->status;
  return fixture->size;
}

static void
testLookup
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
  XKeyPressedEvent event = { 0 };
  static const char shortText[] = "\xc3\xa4\xe2\x82\xac\xf0\x9f\x98\x80";
  LookupFixture fixture = { shortText, sizeof(shortText) - 1, XLookupBoth, 0, 0 };
  Arcadia_String* result = Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup);
  Arcadia_Tests_assertTrue(thread, result != NULL && fixture.calls == 1);
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, result, shortText, sizeof(shortText) - 1));
  char longText[160];
  for (unsigned i = 0; i < sizeof(longText); i += 4) {
    memcpy(longText + i, "\xf0\x9f\x98\x80", 4);
  }
  fixture = (LookupFixture){ longText, sizeof(longText), XLookupChars, 0, 2 };
  result = Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup);
  Arcadia_Tests_assertTrue(thread, result != NULL && fixture.calls == 3);
  Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)result);
  Arcadia_Tests_assertTrue(thread, !Arcadia_Process_runARMS(Arcadia_Thread_getProcess(thread), false));
  Arcadia_Tests_assertTrue(thread, Arcadia_String_isEqualTo_pn(thread, result, longText, sizeof(longText)));
  Arcadia_ValueStack_popValues(thread, 1);
  fixture = (LookupFixture){ shortText, sizeof(shortText) - 1, XLookupKeySym, 0, 0 };
  Arcadia_Tests_assertTrue(thread, !Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup));
  fixture.status = XLookupNone;
  Arcadia_Tests_assertTrue(thread, !Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup));
  fixture = (LookupFixture){ "", 0, XLookupChars, 0, 0 };
  Arcadia_Tests_assertTrue(thread, !Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup));
  fixture = (LookupFixture){ "\xed\xa0\x80", 3, XLookupChars, 0, 0 };
  Arcadia_Tests_assertTrue(thread, !Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup));
  fixture = (LookupFixture){ shortText, sizeof(shortText) - 1, XLookupChars, 0, 1 };
  Arcadia_Tests_assertTrue(thread, !Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup) && fixture.calls == 1);
  fixture = (LookupFixture){ longText, sizeof(longText), XLookupKeySym, 0, 0 };
  Arcadia_Tests_assertTrue(thread, !Arcadia_GLX_TextInput_lookup(thread, (XIC)&fixture, &event, &fakeLookup) && fixture.calls == 2);
  Arcadia_Tests_assertTrue(thread, Arcadia_ValueStack_getSize(thread) == base);
}

static int
runLookup
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(testLookup) ? EXIT_SUCCESS : EXIT_FAILURE;
}
#endif

static int
runOrigin
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(testOrigin) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runPayload
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(testPayload) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int
runDecoder
  (
    void
  )
{
  return Arcadia_Tests_safeExecute(testDecoder) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int
main
  (
    int argc,
    char** argv
  )
{
  static const Arcadia_Testing_Case cases[] = {
    { "WglDecoder", &runDecoder },
    { "WglOrigin", &runOrigin },
    { "NativePayload", &runPayload },
#if ARCADIA_TEST_GLX
    { "GlxLookup", &runLookup },
#endif
  };
  return Arcadia_Testing_runSuite(argc, argv, cases, sizeof(cases) / sizeof(cases[0]));
}
