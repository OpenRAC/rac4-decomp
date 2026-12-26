/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    f32 x, y, z;
    u8 pad0C[0x44 - 0xC];
    f32 strength;
    f32 damping;
    u8 pad4C[0xB0 - 0x4C];
} Spring;

typedef struct {
    u8 pad00[0xC0];
    vu0_q rows[4];
} Moby;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *f1C;
} Sound;

typedef struct {
    u8 pad000[0x128];
    f32 cross_pressure;
    f32 square_pressure;
    u8 pad130[0x1A0 - 0x130];
    s32 held_buttons;
    s32 pressed_buttons;
    u8 pad1A8[0x1DC - 0x1A8];
    s32 f1DC;
    s64 f1E0;
} Pad;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    f32 rotation;
    f32 fB4;
    f32 yaw;
    u8 padBC[0x130 - 0xBC];
    vu0_q velocity;
    u8 pad0140[0x150 - 0x140];
    vu0_q f150;
    u8 pad0160[0x1A0 - 0x160];
    vu0_q f1A0;
    u8 pad01B0[0x370 - 0x1B0];
    s32 state_frames;
    u8 pad0374[0x64C - 0x374];
    s32 f64C;
    u8 pad0650[0x658 - 0x650];
    f32 anim_frame;
    u8 pad065C[0x930 - 0x65C];
    Spring joints[5];
    u8 pad0CA0[0x1780 - 0xCA0];
    f32 target_speed;
    f32 speed;
    u8 pad1788[0x17A4 - 0x1788];
    f32 yaw_rate;
    u8 pad17A8[0x1E20 - 0x17A8];
    s32 dive_entry_frames;
    f32 swim_roll_velocity;
    f32 swim_pitch_velocity;
    f32 swim_turn_velocity;
    s32 bubble_timer;
    s32 f1E34;
    s16 f1E38;
    u8 pad1E3A[0x1E40 - 0x1E3A];
    s16 cross_held_frames;
    s16 square_held_frames;
    u8 pad1E44[0x1E4A - 0x1E44];
    s16 water_burst_timer;
    s16 cross_hard_frames;
    s16 cross_down_frames;
    s32 cross_tap_count;
    s32 last_cross_press_frame;
    u8 pad1E58[0x25C4 - 0x1E58];
    f32 time_scale;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    s32 substate;
    u8 pad25D4[0x25D8 - 0x25D4];
    s32 previous_state;
    u8 pad25DC[0x2D44 - 0x25DC];
    s32 dive_sound_handle;
    u8 pad2D48[0x2E08 - 0x2D48];
    f32 stick_amount;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *pad;
} Hero;

extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern s32 game_frame_count;
extern s32 water_areas;
extern s32 water_area_count;
extern s32 D_00222010[2];
extern f32 hero_swim_anim_speeds[];
extern s32 rumble_start_id(s32, void *);
extern f32 math_cos(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s16 *);
extern Sound *sound_from_handle(s16);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void particle_spawn_over_floor(vu0_q *, vu0_q *, f32, f32, s32);
extern void sound_stop_handle(s32);
extern void water_disturb_surface(s32, s32, s32, f32, f32, f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern f32 anim_blend_table_value(Hero *, f32 *, s32);
extern void hero_spawn_particle_burst(Hero *, s32, s32, s32);
extern void hero_spawn_splash(Hero *, s32, s32, s32);
extern void hero_read_stick_movement(Hero *, s32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_block_steep_ground(Hero *, s32);
extern void hero_keep_loop_sound(Hero *, s32, Moby *, s32);

/* Returns rate times factor times step. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* Returns the smaller of a and b. */
static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

/* Returns the larger of a and b. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Adds the x, y and z of delta to v. */
static __inline__ void add_to(vu0_q *v, vu0_q delta) {
    *v = vu0_add_xyz(*v, delta);
}

/* Adds height to the z of v. */
static __inline__ void raise(vu0_q *v, f32 height) {
    *v = vu0_add_z(*v, vu0_float_x(height));
}

/* Returns value limited to the range from low to high. */
static __inline__ f32 clamped(f32 value, f32 low, f32 high) {
    value = smaller(value, high);
    value = larger(value, low);
    return value;
}

/* The dive of the hero: bubbles and sounds, pitch and speed from the stick and the buttons, the wake behind him, and
   the bend of his joints. points[2] and points[3] are never used; the frame has room for them. */
void hero_swim_update(Hero *hero) {
    f32 pitch, pitch_change, target_pitch, speed_scale, old_pitch, bend, bank;
    Pad *pad;
    vu0_q saved[2];
    vu0_q points[4];
    Vector speed;

    if (hero->state == 0x34) {
        hero_keep_loop_sound(hero, 5, hero->moby, 15);
        rumble_start_id(22, hero->pad);
    } else {
        Moby *moby = hero->moby;
        Sound *sound = sound_from_handle(hero->dive_sound_handle);

        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
            sound_stop_handle(hero->dive_sound_handle);
            hero->dive_sound_handle = -1;
        }
    }
    if (hero->water_burst_timer != 0) {
        s32 count;

        timer_tick_short(&hero->water_burst_timer);
        count = hero->water_burst_timer >> 2;
        hero_spawn_particle_burst(hero, count > 8 ? 8 : count, 0, 0);
    }
    if (hero->state == 0x32 && hero->f64C == 0 && hero->anim_frame > 0.0f && hero->anim_frame < 10.0f) {
        hero_spawn_particle_burst(hero, 4, 1, 0);
    }
    if (hero->state == 0x33 && hero->previous_state == 0x34 && hero->state_frames < 15) {
        hero_spawn_particle_burst(hero, (20 - hero->state_frames) / 3 + 1, 1, 0);
    }
    if (hero->substate == 1) {
        if (hero->state_frames == 1) {
            hero_spawn_splash(hero, 3, 16, 0);
            if (water_areas != 0) {
                water_disturb_surface(water_areas, water_area_count, 0, vec_x(hero->position), vec_y(hero->position), 0.4f, -0.3f);
            }
            hero->water_burst_timer = 70;
        }
        hero->dive_entry_frames++;
        if (hero->dive_entry_frames > 40) {
            hero->substate = 0;
        }
    }
    {
        f32 slow = paced(hero_motion_rate_scale, 0.015f, hero->time_scale);
        f32 fast = paced(hero_motion_rate_scale, 0.2f, hero->time_scale);
        f32 most;

        pad = hero->pad;
        target_pitch = 0.0f;
        most = paced(seconds_per_frame, 0.6981317f, hero->time_scale);
        most += (paced(seconds_per_frame, 1.2217305f, hero->time_scale) - most) * larger(pad->square_pressure, pad->cross_pressure);
        if (((pad->held_buttons & 0x80) && !(pad->held_buttons & 0x40)) || hero->substate == 1) {
            target_pitch = pad->square_pressure * 1.5f;
            target_pitch = smaller(target_pitch, 1.0f);
            target_pitch = larger(target_pitch, 0.2f);
            if (pad->f1DC != 0x79) {
                f32 period = 20.0f;

                hero->cross_held_frames = 0;
                hero->square_held_frames += hero->time_scale;
                target_pitch = hero->square_held_frames * 0.5f / period + 0.5f;
                target_pitch = smaller(target_pitch, 1.0f);
            }
            if (hero->substate == 1) {
                target_pitch = larger(target_pitch, 0.35f);
            }
            target_pitch *= 1.3613569f;
        } else if (pad->held_buttons & 0x40) {
            target_pitch = pad->cross_pressure * 1.5f;
            target_pitch = smaller(target_pitch, 1.0f);
            target_pitch = larger(target_pitch, 0.2f);
            if (pad->f1DC != 0x79) {
                f32 period = 20.0f;

                hero->square_held_frames = 0;
                hero->cross_held_frames += hero->time_scale;
                target_pitch = hero->cross_held_frames * 0.5f / period + 0.5f;
                target_pitch = smaller(target_pitch, 1.0f);
            }
            target_pitch *= -1.3613569f;
        } else {
            hero->cross_held_frames = 0;
            hero->square_held_frames = 0;
        }
        if (hero->pad->held_buttons & 0x40) {
            hero->cross_down_frames++;
            if (hero->pad->cross_pressure > 0.75f) {
                hero->cross_hard_frames++;
            } else {
                hero->cross_hard_frames = 0;
            }
        } else {
            hero->cross_down_frames = 0;
            hero->cross_hard_frames = 0;
        }
        if (hero->pad->pressed_buttons & 0x40) {
            if (game_frame_count - hero->last_cross_press_frame < 70) {
                hero->cross_tap_count++;
            }
            hero->last_cross_press_frame = game_frame_count;
        }
        if (hero->cross_down_frames > 70) {
            hero->cross_tap_count = 0;
        }
        if (hero->pad->held_buttons & 0x80) {
            hero->cross_tap_count = 0;
        }
        if (hero->state == 0x33) {
            target_pitch = 0.0f;
        }
        old_pitch = hero->fB4;
        angle_spring_step(&hero->fB4, &hero->swim_pitch_velocity, target_pitch, slow, fast, most, 0);
    }
    pitch_change = angle_sub(hero->fB4, old_pitch);
    hero_read_stick_movement(hero, 0, 1.0f);
    hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale, 0.007f, hero->time_scale), paced(hero_motion_rate_scale, 0.08f, hero->time_scale),
                  paced(seconds_per_frame, 5.2359877f, hero->time_scale));
    hero->swim_turn_velocity = hero->yaw_rate;
    timer_tick(&hero->f1E34);
    if (hero->substate == 1) {
        hero->target_speed = paced(seconds_per_frame, 6.0f, hero->time_scale);
    } else if (hero->state == 0x34) {
        if (hero->pad->held_buttons & 0xA) {
            hero->target_speed = paced(seconds_per_frame, 7.0f, hero->time_scale);
        } else {
            hero->target_speed = paced(seconds_per_frame, 7.0f, hero->time_scale) * 0.4f;
        }
    } else {
        hero->target_speed = paced(seconds_per_frame, 3.0f, hero->time_scale);
    }
    speed_scale = hero->stick_amount;
    if ((hero->pad->held_buttons & 0xC0) || hero->substate == 1) {
        speed_scale = larger(speed_scale, 1.0f);
    }
    if (hero->stick_amount > 0.15f) {
        if (hero->state == 0x34) {
            speed_scale = larger(speed_scale, 0.4f);
        } else {
            speed_scale = larger(speed_scale, 0.35f);
        }
    }
    if (hero->state != 0x34 || !(hero->pad->held_buttons & 0xA)) {
        hero->target_speed *= speed_scale;
    }
    if (timer_tick(&hero->bubble_timer)) {
        vu0_q way, xy, zw;

        moby_joint_world_position(hero->moby, 4, &points[0]);
        xy = vu0_pair_const_q(0x3ECCCCCD, 0);
        zw = vu0_pair_const_q(0, 0);
        way = vu0_join(xy, zw);
        way = vu0_turn_self(way, hero->moby->rows);
        points[0] = vu0_add_xyz(points[0], way);
        points[1] = hero->f150;
        add_to(&points[1], vu0_resize_in(way, paced(seconds_per_frame, 1.5f, hero->time_scale), saved));
        raise(&points[1], paced(seconds_per_frame, 2.0f, hero->time_scale));
        particle_spawn_over_floor(&points[0], &points[1], 25200.0f, -1.0f, 0x88A0A0A0);
        if ((f32)rand_below(100) < 40.0f) {
            hero->bubble_timer = rand_int(4, 11);
        } else {
            hero->bubble_timer = rand_int(40, 90);
        }
    }
    if (hero->state == 0x34) {
        timer_tick_short(&hero->f1E38);
    }
    if (hero->state == 0x34) {
        hero_approach_speed(hero, paced(seconds_per_frame_squared, 13.0f, hero->time_scale), paced(seconds_per_frame_squared, 8.0f, hero->time_scale));
    } else {
        hero_approach_speed(hero, paced(seconds_per_frame_squared, 7.0f, hero->time_scale), paced(seconds_per_frame_squared, 4.0f, hero->time_scale));
    }
    pitch = angle_add(-hero->fB4, 0.0f);
    if (hero->state == 0x34) {
        hero->velocity = vector_from_angles(D_00222010, hero->speed, hero->yaw, pitch);
    } else if (hero->state == 0x32) {
        f32 speed = hero->speed * anim_blend_table_value(hero, hero_swim_anim_speeds, 30) * 5.0f;

        if (hero->previous_state == 0x34 && hero->state_frames < 15) {
            speed = larger(speed, paced(seconds_per_frame, 4.5f, hero->time_scale));
        }
        hero->velocity = vector_from_angles(D_00222010, speed, hero->yaw, pitch);
    } else if (hero->state == 0x33) {
        vu0_q squares, sum, root;

        squares = vu0_square(hero->f1A0);
        saved[0] = sum = vu0_sum_xyz(squares, vu0_ones());
        saved[1] = root = vu0_root_into(sum, squares);
        vu0_store_x(&speed.f[0], root);
        if (hero->previous_state == 0x34) {
            math_approach(&speed.f[0], 0.0f, paced(seconds_per_frame_squared, 8.0f, hero->time_scale));
        } else {
            math_approach(&speed.f[0], 0.0f, paced(seconds_per_frame_squared, 4.0f, hero->time_scale));
        }
        hero->f1A0 = vu0_resize_copy_in(hero->f1A0, speed.f[0], saved);
        hero->velocity = hero->f1A0;
    }
    hero_block_steep_ground(hero, 0);
    bend = hero->swim_turn_velocity * math_cos(pitch) * -7.0f;
    angle_spring_step(&hero->rotation, &hero->swim_roll_velocity, bend, 0.007f, 0.17f, paced(seconds_per_frame, 1.2217305f, hero->time_scale), 0);
    bank = clamped(pitch_change * 47.0f, -0.87266463f, 0.87266463f);
    hero->joints[0].strength = 0.009f;
    hero->joints[0].damping = 0.22f;
    hero->joints[1].strength = 0.04f;
    hero->joints[1].damping = 0.2f;
    hero->joints[2].strength = 0.02f;
    hero->joints[2].damping = 0.2f;
    hero->joints[0].z = bend * 1.5f;
    hero->joints[0].x = bend * 1.4f;
    hero->joints[0].y = bank;
    hero->joints[3].strength = 0.03f;
    hero->joints[3].damping = 0.22f;
    hero->joints[3].y = pitch_change * 40.0f;
    hero->joints[3].z = bend * 1.1f;
    hero->joints[4].strength = 0.03f;
    hero->joints[4].damping = 0.22f;
    hero->joints[4].y = pitch_change * 40.0f;
    hero->joints[4].z = bend * 1.1f;
}
