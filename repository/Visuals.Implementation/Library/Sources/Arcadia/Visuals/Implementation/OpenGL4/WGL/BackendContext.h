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

#if !defined(ARCADIA_ENGINE_VISUALS_IMPLEMENTATION_OPENGL4_WGL_BACKENDCONTEXT_H_INCLUDED)
#define ARCADIA_ENGINE_VISUALS_IMPLEMENTATION_OPENGL4_WGL_BACKENDCONTEXT_H_INCLUDED

#include "Arcadia/Visuals/Implementation/OpenGL4/BackendContext.h"
#include "Arcadia/Visuals/Implementation/OpenGL4/WGL/SystemWindow.h"
#include "Arcadia/Visuals/Implementation/OpenGL4/Functions.h"
#include "Arcadia/Visuals/Implementation/OpenGL4/WGL/Functions.h"

typedef struct Arcadia_Engine_Visuals_Implementation_NodeFactory Arcadia_Engine_Visuals_Implementation_NodeFactory;

#if !defined(WIN32_LEAN_AND_MEAN)
  #define WIN32_LEAN_AND_MEAN
#endif
#if !defined(NOCOMM)
  #define NOCOMM
#endif
#include <Windows.h>

/// The type of the WGL_EXT_swap_control function 'wglSwapIntervalEXT'.
/// @see https://registry.khronos.org/OpenGL/extensions/EXT/WGL_EXT_swap_control.txt
typedef BOOL (APIENTRY *Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_SwapIntervalEXTFunction)(int);

/// The system maintains
/// - a window class for all window
/// - a pixel format for all window
/// - a system window (with the default window classs)
/// - an HGLRC window (compatible with the system window)
///   This context is attached to actual windows on demand
/// - an OpenGL4 context
///
/// @code
/// class Arcadia.Visuals.Implementation.OpenGL4.WGL.BackendContext extends Arcadia.Visuals.BackendContext {
///   constructor()
/// }
/// @endcode
Arcadia_declareObjectType(u8"Arcadia.Engine.Visuals.Implementation.OpenGL4.WGL.BackendContext", Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContext,
                          u8"Arcadia.Engine.Visuals.Implementation.OpenGL4.BackendContext");

struct Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContextDispatch {
  Arcadia_Engine_Visuals_Implementation_OpenGL4_BackendContextDispatch _parent;
};

struct Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContext {
  Arcadia_Engine_Visuals_Implementation_OpenGL4_BackendContext _parent;
  // The instance handle of the process.
  HINSTANCE instanceHandle;
  // The atom of the window class used for window backends.
  ATOM classAtom;
  // The name of the window class used for window backends.
  wchar_t* className;
  // The window callback procedure of the window class used for window backends.
  WNDPROC defaultWindowCallbackProcedure;
  // Only set while pumping one explicitly translated keyboard message.
  HWND translationWindow;
  Arcadia_Engine_Input_KeyboardKeyEvent* translationPress;
  Arcadia_BooleanValue dispatchingTranslatedCharacter;
  // The WGL/OpenGL system-wide pixel format indexused for window backends.
  int pixelFormatIndex;
  // The WGL/OpenGL system-wide window.
  Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_SystemWindow* systemWindow;
  // The WGL/OpenGL system-wide resource context handle.
  HGLRC glResourceContextHandle;
  // The WGL/OpenGL driver library handle.That is, the handle to OPENGL32.DLL.
  HANDLE glDriverLibrary;
  // The WGL_EXT_swap_control function 'wglSwapIntervalEXT'. NULL if the extension is unavailable.
  Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_SwapIntervalEXTFunction swapIntervalEXT;
  // #true if 'swapIntervalEXT' has been looked up already. The extension cannot appear after
  // 'glResourceContextHandle' has been created, hence a failed lookup is not repeated.
  Arcadia_BooleanValue swapIntervalEXTResolved;
  // The minimum swap interval as requested by a window backend. 0 presents as fast as rendering completes,
  // 1 presents synchronized with the vertical blanking interval.
  int swapInterval;
  // The swap interval that has last been passed to 'swapIntervalEXT' for 'glResourceContextHandle'.
  // Negative if 'swapInterval' has not been applied to 'glResourceContextHandle' yet.
  int appliedSwapInterval;

  /// The WGL functions available to us.
  _Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_Functions _functionsWGL;
  /// The OpenGL functions available to us.
  _Arcadia_Engine_Visuals_Implementation_OpenGL4_Functions _functions;
};

Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContext*
Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContext_create
  (
    Arcadia_Thread* thread
  );

Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContext*
Arcadia_Engine_Visuals_Implementation_OpenGL4_WGL_BackendContext_getOrCreate
  (
    Arcadia_Thread* thread
  );

#endif // ARCADIA_ENGINE_VISUALS_IMPLEMENTATION_OPENGL4_WGL_BACKENDCONTEXT_H_INCLUDED
