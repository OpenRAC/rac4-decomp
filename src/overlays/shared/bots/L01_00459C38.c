/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec __attribute__((aligned(16)));

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} Range;

typedef struct {
    s32 f0;
    s32 f4;
} Mover;

typedef struct Place {
    u8 pad0[0x10];
    vu0_q pos;
} Place;

typedef struct {
    u8 pad0[0x46C];
    s32 f46C;
    u8 pad470[0x5A0 - 0x470];
    vu0_q f5A0;
    u8 pad5B0[0x5F4 - 0x5B0];
    Place *f5F4;
    u8 pad5F8[0x604 - 0x5F8];
    f32 f604;
    u8 pad608[0x610 - 0x608];
    s16 f610;
    u8 pad612[2];
    u8 f614;
    u8 pad615[0x61D - 0x615];
    u8 f61D;
    u8 f61E;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x67 - 0x20];
    u8 state;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF8 - 0xBF];
    f32 fF8;
} Moby;

extern s32 D_002239D0;
extern f32 D_003A6BC0[];
extern Range turret_attack_weights[];

extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern Mover *func_004765F0(Moby *);
extern u8 func_004887D8(Moby *, s32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_L01_0045B028(Moby *, f32);
extern void func_L01_0045B068(Moby *, vu0_q, f32);
extern vu0_q func_L01_0045B2F8(Moby *);
extern Vec func_L01_0045B358(Moby *);
extern s32 func_L01_0045BC08(Moby *, vu0_q);
extern s32 func_L01_0045C038(Moby *);
extern f32 func_L01_0056EB98(vu0_q, vu0_q, Vec, f32 *);
extern s32 func_L01_0056ED38(vu0_q, vu0_q *);
extern void func_L01_00591C70(Moby *, s32);
extern vu0_q func_L01_005A86C0(Moby *, s32);
extern s32 func_L01_005B4EB0(Moby *, Place *);

/* Whether the object is new in its state. */
static inline s32 first(Moby *moby) {
    if (!(moby->fBE & 0x20)) {
        moby->fBE |= 0x20;
        return 1;
    }
    return 0;
}

/* The direction from the object to its target. */
static inline f32 heading(Moby *moby) {
    f32 x = vec_x(func_L01_0045B2F8(moby)) - vu0_lane_x(moby->pos);

    return math_atan2(x, vec_y(func_L01_0045B2F8(moby)) - vu0_lane_y(moby->pos));
}

/* The direction from the target to the object. */
static inline f32 heading_away(Moby *moby) {
    f32 x = vu0_lane_x(moby->pos) - vec_x(func_L01_0045B2F8(moby));

    return math_atan2(x, vu0_lane_y(moby->pos) - vec_y(func_L01_0045B2F8(moby)));
}

/* The dot product of the ways from one place to two others. */
static inline f32 between(vu0_q a, vu0_q b, vu0_q from) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xyz(vu0_mul(vu0_sub_xyz(b, from), vu0_sub_xyz(a, from)), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Moves an object that attacks its target from places near it: looks for a place, goes there, aims and moves on. */
void func_L01_00459C38(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L01_0045C038(moby)) {
        func_L01_0045B028(moby, heading(moby));
        return;
    }
    switch (moby->state) {
    case 0:
    case 3:
        func_L01_0045B028(moby, moby->fF8);
        if (func_L01_0045BC08(moby, moby->pos)) {
            func_L01_00591C70(moby, 1);
        } else {
            vars->f604 += 10.0f;
            if (vars->f604 > 100.0f) {
                func_L01_00591C70(moby, 4);
            }
        }
        break;
    case 1:
        if (func_L01_0056ED38(func_L01_0045B2F8(moby), &vars->f5A0)) {
            vars->f61D = 1;
            func_L01_0045BC08(moby, vars->f5A0);
            vars->f604 += 20.0f;
            if (vars->f604 > 100.0f) {
                func_L01_00591C70(moby, 4);
                break;
            }
        }
        if (vars->f5F4 != 0) {
            if (between(vars->f5A0, moby->pos, vars->f5F4->pos) > 0.0f) {
                func_L01_005B4EB0(moby, vars->f5F4);
            } else {
                func_L01_005B4EB0(moby, 0);
            }
        } else {
            func_L01_005B4EB0(moby, 0);
        }
        func_L01_0045B068(moby, vars->f5A0, heading(moby));
        if (func_004765F0(moby)->f4 & 4) {
            if (vars->f61E) {
                func_L01_00591C70(moby, 5);
            } else {
                func_L01_00591C70(moby, 2);
            }
        } else if ((func_004765F0(moby)->f4 & 0x200) || (func_004765F0(moby)->f4 & 0x400)) {
            vars->f604 += 15.0f;
            if (vars->f604 > 100.0f) {
                func_L01_00591C70(moby, 5);
            }
        }
        if (moby->state != 1) {
            func_L01_005B4EB0(moby, 0);
        }
        break;
    case 2:
        if (first(moby)) {
            func_004887D8(moby, 2);
        }
        func_L01_0045B028(moby, heading(moby));
        if (func_L01_0056EB98(moby->pos, func_L01_0045B2F8(moby), func_L01_0045B358(moby), D_003A6BC0) > 0.4f) {
            func_004887D8(moby, 1);
            func_L01_00591C70(moby, 3);
        } else if (vars->f61E) {
            func_004887D8(moby, 1);
            func_L01_00591C70(moby, 5);
        }
        break;
    case 4:
        if (first(moby)) {
            vars->f61D = 1;
            if (vars->f46C == -1) {
                s32 kind = vars->f610;
                f32 radius = lerp_float(turret_attack_weights[kind].f0, turret_attack_weights[kind].f4, rand_range(0.0f, 1.0f));
                vu0_q offset;
                f32 turn = heading_away(moby);

                turn = angle_add(turn, rand_range(-0.5235988f, 0.5235988f));
                offset = func_004FE8D8(&D_002239D0, radius, turn);
                vars->f5A0 = vu0_add_xyz(func_L01_0045B2F8(moby), offset);
            } else {
                vars->f5A0 = func_L01_005A86C0(moby, vars->f46C);
                if (vars->f614) {
                    vars->f5A0 = vu0_sub_z(vars->f5A0, vu0_const_x(0x40000000));
                }
            }
        }
        func_L01_0045B068(moby, vars->f5A0, heading(moby));
        if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200) || (func_004765F0(moby)->f4 & 0x400)) {
            func_L01_00591C70(moby, 5);
        }
        break;
    case 5:
        func_L01_0045B028(moby, heading(moby));
        break;
    }
}
