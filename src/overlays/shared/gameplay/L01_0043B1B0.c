/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class23A8;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x1C0 - 0x140];
    f32 f1C0;
    f32 f1C4;
    u8 pad1C8[0x49C - 0x1C8];
    f32 f49C;
    u8 pad4A0[0x4B8 - 0x4A0];
    u8 f4B8;
    u8 pad4B9[0x4D0 - 0x4B9];
    vu0_q f4D0;
} Vars23A8;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class23A8 *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars23A8 *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q rot;
} Moby23A8;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    union {
        u8 b;
        s32 i;
    } fC;
    vu0_q f10;
} Msg23A8;

extern s32 D_00222B20;
extern void func_L01_0043A498(Moby23A8 *);
extern void func_L01_0043AE40(void);
extern void func_L01_005ABD28(Moby23A8 *, f32, f32);
extern void func_L01_005AC168(Moby23A8 *, f32, vu0_q);
extern s32 moby_start_action(Moby23A8 *, s32, void (*)(void), s32, s32, s32, f32);
extern void moby_set_state(Moby23A8 *, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 math_atan2(f32, f32);
extern void func_L01_00550790(void *, Moby23A8 *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_005B0B70(Moby23A8 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a message sent to the moby: moves it, teleports it or changes its animation. */
void func_L01_0043B1B0(Moby23A8 *moby, s32 message, Msg23A8 *args) {
    Vars23A8 *vars = moby->vars;

    switch (message) {
    case 0:
        func_L01_0043A498(moby);
        moby->f70 = moby->f24->f24 * args->f8;
        func_L01_005ABD28(moby, args->f0 * 0.016666668f, args->f4 * 0.016666668f);
        moby_start_action(moby, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        vars->f13C = args->fC.i;
        break;
    case 3: {
        vu0_q old;
        f32 y, x, angle;

        func_L01_0043A498(moby);
        old = moby->pos;
        moby->pos = vu0_add_z(old, vu0_const_x(0x3F000000));
        y = rand_range(-1.0f, 1.0f);
        moby->pos = vu0_add_y(moby->pos, vu0_float_x(y));
        x = rand_range(-1.0f, 1.0f);
        moby->pos = vu0_add_x(moby->pos, vu0_float_x(x));
        angle = math_atan2(vec_x(moby->pos) - vec_x(old), vec_y(moby->pos) - vec_y(old));
        ((f32 *)&moby->rot)[2] = angle;
        vars->f1C0 = angle;
        vars->f1C4 = angle;
        func_L01_005ABD28(moby, 0.10000001f, 0.10000001f);
        moby_start_action(moby, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        break;
    }
    case 1:
        func_L01_0043A498(moby);
        if (((u8 *)args)[0xD] != 0) {
            vu0_q dest = args->f10;

            func_L01_005AC168(moby, args->f8 + vec_z(dest) - vu0_lane_z(moby->pos), dest);
        } else {
            func_L01_005ABD28(moby, args->f0 * 0.016666668f, args->f4 * 0.016666668f);
        }
        moby_start_action(moby, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        if (args->fC.b != 0) {
            func_L01_00550790(&D_00222B20, moby, &moby->pos, &moby->rot, 0, 0, 0);
        }
        break;
    case 2:
        func_L01_0043A498(moby);
        vars->f4D0 = *(vu0_q *)args;
        vars->f49C = *(f32 *)&args->f10;
        moby_set_state(moby, 7, -1);
        break;
    case 4:
        func_L01_0043A498(moby);
        moby->f70 = moby->f24->f24 * *(f32 *)((u8 *)args + 0x14);
        func_L01_005AC168(moby, *(f32 *)&args->f10, *(vu0_q *)args);
        moby_start_action(moby, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        break;
    case 5:
        func_L01_0043A498(moby);
        moby->pos = *(vu0_q *)args;
        moby->rot = args->f10;
        moby->f34 = (moby->f34 & 0xFF7F) | 0x800;
        vars->f4B8 = 1;
        func_L01_005B0B70(moby, 0xA, -1, 4, 7, 0xFFFF, 0xFFFF, -1, -1);
        moby_set_state(moby, 1, -1);
        break;
    }
}
