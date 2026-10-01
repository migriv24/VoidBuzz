---
type: Concept
title: Hive
description: The brain of a Void Buzz deployment — a mantle + domain, plugged into mains power, owning the spatial map, flight-path planning, and the task queue.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

The **Hive** is the orchestrating node of a Void Buzz deployment. In Void Core
terms it is a **mantle + domain** pair (`VoidCore:/concepts/mantle.md`,
`VoidCore:/concepts/domain.md`): the mantle holds the runes for every device the
Hive knows about ([Buzzes](/concepts/buzz.md), [Flowers](/concepts/flower.md),
[Trees](/concepts/tree.md)), and the domain is the
[Constructed Domain](/concepts/constructed-domain.md) config pointer.

The Hive is plugged into mains power — it is the one node in the system that never
needs charging, which is what makes it the root of the energy topology: energy
flows outlet → Hive → Buzz → Flower.

# Responsibilities

- **The master spatial map.** The Hive owns the 3D representation of the
  environment. The heavy voxel data lives behind `holiday:spatial`
  (see [Constructed Domain](/concepts/constructed-domain.md)); the mantle's state
  document stores only the config pointer and each rune's location content.
- **Flight-path planning.** A* pathfinding and collision checks are queries
  against `holiday:spatial`; the Hive issues `fly` tasks and tracks them through
  the [Pending Undo](/concepts/pending-undo.md) lifecycle.
- **The task queue.** Every physical action is a dispatcher command, logged and
  replayable (charter directive #3: the log is sacred). The queue is the ordered
  set of in-flight `task_id`s returned by actuator holidays.
- **Motive scheduling.** The Hive runs the `reduce` rule set that reassigns
  [Motives](/concepts/motive.md) across Buzzes.

# Mapping to Void Core

| Physical | Void Core |
|---|---|
| The Hive device (mains-powered box) | mantle + domain, the dispatcher host |
| Devices it manages | runes in the mantle |
| Routes / assignments between devices | `layout.edges` links |
| Its world model | `holiday:spatial` behind the effect seam |
| Its behavior | Voidscript loops + `reduce` rules |

# Assumptions

- One Hive per deployment for the MVP. Multi-Hive federation (the "multi-house
  scenario") is deferred; see the energy-flexibility paper in
  [Academic foundations](/references/academic-foundations.md).
- The Hive process hosts the Void Core dispatcher directly (Python binding);
  devices talk to the Hive, never to the state document.

# Status

`planned` — no code exists. First concrete artifact: the Hive mantle in the MVP
`state.json` (Phase 2).
