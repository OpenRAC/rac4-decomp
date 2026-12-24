/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x494];
    f32 f494;
    f32 f498;
    u8 pad49C[0x2C];
    f32 f4C8;
    f32 f4CC;
    u8 pad4D0[0xD];
    u8 f4DD;
    u8 pad4DE[0x22];
    vu0_q f500;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_00476158(f32 *, f32, f32, f32, f32);
extern void func_L01_005AB4A0(Moby *, vu0_q, f32);

/* The offset of an angle and a length on the ground, w kept. */
static __inline__ void flat_offset(vu0_q *offset, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *offset = vu0_set_xyz(*offset, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* Lets a moby circle its centre: picks a radius and a speed, moves it one step on, or stops it. offset is read before it is
 * set, as on the disc: only its w is left. */
s32 func_L01_003D7250(Moby *moby, s32 event) {
    Vars *vars = moby->fAC;

    switch (event) {
    case 0:
        vars->f4DD = 0;
        vars->f4C8 = func_004725D8(8.0f, 13.0f);
        vars->f4CC = vars->f498 * 0.016666668f;
        break;
    case 1: {
        vu0_q offset;
        f32 angle;

        func_00476158(&vars->f4CC, 0.0f, 0.0019444445f, 0.0019444445f, 0.20000002f);
        angle = func_004539F0(vec_x(moby->f10) - vec_x(vars->f500), vec_y(moby->f10) - vec_y(vars->f500));
        angle = func_00453B10(angle, vars->f494 * 0.017453292f);
        flat_offset(&offset, angle, vars->f4C8);
        func_L01_005AB4A0(moby, vu0_add_xyz(offset, vars->f500), vars->f4CC);
        break;
    }
    case 4:
        func_00473A88(moby, 3, -1);
        break;
    }
    return 1;
}
