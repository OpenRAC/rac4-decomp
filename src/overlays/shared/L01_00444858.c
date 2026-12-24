/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x32];
    u8 f46;
} Model;

typedef struct {
    u8 pad0[0x60];
    vu0_q speed;
    vu0_q goal;
    s32 hits;
    f32 drop;
    s32 time;
    Moby *owner;
    u8 pad90[0xC];
    f32 damage;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Model *model;
    u8 pad28[0x42];
    u16 age;
    u8 pad6C[0x2C];
    s32 solid;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    s32 fB8;
    u8 padBC[4];
    vu0_q axes[3];
    f32 fF0;
    f32 fF4;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x24];
    vu0_q normal;
} Contact;

extern Contact D_00242340;
extern s32 D_00222A9C;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 func_004420A0(vu0_q *, f32, s32, Moby *);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern s32 func_004534D0(s32 *);
extern f32 func_00453B10(f32, f32);
extern void func_0046BDD0(Moby *);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_00474C48(Moby *, f32, f32);
extern void func_004771B0(Moby *, s32);
extern s32 func_004776D8(Moby *);
extern s32 func_004E1F90(s32, s32, Moby *);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern void func_L00_0061E540(Moby *, s32);
extern Moby *func_L01_0042D450(s32, vu0_q *, f32, f32, s32, f32, f32, f32, u8, u8, s16, s16, vu0_q *);
extern void func_L01_00443FB0(Moby *);
extern void func_L01_004445D8(Moby *, vu0_q, vu0_q);
extern void func_L01_00444CC8(Moby *);
extern void func_L01_00463790(vu0_q *, f32, f32, vu0_q *, f32, vu0_q *, f32, f32, s32, s32, s32, s32, s32, s32, s32, u8);

/* Squared distance between two points on the ground plane. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* Moves a point by one step. */
static __inline__ void step(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

/* Turns the speed back from a surface. */
static __inline__ void bounce(Vars *vars, const vu0_q *normal) {
    vars->speed = func_004FE0E0(vars->speed, *normal);
}

/* Flies a thrown charge: it spins and falls, bounces off what it hits, and bursts when its time is up. */
void func_L01_00444858(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q last;
    s32 held;
    vu0_q *spot;

    func_00474C48(moby, 0.5f, 0.0f);
    func_004771B0(moby, 0);
    if (vars->hits != 0 && vars->time < 75 && moby->state != 1) {
        func_004493E8(&D_00222A9C, func_L01_00444CC8, moby);
    }
    if (vars->hits == 0) {
        func_004493E8(&D_00222A9C, func_L01_00443FB0, moby);
    }
    switch (moby->state) {
    case 0:
        held = 0;
        if (vars->owner != NULL) {
            held = vars->owner->solid != 0;
        }
        spot = &moby->position;
        moby->fF0 = func_00453B10(moby->fF0, 0.069813177f);
        moby->fF4 = func_00453B10(moby->fF4, 0.18907733f);
        last = moby->position;
        step(&moby->position, &vars->speed);
        vars->speed = vu0_add_z(vars->speed, vu0_float_x(-vars->drop));
        if (held) {
            vars->owner->solid = 0;
        }
        if (func_00441088(&last, spot, 0, moby, 0) != 0) {
            if (vars->hits != 0) {
                bounce(vars, &D_00242340.normal);
                if (vars->hits != 0) {
                    vars->speed = vu0_scale_xyz(vars->speed, vu0_const_x(0x3F000000));
                } else {
                    vars->speed = vu0_scale_xyz(vars->speed, vu0_const_x(0x3F19999A));
                }
            } else if (D_00242340.moby != NULL) {
                func_L00_0061E540(moby, 1);
            } else {
                vars->time = vars->time > 120 ? 120 : vars->time;
                bounce(vars, &D_00242340.normal);
                vars->speed = vu0_scale_xyz(vars->speed, vu0_const_x(0x3F19999A));
            }
        }
        if (held) {
            vars->owner->solid = vars->owner->model->f10;
        }
        if (vars->hits == 0 && func_004420A0(spot, 1.5f, 0, vars->owner) != 0 && D_00242340.moby != NULL
            && func_004776D8(D_00242340.moby) == 0 && D_00242340.moby != NULL && D_00242340.moby->model != NULL
            && D_00242340.moby->model->f46 == 5) {
            func_L00_0061E540(moby, 1);
        }
        if (func_004534D0(&vars->time) != 0) {
            func_L00_0061E540(moby, 1);
        }
        if (moby->age >= 11 && (u8)below(flat_square(vars->goal, last), flat_square(vars->goal, moby->position))) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 1:
        if (vars->hits != 0) {
            func_L01_00463790(&moby->position, func_004725D8(0.014544412f, 0.029088823f), 0.09f, &moby->position, 5.0f, &vars->speed, 1.5f,
                              vars->damage, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 0x78, 0);
        } else {
            func_L01_0042D450(moby->fB8, &moby->position, 1.0f, 2.0f, 0x100, vars->damage, 1.0f, 14.6f, 0x7F, 0, 100, 150, NULL);
            func_L01_004445D8(moby, moby->axes[0], moby->axes[2]);
        }
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
        return;
    }
    moby->age++;
}
