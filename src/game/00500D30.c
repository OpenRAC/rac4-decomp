/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00453C68(s32, s32, f32);

/* Blends two colours by a fraction, which it hands on as it is. */
void func_00500D30(s32 *arg0, s32 *arg1, s32 *arg2, f32 fraction) {
    *arg0 = func_00453C68(*arg1, *arg2, fraction);
}
