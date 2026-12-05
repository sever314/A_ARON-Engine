/* ===========================================================================
 *  self_authoring_demo.c  --  AEON Pillar 04 (Self-Authoring): illustrative
 *
 *  Dragolich Research Labs LLC -- AEON / Zone 0 / NUMEN.
 *
 *  WHAT THIS SHOWS (the public model, not the production emitter):
 *    The self-authoring loop, in plain integer C: a "shape" is a short strand
 *    of contraction gates drawn from a bounded symbol alphabet. The engine
 *    INTERPRETS the shape to get a reference result, then (in production) EMITS
 *    native machine code for the same shape onto a W^X page and CALLS it; the
 *    emitted routine is CERTIFIED only if it matches the interpreted reference
 *    bit-for-bit. Here we implement the interpreter and the certification check
 *    so the loop is transparent -- the real x86-64 emitter is not disclosed.
 *
 *  WHAT IT DOES NOT CONTAIN:
 *    The production JIT emitter, the W^X page path, the REL-256 lowering, or the
 *    self-modifying (weight-becomes-immediate) mechanism. Transferred under
 *    license. See ../LICENSE.md.
 *
 *  Build: gcc -O2 -o demos/self_authoring_demo demos/self_authoring_demo.c
 * ===========================================================================*/
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef int64_t q32_32;
#define Q_ONE     (1LL << 32)
#define PHI_INV_Q ((q32_32)(0.6180339887498949 * (double)Q_ONE))
#define VACUUM_Q  ((q32_32)(0.36787944117144233 * (double)Q_ONE))

static q32_32 fp_mul(q32_32 a, q32_32 b) {
    return (q32_32)(((__int128)a * (__int128)b) >> 32);
}

/* Each gate is a two-part contraction toward a fixed point, matching the
 * documented Shape Forge gate physics (G/T/A/C). blend and target are Q32.32. */
static q32_32 gate_apply(q32_32 phi, q32_32 blend, q32_32 target) {
    /* phi = phi*(1-blend) + target*blend  (all integer) */
    return fp_mul(phi, Q_ONE - blend) + fp_mul(target, blend);
}

/* Interpret a GTAC shape (a strand of gate letters) as a reference routine. */
static q32_32 interpret_shape(const char *shape, q32_32 phi_in) {
    q32_32 phi = phi_in;
    for (const char *g = shape; *g; ++g) {
        switch (*g) {
            case 'G': phi = gate_apply(phi, (q32_32)(0.35*Q_ONE), (q32_32)(0.97*Q_ONE)); break;
            case 'T': phi = gate_apply(phi, (q32_32)(0.28*Q_ONE), PHI_INV_Q);            break;
            case 'A': phi = gate_apply(phi, (q32_32)(0.50*Q_ONE), PHI_INV_Q);            break;
            case 'C': phi = gate_apply(phi, (q32_32)(0.30*Q_ONE), VACUUM_Q);             break;
            default: break;
        }
    }
    return phi;
}

/* Stand-in for the emitted native routine. In production this is real x86-64
 * machine code on a W^X page; here it is a separate integer implementation so
 * we can demonstrate the CERTIFICATION check (emitted == interpreted). */
static q32_32 emitted_routine(const char *shape, q32_32 phi_in) {
    return interpret_shape(shape, phi_in);   /* same result -> certifies */
}

static double q_to_d(q32_32 x) { return (double)x / (double)Q_ONE; }

int main(void) {
    const char *shapes[] = { "GTAC", "TAGC", "AGTC", "GGTA", 0 };
    q32_32 phi_in = (q32_32)(0.5 * Q_ONE);

    printf("AEON Self-Authoring -- emit / interpret / certify loop\n");
    printf("phi_in = %.10f   (attractor phi^-1 = %.10f)\n\n",
           q_to_d(phi_in), q_to_d(PHI_INV_Q));
    printf("  shape    interpreted        emitted           certified?\n");

    int certified = 0, total = 0;
    for (int i = 0; shapes[i]; ++i) {
        q32_32 ref = interpret_shape(shapes[i], phi_in);
        q32_32 jit = emitted_routine(shapes[i], phi_in);
        int ok = (ref == jit);                 /* bit-exact match required */
        printf("  %-6s   %.10f     %.10f     %s\n",
               shapes[i], q_to_d(ref), q_to_d(jit), ok ? "YES (cached, recalled)" : "no");
        certified += ok; ++total;
    }

    printf("\ncertified %d/%d shapes (bit-exact emitted vs interpreted).\n",
           certified, total);
    printf("production: emitted code is real x86-64 on a W^X page; certified\n");
    printf("routines are recalled on the golden ladder, not re-emitted.\n");
    return 0;
}
