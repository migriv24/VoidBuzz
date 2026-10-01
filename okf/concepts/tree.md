---
type: Concept
title: Tree
description: A highly reliable stationary reference point — a rune tagged type:tree with precise 3D coordinates, used to calibrate spatial calculations and correct odometry drift.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

A **Tree** is a stationary reference point: a rune tagged `type:tree` whose 3D
coordinates are trusted as ground truth. Where a [Flower](/concepts/flower.md)'s
location is fuzzy, a Tree's is precise — it is the anchor the
[Hive](/concepts/hive.md) uses to calibrate spatial calculations and the anchor a
[Buzz](/concepts/buzz.md) uses to correct odometry drift mid-flight.

# Role in the system

- **Calibration.** The Hive's [Constructed Domain](/concepts/constructed-domain.md)
  voxel grid is registered against Tree positions; everything else's coordinates
  are expressed relative to that registration.
- **Drift correction.** Dead-reckoning drones accumulate positional error. When a
  Buzz passes within sensing range of a Tree it snaps its estimated position to
  the Tree-derived fix. This makes Trees natural waypoints for flight-path
  planning.
- **Docking.** [Motive](/concepts/motive.md) rules reference Trees as safe
  rendezvous points (e.g. the charter's example rule: battery < 20% AND distance
  to Tree < 5m → `status: "docking"`).

# Rune content (proposed schema)

```json
{
  "location": [x, y, z],
  "marker": { "kind": "aruco | ir-beacon | uwb", "id": 7 }
}
```

Plus the mandatory tag `type:tree`. A Tree may physically be anything reliable
and visible — a charging post, a fiducial marker on a wall, a UWB beacon.

# Assumptions

- In the simulation MVP, Trees are inert coordinates (no marker modeling); their
  only role is as pathfinding waypoints and docking targets.
- How a Tree's "precise" position is initially surveyed (manual entry vs. a
  calibration routine) is undesigned — assume manual entry in `state.json` until
  Phase 4.

# Status

`planned`.
