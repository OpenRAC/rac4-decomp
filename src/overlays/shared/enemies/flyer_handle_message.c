/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class23A8;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x49C - 0x140];
    f32 f49C;
    u8 pad4A0[0x4F0 - 0x4A0];
    vu0_q f4F0;
} Vars23A8;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class23A8 *f24;
    u8 pad28[0x70 - 0x28];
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
extern void func_L01_003D67D8(Moby23A8 *);
extern void func_L01_003D6EA0(void);
extern void func_L01_005ABD28(Moby23A8 *, f32, f32);
extern void func_L01_005AC168(Moby23A8 *, f32, vu0_q);
extern s32 moby_start_action(Moby23A8 *, s32, void (*)(void), s32, s32, s32, f32);
extern void moby_set_state(Moby23A8 *, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void func_L01_00550790(void *, Moby23A8 *, vu0_q *, vu0_q *, s32, s32, s32);

/* Handles a message sent to the moby: moves it, teleports it or changes its animation. */
void flyer_handle_message(Moby23A8 *moby, s32 message, Msg23A8 *args) {
    Vars23A8 *pvars = moby->vars;

    switch (message) {
    case 0:
        func_L01_003D67D8(moby);
        moby->f70 = moby->f24->f24 * args->f8;
        func_L01_005ABD28(moby, args->f0 * 0.016666668f, args->f4 * 0.016666668f);
        moby_start_action(moby, 1, func_L01_003D6EA0, 0, 0, 0, 0.0f);
        pvars->f13C = args->fC.i;
        break;
    case 3:
        func_L01_003D67D8(moby);
        moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F000000));
        {
            f32 y = rand_range(-1.0f, 1.0f);

            moby->pos = vu0_add_y(moby->pos, vu0_float_x(y));
        }
        {
            f32 x = rand_range(-1.0f, 1.0f);

            moby->pos = vu0_add_x(moby->pos, vu0_float_x(x));
        }
        ((f32 *)&moby->rot)[2] = rand_angle();
        func_L01_005ABD28(moby, 0.10000001f, 0.10000001f);
        moby_start_action(moby, 6, func_L01_003D6EA0, 0, 0, 0, 0.0f);
        break;
    case 1:
        func_L01_003D67D8(moby);
        if (((u8 *)args)[0xD] != 0) {
            vu0_q dest = args->f10;

            func_L01_005AC168(moby, args->f8 + vec_z(dest) - vu0_lane_z(moby->pos), dest);
        } else {
            func_L01_005ABD28(moby, args->f0 * 0.016666668f, args->f4 * 0.016666668f);
        }
        moby_start_action(moby, 1, func_L01_003D6EA0, 0, 0, 0, 0.0f);
        if (args->fC.b != 0) {
            func_L01_00550790(&D_00222B20, moby, &moby->pos, &moby->rot, 0, 0, 0);
        }
        break;
    case 2:
        func_L01_003D67D8(moby);
        pvars->f4F0 = *(vu0_q *)args;
        pvars->f49C = *(f32 *)&args->f10;
        moby_set_state(moby, 6, -1);
        break;
    case 4:
        func_L01_003D67D8(moby);
        moby->f70 = moby->f24->f24 * *(f32 *)((u8 *)args + 0x14);
        func_L01_005AC168(moby, *(f32 *)&args->f10, *(vu0_q *)args);
        moby_start_action(moby, 1, func_L01_003D6EA0, 0, 0, 0, 0.0f);
        break;
    }
}
