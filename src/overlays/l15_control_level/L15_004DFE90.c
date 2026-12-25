/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q pos;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
    s32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    u8 pad40[0x10];
} Spark;

extern Spark D_0039AE50[];
extern s32 func_L15_004D72D8(s32);
extern void func_L15_004D72A0(s32);
extern void func_L01_0055CC10(Spark *, s32, s32, f32, f32, f32);
extern s32 func_004534D0(s32 *);

/* One lane of a vector, picked by its number. */
static __inline__ f32 lane_float(vu0_q v, s32 lane) {
    vu0_q saved[1];

    v = vu0_turn_to(v, lane * 4);
    saved[0] = v;
    return vec_x(v);
}

/* Fades and draws one spark that is in the air, lifts it, and frees it when its time is over. */
static __inline__ void step(Spark *p, s32 i) {
    if (p->f3C == 2) {
        s32 half = p->f20 >> 1;
        f32 t;
        f32 z;
        if (half < p->f24) {
            t = 1.0f - (f32)(p->f24 - half) / (f32)half;
        } else {
            t = (f32)p->f24 / (f32)half;
        }
        p->f1C = (f32)(s32)(t * 64.0f);
        func_L01_0055CC10(p, (s32)p->f1C, 0, p->f18, p->f28, 0.08f);
        z = lane_float(p->pos, 2) + p->f10;
        p->f10 += p->f14;
        p->pos = vu0_set_z(p->pos, vu0_float_x(z));
        if (func_004534D0(&p->f24) != 0) {
            func_L15_004D72A0(i);
        }
    }
}

/* Updates every spark in use of the pool of 256. */
void func_L15_004DFE90(void)
{
    s32 i;

    for (i = 0; i < 256; i++) {
        if (func_L15_004D72D8(i) != 0) {
            step(&D_0039AE50[i], i);
        }
    }
}
