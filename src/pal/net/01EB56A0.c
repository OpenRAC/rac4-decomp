/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u32 f0; u32 f4; } Type1;
extern s32 D_0016957C[];
extern s32 D_001B2740[];
extern s32 D_001B2780[];
extern s32 func_01E9D188();
extern void func_01EB4D28(u8 *p, u32 x);

/* Poll through the net layer: sets *out when the helper reports something ready. */
s32 func_01EB56A0__pal(s32 a0, s32 *out, Type1 a2, s32 a3)
{
    u8 buf[16];
    s32 state;
    s32 r;
    u32 x;
    u8 *p;

    *out = 0;
    x = a2.f0;
    state = D_0016957C[0];
    if (state != 1) return 5;
    if (a0 < 0) return 2;
    if (!x) return 2;
    p = buf;
    func_01EB4D28(p, x);
    r = func_01E9D188(D_001B2740, D_001B2780, a0, (u16)a3, p);
    if (r < 0) return 0xC350;
    if (r > 0) *out = state;
    return 0;
}
