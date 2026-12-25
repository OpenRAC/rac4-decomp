/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q f0, f10;
    s16 f20;
    s32 f24, f28;
    void *f2C;
    f32 f30;
} Vars;

typedef struct {
    vu0_q f0, f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Moby;

u8 D_L01_00221B35 = 0;
Moby *D_L01_00221B38 = NULL;
extern s32 game_frame_count;
extern s32 D_0021EE54;
extern void func_001633C8(s32);
extern void func_0046C6B0(Moby *);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void func_004E2EF0(s32, s32, Moby *);
extern void func_L01_00447B90(void *, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);
extern void func_L01_0047FEF0(Moby *, vu0_q, vu0_q);
extern void func_L01_004805B0(Moby *);

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* A burst of pieces that fly off along a direction, after which the ground is marked and older bursts are cleared. */
void func_L01_00480630(Moby *moby) {
    Vars *vars = moby->fAC;

    D_L01_00221B35 = game_frame_count % 4;
    switch (moby->f20) {
    case 0:
        vars->f20 = 0x1D;
        func_004E2EF0(0, 0, moby);
        func_00474368(moby, 1, -1);
        break;
    case 1: {
        s32 count, i;
        vu0_q dir;

        if (D_0021EE54 == 1) {
            func_001633C8(vars->f24);
        }
        count = D_0021EE54 == 1 ? 6 : 10;
        for (i = 0; i < count; i++) {
            vu0_q offset, spread, aim;
            f32 speed, push;

            func_00473078(&offset, 0.0f, 0.25f);
            offset = vu0_add_xyz(offset, moby->f10);
            func_00473078(&spread, 0.0f, 0.9f);
            speed = func_00472EB8(4.2f, 7.7999997f) * 0.020000001f;
            aim = spread;
            aim = vu0_add_xyz(aim, vars->f0);
            spread = vu0_resize_copy(aim, speed);
            push = func_00472EB8(0.05f, 0.2f);
            spread = vu0_add_xyz(spread, vu0_scale_xyz(vars->f10, vu0_float_x(push)));
            func_L01_00447B90(vars->f2C, offset, spread, up_axis(), func_00472EB8(1.5f, 3.0f), vars->f30, vars->f28, 500);
        }
        dir = vars->f10;
        vu0_normalize(&dir);
        func_L01_0047FEF0(moby, dir, vars->f0);
        func_00474368(moby, 3, -1);
        if (D_L01_00221B38 != NULL && D_L01_00221B38->f20 != 0xFE && D_L01_00221B38->f20 != 0xFD && D_L01_00221B38->fBC == 0x20B6) {
            break;
        }
        D_L01_00221B38 = moby;
        func_00474368(moby, 2, -1);
        /* fall through */
    }
    case 2:
        func_L01_004805B0(moby);
        break;
    case 3:
        func_0046C6B0(moby);
        break;
    }
}
