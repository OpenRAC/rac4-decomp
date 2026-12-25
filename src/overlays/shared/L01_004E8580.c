/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(void *);
} Vt;

typedef struct {
    vu0_q position;
    vu0_q angles;
} View;

typedef struct {
    u8 pad00[0x14];
    Vt *vt;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    View *view;
} Player;

typedef struct {
    u8 pad000[0x2B8];
    Player *driver;
    Player *gunner;
} Ride;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x2B0];
    u8 f2B0[4];
    u8 pad2B4[0x2C];
    Ride *ride;
    f32 f2E4;
    f32 f2E8;
    u8 pad2EC[8];
    Moby *f2F4;
    u8 pad2F8[0x3C];
    f32 f334;
    u8 pad338[0x58];
    vu0_q f390;
    vu0_q f3A0;
    vu0_q f3B0;
    vu0_q f3C0;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0[3];
    vu0_q fF0;
};

extern s32 D_002239D0;
extern vu0_q *D_00222448;
extern vu0_q D_003AB8B0[];
vu0_q *D_00222488 = D_003AB8B0;
f32 D_002224AC = 1.5f;

extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00474818(f32, vu0_q, vu0_q, s32, void *);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern vu0_q func_004FE4E8(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern void func_L01_004E7980(void *, s64);
extern void func_L01_00520938(s32, vu0_q);
extern void func_L01_005209A0(s32, vu0_q *);
extern vu0_q func_L01_00652810(void *, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);

/* Length of a vector on the ground. */
static inline f32 lengthXY(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(*v)), saved));
}

/* Turns an angle back to the last one by a part of the way. */
static inline void approach(f32 *angle, const f32 *last, f32 scale) {
    f32 step = func_00453B58(*angle, *last) * 0.08f;

    *angle = func_00453B10(*last, step * scale);
}

/* The z axis, from the constant (0, 0, 0, 1). */
static inline vu0_q upAxis(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* A vector in memory turned by a matrix. */
static inline vu0_q turnAt(const vu0_q *v, const vu0_q *m) {
    return vu0_turn(*v, m);
}

/* A vector in memory, its z raised. */
static inline vu0_q lifted(const vu0_q *v, f32 z) {
    return vu0_add_z(*v, vu0_float_x(z));
}

static inline void add_into(const vu0_q *v, vu0_q by, vu0_q *out) {
    *out = vu0_add_xyz(*v, by);
}

/* Moves the camera of one seat of the vehicle to its place behind it, clear of the walls. */
void func_L01_004E8580(Moby *moby, Vars *vars, vu0_q offset, vu0_q back, vu0_q *angles, s32 front) {
    vu0_q now[1];
    vu0_q target;
    f32 lift = 0.0f;
    f32 scale;
    f32 *height;
    vu0_q *place;
    vu0_q *last;
    vu0_q from;
    vu0_q position;
    vu0_q eye;
    f32 clear;
    Player *player;
    f32 *turn = (f32 *)now;

    now[0] = *angles;
    if (front) {
        height = &vars->f2E8;
        place = &vars->f390;
        last = &vars->f3A0;
        scale = 1.0f;
    } else {
        height = &vars->f334;
        place = &vars->f3B0;
        last = &vars->f3C0;
        scale = D_002224AC;
    }
    approach(&turn[1], &((f32 *)last)[1], scale);
    approach(&turn[2], &((f32 *)last)[2], scale);
    *last = *(vu0_q *)turn;
    if (moby->f20 == 3) {
        if (lengthXY(place) < 0.01f) {
            Player *rider = front ? vars->ride->driver : vars->ride->gunner;

            *place = vu0_sub_xyz(rider->view->position, moby->position);
            *last = rider->view->angles;
            if (lengthXY(place) < 0.01f) {
                if (front) {
                    *place = turnAt(&D_00222448[1], moby->fC0);
                } else {
                    *place = turnAt(&D_00222488[1], moby->fC0);
                }
                *last = moby->fF0;
            }
        }
        target = func_L01_00652810(&D_002239D0, *place, back, upAxis(), scale * 0.055f, 0.0f, 0, 1);
    } else {
        if (vars->f2F4 != 0 && vars->f2F4->f20 != 3) {
            Vars *other = vars->f2F4->vars;
            s32 i;

            for (i = 0; i < 4; i++) {
                if (other->f2B0[i] != 0) {
                    lift = vu0_lane_z(moby->position) - *height;
                    break;
                }
            }
        } else {
            lift = 0.0f;
        }
        target = func_004FE4E8(&D_002239D0, *place, lifted(&back, lift), 0, scale * 0.055f, 0.0f, 1);
        target = vu0_sub_z(target, vu0_float_x(lift * 0.65f));
        {
            f32 z = vu0_lane_z(*place);

            lift = vu0_lane_z(target) - z;
            if (fabs_asm(lift) > 0.1f) {
                lift = lift < 0.1f ? lift : 0.1f;
                lift = lift > -0.1f ? lift : -0.1f;
                target = vu0_set_z(target, vu0_float_x(z + lift));
            }
        }
    }
    *place = target;
    position = moby->position;
    *height = vec_z(position);
    target = vu0_add_xyz(target, position);
    func_L01_004E7980(moby, 0);
    {
        vu0_q high = vu0_join(vu0_xy_zero(), vu0_z_const(0x40133333));
        vu0_q low = vu0_join(vu0_xy_zero(), vu0_z_const(0x3F4CCCCD));

        add_into(&offset, low, &from);
        add_into(&moby->position, high, &eye);
    }
    clear = func_00474818(0.41f, eye, from, 0x20004, moby);
    if (clear < 1.0f) {
        from = func_004756E0(eye, from, clear);
    }
    clear = func_00474818(0.4f, from, target, 0x20004, moby);
    if (clear < 1.0f) {
        target = func_004756E0(from, target, clear);
        *place = vu0_sub_xyz(target, moby->position);
    }
    func_L01_004E7980(moby, 1);
    player = front ? vars->ride->driver : vars->ride->gunner;
    if (player != 0 && player->f266D != 0) {
        func_L01_00520938(player->vt->f4C(player), target);
        func_L01_005209A0(player->vt->f4C(player), (vu0_q *)turn);
    }
    if (front) {
        vars->f2E4 = turn[2];
    }
}
