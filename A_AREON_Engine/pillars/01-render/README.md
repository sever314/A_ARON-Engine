# Pillar 01 — Render

**A holographic render layer that draws a world by recall, not rasterization — on one CPU core, no GPU.**

## What it does

AEON's renderer projects a scene's primitives (discs / boundary elements) directly to a 4D voxel address using **golden O(1) addressing** (Zone 0 subdomain 0.5) over the **integer floor** (0.4). There is no triangle pipeline, no shader cores, no graphics driver. A frame is assembled by projecting a cache-resident boundary set through a φ-lens — one integer multiply per projection.

Because the boundary set is cache-resident and the lens is occupancy-independent, **fill rate stays flat as the world grows**. You are not paying per-triangle; you are paying per-voxel-touched, and that cost is constant.

## Measured

| Metric | Value |
|---|---|
| Frame rate | **1,050 fps** @ 160×90 rendering 73,200 primitives [M] |
| Frame time | **0.95 ms/frame**, single core, no GPU [M] |
| Fill rate | **~953 M voxels/s** (924.7 M this run) [M] |
| Per-voxel | **1.08 ns/voxel** [M] |
| World footprint | **1.17 MB** cache-resident [M] |
| Prediction-by-recall | **27×** whole-frame, **331×** field-gen, PSNR **25.5 dB** vs identical-shader ground truth [M] |

Full detail: [`../../evidence/RENDER_RESULTS.md`](../../evidence/RENDER_RESULTS.md).
Demo: [`../../demos/phi_lens_render_demo.c`](../../demos/phi_lens_render_demo.c).
Visualization: [`../../visualizations/holographic_render_observatory.html`](../../visualizations/holographic_render_observatory.html).

## Prediction-by-recall (the "AI upscaling" answer)

GPU stacks now lean on learned frame interpolation. AEON's equivalent, **prediction-by-recall**, computes a frame by looking up what it already resolved on the golden ladder rather than recomputing it: **27× whole-frame** and **331× field-generation** speedups at **25.5 dB PSNR** against the identical-shader ground truth. It is not a neural net bolted on — it is the same addressing law used to skip work.

## Why it matters commercially

- **Zero GPU BOM.** The render target is the CPU you already shipped. No discrete card, no driver stack, no VRAM budget.
- **Runs anywhere the substrate runs** — down to microcontroller-class targets, identically.
- **Deterministic frames.** Same scene → same pixels, every machine. Replays and netcode become trivial (see Physics pillar).

## Capability, not implementation

This describes *what* the render layer achieves and *how it composes* the substrate — not the production kernel. The φ-lens projection kernel, the boundary-minting path, and the recall LUT construction are transferred under license, not published.
