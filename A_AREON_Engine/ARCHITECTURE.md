# AEON Architecture

AEON is an **application layer** over the Zone 0 substrate. It does not introduce new physics; it composes the substrate's subdomains into four capabilities. This document maps every pillar to the subdomains it uses, so a reviewer can see there is nothing bolted on — only recomposition.

## The substrate floor (Zone 0)

Everything below the pillars is the published Zone 0 substrate:

- **0.1 — Voltage / energy substrate:** self-metering package power (RAPL MSR), adaptive reduction.
- **0.4 — Integer arithmetic floor:** Q32.32 fixed-point, CORDIC transcendentals (28-iter, K=0.6072529350), 128-bit exact intermediates. No FPU.
- **0.5 — Golden O(1) addressing:** single multiply-shift with `GOLDEN_STEP = 2654435769`; constant-time, occupancy-independent.
- **0.6 — Sparse / large medium:** worlds larger than RAM via golden-hash sharding and sparse mmap.
- **0.7 — Sealed record medium:** append-only hash-chained ledger (deterministic replay / provenance).
- **0.8 — REL-256 symbol layer:** full-byte (256-state) bytecode/symbol alphabet — the substrate's instruction vocabulary.

## The four pillars × subdomains

| Capability | 0.1 energy | 0.4 integer | 0.5 addressing | 0.6 sparse | 0.7 sealed | 0.8 REL-256 |
|---|:--:|:--:|:--:|:--:|:--:|:--:|
| **Render** | · | ● | ● | · | · | · |
| **Physics** | ● | ● | ● | · | ○ | · |
| **Worlds** | · | ● | ● | ● | ○ | · |
| **Self-Authoring** | · | ● | ● | · | ● | ● |

● = primary dependency · ○ = uses when replay/provenance is required

## Why the pillars compose instead of colliding

The single design decision that unifies AEON is **golden-ratio addressing (0.5)**:

- The **renderer** projects a primitive's boundary to a voxel address with one integer multiply — the same multiply-shift.
- The **world generator** places primitives on a golden-angle lattice — the addressing *is* the placement rule.
- The **physics** budget indexes subsystems on the golden ladder, so "recall" (a resident read) replaces "search."
- The **self-authoring** layer indexes emitted code shapes on the same ladder, so a learned routine is *recalled*, not recompiled.

One addressing law → four capabilities. That is the architecture. There is no fifth thing to buy.

## Determinism contract

AEON makes one hard promise that GPU stacks structurally cannot: **same input → same bits, on every machine.** This follows from the integer floor (0.4) — there is no floating-point rounding, no driver nondeterminism, no GPU scheduling variance. Frames, physics steps, and generated worlds are reproducible and replayable from a seed. This is a `[P]` (by-construction) property, not a benchmark.

## What is interface vs. implementation

Published here: the composition, the interfaces, the measured envelopes, illustrative skeletons.
Transferred under license: the production render kernel, the physics integrator, the world generator, and the self-authoring emitter. See [`LICENSE.md`](LICENSE.md).
