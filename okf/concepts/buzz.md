---
type: Concept
title: Buzz
description: The mobile agent (drone) — a single rune in the Hive's mantle externally, a self-contained mantle internally. The fractal must not be flattened.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

A **Buzz** (formerly *Bee*) is a mobile agent — physically a drone — that ferries
energy from the [Hive](/concepts/hive.md) to [Flowers](/concepts/flower.md).

# The fractal (mantle-ception)

A Buzz has two simultaneous representations, and the hierarchy must never be
flattened (charter directive #2):

- **Externally** (in the Hive's mantle): a single active **rune**. Its `content`
  carries only what the Hive needs to schedule it — battery level, current
  location, kinematics (velocity, heading, ETA), and its current
  [Motive](/concepts/motive.md).
- **Internally** (on its own microcontroller): a self-contained **mantle** with
  runes for its propellers, IMU, and charger, running its own low-latency control
  loops.

The seam between the two is a holiday: the drone's internal holiday periodically
syncs a *projection* of its internal runes up to the external rune in the Hive.
This is the same shape as Void Maiz's *views-as-projections* concept
(`VoidMaiz:/concepts/views-as-projections.md`) — the Hive's rune is a lossy,
scheduling-oriented view of the drone's full internal state.

# External rune content (proposed schema)

```json
{
  "battery": 0.83,
  "location": [x, y, z],
  "kinematics": { "velocity": [vx, vy, vz], "heading": 1.57 },
  "status": "idle | flying | charging | docking | returning",
  "motive": "pollinate:flower-2",
  "task_id": null
}
```

`status` transitions are driven by the [Pending Undo](/concepts/pending-undo.md)
task lifecycle and by [Motive](/concepts/motive.md) rewrites, never by ad-hoc sets.

# Assumptions

- The MVP Buzz is purely simulated: the internal mantle does not exist yet, only
  the external rune plus a mocked `holiday:actuator` that moves the position
  vector over time.
- Sync cadence, conflict rules (what happens when the Hive's projection and the
  drone's reality disagree), and the wire protocol are undesigned — they belong
  to Phase 4 (hardware bridge, likely ROS 2).
- Charging compatibility is negotiated from rune metadata (charter directive #4):
  a Buzz advertises what `holiday:charger` protocols it speaks; it never assumes
  the Flower's.

# Status

`planned`.
