/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Normalize the three rows of the matrix. */
void matrix_normalize_rows_weapons(vu0_q *m) {
    u8 scratch[0x20] __attribute__((aligned(16))); /* squared length, then zero row */
    vu0_q sq;
    vu0_q ones;
    vu0_q weight;
    vu0_q sum;
    s32 bits;
    vu0_q *row1;
    vu0_q *row2;

    sq = vu0_mul(m[0], m[0]);
    ones = vu0_ones();
    weight = vu0_copy(ones);
    sum = vu0_sum_scheduled_xyz(sq, ones);
    bits = vu0_begin_normalize(sum, (vu0_q *)scratch);
    if (bits) {
        m[0] = vu0_apply_unit_xyz(&m[0]);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *(vu0_q *)(scratch + 0x10) = zero;
        m[0] = zero;
    }
    sum = vu0_reduce_scheduled_xyz(vu0_mul(m[1], m[1]), weight);
    row1 = &m[1];
    bits = vu0_begin_normalize(sum, (vu0_q *)scratch);
    if (bits) {
        *row1 = vu0_apply_unit_xyz(row1);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *(vu0_q *)(scratch + 0x10) = zero;
        m[1] = zero;
    }
    sum = vu0_reduce_scheduled_xyz(vu0_mul(m[2], m[2]), weight);
    row2 = &m[2];
    bits = vu0_begin_normalize(sum, (vu0_q *)scratch);
    if (bits) {
        *row2 = vu0_apply_unit_xyz(row2);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *(vu0_q *)(scratch + 0x10) = zero;
        m[2] = zero;
    }
}
