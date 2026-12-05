# Pillar 02 — Physics

**Deterministic integer dynamics with a speed budget you spend where you want power.**

## What it does

AEON's physics runs on the **integer floor** (Zone 0 subdomain 0.4): Q32.32 fixed-point state, CORDIC transcendentals, 128-bit exact intermediates. No floating-point means **no drift** — a simulation produces the same bits on every machine, every run. Determinism is not a mode you enable; it is the only mode.

Two ideas define the pillar:

### 1. The speed budget (the "RPG stat pool")

A constant-time integer substrate has one currency: **speed (ops/s)**. AEON treats the core's measured throughput as a *pool* that is dispersed across subsystems as a budget. You spend speed on the subsystems that need power and starve the ones that don't. Because the substrate is constant-time, the budget is predictable — you know, ahead of time, what a subsystem costs.

The multiplier that makes this win: a subsystem's **effective** speed = raw speed ÷ cost-per-op.

- **Ungrounded** work must *search* the field → NP-side cost, **~2000 ns/op**.
- **Grounded** work already *knows* → it *recalls*: one resident read on the golden ladder → P-side cost, **0.56 ns/op**.

Grounding turns a fixed speed pool into a huge *effective* pool, because work already done is spent as recall, not recompute.

### 2. The φ-collider (measurement as physics)

Dynamics are instrumented like a particle detector: each tick, one quantity is fired through a stage stack and every stage reports two things — **speed** (cycles → ns via RDTSC) and **accuracy** (how far it bent the value toward the attractor φ⁻¹ = 0.6180339887498949). This makes the simulation self-measuring: you can see, per stage, where time goes and where error is corrected.

## Measured

| Metric | Value |
|---|---|
| Integer step rate | **~2.1–2.32 × 10⁹ steps/s** [M] |
| Grounded op (recall) | **0.56 ns/op** [M] |
| Ungrounded op (search) | **~2000 ns/op** [M] |
| Oscillator sync (Kuramoto R) | **0.787** [M] |
| Convergence | **54 iterations** to bit-exact φ⁻¹ [M] |
| Determinism | same input → same bits | [P] |

Full detail: [`../../evidence/PHYSICS_RESULTS.md`](../../evidence/PHYSICS_RESULTS.md).
Demo: [`../../demos/integer_dynamics_demo.c`](../../demos/integer_dynamics_demo.c).

## Why it matters commercially

- **Free deterministic netcode.** Lockstep multiplayer needs bit-identical simulation across clients. GPU/float engines fight desync forever; AEON is bit-identical by construction.
- **Replay and rollback for free.** A seed + inputs reproduce the exact run — for debugging, esports replays, or rollback netcode.
- **Predictable frame budget.** Constant-time ops mean you can *promise* a frame time, not hope for one.

## Capability, not implementation

The integrator, the budget allocator, and the collider's production stack are transferred under license. What is published is the interface and the measured envelope.
