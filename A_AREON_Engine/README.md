# AEON — The Substrate-Native World Engine

**A real-time engine that renders, simulates, generates, and rewrites itself — on integer silicon, with no GPU and no floating-point.**

Dragolich Research Labs LLC · Cleveland, Ohio · built on the Zone 0 / NUMEN substrate
Contact: danieledward@dragolichresearch.org

---

## What this is

Every modern engine — Unreal, Unity, Omniverse — is a stack of dependencies bolted onto a graphics card. AEON is the opposite: one deterministic integer substrate that does **four things at once**, on a single CPU core, bit-for-bit reproducibly, with the graphics card removed from the loop.

1. **RENDER** — a holographic render layer that draws a world by *recall*, not by rasterization.
2. **PHYSICS** — deterministic integer dynamics with a measured speed budget you spend where you want it.
3. **WORLDS** — procedural, ever-changing universes grown from a seed smaller than a tweet.
4. **SELF-AUTHORING** — code that writes and rewrites its own machine instructions while it runs.

All four run on the same floor: **integer-only, Q32.32 fixed-point, bit-exact, deterministic, no GPU, no FPU.** Same input → same bits, on every machine, forever.

---

## Why this changes the game (literally)

The graphics industry has spent 25 years making the graphics card faster. Nobody removed it. AEON removes it — and the numbers say you don't lose anything worth keeping:

| What you're told you need a GPU for | What AEON measures on one CPU core |
|---|---|
| Real-time frames | **1,050 fps** at 160×90 rendering **73,200** primitives, **0.95 ms/frame** [M] |
| Fill rate | **~953 M voxels/s**, **1.08 ns/voxel** [M] |
| "AI upscaling" / frame prediction | Prediction-by-recall: **27× whole-frame**, **331× field generation**, PSNR **25.5 dB** [M] |
| Physics steps | **~2.1×10⁹ integer steps/s**; grounded op **0.56 ns** vs ungrounded search **~2000 ns** [M] |
| Giant open worlds | Seed **56 bytes → 10 GB** world (**191,739,611 : 1**); world larger than RAM via sparse shard [M] |
| Determinism across machines | Bit-exact Q32.32 — **zero** floating-point drift, by construction [P] |

`[M]` = measured on real hardware · `[P]` = proven / by-construction. Every number on this page traces to a file in [`evidence/`](evidence/).

**The pitch in one line:** *GPU-class worlds, generated and simulated on the CPU, that run identically on a phone, a laptop, or a microcontroller — and can rewrite themselves to run faster.*

---

## The four pillars

| Pillar | What it delivers | Zone 0 subdomains it composes | Docs |
|---|---|---|---|
| 🖥 **Render** | Holographic integer render layer, no GPU | 0.5 addressing · 0.4 integer floor | [pillars/01-render](pillars/01-render/) |
| ⚙ **Physics** | Deterministic integer dynamics + speed budget | 0.4 integer floor · 0.1 energy · 0.5 addressing | [pillars/02-physics](pillars/02-physics/) |
| 🌌 **Worlds** | Procedural, ever-changing universes from a seed | 0.5 addressing · 0.6 sparse medium | [pillars/03-worlds](pillars/03-worlds/) |
| 🧬 **Self-Authoring** | Code that emits and rewrites its own machine code | 0.8 REL-256 symbol layer · 0.4 integer floor | [pillars/04-self-authoring](pillars/04-self-authoring/) |

These are **not four products**. They are four faces of one substrate. The same golden-ratio addressing that makes the renderer O(1) is what grows the worlds, budgets the physics, and indexes the self-authored code. That is why they compose instead of colliding.

---

## See it move

- **[visualizations/aeon_observatory.html](visualizations/aeon_observatory.html)** — the whole engine on one screen: render fill-rate, physics budget, world-growth curve, self-authoring loop. Offline, no dependencies, open it in any browser.
- **[visualizations/holographic_render_observatory.html](visualizations/holographic_render_observatory.html)** — the render layer in detail.

## Run it

Illustrative, self-contained C skeletons — they show *what* the engine does (public interface, measured behavior, integer-only model), not the proprietary production kernel. See [`demos/`](demos/).

```
gcc -O2 -o demos/phi_lens_render_demo   demos/phi_lens_render_demo.c
gcc -O2 -o demos/integer_dynamics_demo  demos/integer_dynamics_demo.c
gcc -O2 -o demos/procedural_field_demo  demos/procedural_field_demo.c
gcc -O2 -o demos/self_authoring_demo    demos/self_authoring_demo.c
```

## Markets

Money is looking for the next big thing. Here is where AEON walks in the door:

- **[Gaming & interactive](markets/gaming-interactive/)** — GPU-class worlds with no GPU BOM cost; deterministic netcode for free.
- **[Simulation & digital twins](markets/simulation-digital-twins/)** — bit-exact reproducibility is a compliance feature, not a nice-to-have.
- **[Generative media](markets/generative-media/)** — infinite worlds from a seed, authored by the engine itself.

---

## What is published vs. what is transferred

This repository publishes the **architecture and its measured results** — interfaces, envelopes, illustrative skeletons — for evaluation and citation. It does **not** disclose the production implementation (kernels, minting/sealing internals, calibration, the self-authoring emitter).

The production engine is delivered under **architecture transfer** — a one-time license to the design, ARM-style, not a SaaS rental. We are digital architects. You get the blueprint and the right to build on it. See [`LICENSE.md`](LICENSE.md).

## Provenance & citation

- Substrate DOI: `10.5281/zenodo.21514923`
- Zenodo community: `zenodo.org/communities/pi_origin_architecture`
- Zone 0 substrate portfolio: `codeberg.org/Dragolich_Research_Labs_LLC/Zone-0-Portfolio`

© Dragolich Research Labs LLC. All rights reserved. Architecture transfer only.
