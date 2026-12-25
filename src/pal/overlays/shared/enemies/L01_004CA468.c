/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad000[0x5A0];
    u8 sparks[6][0x80];
    f32 scale;
    f32 phase;
    s32 charge;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
} Moby;

extern u8 draw_callbacks[4];
u32 D_L01_00222068 = 0xff2040ff;

extern s32 func_00472E40(s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_0046D160(Moby *, s32, vu0_q *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void func_L01_004CA168(Moby *);
extern void func_L01_004CA370(Moby *, void *, vu0_q, vu0_q, vu0_q, f32, f32);

/* A point moved half way along a vector. */
static __inline__ vu0_q half_ahead(vu0_q point, vu0_q way) {
    return vu0_add_xyz(point, vu0_scale_xyz(way, vu0_const_x(0x3F000000)));
}

/* Draws a glow that charges up in one state and dies down in the others: six jets from the object's two ends while it has a charge, else two sparks. */
void func_L01_004CA468(Moby *moby, f32 scale) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    vu0_q point, spot;

    if (moby->state == 9) {
        if (vars->charge < 12) {
            vars->charge++;
        }
    } else if (vars->charge > 0) {
        vars->charge--;
    }
    if (vars->charge != 0) {
        vu0_q back, center, front, middle;
        f32 length = scale * 9.0f + -6.0f;
        f32 level = vars->charge / 12.0f;

        func_0046D160(moby, 1, m);
        back = m[0];
        back = vu0_neg_xyz(back);
        center = m[3];
        center = half_ahead(center, back);
        func_0046D258(moby, 3, &point);
        func_L01_004CA370(moby, vars->sparks[0], point, center, back, length, level);
        func_0046D258(moby, 4, &point);
        func_L01_004CA370(moby, vars->sparks[1], point, center, back, length, level);
        func_0046D258(moby, 5, &point);
        func_L01_004CA370(moby, vars->sparks[2], point, center, back, length, level);
        func_0046D160(moby, 0, m);
        front = m[0];
        middle = m[3];
        middle = half_ahead(middle, front);
        func_0046D258(moby, 6, &point);
        func_L01_004CA370(moby, vars->sparks[3], point, middle, front, length, level);
        func_0046D258(moby, 7, &point);
        func_L01_004CA370(moby, vars->sparks[4], point, middle, front, length, level);
        func_0046D258(moby, 8, &point);
        func_L01_004CA370(moby, vars->sparks[5], point, middle, front, length, level);
        vars->scale = scale;
    } else {
        func_0046D258(moby, 1, &spot);
        func_00493E80(&spot, 2, scale, scale, D_L01_00222068, 0, func_00472E40(5), 0, 0.0f, 0);
        func_0046D258(moby, 0, &spot);
        func_00493E80(&spot, 2, scale, scale, D_L01_00222068, 0, func_00472E40(5), 0, 0.0f, 0);
        vars->scale = scale;
    }
    func_00449A28(&draw_callbacks, func_L01_004CA168, moby);
}
