/* Not matching yet: BYTES 196/280 (tools/try_func.py func_L00_00528948 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern u16 D_004AE7F8[];

s32 func_L00_00528A60(s32, s32, s32, s32, s32, s32 *);

s32 func_L00_00528948(s32 *arg0) {
    s32 local[7];
    s32 leap = 0;
    s32 m = arg0[4];
    s32 yb = arg0[5];
    s32 g1 = arg0[1];
    s32 g2 = arg0[2];
    s32 g3 = arg0[3];
    s32 g0 = arg0[0];
    s32 rem = m % 12;
    s32 sign = (u32)rem >> 31;
    s32 month = sign * 12 + rem;
    s32 year = yb + (m / 12 - sign);
    s32 full = year + 0x76C;
    s32 cl;
    u16 *entry;

    if (!(full & 3)) {
        if ((full % 100) != 0 || (full % 400) == 0) leap = 1;
    }
    cl = g0;
    if (cl < 0) cl = 0;
    if (cl >= 0x3C) cl = 0x3B;

    entry = (u16 *)((u8 *)D_004AE7F8 + (leap * 0x1A + month * 2));

    local[0] = 0;
    local[1] = 0;
    local[2] = 0;
    local[5] = 0x46;
    local[6] = 0;

    return func_L00_00528A60(year, *entry + g3 - 1, g2, g1, cl, local);
}
