/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050C8E8. */
#include "common.h"

typedef struct S { s32 p0, p4, p8, pC, p10, p14, p18, p1C, p20, p24, p28, p2C; u8 *buf; u32 len; u32 tail; } S;
extern void func_00403358(u8 *, u8 *, s32);
extern s32 func_00413B50__pal(void *, u8 *, s32, s32);

s32 func_0040A468__pal(S *p, void *a1, s32 a2) {
    u32 len = p->len;
    u32 tail = p->tail;
    u32 k;
    u32 pad;
    s32 r;
    u8 tmp;

    if (len < tail + 3) {
        return 0x20D;
    }
    pad = len - tail - 3;
    func_00403358(p->buf + pad + 3, p->buf, tail);
    p->buf[0] = 0;
    p->buf[1] = 2;
    for (k = 2; k < pad + 2; k++) {
        do {
            r = func_00413B50__pal(a1, &tmp, 1, a2);
            if (r != 0) {
                return r;
            }
        } while (tmp == 0);
        p->buf[k] = tmp;
    }
    p->buf[pad + 2] = 0;
    return 0;
}
