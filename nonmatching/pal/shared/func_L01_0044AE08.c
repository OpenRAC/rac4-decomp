/* Not matching yet. BYTES 2/156 (2 words differ).
 * The two height loads use exchanged FPU registers at +0x2C and +0x38.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_0044AE08 nonmatching/pal/shared/func_L01_0044AE08.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0xF4];
    f32 heightLow;
    f32 heightHigh;
    u8 padFC[0xA];
    u8 blocked;
    u8 pad107[0x19];
    s32 timer;
} TransitionState;

typedef struct {
    u8 pad0[0x18];
    f32 height;
    u8 pad1C[0x4];
    u8 mode;
    u8 pad21[0x8B];
    TransitionState *transition;
} TransitionObject;

extern s32 func_00453CE8(s32 *timer);
extern void func_00474368(void *object, s32 mode, s32 type);

/* abs hides the sign, so the high reference can be the left operand. */
s32 func_L01_0044AE08(TransitionObject *object)
{
    TransitionState *state = object->transition;
    if (state->blocked != 0)
        return 0;
    if (object->mode == 3)
        return 1;
    if (__builtin_fabsf(state->heightHigh - object->height) > 0.1f) {
        if (func_00453CE8(&state->timer) != 0)
            func_00474368(object, 3, -1);
        return 1;
    }
    state->blocked = 1;
    return 0;
}
