/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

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

extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void func_00476A38(f32 *, f32, f32, f32, f32);
extern void func_L01_005AF830(Moby *, vu0_q, f32);

/* The offset of an angle and a length on the ground, w kept. */
static __inline__ void flat_offset(vu0_q *offset, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *offset = vu0_set_xyz(*offset, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* Lets a moby circle its centre: picks a radius and a speed, moves it one step on, or stops it. offset is read before it is
 * set, as on the disc: only its w is left. */
s32 flyer_circle_target(Moby *moby, s32 event) {
    Vars *pvars = moby->fAC;

    switch (event) {
    case 0:
        pvars->f4DD = 0;
        pvars->f4C8 = func_00472EB8(8.0f, 13.0f);
        pvars->f4CC = pvars->f498 * 0.020000001f;
        break;
    case 1: {
        vu0_q offset;
        f32 angle;

        func_00476A38(&pvars->f4CC, 0.0f, 0.0028000001f, 0.0028000001f, 0.24000001f);
        angle = func_00454208(vec_x(moby->f10) - vec_x(pvars->f500), vec_y(moby->f10) - vec_y(pvars->f500));
        angle = func_00454328(angle, pvars->f494 * 0.017453292f);
        flat_offset(&offset, angle, pvars->f4C8);
        func_L01_005AF830(moby, vu0_add_xyz(offset, pvars->f500), pvars->f4CC);
        break;
    }
    case 4:
        func_00474368(moby, 3, -1);
        break;
    }
    return 1;
}
