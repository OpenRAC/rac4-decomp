/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011AB04(u8 *);

/* Forwards a call through the object's vtable slot 4 with an extra computed argument. */
void func_01EEC57C(void **arg0, s32 arg1, f32 f0, f32 f1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    void (*fn)(void *, s32, f32, f32, s32, u8 *, s32, s32, s32, s32);
    s32 t;

    t = func_0011AB04(arg6);
    fn = (void (*)(void *, s32, f32, f32, s32, u8 *, s32, s32, s32, s32))((void **)*arg0)[4];
    fn(arg0, arg1, f0, f1, arg2, arg6, t, arg8, arg9, arg10);
}
