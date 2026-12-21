---
okf_version: "0.1"
---

# Void Buzz — Knowledge Bundle (dev)

An [Open Knowledge Format](/references/okf-spec.md) bundle describing **Void Buzz**:
a spatial operating system for autonomous energy distribution, built on Void Core.
A Hive (mains-powered brain) dispatches Buzzes (mobile drone agents) to keep Flowers
(stationary battery/solar IoT devices) alive — energy is the first-class citizen,
and the physical world is just a holiday that validates the state.

This is the **dev** bundle. Little is built yet: **every concept in this bundle is
`status:planned`** except [Locate](/concepts/locate.md), the first code (2026-12-20), per the honesty convention inherited from the Void Core bundle
(a concept may not claim `status:current` without a `resource:` link to code that
backs it). The project charter this bundle derives from is
[`MESSAGE_FOR_VOIDBUZZ.md`](../MESSAGE_FOR_VOIDBUZZ.md) at the project root.

**Naming:** the project was renamed from *Void Bee* to **Void Buzz** (2026-07-14).
Documentation says `Void Buzz`; code identifiers use `voidbuzz` (lowercase).

**Sibling bundles.** Void Core's ontology (rune, mantle, domain, holiday, glyph,
dispatcher, Voidscript, reduce) is defined authoritatively in the Void Core bundle
at `..\VoidCore\okf`; Void Maiz's projection concepts
live at `..\VoidMaiz\okf`. Cross-bundle references in
this bundle are written as `VoidCore:/concepts/mantle.md` (plain-text convention —
OKF links are bundle-root-relative, so foreign bundles cannot be linked directly).

# Concepts — the vocabulary

* [Hive](/concepts/hive.md) - the brain: a mantle + domain, mains-powered, owns the spatial map and task queue
* [Buzz](/concepts/buzz.md) - the mobile agent: a rune in the Hive, a mantle internally (the fractal)
* [Flower](/concepts/flower.md) - the passive energy consumer: a stationary rune that needs charging
* [Tree](/concepts/tree.md) - the fixed reference point: `type:tree`, precise coordinates, drift correction
* [Constructed Domain](/concepts/constructed-domain.md) - domain as config pointer; the voxel grid lives in `holiday:spatial`
* [Pending Undo](/concepts/pending-undo.md) - eventually consistent undo for slow physical actions
* [Motive](/concepts/motive.md) - behavior as graph rewrite rules in the `reduce` layer (the secret sauce)
* [Locate](/concepts/locate.md) - where things are relative to me, from noisy signals: the first code (C++, `locate/`), built 2026-12-20 for Void Hormiga's Plaza

# Planned work

* [Roadmap](/roadmap.md) - the MVP path (simulation first) and the four build phases

# References

* [Academic foundations](/references/academic-foundations.md) - the five papers grounding the architecture
* [OKF spec](/references/okf-spec.md) - the format this bundle conforms to (broken link until copied/written; the Void Core bundle carries the same reference)

# Assumptions register

Per the charter's directive ("document every assumption"), assumptions that shape
this bundle are recorded here; concept-local assumptions live in each concept file
under an **Assumptions** heading.

1. **Language:** the MVP is Python, consuming Void Core via the ctypes binding
   (`bindings/python/voidcore.py`) plus the `voidcore` dispatcher-seam package for
   the transform verbs (`reduce` etc.). The charter allows C++; Python is assumed
   because the MVP is simulation-only and the binding is the primary consumption
   path today.
2. **Holiday routing:** Void Core's tagged holiday registry is `status:planned`
   upstream. Until it exists, `holiday:spatial` / `holiday:actuator` /
   `holiday:charger` are assumed to route through the existing effect-handler seam
   (`effect <op> [args...]` → host handler), one handler multiplexing on `op`.
3. **Voidscript surface:** the charter's MVP script uses `while`/`let`/`if`/`wait`
   and `$(...)` command substitution. Assumed valid per Void Core SPEC §8, but the
   script must be validated against the real runner before Phase 3 (the `fly` and
   `charge` verbs are Void Buzz holidays, not core verbs — they will be spelled
   `effect fly ...` / `effect charge ...` unless the dispatcher gains custom verbs).
4. **Paper identities:** the arXiv IDs in the charter are recorded as given
   (`confidence:asserted`); they have not been independently verified. See
   [Academic foundations](/references/academic-foundations.md).
5. **Directory naming:** the project directory is `Void Buzz` (with a space);
   the Python package will be `voidbuzz`. Paths in scripts must quote the space.
6. **Native libraries are C++.** Assumption 1 is about the Hive simulation. A
   library that runs inside other Void applications (today [Locate](/concepts/locate.md),
   linked by Void Hormiga on phones and desktops) is C++20 with no dependencies,
   built by CMake from the repository root or added by a host with
   `add_subdirectory(locate)`. (2026-12-20)