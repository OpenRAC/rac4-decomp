/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x10A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    void (*f0)(Moby *);
    void (*f4)();
} Hook;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[0x10];
    s32 f334;
    u8 pad338[0x3A0 - 0x338];
    vu0_q jump_target;
    u8 pad3B0[0x2C];
    u16 jump_route_id;
    u8 pad3DE[0x45C - 0x3DE];
    s32 patrol_path;
    u8 pad460[8];
    s32 entry_path;
    u8 pad46C[0x485 - 0x46C];
    u8 entry_path_done;
    u8 pad486[0xA];
    vu0_q home;
    vu0_q goal;
    u8 pad4B0[0x40];
    s32 *route;
    s16 f4F4;
    s16 timer;
    s16 lost_target_timer;
    u8 pad4FA[8];
    u8 f502;
    u8 f503;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x48];
    u8 mode;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered_flags;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    u8 padE0[0x18];
    f32 fF8;
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

extern s32 *level_splines[];

extern s32 timer_tick_short(s16 *);
extern f32 func_00454208(f32, f32);
extern f32 func_0046C940(void *);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Anim *func_00476ED0(void *);
extern s32 func_00481888(void *);
extern s32 func_00481900(Moby *, s32, void (*)(s32, s32), s32, s32, s32, f32);
extern s32 func_00481A48(Moby *, s32, s32);
extern s32 func_00483D08(void *);
extern s32 func_00483D30(void *);
extern f32 func_00489510(void *);
extern s32 func_L01_005C1050(u16);
extern void func_L00_005668B0(Moby *, f32);
extern void func_L00_00621580(Moby *, vu0_q, f32, f32);
extern void func_L01_00469BA0(Moby *);
extern void func_L01_00469E20(Moby *);
extern void func_L01_00469F48(Moby *, s32);
extern void func_L01_00469F98(Moby *);
extern void func_L01_0046A0A8(Moby *, s32);
extern void func_L01_0046A2F0(Moby *, vu0_q, f32);
extern void func_L01_0046A340(Moby *);
extern void func_L01_0046A638(Moby *);
extern vu0_q func_L01_0046A700(Moby *);
extern void func_L01_0046A720(Moby *);
extern void func_L01_0046A798(Moby *);
extern void func_L01_0046A9D0(Moby *);
extern void func_L01_0046ADF0(s32, s32);
extern void func_L01_0046AE68(s32, s32);
extern void func_L01_0046AEE0(s32, s32);
extern void func_L01_0046ABB8(s32, s32);
extern s32 func_L01_005A72B8(void *, void *);
extern vu0_q func_L01_005ACBE0(Moby *, vu0_q, f32);
extern s32 func_L01_005AFA00(Moby *, s32, f32);
extern void moby_motion_move(Moby *, vu0_q, f32);
extern void func_L01_005AFE88(Moby *, vu0_q);
extern void func_L01_005B04F8(Moby *, vu0_q, f32);
extern u8 func_L01_005B3880(void *);
extern void func_L01_005B9478(Moby *, s32);
extern void path_find_best_segment(void *, void *, void *, void *, f32, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);

static inline s32 enterMode(Moby *moby) {
    if (!(moby->entered_flags & 2)) {
        moby->entered_flags |= 2;
        return 1;
    }
    return 0;
}

static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered_flags ^ 1) & 1;

    if (first != 0) {
        moby->entered_flags |= 1;
        return 1;
    }
    return 0;
}

static inline vu0_q clearZW(vu0_q v) {
    vu0_q zero = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0));

    __asm__("vmove.zw %0, %1" : "+j"(v) : "j"(zero));
    return v;
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static inline f32 distanceSquaredXY(Moby *moby, vu0_q point) {
    return lengthSquaredXY(vu0_sub_xyz(moby->position, point));
}

static inline void face(Moby *moby, vu0_q goal) {
    vu0_q position = moby->position;

    func_L01_0046A2F0(moby, goal,
                      func_00454208(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
}

/* Runs the bot: its mode, then its state, then the shared bookkeeping. */
void func_L01_004688C8(Moby *moby) {
    Vars *vars;

    if (moby->mode == 0 && moby->state == 0) {
        func_L01_00469BA0(moby);
    }
    func_L01_00469E20(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 1:
        break;
    case 2:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 0);
            if (vars->patrol_path != -1 && vars->entry_path_done == 0) {
                func_00474368(moby, 6, -1);
            }
        }
        if (func_L01_005A72B8(moby, &vars->target) != 0) {
            if (vars->entry_path != -1 && vars->entry_path_done == 0) {
                func_00474368(moby, 9, 4);
            } else {
                func_L01_0046A340(moby);
            }
        } else if (vars->f334 >= 0) {
            if (vars->entry_path != -1 && vars->entry_path_done == 0) {
                func_00474368(moby, 9, 3);
            } else {
                func_00474368(moby, 8, 3);
            }
        }
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 1);
            vars->lost_target_timer = func_00472E70(0x64, 0xC8);
        }
        if (moby->state != 9) {
            if (func_L01_005A72B8(moby, &vars->target) != 0) {
                func_L01_0046A340(moby);
            } else if (timer_tick_short(&vars->lost_target_timer) != 0) {
                func_00474368(moby, 2, 2);
            }
        }
        break;
    case 4:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 1);
        }
        if (func_L01_005A72B8(moby, &vars->target) == 0 || vars->enemy == 0) {
            func_00474368(moby, 2, 3);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    switch (moby->state) {
    case 2:
        if (enterState(moby)) {
            vars->timer = func_00472E70(0x64, 0xFA);
        }
        func_L00_005668B0(moby, moby->fF8);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f503 != 0 && func_00472E40(0xA) != 0) {
                func_00474368(moby, 3, -1);
            } else {
                func_L01_0046A9D0(moby);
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
        func_L00_00621580(moby, goal, 0.20000002f,
                          func_00454208(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((func_00476ED0(moby)->flags & 4) || (func_00476ED0(moby)->flags & 0x200)
            || (func_00476ED0(moby)->flags & 0x400)) {
            if (func_00472E40(4) != 0) {
                func_00474368(moby, 2, -1);
            } else {
                func_L01_0046A9D0(moby);
            }
        }
        break;
    }
    case 4:
        if (enterState(moby)) {
            func_00481900(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        func_L00_005668B0(moby, moby->fF8);
        if (func_00483D08(moby) != 1) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 5:
        if (enterState(moby)) {
            func_00481900(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        func_L00_005668B0(moby, moby->fF8);
        if (func_00483D08(moby) != 2) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 6:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->patrol_path];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (!(follow->point < (path[0] >> 1))) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AFA00(moby, vars->patrol_path, 0.20000002f) != 0) {
            if (func_00472E40(4) == 0) {
                func_L01_0046A9D0(moby);
            } else {
                func_00474368(moby, 6, -1);
            }
        }
        break;
    case 7:
        func_L00_005668B0(moby, moby->fF8);
        break;
    case 8: {
        vu0_q spot = func_L01_0046A700(moby);
        f32 dx = vec_x(func_L01_0046A700(moby)) - vu0_lane_x(moby->position);
        f32 ty = vec_y(func_L01_0046A700(moby));

        func_L01_0046A2F0(moby, spot, func_00454208(dx, ty - vu0_lane_y(moby->position)));
        break;
    }
    case 9:
        if (enterState(moby)) {
            if (vars->entry_path >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->entry_path];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AFA00(moby, vars->entry_path, 0.20000002f) != 0) {
            vars->entry_path_done = 1;
            func_L01_0046A340(moby);
        }
        break;
    case 10:
        face(moby, vars->goal);
        if (distanceSquaredXY(moby, vars->goal) < 4.0f) {
            vars->entry_path_done = 1;
            func_L01_0046A340(moby);
        }
        break;
    case 11: {
        if (enterState(moby)) {
            s32 index = func_L01_005C1050(vars->jump_route_id);
            s32 *route = level_splines[index];

            vars->route = route;
            path_find_best_segment(&vars->goal, &moby->position, &vars->jump_target, route, (f32)vars->f4F4, 0);
        }
        face(moby, vars->goal);
        if ((func_00476ED0(moby)->flags & 4)
            || distanceSquaredXY(moby, vars->goal) < 4.0f) {
            func_00474368(moby, 0xC, -1);
        } else if (func_00476ED0(moby)->flags & 0x200) {
            func_00474368(moby, 2, 2);
        }
        break;
    }
    case 12:
        if (enterState(moby)) {
            vu0_q to = vu0_sub_xyz(vars->goal, moby->position);

            to = vu0_resize_xy(&to, 0.10000001f);
            to = vu0_set_z(to, vu0_const_x(0x3E23D70B));
            func_L01_005AFE88(moby, to);
            func_00481900(moby, 0xD, func_L01_0046AEE0, 0, 0, 0, 0.0f);
        }
        break;
    case 13:
        face(moby, vars->goal);
        if (func_00476ED0(moby)->flags & 4) {
            func_00474368(moby, 0xE, -1);
        }
        break;
    case 14:
        if (enterState(moby)) {
            vu0_q point;
            vu0_q dir;
            f32 height;
            f32 z;
            vu0_q position;

            position = moby->position;
            dir = clearZW(vu0_sub_xyz(vars->jump_target, position));
            path_find_best_segment(&point, &moby->position, &vars->jump_target, vars->route, 0.0f, 0);
            height = (vu0_lane_z(point) + 1.0f) - vu0_load_f((f32 *)&moby->position + 2);
            {
                vu0_q push = vu0_resize_xy(&dir, 1.7f);
                point = vu0_add_xyz(point, push);
            }
            z = collision_ground_height(point, 0, 0, 1.0f, 32.0f);
            point = vu0_set_z(point, vu0_float_x(z));
            vars->goal = point;
            func_L01_005B04F8(moby, point, height);
            func_00481900(moby, 0xD, func_L01_0046AEE0, 0, 0, 0, 0.0f);
        }
        break;
    case 15: {
        vu0_q target = func_L01_0046A700(moby);
        vu0_q position = moby->position;

        func_L01_0046A2F0(moby, target,
                          func_00454208(vec_x(target) - vec_x(position), vec_y(target) - vec_y(position)));
        if (distanceSquaredXY(moby, target) < 4.0f) {
            func_00481900(moby, 0xA, func_L01_0046ABB8, 0, 0, 1, 0.0f);
            func_00474368(moby, 0x10, -1);
        }
        break;
    }
    case 16:
        if (enterState(moby)) {
            vars->f502 = 0;
        }
        func_L00_005668B0(moby, moby->fF8);
        if (func_L01_005B3880(moby) == 0xA) {
            f32 d = func_0046C940(moby);

            if (d >= 7.0f && d <= 10.0f) {
                func_L01_0046A720(moby);
            }
        }
        break;
    case 17:
        if (enterState(moby)) {
            vars->f502 = 0;
        }
        func_L00_005668B0(moby, moby->fF8);
        if (func_L01_005B3880(moby) == 6) {
            f32 d = func_0046C940(moby);

            if ((d >= 9.0f && d <= 11.0f) || (d >= 20.0f && d <= 22.0f)) {
                func_L01_0046A720(moby);
            }
        }
        break;
    case 18: {
        s32 fired;

        if (enterState(moby)) {
            vars->f502 = 0;
        }
        fired = 0;
        if (func_L01_005B3880(moby) == 9) {
            f32 d = func_0046C940(moby);

            if (d >= 16.0f && d <= 20.0f) {
                func_L01_0046A798(moby);
            }
            if (d >= 13.0f && d <= 21.0f) {
                vu0_q v;

                fired = 1;
                v = moby->fC0;
                moby_motion_move(moby, vu0_scale_xyz(v, vu0_float_x(func_00489510(moby) * 0.20000002f)), moby->fF8);
            } else {
                func_00481888(moby);
            }
        }
        if (!fired) {
            func_L00_005668B0(moby, moby->fF8);
        }
        break;
    }
    case 19:
        if (enterState(moby)) {
            func_00481900(moby, 7, func_L01_0046ADF0, 0, 0, 0, 0.0f);
        }
        {
            f32 dx = vec_x(func_L01_0046A700(moby)) - vu0_lane_x(moby->position);
            f32 ty = vec_y(func_L01_0046A700(moby));

            func_L00_005668B0(moby, func_00454208(dx, ty - vu0_lane_y(moby->position)));
        }
        break;
    case 20:
        if (enterState(moby)) {
            vars->timer = 0x32;
        }
        func_L00_005668B0(moby, moby->fF8);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00481A48(moby, 8, 0);
            func_L01_0046A638(moby);
        }
        break;
    case 21:
        if (enterState(moby)) {
            func_00481900(moby, 4, func_L01_0046AE68, 0, 0, 0, 0.0f);
        }
        if (func_L01_005B3880(moby) == 4) {
            f32 d = func_0046C940(moby);

            if (d >= 6.5f && d <= 18.0f) {
                moby_motion_move(moby, vu0_resize_xy(&moby->fD0, func_00489510(moby) * 0.10000001f), moby->fF8);
            } else {
                func_00481888(moby);
            }
        }
        break;
    case 22:
        if (enterState(moby)) {
            func_00481900(moby, 3, func_L01_0046AE68, 0, 0, 0, 0.0f);
        }
        if (func_L01_005B3880(moby) == 3) {
            f32 d = func_0046C940(moby);

            if (d >= 6.5f && d <= 20.5f) {
                moby_motion_move(moby, vu0_resize_xy(&moby->fD0, func_00489510(moby) * -0.10000001f), moby->fF8);
            } else {
                func_00481888(moby);
            }
        }
        break;
    case 23:
        if (enterState(moby)) {
            func_00481900(moby, 5, func_L01_0046AE68, 0, 0, 0, 0.0f);
        }
        if (func_L01_005B3880(moby) == 5) {
            f32 d = func_0046C940(moby);

            if (d >= 7.0f && d <= 20.0f) {
                moby_motion_move(moby, vu0_resize_xy(&moby->fC0, func_00489510(moby) * -0.10000001f), moby->fF8);
            } else {
                func_00481888(moby);
            }
        }
        break;
    case 24:
        func_L00_005668B0(moby, moby->fF8);
        if (func_00483D08(moby) != 0xB) {
            func_L01_0046A638(moby);
        }
        break;
    case 25:
        if (func_00483D30(moby) == 0) {
            func_L01_0046A340(moby);
        }
        break;
    case 26:
        if (enterState(moby)) {
            Hook *hook = func_0046DD08(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->f4();
            }
            func_L01_0046A0A8(moby, 0);
            return;
        }
        break;
    case 1:
    case 27:
        break;
    }
    func_L01_00469F48(moby, 1);
    func_L01_00469F98(moby);
}
