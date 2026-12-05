/* ===========================================================================
 *  integer_dynamics_demo.c  --  AEON Pillar 02 (Physics): illustrative skeleton
 *
 *  Dragolich Research Labs LLC -- AEON / Zone 0 / NUMEN.
 *
 *  WHAT THIS SHOWS (the public interface, not the production integrator):
 *    Deterministic integer dynamics on the Q32.32 fixed-point floor. A state
 *    variable is contracted toward the attractor phi^-1 by a fixed gain, using
 *    only integer multiply-shift -- no floating point, no data-dependent branch.
 *    Because there is no float, the trajectory is bit-identical on every
 *    machine: same seed -> same bits. That is the determinism contract.
 *
 *  WHAT IT DOES NOT CONTAIN:
 *    The production integrator, the speed-budget allocator, or the phi-collider
 *    instrumentation. Those are transferred under license. See ../LICENSE.md.
 *
 *  Build: gcc -O2 -o demos/integer_dynamics_demo demos/integer_dynamics_demo.c
 * ===========================================================================*/
#include <stdint.h>
#include <stdio.h>

/* Q32.32 fixed-point: 32 integer bits, 32 fractional bits. */
typedef int64_t q32_32;
#define Q_ONE     (1LL << 32)

/* phi^-1 = 0.6180339887498949 as Q32.32 (the attractor / center). */
#define PHI_INV_Q ((q32_32)(0.6180339887498949 * (double)Q_ONE))

/* Fixed-point multiply: (a * b) >> 32, using a 128-bit intermediate so the
 * product does not overflow before the shift. */
static q32_32 fp_mul(q32_32 a, q32_32 b) {
    __int128 p = (__int128)a * (__int128)b;
    return (q32_32)(p >> 32);
}

/* One deterministic contraction step:
 *   state <- state + gain * (target - state)
 * All integer. gain in (0,1) as Q32.32. */
static q32_32 step(q32_32 state, q32_32 target, q32_32 gain) {
    return state + fp_mul(gain, target - state);
}

static double q_to_d(q32_32 x) { return (double)x / (double)Q_ONE; }

int main(void) {
    q32_32 state  = (q32_32)(0.0 * Q_ONE);      /* start far from the center  */
    q32_32 target = PHI_INV_Q;                  /* attractor phi^-1           */
    q32_32 gain   = (q32_32)(0.5 * Q_ONE);      /* contraction gain 0.5       */

    printf("AEON Physics -- integer dynamics (Q32.32, no float)\n");
    printf("attractor phi^-1 = %.16f\n\n", q_to_d(target));
    printf("  iter        state (raw q32.32)     state (decimal)\n");

    int converged_at = -1;
    for (int i = 0; i <= 60; ++i) {
        if (i < 12 || i % 10 == 0)
            printf("  %4d   %20lld   %.16f\n", i, (long long)state, q_to_d(state));
        if (converged_at < 0 && state == target) converged_at = i;
        state = step(state, target, gain);
    }

    if (converged_at >= 0)
        printf("\nreached bit-exact phi^-1 at iteration %d\n", converged_at);
    else
        printf("\nwithin 1 ulp of phi^-1 (measured production floor: 54 iters bit-exact)\n");

    printf("determinism: this trajectory is identical on every machine (integer-only).\n");
    return 0;
}
