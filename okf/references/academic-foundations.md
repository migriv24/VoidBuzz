---
type: Reference
title: Academic foundations
description: The five research threads the charter grounds the architecture in — sheaves for consensus, graph grammars for control, topological complexity for planning, federated energy flexibility, and the space/time/state middleware framework.
tags: [status:planned, audience:dev, confidence:asserted, reference]
timestamp: 2026-07-14T00:00:00Z
---

The charter (§5) grounds Void Buzz in five research threads. **Verification
status: the identifiers below are recorded as given in the charter and have not
been independently verified** — before any is used to justify an implementation
decision, fetch and read the actual paper. Summaries are the charter's claims.

# 1. The Cartan-Topos Protocol — arXiv:2606.00714v1

**Cellular sheaves for multi-agent consensus.** Devices are "stalks" connected by
restriction maps; agreement on shared spatial reality is sheaf consistency.
*Maps to:* heterogeneous [Hive](/concepts/hive.md) / [Buzz](/concepts/buzz.md) /
[Flower](/concepts/flower.md) devices sharing one
[Constructed Domain](/concepts/constructed-domain.md) — the formal frame for the
Buzz's internal-mantle → external-rune projection staying consistent.

# 2. A Grammatical Approach to Cooperative Control — McNew & Klavins

**Decentralized robot behavior as graph rewriting.** The formal basis for the
[Motive](/concepts/motive.md) system: behavior rules are graph-grammar
productions, so correctness arguments survive decentralization.

# 3. Distributional Topological Complexity — arXiv:2401.04272

**Guarantees for motion planning by composing path segments.** Relevant when a
Buzz composes a route from smaller planned segments (Tree-to-Tree hops); gives
the mathematical footing for `holiday:spatial`'s pathfinding contract.

# 4. Connecting Distributed Pockets of Energy Flexibility — arXiv:2009.10182

**Federated computation for energy optimization with privacy.** The multi-house
scenario: several Hives cooperating on energy distribution without sharing raw
interior maps. Deferred past the MVP (single-Hive assumption), but rune/holiday
schemas should not preclude federation.

# 5. The Space/Time/State Framework — arXiv:2607.01304

**The axes along which ROS-class middleware operates.** Used to draw the
boundary of `holiday:physics`: what must stay in the drone's low-latency internal
control loop (Phase 4, ROS 2) versus what may live in the Hive's eventually
consistent state (see [Pending Undo](/concepts/pending-undo.md)).

# Also cited in concept files

- **Semantic Octree Mapping (IEEE T-RO)** — per-voxel geometry + signal strength
  + semantic class storage; the model for `holiday:spatial`
  ([Constructed Domain](/concepts/constructed-domain.md)).
- **Bigraphical Reactive Systems (Milner)** — multi-agent composition; second
  formal leg of [Motive](/concepts/motive.md).
