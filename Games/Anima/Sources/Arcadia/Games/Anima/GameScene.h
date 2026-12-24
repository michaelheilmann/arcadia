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

#if !defined(ARCADIA_GAMES_ANIMA_GAMESCENE_H_INCLUDED)
#define ARCADIA_GAMES_ANIMA_GAMESCENE_H_INCLUDED

#include "Arcadia/Games/Anima/MenuScene.h"

Arcadia_declareObjectType(u8"Arcadia.Games.Anima.GameScene", Arcadia_Games_Anima_GameScene,
                          u8"Arcadia.Engine.Scene");

struct Arcadia_Games_Anima_GameSceneDispatch {
  Arcadia_Engine_SceneDispatch _parent;
};

struct Arcadia_Games_Anima_GameScene {
  Arcadia_Engine_Scene _parent;
  Arcadia_Games_Anima_MenuScene* menu;
  Arcadia_Engine_Visuals_CameraNode* camera;
  Arcadia_Engine_Visuals_ViewportNode* viewport;
  Arcadia_Engine_Visuals_EnterPassNode* pass;
  Arcadia_Engine_Visuals_ModelNode* cube;
  Arcadia_Engine_UI_CanvasNode* canvas;
  Arcadia_Engine_UI_ButtonNode* optionsButton;
  Arcadia_Engine_UI_ButtonNode* quitButton;
  Arcadia_Integer64Value creationTimestamp;
};

Arcadia_Games_Anima_GameScene*
Arcadia_Games_Anima_GameScene_create
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_MenuScene* menu,
    Arcadia_Integer64Value creationTimestamp
  );

#endif // ARCADIA_GAMES_ANIMA_GAMESCENE_H_INCLUDED
