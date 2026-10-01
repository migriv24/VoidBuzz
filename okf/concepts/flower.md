---
type: Concept
title: Flower
description: The passive energy consumer — a stationary battery/solar IoT device represented as a passive rune, with fuzzy location and a declared charging protocol.
tags: [status:planned, audience:dev, confidence:asserted, foundation]
timestamp: 2026-07-14T00:00:00Z
---

A **Flower** is an IoT device that cannot move (or cannot move well) and runs on
battery and/or solar. It is the *reason the system exists*: Void Buzz's promise is
that if a Flower is within range of a [Hive](/concepts/hive.md), the system keeps
it alive by dispatching [Buzzes](/concepts/buzz.md) to charge it.

In Void Core terms a Flower is a **passive rune** in the Hive's mantle. Passive
means the Hive polls or receives reports; the Flower initiates nothing except
(optionally) low-battery beacons.

# Rune content (proposed schema)

```json
{
  "battery": 0.12,
  "location": { "position": [x, y, z], "confidence_radius": 1.5 },
  "charging": {
    "protocol": "qi | latch-v1 | pogo",
    "voltage": 5.0,
    "amperage": 0.5
  },
  "solar": { "panel_watts": 2.0 },
  "flight_restriction": null
}
```

Two properties are deliberate:

- **Fuzzy location.** Unlike a [Tree](/concepts/tree.md), a Flower's coordinates
  carry a confidence radius — it may have been placed by a human, moved, or
  localized only approximately. Final approach relies on local sensing, not the
  map.
- **Declared charging protocol.** Charter directive #4: nothing is hardcoded.
  `holiday:charger` negotiates from this metadata, so a v1 Buzz can charge a v3
  Flower as long as they share one protocol entry.

# The trigger

A Flower with critical battery is what wakes the system up. In the MVP Voidscript
loop the query is a tag/content filter, roughly
`find "type:flower AND battery:<20%"` — which selects a Flower, resolves its
location, and dispatches a Buzz (see [Roadmap](/roadmap.md)).

# Assumptions

- Whether `battery:<20%` is expressible in the Void Core tag filter grammar
  (SPEC §5) or requires content-level filtering through a holiday query is
  **unverified** — this must be checked against the grammar before Phase 3. If
  the grammar is tag-only, battery bands may need to be materialized as tags
  (e.g. `battery:critical`) by a `reduce` rule.
- Solar input modeling is out of scope for the MVP (`charge` mock just sets
  battery to 100%).

# Status

`planned`.
