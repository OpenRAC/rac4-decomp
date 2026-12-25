/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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

void func_L01_004930C0(Moby492430 *);
void func_L01_005B00B8(Moby492430 *, f32, f32);
void func_L01_005B04F8(Moby492430 *, f32, vu0_q);
void func_L01_00493700(void);
extern u8 D_221280[];
extern s32 func_00481900(Moby492430 *, s32, void (*)(void), s32, s32, s32, f32);
extern s32 func_L01_00553130(void *, void *, void *, void *, void *, s32, s32);
extern void func_00474368(Moby492430 *, s32, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00472EB8(f32, f32);

// Handles the messages sent to this object.
void func_L01_00493C28(Moby492430 *moby, s32 msg, Msg492430 *data) {
    Vars492430 *vars = moby->fAC;

    switch (msg) {
    case 0:
        func_L01_004930C0(moby);
        func_L01_005B00B8(moby, data->f0 * 0.020000001f, data->f4 * 0.020000001f);
        func_00481900(moby, 7, func_L01_00493700, 0, 0, 0, 0.0f);
        vars->f13C = data->fC.i;
        break;
    case 1:
        func_L01_004930C0(moby);
        if (data->fC.b.b1) {
            func_L01_005B04F8(moby, data->f8 + vec_z(data->f10) - vu0_lane_z(moby->pos), data->f10);
        } else {
            func_L01_005B00B8(moby, data->f0 * 0.020000001f, data->f4 * 0.020000001f);
        }
        func_00481900(moby, 7, func_L01_00493700, 0, 0, 0, 0.0f);
        if (data->fC.b.b0) {
            func_L01_00553130(D_221280, moby, &moby->pos, &moby->fF0, 0, 0, 0);
        }
        break;
    case 3: {
        f32 lo;
        f32 hi;
        vu0_q old;
        vu0_q raw;
        f32 angle;

        func_L01_004930C0(moby);
        lo = -1.0f;
        hi = 1.0f;
        old = moby->pos;
        moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F000000));
        {
            f32 ry = func_00472EB8(lo, hi);
            moby->pos = vu0_add_y(moby->pos, vu0_float_x(ry));
        }
        {
            f32 r = func_00472EB8(lo, hi);
            raw = vu0_add_x(moby->pos, vu0_float_x(r));
            moby->pos = raw;
            angle = func_00454208(vec_x(raw) - vec_x(old), vec_y(raw) - vec_y(old));
        }
        ((f32 *)&moby->fF0)[2] = angle;
        vars->f1C4 = vars->f1C0 = angle;
        func_L01_005B00B8(moby, 0.120000005f, 0.120000005f);
        func_00481900(moby, 7, func_L01_00493700, 0, 0, 0, 0.0f);
        break;
    }
    case 2:
        func_L01_004930C0(moby);
        vars->f4D0 = *(vu0_q *)data;
        vars->f49C = ((Msg4 *)data)->f10;
        func_00474368(moby, 7, -1);
        break;
    case 4:
        func_L01_004930C0(moby);
        moby->f70 = moby->f24->f24 * ((Msg4 *)data)->f14;
        func_L01_005B04F8(moby, ((Msg4 *)data)->f10, ((Msg4 *)data)->q);
        func_00481900(moby, 7, func_L01_00493700, 0, 0, 0, 0.0f);
        break;
    }
}
