/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} Type1;

typedef void (*Type1Callback)(s32, s32, u16 *, s32);

extern u16 D_0024B120[];

s32 func_L01_005724C8(Type1 *state, Type1Callback cb, s32 arg2, s32 arg3)
{
    s32 start;
    s32 end;

    if (state == NULL || cb == NULL || arg2 == 0) {
        return 1;
    }
    if (state->f4 == state->f6) {
        return 1;
    }

    start = (f32)state->fA * (f32)state->f4 / (f32)state->f6;
    end = (f32)state->fA * (f32)(state->f4 + 1) / (f32)state->f6;
    cb(arg2, arg3, &D_0024B120[(state->f8 << 10) + start], end - start);
    state->f4++;
    return state->f4 == state->f6;
}
