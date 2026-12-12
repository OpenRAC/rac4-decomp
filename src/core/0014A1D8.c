/* cflags: @divpad */
#include "common.h"

extern void func_0014A230(f32, f32);

/* Divides 2.0 by the integer n and passes the two weighted shares of the quotient on. */
void func_0014A1D8(s32 unused, s32 n) {
    f32 t;

    t = 2.0f / (f32) n;
    func_0014A230(t * 0.54f, t * 0.46f);
}
