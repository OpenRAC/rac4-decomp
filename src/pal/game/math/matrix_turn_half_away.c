/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/pal/game.h"

extern void matrix_turn_half_toward(s32, vu0_q);

/* Calls `matrix_turn_half_toward` with the direction negated, turning the matrix half way away from it. */
void matrix_turn_half_away(s32 matrix, vu0_q direction) {
    vu0_q vec0;
    vu0_q vec1;
    vu0_q vec2;

    vec0 = vu0_from_quad(direction);
    vec1 = vu0_scalar((s32)0xBF800000);
    vec2 = vu0_scale_xyz(vec0, vec1);
    matrix_turn_half_toward(matrix, vec2);
}
