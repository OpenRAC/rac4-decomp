/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *moby;
} Hero;

typedef struct {
    f32 points;
    s16 flash;
    s16 pad6;
    s32 color;
    s32 sound;
    f32 hitTimer;
    s32 timer;
    s16 timers[4];
    s32 slots[4];
    u8 pad30[0x10];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Info;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Info *info;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0x1C - 0x11];
    Moby *owner;
} Sound;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    s32 color;
    u8 pad8[4];
    f32 size;
    vu0_q position;
    u8 pad20[4];
    Moby *owner;
    u8 pad28[8];
    f32 offset[3];
} Particle;

typedef struct {
    vu0_q direction;
    Moby *source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 kind;
    s32 f1C;
    s32 f20;
} DamageRecord;

typedef struct {
    f32 health;
    u8 pad4[0x10];
    f32 height;
} Health;

s32 shield_color_class_1b37 = 0x7F2020;
s32 shield_flash_color_class_1b37 = 0x20207F;
s32 shield_color = 0x205020;
s32 shield_flash_color = 0x20207F;
f32 shield_shell_size = 3.0f;
s32 shield_zap_count = 0;
f32 shield_radius = 1.0f;
s32 shield_sparkle_min_life = 15;
s32 shield_sparkle_max_life = 0x28;
f32 shield_sparkle_size[1] = {0.7f};
s32 shield_sparkle_alpha_bits[1] = {0x7F000000};
f32 shield_arc_spread_speed = 0.15f;
s32 shield_flash_frames[1] = {0x1E};
extern s32 game_state;
extern s32 D_00222618;
extern s32 D_00223550;
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern vu0_q camera_eye_position[];
extern Moby *coll_sphere_hits[];
extern u8 *particle_texture_tables[];
extern vu0_q shield_arc_points[];
extern Particle *shield_sparkle_particles[];
extern s32 shield_sparkle_timers[];
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern s32 timer_tick_seconds(f32 *);
extern s32 color_mix_pal(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void moby_delete_pal(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern Health *moby_get_damage_vars_pal(Moby *);
extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern Particle *particle_type_62_spawn(vu0_q *, s32, s32, s32);
extern void shield_update_effects(void *);
extern void shield_spawn_spark_pairs(const vu0_q *, u32);
extern s32 shield_can_stay_active(void *, f32);
extern void shield_tick_timer(void);
extern f32 shield_get_points(void);
extern void shield_reset_points(void);

/* The number of 50 Hz frames for a number of 60 Hz frames. */
static __inline__ s32 frames(s32 count) {
    return (count * 5 + 2) / 6;
}

/* A random number of 60 Hz frames between two bounds, as 50 Hz frames. */
static __inline__ s32 random_frames(s32 low, s32 high) {
    return frames(rand_int_pal(low, high));
}

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Stores a vector and scales it to length 1. */
static __inline__ void set_unit(vu0_q *unit, vu0_q v, vu0_q *saved) {
    *unit = v;
    vu0_normalize_in(unit, saved);
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The quaternion of a turn about a unit axis. */
static __inline__ void axis_quat_to(vu0_q *quat, const vu0_q *unit, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, unit, &lanes);
}

/* A vector turned the other way round by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q side, f32 angle, vu0_q *saved) {
    vu0_q quat, unit;
    vu0_q *to = &quat;

    set_unit(&unit, side, saved);
    axis_quat_to(to, &unit, angle);
    spin_to(out, &v, &quat);
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v, vu0_q *saved) {
    vu0_q unit;

    set_unit(&unit, v, saved);
    return unit;
}

/* A vector of length r with two angles. */
static __inline__ vu0_q polar(f32 r, f32 a, f32 b) {
    vu0_q v = vector_from_angles_pal(&D_00223550, r, a, b);

    return v;
}

/* Gives the shield the color a part of the way from one color to another. */
static __inline__ void set_color(Vars *vars, s32 from, s32 to, f32 part) {
    vars->color = color_mix_pal(from, to, part);
}

/* The sum of two vectors. */
static __inline__ void add_to(vu0_q *o, const vu0_q *a, const vu0_q *b) {
    *o = vu0_add_xyz(*a, *b);
}

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *o, const vu0_q *a) {
    *o = *a;
}

/* Puts the width of the arc into w. */
static __inline__ void set_w_to(vu0_q *o) {
    *o = vu0_set_w(*o, vu0_w_bits(0x3D23D70A));
}

/* The difference of two vectors. */
static __inline__ void sub_to(vu0_q *o, const vu0_q *a, const vu0_q *b) {
    *o = vu0_sub_xyz(*a, *b);
}

/* Stops the shield's sound if its slot still belongs to it. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = sound_from_handle(vars->sound);

    if (sound != 0 && moby == sound->owner && sound->active != 0) {
        sound_stop_handle(vars->sound);
        vars->sound = -1;
    }
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void shield_update(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Updates the hero's shield: it follows the hero, flashes when its points drop, throws sparkles,
   damages what it touches and starts new lightning arcs. It is removed when its points run out
   or after 40 zaps. hit.direction is read before it is set, as on the disc: its x, y and z are
   written later. */
void shield_update(Moby *moby) {
    Vars *vars = moby->vars;
    f32 points;
    f32 flash_ratio;
    vu0_q center;
    vu0_q position;
    vu0_q direction;
    vu0_q start;
    s32 i, j, k, b;

    if (game_state != 0) {
        return;
    }
    moby->position = vars->hero->position;
    shield_tick_timer();
    if (game_state == 0) {
        if (sound_is_playing_on_moby_pal(moby, vars->sound) == 0) {
            vars->sound = sound_play_moby_pal(3, 4, moby);
        }
    } else if (sound_is_playing_on_moby_pal(moby, vars->sound) != 0) {
        stop_sound(moby, vars);
    }
    points = shield_get_points();
    if (shield_can_stay_active(moby, points) == 0 || shield_zap_count == 40) {
        stop_sound(moby, vars);
        vars->sound = -1;
        shield_zap_count = 0;
        shield_reset_points();
        sound_play_moby_pal(2, 0, moby);
        moby_delete_pal(moby);
        return;
    }
    if (points != vars->points) {
        vars->points = points;
        vars->flash = frames(shield_flash_frames[0]);
    }
    flash_ratio = (f32)vars->flash / (f32)frames(shield_flash_frames[0]);
    if (moby->kind == 0x1B37) {
        set_color(vars, shield_color_class_1b37, shield_flash_color_class_1b37, flash_ratio);
    } else {
        set_color(vars, shield_color, shield_flash_color, flash_ratio);
    }
    timer_tick_short(&vars->flash);
    moby->position = vu0_add_xyz(vars->hero->position, vu0_scale_xyz(vars->hero->moby->basis[2], vu0_const_x(0x3F400000)));
    moby_joint_world_position_pal(vars->hero->moby, 10, &center);
    for (i = 0; i < 8; i++) {
        if (shield_sparkle_particles[i] == 0) {
            s32 life = random_frames(shield_sparkle_min_life, shield_sparkle_max_life);
            Particle *particle;

            position = polar(shield_radius, rand_angle_pal(), rand_angle_pal());
            position = vu0_add_xyz(position, center);
            particle = shield_sparkle_particles[i] = particle_type_62_spawn(&position, life, 2, 1);
            if (particle != 0) {
                vec_unpack(particle->offset, vu0_sub_xyz(particle->position, moby->position));
                particle->owner = moby;
                particle->color = shield_sparkle_alpha_bits[0] | vars->color;
                particle->size = shield_sparkle_size[0] * 210000.0f;
                particle->texture = particle_texture_tables[0x3E][1];
                shield_sparkle_timers[i] = life;
            }
            particle = particle_type_62_spawn(&position, life, 2, 1);
            if (particle != 0) {
                vec_unpack(particle->offset, vu0_sub_xyz(particle->position, moby->position));
                particle->owner = moby;
                particle->color = 0x307F7F7F;
                particle->size = shield_sparkle_size[0] * 210000.0f * 0.3f;
                particle->texture = particle_texture_tables[0x3E][1];
            }
        } else if (timer_tick_pal(&shield_sparkle_timers[i]) != 0) {
            shield_sparkle_particles[i] = 0;
        }
    }
    timer_tick_pal(&vars->timer);
    for (j = 0; j < 4; j++) {
        if (timer_tick_short(&vars->timers[j]) != 0) {
            vars->slots[j] = 0;
        }
    }
    if (timer_tick_seconds(&vars->hitTimer) != 0) {
        s32 count = coll_test_sphere(&moby->position, 1, vars->hero->moby, 0, shield_shell_size * 0.3f);

        if (count != 0) {
            DamageRecord hit;
            vu0_q saved[2];
            vu0_q tip;

            hit.flags = 0x800;
            hit.f20 = 1;
            hit.direction = vu0_set_w(hit.direction, vu0_w_bits(0x45AFDF66));
            hit.f18 = 3;
            hit.f19 = 2;
            hit.kind = moby->kind;
            hit.source = moby;
            hit.f1C = 0;
            for (k = 0; k < count; k++) {
                Moby *target = coll_sphere_hits[k];
                Health *health;
                const vu0_q *axes = moby->basis;
                vu0_q place;

                if (target->f31 == 0 || target == 0 || target->state == 0xFE || target->state == 0xFD) {
                    continue;
                }
                if (target->info == 0 || target->info->kind != 5) {
                    continue;
                }
                health = moby_get_damage_vars_pal(target);
                if (health != 0) {
                    if (health->health <= 0.0f) {
                        continue;
                    }
                    place = vu0_add_xyz(target->position, vu0_scale_xyz(axes[2], vu0_load_x(health->height)));
                } else {
                    place = target->position;
                }
                hit.direction = vu0_sub_xyz(place, moby->position);
                hit.direction = unit_of(hit.direction, saved);
                moby_damage_queue(target, &hit);
                set_to(&tip, vu0_add_xyz(moby->position, vu0_scale_xyz(hit.direction, vu0_float_x(shield_shell_size * 0.3f))));
                shield_spawn_spark_pairs(&tip, vars->color);
                vars->hitTimer = 0.5f;
            }
        }
    }
    start = center;
    for (b = 0; b < 5; b++) {
        if (timer_tick_short(&shield_arc_frames_left[b]) != 0) {
            shield_arc_frames_left[b] = 0;
        }
        if (shield_arc_frames_left[b] == 0) {
            vu0_q saved[2];
            s32 life = random_frames(3, 45);
            f32 sign;
            s32 n;

            shield_arc_frames_left[b] = life;
            shield_arc_lifetimes[b] = life;
            shield_arc_alphas[b] = 0x40;
            vector_random_speed_pal(&direction, shield_arc_spread_speed, shield_arc_spread_speed);
            sign = 1.0f;
            copy_to(&shield_arc_points[b * 10], &start);
            shield_arc_points[b * 10] = vu0_set_w(shield_arc_points[b * 10], vu0_w_bits(0x3D23D70A));
            for (n = 1; n < 10; n++) {
                const vu0_q *at, *last;
                vu0_q *to;
                vu0_q away, place, view;
                f32 angle;

                at = &shield_arc_points[b * 10 + n - 1];
                copy_to(&place, at);
                view = camera_eye_position[0];
                sub_to(&away, &place, &view);
                angle = rand_range_pal(0.08726646f, 1.3089969f) * sign;
                sign = -sign;
                turn_about(&direction, direction, away, angle, saved);
                to = &shield_arc_points[b * 10 + n];
                last = &shield_arc_points[b * 10 + n - 1];
                add_to(to, last, &direction);
                set_w_to(to);
            }
        }
    }
    callback_list_append_pal(&D_00222618, shield_update_effects, moby);
}
