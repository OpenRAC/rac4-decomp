/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x22];
    u16 f7A;
    u8 pad7C[0x104];
    u16 f180;
    u16 f182;
    s32 f184[2];
    Moby *f18C;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0xC];
    u16 f74;
    u8 pad76[0x36];
    Vars *fAC;
    u8 padB0[0x30];
    vu0_q fE0;
    vu0_q fF0;
};

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Hit;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Shake;

extern Hit D_00242340;
extern Shake D_00230280;
extern u8 D_0026B590[];
extern s32 func_L01_00598418(vu0_q);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_L01_005AE158(Moby *);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_004BE460(void *);
extern void func_0046BDD0(Moby *);
extern s32 func_L01_004BE540(vu0_q *, vu0_q *);
extern f32 func_004725D8(f32, f32);

static __inline__ s32 is_below(f32 a, f32 b)
{
    return a < b;
}

/* A breakable container on the ground or on the object below it: it counts its contents, breaks and lets them out when
 * its health is gone, and falls to the ground with a shake of the camera when its support goes away. */
void func_L01_004BDEC8(Moby *moby)
{
    Vars *vars;
    s32 mask, count;
    vu0_q top, bottom;
    u16 old;
    vu0_q *start, *end;
    s32 i, j;
    f32 ground;

    if (!func_L01_00598418(moby->f10)) {
        return;
    }
    vars = moby->fAC;
    switch (moby->f20) {
    case 0:
        moby->f34 |= 0x100;
        vars->f182 = 0;
        for (i = 0; i < 2; i++) {
            if (vars->f184[i] != -1) {
                vars->f182++;
            }
        }
        for (j = 0; j < 2; j++) {
            if (D_0026B590[vars->f184[j]] == 0xFF) {
                vars->f182 = 0;
            }
        }
        ground = func_00473FE8(moby->f10, 0, 0, 0.5f, 32.0f);
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(ground));
        func_0046C1D8(moby, &mask, &count);
        bottom = moby->f10;
        top = moby->f10;
        moby->f74 = mask;
        end = &bottom;
        *end = vu0_sub_z(*end, vu0_const_x(0x3F800000));
        start = &top;
        *start = vu0_add_z(*start, vu0_const_x(0x3F000000));
        if (func_00441088(start, end, 0, moby, 0) && D_00242340.f18 != 0) {
            vars->f182 = 0;
            vars->f18C = D_00242340.f18;
            moby->fF0 = vars->f18C->f10;
        }
        vars->f182 |= 0x80;
        if (vars->f50 <= 0.0f) {
            vars->f50 = 30.0f;
        }
        if (vars->f54 <= 0) {
            vars->f50 = 30.0f;
        }
        func_00473A88(moby, 1, -1);
    case 1:
        old = moby->f74;
        if (func_L01_005AE158(moby)) {
            vars->f7A = vars->f180;
        }
        if (old != moby->f74 && moby->f67 == 0) {
            func_004E1F90(0, 0, moby);
            moby->f67 = 20;
        }
        if (moby->f67 != 0) {
            moby->f67--;
        }
        if (vars->f50 <= 0.0f) {
            vu0_q speed = moby->fE0;

            speed = vu0_resize_at(&speed, 0.033333335f);
            func_0047B320(moby, 0xFFFF, speed, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0,
                          -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
            func_004E1F90(0, 0, moby);
            func_L01_004BE460(moby);
            func_0046BDD0(moby);
            return;
        }
        if (vars->f18C != 0) {
            u8 state = vars->f18C->f20;

            if (state == 0xFE) {
                goto gone;
            }
            if (state == 0xFD) {
            gone:
                vars->f18C = 0;
                vars->f182 &= 0xFF7F;
            }
        }
        if ((vars->f18C == 0 || func_L01_004BE540(&vars->f18C->f10, &moby->fF0)) && (vars->f182 & 0x80)) {
            return;
        }
        vars->f182 &= 0xFF7F;
        ground = func_00473FE8(moby->f10, 0, 0, 0.5f, 32.0f);
        if ((u8)is_below(ground, vec_z(moby->f10))) {
            moby->f10 = vu0_sub_z(moby->f10, vu0_const_x(0x3DA740DB));
            if ((u8)is_below(vec_z(moby->f10), ground)) {
                D_00230280.f20 = func_004725D8(0.0f, 0.25f);
                D_00230280.f28 = 20;
                D_00230280.f2C = 0;
                moby->f10 = vu0_set_z(moby->f10, vu0_float_x(ground));
                vars->f182 |= 0x80;
            }
        }
        break;
    case 2:
        break;
    }
}
