/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x30C];
    s32 team;
} Rig;

typedef struct {
    u8 pad0[0x170];
    Rig *rig;
    u8 pad174[0x7C];
    u8 timer;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

typedef struct {
    s32 color;
    u8 pad4[0xC];
} Team;

extern Team D_L01_003BDE20[];
extern vu0_q D_L05_003A2DD0[];
extern vu0_q D_L05_003A2EB0[];
extern vu0_q D_L05_003A2F90[];
extern vu0_q D_L05_003A3070[];
s32 D_L05_002218D0 = 2;
f32 D_L05_002218B8 = 0.3f;
f32 D_L05_002218BC = 0.6f;
f32 D_L05_002218D4 = 2.0f;
vu0_q *D_L05_0022189C = D_L05_003A2DD0;
vu0_q *D_L05_002218A0 = D_L05_003A2EB0;
vu0_q *D_L05_002218A4 = D_L05_003A2F90;
vu0_q *D_L05_002218A8 = D_L05_003A3070;
f32 D_L05_002218AC = 0.01f;
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* Writes three rows and a position as a matrix. */
static __inline__ void set_rows(vu0_q *m, const vu0_q *axes, vu0_q position) {
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    m[3] = position;
}

/* Places the outline points of an object, blended to their open places while its timer runs. */
void func_L05_0046BA40(Moby *moby) {
    vu0_q points[42];
    vu0_q *at;
    vu0_q frame[4];
    vu0_q mirrored[4];
    vu0_q reach, v, scale;
    Vars *vars;
    Rig *rig;
    f32 rate, length;
    s32 i, n;

    for (n = 13; n != -1; n--) {
    }
    vars = moby->vars;
    for (n = 13; n != -1; n--) {
    }
    for (n = 13; n != -1; n--) {
    }
    if (vars == 0) {
        return;
    }
    rig = vars->rig;
    set_rows(frame, moby->axes, moby->position);
    mirrored[0] = frame[0];
    mirrored[1] = frame[1];
    mirrored[2] = frame[2];
    mirrored[3] = frame[3];
    mirrored[1] = vu0_neg_xyz(mirrored[1]);
    if (vars->timer != 0) {
        if (vars->timer > 12 - D_L05_002218D0) {
            rate = (f32)(vars->timer - (12 - D_L05_002218D0)) / (f32)D_L05_002218D0;
            rate = 1.0f - rate * rate;
        } else {
            rate = (f32)vars->timer / (f32)(12 - D_L05_002218D0);
            rate = rate * rate;
        }
        func_00454480(func_00454480(D_L01_003BDE20[rig->team].color | 0x60000000, 0x60808080, 0.1f), -1, rate * 0.6f);
        func_00454480(D_L01_003BDE20[rig->team].color, 0x808080, 0.3f);
        length = func_00475FB0(D_L05_002218B8, D_L05_002218BC, rate);
        rate *= D_L05_002218D4;
    } else {
        rate = 0.0f;
        func_00454480(D_L01_003BDE20[rig->team].color | 0x60000000, 0x60808080, 0.1f);
        func_00454480(D_L01_003BDE20[rig->team].color, 0x808080, 0.3f);
        length = D_L05_002218B8;
    }
    reach = vu0_float_x(length);
    for (i = 0; i < 14; i++) {
        at = &points[i];
        scale = vu0_load_x(D_L05_002218AC);
        at[0] = vu0_scale_xyz(D_L05_0022189C[i], scale);
        if (vars->timer != 0) {
            v = vector_lerp(D_L05_002218A4[i], D_L05_002218A8[i], rate);
            scale = vu0_load_x(D_L05_002218AC);
            at[28] = vu0_scale_xyz(v, scale);
        } else {
            at[28] = vu0_scale_xyz(D_L05_002218A4[i], scale);
        }
        at[14] = vu0_add_xyz(at[0], vu0_scale_xyz(D_L05_002218A0[i], reach));
    }
}
