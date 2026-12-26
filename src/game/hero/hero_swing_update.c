/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    f32 max_speed;
    u8 pad10[0x34 - 0x10];
    s32 f34;
} SwingRope;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    SwingRope *rope;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Target;

typedef struct {
    u8 pad00[0x54];
    u8 anim_id;
} Moby;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    f32 rotation[4];
    f32 fC0[4];
    u8 pad00D0[0x130 - 0xD0];
    vu0_q velocity;
    u8 pad0140[0x150 - 0x140];
    vu0_q f150;
    u8 pad0160[0x2CC - 0x160];
    f32 height_above_ground;
    u8 pad02D0[0x2FE - 0x2D0];
    s16 airborne_frames;
    u8 pad0300[0x370 - 0x300];
    s32 state_frames;
    u8 pad0374[0x640 - 0x374];
    f32 anim_speed;
    u8 pad0644[0x648 - 0x644];
    s32 anim_flags;
    u8 pad064C[0x17A0 - 0x64C];
    f32 target_yaw;
    u8 pad17A4[0x1ED4 - 0x17A4];
    Target *swing_target;
    u8 pad1ED8[0x1EDC - 0x1ED8];
    s16 is_swinging;
    f32 rope_rest_length;
    f32 rope_length;
    f32 rope_length_velocity;
    f32 swing_yaw;
    f32 swing_gravity;
    f32 f1EF4;
    f32 f1EF8;
    s16 f1EFC;
    s16 is_first_pull;
    u8 pad1F00[0x1F04 - 0x1F00];
    f32 f1F04;
    f32 f1F08;
    f32 f1F0C;
    u8 pad1F10[0x25C4 - 0x1F10];
    f32 time_scale;
    u8 pad25C8[0x2E08 - 0x25C8];
    f32 stick_amount;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Moby *moby;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void hero_read_stick_movement(Hero *, s32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_set_anim(Hero *, s32, s32, f32, s32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_point_height(Hero *, vu0_q *);

/* Builds a vector from x, y and z, with w zero. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Writes the transpose of the four row matrix at in to out. */
static __inline__ void swap_rows(vu0_q *out, vu0_q *in) {
    vu0_q a, b, c, d;

    a = vu0_low_pair(in[1], in[0]);
    b = vu0_low_pair(in[3], in[2]);
    c = vu0_high_pair(in[1], in[0]);
    d = vu0_high_pair(in[3], in[2]);
    out[0] = vu0_lower_pair(b, a);
    out[1] = vu0_upper_pair(b, a);
    out[2] = vu0_lower_pair(d, c);
    out[3] = vu0_upper_pair(d, c);
}
/* Builds the three axis rows of the rotation given by the three Euler angles at angle, in
   radians. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Copies three matrix rows and sets the fourth to the unit w axis. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

/* Returns v with its z raised to at least the x of the second argument. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Returns v transformed by the matrix m. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Sets the x, y and z of direction to the horizontal vector of the given length at the given
   angle. */
static __inline__ void flat_direction(vu0_q *direction, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *direction = vu0_set_xyz(*direction, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

/* Returns rate times factor times step. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* Returns the length of v in the xy plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the length of the x, y and z of v. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Returns whether the hero is within 1.57 rope lengths of the target in the xy plane, or more
   than 1.5 above the ground. */
static __inline__ s32 is_loose(Hero *hero) {
    s32 loose = 0;

    if (length_xy(vu0_sub_xyz(hero->position, hero->swing_target->position)) < hero->rope_rest_length * 1.57f || 1.5f < hero->height_above_ground) {
        loose = 1;
    }
    return (u8)loose;
}

/* Returns whether the vertical motion changed from falling to rising, or the flag at 0x1EFC is
   set. */
static __inline__ s32 has_turned(Hero *hero, f32 rise) {
    s32 turned = 0;

    if ((rise < 0.0f && 0.0f < ((f32 *)&hero->velocity)[2]) || hero->f1EFC != 0) {
        turned = 1;
    }
    return (u8)turned;
}

/* State handler of the hero swinging from a target: turns and tilts him towards it, lets the stick pump the swing, keeps him on
   the rope's length, which springs towards its set value, and ends the first pull when the arc turns. push and at are read
   before they are set, as on the disc: only their w is left. */
void hero_swing_update(Hero *hero) {
    f32 tilt[4];
    f32 rise, heading, length, change, limit;
    s32 below;
    vu0_q way, at, rope, offset, raw;

    if (hero->anim_flags & 2) {
        if (hero->moby->anim_id == 0x1F) {
            hero_set_anim(hero, 0x20, 10, 12.0f, 0);
            hero->anim_speed = 0.3f;
        }
    }
    rise = vu0_lane_z(hero->velocity);
    if (hero->swing_target != 0 && hero->swing_target->rope != 0) {
        if (hero->swing_target->rope->f34 != 0) {
            heading = hero->swing_target->yaw;
            if (90.0f < angle_distance(heading, hero->rotation[2])) {
                heading = angle_add(heading, 3.1415927f);
            }
            angle_spring_step(&hero->swing_yaw, &hero->f1EF8, heading, paced(hero_motion_rate_scale.value, 0.02f, hero->time_scale),
                          paced(hero_motion_rate_scale.value, 0.3f, hero->time_scale), 0.0f, 0);
        }
        hero->target_yaw = hero->swing_yaw;
        hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.02f, hero->time_scale), paced(hero_motion_rate_scale.value, 0.3f, hero->time_scale),
                      paced(seconds_per_frame.value, 4.712389f, hero->time_scale));
        rope = vu0_sub_xyz(hero->swing_target->position, hero->position);
        way = rope;
        vu0_normalize(&way);
        {
            f32 angle[4];
            vu0_q m[4];
            vu0_q inverse[4];

            rope = max_z(way, vu0_const_x(0x3E6B851F));
            qzero_r(angle);
            angle[2] = hero->rotation[2];
            euler_basis(m, angle);
            vu0_store_axis(&m[3]);
            copy_rows(inverse, m);
            swap_rows(inverse, inverse);

            rope = turned(rope, inverse);
            tilt[0] = -math_atan2(sqrt_asm(vec_x(rope) * vec_x(rope) + vec_z(rope) * vec_z(rope)), vec_y(rope));
            tilt[1] = math_atan2(vec_z(rope), vec_x(rope));
        }
        angle_spring_step(&hero->rotation[1], &hero->fC0[1], tilt[1], paced(hero_motion_rate_scale.value, 0.04f, hero->time_scale),
                      paced(hero_motion_rate_scale.value, 0.2f, hero->time_scale), paced(seconds_per_frame.value, 9.599311f, hero->time_scale), 0);
        angle_spring_step(&hero->rotation[0], &hero->fC0[0], tilt[0], paced(hero_motion_rate_scale.value, 0.04f, hero->time_scale),
                      paced(hero_motion_rate_scale.value, 0.2f, hero->time_scale), paced(seconds_per_frame.value, 9.599311f, hero->time_scale), 0);
        below = vu0_lane_z(hero->position) < ((f32 *)&hero->swing_target->position)[2];
        if (hero->is_swinging != 0) {
            if (below != 0 && hero->state_frames > 0x28 && 0.25f < hero->stick_amount) {
                vu0_q push;

                {
                    f32 pace, top;

                    hero_read_stick_movement(hero, 0, 1.0f);
                    pace = paced(seconds_per_frame.value, 0.21f, hero->time_scale) * hero->stick_amount;
                    top = paced(seconds_per_frame.value, 5.0f, hero->time_scale);
                    pace = top < pace ? top : pace;
                    flat_direction(&push, hero->target_yaw, pace);
                }
                hero->velocity = vu0_add_xyz(hero->velocity, push);
            }
            if (hero->is_swinging != 0) {
                vu0_q drag;

                if (is_loose(hero)) {
                    hero_apply_gravity(hero, &hero->velocity, &hero->f150, paced(seconds_per_frame_squared.value, 40.0f, hero->time_scale) * hero->time_scale);
                    if (hero->is_first_pull != 0 && 0.0f < hero_get_point_height(hero, &hero->velocity)) {
                        hero_apply_gravity(hero, &hero->velocity, &hero->velocity, paced(seconds_per_frame_squared.value, 57.0f, hero->time_scale));
                    }
                }
                {
                    f32 loss = length_xyz(hero->velocity) * paced(seconds_per_frame.value, 0.015f, hero->time_scale);

                    drag = vu0_scale_xyz(hero->velocity, vu0_const_x(0xBF800000));
                    drag = vu0_resize_own_ones(&drag, loss);
                }
                hero->velocity = vu0_add_xyz(hero->velocity, drag);
            }
        }
        if (hero->swing_target != 0 && hero->swing_target->rope != 0) {
            SwingRope *line = hero->swing_target->rope;
            f32 speed = length_xyz(hero->velocity);

            limit = line->max_speed * hero->time_scale;
            if (limit < speed) {
                math_approach(&speed, limit, paced(seconds_per_frame_squared.value, 15.0f, hero->time_scale));
                hero->velocity = vu0_resize_at(&hero->velocity, speed);
            }
        }
        flat_direction(&at, angle_add(hero->rotation[2], -1.5707964f), 0.15f);
        at = vu0_add_xyz(at, hero->position);
        offset = vu0_sub_xyz(vu0_add_xyz(at, hero->velocity), hero->swing_target->position);
        offset = vu0_resize_at(&offset, hero->rope_length);
        raw = vu0_to_quad(offset);
        rope = raw;
        hero->velocity = vu0_sub_xyz(vu0_add_xyz(hero->swing_target->position, rope), at);
        length = hero->rope_length;
        game_spring(&hero->rope_length, &hero->rope_length_velocity, hero->rope_rest_length, hero->f1F04, hero->f1F08, hero->f1F0C);
        change = hero->rope_length - length;
        if (hero->rope_length < length_xyz(rope)) {
            rope = vu0_resize_at(&raw, change);
            hero->position = vu0_add_xyz(hero->position, rope);
        }
        if (hero->is_first_pull != 0 && below != 0) {
            f32 pace;

            limit = paced(seconds_per_frame.value, 14.0f, hero->time_scale);
            pace = length_xy(hero->velocity);
            if (pace < limit) {
                vu0_q push;

                game_spring(&pace, &hero->f1EF4, limit, paced(hero_motion_rate_scale.value, 0.047f, hero->time_scale),
                              paced(hero_motion_rate_scale.value, 0.3f, hero->time_scale), 0.0f);
                flat_direction(&push, hero->swing_yaw, hero->f1EF4);
                hero->velocity = vu0_add_xyz(hero->velocity, push);
            }
        }
        if (hero->is_swinging != 0 && hero->airborne_frames != 0 && has_turned(hero, rise)) {
            hero->is_first_pull = 0;
        }
    }
}
