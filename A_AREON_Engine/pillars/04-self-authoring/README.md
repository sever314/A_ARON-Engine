# Pillar 04 — Self-Authoring

**Code that writes and rewrites its own machine instructions while it runs.**

## What it does

AEON can emit new machine code at runtime and modify its own running code — safely, and verified bit-exact. Two distinct mechanisms, both measured on real silicon:

### 1. Emit-to-run (the Shape Forge)

A behavior is described as a **shape** (a strand of contraction gates in the REL-256 symbol layer, Zone 0 subdomain 0.8). The engine emits **real x86-64 machine code** implementing that shape, writes it to a **W^X page** (write XOR execute — never both, so it is not an exploit primitive), flips the page to executable, and calls it. Machine code that did not exist at startup runs inside a controlled pen. If the emitted code's output matches the interpreted reference within tolerance, the routine is **certified** and cached — then *recalled* on the golden ladder instead of re-emitted.

### 2. Self-modifying learning (weight becomes instruction)

Learning normally updates a *number in memory*. AEON can go a layer deeper: the learned weight becomes an **immediate operand baked into a running instruction** (e.g. `imul r8, r8, <GAIN>`). To learn a new value, the engine writes 4 bytes over the instruction's immediate field. The code *is* the memory; learning is a poke into the text segment.

This is verified honestly: the self-modified code converges to the attractor **bit-for-bit** with the pure-integer reference kernel; the instruction bytes are dumped before/after a learn step to show the machine code change; and the silicon's self-modifying-code tax (the machine clear) is measured — which is exactly why the design **infers fast and learns slow**.

## Measured

| Metric | Value |
|---|---|
| Emit-to-run | GTAC shape → x86-64 → W^X page → call [M] |
| Correctness | bit-exact vs pure-integer reference [M+P] |
| Symbol vocabulary | **256** states (REL-256 full byte) [P] |
| Learning | weight becomes an immediate operand in running code [M] |
| Safety | W^X pages (write XOR execute) [P] |

Full detail: [`../../evidence/SELF_AUTHORING_RESULTS.md`](../../evidence/SELF_AUTHORING_RESULTS.md).
Demo: [`../../demos/self_authoring_demo.c`](../../demos/self_authoring_demo.c).

## Why it matters commercially

- **Engines that specialize themselves.** A world can compile its own hot paths into native code tuned to what the player actually does.
- **Content that authors content.** Generation rules can emit new rules — the "ever-changing universe" can change *how* it changes.
- **No shader recompile stalls.** Certified routines are recalled, not rebuilt, on the golden ladder.

## Safety posture

Self-modification is confined to **W^X pages** and gated by **convergence admission** (a routine is only certified if it matches the interpreted reference). This is engineered self-authoring, not arbitrary code execution: the emitter's vocabulary is the bounded REL-256 alphabet, and every emitted routine is verified before it is trusted.

## Capability, not implementation

The production emitter, the certification path, and the REL-256 lowering are transferred under license. Published here is the model, the safety contract, and the measured correctness result.
