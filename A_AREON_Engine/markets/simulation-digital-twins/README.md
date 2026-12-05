# Market — Simulation & Digital Twins

**The pitch:** in simulation, bit-exact reproducibility is not a nice-to-have — it is the deliverable. AEON is deterministic by construction.

## Why determinism is the product

A digital twin, a scientific simulation, or a certified model is only as trustworthy as its reproducibility. Floating-point + GPU stacks give you results that vary by machine, driver, and scheduling. AEON's integer floor (Q32.32, no FPU) gives **the same bits on every machine, every run** — a `[P]` property, not a tuning exercise.

## What AEON delivers here

| Requirement | AEON |
|---|---|
| Reproducible across hardware | Bit-exact integer simulation — no float drift, no driver variance [P] |
| Auditable / replayable runs | Seed + inputs reproduce the exact run; optional sealed hash-chained ledger (146,463 records, zero collisions) [M] |
| Predictable compute cost | Constant-time integer ops → a frame/step budget you can promise [M] |
| Low power / edge deployment | 26 → 9.5 W adaptive (−63%); 145 KB binary; runs to microcontroller class [M] |
| Massive state spaces | Worlds larger than RAM via sparse golden-hash shard; 2²⁴⁴ ≈ 10⁷³ reachable states [M/P] |
| High-throughput dynamics | ~2.32×10⁹ integer steps/s per core [M] |

## Reachable buyers

Industrial digital-twin platforms, robotics/AV simulation, scientific computing groups that need reproducible results, regulated modeling (where "same input → same output" is a compliance line), and edge-simulation on constrained hardware.

## The demo to show

Run the same simulation on two different machines from the same seed; diff the output bit-for-bit; show zero difference. Then pull the power budget and show it still runs at the edge.

## Commercial model

Architecture transfer to your target platform, with the determinism contract in writing. See [`../../LICENSE.md`](../../LICENSE.md). Contact: **danieledward@dragolichresearch.org**.
