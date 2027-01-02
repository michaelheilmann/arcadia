# Game Design

This folder collects design notes for game projects built with Arcadia. Use this file as the common entry point before
opening a specific subfolder.

## Anima Design Principles

### Decision Complexity over Computational Complexity

The player's decision should be about what to optimize, not about figuring out how to calculate it.

- **Meaningful Complexity:** Complex game mechanics are desirable when they enable meaningful decisions.
- **Computational Abstraction:** The game performs the calculations required to evaluate complex relationships.
- **Transparent Trade-offs:** Present the actual consequences of a decision clearly and in the relevant gameplay context.
- **Progressive Disclosure:** Mathematical details remain accessible to interested players, but are not prerequisites for
  informed decisions.
- **Self-contained UX:** External guides, simulators, and spreadsheets must not be required to make informed decisions.

This principle does not eliminate intentional uncertainty or knowledge limitations arising from the player's capabilities.
It requires that information available to the player be presented in a form that supports decisions without unnecessary
manual calculation. The game supports the player's judgment rather than making the decision for them.

**Gameplay depth through decisions, not information barriers.**

### Justified Gaps

The implied historical complexity of Anima's world should exceed the amount of authored text and exposition required to
convey it. At awakening, the megastructure has existed for an immense period; its precise age remains undecided. Historical
records may have been lost or survive only in fragments.

Distinguish four cases:

- **Established Truth:** Facts fixed by the design because narrative, gameplay, or setting consistency requires them.
- **Fragmentary Knowledge:** Surviving evidence that is incomplete or contradictory. The underlying answer may be known or
  undefined in the design.
- **Justified Gaps:** Questions deliberately left unanswered, including at the authorial level, where credible information
  loss explains the absence of an answer and no necessary design dependency requires one.
- **Mysteries:** Questions whose presentation promises a later answer or meaningful resolution. Treat that promise as a
  narrative and production obligation, not as a justified gap.

Establish an answer when it determines gameplay rules, causal relationships, player decisions, or the consistency of
surviving evidence, architecture, and machine behavior. Otherwise, consider whether an answer adds enough player-relevant
value to justify its production cost. Do not use missing records to excuse contradictions in established truth or conceal
information required for informed gameplay decisions.

For example, humanity's affective naming programme and its intended emotional associations are established. Its detailed
research history, political debates, and ethical reception may remain undefined because the relevant records have been
lost. The programme need not be framed as inherently good or bad, and the player need not be promised a final judgment.

Use concise surviving evidence where it serves the player experience. Do not create archives, dialogue, environmental
assets, or historical reconstructions solely to fill gaps that the setting can credibly leave open. This principle reduces
production costs without reducing the intended depth of the world.

**Historical depth without obligatory exposition.**

## Folders

- `Scenario I/`: fiction, setting truth, factions, room vocabulary, art direction, and key scenes for the current game
  scenario.
- `Game Mechanics I/`: player verbs, interaction modes, resources, progression, reboot/reset logic, and other system design
  for the current mechanics exploration.
- `Production I/`: implementation-facing planning for turning the scenario and mechanics into a playable executable, including
  technical requirements and UI implementation direction.

## Reading Order

1. `Scenario I/README.md`
2. `Scenario I/Setting Truth.md`
3. `Game Mechanics I/README.md`
4. `Game Mechanics I/Interaction Model.md`
5. `Game Mechanics I/Progression Model.md`
6. `Production I/Technical Requirements.md`
7. `Production I/UI Direction.md`

## Terms

In this documentation, `production` means game-development execution: the practical work of turning scenario and mechanics
documents into buildable, playable software. It does not refer to the in-world production mechanic or resource fabrication.
