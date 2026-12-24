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

#if !defined(ARCADIA_GAMES_ANIMA_OPTIONSSCENE_H_INCLUDED)
#define ARCADIA_GAMES_ANIMA_OPTIONSSCENE_H_INCLUDED

#include "Arcadia/Games/Anima/MenuScene.h"

Arcadia_declareObjectType(u8"Arcadia.Games.Anima.OptionsScene", Arcadia_Games_Anima_OptionsScene,
                          u8"Arcadia.Engine.Scene");

struct Arcadia_Games_Anima_OptionsSceneDispatch {
  Arcadia_Engine_SceneDispatch _parent;
};

struct Arcadia_Games_Anima_OptionsScene {
  Arcadia_Engine_Scene _parent;
  // Retain the shared presentation and settings transaction state.
  Arcadia_Games_Anima_MenuScene* menu;
};

Arcadia_Games_Anima_OptionsScene*
Arcadia_Games_Anima_OptionsScene_create
  (
    Arcadia_Thread* thread,
    Arcadia_Games_Anima_MenuScene* menu
  );

#endif // ARCADIA_GAMES_ANIMA_OPTIONSSCENE_H_INCLUDED
