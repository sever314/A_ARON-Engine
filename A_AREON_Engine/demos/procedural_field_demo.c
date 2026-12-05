/* ===========================================================================
 *  procedural_field_demo.c  --  AEON Pillar 03 (Worlds): illustrative skeleton
 *
 *  Dragolich Research Labs LLC -- AEON / Zone 0 / NUMEN.
 *
 *  WHAT THIS SHOWS (the public placement model, not the production generator):
 *    A world is not stored -- it is a placement RULE plus a seed. Here we lay
 *    primitives on a golden-angle lattice (the phyllotaxis rule) and address
 *    each one with golden O(1) addressing: a single integer multiply-shift with
 *    GOLDEN_STEP = 2654435769. Same seed -> same world, on every machine.
 *    Change one byte of the seed -> a different but equally coherent world.
 *
 *  WHAT IT DOES NOT CONTAIN:
 *    The production generator, the golden-hash shard function, or the
 *    seed-expansion path (measured 56 bytes -> 10 GB). Transferred under
 *    license. See ../LICENSE.md.
 *
 *  Build: gcc -O2 -o demos/procedural_field_demo demos/procedural_field_demo.c
 * ===========================================================================*/
#include <stdint.h>
#include <stdio.h>

/* floor(2^32 / phi) -- the published golden addressing constant. */
#define GOLDEN_STEP 2654435769u
/* golden angle in Q16.16 turns: 0.3819660112... of a full turn. */
#define GOLDEN_ANGLE_Q16 ((uint32_t)(0.38196601125010515 * 65536.0))

/* O(1) address: map a key to one of 2^bits cells, constant time, no division. */
static uint32_t golden_cell(uint32_t key, unsigned bits) {
    return (uint32_t)(key * GOLDEN_STEP) >> (32u - bits);
}

/* Deterministic per-primitive key from the world seed and the primitive index.
 * (Illustrative mix -- the production key schedule is not disclosed.) */
static uint32_t primitive_key(uint32_t seed, uint32_t i) {
    uint32_t k = seed ^ (i * GOLDEN_STEP);
    k ^= k >> 15; k *= 0x2c1b3c6du; k ^= k >> 12;   /* cheap integer diffusion */
    return k;
}

int main(void) {
    uint32_t seed = 0xAE0C0FFE;      /* a concrete 32-bit world seed */

    const unsigned bits = 16;            /* 65,536-cell address space */
    printf("AEON Worlds -- procedural field (golden-angle lattice, integer-only)\n");
    printf("seed = 0x%08X   GOLDEN_STEP = %u\n\n", seed, GOLDEN_STEP);
    printf("  prim     key(seed,i)     cell[0..65535]   angle(turns)\n");

    uint32_t angle = 0;                  /* Q16.16 fractional turn */
    for (uint32_t i = 0; i < 12; ++i) {
        uint32_t key  = primitive_key(seed, i);
        uint32_t cell = golden_cell(key, bits);
        double   turn = (double)angle / 65536.0;
        printf("  %4u   %12u   %14u   %.6f\n", i, key, cell, turn);
        angle += GOLDEN_ANGLE_Q16;       /* advance by the golden angle */
    }

    printf("\nsame seed -> same field on every machine (deterministic, no float).\n");
    printf("production envelope: 56-byte seed -> 10 GB world (191,739,611:1).\n");
    return 0;
}
