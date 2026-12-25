/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 draw;
} MobyClass;

typedef struct {
    u8 pad00[4];
    s32 flags;
    u8 pad08[0x5C - 8];
    Moby *shadow;
    u8 pad60[0xD8 - 0x60];
    f32 fD8;
    f32 fDC;
} Motion;

typedef struct {
    u8 pad000[0x60];
    Moby *target;
    u8 pad064[0x110 - 0x64];
    s16 f110;
    u8 pad112[2];
    f32 gravity;
    u8 pad118[0x123 - 0x118];
    u8 action;
    u8 pad124[0x1D4 - 0x124];
    f32 floor;
    u8 pad1D8[0x210 - 0x1D8];
    vu0_q f210;
    u8 pad220[0x2E4 - 0x220];
    u16 f2E4;
    u8 pad2E6[0x34C - 0x2E6];
    s32 damage;
    u8 pad350[0x10];
    Moby *f360;
    u8 pad364[0x38E - 0x364];
    u8 f38E;
    u8 f38F;
    u8 pad390[0x470 - 0x390];
    s32 f470;
    u8 pad474[0x490 - 0x474];
    f32 roam;
    f32 turn;
    f32 speed;
    f32 near;
    s32 walk;
    s32 wait;
    s32 rest;
    s32 f4AC;
    u8 pad4B0[0x10];
    s32 f4C0;
    u8 pad4C4[4];
    f32 radius;
    f32 way;
    f32 above;
    u8 pad4D4[0xC];
    vu0_q home;
    vu0_q goal;
    vu0_q look;
    u8 pad510[8];
    f32 heading;
    u8 pad51C[4];
    vu0_q flight;
    vu0_q fall;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class;
    u8 pad28[8];
    u8 f30;
    u8 pad31[0x36];
    u8 f67;
    u8 pad68[2];
    u16 f6A;
    u8 pad6C[0x2C];
    s32 draw;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 classId;
    u8 flags;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x20];
    f32 rotation[4];
};

typedef struct {
    u8 pad00[0x20];
    u8 pad20[0x10];
} __attribute__((aligned(16))) Damage;

typedef struct {
    s32 f0;
    s32 (*call)(Moby *, s32, u8, s32, s32, s32);
} Hook;

extern s32 func_L01_003D64F0(Moby *);
extern s32 func_L01_003D67D8(Moby *);
extern void func_L01_003D6868(Moby *);
extern s32 func_L01_003D6920(Moby *);
extern void func_L01_003D6AB8(Moby *);
extern s32 func_L01_003D6C58(Moby *, u8);
extern s32 func_L01_003D6CE8(Moby *);
extern s32 func_L01_003D6D20(Moby *, s32);
extern s32 func_L01_003D6E20(Moby *);
extern s32 func_L01_003D7010(s32, s32);
extern u8 func_00483368(Moby *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_00473FE8(vu0_q, s32, Moby *, f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern Motion *func_004765F0(Moby *);
extern s32 func_004534D0(s32 *);
extern s32 func_00480FB8(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_L01_005B4EB0(Moby *, Moby *);
extern s32 func_L01_005AB4A0(Moby *, vu0_q, f32);
extern s32 func_L01_005AB590(Moby *);
extern s32 func_L01_005AB670(Moby *, s32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Moby *, void *);
extern s32 func_004420A0(vu0_q *, s32, Moby *, f32);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern vu0_q func_L00_005E9E58(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32);
extern void func_L01_00550790(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_0055B180(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern void func_L01_00592CD0(void *, Moby *, s32, f32);
extern s32 func_L00_005A7230(vu0_q *, f32, s32, Moby *, void *);
extern Hook *func_0046D428(s32, s32, s32);
extern s32 func_00510DE0(Moby *);
extern s32 func_0041B500(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

extern s32 D_00222B20;
extern s32 D_00222B50[2];
extern vu0_q D_00242380;

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* The distance between two points, seen from above. */
static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    s32 acc;

    to = vu0_sub_xyz(from, to);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(to), vu0_ones(), acc), saved));
}

/* Moves the object on by its speed and keeps the place it came from. */
static __inline__ void move_on(Moby *moby, vu0_q *from, vu0_q *speed) {
    *from = moby->position;
    moby->position = vu0_add_xyz(moby->position, *speed);
}

/* Picks a goal round the place where the object started. */
static __inline__ void pick_goal(Vars *vars) {
    func_00472798(&vars->goal, -vars->roam, vars->roam);
    vars->goal = vu0_add_xyz(vars->goal, vars->home);
}

/* The height of the ground below a point, or the floor of the object if that is higher. */
static __inline__ f32 height_at(Moby *moby, Vars *vars, vu0_q spot) {
    f32 ground = func_00473FE8(spot, 0, moby, 0.5f, 32.0f);

    return ground > vars->floor ? ground : vars->floor;
}

/* Flies towards a point at a speed in units a second. */
static __inline__ void fly_to(Moby *moby, vu0_q spot, f32 speed) {
    func_L01_005AB4A0(moby, spot, speed * 0.016666668f);
}

/* Puts the goal one unit above the ground, or above the floor of the object if that is higher, and goes there. */
static __inline__ void go_to_goal(Moby *moby, Vars *vars) {
    f32 height = height_at(moby, vars, vars->goal);

    vars->goal = vu0_set_z(vars->goal, vu0_float_x(height + 1.0f));
    fly_to(moby, vars->goal, vars->speed);
}

/* The offset of an angle and a length on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Points a vector along an angle on the ground, w kept. */
static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    vu0_q level = at_angle(angle, length);

    *v = vu0_set_xyz(*v, level);
}

/* Whether a height is under a limit. */
static __inline__ s32 is_below(f32 height, f32 limit) {
    s32 below = height < limit;

    return (u8)below;
}

/* The angle from one point to another, seen from above. */
static __inline__ f32 angle_to(vu0_q to, vu0_q from) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Whether the goal is within the reach of the object, seen from above. */
static __inline__ s32 is_there(Moby *moby, Vars *vars) {
    vu0_q saved[1], sum;

    sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->position, vars->goal)));
    saved[0] = sum;
    return vu0_read_x(sum) < vars->near * vars->near;
}

/* How far the look point is above or below the object. */
static __inline__ f32 height_to_look(Moby *moby, Vars *vars) {
    return __builtin_fabsf(vu0_lane_z(vars->look) - vu0_lane_z(moby->position));
}

/* The last of the parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->parent != NULL \
        ? ((o)->parent->parent != NULL \
        ? ((o)->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent->parent->parent->parent != NULL ? (o)->parent->parent->parent->parent->parent->parent->parent->parent : (o)->parent->parent->parent->parent->parent->parent->parent) \
        : (o)->parent->parent->parent->parent->parent->parent) \
        : (o)->parent->parent->parent->parent->parent) \
        : (o)->parent->parent->parent->parent) \
        : (o)->parent->parent->parent) \
        : (o)->parent->parent) \
        : (o)->parent) \
        : (o))

/* Update of a flying creature: roams round its home, circles and strikes its target, falls when it is hurt, and flies
 * off as a missile. offset is read before it is set, as on the disc: only its w is left. */
void func_L01_003D52C0(Moby *moby) {
    Vars *vars = moby->vars;
    s32 look;
    vu0_q from, spot, start, offset;

    if (func_L01_003D64F0(moby)) {
        return;
    }
    look = 1;
    func_L01_003D6920(moby);
    switch (moby->state) {
    case 1:
    case 13:
        if (func_00483368(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = func_00472590(15, 60);
            vars->wait = func_00472590(240, 480);
            moby->f67 = 0;
            pick_goal(vars);
            if (vars->action == 3) {
                func_00480FB8(moby, 5, 0, 0, 0, 0, 0.0f);
            }
        }
        if (moby->state == 1 && func_L01_003D6D20(moby, 1)) {
            break;
        }
        if (moby->f67 == 0 && vars->action == 0) {
            go_to_goal(moby, vars);
            if (((func_004765F0(moby)->flags & 4) && func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f)
                || func_004534D0(&vars->wait)) {
                pick_goal(vars);
                vars->wait = func_00472590(240, 480);
                moby->f67++;
            }
        } else {
            func_L01_005AB590(moby);
            if (func_004534D0(&vars->wait)) {
                vars->wait = func_00472590(240, 480);
                moby->f67--;
            }
        }
        func_004534D0(&vars->rest);
        break;
    case 2:
        if (func_00483368(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = func_00472590(0, 30);
            vars->walk = func_00472590(100, 400);
            if (vars->action == 3) {
                func_00480FB8(moby, 5, 0, 0, 0, 0, 0.0f);
            }
        }
        if (vars->action == 0 && vars->walk == 0) {
            func_00473A88(moby, 1, -1);
        }
        func_L01_005AB590(moby);
        func_004534D0(&vars->rest);
        func_004534D0(&vars->walk);
        func_L01_003D6D20(moby, 1);
        break;
    case 3:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            vars->walk = func_00472590(100, 400);
            vars->radius = func_004725D8(8.0f, 13.0f);
        }
        if (!func_L01_003D6D20(moby, 0)) {
            vars->walk = func_00472590(100, 400);
        }
        if (func_004534D0(&vars->f4C0)) {
            f32 angle = angle_to(moby->position, vars->look);

            angle = func_00453B10(angle, vars->turn * 0.017453292f);
            offset = vu0_set_xyz(offset, at_angle(angle, vars->radius));
            offset = vu0_add_xyz(offset, vars->look);
            offset = vu0_set_z(offset, vu0_float_x(height_at(moby, vars, vars->look) + vars->above));
            fly_to(moby, offset, vars->speed * 4.0f);
            if (vars->f110 > 20) {
                vars->f4C0 = 20;
            }
        } else {
            s32 close;

            func_00473FE8(vars->look, 0, moby, 0.5f, 32.0f);
            fly_to(moby, vars->look, vars->speed * 4.0f);
            close = 0;
            if (distance_xy(vars->look, moby->position) < 2.25f && height_to_look(moby, vars) < 1.0f) {
                close = 1;
            }
            if ((u8)close) {
                func_00473A88(moby, 4, -1);
            }
        }
        if (func_00453BF8(vars->heading, angle_to(moby->position, vars->look)) < 1.0471976f && func_L01_003D6E20(moby)) {
            func_00473A88(moby, 4, -1);
        }
        break;
    case 4:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            vars->walk = func_00472590(100, 400);
        }
        if (vars->action == 0) {
            f32 speed;

            if (!func_L01_003D6D20(moby, 0)) {
                vars->walk = func_00472590(100, 400);
            }
            if (vars->target != 0) {
                func_L01_005B4EB0(moby, vars->target);
            }
            speed = vars->speed;
            if (vars->action != 3) {
                s32 far = 0;

                if (distance_xy(vars->look, moby->position) > 3.0f || height_to_look(moby, vars) > 1.0f) {
                    far = 1;
                }
                if ((u8)far) {
                    speed *= 5.0f;
                } else if (vars->action != 3) {
                    func_00480FB8(moby, 2, func_L01_003D7010, 0, 0, 0, 0.0f);
                }
            }
            func_00473FE8(vars->look, 0, moby, 0.5f, 32.0f);
            fly_to(moby, vars->look, speed);
        } else {
            func_L01_005AB590(moby);
        }
        break;
    case 5:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        if (func_L01_005AB670(moby, vars->f470, vars->speed * 0.016666668f)) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 6:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        go_to_goal(moby, vars);
        if ((u8)is_there(moby, vars)) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 7: {
        s32 drawn;

        moby->rotation[0] = func_00453B10(moby->rotation[0], 0.06981318f);
        moby->rotation[1] = func_00453B10(moby->rotation[1], 0.18907733f);
        move_on(moby, &from, &vars->fall);
        vars->fall = vu0_sub_z(vars->fall, vu0_float_x(vars->gravity * 0.00027777778f));
        drawn = moby->parent->draw != 0;
        if (drawn) {
            moby->parent->draw = 0;
            if (func_004765F0(moby->parent)->shadow != 0) {
                func_004765F0(moby->parent)->shadow->draw = 0;
            }
        }
        if (func_00441088(&from, &moby->position, 0, moby, 0) || func_004420A0(&moby->position, 0, moby, 0.7f)) {
            vars->fall = func_004FE0E0(vars->fall, D_00242380);
            vars->fall = vu0_scale_xyz(vars->fall, vu0_const_x(0x3F19999A));
        }
        {
            f32 z = vec_z(moby->position);

            if (is_below(z, func_00473FE8(moby->position, 0, moby, 0.5f, 32.0f) + 0.9f)) {
                func_00473A88(moby, 8, -1);
            }
        }
        if (drawn) {
            moby->parent->draw = moby->parent->class->draw;
            if (func_004765F0(moby->parent)->shadow != 0) {
                func_004765F0(moby->parent)->shadow->draw = 0;
            }
        }
        break;
    }
    case 8: {
        f32 height;

        spot = moby->position;
        height = func_00473FE8(spot, 0, moby, 0.5f, 32.0f);
        spot = vu0_set_z(spot, vu0_float_x(height));
        spot = vu0_add_z(spot, vu0_const_x(0x3F800000));
        func_L00_005E9E58(&moby->position, &spot, &vars->fall, 0.033333335f, 0.033333335f, 4.0f);
        if (distance(moby->position, spot) < 0.05f) {
            func_00473A88(moby, 1, -1);
        }
        break;
    }
    case 9:
        if (state_begins(moby)) {
            vars->wait = func_00472590(0, 90);
        }
        look = 0;
        if (func_004534D0(&vars->wait)) {
            func_L01_003D67D8(moby);
            func_L01_00550790(&D_00222B20, moby, &moby->position, (vu0_q *)moby->rotation, 0, 0, 0);
            vars->f4AC = 60;
            vars->f38F = 1;
            func_00473A88(moby, 1, -1);
        }
        break;
    case 10:
        if (state_begins(moby)) {
            vars->wait = func_00472590(30, 60);
        }
        func_L01_005AB590(moby);
        if (func_004534D0(&vars->wait)) {
            func_L01_0055B180(moby, &moby->position, (vu0_q *)moby->rotation, 1, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
        }
        break;
    case 11:
        if (state_begins(moby)) {
            if (vars->f360 != 0) {
                set_level(&vars->flight, angle_to(vars->f360->position, moby->position), -1.0f);
            } else {
                vars->flight = vu0_scale_xyz(moby->fC0, vu0_const_x(0xBF800000));
            }
            vars->way = 0.0f;
            vars->flight = vu0_set_w(vars->flight, vu0_w_bits(0x45AFDF66));
            moby->f30 = 0xFF;
        }
        move_on(moby, &start, &vars->flight);
        vars->way += length_of(vars->flight);
        {
            Damage damage;

            func_L01_00592CD0(&damage, moby, 0x800, vars->damage);
            if (func_00441088(&start, &moby->position, 0, moby, &damage) || func_L00_005A7230(&moby->position, 1.0f, 0, moby, &damage)
                || vars->way >= 40.0f || moby->f6A > 120) {
                if (vars->f360 != 0 && TOP(vars->f360) != NULL && TOP(vars->f360)->classId == 0x23F7) {
                    Hook *hook = func_0046D428(0x2682, 0, 0x28);
    
                    if (hook != 0 && hook->call != 0) {
                        hook->call(moby, func_00510DE0(TOP(vars->f360)), vars->f38E, 0, 0, 0);
                    }
                }
                func_0041B500(moby->position, 0.6f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
                func_004E1F90(0, 0, moby);
                func_0047B320(moby, vars->f2E4, vars->f210, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
                func_00473A88(moby, 12, -1);
            }
        }
        break;
    case 12:
        func_L01_003D6868(moby);
        moby->f30 = 0x40;
        return;
    case 14:
    case 15:
        break;
    }
    func_L01_003D6CE8(moby);
    func_L01_003D6C58(moby, look);
    func_L01_003D6AB8(moby);
}
