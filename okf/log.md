# Void Buzz — Log

## 2026-07-14

- Project renamed **Void Bee → Void Buzz** by charter directive. Code identifiers:
  `voidbuzz`.
- Charter received and saved to project root as `MESSAGE_FOR_VOIDBUZZ.md`.
- Phase 1 (OKF) executed: bundle created with `index.md`, seven concept files
  (hive, buzz, flower, tree, constructed-domain, pending-undo, motive — the last
  added beyond the charter's list because §4.4 names it a core architectural
  mechanism), `references/academic-foundations.md`, `roadmap.md`, and this log.
- Everything is `status:planned` — no code exists yet. Next: Phase 2 (skeleton:
  state.json, spatial + actuator mocks over the effect seam).

## 2026-12-20

- **The first code: [Locate](/concepts/locate.md)** (`locate/`, C++20, no
  dependencies), on Void Hormiga's author's call that a positioning engine for
  its Plaza "belongs to Void Buzz" and should be reused by other Void
  applications. Sightings in, a steady relative layout out: median and
  half-life smoothing per link, the log-distance model, stress majorization
  warm-started, alignment so it never spins, a glide, bounded by `max_nodes`.
  Built and tested here by Void Hormiga's agent, with the author's leave.
- **Tests** (`locate/tests/locate_test.cpp`, simulated squares): all pass;
  under 5 dB of noise a still square moves at most 0.23 m between frames, and
  a square of six is drawn with every pair within 1.41× of the truth.
- **Assumption 6** added to the index: native libraries are C++, beside the
  Python Hive simulation of assumption 1.
- A root `CMakeLists.txt` builds the native libraries and their tests.

- **`void.json`** (the same day): Void Mago's ask of 2026-10-04 (its first
  point; the message is still in the folder for its catch-up). `voidbuzz`,
  `runtime` while what ships is a library, as Void Hammer declares itself;
  version 0.0.1 with no version sources; no requires, since locate needs only
  the standard library. Void Hormiga names it as an optional dependency.
  `mago doctor` reports nothing for either.
