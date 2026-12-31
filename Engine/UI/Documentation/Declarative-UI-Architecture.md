# Declarative and Compositional UI Architecture

**Status:** proposal for maintainer review, not an accepted specification or implemented contract.
**Owner:** Engine UI. [Design issue #357](https://github.com/michaelheilmann/arcadia-alm/issues/357).
**Source baseline:** `d5030806e530a448bfa700739c23733d0c61e801`.

## 1. Purpose

Game interfaces should be composed from a small set of structural, visual and behavioral
primitives. A fantasy inventory and a maintenance terminal may share interaction semantics
without sharing their visual identity. HTML and CSS are useful precedents for separating
structure, appearance and layout. Arcadia does not need a browser, a CSS parser, a DOM
compatibility layer or JavaScript to adopt these principles.

This document concerns the engine, not the fiction-facing presentation of a particular
game. The Production I UI Direction and Engine UI Standard Controls Plan remain consumers
of this architecture.

![Structure, appearance and behavior converge on a composed instance, then measurement, arrangement and painting.](UI-Architecture.svg)

## 2. Existing foundations and limitations

The following observations describe the pinned source baseline, not a runtime test result.

| Facility | Existing foundation | Design opportunity |
| --- | --- | --- |
| Structure | `Container.pdl`, ordered children; `Node.pdl`, root-first name lookup | Reusable compositions with distinct instance identity |
| Behavior | `Activatable`, `Focusable`, pointer, keyboard, text input and value capabilities | Keep semantic state independent of appearance |
| Layout | `WidgetNode` requested/desired/actual bounds; `LayoutPanelNode` and `StackLayout` | Shared box and intrinsic measurement semantics |
| Appearance | `ButtonNode.c` resolves background colors by disabled, pressed, selected, hovered, focused priority | Reusable typed styles; independent focus indicator and selected state |
| Composition | `TabBarNode.c` manages selection of ordinary buttons; dropdown and binding controllers exist | Reuse behavior without duplicating renderers |
| Text | `LabelNode`, text utilities and `StatusLabel.c` | Shared typography, content measurement and severity styling |
| Assets | ADL/DDLS validation and linking; ButtonReader supports named and inline Color in five properties | Explicitly scoped style definitions; no general inline UI composition assumed |

Source locations are under `Engine/UI/Library/Sources/Arcadia/Engine/UI/` and
`ADL/Library/Sources/Arcadia/ADL/Definitions/UI/`. The current ADL UI specification
(`ADL/Documentation/Specification/6. User interface definitions.i`) describes named
child references and property-specific inline Color support. Do not treat proposals below
as syntax accepted by that reader. Existing `StackLayout-Slot-Contract.md` governs its own
accepted slot decisions; this proposal does not supersede them.

## 3. Concepts and responsibilities

A **definition** describes reusable structure or appearance. An **instance** is a live
occurrence with its own identity, state, geometry and lifetime. A **composition** connects
instances into a logical tree. A **behavior** is an interaction contract, such as activation,
exclusive selection or editing. A **style** supplies typed visual and layout properties.
A **theme** supplies a consistent family of appearance choices for a game or UI subtree.

Proposed ownership:

- Containers own ordered children; layout strategies borrow children and slot metadata.
- Behavior owners hold semantic state. Pointer hover, focus, press and selected state
  remain independent; selection must not imply activation or focus.
- Immutable shared definitions may be reused. Mutable instance state, geometry and
  computed appearance are not shared implicitly across instances.
- Visual primitives provide backgrounds, borders, text and icons. A visual child does not
  automatically become a separate focus target.
- Keep existing capability interfaces and public controls. Extract reusable behavior and
  presentation behind compatible adapters where justified; do not require a new node type
  for every visual variation.

## 4. Style resolution

Recommend beginning with typed explicit style references and theme roles. The following
precedence is a proposal, not the current ButtonNode priority or an approved ADL contract.

![Proposed precedence: defaults, theme role, explicit style, local properties, state variants.](UI-Style-Resolution.svg)

Resolve each property independently: defaults, theme role, explicit style, local overrides,
then matching state variants. Within the first four layers, omission leaves the previous
value intact. A state variant is a typed partial override of the resolved base. For the
initial design, define ordered variants within each state layer; use fixed priority for
conflicting values (disabled > pressed > selected > hovered > focused), preserving existing
button background precedence when adapting legacy assets. Independent channels, such as
a focus outline and selected fill, can coexist. An explicit focus outline must not depend
on the background winning that conflict. A disabled instance cannot activate even when
its style resembles an enabled instance. Do not infer input eligibility from color or alpha.

Theme switching should invalidate only affected computed values. Missing optional properties
use documented defaults; invalid types and unresolved required references fail validation
or linking. Define reset semantics explicitly before adding a syntax for reset. Do not
silently interpret Void as reset. Cycle detection and atomic publication boundaries must
be specified before reusable style references can form graphs.

| Alternative | Benefit | Cost / recommendation |
| --- | --- | --- |
| Explicit references and named theme roles | Predictable, easy to validate and debug | More authoring references; preferred initial subset |
| Selectors and cascade | Powerful structural restyling | Specificity, scope, mutation and invalidation complexity; defer |
| Inheritance | Convenient typography and common tokens | Implicit dependencies and overrides; consider a small explicit property set later |
| Template expansion | Reuses authored structure and data | Generation-time composition cannot replace live state/theme resolution |

## 5. Geometry, rendering and input

Use a shared box vocabulary (content, padding, border, margin) and keep the distinction
between requested, desired and arranged size. #320 owns the exact box-sizing and border
contract. #299 and #356 own text-dependent measurement requirements. Do not duplicate
padding rules inside each renderer. Preserve fixed-size defaults and existing stack slots;
consider grid-like tracks only after shared geometry contracts are stable.

![Proposed update and input lifecycle; input uses the same committed geometry and clip state as painting.](UI-Lifecycle.svg)

Proposed lifecycle: validate/link definitions, instantiate, apply state mutations, resolve
dirty styles, measure descendants, arrange, derive paint/clip/hit-test geometry and publish
a consistent layout snapshot. Route input against that snapshot, not partly updated
geometry. Event callbacks may enqueue mutations; do not reenter layout in the middle of
traversal. An implementation may retain the existing sequential event loop rather than
introduce a new scheduler. A frame need not repeat measurement when only paint changes.

Classify changes as paint-only, measurement/arrangement, or input eligibility changes.
For example a color change should not require layout; font size or padding may change
intrinsic size; hiding or removal must release stale focus/capture. Keep ancestor
invalidation bounded and deterministic. Use checked coordinates and existing scroll
transforms; #135 owns coordinate consistency. Painting and hit testing must agree on
clipping and stacking. Overlay/modal routing retains explicit ownership and priority
(#301); do not introduce a CSS stacking-context clone as an incidental consequence.

Use semantic roles, labels and focus order independently of visual layout. Provide
non-color status cues, readable text and scalable typography. Keyboard/controller
navigation and reduced-motion choices are design requirements; platform accessibility
integration is a separate capability audit, not a claim of existing support.

## 6. Example compositions

![The same action, tab state and warning semantics expressed by two illustrative visual themes.](UI-Theme-Examples.svg)

The two themes share the same logical action identifiers, selection state and status
severity. A button can use a background, border, label and icon; a tab can reuse that
button under exclusive selection; a status message can combine an icon and label with
severity styling. Changing theme must not reset selection, edit buffers, bindings or
focus. Decorative children must not intercept pointer events or create focus stops.

The following is conceptual pseudocode, **not ADL syntax or a proposed registered type
name**:

```text
theme = Fantasy | ScienceFiction
action = compose(activation("Inventory.Open"), appearance("PrimaryAction"),
                 text("Inventory"), icon("Inventory"))
tabs = exclusiveSelection(action("Items"), action("Equipment"))
status = compose(severity("Warning"), icon("Warning"), text("Inventory full"))
```

Authoring examples for the later ADL contract should accept an existing named style
reference with known typed properties and a valid state variant; reject unknown
properties, wrong types, unresolved references, cycles and unsupported inline forms.
Each accepted form must specify defaults, linking, occurrence identity and compatibility.
Do not enable inline widget maps or a general style schema merely because inline
Color is supported. Preserve legacy asset behavior through an explicit adapter with
regression examples, not by guessing precedence in the existing reader.

## 7. Incremental implementation proposal

1. Approve this architecture and agree terminology, scope and ownership. Resolve the
   box contract in #320 and coordinate font and measurement work (#355, #299, #356).
2. Prototype an internal typed appearance value and explicit role resolution for one
   existing ButtonNode; preserve current colors, focus and activation. No ADL change
   until the contract is agreed. Prove paint-only versus layout invalidation.
3. Reuse label/icon/background composition and existing tab/status behavior. Demonstrate
   two themes in Controls with the same semantic interaction tests.
4. Specify and implement opt-in ADL style references, validation and compatibility
   only after maintainer acceptance of the language contract. Keep legacy definitions
   readable; document exact accepted and rejected examples.
5. Migrate selected Anima screens incrementally; preserve settings, input and modal
   behavior. Consider selectors, cascade, grid and transitions only with demonstrated
   use cases and independent design decisions.

These are proposed slices, not new implementation authorization. Existing #100 work
continues independently; do not impose new blockers without a maintainer decision.

## 8. Verification and open decisions

Required future regression cases: deterministic precedence and independent state
channels; theme switch preserves instance identity/state; legacy asset parity; missing
and malformed references; distinct instances and GC lifetime; paint-only invalidation;
text growth, shrinking, font changes and nested layout; clipping/hit-test parity;
focus and capture on removal/disable/hide; callbacks that mutate the tree; keyboard
and controller navigation. Use existing EventBases, ADL Definitions and Controls
gallery suites; add visual comparison for both themes at multiple viewport/text scales.
Record actual platform builds, CTest and interactive checks. No runtime tests are
claimed by this design draft.

Maintainer decisions needed: initial property vocabulary, explicit style reference
precedence and variant ordering, whether limited inheritance is warranted, geometry
contract in #320, ownership of behavior adapters, ADL syntax and document placement
for the eventual normative specification. The design is intentionally narrower than CSS.

Related: #100, #117, #320, #299, #356, #355, #252, #319, #135, #311, #301 and #214.
