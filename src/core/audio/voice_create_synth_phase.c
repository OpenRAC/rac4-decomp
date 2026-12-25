/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern s32 *(*D_0016F740_[])(s32, s32);

/* Allocates a 12-byte object, stores 5.0f in it and reports failure. */
s32 voice_create_synth_phase(s32 *out) {
    s32 *state;
    s32 failed = 0;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    state = D_0016F740_[0](1, 0xC);
    if (state == 0) {
        failed = 1;
    } else {
        *out = state;
        *(f32 *)((u8 *)state + 8) = 5.0f;
    }
    return failed;
}
