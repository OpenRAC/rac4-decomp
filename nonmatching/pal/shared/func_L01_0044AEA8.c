/* Not matching yet. BYTES 28/168 (7 words differ).
 * Differing instruction offsets include 0x38, 0x3C, 0x40, 0x44 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_0044AEA8 nonmatching/pal/shared/func_L01_0044AEA8.c --diff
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

s32 func_L01_0044AEA8(TransitionObject *object)
{
    TransitionState *state = object->transition;
    if (state->blocked != 0)
        return 0;
    if (object->mode == 4)
        return 1;
    if (__builtin_fabsf(object->height - (state->heightHigh - 3.0f)) > 0.1f) {
        if (func_00453CE8(&state->timer) != 0)
            func_00474368(object, 4, -1);
        return 1;
    }
    state->blocked = 1;
    return 0;
}
