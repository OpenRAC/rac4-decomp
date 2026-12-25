/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class492430;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x80];
    f32 f1C0;
    f32 f1C4;
    u8 pad1C8[0x2D4];
    f32 f49C;
    u8 pad4A0[0x30];
    vu0_q f4D0;
} Vars492430;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class492430 *f24;
    u8 pad28[0x48];
    f32 f70;
    u8 pad74[0x38];
    Vars492430 *fAC;
    u8 padB0[0x40];
    vu0_q fF0;
    u8 pad100[0];
} Moby492430;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    union {
        s32 i;
        struct {
            u8 b0;
            u8 b1;
        } b;
    } fC;
    vu0_q f10;
} Msg492430;

typedef struct {
    vu0_q q;
    f32 f10, f14;
} Msg4;

void func_L01_004918C8(Moby492430 *);
void func_L01_005ABD28(Moby492430 *, f32, f32);
void func_L01_005AC168(Moby492430 *, f32, vu0_q);
void func_L01_00491F08(void);
extern u8 D_00222B20[];
extern s32 moby_start_action(Moby492430 *, s32, void (*)(void), s32, s32, s32, f32);
extern s32 func_L01_00550790(void *, void *, void *, void *, void *, s32, s32);
extern void moby_set_state(Moby492430 *, s32, s32);
extern f32 math_atan2(f32, f32);
extern f32 rand_range(f32, f32);

// Handles the messages sent to this object.
void func_L01_00492430(Moby492430 *moby, s32 msg, Msg492430 *data) {
    Vars492430 *vars = moby->fAC;

    switch (msg) {
    case 0:
        func_L01_004918C8(moby);
        func_L01_005ABD28(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
        moby_start_action(moby, 7, func_L01_00491F08, 0, 0, 0, 0.0f);
        vars->f13C = data->fC.i;
        break;
    case 1:
        func_L01_004918C8(moby);
        if (data->fC.b.b1) {
            func_L01_005AC168(moby, data->f8 + vec_z(data->f10) - vu0_lane_z(moby->pos), data->f10);
        } else {
            func_L01_005ABD28(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
        }
        moby_start_action(moby, 7, func_L01_00491F08, 0, 0, 0, 0.0f);
        if (data->fC.b.b0) {
            func_L01_00550790(D_00222B20, moby, &moby->pos, &moby->fF0, 0, 0, 0);
        }
        break;
    case 3: {
        f32 lo;
        f32 hi;
        vu0_q old;
        vu0_q raw;
        f32 angle;

        func_L01_004918C8(moby);
        lo = -1.0f;
        hi = 1.0f;
        old = moby->pos;
        moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F000000));
        {
            f32 ry = rand_range(lo, hi);
            moby->pos = vu0_add_y(moby->pos, vu0_float_x(ry));
        }
        {
            f32 r = rand_range(lo, hi);
            raw = vu0_add_x(moby->pos, vu0_float_x(r));
            moby->pos = raw;
            angle = math_atan2(vec_x(raw) - vec_x(old), vec_y(raw) - vec_y(old));
        }
        ((f32 *)&moby->fF0)[2] = angle;
        vars->f1C4 = vars->f1C0 = angle;
        func_L01_005ABD28(moby, 0.100000009f, 0.100000009f);
        moby_start_action(moby, 7, func_L01_00491F08, 0, 0, 0, 0.0f);
        break;
    }
    case 2:
        func_L01_004918C8(moby);
        vars->f4D0 = *(vu0_q *)data;
        vars->f49C = ((Msg4 *)data)->f10;
        moby_set_state(moby, 7, -1);
        break;
    case 4:
        func_L01_004918C8(moby);
        moby->f70 = moby->f24->f24 * ((Msg4 *)data)->f14;
        func_L01_005AC168(moby, ((Msg4 *)data)->f10, ((Msg4 *)data)->q);
        moby_start_action(moby, 7, func_L01_00491F08, 0, 0, 0, 0.0f);
        break;
    }
}
