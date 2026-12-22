/* cflags: -mvu0-use-vf0-vf3 */
/* C adapted from OpenRAC/rac3-decomp func_L01_003000F8. */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x50];
    u32 color;
} Part;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Part *part;
    u8 padB0[0x10];
    vu0_q axis;
} Moby;

extern s32 func_0043E130(Moby *);
extern s32 func_00472560(s32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_0046BDD0(Moby *);
extern s32 func_00453C68(s32, s32, f32);
extern void func_004700B0(Moby *, s32, s32, s32);
extern f32 D_L01_00222B8C;
extern vu0_q D_L01_002301E0;

void func_L01_003D2B98(Moby *o) {
    vu0_q temp[1];
    Part *p = o->part;
    f32 f;
    s32 c;
    u32 w;
    s32 h;
    u32 t;

    switch (o->state) {
    case 0:
        if (func_0043E130(o) != 0 || (0.8f < D_L01_00222B8C && func_00472560(10) == 0)) {
            func_00473A88(o, 1, -1);
            o->flags |= 0x2800;
        }
        break;
    case 1:
        func_0043E130(o);
        t = o->alpha;
        if (t < 2) {
            func_0046BDD0(o);
            return;
        }
        o->alpha = t - 2;
        break;
    }
    {
        vu0_q one = vu0_ones(); temp[0] = vu0_sum_xyz(vu0_mul(o->axis, D_L01_002301E0), one);
        f = __builtin_fabsf(vec_x(temp[0]));
    }
    f = f * (f * f * f * f);
    if (o->timer != 0) {
        h = o->timer;
        f = (f32)(10 - abs_asm(h - 10)) * 0.1f;
        o->timer -= 1;
    } else if (func_00472560(45) == 0) {
        o->timer = 20;
    }
    w = p->color;
    if ((w >> 24) != 0)
        f = f * 0.8f;
    c = func_00453C68(w, -1, f);
    {
        s32 b = (c >> 16) & 255;
        func_004700B0(o, c & 255, (c >> 8) & 255, b);
    }
}
