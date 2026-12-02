/* cflags: -ffast-math */
/* Not matching yet. BYTES 24/88 (8 words differ).
 * Differing instruction offsets include 0x8, 0xC, 0x10, 0x14 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_00476020 nonmatching/pal/game/func_00476020.c --diff
 */
#include "common.h"

static inline f32 smaller(f32 value, f32 upper) {
    return upper < value ? upper : value;
}

static inline f32 larger(f32 value, f32 lower) {
    return lower > value ? lower : value;
}

static inline f32 clamp(f32 value, f32 lower, f32 upper) {
    return larger(smaller(value, upper), lower);
}

extern f32 fabsf(f32 value);

void func_00476020(f32 *velocity, f32 drive, f32 response, f32 drag, f32 maximum) {
    f32 bound = fabsf(drive);
    f32 lower = -bound;
    f32 next = clamp(*velocity, lower, bound);

    next += response * drive - drag * next;
    *velocity = next;
    if (maximum > 0.0f) {
        *velocity = clamp(*velocity, -maximum, maximum);
    }
    *velocity = clamp(*velocity, lower, bound);
}
