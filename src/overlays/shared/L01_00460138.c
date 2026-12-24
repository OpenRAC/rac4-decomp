/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x266D];
    u8 b266D;
    u8 pad266E[0x2CD0 - 0x266E];
    vu0_q position;
    u8 pad2CE0[0x2EFC - 0x2CE0];
    vu0_q *camera;
} Hero;

typedef struct {
    u8 pad0[0x78];
    s16 kind;
} WrenchInfo;

typedef struct {
    u8 pad0[0xAC];
    WrenchInfo *info;
} Wrench;

static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

extern vu0_q D_00242360;
extern s32 D_002239D0;
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern u128_t func_004FE850(void *, f32, f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);
extern s32 func_004929D8(vu0_q *, vu0_q *, s32, s32, s32, f32, f32);
extern void *func_00492150(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);
extern void func_L01_0045FF78(vu0_q *, s32);

/* Sparks for a wrench hit: 20 streaks from the hit point towards the hero and 10 short
   flashes around it, plus an extra burst for one kind of swing. */
void func_L01_00460138(Wrench *wrench, Hero *hero) {
    vu0_q point;
    vu0_q direction;
    vu0_q camera;
    vu0_q offset;
    f32 pitch;
    f32 angle;
    f32 length;
    s32 i;

    if (hero == 0) {
        return;
    }
    if (hero->b266D != 0) {
        camera = *hero->camera;
    } else {
        camera = hero->position;
    }
    direction = vu0_sub_xyz(camera, D_00242360);
    pitch = -func_004539F0(flat_length(direction), vu0_lane_z(direction));
    func_004539F0(vec_x(direction), vec_y(direction));
    for (i = 0; i < 20; i++) {
        angle = func_00453B10(func_00472630(0.0f, 3.1415927f), pitch);
        *(u128_t *)&direction = func_004FE850(&D_002239D0, 0.2f, func_00453B10(func_00472630(0.0f, 3.1415927f), pitch), angle);
        length = func_004725D8(1.0f, 3.0f);
        point = vu0_scale_xyz(direction, vu0_float_x(length));
        point = vu0_add_xyz(point, D_00242360);
        func_004929D8(&point, &direction, 20, 0x80204080, 0, 0.0013888889f, 0.083333336f);
    }
    for (i = 0; i < 10; i++) {
        offset = func_L00_005EC1D0(0.0f, 0.1f);
        point = vu0_add_xyz(D_00242360, offset);
        angle = func_00453B10(func_00472630(0.0f, 3.1415927f), pitch);
        *(u128_t *)&direction = func_004FE850(&D_002239D0, 0.05f, func_00453B10(func_00472630(0.0f, 3.1415927f), pitch), angle);
        func_00492150(&point, &direction, 0x4F007FFF, 0x1FFFFFFF, func_00472590(10, 20), 1, 20000.0f);
    }
    if (wrench->info->kind == 0x2B) {
        func_L01_0045FF78(&D_00242360, 10);
    }
}
