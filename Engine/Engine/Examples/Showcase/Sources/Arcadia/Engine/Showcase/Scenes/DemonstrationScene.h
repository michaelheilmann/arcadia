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

#if !defined(ARCADIA_ENGINE_SHOWCASE_SCENES_DEMONSTRATIONSCENE_H_INCLUDED)
#define ARCADIA_ENGINE_SHOWCASE_SCENES_DEMONSTRATIONSCENE_H_INCLUDED

#include "Arcadia/Engine/Include.h"
#include "Arcadia/ADL/Include.h"
#include "Arcadia/Engine/UI/Include.h"
#include "Arcadia/Engine/Showcase/Navigation/Viewer3D.h"

Arcadia_declareObjectType(u8"Arcadia.Engine.Showcase.DemonstrationScene", Arcadia_Engine_Showcase_DemonstrationScene,
                          u8"Arcadia.Engine.Scene");

struct Arcadia_Engine_Showcase_DemonstrationSceneDispatch {
  Arcadia_Engine_SceneDispatch parent;
};

struct Arcadia_Engine_Showcase_DemonstrationScene {
  Arcadia_Engine_Scene parent;

  // @todo This is should be inter-scene not intra-scene.
  Arcadia_ADL_Definitions* definitions;

  // The viewport.
  Arcadia_Engine_Visuals_ViewportNode* viewportNode;
  // A single camera, re-attached to the respective viewport / model combination for rendering.
  Arcadia_Engine_Visuals_CameraNode* cameraNode;
  // A single context, re-update with the information for the respective viewport / model combination for rendering.
  Arcadia_Engine_Visuals_EnterPassNode* enterPassNode;

  // The navigation demonstration model and procedural-geometry demonstration.
  Arcadia_Engine_Visuals_ModelNode* modelNode;
  Arcadia_Engine_Visuals_ModelNode* geometryModels[3];
  Arcadia_Engine_UI_CanvasNode* showcaseCanvasNode;
  Arcadia_Engine_UI_SegmentedChoiceNode* showcaseChoiceNode;
  Arcadia_Engine_UI_SliderNode* showcaseSizeNode;
  Arcadia_Engine_UI_SliderNode* showcaseSegmentsNode;
  Arcadia_Engine_UI_LabelNode* showcaseFpsLabel;
  Arcadia_Natural32Value showcaseIndex;
  Arcadia_BooleanValue geometryMode;
  Arcadia_BooleanValue showcaseLooking;
  Arcadia_BooleanValue showcaseDirty[3];
  Arcadia_Engine_FPSCounter fpsCounter;
  Arcadia_Integer32Value showcaseLastFps;
  Arcadia_Integer32Value showcaseFpsCanvasWidth;
  Arcadia_Integer32Value showcaseFpsCanvasHeight;

  // The 'W' (index 0), 'A' (index 1), 'S' (index 2), and 'D' (index 3) latches.
  // The 'Q' (index 4) and 'E' (index 5) latches.
  Arcadia_BooleanValue latches[6];
  struct {
    struct {
      Arcadia_Real32Value x;
      Arcadia_Real32Value y;
    } oldPosition;
    struct {
      Arcadia_Real32Value x;
      Arcadia_Real32Value y;
    } delta;
    Arcadia_BooleanValue inWindow;
  } mouse;
  // The orientation of the viewer as Euler angles in degrees, in the order yaw, pitch,
  // and roll. The orientation is rebuilt from these three angles on every update as
  // Ry(yaw) * Rx(pitch) * Rforward(roll), rather than accumulated as a sequence of
  // incremental rotations about the viewer's own axes, so that combined yaw and pitch
  // cannot introduce a roll, and pitch cannot turn past vertical.
  struct {
    Arcadia_Real32Value yaw;
    Arcadia_Real32Value pitch;
    Arcadia_Real32Value roll;
  } orientation;

  // The sound source for some background sound effects.
  Arcadia_Engine_Audials_SoundSourceNode* soundSourceNode;

  // The user interface.
  Arcadia_Engine_UI_CanvasNode* uiCanvasNode;

  Arcadia_Engine_Showcase_Navigation_Viewer3D* viewer3D;
};

Arcadia_Engine_Showcase_DemonstrationScene*
Arcadia_Engine_Showcase_DemonstrationScene_create
  (
    Arcadia_Thread* thread,
    Arcadia_Engine* engine,
    Arcadia_Engine_SceneManager* sceneManager
  );

#endif // ARCADIA_ENGINE_SHOWCASE_SCENES_DEMONSTRATIONSCENE_H_INCLUDED
