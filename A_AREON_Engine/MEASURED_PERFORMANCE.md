# AEON — Measured Performance

Every figure below is either **measured on real hardware [M]** or **proven / by-construction [P]**. Where a documented value and a fresh run differ, both are shown and the variance is stated — nothing is smoothed. Per-pillar detail lives in [`evidence/`](evidence/).

## Render (pillar 01)

| Metric | Value | Class | Source |
|---|---|---|---|
| Frame rate | **1,050 fps** @ 160×90, 73,200 primitives | [M] | evidence/RENDER_RESULTS.md |
| Frame time | **0.95 ms/frame**, single CPU core, no GPU | [M] | evidence/RENDER_RESULTS.md |
| Fill rate | **~953 M voxels/s** (924.7 M this run — run variance) | [M] | evidence/RENDER_RESULTS.md |
| Per-voxel cost | **1.08 ns/voxel** | [M] | evidence/RENDER_RESULTS.md |
| World footprint | **1.17 MB** (cache-resident boundary set) | [M] | evidence/RENDER_RESULTS.md |
| Prediction-by-recall | **27×** whole-frame, **331×** field-gen, PSNR **25.5 dB** | [M] | evidence/RENDER_RESULTS.md |

## Physics (pillar 02)

| Metric | Value | Class | Source |
|---|---|---|---|
| Integer step rate | **~2.1–2.32 × 10⁹ steps/s** | [M] | evidence/PHYSICS_RESULTS.md |
| Grounded op (recall) | **0.56 ns/op** | [M] | evidence/PHYSICS_RESULTS.md |
| Ungrounded op (search) | **~2000 ns/op** | [M] | evidence/PHYSICS_RESULTS.md |
| Oscillator sync (Kuramoto R) | **0.787** | [M] | evidence/PHYSICS_RESULTS.md |
| Convergence to attractor | **54 iterations** to bit-exact φ⁻¹ | [M] | evidence/PHYSICS_RESULTS.md |
| Determinism | same input → same bits (Q32.32) | [P] | ARCHITECTURE.md |

## Worlds (pillar 03)

| Metric | Value | Class | Source |
|---|---|---|---|
| Seed expansion | **56 bytes → 10 GB** (191,739,611 : 1) | [M] | evidence/WORLDS_RESULTS.md |
| Fold ratio | **71 MB → 3.79 MB** | [M] | evidence/WORLDS_RESULTS.md |
| World size | larger than RAM (sparse mmap + golden-hash shard) | [M] | evidence/WORLDS_RESULTS.md |
| Field generation | golden-angle lattice, O(1) placement per primitive | [P] | evidence/WORLDS_RESULTS.md |
| State space | **2²⁴⁴ ≈ 10⁷³** reachable configurations | [P] | evidence/WORLDS_RESULTS.md |

## Self-Authoring (pillar 04)

| Metric | Value | Class | Source |
|---|---|---|---|
| Emit-to-run | GTAC shape → x86-64 machine code → W^X page → call | [M] | evidence/SELF_AUTHORING_RESULTS.md |
| Correctness of self-modified code | bit-exact vs pure-integer reference | [M+P] | evidence/SELF_AUTHORING_RESULTS.md |
| Symbol vocabulary | **256** states (REL-256 full byte) | [P] | evidence/SELF_AUTHORING_RESULTS.md |
| Learning mechanism | weight becomes an immediate operand in running code | [M] | evidence/SELF_AUTHORING_RESULTS.md |

## Whole-substrate envelope (Zone 0, for context)

| Metric | Value | Class |
|---|---|---|
| Addressing speedup | **147,633× peak / 5,700× mean** | [M] |
| Power | **26 → 9.5 W (−63%)** adaptive | [M] |
| Binary | **145 KB**, RSS **9.2 MB**, CPU **1.6%** | [M] |
| Stability | **68.5 days** continuous, stable throughput | [M] |
| Integrity | **146,463** sealed records, zero collisions | [M] |

## Reproduction notes

- Numbers are single-core unless stated. Fill-rate and step-rate figures show run-to-run variance because they are timed on real silicon (out-of-order execution, cache state, thermal). The **documented** value and the **fresh-run** value are both reported.
- Illustrative skeletons in [`demos/`](demos/) reproduce the *interface and integer model*, not the production throughput. Production figures come from the transferred implementation.
