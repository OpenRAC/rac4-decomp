/* Not matching yet: BYTES 281/400 (tools/try_func.py func_01EFA604 --diff). Not part of the build. */
/* cflags: -dg -dl */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    u8 _p0[0x80];
    u8 *f80;
    u8 _p84[0xD8 - 0x84];
    s32 fD8;
    u8 _pDC[0x10C - 0xDC];
    f32 f10C;
    f32 f110;
};

s32 func_01EFA794(u8 *, u8 *, s32 *, s32 *, s32 *);
void func_0011A518(void *, s32, s32);
void func_0011A370(u8 *, u8 *, s32);
void func_01EFA92C(u8 *, s32, s32 *);
s32 func_01EFA964(u8 *, s32);
f32 func_01EFB224(u8 *, s32, u8 *, s32, s32);

s32 func_01EFA604(Type1 *arg0, u8 *arg1, s32 *arg2) {
    s32 sp[2];
    u8 buf[0x80];
    s32 count = 1;
    s32 s6;
    s32 ret;
    f32 temp_f1;

    sp[0] = 0;
    sp[1] = 0;
    s6 = *(s32 *)arg0->f80;
    while ((ret = func_01EFA794((u8 *)arg0, arg1, &sp[0], &sp[1], arg2)) > 0) {
        u8 *pbuf = buf;
        func_0011A518(pbuf, 0, 0x80);
        func_0011A370(pbuf, arg1 + sp[0], sp[1] - sp[0]);
        pbuf[sp[1] - sp[0]] = 0;
        temp_f1 = arg0->f10C + func_01EFB224((u8 *)arg0, s6, arg1, sp[0], sp[1]);
        if (arg0->f110 < temp_f1) {
            func_01EFA92C((u8 *)arg0, sp[0], arg2);
            if (func_01EFA964((u8 *)arg0, *arg2) != 0) {
                count++;
                continue;
            }
            arg0->fD8 = *arg2;
            return count;
        }
        if ((u32)(ret - 2) >= 2U) {
            arg0->f10C = temp_f1;
            continue;
        }
        if (func_01EFA964((u8 *)arg0, *arg2) != 0) {
            if (ret != 3) {
                *arg2 = *arg2 + 1;
            }
            if (arg1[*arg2] != 0) {
                count++;
            }
            continue;
        }
        arg0->fD8 = *arg2;
        return count;
    }
    arg0->fD8 = *arg2;
    return count;
}
