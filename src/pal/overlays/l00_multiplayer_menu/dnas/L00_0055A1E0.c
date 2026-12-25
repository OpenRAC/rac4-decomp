/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0EF8. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } S12;
extern S12 D_L00_004B0BB0;
extern u8 D_L00_004B0BC0[];
extern u8 D_L00_004B0BC8[];
extern s32 D_L00_004A8258[];
extern s32 D_L00_005334F0[];
extern s32 func_L00_0055A090(s32, void *, s32, s32, s32 *, void *, s32 *);

u8 *func_L00_00559B50(u8 *arg0, u8 *arg1);

s32 func_L00_0055A1E0(s32 arg0, s32 *arg1) {
    S12 a;
    u8 b[8];
    u8 c[8];
    s32 n;
    s32 r1;
    s32 r2;

    a = D_L00_004B0BB0;
    __builtin_memcpy(b, D_L00_004B0BC0, 8);
    __builtin_memcpy(c, D_L00_004B0BC8, 8);
    n = 8;
    r1 = (s32)func_L00_00559B50((u8 *)D_L00_004A8258, b);
    r2 = (s32)func_L00_00559B50((u8 *)D_L00_004A8258, c);
    return func_L00_0055A090(arg0, &a, r1, r2, &n, D_L00_005334F0, arg1);
}
