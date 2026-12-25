/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xBF];
    vu0_q dir;
} Moby;

extern s32 D_00222B20[2];
extern f32 D_00222B8C;
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_00472560(s32);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_L01_00552B30(void *, vu0_q, vu0_q, s32, f32, f32, f32, s32, s32, s32, vu0_q *);
extern s32 func_004E1F90(s32, s32, Moby *);

/* Turns a direction round, leaving its w. */
static __inline__ vu0_q reversed(vu0_q v) {
    f32 x = -vec_x(v);
    f32 y = -vec_y(v);
    f32 z = -vec_z(v);

    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 0)));
}

/* Runs a broken fixture: now and then throws a few sparks along its back, with a sound. */
void func_L01_003D2208(Moby *moby) {
    vu0_q away;

    switch (moby->state) {
    case 0:
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        if (D_00222B8C < 0.9f && func_00472560(13) == 0) {
            away = func_004FE080(reversed(moby->dir), 0.10000001f);
            func_L01_00552B30(D_00222B20, moby->pos, away, 3, 0.15f, 0.16666667f, 0.0f, 2, 0x1E, 0x50A0A0, 0);
            func_004E1F90(0, 0, moby);
        }
        break;
    }
}
