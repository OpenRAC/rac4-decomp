/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xBC - 0x20];
    s16 cls;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x25CC];
    s32 hero_state;
    u8 pad25D0[4];
} PlayerPad;

typedef struct {
    u8 pad00[0x2EC];
    Moby *f2EC;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;
} Player;

typedef struct {
    s32 flags;
    s32 state;
    u16 f08;
    u8 pad0A[2];
    s32 changed;
    f32 step_up_height;
    f32 max_drop_height;
    s32 blocked_ground_mask;
    u8 pad1C[4];
    s16 stuck_frames;
    s16 path_fail_count;
    f32 gravity;
    f32 max_slope;
    u8 pad2C[0x32 - 0x2C];
    u8 jump_state;
    u8 pad33[0x40 - 0x33];
    void *f40;
    s32 f44;
    u8 pad48[0x50 - 0x48];
    s32 f50;
    void *platform_moby;
    s32 f58;
    u8 pad5C[0x70 - 0x5C];
    s32 f70;
    u8 pad74[4];
    f32 f78;
    f32 fall_speed;
    u8 pad80[0x90 - 0x80];
    f32 arrival_distance;
    f32 slowdown_near_distance;
    f32 full_speed_distance;
    f32 approach_speed;
    f32 walk_max_speed;
    f32 sidestep_speed;
    f32 backward_speed;
    f32 flight_max_speed;
    f32 max_acceleration;
    u8 padB4[4];
    f32 wanted_speed;
    f32 current_speed;
    f32 fC0;
    f32 turn_braking;
    f32 max_turn_speed;
    f32 landing_speed;
    f32 move_yaw;
    f32 facing_yaw;
    f32 move_yaw_speed;
    f32 facing_yaw_speed;
    f32 ground_slope;
    f32 ground_height;
    s32 ground_material;
    u8 padEC[4];
    s32 grounded_frames;
    s32 airborne_frames;
    u8 padF8[0x104 - 0xF8];
    f32 speed_scale;
    u8 pad108[0x114 - 0x108];
    f32 target_yaw;
    u8 pad118[8];
    vu0_q velocity;
    vu0_q stuck_check_position;
    vu0_q ground_normal;
    u8 pad150[0x10];
    vu0_q target_position;
    u8 pad170[0x20];
    vu0_q nav_goal_position;
} Mover;

typedef struct {
    vu0_q pos;
} Path;

typedef struct {
    vu0_q q;
} Vec;

extern s32 game_frame_count;
extern Player *hero_list[];
extern vu0_q coll_hit_normal;

extern Mover *moby_get_motion_vars_pal(void *);
extern Path *moby_get_nav_path(void *);
extern u8 func_00489290(s32, s32);
extern void platform_move_pose(void *, void *, vu0_q, void *, vu0_q *, void *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 lerp_float_pal(f32 a, f32 b, f32 t);
extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, s32 mode, f32 step, f32 accel, f32 max_speed);
extern void nav_point_locate_pal(u8 *, u8 *);
extern void nav_path_set_start_point(u8 *, u8 *);
extern s32 nav_path_update(Path *, vu0_q *, vu0_q *);
extern void *func_0045D890(void *);
extern void target_list_collect(s32 *, void *, s32, s32, vu0_q *, s32, s32, f32);
extern void steering_compute_step(vu0_q *, vu0_q *, vu0_q *, void *, s32, f32, f32, s32, s32);
extern s32 moby_get_boundary_area(void *, void *);
extern s32 area_contains_point(vu0_q, s32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern s32 moby_motion_collide(void *, void *, s32);
extern void moby_motion_find_ground(void *, void *, vu0_q *, f32);

static __inline__ f32 len3sq(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 len2sq(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 len3(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]), saved);
    return vu0_read_x(root);
}

static __inline__ f32 len2(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A vector scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize_down(vu0_q v, f32 length) {
    vu0_q r, product, sum, scale;
    vu0_q saved[2];
    s32 bits;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum));
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    sum = vu0_sum_scheduled_xyz(product, sum);
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, %0x, %1x" : : "j"(scale), "j"(sum));
    if (bits) {
        __asm__("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=&j"(r) : "j"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

static __inline__ vu0_q dot_saved(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

static __inline__ s32 far2(vu0_q a, vu0_q b) {
    s32 far = 0;

    if (fabs_asm(vec_x(a) - vec_x(b)) < 0.5f && fabs_asm(vec_y(a) - vec_y(b)) < 0.5f) {
    } else {
        far = 1;
    }
    return far;
}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

static __inline__ vu0_q root3(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_square(v);
    v = vu0_sum_acc(v, vu0_ones(), acc);
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(saved[0]) : "j"(v));
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(v));
    saved[1] = v;
    return v;
}

static __inline__ void clear(s32 *n) {
    *n = 0;
}

static __inline__ f32 yaw(vu0_q v) {
    return math_atan2_pal(vec_x(v), vec_y(v));
}

/* Moves a walking or flying moby toward a target for one frame: path following, turning, speed,
   gravity and ground checks. Mode 0 walks on the ground; nonzero moves in three dimensions.
   Returns 1 when it ran, 0 when the moby has no mover or is not due. */
s32 moby_mover_update(Moby *moby, vu0_q target, s32 mode, f32 speed, f32 angle) {
    vu0_q delta;
    vu0_q goal;
    s32 count;
    vu0_q next;
    Vec probe;
    s32 hit;
    s32 too_high;
    Mover *mover;
    Path *path;
    f32 old_speed;
    f32 oldDC;
    f32 oldD8;
    f32 old_wanted_speed;
    f32 heading;
    f32 max_speed;
    f32 heading_error;
    f32 target_distance;
    f32 goal_distance;
    s32 i;
    s32 stuck;
    s32 leaves_area;
    s32 dir;
    s32 block;
    s32 low;
    s32 below_ground;
    s32 area_index;

    mover = moby_get_motion_vars_pal(moby);
    if (mover == 0) {
        return 0;
    }
    if (mover->jump_state != 0) {
        return 0;
    }
    if (!(mover->f70 < game_frame_count)) {
        return 0;
    }
    if (mover->state & 0x100000) {
        return 0;
    }
    if (mover->state & 0x100) {
        return 0;
    }
    old_speed = mover->current_speed;
    oldDC = mover->facing_yaw_speed;
    oldD8 = mover->move_yaw_speed;
    old_wanted_speed = mover->wanted_speed;

    if (mode != 0) {
        func_00489290((s32)moby, 0);
    } else if (mover->platform_moby != 0) {
        platform_move_pose(moby, mover->platform_moby, moby->pos, &moby->fF0, &moby->pos, &moby->fF0);
    }

    if (mover->flags & 0x10000) {
        Player *p;

        for (i = 0, p = hero_list[0]; i < 10; p = hero_list[++i]) {
            Moby *o;

            if (p != 0 && p->state == 0x37 && (o = p->f2EC) != 0 && o->cls == 0x2075) {
                vu0_q center = *(vu0_q *)&o->pos;

                if (len3sq(vu0_sub_xyz(target, center)) < 9.0f) {
                    target = vu0_add_xyz(center, vu0_resize_copy(vu0_sub_xyz(moby->pos, center), 3.0f));
                }
            }
        }
    }

    {
    s32 buf[32];

    mover->target_position = target;
    mover->target_yaw = angle;
    path = moby_get_nav_path(moby);
    if ((mover->flags & 8) && path != 0) {
        if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
            vu0_q *leaves_area = &mover->nav_goal_position;

            if (64.0f < len3sq(vu0_sub_xyz(*leaves_area, target))) {
                nav_point_locate_pal((u8 *)leaves_area, (u8 *)&target);
            } else {
                nav_path_set_start_point((u8 *)leaves_area, (u8 *)&target);
            }
        }
        if ((game_frame_count & 1) == (((s32)moby >> 8) & 1)) {
            if (nav_path_update(path, &moby->pos, &mover->nav_goal_position) == 2) {
                if ((mover->path_fail_count += 2) >= 8) {
                    mover->state |= 0x400;
                }
            } else {
                mover->path_fail_count = 0;
                mover->state &= ~0x400;
            }
        }
        if (mover->path_fail_count == 0) {
            vu0_q off = vu0_sub_xyz(path->pos, target);

            if (len2sq(off) < 4.0f) {
                goal = target;
            } else {
                goal = path->pos;
            }
            if (angle_distance(angle, math_atan2_pal(vec_x(target) - vec_x(moby->pos), vec_y(target) - vec_y(moby->pos))) < 0.0174532925f) {
                angle = math_atan2_pal(vec_x(goal) - vec_x(moby->pos), vec_y(goal) - vec_y(moby->pos));
            }
        } else {
            goal = target;
        }
        if (mover->flags & 0x80000) {
            vu0_q z = vu0_float_x(vu0_lane_z(target));

            __asm__("vminix.z %0, %0, %1x" : "+j"(goal) : "j"(z));
        }
    } else {
        goal = target;
    }

    if (mover->flags & 0x10) {
        void **r = (void **)func_0045D890(moby);

        if (mover->f40 != 0) {
            steering_compute_step(&delta, &goal, &moby->pos, mover->f40, mover->f44, 0.0f, 2.0f, mover->f58, mode);
        } else if (r != 0 && *r != 0) {
            steering_compute_step(&delta, &goal, &moby->pos, (u8 *)*r + 0x10, *(s32 *)((u8 *)*r + 0xC), 0.0f, 2.0f, mover->f58, mode);
        } else {
            clear(&count);
            target_list_collect(&count, buf, 0x20, mover->f08, &moby->pos, 0, 0, 16.0f);
            steering_compute_step(&delta, &goal, &moby->pos, buf, count, 0.0f, 2.0f, mover->f58, mode);
        }
    } else {
        delta = vu0_sub_xyz(goal, moby->pos);
        if (mode == 0) {
            delta = vu0_set_z(delta, vu0_const_x(0));
        }
    }

    }
    heading = angle;
    max_speed = speed;
    if (mode == 0) {
        max_speed = mover->walk_max_speed;
        if (((0.0f < mover->wanted_speed || (mover->state & 8)) && !(mover->state & 4)) || 0.0f < mover->current_speed) {
            if (0.0f < mover->current_speed) {
                heading = yaw(mover->velocity);
            } else {
                heading = yaw(delta);
            }
        } else if (0.0f < __builtin_fabsf(mover->move_yaw_speed) || 0.34906584f < angle_distance(mover->move_yaw, angle)) {
            heading = angle;
        } else {
            heading = mover->move_yaw;
        }
        heading_error = angle_distance(heading, angle);
        if (1.2217305f < heading_error && heading_error < 2.3561945f && (mover->state & 2)) {
            if (angle_sub_pal(heading, angle) < 0.0f) {
                heading = angle_add_pal(heading, 1.5707964f);
            } else {
                heading = angle_sub_pal(heading, 1.5707964f);
            }
            max_speed = mover->sidestep_speed;
        }
        if (2.3561945f <= heading_error && (mover->state & 1)) {
            heading = angle_add_pal(heading, 3.1415927f);
            max_speed = mover->backward_speed;
        }
    }

    if (moby->cls != 0x242C && moby->cls != 0x24B7) {
        f32 turn = angle_distance(mover->move_yaw, heading);

        if ((mover->flags & 0x100) || mode != 0 || turn < 0.08726646f) {
            mover->state &= ~8;
        } else if (1.5707964f < turn) {
            mover->state |= 8;
        }
    }

    if (mode != 0) {
        goal_distance = len3(vu0_sub_xyz(moby->pos, goal));
    } else {
        goal_distance = len2(vu0_sub_xyz(moby->pos, goal));
    }
    if (mode != 0) {
        target_distance = len3(vu0_sub_xyz(moby->pos, target));
    } else {
        target_distance = len2(vu0_sub_xyz(moby->pos, target));
    }
    if (target_distance < mover->arrival_distance) {
        mover->state = (mover->state & ~8) | 4;
    } else {
        mover->state &= ~4;
    }
    if (goal_distance < mover->arrival_distance) {
        mover->wanted_speed = 0.0f;
    } else if (mover->state & 8) {
        mover->wanted_speed = 0.0f;
        mover->state &= ~4;
    } else if (mover->full_speed_distance <= goal_distance) {
        mover->wanted_speed = mode ? mover->flight_max_speed : mover->walk_max_speed;
    } else if (mover->slowdown_near_distance <= goal_distance) {
        f32 t = (goal_distance - mover->slowdown_near_distance) / (mover->full_speed_distance - mover->slowdown_near_distance);

        mover->wanted_speed = lerp_float_pal(mover->approach_speed, mode ? mover->flight_max_speed : mover->walk_max_speed, t);
    } else if (mover->arrival_distance <= goal_distance) {
        mover->wanted_speed = mover->approach_speed;
    }
    {
        f32 t = mover->wanted_speed > speed ? speed : mover->wanted_speed;

        t = t > max_speed ? max_speed : t;
        mover->wanted_speed = t;
        if (0.0f < t) {
            mover->state &= ~4;
        }
    }

    if (moby->cls != 0x242C && moby->cls != 0x24B7) {
        f32 opposite = angle_add_pal(3.1415927f, mover->facing_yaw);
        f32 a = angle_sub_pal(mover->move_yaw, opposite);
        f32 b = angle_sub_pal(heading, opposite);

        dir = 0;
        if (a * b < 0.0f) {
            dir = 1;
            if (0.0f < angle_sub_pal(mover->move_yaw, mover->facing_yaw)) {
                dir = -1;
            }
        }
        if (fabs_asm(angle_approach_accel_pal(&mover->move_yaw, heading, &mover->move_yaw_speed, dir, mover->fC0, mover->turn_braking, mover->max_turn_speed * mover->speed_scale)) < 0.0174532925f && mover->move_yaw_speed < mover->turn_braking) {
            mover->move_yaw = heading;
            mover->move_yaw_speed = 0.0f;
        }
        if (fabs_asm(angle_approach_accel_pal(&mover->facing_yaw, angle, &mover->facing_yaw_speed, 0, mover->fC0, mover->turn_braking, mover->max_turn_speed * mover->speed_scale)) < 0.0174532925f && mover->facing_yaw_speed < mover->turn_braking) {
            mover->facing_yaw = angle;
            mover->facing_yaw_speed = 0.0f;
        }
    }

    if (mover->grounded_frames != 0 || mode != 0) {
        vu0_q accel;
        vu0_q clamped;
        f32 len = len3(delta);

        if (0.0f < len) {
            f32 k = mover->wanted_speed * mover->speed_scale / len;

            delta = vu0_scale_xyz(delta, vu0_float_x(k));
        }
        accel = vu0_copy(vu0_sub_xyz(delta, mover->velocity));
        clamped = vu0_copy(accel);
        len = len3(clamped);
        if (mover->max_acceleration < len) {
            f32 k = mover->max_acceleration / len;

            clamped = vu0_scale_xyz(vu0_copy(accel), vu0_float_x(k));
        }
        if (mode == 0 && mover->ground_slope > mover->max_slope) {
            vu0_q n;
            vu0_q down = vu0_pack(vu0_xy_zero(), vu0_zw_const(0xBF800000));
            f32 nz;

            {
                vu0_q *unit = &n;

                n = mover->ground_normal;
                vu0_normalize(unit);
            }
            nz = vec_z(n);
            nz = nz * nz;
            down = vu0_sub_xyz(down, vu0_scale_xyz(n, dot_saved(down, n)));
            {
                f32 g = mover->gravity * 0.00040000002f;
                f32 t = mover->fall_speed - g * (1.0f - nz);

                mover->fall_speed = t < mover->walk_max_speed ? mover->walk_max_speed : t;
            }
            clamped = vu0_add_xyz(clamped, resize_down(down, mover->fall_speed));
        }
        mover->velocity = vu0_add_xyz(mover->velocity, clamped);
        mover->current_speed = len3(mover->velocity);
        if (mode == 0 && mover->ground_slope <= mover->max_slope && mover->walk_max_speed < mover->current_speed) {
            f32 ratio = mover->walk_max_speed / mover->current_speed;

            mover->current_speed = mover->walk_max_speed;
            mover->velocity = vu0_scale_xyz(mover->velocity, vu0_float_x(ratio));
        }
    } else {
        mover->fall_speed = mover->fall_speed + mover->gravity * 0.00040000002f;
        mover->velocity = vu0_set_z(mover->velocity, vu0_float_x(-mover->fall_speed));
        {
            vu0_store_x(&mover->current_speed, root3(mover->velocity));
        }
    }

    stuck = 0;
    if (!(mover->flags & 0x400)) {
        f32 half = mover->current_speed * 0.5f;

        if (moby_motion_collide(moby, mover, 0) != 0 && mover->current_speed < half) {
            stuck = 1;
        }
    }

    if (!(mover->flags & 0x800)) {
        if (0.0f < mover->current_speed || mover->platform_moby != 0 || mover->f50 != 0 || mover->grounded_frames < 4) {
            {
                vu0_q step = *(vu0_q *)&mover->velocity;

                probe.q = vu0_add_xyz(moby->pos, step);
            }
            {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&mover->velocity, mover->f78 * 0.5f);

                next = vu0_add_xyz(moby->pos, step);
            }
            moby_motion_find_ground(moby, mover, &next, 0.0f);
            hit = 0;
            if (mode == 0 && mover->grounded_frames != 0 && !(mover->flags & 0x80) && mover->ground_material >= 0) {
                hit = (mover->blocked_ground_mask >> mover->ground_material) & 1;
            }
            too_high = 0;
            {
                if (mode == 0 && mover->grounded_frames != 0 && (mover->flags & 2) && mover->ground_height < vec_z(moby->pos) - mover->max_drop_height) {
                    too_high = 1;
                }
                low = 0;
                if (mode == 0 && mover->grounded_frames != 0 && (mover->flags & 2) && mover->ground_slope > mover->max_slope && mover->ground_height < vec_z(moby->pos)) {
                    low = 1;
                }
                block = low;
                below_ground = vu0_lane_z(moby->pos) + mover->step_up_height < mover->ground_height;
                area_index = moby_get_boundary_area(moby, mover);
                leaves_area = 0;
                if (area_index != -1 && area_contains_point(moby->pos, area_index) != 0) {
                    leaves_area = area_contains_point(probe.q, area_index) == 0;
                }
            }
            if (low) {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&mover->velocity, mover->f78);
                vu0_q p = vu0_add_xyz(moby->pos, step);
                f32 ground = collision_ground_height(p, 0, moby, mover->step_up_height + 0.1f, 32.0f);
                s32 flag = 0;

                if (((f32 *)&moby->pos)[2] + mover->step_up_height < ground) {
                    flag = 1;
                } else if (ground < ((f32 *)&moby->pos)[2] - mover->max_drop_height) {
                    flag = 1;
                } else {
                    if (mover->max_slope < math_atan2_pal(vec_z(coll_hit_normal), len2(coll_hit_normal))) {
                        flag = 1;
                    }
                }
                block = flag;
            }
            if (hit != 0 || too_high != 0 || below_ground != 0 || block != 0 || leaves_area != 0) {
                mover->current_speed = 0.0f;
                mover->velocity = (vu0_q)0;
                stuck = 1;
                moby_motion_find_ground(moby, mover, &moby->pos, mover->current_speed);
            } else {
                moby->pos = probe.q;
                moby_motion_find_ground(moby, mover, &probe.q, 0.0f);
            }
        }
    } else {
        {
            vu0_q step = *(vu0_q *)&mover->velocity;

            moby->pos = vu0_add_xyz(moby->pos, step);
        }
    }

    {
        f32 lift = 0.05f;
        u8 landed;

        if (mode != 0) {
            lift = 0.0f;
        }
        landed = less(mover->ground_height + lift, vec_z(moby->pos));
        if (landed) {
            mover->grounded_frames = 0;
            mover->landing_speed = 0.0f;
            mover->airborne_frames++;
        } else {
            moby->pos = vu0_set_z(moby->pos, vu0_float_x(mover->ground_height));
            mover->airborne_frames = 0;
            if (++mover->grounded_frames == 1) {
                mover->landing_speed = mover->fall_speed;
            } else {
                mover->landing_speed = 0.0f;
            }
            if (mover->ground_slope < mover->max_slope) {
                mover->fall_speed = 0.0f;
            }
        }
    }

    if (mode == 0 && !(mover->state & 0xC)) {
        if ((u8)far2(mover->stuck_check_position, moby->pos)) {
            mover->stuck_check_position = moby->pos;
            mover->stuck_check_position = vu0_set_w(mover->stuck_check_position, vu0_w_bits(0x3F800000));
        } else if ((u8)far2(goal, moby->pos)) {
            vu0_q q = vu0_add_w(mover->stuck_check_position, vu0_const_x(0xBCD88755));

            mover->stuck_check_position = q;
            if (vec_w(q) <= 0.0f) {
                stuck = 1;
            }
        }
    }

    if (stuck) {
        if (++mover->stuck_frames >= 8) {
            mover->state |= 0x200;
        }
    } else {
        mover->stuck_frames = 0;
        mover->state &= ~0x200;
    }
    if (mover->grounded_frames == 1) {
        mover->state |= 0x800;
    }
    if (mover->current_speed != old_speed || mover->facing_yaw_speed != oldDC || mover->move_yaw_speed != oldD8 || mover->wanted_speed != old_wanted_speed || mover->grounded_frames == 1 || mover->airborne_frames == 1) {
        mover->changed = 1;
    }
    mover->state |= 0x100000;
    return 1;
}
