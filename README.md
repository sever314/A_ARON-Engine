[README.md](https://github.com/user-attachments/files/35913690/README.md)
# AEON Demos

Illustrative, self-contained C skeletons — one per pillar. They demonstrate **what** the engine does (public interface, measured behavior, integer-only model), **not** the proprietary production kernels. Each compiles with nothing but a C compiler and runs in under a second.

| Demo | Pillar | Demonstrates |
|---|---|---|
| `phi_lens_render_demo.c` | 01 Render | φ-lens projection: one integer multiply projects a boundary → 4D voxel address |
| `integer_dynamics_demo.c` | 02 Physics | Deterministic Q32.32 contraction toward the attractor φ⁻¹ — bit-identical on every machine |
| `procedural_field_demo.c` | 03 Worlds | Golden-angle lattice placement + golden O(1) addressing from a world seed |
| `self_authoring_demo.c` | 04 Self-Authoring | Emit / interpret / **certify** loop: emitted routine must match interpreted reference bit-for-bit |

## Build

```
gcc -O2 -o demos/phi_lens_render_demo   demos/phi_lens_render_demo.c
gcc -O2 -o demos/integer_dynamics_demo  demos/integer_dynamics_demo.c
gcc -O2 -o demos/procedural_field_demo  demos/procedural_field_demo.c
gcc -O2 -o demos/self_authoring_demo    demos/self_authoring_demo.c
```

Then run any of them, e.g. `./demos/integer_dynamics_demo`.

## What these skeletons do NOT contain

- The production render kernel, physics integrator, world generator, or JIT emitter.
- The self-modifying (weight-becomes-immediate) mechanism and its W^X page path.
- Minting / sealing internals, calibration, or the REL-256 lowering.

Measured production figures live in [`../evidence/`](../evidence/) and [`../MEASURED_PERFORMANCE.md`](../MEASURED_PERFORMANCE.md). Licensing of the production implementation: [`../LICENSE.md`](../LICENSE.md).
