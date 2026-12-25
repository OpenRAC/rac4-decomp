/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 fC;
} Type2;

typedef struct {
    u8 pad0[0x8];
    f32 f8;
    u8 padC[0x34 - 0xC];
    s32 f34;
    u8 pad38[0x4C - 0x38];
    f32 f4C;
    f32 f50;
} Type3;

typedef struct {
    Type3 *f0;
    Type2 *f4;
    u8 *f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x30 - 0x1C];
    vu0_q f30;
    vu0_q f40;
} Type1;

/* Fills p and r from the arguments and v, clamps q->f34 to 2..255 and clears *p->f8 when p->f8 is set, then sets q->f4C = q->f8 squared and q->f50 = 1 / q->f34. */
void func_004534E0(s32 a0, vu0_q v, Type1 *p, Type3 *q, Type2 *r, s32 b, u8 *c) {
    s32 clamped_count;

    p->f8 = c;
    p->f4 = r;
    p->fC = b;
    p->f0 = q;
    p->f10 = 1;
    p->f14 = 0;
    r->f0 = vec_x(v);
    r->f4 = vec_y(v);
    r->f8 = vec_z(v);
    p->f4->fC = 0;
    if (p->f8 != 0) {
        clamped_count = q->f34;
        if (clamped_count > 0xFF) {
            clamped_count = 0xFF;
        }
        q->f34 = (clamped_count >= 2) ? clamped_count : 2;
        *p->f8 = 0;
    }
    p->f30 = v;
    qzero(&p->f40);
    p->f18 = 0;
    q->f4C = q->f8 * q->f8;
    q->f50 = 1.0f / q->f34;
}
