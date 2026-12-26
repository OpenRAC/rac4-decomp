/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0000[0x20];
    vu0_q basis[4];
    u8 pad0060[0xA0 - 0x60];
    vu0_q position;
    u8 pad00B0[0xB8 - 0xB0];
    f32 yaw;
    u8 pad00BC[0x130 - 0xBC];
    vu0_q velocity;
    u8 pad0140[0x150 - 0x140];
    vu0_q f150;
    u8 pad0160[0x1A0 - 0x160];
    vu0_q f1A0;
    u8 pad01B0[0x1B4 - 0x1B0];
    f32 f1B4;
    u8 pad01B8[0x290 - 0x1B8];
    vu0_q previous_ground_position;
    u8 pad02A0[0x2CC - 0x2A0];
    f32 height_above_ground;
    u8 pad02D0[0x2F8 - 0x2D0];
    s16 f2F8;
    s16 f2FA;
    u8 pad02FC[0x370 - 0x2FC];
    s32 timer;
    u8 pad0374[0x5E0 - 0x374];
    vu0_q strafe_move_direction;
    u8 pad05F0[0x5F4 - 0x5F0];
    s16 strafe_timer;
    u8 pad05F6[2];
    f32 strafe_move_heading;
    u8 pad05FC[0x658 - 0x5FC];
    f32 anim_frame;
    u8 pad065C[0x1780 - 0x65C];
    f32 target_speed;
    f32 speed;
    u8 pad1788[0x1790 - 0x1788];
    vu0_q direction;
    f32 heading;
    f32 yaw_rate;
    f32 turn_angle;
    u8 pad17AC[0x1AE0 - 0x17AC];
    s32 view_mode;
    u8 pad1AE4[0x1CC4 - 0x1AE4];
    f32 jump_forward_speed;
    u8 pad1CC8[0x1CE0 - 0x1CC8];
    vu0_q flip_travel_direction;
    vu0_q flip_facing_direction;
    u8 pad1D00[4];
    f32 jump_turn_speed;
    u8 pad1D08[0x1D0E - 0x1D08];
    u8 jump_falling;
    u8 pad1D0F[0x1D1E - 0x1D0F];
    s16 jump_frames_to_land;
    u8 pad1D20[0x1D2C - 0x1D20];
    f32 f1D2C;
    f32 flip_yaw;
    f32 flip_facing_yaw;
    u8 pad1D38[0x1D44 - 0x1D38];
    s32 flip_direction;
    f32 flip_entry_speed;
    f32 flip_speed;
    u8 pad1D50[0x1D60 - 0x1D50];
    vu0_q jump_preset_direction;
    u8 pad1D70[0x1D90 - 0x1D70];
    f32 jump_gravity;
    s16 jump_wall_ahead;
    u8 pad1D96[0x1D9D - 0x1D96];
    u8 flip_while_strafing;
    u8 pad1D9E[0x1E60 - 0x1D9E];
    vu0_q push_velocity;
    u8 pad1E70[0x1E84 - 0x1E70];
    f32 coast_deceleration;
    u8 pad1E88[0x25C4 - 0x1E88];
    f32 step;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 gravity_mode;
    u8 pad265A[0x2CE8 - 0x265A];
    f32 view_camera_yaw;
    u8 pad2CEC[4];
    vu0_q view_camera_basis;
    u8 pad2D00[0x2E08 - 0x2D00];
    f32 stick_amount;
    u8 pad2E0C[0x2F00 - 0x2E0C];
    s32 pad;
    u8 pad2F04[0x2FC0 - 0x2F04];
    f32 speed_scale;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;
extern s32 D_0021EE28;
extern f32 hero_run_top_speed[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 math_sin(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_rotate_about_center(Hero *, f32, f32, f32);
extern s32 func_00515718(Hero *);
extern void hero_turn_to_camera(Hero *);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_steer_velocity(Hero *, f32);
extern void hero_get_point_ahead(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);

/* The product of a per-frame rate, a factor and the hero's scale. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* The greater of two values. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* The rows of a matrix. */
typedef struct {
    vu0_q *rows;
} Frame;

/* Wraps a matrix's rows. */
static __inline__ Frame frame_of(vu0_q *rows) {
    Frame frame;

    frame.rows = rows;
    return frame;
}

/* a * b over x, y and z. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Whether the ground is out of reach a step of the given length ahead. */
static __inline__ s32 blocked_ahead(Hero *hero, f32 length) {
    vu0_q from, to, step;

    vu0_resize_xy_into(step, hero->f150, length);
    step = vu0_add_xyz(step, hero->position);
    step = vu0_copy_z(step, hero->previous_ground_position);
    from = step;
    to = step;
    from = vu0_add_z(from, vu0_lit_x(2.0f));
    to = vu0_sub_z(to, vu0_lit_x(3.0f));
    return coll_test_line(&from, &to, 2, 0, 0);
}

/* A step of the given length in the direction angle, over x and y. */
static __inline__ vu0_q set_step(vu0_q v, f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_set_xy(v, vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const(0, 0)));
}

static __inline__ vu0_q add_step(vu0_q v, f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_add_xy(v, pcpyld_asm(0, vu0_xy_mixed(sc[1] * length, sc[0] * length)));
}

/* Moves the hero over the ground for the state he is in: the speed he wants and has, his heading and his velocity. The
 * states without a branch of their own steer by the stick. */
void hero_update_ground_movement(Hero *hero) {
    f32 rate, least;

    if (hero->state == 0xA) {
        hero->f1A0 = hero->push_velocity;
        hero->speed = hero->f1B4;
    } else if (hero->state == 0x10) {
        if (hero->timer >= 0x37) {
            math_approach(&hero->jump_gravity, paced(seconds_per_frame_squared.value, 25.0f, hero->step), paced(seconds_per_frame_squared.value, 7.0f, hero->step));
        }
        if (hero->timer < 0x37) {
            hero->target_speed = hero->jump_forward_speed;
        } else {
            hero->target_speed = paced(seconds_per_frame.value, 3.5f, hero->step);
        }
        hero_approach_speed(hero, paced(seconds_per_frame_squared.value, 44.0f, hero->step), paced(seconds_per_frame_squared.value, 45.0f, hero->step));
        hero_set_ground_length(hero, &hero->velocity, &hero->velocity, 0.0f);
        hero_get_point_ahead(hero, &hero->velocity, &hero->velocity, hero->speed);
    } else if (hero->state == 0x1B) {
        f32 x;

        if (hero->timer >= 0x29) {
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.04f, hero->step), paced(hero_motion_rate_scale.value, 0.2f, hero->step),
                          paced(seconds_per_frame.value, 15.009831f, hero->step));
            hero_steer_velocity(hero, paced(seconds_per_frame_squared.value, 20.0f, hero->step));
        }
        x = hero->anim_frame;
        if (13.0f <= x && x <= 30.0f) {
            if (27.0f < x) {
                math_approach(&hero->f1D2C, 0.0f, paced(seconds_per_frame_squared.value, 8.0f, hero->step));
            } else {
                math_approach(&hero->f1D2C, paced(seconds_per_frame.value, 2.0f, hero->step), paced(seconds_per_frame_squared.value, 8.0f, hero->step));
            }
        }
        {
            f32 up;
            vu0_q v;
            Frame m = frame_of(hero->basis);

            up = dot(hero->velocity, m.rows[2]);
            v = vu0_join(vu0_load_xy(hero->f1D2C, 0.0f), vu0_z_float_q(up));

            hero->velocity = vu0_turn(v, m.rows);
        }
    } else if (hero->state == 0xB) {
        s32 stopped;

        if ((hero->strafe_timer != 0 || (hero->view_mode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0 && func_00515718(hero) != 1 &&
                                func_00515718(hero) != 0xF)) &&
            hero->state != 0x10) {
            hero_turn_to_camera(hero);
        } else {
            hero->heading = hero->flip_facing_yaw;
            hero->direction = hero->flip_facing_direction;
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.04f, hero->step), paced(hero_motion_rate_scale.value, 0.2f, hero->step),
                          paced(seconds_per_frame.value, 6.981317f, hero->step));
        }
        if (hero->flip_direction != -1) {
            hero->speed = hero->flip_entry_speed;
        } else {
            hero->speed = 0.0f;
        }
        stopped = 0;
        if (D_0021EE28 == 0 && hero->height_above_ground < 3.0f && hero->timer >= 0xE) {
            if (blocked_ahead(hero, 0.57f) == 0 && blocked_ahead(hero, 5.5f) == 0) {
                hero->flip_speed = 0.0f;
                stopped = 1;
            }
        }
        if (hero->flip_while_strafing != 0) {
            if (!stopped) {
                math_approach(&hero->flip_speed, larger(paced(seconds_per_frame.value, 2.0f, hero->step), paced(seconds_per_frame.value, 5.5f, hero->step) * hero->stick_amount),
                              paced(seconds_per_frame_squared.value, 47.0f, hero->step));
                hero->speed = hero->f1B4;
            }
        } else if (hero->jump_falling && hero->jump_frames_to_land < 0xC) {
            math_approach(&hero->flip_speed, 0.0f, paced(seconds_per_frame_squared.value, 8.0f, hero->step));
        } else if (!stopped) {
            math_approach(&hero->flip_speed, paced(seconds_per_frame.value, 4.2f, hero->step), paced(seconds_per_frame_squared.value, 8.0f, hero->step));
        }
        if (hero->gravity_mode == 0) {
            hero->velocity = set_step(hero->velocity, hero->flip_yaw, hero->flip_speed);
        } else {
            vu0_q along;

            hero_set_ground_length(hero, &along, &hero->flip_travel_direction, hero->flip_speed);
            hero_set_point_height(hero, &along, &along, 0.0f);
            hero_set_ground_length(hero, &hero->velocity, &hero->velocity, 0.0f);
            hero->velocity = vu0_add_xyz(hero->velocity, along);
        }
        if (hero->gravity_mode == 0 && hero->flip_while_strafing == 0) {
            f32 side = hero->flip_entry_speed * math_sin(angle_distance(hero->flip_facing_yaw, hero->flip_yaw));

            hero->velocity = add_step(hero->velocity, hero->flip_facing_yaw, side);
        }
        hero->f1A0 = hero->push_velocity;
    } else if (hero->state == 0x11) {
        vu0_q along = hero->jump_preset_direction;

        hero->heading = vec_w(along);
        hero->direction = along;
        if (hero->timer >= 0xA) {
            hero_turn_to_heading(hero, -1, paced(hero_motion_rate_scale.value, 0.042f, hero->step), paced(hero_motion_rate_scale.value, 0.2f, hero->step),
                          paced(seconds_per_frame.value, 11.868238f, hero->step));
        }
        if (hero->timer >= 9) {
            if (hero->f2F8 == 0) {
                hero->velocity = set_step(hero->velocity, hero->heading, paced(seconds_per_frame.value, 4.9f, hero->step));
            } else {
                vu0_q push;

                hero_set_ground_length(hero, &hero->velocity, &hero->velocity, 0.0f);
                push = vu0_resize_at(&hero->direction, paced(seconds_per_frame.value, 4.9f, hero->step));
                hero->velocity = vu0_add_xyz(hero->velocity, push);
            }
        }
        hero->speed = hero->f1B4;
    } else {
        if (hero->state == 0x2C) {
            f32 yaw = hero->yaw;
            f32 turn;

            hero->turn_angle = angle_spring_step(&yaw, &hero->yaw_rate, 0, hero->heading, paced(hero_motion_rate_scale.value, 0.018f, hero->step),
                                        paced(hero_motion_rate_scale.value, 0.2f, hero->step), paced(seconds_per_frame.value, 7.330383f, hero->step));
            turn = angle_sub(yaw, hero->yaw);
            hero_rotate_about_center(hero, 0.0f, 0.0f, turn);
        } else {
            f32 heading = hero->heading;
            vu0_q direction = hero->direction;

            if ((hero->strafe_timer != 0 || (hero->view_mode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0 && func_00515718(hero) != 1 &&
                                func_00515718(hero) != 0xF)) &&
            hero->state != 0x10) {
                hero->heading = hero->view_camera_yaw;
                hero->direction = hero->view_camera_basis;
            }
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.04f, hero->step), paced(hero_motion_rate_scale.value, 0.2f, hero->step), hero->jump_turn_speed);
            if ((hero->strafe_timer != 0 || (hero->view_mode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0 && func_00515718(hero) != 1 &&
                                func_00515718(hero) != 0xF)) &&
            hero->state != 0x10) {
                hero->strafe_move_heading = heading;
                hero->strafe_move_direction = direction;
                hero->heading = heading;
                hero->direction = direction;
            }
        }
        {
            vu0_q up = hero->push_velocity;
            f32 top = hero_run_top_speed[0];

            hero->f1A0 = up;
            least = paced(top, seconds_per_frame.value, hero->step) * 0.2f;
            least = least * hero->speed_scale;
        }
        rate = paced(seconds_per_frame_squared.value, 20.0f, hero->step);
        if (hero->target_speed < least) {
            if (hero->state_type == 2) {
                f32 slow = hero->coast_deceleration;
                f32 length = hero_get_ground_speed(hero, &hero->velocity);

                math_approach(&length, 0.0f, slow);
                hero_set_ground_length(hero, &hero->velocity, &hero->velocity, length);
                return;
            }
            if (hero->f2FA != 0) {
                rate = paced(seconds_per_frame_squared.value, 11.0f, hero->step);
            } else if (hero->jump_wall_ahead != 0) {
                rate = paced(seconds_per_frame_squared.value, 2.0f, hero->step);
            } else {
                rate = paced(seconds_per_frame_squared.value, 8.0f, hero->step);
            }
        }
        hero_steer_velocity(hero, rate);
    }
}
