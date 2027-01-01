# Typed appearance and state resolution

**Status:** design proposal; maintainer acceptance required. [#358](https://github.com/michaelheilmann/arcadia-alm/issues/358), parent [#357](https://github.com/michaelheilmann/arcadia-alm/issues/357).
**Baseline:** d5030806e530a448bfa700739c23733d0c61e801.
**Architecture context:** [parent proposal at its published revision](https://github.com/michaelheilmann/arcadia/blob/adeb94ec6aebc265b8a6590073d1c85ae3dff2da/Engine/UI/Documentation/Declarative-UI-Architecture.md).

## Scope

Specify a bounded paint-only resolver before changing ButtonNode or ADL. Appearance is not behavior: activation, focus, selection, text content, enabled state, pointer capture and hit testing belong to the instance or its controller. A style cannot write them. No CSS parser, selector, cascade, implicit inheritance, arbitrary predicate, style graph or layout-changing state variant is proposed for this slice.

## Existing contracts

At the baseline, Engine/UI/Library/Sources/Arcadia/Engine/UI/Nodes/ButtonNode.c and .h hold enabled, pressed, selected, hovered and focused separately. updateVertices selects exactly one branch, in that order (disabled means !enabled); selected uses pressedBackgroundColor. getReferenceColor leaves the normal color unchanged if the selected reference is absent. A missing higher-priority state therefore does NOT fall through to a lower-priority state. setEnabled clears hover, press and focus on disable but preserves selection and emits enabledChanged. activateImpl checks enabled. Rendering updates vertices and label quads on every render; label color is opaque white, border RGB is static and width is clamped at half the smaller actual dimension. Geometry and label resources are instance-owned.

ADL/Library/Sources/Arcadia/ADL/Definitions/UI/ButtonReader.module.c accepts a required normal color and four optional colors, each named or inline. Omitted states alias the normal reference, including inline normal colors. Defaults are pixelSize 24, borderWidth 0, border RGB (87,104,118). ButtonDefinition.pdl and ButtonDefinitionRuntime.c use optional Reference objects and native linking with ColorDefinition type checks. Programmatic definitions can have absent optional references. Preserve linking order and legacy error behavior; do not make a new resolver responsible for repairing invalid assets.

## Proposed typed vocabulary

| Property | Type | Initial default for button | Invalidation |
| --- | --- | --- | --- |
| backgroundColor | opaque RGB8 | consumer-provided normal color | paint |
| foregroundColor | opaque RGB8 | white | paint |
| borderColor | opaque RGB8 | (87,104,118) | paint |
| focusIndicator | None or SolidColor(RGB8) | None in legacy adapter | paint |

These are conceptual names, not registered ADL properties. RGB8 matches current ColorDefinition; no implicit alpha conversion or new ADL color representation. Focus indicator describes a visual channel, not focus eligibility. Its geometry must be agreed with #320 before rendering it; #359 may test resolution without painting a new outline. Existing borderWidth and font pixelSize remain existing geometry inputs. Future font identity and size (#355/#299/#356), padding, edge widths, rounding, margins, clipping and sizing (#320) are deliberately outside the initial resolver. State changes must not implicitly change measurement. Icons and text content belong to composition, not the initial style value.

## Definitions and resolution

A style is an immutable record containing a partial base property map and at most one partial map for each of Focused, Hovered, Selected, Pressed and Disabled. A theme is an immutable map from explicit role identifiers to styles. An instance may specify one role, one explicit style and one local partial style. No role is inferred from node name/type. Each published theme/style is a validated snapshot; definitions cannot reference other styles in this subset. Named style references and role mappings refer to leaf styles only. Reject any attempted extension, parent or recursive role mapping, even if acyclic. This removes graph traversal and cycle ambiguity; a later extension needs its own contract.

Resolve a complete base B by overlaying consumer defaults, role base, explicit base, local base in that order. Resolve state maps in increasing priority Focused, Hovered, Selected, Pressed, Disabled; within each active state overlay role, explicit and local maps in that order. Priority of a state outranks source priority of another state, so local hover cannot defeat explicit disabled. A property absent in an overlay leaves its previous value intact. Base overrides do not suppress state variants; authors may supply local variants to override them.

Three conceptual entry forms are available: absent (no opinion), Value(typed value), ResetToBase (state maps only). ResetToBase writes B[property], not the engine default or the immediately preceding state. Reject ResetToBase in base maps. None is a concrete typed value only for focusIndicator; neither None nor Void is a generic reset. Reject duplicates rather than depending on map iteration order. Reject unknown property/state names, wrong tags, out-of-range values and unsupported compound predicates. No syntax is assigned here.

```text
defaults -> role base -> explicit base -> local base -> B
                                                      |
                                                      v
                                                copy of B
                                                      |
                     matching Focused -> Hovered -> Selected
                                 -> Pressed -> Disabled
                     within each: role -> explicit -> local
                                                      |
                                                      v
                                           computed appearance
```

Normalize the resolver input for disabled buttons by suppressing pressed and hovered, independently of selection. Focused is also suppressed for disabled buttons in this proposal; the existing focus owner remains responsible for actual focus cleanup. This normalization does not mutate any state. For enabled instances an independent focusIndicator can coexist with a selected or pressed background. Explicit higher-priority focusIndicator entries may intentionally override it; a background entry alone cannot erase it. No focus indicator is painted for an unfocused or disabled button in this slice, regardless of the computed property. Selection remains independent and persistent across disable/enable. Rendering must not infer state from color.

## Legacy adapter

Adapt only after successful existing ADL link and normal-color validation. Capture the normal color as base and all five state backgrounds as explicit concrete values: use linked state color when present, normal color otherwise; selected uses the pressed value. Omitted state aliases resolve to identical RGB values. Legacy foreground, border and absent focusIndicator are concrete defaults. Legacy mode has no theme role or additional style overrides; migration to styled mode is opt-in. The adapter does not mutate ADL definitions or change public constructors, event dispatch, bounds or focus/capture. Preserve the existing visual result for all reachable legacy states. For artificially injected inconsistent legacy state combinations, disabled still wins for background.

## Examples (conceptual, not ADL)

Given normal background N, role hover H, explicit pressed P and local normal L, the result is L when idle, H when hovered, P when pressed and hovered. If local pressed resets background, the result while pressed is L. If selected sets background S and focused supplies a yellow focus indicator, both S and the focus indicator are resolved simultaneously. Disabled with a concrete background D wins over selected S. A legacy button with missing pressed reference and present hover H resolves N when pressed and hovered, not H.

Accept a known named leaf style; a known role with no explicit style; local RGB8 foreground; a disabled ResetToBase entry; explicit None for focusIndicator. Reject missing requested role/style, a Color reference resolving to another definition type, unknown state, duplicate property in one map, numeric channel 256, Void as a generic reset, reset in a base map, font size in this slice, and a style pointing to itself or another style. A missing optional role assignment is not an unresolved specified role.

## Lifetime, publication and invalidation

Resolve into an instance-owned complete value (scalar copy for the initial vocabulary). Shared definitions contain no instance state, geometry, renderer handles or dirty flags. Keep managed references visited/rooted according to their owner; a temporary candidate must survive collecting validation/resolution operations. Do not retain borrowed pointers into mutable ADL storage; copy RGB values after linking. Keep backend resource lock/ref protocols separate from GC reachability.

Validate the complete candidate theme and all affected bindings before replacing a live snapshot. Failure leaves the previous published theme and computed appearances intact. No callbacks or partially visible writes during validation/publication; use the existing sequential UI update boundary, not a new threading model. A theme change does not recreate widgets or reset focus, selection, signals or text. A diagnostic should identify theme/style/role, property/state, expected and actual type and source location where available; do not invent a status or ADL syntax before #361. Existing reader/link errors remain unchanged.

Compare old and new computed values, not definition pointer identity. Only changed paint properties mark paint dirty; repeated equal input is a no-op. Font and box changes, when separately specified, must mark measure/arrange and dependent paint; input eligibility and capture/focus invalidation remain behavioral and separate. The first prototype may preserve current render-time vertex updates; do not claim a mesh-update optimization without measurement. Test resolver invalidation independently.

## Verification plan

| Case | Expected result |
| --- | --- |
| Four base layers, same property | Local wins; omission leaves prior value |
| Same state, three variant sources | Local wins |
| Local hover and explicit disabled | Disabled wins |
| Missing higher-priority modern variant property | Lower-priority property survives |
| Higher-priority reset | Resolved base value restored |
| Selected + focused + pressed | Highest conflicting fill; independent focus indicator |
| Disabled + selected | Disabled background if specified; selection retained |
| Legacy all 32 Boolean combinations | Reference single-branch oracle, including missing state colors |
| Named/inline normal and omitted state | Same legacy RGB and reference behavior |
| Two instances sharing one style | Independent states and computed values |
| Theme replacement with invalid binding | No partial publication |
| Identical recomputation | No newly dirty property |
| Changed RGB | Paint dirty only; unchanged bounds/input eligibility |
| Disable, keyboard, pointer, selection | Existing event and activation parity |
| GC across candidate resolution/publication | No stale references, leaked roots or shared mutation |

#359 should add a production-linked resolver case and button compatibility regression using existing test discovery; use exact case names from --list. Include representative legacy assets in Controls, and visual inspection of existing border and label colors. #360 owns theme comparison and composition. #361 owns concrete ADL syntax and diagnostic integration; #362 owns implementation. Coordinate #320 before assigning focus indicator geometry or any geometry-affecting property. No new dependency on #320 for scalar resolution itself.

## Decisions for acceptance

Approve or revise the fixed vocabulary, flat explicit role/style model, cross-state versus source precedence, reset semantics, disabled normalization, focus indicator channel and transactional publication. Keep the legacy adapter isolated until opt-in migration. No runtime, parser, generated code, website or existing asset changes in this design issue.
