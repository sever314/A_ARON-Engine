# Evidence — Physics (Pillar 02)

Evidence class: `[M]` measured on real hardware · `[P]` proven / by-construction.

## Headline results

| Metric | Value | Class |
|---|---|---|
| Integer step rate | **~2.1–2.32 × 10⁹ steps/s** (single core) | [M] |
| Grounded op (recall) | **0.56 ns/op** | [M] |
| Ungrounded op (search) | **~2000 ns/op** | [M] |
| Effective-speed multiplier | recall vs search ≈ **3,500×** on the hot path | [M] |
| Oscillator sync (Kuramoto R) | **0.787** | [M] |
| Convergence | **54 iterations** to bit-exact φ⁻¹ | [M] |
| Determinism | same input → same bits (Q32.32, no FPU) | [P] |

## Method

- Step rate is measured on the integer floor (Q32.32) on a single CPU core (RDTSC → ns).
- The grounded/ungrounded contrast is measured on the same hot op: a *grounded* op recalls a resident value on the golden ladder (0.56 ns); an *ungrounded* op searches the field (~2000 ns). The ratio is why "grounding" is a speed strategy, not a slogan.
- Oscillator synchronization is measured as the Kuramoto order parameter R over a coupled-oscillator run (R = 0.787).
- Convergence is measured as the iteration count for a Q32.32 contraction to reach the attractor φ⁻¹ bit-for-bit (54 iterations).

## The determinism contract [P]

Because state and arithmetic are integer (Q32.32) with 128-bit exact intermediates and CORDIC transcendentals — no floating point anywhere — a simulation is bit-identical across machines and runs. This is a structural property, not a benchmark: there is no rounding mode, no FPU, no driver, and no scheduler nondeterminism in the loop. Consequences: free lockstep netcode, free replay/rollback, and a frame budget you can promise instead of hope for.

## Reproduction interface

Illustrative skeleton: [`../demos/integer_dynamics_demo.c`](../demos/integer_dynamics_demo.c) reproduces the deterministic contraction (integer-only, converges to within 1 ulp of φ⁻¹ in the demo; production floor is 54 iterations bit-exact). The production integrator, budget allocator, and φ-collider instrumentation are transferred under license.
