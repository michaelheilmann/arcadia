# Declarative Virtual Worlds

Status: foundational engine design; implementation details remain proposals.

## Vision

Arcadia is a game creation and preservation environment built around a declarative,
composable and extensible representation of potentially vast and complex virtual
worlds. It provides facilities to describe, compose, generate, map, explore,
simulate and realize those worlds. A world is not merely a collection of rendered
scenes. Graphics, physics, simulation and authoring tools consume its representation.

![World-centric architecture](world-architecture.svg)

## Description and composition

A particular game has an ADL root resource, provisionally called Game. Its world
content is organized recursively into logical or geographical resources. Region is
a working name, not an approved type. Depth is derived; classifications such as
continent, settlement, sector and room are game-specific semantics, not mandatory
engine levels. A separate World type is an open question.

Descriptions can be authored independently and composed through references. Distinguish
a reusable definition from each occurrence of it. Occurrences have stable identities
independent of display names, file locations and runtime addresses. Containment is
acyclic; other relationships may form cycles. Validate missing references, duplicate
identities and containment cycles before accepting a composed description.

![Two games using recursive containment](world-hierarchies.svg)

The RPG example is illustrative. Anima's Sleeping Works is a machine-first
megastructure; see [Scenario I](../Game%20Design/Scenario%20I/README.md).
A forest and a maintenance sector can use the same structural mechanism without
sharing terrain algorithms or gameplay semantics.

## Mapping

Containment answers what belongs to what. Spatial mapping answers where things are:
coordinate domains, local frames, transforms, extents and units. Topological mapping
answers what connects to what: roads, portals, doors and corridors. Functional mapping
describes networks such as power, logistics and communication. Semantic mapping can
describe territories, classifications and ownership. These views may overlap without
being identical. A portal can connect disconnected spatial domains; a power network
can cross many containment boundaries. Spatial indexes and streaming cells are derived
technical structures, not mandatory geographical resources.

![Containment and cross-region relationships](world-mapping.svg)

Large worlds must not assume one global floating-point coordinate frame. Precision,
units, frame conversion and boundary ownership require separate technical design.
Maps are queryable data; graphical maps are optional projections of that data.

## Generation

Authored, procedural and hybrid descriptions coexist. Generators consume a definition,
constraints and explicit generation context and produce descriptions, placements and
relationships, not necessarily meshes. Parent-scale constraints (a river, road or
required corridor connection) constrain smaller-scale generation. A generator can
produce further regions or terminal content. Bound recursion and resource consumption;
validate outputs and reject invalid or conflicting constraints.

Reproducibility requires defined inputs, stable occurrence identities, independently
derived seeds and a generator version. Generation order should not affect unrelated
regions. Persist generated results or sufficient versioned inputs and changes to
reconstruct them; do not silently regenerate incompatible saved worlds.

## Realization and lifecycle

![Independent lifecycle concerns](world-lifecycle.svg)

Definition, generation, loading, instantiation, simulation and rendering are distinct
concerns, not a mandatory linear state machine. A distant settlement may participate
in aggregate simulation without individual buildings being instantiated. An editor
may realize graphics without running game simulation. Unloading graphics must not
erase world identity or persistent changes.

ADL owns authored descriptions; generated data, mutable runtime state and persistent
state are separate representations. Visuals and physics consume compatible spatial
descriptions, rather than deriving authoritative physical bounds from render meshes.
Resource ownership, activation, unloading and persistence contracts require subsequent
technical design. The world model must be inspectable without a graphics context.

## Initial demonstrator

Use a small RPG example as an engine validation fixture, not as a new production game.
Start with a Game root and recursive resources for a world, continent, forest,
settlement and building. Store at least one reusable definition separately and place
it twice with distinct occurrence identities. Resolve and traverse the hierarchy
without rendering. Reject invalid references and containment cycles. Then introduce
cross-region relationships, spatial frames and a deterministic generator. Finally
realize a small portion using existing model nodes and geometry.

Suggested stages:

1. Description, identity, references and validation.
2. Composition and independent occurrences.
3. Mapping and spatial contracts.
4. Deterministic generation and bounded validation.
5. Visual and physical realization.
6. Selective loading, simulation and persistence.

The initial stage must not require changes to Ring1, UI, the template language or
graphics backends. Audit ADL integration before introducing resource types. Do not
change existing geometry contracts or duplicate Anima's room/collision work.

## Architectural context and precedents

[OpenUSD](https://openusd.org/release/intro.html) demonstrates hierarchical composition,
references and deferred payloads. [Unreal World Partition](https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-in-unreal-engine)
illustrates spatial streaming independently of semantic geography.
[Godot resources](https://docs.godotengine.org/en/stable/tutorials/scripting/resources.html)
illustrate data/runtime separation. [OpenMW world tables](https://openmw.readthedocs.io/en/stable/manuals/openmw-cs/tables-world.html)
illustrate RPG world records and cells. These are architectural precedents, not
dependency selections or claims of feature parity.

Related ALM work: [geometry design #54](https://github.com/michaelheilmann/arcadia-alm/issues/54),
[mesh storage #55](https://github.com/michaelheilmann/arcadia-alm/issues/55),
[compatibility #56](https://github.com/michaelheilmann/arcadia-alm/issues/56),
[geometry operations #57](https://github.com/michaelheilmann/arcadia-alm/issues/57),
[Anima milestone #197](https://github.com/michaelheilmann/arcadia-alm/issues/197),
[room #201](https://github.com/michaelheilmann/arcadia-alm/issues/201) and
[collision #202](https://github.com/michaelheilmann/arcadia-alm/issues/202).

## Open decisions

Resource names and schemas, identity encoding, reference and composition semantics,
coordinate precision, generation contracts, storage and streaming policies, and
module ownership (possibly Arcadia.Engine.World) remain open. No new ADL syntax,
public interface, external dependency or implementation is established by this
document. The architectural direction is world-centric; technical contracts will
be established through separately tracked designs and verified implementations.
