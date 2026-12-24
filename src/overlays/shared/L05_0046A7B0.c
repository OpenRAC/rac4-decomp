/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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

extern Team D_003B7D60[];
extern vu0_q D_003A2DD0[];
extern vu0_q D_003A2EB0[];
extern vu0_q D_003A2F90[];
extern vu0_q D_003A3070[];
s32 D_00221820 = 3;
f32 D_00221808 = 0.3f;
f32 D_0022180C = 0.6f;
f32 D_00221824 = 2.0f;
vu0_q *D_002217EC = D_003A2DD0;
vu0_q *D_002217F0 = D_003A2EB0;
vu0_q *D_002217F4 = D_003A2F90;
vu0_q *D_002217F8 = D_003A3070;
f32 D_002217FC = 0.01f;
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);

/* Writes three rows and a position as a matrix. */
static __inline__ void set_rows(vu0_q *m, const vu0_q *axes, vu0_q position) {
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    m[3] = position;
}

/* Places the outline points of an object, blended to their open places while its timer runs. */
void func_L05_0046A7B0(Moby *moby) {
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
        if (vars->timer > 15 - D_00221820) {
            rate = (f32)(vars->timer - (15 - D_00221820)) / (f32)D_00221820;
            rate = 1.0f - rate * rate;
        } else {
            rate = (f32)vars->timer / (f32)(15 - D_00221820);
            rate = rate * rate;
        }
        func_00453C68(func_00453C68(D_003B7D60[rig->team].color | 0x60000000, 0x60808080, 0.1f), -1, rate * 0.6f);
        func_00453C68(D_003B7D60[rig->team].color, 0x808080, 0.3f);
        length = func_004756D0(D_00221808, D_0022180C, rate);
        rate *= D_00221824;
    } else {
        rate = 0.0f;
        func_00453C68(D_003B7D60[rig->team].color | 0x60000000, 0x60808080, 0.1f);
        func_00453C68(D_003B7D60[rig->team].color, 0x808080, 0.3f);
        length = D_00221808;
    }
    reach = vu0_float_x(length);
    for (i = 0; i < 14; i++) {
        at = &points[i];
        scale = vu0_load_x(D_002217FC);
        at[0] = vu0_scale_xyz(D_002217EC[i], scale);
        if (vars->timer != 0) {
            v = func_004756E0(D_002217F4[i], D_002217F8[i], rate);
            scale = vu0_load_x(D_002217FC);
            at[28] = vu0_scale_xyz(v, scale);
        } else {
            at[28] = vu0_scale_xyz(D_002217F4[i], scale);
        }
        at[14] = vu0_add_xyz(at[0], vu0_scale_xyz(D_002217F0[i], reach));
    }
}
