/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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

extern s32 *level_splines[];
extern u8 *level_cuboids;
extern f32 D_L01_003A6BEC[];
extern f32 D_L01_003A6C0C[];
extern f32 D_L01_003A6C1C[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern void moby_delete(void *);
extern f32 func_0046C060(void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern Anim *func_004765F0(void *);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern s32 moby_start_action(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern void moby_stop_action(void *, s32, s32);
extern u8 moby_get_action(void *);
extern u8 func_00483368(void *);
extern f32 func_00488A58(void *);
extern s32 func_0048EB48(u16);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void func_L00_005F1778(void *, void *, void *);
extern void func_L00_0061E448(Moby *, vu0_q, f32, f32);
extern void bot_init(Moby *);
extern void func_L01_004592F0(Moby *);
extern void func_L01_00459580(Moby *, s32);
extern void func_L01_004595D0(Moby *);
extern void func_L01_00459870(Moby *, s32);
extern void func_L01_00459C38(Moby *);
extern void func_L01_0045A280(Moby *);
extern void bot_choose_next_state(void *);
extern void func_L01_0045A3A0(Moby *, u32);
extern void func_L01_0045A9A8(Moby *);
extern void func_L01_0045AB20(Moby *);
extern void func_L01_0045B028(Moby *, f32);
extern void func_L01_0045B068(Moby *, vu0_q, f32);
extern vu0_q func_L01_0045B2F8(Moby *);
extern s32 func_L01_0045B400(void *);
extern void func_L01_0045B6A0(void *);
extern void func_L01_0045B890(Moby *);
extern void func_L01_0045BA88(Moby *);
extern void func_L01_0045BB30(Moby *);
extern s32 func_L01_0045BCC0(Moby *);
extern void func_L01_0045BE60(Moby *);
extern s32 func_L01_0045C038(Moby *);
extern s32 func_L01_0045C0C8(s32, s32);
extern s32 func_L01_0045C0F0(s32, s32);
extern s32 func_L01_0045C068(Moby *);
extern s32 func_L01_0045C1E0(s32, s32);
extern s32 func_L01_0045C2A8(s32, s32);
extern void func_L01_0045C458(Moby *);
extern s32 func_L01_0056CCC8(s32, void *, s32);
extern s32 func_L01_0056CDB0(Moby *);
extern void func_L01_00593D50(Moby *, f32, f32, f32);
extern s32 func_L01_005A2F40(void *, void *);
extern vu0_q func_L01_005A8868(Moby *, vu0_q, f32);
extern void func_L01_005AB318(Moby *, f32);
extern s32 func_L01_005AB670(Moby *, s32, f32);
extern void func_L01_005ABAF8(Moby *, vu0_q);
extern u8 func_L01_005AF470(void *);
extern s32 func_L01_005B4EB0(void *, s32);
extern u8 func_L01_005B4F70(Moby *, s32);
extern void path_find_best_segment(void *, void *, void *, void *, f32, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);
extern f32 func_L01_0064EEA8(f32);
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
    return func_00483368(moby) == 0;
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
    f32 step = func_L01_0064EEA8(speed);
    vu0_q aim = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, rate);

    vars->target = aim;
    vars->lastTarget = aim;
}

static inline void trackAhead(Moby *moby, Vars *vars, vu0_q *offset, f32 speed) {
    f32 rate = (f32)vars->lead_percent / 100.0f;
    f32 step = func_L01_0064EEA8(speed);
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
        moby_delete(moby);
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
    func_L01_004592F0(moby);
    switch (moby->mode) {
    case 1:
        break;
    case 2:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 0);
            if (vars->patrol_path != -1 && vars->f485 == 0) {
                moby_set_state(moby, 6, -1);
            }
        }
        if ((u8)(vars->f61F - 1) >= 0xFE && !(func_00488A58(moby) <= 0.0f)) {
            if (func_L01_005A2F40(moby, &vars->target) != 0) {
                if (vars->f468 != -1 && vars->f485 == 0) {
                    moby_set_state(moby, 9, 4);
                } else {
                    bot_choose_next_state(moby);
                }
            } else if (vars->f334 >= 0) {
                if (vars->f468 != -1 && vars->f485 == 0) {
                    moby_set_state(moby, 9, 3);
                } else if (func_L01_0045C038(moby) != 0) {
                    s32 cuboid = vars->target_cuboid;

                    if (vars->enemy != 0 && func_00472518(&vars->target, cuboid, 0) != 0
                        && func_L01_0056CCC8(vars->f410, moby, 0) != 0) {
                        moby_set_state(moby, 0x16, 4);
                    } else {
                        moby_set_state(moby, 0x15, 4);
                    }
                } else {
                    moby_set_state(moby, 8, 3);
                }
            }
        }
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 1);
            vars->timer60A = rand_int(0x78, 0xF0);
        }
        if (moby->state != 9) {
            if (func_L01_005A2F40(moby, &vars->target) != 0) {
                bot_choose_next_state(moby);
            } else if (timer_tick_short(&vars->timer60A) != 0) {
                moby_set_state(moby, 2, 2);
            }
        }
        break;
    case 4:
        if (enterMode(moby)) {
            if (vars->attack_type == -1) {
                vars->attack_type = func_L01_0045B400(moby);
            }
        }
        if (func_L01_005A2F40(moby, &vars->target) == 0 || vars->enemy == 0) {
            moby_stop_action(moby, *(u8 *)((u8 *)vars + 0x83), 1);
            moby_set_state(moby, 2, 3);
        }
        break;
    case 8:
        break;
    }
    switch (moby->state) {
    case 2:
        if (enterState(moby)) {
            vars->timer = rand_int(0x78, 0x12C);
        }
        func_L01_0045B028(moby, moby->fF8);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f614 == 0 && vars->f61A != 0 && rand_below(0xA) != 0) {
                moby_set_state(moby, 3, -1);
            } else {
                func_L01_0045A280(moby);
            }
        }
        break;
    case 3: {
        vu0_q position;
        vu0_q goal;

        if (enterState(moby)) {
            vars->goal = func_L01_005A8868(moby, vars->home, 8.0f);
        }
        position = moby->position;
        goal = vars->goal;
        func_L00_0061E448(moby, goal, 0.050000004f,
                          math_atan2(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((func_004765F0(moby)->flags & 4) || (func_004765F0(moby)->flags & 0x200)
            || (func_004765F0(moby)->flags & 0x400)) {
            if (rand_below(4) != 0) {
                moby_set_state(moby, 2, -1);
            } else {
                func_L01_0045A280(moby);
            }
        }
        break;
    }
    case 4:
        if (enterState(moby)) {
            moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        func_L01_0045B028(moby, moby->fF8);
        if (moby_get_action(moby) != 1) {
            moby_set_state(moby, 2, 2);
        }
        break;
    case 5:
        if (enterState(moby)) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        func_L01_0045B028(moby, moby->fF8);
        if (moby_get_action(moby) != 2) {
            moby_set_state(moby, 2, 2);
        }
        break;
    case 6:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->patrol_path];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AB670(moby, vars->patrol_path, 0.050000004f) != 0) {
            if (rand_below(4) == 0) {
                func_L01_0045A280(moby);
            } else {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 7:
        func_L01_00459C38(moby);
        if (moby->f67 == 5) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 8: {
        vu0_q spot = func_L01_0045B2F8(moby);
        f32 dx = vec_x(func_L01_0045B2F8(moby)) - vu0_lane_x(moby->position);
        f32 dy = vec_y(func_L01_0045B2F8(moby)) - vu0_lane_y(moby->position);

        func_L01_0045B068(moby, spot, math_atan2(dx, dy));
        break;
    }
    case 9:
        if (enterState(moby)) {
            if (vars->f468 >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->f468];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AB670(moby, vars->f468, 0.116666675f) != 0) {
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
        func_00480EC8(moby, vars->goal, 0.116666675f);
        if (moby->mode == 5) {
            Hook *hook = class_vtable_get(0x263E, 0, 0x18);

            if (hook != 0) {
                if (hook->f0(vars->carried, moby) == 0) {
                    vars->carried = 0;
                    func_L01_005B4EB0(moby, 0);
                    moby_set_state(moby, 0xF, 4);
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
            s32 index = func_0048EB48(vars->f3DC);
            s32 *route = level_splines[index];

            vars->route = route;
            path_find_best_segment(&vars->goal, &moby->position, vars->sub3A0, route, (f32)vars->route_point, 0);
        }
        position = moby->position;
        goal = vars->goal;
        func_L01_0045B068(moby, goal,
                          math_atan2(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((func_004765F0(moby)->flags & 4)
            || lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 0.040000003f) {
            moby_set_state(moby, 0xC, -1);
        } else if (func_004765F0(moby)->flags & 0x200) {
            moby_set_state(moby, 2, 2);
        }
        break;
    }
    case 12:
        if (enterState(moby)) {
            vu0_q side = sideways(vars);
            vu0_q to = vu0_sub_xyz(func_L01_0045B2F8(moby), moby->position);

            if (dotXYZ(side, to) < 0.0f) {
                side = vu0_scale_xyz(side, vu0_const_x(0xBF800000));
            }
            side = vu0_resize_xy(&side, 0.083333336f);
            func_L01_005ABAF8(moby, vu0_set_z(side, vu0_const_x(0x3E088889)));
            moby_start_action(moby, 9, func_L01_0045C1E0, 1, 0, 0, 0.0f);
        }
        break;
    case 13: {
        vu0_q position = moby->position;
        vu0_q goal = vars->goal;

        func_L01_0045B068(moby, goal,
                          math_atan2(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if (func_004765F0(moby)->flags & 4) {
            moby_set_state(moby, 0xE, -1);
        }
        break;
    }
    case 14:
        if (enterState(moby)) {
            vu0_q point;

            path_find_best_segment(&point, &moby->position, vars->sub3A0, vars->route, 0.0f, 0);
            point = vu0_sub_xyz(point, moby->position);
            point = vu0_resize_copy(point, 0.16666667f);
            point = vu0_set_z(point, vu0_const_x(0x3E800000));
            func_L01_005ABAF8(moby, point);
            moby_start_action(moby, 9, func_L01_0045C1E0, 1, 0, 0, 0.0f);
        }
        break;
    case 15:
        if (enterState(moby)) {
            vars->f61D = 0;
        }
        if (vars->f618 == 1 && vars->target_cuboid != -1) {
            func_L01_0045B028(moby, moby->fF8);
        } else if (func_L01_0045C068(moby) != 0 && func_L01_0045BCC0(moby) != 0) {
            moby_set_state(moby, 0xA, 5);
        } else {
            func_L01_00459C38(moby);
            if (vars->f60E == 0) {
                if (vars->f614 == 0
                    && lengthSquaredXY(vu0_sub_xyz(func_L01_0045B2F8(moby), moby->position)) < 9.0f) {
                    func_L01_0045A3A0(moby, 4);
                    vars->f61E = 1;
                } else if (moby->f67 == 5 || moby->f67 == 2 || vars->f61D != 0) {
                    vu0_q from;
                    vu0_q to;

                    func_L00_005F1778(moby, &from, vars->sub280);
                    func_L00_005F1778(vars->enemy, &to, 0);
                    if (coll_test_line(&from, &to, 0, moby, 0) != 0
                        && func_L01_0056CCC8(vars->f410, moby, 0) != 0) {
                        vars->f61E = 1;
                        func_L01_0045A3A0(moby, vars->attack_type);
                    }
                }
            }
        }
        break;
    case 16:
        if (enterState(moby)) {
            func_L01_005B4F70(moby, 2);
            vars->f60C = 0;
            vars->timer = 0x1E;
        }
        if (vars->enemy != 0) {
            track(moby, vars, D_L01_003A6BEC[0] * 0.016666668f);
        }
        if (vars->body->f50 == 0 && func_00483368(moby) == 0) {
            func_L01_0045B890(moby);
        }
        func_L01_00459C38(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            moby_set_state(moby, 0x11, -1);
            moby_start_action(moby, 0xC, func_L01_0045C2A8, 0, 0, 0, 0.0f);
        }
        break;
    case 17:
        enterState(moby);
        if (vars->enemy != 0) {
            track(moby, vars, D_L01_003A6BEC[0] * 0.016666668f);
        }
        if (func_00483368(moby) == 0) {
            func_L01_0045B890(moby);
        } else {
            moby_set_state(moby, 0x10, -1);
        }
        func_L01_00459C38(moby);
        break;
    case 18:
        if (enterState(moby)) {
            func_L01_005B4F70(moby, 0);
        }
        func_L01_00459C38(moby);
        if (moby_get_action(moby) != 3) {
            func_L01_0045BE60(moby);
        }
        break;
    case 19:
        if (vars->enemy != 0) {
            track(moby, vars, 0.33333334f);
        }
        if (enterState(moby)) {
            moby_start_action(moby, 6, func_L01_0045C0C8, 1, 0, 0, 0.0f);
        }
        func_L01_00459C38(moby);
        if (moby_get_action(moby) != 6) {
            func_L01_0045BE60(moby);
        }
        break;
    case 20:
        if (enterState(moby)) {
            moby_start_action(moby, 6, func_L01_0045C0F0, 1, 0, 0, 0.0f);
        }
        func_L01_00459C38(moby);
        if (moby_get_action(moby) != 6) {
            func_L01_0045BE60(moby);
        }
        break;
    case 21: {
        vu0_q *matrix = (vu0_q *)(level_cuboids + (vars->target_cuboid << 7));

        if (enterState(moby)) {

            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
            if (vars->f61C == 0) {
                f32 x = rand_range(-1.0f, 1.0f);
                f32 y = rand_range(-1.0f, 1.0f);

                vu0_q point = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0x3F800000));

                point = vu0_turn_xyz(point, matrix);
                vars->aim = vu0_add_xyz(matrix[3], point);
                vars->f61C = 1;
            }
            {
                f32 x = rand_range(-1.0f, 1.0f);
                f32 y = rand_range(-1.0f, 1.0f);

                vu0_q point = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0x3F800000));

                point = vu0_turn_xyz(point, matrix);
                vars->aimGoal = vu0_add_xyz(matrix[3], point);
            }
            vars->timer = 0;
        }
        if (func_L01_005AF470(moby) == 4 && func_00483368(moby) == 0) {
            func_L01_0045BA88(moby);
        }
        func_L01_00459C38(moby);
        if (vars->enemy != 0 && func_00472518(&vars->target, vars->target_cuboid, 0) != 0
            && func_L01_0056CCC8(vars->f410, moby, 0) != 0) {
            moby_set_state(moby, 0x16, -1);
        } else if (vars->timer != 0) {
            if (++vars->timer >= 0x3D) {
                moby_set_state(moby, 0x15, -1);
            }
        } else {
            vu0_q aim = vector_lerp(vars->aimGoal, vars->aim, 0.99f);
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
            trackAhead(moby, vars, &ahead, (D_L01_003A6C0C[0] + 10.0f) * 0.016666668f);
        }
        if (enterState(moby)) {
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
            vars->timer = 0x3C;
            sound_play_moby(0xA, 0, moby);
        }
        if (func_L01_005AF470(vars->body) == 4 && func_00483368(moby) == 0) {
            func_L01_0045BA88(moby);
        }
        func_L01_00459C38(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            moby_set_state(moby, 0x17, -1);
        }
        break;
    case 23:
        if (vars->enemy != 0) {
            vu0_q ahead = moby->fC0;

            ahead = vu0_scale_xyz(ahead, vu0_const_x(0x40200000));
            trackAhead(moby, vars, &ahead, (D_L01_003A6C0C[0] + 10.0f) * 0.016666668f);
        }
        if (enterState(moby)) {
            func_L01_0045A9A8(moby);
            moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
        }
        func_L01_00459C38(moby);
        if (moby_get_action(vars->body) != 5) {
            func_L01_0045BE60(moby);
        }
        break;
    case 24:
        if (vars->enemy != 0) {
            track(moby, vars, D_L01_003A6C1C[0] * 0.016666668f);
        }
        if (enterState(moby)) {
            func_L01_005B4F70(moby, 2);
            vars->timer = 0x78;
        }
        func_L01_0045B6A0(moby);
        func_L01_0045C458(moby);
        func_L01_00459C38(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            func_L01_0045AB20(moby);
            func_L01_005B4F70(moby, 0);
            func_L01_0045BE60(moby);
        }
        break;
    case 25: {
        f32 dx, dy;

        if (enterState(moby)) {
            moby_start_action(moby, 0xA, 0, 0, 0, 0, 0.0f);
        }
        dx = vec_x(func_L01_0045B2F8(moby)) - vu0_lane_x(moby->position);
        dy = vec_y(func_L01_0045B2F8(moby)) - vu0_lane_y(moby->position);
        func_L01_0045B028(moby, math_atan2(dx, dy));
        if (func_L01_005AF470(vars->body) == 0xA) {
            f32 time = func_0046C060(vars->body);

            if (time > 9.0f && time < 15.0f) {
                func_L01_0045BB30(moby);
            }
        }
        if (moby_get_action(moby) != 0xA) {
            func_L01_0045BE60(moby);
        }
        break;
    }
    case 26: {
        Hook *hook = class_vtable_get(0x263E, 0, 0x18);
        s32 state;

        if (enterState(moby)) {
            vars->flags32C |= 0x800;
            if (hook != 0) {
                hook->fC(vars->carried, moby);
            }
        }
        state = func_00483368(moby);
        if (state != 0) {
            if (state >= 3) {
                if (hook != 0) {
                    hook->f10(vars->carried, moby);
                }
                vars->carried = 0;
                func_L01_005B4EB0(moby, 0);
                func_L01_0056CDB0(moby);
                vars->flags32C &= ~0x800;
                moby_set_state(moby, 0xF, 4);
            }
        } else if (vars->carried->mode == 3) {
            if (moby_get_action(moby) != 0xD) {
                moby_start_action(moby, 0xD, 0, 0, 0, 0, 0.0f);
            }
        } else {
            if (moby_get_action(moby) != 0xB) {
                moby_start_action(moby, 0xB, 0, 0, 0, 0, 0.0f);
            }
        }
        func_L01_005AB318(moby, moby->fF8);
        break;
    }
    case 28:
        if (enterState(moby)) {
            Hook *hook = class_vtable_get(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->f4();
            }
            func_L01_00459870(moby, 0);
            return;
        }
        break;
    case 1:
    case 27:
        break;
    }
    func_L01_00459580(moby, 1);
    func_L01_004595D0(moby);
    func_L01_00593D50(moby, 32.0f, -1.0f, 0.0f);
}
