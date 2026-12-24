/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
extern s32 func_00480FB8(Moby23A8 *, s32, void (*)(void), s32, s32, s32, f32);
extern void func_00473A88(Moby23A8 *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_004539F0(f32, f32);
extern void func_L01_00550790(void *, Moby23A8 *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_005B0B70(Moby23A8 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a message sent to the moby: moves it, teleports it or changes its animation. */
void func_L01_0043B1B0(Moby23A8 *arg0, s32 arg1, Msg23A8 *arg2) {
    Vars23A8 *v = arg0->vars;

    switch (arg1) {
    case 0:
        func_L01_0043A498(arg0);
        arg0->f70 = arg0->f24->f24 * arg2->f8;
        func_L01_005ABD28(arg0, arg2->f0 * 0.016666668f, arg2->f4 * 0.016666668f);
        func_00480FB8(arg0, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        v->f13C = arg2->fC.i;
        break;
    case 3: {
        vu0_q old;
        f32 y, x, angle;

        func_L01_0043A498(arg0);
        old = arg0->pos;
        arg0->pos = vu0_add_z(old, vu0_const_x(0x3F000000));
        y = func_004725D8(-1.0f, 1.0f);
        arg0->pos = vu0_add_y(arg0->pos, vu0_float_x(y));
        x = func_004725D8(-1.0f, 1.0f);
        arg0->pos = vu0_add_x(arg0->pos, vu0_float_x(x));
        angle = func_004539F0(vec_x(arg0->pos) - vec_x(old), vec_y(arg0->pos) - vec_y(old));
        ((f32 *)&arg0->rot)[2] = angle;
        v->f1C0 = angle;
        v->f1C4 = angle;
        func_L01_005ABD28(arg0, 0.10000001f, 0.10000001f);
        func_00480FB8(arg0, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        break;
    }
    case 1:
        func_L01_0043A498(arg0);
        if (((u8 *)arg2)[0xD] != 0) {
            vu0_q dest = arg2->f10;

            func_L01_005AC168(arg0, arg2->f8 + vec_z(dest) - vu0_lane_z(arg0->pos), dest);
        } else {
            func_L01_005ABD28(arg0, arg2->f0 * 0.016666668f, arg2->f4 * 0.016666668f);
        }
        func_00480FB8(arg0, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        if (arg2->fC.b != 0) {
            func_L01_00550790(&D_00222B20, arg0, &arg0->pos, &arg0->rot, 0, 0, 0);
        }
        break;
    case 2:
        func_L01_0043A498(arg0);
        v->f4D0 = *(vu0_q *)arg2;
        v->f49C = *(f32 *)&arg2->f10;
        func_00473A88(arg0, 7, -1);
        break;
    case 4:
        func_L01_0043A498(arg0);
        arg0->f70 = arg0->f24->f24 * *(f32 *)((u8 *)arg2 + 0x14);
        func_L01_005AC168(arg0, *(f32 *)&arg2->f10, *(vu0_q *)arg2);
        func_00480FB8(arg0, 0xB, func_L01_0043AE40, 0, 0, 0, 0.0f);
        break;
    case 5:
        func_L01_0043A498(arg0);
        arg0->pos = *(vu0_q *)arg2;
        arg0->rot = arg2->f10;
        arg0->f34 = (arg0->f34 & 0xFF7F) | 0x800;
        v->f4B8 = 1;
        func_L01_005B0B70(arg0, 0xA, -1, 4, 7, 0xFFFF, 0xFFFF, -1, -1);
        func_00473A88(arg0, 1, -1);
        break;
    }
}
