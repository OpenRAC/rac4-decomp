/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0FE8. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } S12;
typedef struct { s32 v; s32 n; } S8;
extern S12 D_L00_004B0BD0;
extern u8 D_L00_004B0BE0[];
extern u8 D_L00_004B0BE8[];
extern s32 D_L00_004A8258[];
extern s32 D_L00_005334F0[];
extern s32 func_L00_0055A090(s32, void *, s32, s32, s32 *, void *, s32 *);

u8 *func_L00_00559B50(u8 *arg0, u8 *arg1);

s32 func_L00_0055A2D0(s32 arg0, s32 arg1, s32 *arg2) {
    S12 a;
    S8 v;
    u8 b[8];
    u8 c[8];
    s32 r1;
    s32 r2;

    a = D_L00_004B0BD0;
    __builtin_memcpy(b, D_L00_004B0BE0, 8);
    __builtin_memcpy(c, D_L00_004B0BE8, 8);
    v.v = arg1;
    v.n = 8;
    r1 = (s32)func_L00_00559B50((u8 *)D_L00_004A8258, b);
    r2 = (s32)func_L00_00559B50((u8 *)D_L00_004A8258, c);
    return func_L00_0055A090(arg0, &a, r1, r2, (s32 *)&v, D_L00_005334F0, arg2);
}
