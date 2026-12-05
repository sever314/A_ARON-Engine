# Pillar 03 — Worlds

**Procedural, ever-changing universes grown from a seed smaller than a tweet — and larger than RAM.**

## What it does

AEON generates worlds by *placement rule*, not by storage. Primitives are laid down on a **golden-angle lattice** using the same O(1) addressing (Zone 0 subdomain 0.5) the renderer uses to draw them — so generation and rendering share one law. The world does not live in a level file; it lives in a **seed** plus the generation rule.

Two capabilities define the pillar:

### 1. Seeds that expand into universes

A world is grown deterministically from a tiny seed. Measured expansion: **56 bytes → 10 GB**, a ratio of **191,739,611 : 1**. The seed is the world — reproducible, shareable, and versionable as a handful of bytes. Change one byte, get a different-but-coherent universe.

Because generation is deterministic (integer floor, no float), the *same* seed produces the *same* world on every machine — so a 56-byte string is a shareable, replayable universe.

### 2. Worlds larger than RAM

Space is addressed sparsely: a **golden-hash shard** maps coordinates to storage so that only the touched region is resident. The world can exceed physical memory (and be sharded across drives) via sparse mmap, while access stays O(1). You stream what you visit; the rest is a rule, not a cost.

The reachable configuration space is combinatorially enormous — on the order of **2²⁴⁴ ≈ 10⁷³** states — so "ever-changing" is not a marketing word; it is the size of the space the generator walks.

## Measured

| Metric | Value |
|---|---|
| Seed expansion | **56 bytes → 10 GB** (191,739,611 : 1) [M] |
| Fold ratio | **71 MB → 3.79 MB** [M] |
| World size | larger than RAM (sparse mmap + golden-hash shard) [M] |
| Placement cost | O(1) per primitive (golden-angle lattice) [P] |
| Reachable states | **2²⁴⁴ ≈ 10⁷³** [P] |

Full detail: [`../../evidence/WORLDS_RESULTS.md`](../../evidence/WORLDS_RESULTS.md).
Demo: [`../../demos/procedural_field_demo.c`](../../demos/procedural_field_demo.c).

## Why it matters commercially

- **Ship a universe in a URL.** A 56-byte seed is the whole world; distribution cost collapses.
- **Infinite content, zero storage.** No terabytes of baked levels — the rule generates on demand, identically everywhere.
- **Living worlds.** The generator can advance the world state deterministically over time — an "ever-changing universe" that every player still sees identically.

## Capability, not implementation

The generator, the shard function, and the seed-expansion path are transferred under license. Published here is the placement model and the measured expansion envelope.
