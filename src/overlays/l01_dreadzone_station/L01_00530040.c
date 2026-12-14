/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Type1 *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x3A];
    f32 f70;
} Type2;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x180];
    Type2 *f1F8;
    Type2 *f1FC;
    u8 pad200[4];
    Type2 *f204;
    Type2 *f208;
    Type2 *f20C;
} Type3;

extern Type3 D_23F600[];
extern void func_L00_005E4118(void *);
extern void func_L01_00531AD8(void);
vu0_q *D_0021E3A0 = 0;
vu0_q *D_0021E3C0 = 0;
vu0_q *D_0021E3E0 = 0;
s32 D_0021E3E4[1] = {0};

/* Toggle object visibility at frame thresholds and update the second object's position. */
void func_L01_00530040(void)
{
    Type3 *state = D_23F600;
    Type2 *a = state->f1F8;
    Type2 *b = state->f1FC;
    Type2 *c = state->f20C;
    Type2 *d = state->f204;
    Type2 *e = state->f208;
    const vu0_q *offset;

    if (state->f74 < 0x17D) {
        a->f31 = 0;
        a->f34 |= 1;
        b->f31 = 1;
        b->f34 &= ~1;
        c->f31 = 0;
        c->f34 |= 1;
        d->f31 = 0;
        d->f34 |= 1;
        e->f31 = 0;
        e->f34 |= 1;
        if (state->f74 == D_0021E3E4[0])
            return;
        D_0021E3E4[0] = state->f74;
        b->f70 = b->f24->f24 * 5.0f;
        func_L00_005E4118(b);
        offset = state->f74 < 0x120 ? D_0021E3A0 : D_0021E3C0;
    } else {
        func_L01_00531AD8();
        a->f31 = 1;
        a->f34 &= ~1;
        b->f31 = 0;
        b->f34 |= 1;
        c->f31 = 1;
        c->f34 &= ~1;
        d->f31 = 1;
        d->f34 &= ~1;
        e->f31 = 1;
        e->f34 &= ~1;
        if (state->f74 < 0x611)
            return;
        b->f31 = 1;
        b->f34 &= ~1;
        if (state->f74 == D_0021E3E4[0])
            return;
        D_0021E3E4[0] = state->f74;
        b->f70 = b->f24->f24 * 5.0f;
        func_L00_005E4118(b);
        offset = D_0021E3E0;
    }
    __asm__(
        "lqc2 $vf1, %0\n\t"
        "lqc2 $vf2, %1\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, %0"
        : "+m"(b->f10)
        : "m"(*offset)
        : "vf1", "vf2");
}
