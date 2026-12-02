/* Not matching yet. BYTES 12/88 (8 words differ).
 * Differing instruction offsets include 0xC, 0x10, 0x14, 0x18 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_003E2578 nonmatching/pal/shared/func_L05_003E2578.c --diff
 */
#include "common.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 f0C;
} PrivateState;

extern void func_00474368(u8 *object, s32 state, s32 param);

void func_L05_003E2578(u8 *object)
{
    f32 height = *(f32 *)(object + 0x18);
    PrivateState *state = *(PrivateState **)(object + 0xAC);
    f32 speed;

    state->f04 = 0.0f;
    speed = state->f00;
    state->f08 = height;
    state->f0C = 1;
    state->f00 = speed < state->f04 ? -12.0f : -speed;
    func_00474368(object, 1, -1);
}
