/* cflags: @ee29-01 -O2 -G0 -ffast-math -fno-delayed-branch */
/* PAL SCES_532.85 near miss.
 * SIZE ours 124 / disc 136 for all 13 placements. The three floating-point
 * compares are each missing the retail NOP before their conditional branch.
 * Every other instruction matches after adjusting the shifted branch targets.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00599B20
 * nonmatching/pal/shared/func_L01_00599B20.c --diff.
 */
#include "common.h"

extern f32 sqrtf(f32 value);

void func_L01_00599B20(f32 *velocity, f32 distance, f32 acceleration) {
    f32 current = *velocity;
    f32 bound;
    f32 lower;

    if (current * distance <= 0.0f || distance == 0.0f) {
        return;
    }
    if (__builtin_fabsf(distance) < (current * current / acceleration) * 0.5f) {
        bound = sqrtf((acceleration + acceleration) * distance);
        lower = -bound;
        bound = bound < current ? bound : current;
        *velocity = lower > bound ? lower : bound;
    }
}
