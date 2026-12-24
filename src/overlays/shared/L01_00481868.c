/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q speed;
    u8 pad10[0x30 - 0x10];
    vu0_q normal;
    u8 pad40[0x44 - 0x40];
    s32 track;
    s32 age;
    s32 fuse;
    s32 strong;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 fF0;
    f32 fF4;
};

typedef struct {
    u8 pad0[0x5C];
    Moby *f5C;
} Motion;

typedef struct {
    vu0_q q;
} Point;

extern Moby *D_00242358[];
extern vu0_q D_00242360;
extern vu0_q D_00242380;
s32 D_00223800 = 0;

extern void func_00474C48(Moby *, f32, f32);
extern f32 func_00453B10(f32, f32);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern void func_004EA8D0(s32, vu0_q *, s32, s32);
extern void func_004EA168(vu0_q *, vu0_q *, f32);
extern Motion *func_004765F0(Moby *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004776D8(Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern s32 func_004420A0(vu0_q *, f32, s32, Moby *);
extern s32 func_004534D0(s32 *);
extern f32 func_004725D8(f32, f32);
extern Moby *func_L01_0041F7F8(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_0046BDD0(Moby *);

/* Turns the three rows of m by the quaternion q. */
static __inline__ void turn_basis(vu0_q *m, vu0_q *rows, vu0_q q) {
    vu0_q x = m[0], y = m[1], z = m[2], first;
    s32 state, acc;

    vu0_quat_rows_apart(rows, q, state, acc);
    first = rows[0];
    m[0] = vu0_quat_turn_first(x, first, state, acc);
    m[1] = vu0_quat_turn_first(y, first, state, acc);
    m[2] = vu0_quat_turn_first(z, first, state, acc);
}

/* The third row of m with length 1. */
static __inline__ void unit_row(const vu0_q *m, vu0_q *unit) {
    *unit = m[2];
    vu0_normalize(unit);
}

/* Moves a place by one step. */
static __inline__ void move_by(vu0_q *place, const vu0_q *step) {
    vu0_q by = *step;

    *place = vu0_add_xyz(*place, by);
}

/* Updates a bouncing charge: it flies, tumbles and bounces, goes off on an enemy or when its fuse is out, and is
   removed. */
void func_L01_00481868(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up, end, ground;
    Point before;

    func_00474C48(moby, 0.75f, 0.0f);
    switch (moby->state) {
    case 0: {
        s32 hidden;

        {
            vu0_q rows[3];
            vu0_q unit;

            moby->fF0 = func_00453B10(moby->fF0, 0.069813177f);
            moby->fF4 = func_00453B10(moby->fF4, 0.189077333f);
            func_004EA1C8(&moby->pos, &up, 0);
            unit_row(moby->basis, &unit);
            turn_basis(moby->basis, rows, vu0_quat_from_to(unit, up));
            hidden = 0;
            before.q = moby->pos;
            move_by(&moby->pos, &vars->speed);
            func_004EA8D0(vars->track, &vars->speed, 0, 0);
            func_004EA168(&moby->pos, &vars->speed, 0.00333333341f);
            if (moby->owner != 0) {
                hidden = moby->owner->f98 != 0;
                if (hidden) {
                    Motion *motion;

                    moby->owner->f98 = 0;
                    motion = func_004765F0(moby->owner);
                    if (motion != 0 && motion->f5C != 0) {
                        motion->f5C->f98 = 0;
                    }
                }
            }
            if (func_00441088(&before.q, &moby->pos, 0, moby, 0) != 0) {
                if (D_00242358[0] != 0 && func_004776D8(D_00242358[0]) == 0) {
                    func_00473A88(moby, 1, -1);
                } else {
                    func_00473A88(moby, 2, -1);
                    vars->fuse = 10;
                    vars->normal = D_00242380;
                    vars->speed = func_004FE0E0(vars->speed, vars->normal);
                }
            }
            if (func_004420A0(&moby->pos, 1.5f, 0, moby) != 0) {
                if (D_00242358[0] != 0 && func_004776D8(D_00242358[0]) == 0) {
                    func_00473A88(moby, 1, -1);
                }
            }
            if (hidden) {
                Motion *motion;

                moby->owner->f98 = moby->owner->class_->f10;
                motion = func_004765F0(moby->owner);
                if (motion != 0 && motion->f5C != 0) {
                    motion->f5C->f98 = motion->f5C->class_->f10;
                }
            }
            func_004EA1C8(&moby->pos, &end, 0);
            end = vu0_resize_at(&end, -1.0f);
            end = vu0_add_xyz(moby->pos, end);
            func_004534D0(&vars->age);
            if (vars->age < 10 && func_00441088(&moby->pos, &end, 0, moby, 0) != 0) {
                func_00473A88(moby, 1, -1);
            }
        }
        break;
    }
    case 2:
        if (func_004534D0(&vars->fuse) == 0) {
            vu0_q step = vars->speed;

            moby->pos = vu0_add_xyz(moby->pos, step);
            func_004EA8D0(vars->track, &vars->speed, 0, 0);
            func_004EA168(&moby->pos, &vars->speed, 0.00333333341f);
        } else {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 1: {
        Moby *blast;

        func_004EA1C8(&moby->pos, &ground, 0);
        ground = vu0_resize_at(&ground, -20.0f);
        ground = vu0_add_xyz(ground, moby->pos);
        if (func_00441088(&moby->pos, &ground, 2, moby, 0) != 0) {
            ground = D_00242360;
        }
        /* Both arms are the same; the disc keeps the load of the field. */
        if (vars->strong) {
            blast = func_L01_0041F7F8(&moby->pos, &ground, &vars->speed, func_004725D8(0.0145444116f, 0.0290888231f), 0.09f, 5.0f, 1.5f,
                                      0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 120);
            blast->owner = moby->owner;
        } else {
            blast = func_L01_0041F7F8(&moby->pos, &ground, &vars->speed, func_004725D8(0.0145444116f, 0.0290888231f), 0.09f, 5.0f, 1.5f,
                                      0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 120);
            blast->owner = moby->owner;
        }
        func_004E1F90(0, 0, moby);
        D_00223800 = 0;
        func_0046BDD0(moby);
        break;
    }
    case 3:
        D_00223800 = 0;
        func_0046BDD0(moby);
        break;
    }
}
