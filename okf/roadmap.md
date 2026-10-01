---
type: Roadmap
title: Void Buzz roadmap
description: The MVP path (simulation first) and the four build phases from the charter, with per-phase exit criteria.
tags: [status:planned, audience:dev, confidence:asserted]
timestamp: 2026-07-14T00:00:00Z
---

**Principle: simulation first.** No hardware until the state model, holidays, and
undo semantics are proven in a pure simulation.

# Phase 1 — The OKF (knowledge) ✅ 2026-07-14

This bundle: [index](/index.md) with assumptions register, seven concepts,
[academic foundations](/references/academic-foundations.md), [log](/log.md).

# Phase 2 — The skeleton (code)

1. Python project `voidbuzz`, consuming Void Core via the Python binding + the
   `voidcore` dispatcher-seam package (submodule or pinned local install —
   decide and record in the log).
2. Default `state.json`: the [Hive](/concepts/hive.md) mantle, one
   [Buzz](/concepts/buzz.md) rune, two [Trees](/concepts/tree.md), two
   [Flowers](/concepts/flower.md) (one with critical battery), and the
   [Constructed Domain](/concepts/constructed-domain.md) config pointer.
3. Mock `holiday:spatial` (grid coordinates, straight-line `path`, no-op
   collisions) and mock `holiday:actuator` (interpolates position over simulated
   time; `fly` returns a `task_id`), both multiplexed through one effect handler.

**Exit criterion:** `find "type:flower"` returns the two Flowers; `effect fly`
moves the Buzz rune's position over successive verify ticks.

# Phase 3 — The behavior

1. The Voidscript loop from charter §7 (validate its syntax against SPEC §8
   first — see assumption 3 in [the index](/index.md); `fly`/`charge` will be
   spelled as `effect` ops).
2. `charge` mock: battery → 100% after 5 simulated seconds.
3. [Pending Undo](/concepts/pending-undo.md): `undo` during a pending `fly`
   cancels the task, returns the Buzz, then reverts state.
4. Optional: first [Motive](/concepts/motive.md) `reduce` rule (docking), with
   the spatial predicate materialized as a tag/edge.

**Exit criteria:** the command log replays to an identical final state; the undo
queue survives a mid-flight undo without contradicting "physical" truth.

# Phase 4 — The hardware bridge (future)

1. Replace mocks with ROS 2 bridges (boundary per the space/time/state framework
   — see [academic foundations](/references/academic-foundations.md)).
2. Design the **Universal Charging Latch** (magnetic/wireless), negotiated from
   rune metadata per charter directive #4.
3. Buzz internal mantle + projection sync (the fractal becomes real).
4. Void Maiz XR integration over `holiday:spatial` (mesh queries, gesture →
   dispatcher command compilation).
