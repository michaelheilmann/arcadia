# AGENTS.md

## Responsibilities

- Showcase is an interactive engine example (`Engine/Engine/Examples/Showcase`, target `Arcadia.Engine.Examples.Showcase`).
- Demonstrate and manually evaluate engine capabilities in controlled, reproducible demonstrations. Provide scene selection, demonstration-specific controls, navigation, FPS diagnostics and screenshots.
- Use the engine's existing application, scene, rendering, audio and input services. Reusable engine functionality belongs in its owning library; automated tests belong in the relevant test suites. Do not introduce game-specific logic or turn this application into a general-purpose editor.
- Shared build, assets and scene-loop rules are in the [example guide](../AGENTS.md).

## Build And Test

- Build target: `Arcadia.Engine.Examples.Showcase`.
- Retain the legacy configuration directory `<config-dir>/FreeFlyCameraExample/Configuration.txt` to preserve existing settings.
- Verify startup, demonstration switching, geometry controls, navigation, F12 screenshots, resize, audio and shutdown on an available backend. Run from the binary directory containing Assets.

## Repository Shape

- `Sources/Arcadia/Engine/Showcase/Main.c` is the entry point; the local Application owns lifecycle, scene manager and application-wide keyboard dispatch.
- The initial logo scene transitions to DemonstrationScene. Its geometry mode starts by default; G switches between geometry and the original navigation demonstration. Escape returns from geometry to navigation, then quits.
- DemonstrationScene owns the current feature-specific model and controls. The modes share rendering resources, ambience and navigation state for compatibility; future independent demonstrations should be separate scenes where practical.
- `Sources/Arcadia/Engine/Showcase/Navigation/` contains the example-local Viewer3D and movement/orientation input event types.

## Assets

- Preserve existing ADL names and runtime-relative paths, including legacy MainMenuScene asset names, unless deliberately migrating assets and all references.
