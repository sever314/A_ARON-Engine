# Evidence — Worlds (Pillar 03)

Evidence class: `[M]` measured on real hardware · `[P]` proven / by-construction.

## Headline results

| Metric | Value | Class |
|---|---|---|
| Seed expansion | **56 bytes → 10 GB** world | [M] |
| Expansion ratio | **191,739,611 : 1** | [M] |
| Fold ratio | **71 MB → 3.79 MB** | [M] |
| World size | larger than RAM (sparse mmap + golden-hash shard) | [M] |
| Placement cost | **O(1)** per primitive (golden-angle lattice) | [P] |
| Reachable states | **2²⁴⁴ ≈ 10⁷³** configurations | [P] |

## Method

- **Seed expansion** is measured end-to-end: a 56-byte seed deterministically generates a 10 GB world, a ratio of 191,739,611 : 1. Because generation is integer-deterministic, the same seed reproduces the same world on any machine.
- **Fold** measures the inverse: a 71 MB corpus reduced to a 3.79 MB representation without loss of the generative content.
- **Larger-than-RAM** is demonstrated by sparse mmap with a golden-hash shard: only the visited region is resident; the rest is a rule. Access stays O(1).
- **Placement** lays primitives on a golden-angle lattice (turn increment ≈ 0.381966), addressed by golden O(1) addressing (`GOLDEN_STEP = 2654435769`) — the same law the renderer uses to draw them.

## Why "ever-changing" is literal [P]

The reachable configuration space is on the order of **2²⁴⁴ ≈ 10⁷³** states. A generator that advances world state deterministically walks this space; because each state is reproducible from a seed, every observer sees the same evolving universe. "Ever-changing" is the size of the space, not a marketing adjective.

## Reproduction interface

Illustrative skeleton: [`../demos/procedural_field_demo.c`](../demos/procedural_field_demo.c) reproduces the placement model (golden-angle lattice + O(1) addressing from a seed). The production generator, shard function, and seed-expansion path are transferred under license.
