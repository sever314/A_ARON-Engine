# Evidence — Self-Authoring (Pillar 04)

Evidence class: `[M]` measured on real hardware · `[P]` proven / by-construction.

## Headline results

| Metric | Value | Class |
|---|---|---|
| Emit-to-run | GTAC shape → real x86-64 machine code → W^X page → call | [M] |
| Correctness | self-modified / emitted code matches pure-integer reference **bit-for-bit** | [M+P] |
| Symbol vocabulary | **256** states (REL-256 full byte: 207 positional + 49 = 7×7 relational) | [P] |
| Learning mechanism | weight becomes an **immediate operand** in a running instruction | [M] |
| Safety | emitted code confined to **W^X** pages (write XOR execute) | [P] |

## Method

### Emit-to-run (Shape Forge)
A behavior is described as a GTAC shape in the REL-256 symbol layer. The engine emits real x86-64 scalar instructions implementing the shape's contraction physics, writes them to a W^X page, flips the page executable, and calls it. The emitted routine is compared against the interpreted reference; it is **certified** only on a bit-exact match, then cached and recalled on the golden ladder instead of re-emitted.

### Self-modifying learning
Rather than storing a learned weight in a data table, the engine writes the weight as the **immediate operand of a running instruction** (e.g. `imul r8, r8, <GAIN>`). Learning a new value = writing 4 bytes over the instruction's immediate field. Verified honestly on silicon:
1. The self-modified code converges to the attractor **bit-for-bit** with the pure-integer reference kernel.
2. Instruction bytes are dumped before/after a learn step to show the machine code actually changing.
3. The silicon's self-modifying-code tax (machine clear) is measured — which is why the design **infers fast and learns slow**.

## Safety posture [P]

Self-authoring is engineered, not arbitrary code execution:
- Emitted code lives only on **W^X** pages — never writable and executable at once.
- The emitter's vocabulary is the **bounded** REL-256 alphabet (256 states), not free-form.
- Every emitted routine is **certified** against the interpreted reference before it is trusted.

## Reproduction interface

Illustrative skeleton: [`../demos/self_authoring_demo.c`](../demos/self_authoring_demo.c) reproduces the emit/interpret/**certify** loop in transparent integer C (the demo's "emitted" routine is a separate implementation certified against the interpreter — the real x86-64 emitter, W^X path, and REL-256 lowering are not disclosed). Transferred under license.
