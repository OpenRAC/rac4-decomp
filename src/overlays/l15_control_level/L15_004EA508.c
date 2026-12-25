/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    vu0_q target;
    vu0_q trail[3];
    vu0_q spin;
    f32 f60;
    f32 f64;
    s32 f68;
    struct Moby **f6C;
    s32 f70;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xE];
    u8 flags;
} Moby;

extern s32 D_00222418[2];
extern s32 func_004534D0(s32 *);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern s32 func_004E2118(s32, s32, Moby *, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern void func_0046BDD0(Moby *);
extern void func_L15_004EA440(Moby *);
extern void func_L15_004EABB8(struct Moby **, vu0_q *, s32);
extern void func_L15_004EAE48(Moby *);

/* Keeps a value between two limits. */
static __inline__ f32 clamp(f32 value, f32 low, f32 high) {
    value = value > high ? high : value;
    return value < low ? low : value;
}

/* Whether one height is not above another. */
static __inline__ s32 at_or_below(f32 height, f32 limit) {
    return height <= limit;
}

/* Whether the first flag of an object is not set. */
static __inline__ u8 unmarked(Moby *moby) {
    return !(moby->flags & 1);
}

/* Sets the first flag of an object; returns 1 if it was not set before. */
static __inline__ s32 mark(Moby *moby) {
    if (unmarked(moby)) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Moves a rising and falling missile: up to its height first, then down on its target, where it bursts. */
void func_L15_004EA508(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0: {
        vu0_q target = vars->target;
        s32 left;

        target = vu0_set_z(target, vu0_load_x(vars->f64));
        func_L15_004EA440(moby);
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
        left = vars->f60;
        func_004534D0(&left);
        vars->f60 = left;
        if (vars->f60 == 0.0f) {
            f32 ease = clamp(vu0_lane_by(vars->velocity, 3) + 0.1f, 0.0f, 1.0f);
            f32 part = ease * 0.05f;
            vu0_q next = func_004756E0(moby->position, target, part);

            vars->velocity = func_004756E0(vars->velocity, vu0_sub_xyz(next, moby->position), part);
            vars->velocity = vu0_set_w(vars->velocity, vu0_w_float(ease));
        }
        if ((u8)at_or_below(vars->f64, vu0_lane_z(moby->position))) {
            func_00473A88(moby, 1, -1);
            vars->velocity = vu0_set_w(vars->velocity, vu0_w_bits(0));
            vars->f64 = vu0_lane_z(vars->target);
        }
        func_004493E8(D_00222418, func_L15_004EAE48, moby);
        break;
    }
    case 1:
        if (mark(moby)) {
            func_004E2118(0x20, 0, moby, 0, 0x260B);
        }
        func_L15_004EA440(moby);
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
        {
            f32 ease = clamp(vu0_lane_by(vars->velocity, 3) + 0.1f, 0.0f, 1.0f);
            f32 part = ease * 0.25f + 0.05f;
            vu0_q next = func_004756E0(moby->position, vars->target, part);

            vars->velocity = func_004756E0(vars->velocity, vu0_sub_xyz(next, moby->position), part);
            vars->velocity = vu0_set_w(vars->velocity, vu0_w_float(ease));
        }
        if ((u8)at_or_below(vec_z(moby->position), vars->f64)) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(vars->f64));
            func_L15_004EABB8(vars->f6C, &moby->position, vars->f68);
            if (vars->f70 != -1) {
                func_004E1A58(moby, 1);
                vars->f70 = -1;
            }
            func_0046BDD0(moby);
        } else {
            func_004493E8(D_00222418, func_L15_004EAE48, moby);
        }
        break;
    }
}
