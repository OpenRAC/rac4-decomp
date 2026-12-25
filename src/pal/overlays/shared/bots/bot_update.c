/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x10A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    u8 pad000[0x50];
    s32 f50;
} Body;

typedef struct {
    s32 (*f0)(Moby *, Moby *);
    void (*f4)(void);
    void (*f8)(Moby *, Moby *);
    void (*fC)(Moby *, Moby *);
    void (*f10)(Moby *, Moby *);
} Hook;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x280 - 0x50 - sizeof(Follow)];
    u8 sub280[0x90];
    vu0_q target;
    Moby *enemy;
    u8 pad324[8];
    u16 flags32C;
    u8 pad32E[6];
    s32 f334;
    u8 pad338[0x3A0 - 0x338];
    u8 sub3A0[0x3C];
    u16 f3DC;
    u8 pad3DE[0x410 - 0x3DE];
    s32 f410;
    u8 pad414[0x45C - 0x414];
    s32 patrol_path;
    u8 pad460[8];
    s32 f468;
    u8 pad46C[0x485 - 0x46C];
    u8 f485;
    u8 pad486[0x590 - 0x486];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
    vu0_q aimGoal;
    vu0_q lastTarget;
    u8 pad5E0[0x10];
    Body *body;
    u8 pad5F4[4];
    s32 *route;
    Moby *carried;
    s32 target_cuboid;
    u8 pad604[4];
    s16 timer;
    s16 timer60A;
    s16 f60C;
    s16 f60E;
    s16 attack_type;
    s16 route_point;
    u8 f614;
    u8 pad615[3];
    u8 f618;
    u8 pad619;
    u8 f61A;
    u8 pad61B;
    u8 f61C;
    u8 f61D;
    u8 f61E;
    u8 f61F;
    s32 f620;
    u8 pad624;
    u8 lead_percent;
} Vars;

/* 0x83 of the variables is inside the follow data. */
struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0x35];
    u8 f67;
    u8 f68;
    u8 mode;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
    u8 padF0[8];
    f32 fF8;
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

extern s32 *D_00297780__pal[];
extern u8 *D_00222EA0__pal;
extern f32 D_003A6BEC[];
extern f32 D_003A6C0C[];
extern f32 D_003A6C1C[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick_short(s16 *);
extern f32 func_00454208(f32, f32);
extern void func_0046C6B0(void *);
extern f32 func_0046C940(void *);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 func_00472DF8(void *, s32, s32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(void *, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern Anim *func_00476ED0(void *);
extern void func_00481810(Moby *, vu0_q, f32);
extern s32 func_00481900(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern void func_00481A48(void *, s32, s32);
extern u8 func_00483D08(void *);
extern u8 func_00483D30(void *);
extern f32 func_00489510(void *);
extern s32 func_0048F600(u16);
extern void sound_stop_by_index(s32, void *);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_L00_005F4188(void *, void *, void *);
extern void func_L00_00621580(Moby *, vu0_q, f32, f32);
extern void bot_init(Moby *);
extern void func_L01_0045A5D0(Moby *);
extern void func_L01_0045A860(Moby *, s32);
extern void func_L01_0045A8B0(Moby *);
extern void func_L01_0045AB50(Moby *, s32);
extern void func_L01_0045AF18(Moby *);
extern void func_L01_0045B560(Moby *);
extern void bot_choose_next_state(void *);
extern void func_L01_0045B680(Moby *, u32);
extern void func_L01_0045BC88(Moby *);
extern void func_L01_0045BE00(Moby *);
extern void func_L01_0045C308(Moby *, f32);
extern void func_L01_0045C348(Moby *, vu0_q, f32);
extern vu0_q func_L01_0045C5D8(Moby *);
extern s32 func_L01_0045C6E0(void *);
extern void func_L01_0045C980(void *);
extern void func_L01_0045CB70(Moby *);
extern void func_L01_0045CD68(Moby *);
extern void func_L01_0045CE10(Moby *);
extern s32 func_L01_0045CFA0(Moby *);
extern void func_L01_0045D140(Moby *);
extern s32 func_L01_0045D318(Moby *);
extern s32 func_L01_0045D3A8(s32, s32);
extern s32 func_L01_0045D3D0(s32, s32);
extern s32 func_L01_0045D348(Moby *);
extern s32 func_L01_0045D4C0(s32, s32);
extern s32 func_L01_0045D588(s32, s32);
extern void func_L01_0045D738(Moby *);
extern s32 func_L01_0056F8A0(s32, void *, s32);
extern s32 func_L01_0056F988(Moby *);
extern void func_L01_00598028(Moby *, f32, f32, f32);
extern s32 func_L01_005A72B8(void *, void *);
extern vu0_q func_L01_005ACBE0(Moby *, vu0_q, f32);
extern void func_L01_005AF6A8(Moby *, f32);
extern s32 func_L01_005AFA00(Moby *, s32, f32);
extern void func_L01_005AFE88(Moby *, vu0_q);
extern u8 func_L01_005B3880(void *);
extern s32 func_L01_005B93B8(void *, s32);
extern u8 func_L01_005B9478(Moby *, s32);
extern void path_find_best_segment(void *, void *, void *, void *, f32, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);
extern f32 func_L01_00653FD8(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);

/* Whether this is the first run of the current mode, and of the current state. */
static inline s32 enterMode(Moby *moby) {
    if (!(moby->entered & 2)) {
        moby->entered |= 2;
        return 1;
    }
    return 0;
}

static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

static inline void setVector(vu0_q *v, vu0_q value) {
    *v = value;
}

static inline vu0_q clearZW(vu0_q v) {
    return vu0_set_zw(v, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0)));
}

/* The cross product a x b in xyz, written over old. */
static __inline__ vu0_q cross_over(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;

    return vu0_cross_acc(old, a, b, acc);
}

/* The cross product of two vectors in memory. */
static inline void crossAt(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = *a;
    vu0_q y = *b;

    *out = cross_over(y, x, y);
}

/* The horizontal direction at a right angle to the vector. */
static inline vu0_q sideways(Vars *vars) {
    vu0_q up[1];
    vu0_q along;
    vu0_q *node;

    up[0] = vu0_rotated_axis();
    node = (vu0_q *)(vars->route_point * 16 + (s32)vars->route);
    along = vu0_sub_xyz(node[2], node[1]);
    return cross_over(along, up[0], along);
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static inline f32 dotXY(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_mul(a, b));
    return vu0_read_x(sum[0]);
}

static inline f32 dotXYZ(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_dot_xyz(a, b);
    return vu0_read_x(sum[0]);
}

/* Whether the object is within the range of the point on the ground, and free to act. */
static inline s32 isFree(Moby *moby) {
    return func_00483D30(moby) == 0;
}

typedef struct { u8 f; } Flag;

static inline s64 isAt(Moby *moby, vu0_q point, f32 squaredRange) {
    Flag there;

    there.f = 0;
    if (lengthSquaredXY(vu0_sub_xyz(moby->position, point)) < squaredRange) {
        there.f = isFree(moby);
    }
    return there.f;
}

/* Steers the aim at the enemy, at its position or leading it by an offset. */
static inline void track(Moby *moby, Vars *vars, f32 speed) {
    f32 rate = (f32)vars->lead_percent / 100.0f;
    f32 step = func_L01_00653FD8(speed);
    vu0_q aim = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, rate);

    vars->target = aim;
    vars->lastTarget = aim;
}

static inline void trackAhead(Moby *moby, Vars *vars, vu0_q *offset, f32 speed) {
    f32 rate = (f32)vars->lead_percent / 100.0f;
    f32 step = func_L01_00653FD8(speed);
    vu0_q aim = projectile_lead_target(moby, vars->enemy, *offset, step, rate);

    vars->target = aim;
    vars->lastTarget = aim;
}

/* Runs the player-like bot: its mode, then its state, then the shared bookkeeping. */
void bot_update(Moby *moby) {
    Vars *vars;

    if (moby->mode == 0 && moby->state == 0) {
        bot_init(moby);
    }
    vars = moby->vars;
    if (vars->body == 0) {
        func_0046C6B0(moby);
        return;
    }
    if (moby->mode == 2 && moby->f31 == 0) {
        if (vars->f614 != 0) {
            return;
        }
        if (*(s32 *)((u8 *)vars + 0x140) != 0) {
            return;
        }
    }
    if ((u32)(moby->state - 0x15) >= 2 && vars->f620 != -1) {
        sound_stop_by_index(0xB, moby);
        vars->f620 = -1;
    }
    func_L01_0045A5D0(moby);
    switch (moby->mode) {
    case 1:
        break;
    case 2:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 0);
            if (vars->patrol_path != -1 && vars->f485 == 0) {
                func_00474368(moby, 6, -1);
            }
        }
        if ((u8)(vars->f61F - 1) >= 0xFE && !(func_00489510(moby) <= 0.0f)) {
            if (func_L01_005A72B8(moby, &vars->target) != 0) {
                if (vars->f468 != -1 && vars->f485 == 0) {
                    func_00474368(moby, 9, 4);
                } else {
                    bot_choose_next_state(moby);
                }
            } else if (vars->f334 >= 0) {
                if (vars->f468 != -1 && vars->f485 == 0) {
                    func_00474368(moby, 9, 3);
                } else if (func_L01_0045D318(moby) != 0) {
                    s32 cuboid = vars->target_cuboid;

                    if (vars->enemy != 0 && func_00472DF8(&vars->target, cuboid, 0) != 0
                        && func_L01_0056F8A0(vars->f410, moby, 0) != 0) {
                        func_00474368(moby, 0x16, 4);
                    } else {
                        func_00474368(moby, 0x15, 4);
                    }
                } else {
                    func_00474368(moby, 8, 3);
                }
            }
        }
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 1);
            vars->timer60A = func_00472E70(0x64, 0xC8);
        }
        if (moby->state != 9) {
            if (func_L01_005A72B8(moby, &vars->target) != 0) {
                bot_choose_next_state(moby);
            } else if (timer_tick_short(&vars->timer60A) != 0) {
                func_00474368(moby, 2, 2);
            }
        }
        break;
    case 4:
        if (enterMode(moby)) {
            if (vars->attack_type == -1) {
                vars->attack_type = func_L01_0045C6E0(moby);
            }
        }
        if (func_L01_005A72B8(moby, &vars->target) == 0 || vars->enemy == 0) {
            func_00481A48(moby, *(u8 *)((u8 *)vars + 0x83), 1);
            func_00474368(moby, 2, 3);
        }
        break;
    case 8:
        break;
    }
    switch (moby->state) {
    case 2:
        if (enterState(moby)) {
            vars->timer = func_00472E70(0x64, 0xFA);
        }
        func_L01_0045C308(moby, moby->fF8);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f614 == 0 && vars->f61A != 0 && func_00472E40(0xA) != 0) {
                func_00474368(moby, 3, -1);
            } else {
                func_L01_0045B560(moby);
            }
        }
        break;
    case 3: {
        vu0_q position;
        vu0_q goal;

        if (enterState(moby)) {
            vars->goal = func_L01_005ACBE0(moby, vars->home, 8.0f);
        }
        position = moby->position;
        goal = vars->goal;
        func_L00_00621580(moby, goal, 0.060000002f,
                          func_00454208(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((func_00476ED0(moby)->flags & 4) || (func_00476ED0(moby)->flags & 0x200)
            || (func_00476ED0(moby)->flags & 0x400)) {
            if (func_00472E40(4) != 0) {
                func_00474368(moby, 2, -1);
            } else {
                func_L01_0045B560(moby);
            }
        }
        break;
    }
    case 4:
        if (enterState(moby)) {
            func_00481900(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        func_L01_0045C308(moby, moby->fF8);
        if (func_00483D08(moby) != 1) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 5:
        if (enterState(moby)) {
            func_00481900(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        func_L01_0045C308(moby, moby->fF8);
        if (func_00483D08(moby) != 2) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 6:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = D_00297780__pal[vars->patrol_path];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AFA00(moby, vars->patrol_path, 0.060000002f) != 0) {
            if (func_00472E40(4) == 0) {
                func_L01_0045B560(moby);
            } else {
                func_00474368(moby, 6, -1);
            }
        }
        break;
    case 7:
        func_L01_0045AF18(moby);
        if (moby->f67 == 5) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 8: {
        vu0_q spot = func_L01_0045C5D8(moby);
        f32 dx = vec_x(func_L01_0045C5D8(moby)) - vu0_lane_x(moby->position);
        f32 dy = vec_y(func_L01_0045C5D8(moby)) - vu0_lane_y(moby->position);

        func_L01_0045C348(moby, spot, func_00454208(dx, dy));
        break;
    }
    case 9:
        if (enterState(moby)) {
            if (vars->f468 >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = D_00297780__pal[vars->f468];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AFA00(moby, vars->f468, 0.14000002f) != 0) {
            vars->f485 = 1;
            bot_choose_next_state(moby);
        }
        break;
    case 10: {
        Flag near;

        if (moby->mode == 5) {
            vu0_q facing;
            vu0_q offset;
            f32 dot;

            setVector(&facing, vars->carried->fC0);
            setVector(&offset, vu0_sub_xyz(moby->position, vars->carried->position));
            vu0_unit_xy(&facing);
            facing = clearZW(facing);
            vu0_unit_xy(&offset);
            offset = clearZW(offset);
            dot = dotXY(facing, offset);
            vars->goal = vars->carried->position;
            if (dot > 0.342f) {
                vu0_q side;
                vu0_q cross;

                setVector(&side, vars->carried->fD0);
                crossAt(&cross, &facing, &offset);
                vu0_unit_xy(&side);
                side = clearZW(side);
                if (vec_z(cross) < 0.0f) {
                    side = vu0_neg_xyz(side);
                }
                vars->goal = vu0_add_xyz(vars->carried->position, vu0_scale_xyz(side, vu0_const_x(0x40400000)));
            } else if (dot > -0.9f) {
                vars->goal = vu0_sub_xyz(vars->carried->position, vu0_scale_xyz(facing, vu0_const_x(0x3F800000)));
            } else {
                vu0_q behind = vu0_pack(vu0_pair_const(0xBE800000, 0), vu0_pair_const(0x3FACCCCD, 0));

                behind = vu0_turn_xyz(behind, &vars->carried->fC0);
                vars->goal = vu0_add_xyz(vars->carried->position, behind);
            }
        }
        func_00481810(moby, vars->goal, 0.14000002f);
        if (moby->mode == 5) {
            Hook *hook = func_0046DD08(0x263E, 0, 0x18);

            if (hook != 0) {
                if (hook->f0(vars->carried, moby) == 0) {
                    vars->carried = 0;
                    func_L01_005B93B8(moby, 0);
                    func_00474368(moby, 0xF, 4);
                } else {
                    hook->f8(vars->carried, moby);
                }
            }
            near.f = isAt(moby, vars->goal, 0.25f);
        } else {
            near.f = isAt(moby, vars->goal, 4.0f);
        }
        if (near.f) {
            vars->f485 = 1;
            bot_choose_next_state(moby);
        }
        break;
    }
    case 11: {
        vu0_q position;
        vu0_q goal;

        if (enterState(moby)) {
            s32 index = func_0048F600(vars->f3DC);
            s32 *route = D_00297780__pal[index];

            vars->route = route;
            path_find_best_segment(&vars->goal, &moby->position, vars->sub3A0, route, (f32)vars->route_point, 0);
        }
        position = moby->position;
        goal = vars->goal;
        func_L01_0045C348(moby, goal,
                          func_00454208(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((func_00476ED0(moby)->flags & 4)
            || lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 0.040000003f) {
            func_00474368(moby, 0xC, -1);
        } else if (func_00476ED0(moby)->flags & 0x200) {
            func_00474368(moby, 2, 2);
        }
        break;
    }
    case 12:
        if (enterState(moby)) {
            vu0_q side = sideways(vars);
            vu0_q to = vu0_sub_xyz(func_L01_0045C5D8(moby), moby->position);

            if (dotXYZ(side, to) < 0.0f) {
                side = vu0_scale_xyz(side, vu0_const_x(0xBF800000));
            }
            side = vu0_resize_xy(&side, 0.10000001f);
            func_L01_005AFE88(moby, vu0_set_z(side, vu0_const_x(0x3E23D70B)));
            func_00481900(moby, 9, func_L01_0045D4C0, 1, 0, 0, 0.0f);
        }
        break;
    case 13: {
        vu0_q position = moby->position;
        vu0_q goal = vars->goal;

        func_L01_0045C348(moby, goal,
                          func_00454208(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if (func_00476ED0(moby)->flags & 4) {
            func_00474368(moby, 0xE, -1);
        }
        break;
    }
    case 14:
        if (enterState(moby)) {
            vu0_q point;

            path_find_best_segment(&point, &moby->position, vars->sub3A0, vars->route, 0.0f, 0);
            point = vu0_sub_xyz(point, moby->position);
            point = vu0_resize_copy(point, 0.20000002f);
            point = vu0_set_z(point, vu0_const_x(0x3E99999A));
            func_L01_005AFE88(moby, point);
            func_00481900(moby, 9, func_L01_0045D4C0, 1, 0, 0, 0.0f);
        }
        break;
    case 15:
        if (enterState(moby)) {
            vars->f61D = 0;
        }
        if (vars->f618 == 1 && vars->target_cuboid != -1) {
            func_L01_0045C308(moby, moby->fF8);
        } else if (func_L01_0045D348(moby) != 0 && func_L01_0045CFA0(moby) != 0) {
            func_00474368(moby, 0xA, 5);
        } else {
            func_L01_0045AF18(moby);
            if (vars->f60E == 0) {
                if (vars->f614 == 0
                    && lengthSquaredXY(vu0_sub_xyz(func_L01_0045C5D8(moby), moby->position)) < 9.0f) {
                    func_L01_0045B680(moby, 4);
                    vars->f61E = 1;
                } else if (moby->f67 == 5 || moby->f67 == 2 || vars->f61D != 0) {
                    vu0_q from;
                    vu0_q to;

                    func_L00_005F4188(moby, &from, vars->sub280);
                    func_L00_005F4188(vars->enemy, &to, 0);
                    if (coll_test_line(&from, &to, 0, moby, 0) != 0
                        && func_L01_0056F8A0(vars->f410, moby, 0) != 0) {
                        vars->f61E = 1;
                        func_L01_0045B680(moby, vars->attack_type);
                    }
                }
            }
        }
        break;
    case 16:
        if (enterState(moby)) {
            func_L01_005B9478(moby, 2);
            vars->f60C = 0;
            vars->timer = 0x19;
        }
        if (vars->enemy != 0) {
            track(moby, vars, D_003A6BEC[0] * 0.020000001f);
        }
        if (vars->body->f50 == 0 && func_00483D30(moby) == 0) {
            func_L01_0045CB70(moby);
        }
        func_L01_0045AF18(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 0x11, -1);
            func_00481900(moby, 0xC, func_L01_0045D588, 0, 0, 0, 0.0f);
        }
        break;
    case 17:
        enterState(moby);
        if (vars->enemy != 0) {
            track(moby, vars, D_003A6BEC[0] * 0.020000001f);
        }
        if (func_00483D30(moby) == 0) {
            func_L01_0045CB70(moby);
        } else {
            func_00474368(moby, 0x10, -1);
        }
        func_L01_0045AF18(moby);
        break;
    case 18:
        if (enterState(moby)) {
            func_L01_005B9478(moby, 0);
        }
        func_L01_0045AF18(moby);
        if (func_00483D08(moby) != 3) {
            func_L01_0045D140(moby);
        }
        break;
    case 19:
        if (vars->enemy != 0) {
            track(moby, vars, 0.40000004f);
        }
        if (enterState(moby)) {
            func_00481900(moby, 6, func_L01_0045D3A8, 1, 0, 0, 0.0f);
        }
        func_L01_0045AF18(moby);
        if (func_00483D08(moby) != 6) {
            func_L01_0045D140(moby);
        }
        break;
    case 20:
        if (enterState(moby)) {
            func_00481900(moby, 6, func_L01_0045D3D0, 1, 0, 0, 0.0f);
        }
        func_L01_0045AF18(moby);
        if (func_00483D08(moby) != 6) {
            func_L01_0045D140(moby);
        }
        break;
    case 21: {
        vu0_q *matrix = (vu0_q *)(D_00222EA0__pal + (vars->target_cuboid << 7));

        if (enterState(moby)) {

            func_00481900(moby, 4, 0, 0, 0, 0, 0.0f);
            if (vars->f61C == 0) {
                f32 x = func_00472EB8(-1.0f, 1.0f);
                f32 y = func_00472EB8(-1.0f, 1.0f);

                vu0_q point = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0x3F800000));

                point = vu0_turn_xyz(point, matrix);
                vars->aim = vu0_add_xyz(matrix[3], point);
                vars->f61C = 1;
            }
            {
                f32 x = func_00472EB8(-1.0f, 1.0f);
                f32 y = func_00472EB8(-1.0f, 1.0f);

                vu0_q point = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0x3F800000));

                point = vu0_turn_xyz(point, matrix);
                vars->aimGoal = vu0_add_xyz(matrix[3], point);
            }
            vars->timer = 0;
        }
        if (func_L01_005B3880(moby) == 4 && func_00483D30(moby) == 0) {
            func_L01_0045CD68(moby);
        }
        func_L01_0045AF18(moby);
        if (vars->enemy != 0 && func_00472DF8(&vars->target, vars->target_cuboid, 0) != 0
            && func_L01_0056F8A0(vars->f410, moby, 0) != 0) {
            func_00474368(moby, 0x16, -1);
        } else if (vars->timer != 0) {
            if (++vars->timer > 0x32) {
                func_00474368(moby, 0x15, -1);
            }
        } else {
            vu0_q aim = vector_lerp(vars->aimGoal, vars->aim, 0.98800004f);
            vu0_q left;

            left = vu0_sub_xyz(vars->aimGoal, aim);
            vars->aim = aim;
            if (dotXYZ(left, left) < 0.010000001f) {
                vars->timer++;
            }
        }
        break;
    }
    case 22:
        if (vars->enemy != 0) {
            vu0_q ahead = moby->fC0;

            ahead = vu0_scale_xyz(ahead, vu0_const_x(0x40200000));
            trackAhead(moby, vars, &ahead, (D_003A6C0C[0] + 10.0f) * 0.020000001f);
        }
        if (enterState(moby)) {
            func_00481900(moby, 4, 0, 0, 0, 0, 0.0f);
            vars->timer = 0x32;
            func_004E2EF0(0xA, 0, moby);
        }
        if (func_L01_005B3880(vars->body) == 4 && func_00483D30(moby) == 0) {
            func_L01_0045CD68(moby);
        }
        func_L01_0045AF18(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 0x17, -1);
        }
        break;
    case 23:
        if (vars->enemy != 0) {
            vu0_q ahead = moby->fC0;

            ahead = vu0_scale_xyz(ahead, vu0_const_x(0x40200000));
            trackAhead(moby, vars, &ahead, (D_003A6C0C[0] + 10.0f) * 0.020000001f);
        }
        if (enterState(moby)) {
            func_L01_0045BC88(moby);
            func_00481900(moby, 5, 0, 0, 0, 0, 0.0f);
        }
        func_L01_0045AF18(moby);
        if (func_00483D08(vars->body) != 5) {
            func_L01_0045D140(moby);
        }
        break;
    case 24:
        if (vars->enemy != 0) {
            track(moby, vars, D_003A6C1C[0] * 0.020000001f);
        }
        if (enterState(moby)) {
            func_L01_005B9478(moby, 2);
            vars->timer = 0x64;
        }
        func_L01_0045C980(moby);
        func_L01_0045D738(moby);
        func_L01_0045AF18(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            func_L01_0045BE00(moby);
            func_L01_005B9478(moby, 0);
            func_L01_0045D140(moby);
        }
        break;
    case 25: {
        f32 dx, dy;

        if (enterState(moby)) {
            func_00481900(moby, 0xA, 0, 0, 0, 0, 0.0f);
        }
        dx = vec_x(func_L01_0045C5D8(moby)) - vu0_lane_x(moby->position);
        dy = vec_y(func_L01_0045C5D8(moby)) - vu0_lane_y(moby->position);
        func_L01_0045C308(moby, func_00454208(dx, dy));
        if (func_L01_005B3880(vars->body) == 0xA) {
            f32 time = func_0046C940(vars->body);

            if (time > 9.0f && time < 15.0f) {
                func_L01_0045CE10(moby);
            }
        }
        if (func_00483D08(moby) != 0xA) {
            func_L01_0045D140(moby);
        }
        break;
    }
    case 26: {
        Hook *hook = func_0046DD08(0x263E, 0, 0x18);
        s32 state;

        if (enterState(moby)) {
            vars->flags32C |= 0x800;
            if (hook != 0) {
                hook->fC(vars->carried, moby);
            }
        }
        state = func_00483D30(moby);
        if (state != 0) {
            if (state >= 3) {
                if (hook != 0) {
                    hook->f10(vars->carried, moby);
                }
                vars->carried = 0;
                func_L01_005B93B8(moby, 0);
                func_L01_0056F988(moby);
                vars->flags32C &= ~0x800;
                func_00474368(moby, 0xF, 4);
            }
        } else if (vars->carried->mode == 3) {
            if (func_00483D08(moby) != 0xD) {
                func_00481900(moby, 0xD, 0, 0, 0, 0, 0.0f);
            }
        } else {
            if (func_00483D08(moby) != 0xB) {
                func_00481900(moby, 0xB, 0, 0, 0, 0, 0.0f);
            }
        }
        func_L01_005AF6A8(moby, moby->fF8);
        break;
    }
    case 28:
        if (enterState(moby)) {
            Hook *hook = func_0046DD08(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->f4();
            }
            func_L01_0045AB50(moby, 0);
            return;
        }
        break;
    case 1:
    case 27:
        break;
    }
    func_L01_0045A860(moby, 1);
    func_L01_0045A8B0(moby);
    func_L01_00598028(moby, 32.0f, -1.0f, 0.0f);
}
