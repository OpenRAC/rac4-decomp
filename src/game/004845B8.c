/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x48];
    f32 f48;
} Arg_4845B8;

f32 func_00484598(Arg_4845B8 *);

s32 func_004845B8(Arg_4845B8 *arg0, f32 f12) {
    f32 f0 = func_00484598(arg0);
    f32 f6 = arg0->f48;
    s32 v1 = (s32)(f12 * 4096.0f + 0.5f);
    s32 v0 = (s32)(f0 * 4096.0f + 0.5f);
    s32 a0 = (s32)((f0 - f6 * 0.5f) * 4096.0f + 0.5f);
    s32 pass;
    if (f6 < 0.0f) {
        if (v1 < v0) goto fail;
        pass = v1 < a0;
    } else {
        if (v1 > v0) goto fail;
        pass = v1 > a0;
    }
    if (!pass) goto fail;
    return 1;
fail:
    return 0;
}
