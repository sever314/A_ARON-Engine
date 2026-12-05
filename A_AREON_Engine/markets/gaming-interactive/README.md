# Market — Gaming & Interactive

**The pitch:** GPU-class worlds, generated and simulated on the CPU, that run identically everywhere — and can rewrite themselves to run faster.

## Where the money is looking

The industry has poured 25 years into making the graphics card faster. The next big thing is not a faster card — it is not needing one. AEON is the engine that removes the GPU from the loop and keeps the frame rate.

## What AEON changes for a studio

| Pain today | AEON |
|---|---|
| GPU BOM cost + driver hell + VRAM budgets | Renders on the CPU you already shipped. Zero GPU dependency. [M] 1,050 fps @ 160×90, 73,200 primitives |
| Desync in multiplayer (float drift across clients) | Bit-identical integer simulation → **free lockstep netcode** [P] |
| Terabytes of baked levels | 56-byte seed → 10 GB world (191,739,611:1). **Ship a universe in a URL** [M] |
| Shader recompile stalls | Certified routines are recalled on the golden ladder, not rebuilt [M] |
| "AI upscaling" locked to vendor hardware | Prediction-by-recall: 27× frame / 331× field, 25.5 dB, on any CPU [M] |
| Non-reproducible bugs | Same seed + inputs → exact replay. Rollback, esports replays, deterministic QA [P] |

## The three headline demos to show a publisher

1. **No-GPU render** — a dense holographic world at 1,050 fps on one core. Pull the graphics card; it keeps running.
2. **Deterministic netcode** — two clients, one seed, bit-identical frames with zero reconciliation.
3. **Universe-in-a-seed** — change one byte, get a new coherent 10 GB world instantly.

## Reachable buyers

Game engines and middleware, studios shipping to low-power / handheld / mobile hardware, cloud-gaming providers (CPU render = cheaper fleets), and multiplayer-first studios who fight desync for a living.

## Commercial model

Architecture transfer (one-time license to the design + integration to your target), not per-seat SaaS. See [`../../LICENSE.md`](../../LICENSE.md). Contact: **danieledward@dragolichresearch.org**.
