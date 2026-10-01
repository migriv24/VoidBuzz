---
type: Concept
title: Motive
description: Agent behavior encoded as interaction-net rewrite rules in the reduce layer instead of finite state machines — including motive swaps between Buzzes as pure graph rewrites.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

*(Not in the charter's Phase 1 file list, but charter §4.4 names this mechanism
"the secret sauce," so it gets a concept file.)*

A **Motive** is a [Buzz](/concepts/buzz.md)'s current purpose (`return-home`,
`pollinate:flower-2`, `patrol`). Instead of encoding behavior as per-agent finite
state machines, Void Buzz encodes it as **interaction-net rewrite rules** in Void
Core's `reduce` layer (`VoidCore:/concepts/reduce.md`,
`VoidCore:/concepts/interaction-nets.md`): behavior is a property of the *graph*,
not of the agent.

# Rules

A rule matches a subgraph condition over runes and `layout.edges` and rewrites it:

- *Docking:* `(Buzz.battery < 20% AND distance(Buzz, Tree) < 5m)`
  → `Buzz.status = "docking"` (see [Tree](/concepts/tree.md)).
- *Motive swap:* two Buzzes within range of each other swap Motives when it
  saves energy globally — the low-battery Buzz takes the go-home motive, the
  high-battery Buzz takes the far-[Flower](/concepts/flower.md) motive. This is
  a pure rewrite over `layout.edges`; no Buzz "decides" anything.

*Academic links:* Bigraphical Reactive Systems (multi-agent composition) and
McNew & Klavins' graph grammars (decentralized cooperative control) — see
[Academic foundations](/references/academic-foundations.md).

# Why rewrites beat FSMs here

- **Composability:** a swap involves two agents atomically; FSMs need fragile
  cross-agent messaging to do the same.
- **Auditability:** each rewrite is a logged, replayable dispatcher event
  (charter directive #3).
- **Decentralizability:** graph-grammar semantics are proven to survive
  decentralized execution, which is where Phase 4 goes.

# Assumptions

- `distance(...)` predicates are not part of Void Core's `reduce` matching — the
  spatial predicate must be evaluated via `holiday:spatial` and materialized as a
  tag or edge (e.g. a `near:tree-1` edge maintained by a background loop) that
  rules can match on. This keeps `reduce` pure.
- Optional for the MVP; the architecture (rune schemas, edges) must support it,
  but the MVP loop can run on the plain Voidscript while-loop alone.

# Status

`planned` (explicitly deferrable within the MVP).
