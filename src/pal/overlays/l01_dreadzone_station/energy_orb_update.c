/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    f32 fC;
    u8 pad10[4];
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    s32 f1C;
    s16 f20;
    s16 f22;
    u8 pad24[8];
    f32 beam_length;
    u8 pad30[0xC20];
    vu0_q beam_vectors[12];
    f32 fD10[12];
    u8 padD40[4];
    f32 fD44;
    f32 fD48;
    f32 fD4C;
    vu0_q aim_point;
    vu0_q beam_point;
    s32 fD70;
    struct Moby *emitter;
    struct Moby *target;
    s32 fD7C;
} EnergyOrbVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x48];
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0x40];
    EnergyOrbVars *pvars;
    u8 padB0[0x30];
    vu0_q up_direction;
    u8 padF0[4];
    f32 pitch;
    f32 yaw;
} Moby;

typedef struct {
    u8 type, flags, texture, blend_mode;
    s32 color;
} Particle;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Textures;

extern u8 D_00222B98[4];
extern u8 draw_callbacks[4];
extern vu0_q camera_position[];
extern Textures particle_texture_table;

extern f32 angle_add_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 timer_tick_short(s16 *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 moby_line_attack(Moby *, vu0_q *, vu0_q *, s32, f32, f32, s32, s32, s32);
extern u8 *particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);
extern f32 math_atan2_pal(f32, f32);
extern void energy_orb_build_lightning_bolts(Moby *);
extern void energy_orb_draw_billboards(Moby *);
extern void jitter_beam_update(Moby *);

/* A vector scaled to length 1, by address. */
static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
    vu0_normalize(out);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    unit_to(&r, &v);
    return r;
}

/* Scales a vector to a length. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* The cross product of a and b. */
static __inline__ void cross_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_cross_xyz(*b, *a, *b);
}

/* The direction (cos, sin, 0) of an angle. */
static __inline__ vu0_q heading(f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q way;

    vu0_sin_cos(angle, pair, vf15);
    way = vu0_set_xyz(way, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
    return way;
}

/* The length of the xy part of a vector. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Starts a spark that flies off. */
static __inline__ u8 *spark(vu0_q *place, vu0_q *way, s32 color, s32 spin, s32 glow, f32 speed, f32 size, s32 kind) {
    return func_L00_0061AB40(place, way, 0x11, color, spin, glow, glow, speed, size, 0.0f, kind);
}

/* The smaller of two numbers. */
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Turns z round where it is below the floor. */
static __inline__ void raise(vu0_q *v, f32 floor) {
    if (vec_z(*v) < floor) {
        *v = vu0_set_z(*v, vu0_float_x(-vec_z(*v)));
    }
}

/* The glow of a spark. */
static __inline__ void set_glow(u8 *part, u8 glow) {
    part[3] = glow;
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear_here(), *x);
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, &unit, &lanes);
}

/* v turned by quat. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    spin_to(out, &in, &quat);
}

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void energy_orb_update(Moby *moby) __attribute__((register_precision(fp, 128)));

/* Update of the energy orb: sets up twelve beam directions, runs a timer for the lightning bolts, fires the beam at the
 * target and throws sparks. The first beam vector is read before it is set, as on the disc: only its w is left. */
void energy_orb_update(Moby *moby) {
    vu0_q view, dir, place, aim;
    vu0_q flat, away;
    EnergyOrbVars *vars;
    s32 j, k, i, n;

    moby->state_frames++;
    vars = moby->pvars;
    vars->f0 = angle_add_pal(vars->f0, 0.0349065885f);
    vars->f4 = angle_add_pal(vars->f4, 0.104719758f);
    switch (moby->state) {
    case 0:
        vars->aim_point = vars->target->up_direction;
        away = vu0_sub_xyz(moby->position, vars->target->up_direction);
        away = vu0_resize_at(&away, -25.0f);
        vars->aim_point = vu0_add_xyz(away, vars->aim_point);
        for (j = 0; j < 12; j++) {
            f32 angle;

            vars->fD10[j] = rand_range_pal(0.0174532942f, 0.052359879f);
            vars->beam_length = 2.0f;
            flat = heading(moby->yaw);
            view = unit_of(vu0_sub_xyz(camera_position[0], moby->position));
            cross_to(&vars->beam_vectors[j], &view, &flat);
            set_length(&vars->beam_vectors[j], vars->beam_length);
            angle = rand_angle_pal();
            {
                vu0_q *spot = &vars->beam_vectors[j];

                turn_about(spot, *spot, view, angle);
            }
        }
        energy_orb_build_lightning_bolts(moby);
        vars->f20 = (vars->f1C * 5 + 2) / 6;
        moby->state = 2;
        vars->fC = 2.5f;
        vars->f18 = 1;
        vars->f1A = 1;
        break;
    case 2:
        if (timer_tick_short(&vars->f20)) {
            moby->state = 3;
            vars->f20 = (vars->f14 * 5 + 2) / 6;
            energy_orb_build_lightning_bolts(moby);
        }
        break;
    case 3:
        if (timer_tick_short(&vars->f20)) {
            if (vars->f16 != 0) {
                moby->state = 2;
                vars->f20 = 4;
            } else {
                vars->f20 = 4;
            }
        } else if (vars->f22 == 0) {
            energy_orb_build_lightning_bolts(moby);
        }
        break;
    }
    switch (moby->state_type) {
    case 0:
        if (moby->state_frames > 2) {
            moby->state_type = 2;
            vars->beam_point = moby->position;
            vars->aim_point = vars->target->up_direction;
            away = vu0_sub_xyz(moby->position, vars->target->up_direction);
            {
                vu0_q level = vu0_set_z(away, vu0_const_x(0));

                level = vu0_resize_at(&level, 25.0f);
                away = level;
            }
            vars->aim_point = vu0_add_xyz(away, vars->aim_point);
        }
        break;
    case 2:
        callback_list_append_pal(D_00222B98, jitter_beam_update, moby);
        vars->fD4C += 0.200000018f;
        vars->fD44 = 1.0f;
        vars->fD4C = MIN(vars->fD4C, 1.0f);
        vars->fD48 += 0.0400000028f;
        vars->fD48 = MIN(vars->fD48, 1.0f);
        for (k = 0; k < 3; k++) {
            s32 spin;
            u8 *part;
            f32 speed;

            vector_random_speed_pal(&dir, 0.0600000024f, 0.0800000057f);
            raise(&dir, 0.0f);
            spin = rand_range_signed_pal(2.0f, 3.0f);
            speed = rand_range_pal(0.8f, 1.25f) * 210000.0f;
            part = spark(&vars->beam_point, &dir, 0x7F7F10, spin, 0x7F, speed, 2100.0f, 6);
            if (part != 0) {
                part[2] = *particle_texture_table.fD4;
            }
            spin = rand_range_signed_pal(2.0f, 3.0f);
            speed = rand_range_pal(0.8f, 1.25f) * 210000.0f;
            part = spark(&vars->beam_point, &dir, 0x307C30, spin, 0x30, speed * 1.25f, 4200.0f, 0);
            if (part != 0) {
                set_glow(part, 0x44);
                part[2] = *particle_texture_table.fD4;
            }
        }
        moby_line_attack(moby, &moby->position, &vars->beam_point, 1, vars->fD7C, 1.0f, 0, 1, 0);
        break;
    }
    for (i = 0; i >= 0; i--) {
        u8 *ray;

        vector_random_speed_pal(&place, 0.025f, 0.15f);
        {
            vu0_q middle = moby->position;

            place = vu0_add_xyz(place, middle);
            aim = vu0_sub_xyz(middle, place);
        }
        aim = vu0_resize_at(&aim, 0.00500000035f);
        ray = particle_spawn_ray(&place, &aim, 0xC, 1.0f);
        if (ray != 0) {
            *(u32 *)(ray + 4) = 0xFFFF2020;
        }
    }
    for (n = 0; n >= 0; n--) {
        u8 *ray;

        vector_random_speed_pal(&place, 0.025f, 0.15f);
        {
            vu0_q middle = moby->position;

            place = vu0_add_xyz(place, middle);
            aim = vu0_sub_xyz(middle, place);
        }
        aim = vu0_resize_at(&aim, 0.00500000035f);
        ray = particle_spawn_ray(&place, &aim, 0xC, 0.75f);
        if (ray != 0) {
            *(u32 *)(ray + 4) = 0x7FFFFFFF;
        }
    }
    callback_list_append_pal(draw_callbacks, energy_orb_draw_billboards, moby);
    if (vars->emitter != 0) {
        vu0_q gap = vu0_sub_xyz(vars->aim_point, moby->position);

        vars->emitter->pitch = -math_atan2_pal(length_xy(gap), vec_z(gap));
        vars->emitter->yaw = math_atan2_pal(vec_x(gap), vec_y(gap));
    }
}
