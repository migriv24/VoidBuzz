---
type: Concept
title: Pending Undo
description: Eventually consistent undo — physical actions are slow, so undo triggers cancellation and the state reverts only when the physical world has actually complied.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

Void Core guarantees every mutation is undoable — but a motor cannot be reverted
instantly. **Pending Undo** is the pattern that keeps the undo contract honest
when commands drive physical actuators.

# The lifecycle

1. **Dispatch:** `fly buzz-1 <pos>` sets the [Buzz](/concepts/buzz.md) rune's
   `status: "flying"` and pushes an undo frame, exactly like any state mutation.
   The actuator holiday starts the physical action and returns a **`task_id`**,
   stored on the rune.
2. **Verify:** background `effect verify_task <task_id>` loops reconcile the rune
   against physical truth (position updates, completion, failure). The state
   document is always a *projection* of reality, never a promise about it.
3. **Undo mid-flight:** if `undo` fires while the task is pending, the dispatcher
   does **not** flip the state back. It triggers a `cancel_task` holiday call;
   the Buzz halts and returns to base; **only when the physical world has
   complied** does the undo frame actually apply and the state revert.

This is **eventual consistency** applied to undo: the undo is accepted
immediately, honored physically, and reflected in state last.

# Consequences

- The undo queue must tolerate frames in a `pending` state — a frame that is
  acknowledged but not yet applied. This is the main thing Phase 3 validation
  exercises ("ensure the `undo` queue handles the pending state gracefully").
- Replayability (charter directive #3) survives: the log records `fly`, `undo`,
  `cancel_task`, and the verify results, so a replay reproduces both the intent
  and the physical outcome timeline.
- A failed cancellation (drone can't return) must resolve the frame somehow —
  proposed: the frame resolves to a *fault* state and the rune keeps physical
  truth, because the state document may never contradict reality.

# Assumptions

- Void Core's undo machinery does not currently know about pending frames; this
  pattern is assumed to be implementable *above* the core (the holiday defers
  calling the core's `undo` until cancellation confirms) rather than requiring a
  core change. If that proves false, it becomes an upstream feature request.
- MVP simulation: `cancel_task` on the mock actuator halts the interpolated
  movement immediately, then "returns to base" over simulated time.

# Status

`planned`.
