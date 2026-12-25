/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D10D8. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } S12;
extern S12 D_003CF3A0;
extern u8 D_003CF3B0[];
extern u8 D_003CF3B8[];
extern s32 D_003CA128[];
extern s32 func_003FF8A0__pal(void **);
extern s32 func_003F64B0__pal(s32, void *, s32, s32, s32 *, void *, s32 *);

static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

static __inline__ void clear(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

u8 *func_003F6470(u8 *arg0, u8 *arg1);

s32 func_003F67E0__pal(u8 *arg0, u8 *arg1, u8 *arg2, s32 *arg3) {
    S12 a;
    u8 buf[24];
    u8 b[8];
    u8 c[8];
    s32 n;
    s32 r1;
    s32 r2;
    s32 ret;

    a = D_003CF3A0;
    __builtin_memcpy(b, D_003CF3B0, 8);
    __builtin_memcpy(c, D_003CF3B8, 8);
    copy(buf, arg0, 8);
    copy(buf + 8, arg1, 8);
    copy(buf + 16, arg2, 8);
    n = 8;
    r1 = (s32)func_003F6470((u8 *)D_003CA128, b);
    r2 = (s32)func_003F6470((u8 *)D_003CA128, c);
    ret = func_003F64B0__pal((s32)buf, &a, r1, r2, &n, func_003FF8A0__pal, arg3);
    clear(buf, 24);
    return ret;
}
