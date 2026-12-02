/* cflags: -Wuninitialized */
/* Not matching yet. BYTES 72/124 (26 words differ).
 * Differing instruction offsets include 0x8, 0xC, 0x10, 0x14 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_0045E978 nonmatching/pal/game/func_0045E978.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18;
    u32 f1C;
    s16 f20, f22, f24;
    u8 f26, f27;
} State;

typedef struct Q {
    s32 x0;
} Q;

extern State D_0023F380[];
extern s32 D_002215D0;
extern s32 func_0048ACE8(Q *queue, s32 id, void *out);
extern s32 func_00453D20(s16 *timer);

s32 func_0045E978(void)
{
    State *state = &D_0023F380[0];
    u32 inactive = 0xFFFFFFFFu;
    s32 result;

    if (state->f1C == inactive) {
        result = func_00453D20(&state->f22) == 0;
    } else {
        result = 0;
        if (func_0048ACE8((Q *)&D_002215D0, state->f1C, NULL) == 0) {
            state->f1C = inactive;
            result = 1;
        }
    }
    return result;
}
