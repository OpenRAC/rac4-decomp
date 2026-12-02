/* SCES_532.85 near miss.
 * BYTES 4/116 (2 words differ). The two float loads at +0x40 and +0x44 occur in the opposite order.
 * Same result in all 12 PAL placements. All 12 relocations resolve to the
 * resident PAL func_004763B0 copies with the four float arguments shown.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L01_004F1F30 nonmatching/pal/shared/func_L01_004F1F30.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    f32 f20;
    f32 f24;
} State;

extern void func_004763B0(f32 *, f32 *, f32, f32, f32, f32);

s32 func_L01_004F1F30(void *unused, State *state, f32 target, f32 speed, f32 cap)
{
    f32 value;
    f32 limit;
    f32 current;

    if (target == state->f18)
        return 0;

    func_004763B0(&state->f18, &state->f20, target, cap, cap, speed);
    current = state->f18;
    limit = state->f24;
    value = state->f14 + current;
    if (value < limit)
        state->f24 = value;
    return 1;
}
