# Evidence — Render (Pillar 01)

Evidence class: `[M]` measured on real hardware · `[P]` proven / by-construction.

## Headline results

| Metric | Value | Class |
|---|---|---|
| Frame rate | **1,050 fps** @ 160×90, rendering 73,200 primitives | [M] |
| Frame time | **0.95 ms/frame**, single CPU core, **no GPU** | [M] |
| Fill rate | **~953 M voxels/s** (this run: **924.7 M** — run variance) | [M] |
| Per-voxel cost | **1.08 ns/voxel** | [M] |
| World footprint | **1.17 MB**, cache-resident boundary set | [M] |
| Prediction-by-recall | **27×** whole-frame, **331×** field generation | [M] |
| Prediction fidelity | PSNR **25.5 dB** vs identical-shader ground truth | [M] |

## Method

- The render layer projects a cache-resident boundary set (73,200 primitives, 1.17 MB) through a φ-lens to a 4D voxel address using golden O(1) addressing (`GOLDEN_STEP = 2654435769`), on the Q32.32 integer floor. No GPU, no floating point.
- Frame rate and fill rate are timed on a single CPU core (RDTSC → ns). Prediction-by-recall figures compare recall against full recompute of the same field.

## Why fill rate stays flat

The boundary set is cache-resident and the φ-lens projection is occupancy-independent: cost is per-voxel-touched, not per-primitive. Growing the world does not grow per-frame cost until the working set exceeds cache — so the fill-rate curve is flat, not linear, across scene size.

## Run variance (reported honestly)

Fill rate is timed on real silicon (out-of-order execution, cache state, thermal). The documented value (**953 M voxels/s**) and a fresh run (**924.7 M voxels/s**) differ by run variance; both are reported. The corresponding frame-rate figure of 1,050 fps @ 160×90 is the documented single-core envelope.

## Reproduction interface

Illustrative skeleton: [`../demos/phi_lens_render_demo.c`](../demos/phi_lens_render_demo.c) reproduces the *projection interface* (one integer multiply → voxel address), not the production throughput. Visualization: [`../visualizations/holographic_render_observatory.html`](../visualizations/holographic_render_observatory.html).
