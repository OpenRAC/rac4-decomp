/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00505620). */
extern s32 func_0011AB04(void *);
extern void *func_0011A370(void *, const void *, u32);

s32 func_L00_00541430(u8 *buf, s32 *out, s32 size, u8 *str, void *data, s32 len) {
    s32 n;
    s32 total;
    s32 l2;
    u8 *q;
    s32 hdr;

    n = func_0011AB04(str);
    hdr = len + 8;
    total = n + hdr;
    *out = total + 2;
    if (size < *out) {
        return 1;
    }
    l2 = total - 4;
    buf[0] = 0x30;
    buf[1] = total;
    buf[2] = 0x30;
    total = l2 - len;
    buf[3] = total;
    buf[4] = 6;
    buf[5] = n;
    func_0011A370(buf + 6, str, n);
    q = buf + 6 + n;
    q[0] = 5;
    q[1] = 0;
    q[2] = 4;
    q[3] = len;
    func_0011A370(q + 4, data, len);
    return 0;
}
