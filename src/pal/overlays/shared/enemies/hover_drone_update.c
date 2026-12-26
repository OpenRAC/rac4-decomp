/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
} DronePath;

typedef struct {
    u8 pad0[0x10A];
    u8 path_point;
    u8 path_last;
    DronePath *path;
} DronePathFollower;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} DroneMobyClass;

typedef struct {
    s32 f0;
    s32 flags;
} DroneMotionFlags;

typedef struct {
    f32 min_distance;
    f32 max_distance;
} DroneAttackRange;

typedef struct {
    u8 pad0[0x50];
    DronePathFollower path_follower;
} DronePathVars;

typedef struct {
    u8 pad0[0x83];
    u8 action_handle;
    u8 pad84[0xBC - 0x84];
    s32 fBC;
    u8 padC0[0x310 - 0xC0];
    vu0_q aim_point;
    void *target;
    u8 pad324[0x468 - 0x324];
    s32 move_path;
    u8 pad46C[0x485 - 0x46C];
    u8 path_done;
    u8 pad486[0x590 - 0x486];
    vu0_q home;
    vu0_q goal;
    u8 pad5B0[0x10];
    vu0_q look_point;
    u8 pad5D0[0x10];
    s16 timer;
    s16 mode_timer;
    s16 f5E4;
    s16 f5E6;
    u8 pad5E8[2];
    s16 attack;
    f32 f5EC;
    u8 pad5F0[8];
    f32 range_scale;
    f32 size;
    u8 pad600[0x12];
    u8 f612;
} DroneVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 state;
    u8 pad21[3];
    DroneMobyClass *moby_class;
    u8 pad28[0x68 - 0x28];
    u8 f68;
    u8 mode;
    u8 pad6A[0x98 - 0x6A];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    DroneVars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
    u8 padF0[8];
    f32 yaw;
} HoverDroneMoby;

typedef struct {
    u8 f;
} Flag;
typedef s32 (*Callback)(void *, s32);

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 moby_compute_anim_time(void *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(void *, u8, s32);
extern DroneMotionFlags *moby_get_motion_vars_pal(void *);
extern s32 moby_mover_hold_position(void *);
extern s32 moby_start_action_pal(void *, s32, Callback, s32, s32, f32, s32);
extern s32 moby_stop_action(void *, s32, s32);
extern u8 moby_get_action_pal(void *);
extern u8 moby_get_jump_state_pal(void *);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern s32 func_L00_00621580__pal(void *, vu0_q, f32, f32);
extern void hover_drone_init(void *);
extern void hover_drone_update_damage(void *);
extern void hover_drone_reset_if_destroyed(void *, s32);
extern void hover_drone_post_update(void *);
extern void hover_drone_die(void *, s32);
extern void hover_drone_start_default(void *);
extern void hover_drone_turn_joints_toward(void *, vu0_q);
extern s32 hover_drone_pick_attack(void *);
extern void hover_drone_start_attack(void *, s64);
extern void hover_drone_set_rise_height(void *, f32);
extern s32 hover_drone_move_to(void *, vu0_q, f32);
extern vu0_q hover_drone_get_point_behind(void *);
extern void func_L01_004B91E0(void *);
extern s32 hover_drone_pick_reposition(void *);
extern void hover_drone_start_reposition(void *, s32);
extern void hover_drone_set_reposition_point(void *);
extern void hover_drone_beam_update(void *, f32);
extern void moby_damage_around_first_joint(void *);
extern void moby_joint_get_scaled_position(void *, s32, vu0_q *);
extern s32 func_L01_005A72B8(void *, void *);
extern vu0_q vector_random_offset_near_target(void *, vu0_q, f32);
extern s32 moby_mover_turn_to_yaw(void *, f32);
extern s32 moby_follow_spline_by_index(void *, s32, f32);
extern void moby_launch_forward(void *, f32, f32);
extern u8 func_L01_005B3880(void *);
extern void func_L01_005B9478(void *, s32);
extern u8 path_find_nearest_point(vu0_q, DronePath *, s32);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(void *, void *, vu0_q, f32, f32);
extern vu0_q projectile_lead_target_capped(void *, void *, vu0_q, f32, f32, s32);
extern void matrix_normalize_rows_shared(vu0_q *);

extern s32 hover_drone_landing_action_callback(void *, s32);
extern s32 hover_drone_takeoff_action_callback(void *, s32);
extern s32 hover_drone_handle_event(void *, s32);
extern s32 hover_drone_shot_anim_callback(void *, s32);
extern s32 hover_drone_attack_end_callback(void *, s32);
extern s32 hover_drone_jump_anim_callback(void *, s32);

extern DroneAttackRange D_L01_003AAD98[];
extern DronePath *level_splines[];
extern s32 D_00223220[2];

static __inline__ s32 first_frame(HoverDroneMoby *o) {
    if ((o->entered ^ 1) & 1) {
        o->entered |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 first_check(HoverDroneMoby *o) {
    if (!(o->entered & 2)) {
        o->entered |= 2;
        return 1;
    }
    return 0;
}

/* Squared distance of two points in the xy plane. */
static __inline__ f32 dist2_xy(vu0_q b, vu0_q a) {
    vu0_q saved[1];
    vu0_q d;

    __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "0"(a), "j"(b));

    d = vu0_mul(d, d);
    d = vu0_sum_xy(d);
    saved[0] = d;
    return vec_x(d);
}

/* Dot product of two vectors. */
static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = d;
    return vec_x(d);
}

/* Heading from a to b. */
static __inline__ f32 heading(vu0_q a, vu0_q b) {
    return math_atan2_pal(vec_x(b) - vec_x(a), vec_y(b) - vec_y(a));
}

/* Heading of a as seen from b. */
static __inline__ f32 heading_of(vu0_q a, vu0_q b) {
    return math_atan2_pal(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* Heading from the object's muzzle to its aim point. */
static __inline__ f32 heading_to_aim(HoverDroneMoby *o, DroneVars *s) {
    f32 x, y;

    x = vu0_lane_x(s->aim_point);
    x -= vec_x(hover_drone_get_point_behind(o));
    y = vu0_lane_y(s->aim_point);
    y -= vec_y(hover_drone_get_point_behind(o));
    return math_atan2_pal(x, y);
}

/* Turn a vector into the object's own basis. */
static __inline__ vu0_q to_basis(HoverDroneMoby *o, vu0_q *p) {
    vu0_q m[3];

    m[0] = o->fC0;
    m[1] = o->fD0;
    m[2] = o->fE0;
    matrix_normalize_rows_shared(m);
    return vu0_turn_xyz(*p, m);
}

/* Turn a vector into the object's own basis and return the squared xy distance from the object to its aim point. */
static __inline__ f32 to_basis_range(HoverDroneMoby *o, DroneVars *s, vu0_q *p) {
    vu0_q m[3];
    vu0_q saved[1];
    vu0_q d;

    m[0] = o->fC0;
    m[1] = o->fD0;
    m[2] = o->fE0;
    matrix_normalize_rows_shared(m);
    *p = vu0_turn_xyz(*p, m);
    __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "0"(o->f10), "j"(s->aim_point));
    d = vu0_mul(d, d);
    d = vu0_sum_xy(d);
    saved[0] = d;
    return vec_x(d);
}

/* Move the aim point towards the target, faster when the object is close to it. */
#define AIM(o, s) \
    if (s->target) { \
        vu0_q v; \
        f32 speed = 0.0f; \
        f32 scale; \
        func_L01_0058BE08(o, 0, &v); \
        v = to_basis(o, &v); \
        if (dist2_xy(s->aim_point, o->f10) < s->size * s->size * 49.0f) speed = 100.0f; \
        scale = func_L01_00653FD8(0.8000001f); \
        s->aim_point = func_L01_006547B0(o, s->target, v, scale, speed, 3); \
    }

#define AIM_RANGE(o, s) \
    if (s->target) { \
        vu0_q v; \
        f32 speed = 0.0f; \
        f32 scale; \
        func_L01_0058BE08(o, 0, &v); \
        if (to_basis_range(o, s, &v) < s->size * s->size * 49.0f) speed = 100.0f; \
        scale = func_L01_00653FD8(0.8000001f); \
        s->aim_point = func_L01_006547B0(o, s->target, v, scale, speed, 3); \
    }

static __inline__ void set_path(DronePathFollower *p, DronePath *path, vu0_q *pos) {
    p->path = path;
    p->path_point = path_find_nearest_point(*pos, path, 1);
    p->path_last = path->count - 1;
}

/* Shorten the xy part of a vector to a length. */
static __inline__ vu0_q resize_xy(vu0_q v, f32 length) {
    vu0_q r, sum, scale;
    vu0_q saved[1];
    s32 bits;

    scale = vu0_move_x(length);
    r = vu0_copy(v);
    sum = vu0_mul(r, r);
    sum = vu0_sum_xy(sum);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        r = v;
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(r));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}


/* Updates a hovering gunner drone: its mode picks the behavior from the target it finds, and its
   state moves it, aims, fires its attacks and plays the matching actions. */
void hover_drone_update(HoverDroneMoby *moby)
{
    DroneVars *vars;

    if (!moby->mode && !moby->state) hover_drone_init(moby);
    hover_drone_update_damage(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 2:
        if (func_L01_005A72B8(moby, &vars->aim_point) && vars->target && dist2_xy(vars->aim_point, vars->home) > 49.0f)
            func_00474368(moby, 5, 4);
        break;
    case 3:
        if (first_check(moby)) vars->mode_timer = rand_int_pal(100, 200);
        if (func_L01_005A72B8(moby, &vars->aim_point) && vars->target) {
            func_00474368(moby, 6, 4);
        } else if (timer_tick_short(&vars->mode_timer)) {
            func_00474368(moby, 3, 2);
        }
        break;
    case 4:
        if (!func_L01_005A72B8(moby, &vars->aim_point) || !vars->target) {
            if (vars->action_handle) {
                vars->fBC = 0;
                moby_stop_action(moby, vars->action_handle, 0);
            }
            func_00474368(moby, 4, 3);
        }
        break;
    case 6:
        if (func_L01_005A72B8(moby, &vars->aim_point) && vars->target) {
            if (!vars->path_done && vars->move_path != -1)
                func_00474368(moby, 0x15, 8);
            else
                func_00474368(moby, 0x17, 8);
        }
        break;
    case 7:
        if (first_check(moby)) {
            moby_start_action_pal(moby, 9, 0, 0, 0, 0.0f, 0);
            vars->mode_timer = rand_int_pal(100, 200);
        }
        if (func_L01_005A72B8(moby, &vars->aim_point) && vars->target) {
            func_00474368(moby, 0x17, 8);
        } else if (timer_tick_short(&vars->mode_timer)) {
            func_00474368(moby, 0x12, 6);
        }
        break;
    case 8:
        if (!func_L01_005A72B8(moby, &vars->aim_point) || !vars->target) {
            if (vars->action_handle) {
                vars->fBC = 0;
                moby_stop_action(moby, vars->action_handle, 0);
            }
            func_00474368(moby, 0x16, 7);
        }
        break;
    case 5:
    case 9:
    case 10:
        break;
    }

    switch (moby->state) {
    case 2:
    case 4:
    case 14:
    case 37:
        break;
    case 3:
        if (first_frame(moby)) {
            moby_start_action_pal(moby, 2, hover_drone_landing_action_callback, 1, 0, 0.0f, 0);
            vars->f5EC = 1.0f;
        }
        if (vars->f5EC > 0.0f) {
            vars->f5EC -= 0.036000002f;
            if (vars->f5EC <= 0.0f) vars->f5EC = 0.0f;
            hover_drone_set_rise_height(moby, vars->f5EC);
        }
        break;
    case 5:
        if (first_frame(moby)) {
            moby_start_action_pal(moby, 1, hover_drone_takeoff_action_callback, 1, 0, 0.0f, 0);
            moby->f98 = moby->moby_class->f10;
            vars->f5EC = 0.0f;
        }
        if (vars->f5EC < 1.0f) {
            vars->f5EC += 0.012f;
            if (vars->f5EC >= 1.0f) vars->f5EC = 1.0f;
            hover_drone_set_rise_height(moby, vars->f5EC);
        }
        break;
    case 6: {
        f32 h;
        Flag ok;

        if (first_frame(moby)) {
            f32 angle;
            vu0_q offset;
            f32 length;

            if (vars->attack == -1) vars->attack = hover_drone_pick_attack(moby);
            length = rand_range_pal(D_L01_003AAD98[vars->attack].min_distance, D_L01_003AAD98[vars->attack].max_distance);
            angle = heading_of(vars->home, vars->aim_point);
            angle = angle_add_pal(angle, rand_range_pal(-0.7853982f, 0.7853982f));
            offset = vector_level_from_angle(D_00223220, length * vars->range_scale, angle);
            vars->goal = vu0_add_xyz(vars->home, offset);
        }
        if (vars->attack == -1 || vars->attack == 3)
            h = heading_of(vars->home, vars->goal);
        else
            h = heading_to_aim(moby, vars);
        ok.f = 0;
        if (hover_drone_move_to(moby, vars->goal, h)) ok.f = vars->f5E4 == 0;
        if (ok.f) hover_drone_start_attack(moby, vars->attack);
        break;
    }
    case 7:
        AIM(moby, vars)
        if (first_frame(moby)) moby_start_action_pal(moby, 4, hover_drone_handle_event, 0, 0, 0.0f, 0);
        hover_drone_move_to(moby, vars->goal,
            heading_to_aim(moby, vars));
        break;
    case 8:
        AIM_RANGE(moby, vars)
        if (first_frame(moby)) vars->timer = 25;
        hover_drone_move_to(moby, vars->goal,
            heading_to_aim(moby, vars));
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 9, -1);
        break;
    case 9: {
        vu0_q pos;

        AIM_RANGE(moby, vars)
        if (first_frame(moby)) {
            vars->f5E6 = 3;
            moby_start_action_pal(moby, 5, hover_drone_shot_anim_callback, 0, 0, 0.0f, 0);
            func_L01_005B9478(moby, 1);
        }
        pos = hover_drone_get_point_behind(moby);
        hover_drone_move_to(moby, pos, heading(pos, vars->aim_point));
        break;
    }
    case 10: {
        vu0_q pos = hover_drone_get_point_behind(moby);

        hover_drone_move_to(moby, pos, heading(pos, vars->aim_point));
        if (first_frame(moby)) moby_start_action_pal(moby, 10, hover_drone_attack_end_callback, 0, 0, 0.0f, 0);
        break;
    }
    case 11: {
        vu0_q pos;

        if (first_frame(moby)) hover_drone_set_reposition_point(moby);
        pos = hover_drone_get_point_behind(moby);
        hover_drone_move_to(moby, pos, heading(pos, vars->look_point));
        hover_drone_beam_update(moby, 1.0f - vars->timer / 25.0f);
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 12, -1);
        break;
    }
    case 12: {
        vu0_q pos;

        if (first_frame(moby)) {
            moby_start_action_pal(moby, 12, 0, 0, 0, 0.0f, 0);
            vars->f5EC = 0.0f;
            vars->timer = 250;
        }
        pos = hover_drone_get_point_behind(moby);
        hover_drone_move_to(moby, pos, heading(pos, vars->look_point));
        hover_drone_beam_update(moby, 1.0f);
        if (timer_tick_short(&vars->timer) || dot_xyz(vu0_sub_xyz(vars->aim_point, moby->f10), moby->fC0) < 0.0f)
            func_00474368(moby, 13, -1);
        break;
    }
    case 13:
        if (first_frame(moby)) moby_start_action_pal(moby, 14, 0, 0, 0, 0.0f, 0);
        if (moby_get_action_pal(moby) != 14) hover_drone_start_default(moby);
        break;
    case 15:
        if (first_frame(moby)) {
            moby_start_action_pal(moby, 7, hover_drone_jump_anim_callback, 1, 0, 4.5f, 0);
            moby_launch_forward(moby, 0.16000001f, 0.24000001f);
            func_L01_004B91E0(moby);
        }
        break;
    case 16:
        if (first_check(moby)) {
            vars->f5E4 = 0;
            vars->attack = -1;
        }
        if (!moby_get_jump_state_pal(moby)) func_00474368(moby, 6, 4);
        hover_drone_move_to(moby, hover_drone_get_point_behind(moby), moby->yaw);
        break;
    case 17:
        if (first_frame(moby)) {
            hover_drone_die(moby, 0);
            return;
        }
        break;
    case 18:
        if (first_frame(moby)) vars->timer = rand_int_pal(100, 250);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 0x13, -1);
        break;
    case 19:
        if (first_frame(moby)) vars->goal = vector_random_offset_near_target(moby, vars->home, 8.0f);
        func_L00_00621580__pal(moby, vars->goal, 0.120000005f, heading(moby->f10, vars->goal));
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200) || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            if (rand_below_pal(4))
                func_00474368(moby, 0x12, -1);
            else
                func_00474368(moby, 0x14, -1);
        }
        break;
    case 20:
        if (first_frame(moby)) moby_start_action_pal(moby, 8, 0, 0, 0, 0.0f, 0);
        if (moby_get_action_pal(moby) != 8) func_00474368(moby, 0x12, -1);
    case 21:
        if (first_frame(moby)) {
            if (vars->move_path >= 0) set_path(&((DronePathVars *)vars)->path_follower, level_splines[vars->move_path], &moby->f10);
        }
        if (moby_follow_spline_by_index(moby, vars->move_path, 0.20000002f) || dist2_xy(vars->aim_point, moby->f10) < 36.0f) {
            vars->path_done = 1;
            func_00474368(moby, 0x17, 8);
        }
        break;
    case 22:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        break;
    case 23:
        if (first_frame(moby)) vars->f612 = hover_drone_pick_reposition(moby);
        moby_mover_turn_to_yaw(moby, heading_of(vars->aim_point, moby->f10));
        if (!vars->f5E4) hover_drone_start_reposition(moby, vars->f612);
        break;
    case 24:
        if (first_frame(moby)) {
            vu0_q offset;
            f32 length = rand_range_pal(0.0f, 5.0f) + 20.0f;
            f32 angle = heading_of(moby->f10, vars->aim_point);

            angle = angle_add_pal(angle, rand_range_pal(-0.7853982f, 0.7853982f));
            offset = vector_level_from_angle(D_00223220, length, angle);
            vars->goal = vu0_add_xyz(vars->aim_point, offset);
        }
        func_L00_00621580__pal(moby, vars->goal, 0.120000005f, heading(moby->f10, vars->aim_point));
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)) func_00474368(moby, 0x19, -1);
        break;
    case 25:
        if (vars->target) {
            vu0_q v;
            f32 scale;

            moby_joint_get_scaled_position(moby, 0, &v);
            v = to_basis(moby, &v);
            scale = difficulty_scale_value(0.8000001f);
            vars->aim_point = projectile_lead_target(moby, vars->target, v, scale, 0.0f);
        }
        if (first_frame(moby)) moby_start_action_pal(moby, 4, hover_drone_handle_event, 0, 0, 0.0f, 0);
        hover_drone_turn_joints_toward(moby, vars->aim_point);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        break;
    case 26:
        AIM_RANGE(moby, vars)
        if (first_frame(moby)) vars->timer = 25;
        hover_drone_turn_joints_toward(moby, vars->aim_point);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        if (timer_tick_short(&vars->timer)) {
            func_00474368(moby, 0x1B, -1);
        } else if (dist2_xy(vars->aim_point, moby->f10) < 36.0f) {
            func_00474368(moby, 0x22, -1);
        }
        break;
    case 27:
        AIM_RANGE(moby, vars)
        if (first_frame(moby)) {
            vars->f5E6 = 3;
            func_L01_005B9478(moby, 0);
            moby_start_action_pal(moby, 5, hover_drone_shot_anim_callback, 0, 0, 0.0f, 0);
        }
        hover_drone_turn_joints_toward(moby, vars->aim_point);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        break;
    case 28:
        if (first_frame(moby)) {
            vu0_q offset;
            f32 length = rand_range_pal(0.0f, 3.0f) + 15.0f;
            f32 angle = heading_of(moby->f10, vars->aim_point);

            angle = angle_add_pal(angle, rand_range_pal(-0.5235988f, 0.5235988f));
            offset = vector_level_from_angle(D_00223220, length, angle);
            vars->goal = vu0_add_xyz(vars->aim_point, offset);
        }
        func_L00_00621580__pal(moby, vars->goal, 0.120000005f, heading(moby->f10, vars->aim_point));
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)) func_00474368(moby, 0x1D, -1);
        break;
    case 29:
        hover_drone_turn_joints_toward(moby, vars->aim_point);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        if (first_frame(moby)) moby_start_action_pal(moby, 10, hover_drone_attack_end_callback, 0, 0, 0.0f, 0);
        break;
    case 30:
        if (first_frame(moby)) hover_drone_set_reposition_point(moby);
        hover_drone_turn_joints_toward(moby, vars->look_point);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        hover_drone_beam_update(moby, 1.0f - vars->timer / 25.0f);
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 0x1F, -1);
        break;
    case 31:
        if (first_frame(moby)) {
            moby_start_action_pal(moby, 12, 0, 0, 0, 0.0f, 0);
            if (moby->f68 != 0x20) {
                vars->f5EC = 0.0f;
                vars->timer = 250;
            }
        }
        moby_mover_turn_to_yaw(moby, moby->yaw);
        hover_drone_turn_joints_toward(moby, vars->look_point);
        hover_drone_beam_update(moby, 1.0f);
        if (timer_tick_short(&vars->timer)) {
            func_00474368(moby, 0x21, -1);
        } else {
            vu0_q pos = moby->f10;
            Flag ok;

            ok.f = 0;
            if (dist2_xy(vars->aim_point, pos) < 64.0f || angle_distance(moby->yaw, heading(pos, vars->aim_point)) > 1.0471976f) ok.f = 1;
            if (ok.f) func_00474368(moby, 0x20, -1);
        }
        break;
    case 32: {
        vu0_q pos;
        vu0_q dest;

        if (first_frame(moby)) moby_start_action_pal(moby, 13, 0, 0, 0, 0.0f, 0);
        pos = vars->aim_point;
        dest = pos;
        dest = vu0_add_xyz(dest, resize_xy(vu0_sub_xyz(moby->f10, pos), 15.0f));
        func_L00_00621580__pal(moby, dest, 0.20000002f, heading_of(pos, moby->f10));
        hover_drone_turn_joints_toward(moby, vars->look_point);
        hover_drone_beam_update(moby, 1.0f);
        if (timer_tick_short(&vars->timer)) {
            func_00474368(moby, 0x21, -1);
        } else {
            Flag ok;

            ok.f = 0;
            pos = moby->f10;
            if (dist2_xy(vars->aim_point, pos) > 144.0f && angle_distance(moby->yaw, heading(pos, vars->aim_point)) < 0.5235988f) ok.f = 1;
            if (ok.f) {
                func_00474368(moby, 0x1F, -1);
            } else if (dist2_xy(vars->aim_point, moby->f10) < 36.0f) {
                func_00474368(moby, 0x22, -1);
            }
        }
        break;
    }
    case 33:
        if (first_frame(moby)) moby_start_action_pal(moby, 14, 0, 0, 0, 0.0f, 0);
        if (moby_get_action_pal(moby) != 14) hover_drone_start_default(moby);
        break;
    case 34:
        if (first_frame(moby)) moby_start_action_pal(moby, 15, 0, 0, 0, 0.0f, 0);
        if (func_L01_005B3880(moby) == 15) {
            f32 frame = moby_compute_anim_time(moby);

            if (frame >= 16.0f && frame <= 20.0f) moby_damage_around_first_joint(moby);
        }
        moby_mover_turn_to_yaw(moby, moby->yaw);
        if (moby_get_action_pal(moby) != 15) hover_drone_start_default(moby);
        break;
    case 35:
        if (first_check(moby)) vars->f5E4 = 0;
        if (!moby_get_jump_state_pal(moby)) func_00474368(moby, 0x12, 6);
        moby_mover_hold_position(moby);
        break;
    case 36:
        if (first_frame(moby)) hover_drone_die(moby, 0);
        break;
    }
    hover_drone_reset_if_destroyed(moby, 1);
    hover_drone_post_update(moby);
}
