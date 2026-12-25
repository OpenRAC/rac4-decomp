/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0FE8. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } S12;
typedef struct { s32 v; s32 n; } S8;
extern S12 D_003CF408;
extern u8 D_003CF418[];
extern u8 D_003CF420[];
extern s32 D_003CA128[];
extern s32 D_003FFA40[];
extern s32 func_003F6A40(s32, void *, s32, s32, s32 *, void *, s32 *);

u8 *func_003F6470(u8 *arg0, u8 *arg1);

s32 func_003F6C80__pal(s32 arg0, s32 arg1, s32 *arg2) {
    S12 a;
    S8 v;
    u8 b[8];
    u8 c[8];
    s32 r1;
    s32 r2;

    a = D_003CF408;
    __builtin_memcpy(b, D_003CF418, 8);
    __builtin_memcpy(c, D_003CF420, 8);
    v.v = arg1;
    v.n = 8;
    r1 = (s32)func_003F6470((u8 *)D_003CA128, b);
    r2 = (s32)func_003F6470((u8 *)D_003CA128, c);
    return func_003F6A40(arg0, &a, r1, r2, (s32 *)&v, D_003FFA40, arg2);
}
