---
type: Concept
title: Constructed Domain
description: The domain acts as a config pointer while the heavy spatial data (voxel grid, pathfinding, signal simulation) lives behind holiday:spatial.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

Void Core's `domain` (`VoidCore:/concepts/domain.md`) is a small config object —
far too small to hold an octree or voxel grid. The **Constructed Domain** pattern
resolves this: the domain stores only a **config pointer**, and the heavy spatial
data lives behind a holiday, **`holiday:spatial`**.

```json
"domain": { "engine": "voxel_grid", "resolution": 0.1 }
```

# What holiday:spatial does

- **Storage:** the voxel grid / semantic octree of the environment. Per voxel:
  occupancy geometry, signal strength, and a semantic class
  (Tree / Flower / Obstacle / Free). *Academic link:* Semantic Octree Mapping
  (IEEE T-RO) — see [Academic foundations](/references/academic-foundations.md).
- **Queries:** A* pathfinding between points, collision checking for a proposed
  path, and signal-propagation simulation (can Flower X reach the Hive's radio
  from that shelf?).
- **The Maiz seam:** Void Maiz XR queries this same holiday to build a renderable
  mesh of the space. Void Buzz produces the *data*; Maiz draws the *pixels*.
  Trees render as pillars, [Flowers](/concepts/flower.md) as blinking nodes,
  [Buzzes](/concepts/buzz.md) as moving spheres with trails.

# Why a holiday and not the state document

The state document must stay small, diffable, and undoable — it is the algebraic
projection (charter directive #1: if it isn't a rune, it doesn't exist; but the
*map* is not state, it is *environment*). The voxel grid is bulky, continuously
re-sensed, and not meaningfully undoable. It is exactly what Void Core's holiday
seam is for: an external system the app reaches over a protocol but does not own.

# MVP mock

Phase 2 mocks `holiday:spatial` as a Python dict-of-voxels (or even a flat grid)
answering `path(a, b)` with straight lines and `collide(path)` with always-false.
The interface contract matters more than the fidelity.

# Assumptions

- Routed through the Void Core effect-handler seam (`effect spatial.path ...`)
  until the tagged holiday registry ships upstream (see the assumptions register
  in [the index](/index.md)).
- Resolution 0.1 m and a single static grid are MVP simplifications; live
  re-mapping from drone sensors is Phase 4.

# Status

`planned`.
