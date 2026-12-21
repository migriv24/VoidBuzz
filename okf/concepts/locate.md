---
type: Concept
title: Locate
description: Where things are relative to me, from noisy signals. Sightings ("A heard B at -67 dBm") from any device go in; a steady 2D layout with me at the origin, and how unsure each place is, comes out. Median then a half-life average per link, the log-distance model, stress majorization warm-started from the last layout, alignment so it never spins, a glide. Bounded by max_nodes. Built 2026-12-20 for Void Hormiga's Plaza; meant for any Void application that needs "who is around me, and roughly where".
tags: [status:current, audience:dev, confidence:asserted, foundation]
resource: ../../locate/include/voidbuzz/locate.hpp
timestamp: 2026-12-20T00:00:00Z
---

**Locate** is Void Buzz's first code, and its first concept to be
`status:current`. It answers one question for any Void application: *given
which devices hear which, how strongly, where is everything relative to me?*

# Why it is here

Void Hormiga's author, asking for the Plaza's square of people nearby
(2026-12-20): *"This positioning system should likely be an engine to be reused
by other void applications later. Honestly, i feel like this functionality
belongs to Void Buzz ... Void Buzz and Void Hammer were going to work together
anyways."* A Hive placing Buzzes, a game placing players and a plaza placing
people need the same engine. The [Tree](/concepts/tree.md) is the same family
of idea: a node whose place is trusted. Locate has no Trees yet (every place
is relative); anchoring a layout on one is the natural next step.

# How it works

See the header for each step and why. In short:

1. **Per directed link**: a window of readings; its median drops a spike; an
   exponential average of the medians (by half-life) drops the wobble.
2. **Per link**: both directions averaged, then
   `d = 10^((P_1m − rssi) / (10 n))`, clamped. Each link carries a sigma
   that grows with distance and with how much the link has wobbled.
3. **Layout**: stress majorization, node by node (Gansner, Koren and North),
   weights `1/sigma²`, warm-started from the last layout. Me at the origin.
4. **No spinning**: each layout is turned (or mirrored, only when clearly
   better) onto the last one.
5. **Glide**: each node moves part of the way per solve.

# What it is not

A measurement. Indoors, a distance from signal strength is often wrong by
half. It says who is near whom, steadily. Never show its metres as exact.

# Bounded

At most `max_nodes` placed (the nearest to me through the link graph), at most
`window` readings per directed link, nothing older than `max_age_s`. One solve
costs O(max_nodes² × iterations), whatever the crowd.

# Who uses it

- **Void Hormiga's Plaza** (its `plaza near`, and the square on the phone):
  the radio's sightings of the open plaza's beacons, and the tables each
  device shares of what it hears.

# Tests

`locate/tests/locate_test.cpp`, on simulated squares: one spike does not move
a link; 6 dB of noise wobbles a 3 m link by under 1.8 m; a square of six is
drawn with every pair within 0.6–1.6× of the truth and the nearest person
nearest; under 5 dB of noise nobody standing still moves more than 0.6 m
between frames; a walker is drawn further away and never jumps back; someone
only a neighbour hears is still placed; a crowd of 200 places the nearest 12;
silence forgets; NaN and impossible readings are ignored; an advertisement's
own calibration is used.

# Assumptions

- The log-distance model with one exponent for the whole square. Real rooms
  differ by direction; the sigma, not the model, carries that doubt.
- Readings from other devices are honest. A device that lies about what it
  hears can move others in my picture, never itself closer to me than my own
  readings put it. Locate does not defend against this; an application that
  needs to must weigh or drop shared tables.
