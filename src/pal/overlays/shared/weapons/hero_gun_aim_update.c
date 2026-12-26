/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} Kind;

typedef struct {
    u8 pad0[0x50];
    Kind *f50;
    u8 pad54[0x41C];
} PlayerCameraRecord;

typedef struct {
    vu0_q position;
    vu0_q f10;
    u8 pad20[0x1E0];
    vu0_q f200;
    u8 pad210[0x180];
    vu0_q f390;
} View;

typedef struct {
    u8 pad0[0x26E4];
    s32 weapon_record;
} Owner;

typedef struct {
    vu0_q muzzle;
    vu0_q shot_vector;
    vu0_q aim_point;
    vu0_q target_point;
    u8 pad40[0x8];
    Owner *owner;
    s32 target_uid;
    u8 pad50[0x10];
    Moby *target;
    View *f64;
} HeroGunPvars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x14];
    u16 mode_flags;
    u8 pad36[0x76];
    HeroGunPvars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x14];
    f32 aim_height;
} Shape;

typedef struct {
    u8 pad0[0x120];
    vu0_q velocity;
} Motion;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x8];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q position;
    u8 padB0[0x510];
    vu0_q gun_forward;
    u8 pad5D0[0x142C];
    Moby *lock_target;
    u8 pad1A00[0x10];
    vu0_q f1A10;
    f32 lock_progress;
    u8 pad1A24[0x5C];
    vu0_q aim_point;
    u8 pad1A90[0x50];
    s32 view_mode;
    u8 pad1AE4[0x24];
    f32 aim_marker_pulse_phase;
    s32 aim_marker_fade_frames;
    u8 pad1B10[0xABC];
    s32 state;
    u8 pad25D0[0x4];
    s32 state_type;
    u8 pad25D8[0x88];
    u8 weapon_lowered;
    u8 pad2661[0xC];
    u8 is_local;
    u8 pad266E[0x682];
    vu0_q view_camera_basis;
    u8 pad2D00[0x120];
    f32 health;
    u8 pad2E24[0xD8];
    View *view_camera;
};

extern s32 multiplayer_match_mode;
extern s32 guber_uid_none;
extern PlayerCameraRecord cameras[];

extern s32 color_mix_pal(s32, s32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern Shape *moby_get_damage_vars_pal(Moby *);
extern s32 moby_guber_uid(Moby *);
extern s32 func_00526388(Hero *);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_L01_005DC118(s32);
extern void target_marker_add(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 hud_pulse_color(f32 *, s32 *, s32, f32);
extern Moby *weapon_target_get(Hero *, HeroGunPvars *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);
extern Moby *weapon_target_get_with_history(Hero *, HeroGunPvars *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The square of a vector's length. */
static __inline__ f32 length_squared(vu0_q v) {
    return dot(v, v);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(d, d), vu0_ones(), acc), saved));
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Whether a point is nearer to the camera than the hero is. */
static __inline__ s32 is_nearer(vu0_q point, Hero *hero) {
    s32 r = length_squared(vu0_sub_xyz(point, hero->view_camera->position)) < length_squared(vu0_sub_xyz(hero->position, hero->view_camera->position));

    return r;
}

/* Whether a point lies between the camera and the hero, so that it is no target. */
static __inline__ s64 is_before(vu0_q point, Hero *hero) {
    s32 r = is_nearer(point, hero);

    return r;
}

static __inline__ s32 number_of(Hero *hero) {
    return hero->methods->f4C(hero);
}

static __inline__ s32 kind_in(PlayerCameraRecord *slots, Hero *hero) {
    return slots[number_of(hero)].f50->f86;
}

/* Shows the gun's beam in a colour, on the machine whose player holds it. */
static __inline__ void show_beam(Hero *hero, Moby *moby, s32 color, vu0_q *end, s32 kind, f32 size) {
    if (hero->is_local != 0) {
        target_marker_add(number_of(hero), moby, color, size, end, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* Whether the hero is about to fire. */
#define IS_FIRING(hero) ((hero)->health > 0.0f && (hero)->state != 0x17 && (hero)->state != 0x18 && (hero)->state != 0x19 && (hero)->state != 0x1A)

/* Aims the hero's gun: where the shot goes, the target it is drawn to and the beam that shows it. */
void hero_gun_aim_update(Moby *moby, Hero *hero) {
    Moby *target = 0;
    HeroGunPvars *vars = moby->vars;
    s32 mod_count;
    f32 lock_threshold;

    vars->shot_vector = vu0_scale_xyz(unit_of(moby->basis[1]), vu0_const_x(0xBF800000));
    mod_count = alpha_mod_installed_count(vars->owner->weapon_record, 2, 3);
    lock_threshold = 0.92f - mod_count * 0.046f;
    if (multiplayer_match_mode == 1) {
        lock_threshold = 0.9f - mod_count * 0.0449999981f;
    }
    if (hero->view_mode != 0 && hero->is_local != 0) {
        vu0_q from = vars->muzzle;
        vu0_q aim = hero->aim_point;
        vu0_q spread;

        if ((u8)is_nearer(aim, hero)) {
            aim = vu0_add_xyz(hero->view_camera->position, vu0_scale_xyz(hero->view_camera->f390, vu0_const_x(0x41F00000)));
        }
        aim = vu0_add_xyz(aim, vu0_scale_xyz(vu0_sub_xyz(vars->f64->f10, moby->position), vu0_const_x(0xBEB33333)));
        vector_random_speed_pal(&spread, 0.0f, 0.3f);
        vars->aim_point = vu0_add_xyz(aim, spread);
        vars->shot_vector = vu0_sub_xyz(vars->aim_point, from);
        if (IS_FIRING(hero) && kind_in(cameras, hero) != 0x17 && kind_in(cameras, hero) != 0x13 && kind_in(cameras, hero) != 0x14 && (hero->is_local == 0 || func_L01_005DC118(number_of(hero)) == 0)) {
            if (hero->lock_progress > lock_threshold && (multiplayer_match_mode == 1 || mod_count > 0)) {
                s32 ahead;

                target = hero->lock_target;
                ahead = dot(vu0_sub_xyz(target->position, hero->position), hero->f20) >= 0.0f;
                show_beam(hero, moby, hud_pulse_color(&hero->aim_marker_pulse_phase, &hero->aim_marker_fade_frames, ahead, 150.0f), 0, 0x56, 0.7f);
            } else {
                show_beam(hero, moby, hud_pulse_color(&hero->aim_marker_pulse_phase, &hero->aim_marker_fade_frames, 0, 150.0f), 0, 0x56, 0.7f);
                if (dot(vars->shot_vector, moby->basis[1]) > 0.0f) {
                    vars->shot_vector = vu0_resize_copy(hero->view_camera->f200, 20.0f);
                } else {
                    vars->shot_vector = vu0_resize_copy(vars->shot_vector, 20.0f);
                }
            }
        }
    } else {
        vars->shot_vector = vu0_resize_copy(hero->gun_forward, 20.0f);
        if (hero->state_type == 0xF) {
            if (dot(vars->shot_vector, hero->view_camera_basis) <= 0.4f) {
                vars->shot_vector = vu0_scale_xyz(hero->view_camera_basis, vu0_const_x(0x41A00000));
            }
        }
        if (multiplayer_match_mode == 1) {
            target = weapon_target_get(hero, vars, &vars->shot_vector, 0.05235988f, 0.05235988f, 35.0f, 0.7853982f, 0.610865235f, 0, 0);
        } else {
            target = weapon_target_get_with_history(hero, vars, &vars->shot_vector, 0.5235988f, 1.0471976f, 40.0f, 0.31415927f, 0.31415927f, 0, 0);
        }
    }
    if (hero->weapon_lowered != 0) {
        vars->shot_vector = vu0_resize_copy(moby->basis[1], -20.0f);
        target = 0;
    }
    if (target != 0 && (target->mode_flags & 0x1000)) {
        Shape *shape;
        Motion *motion;
        s64 before;

        vars->target_point = target->position;
        shape = moby_get_damage_vars_pal(target);
        if (shape != 0) {
            vars->target_point = vu0_add_xyz(vars->target_point, vu0_scale_xyz(target->basis[2], vu0_load_x(shape->aim_height)));
        }
        motion = moby_get_motion_vars_pal(target);
        before = is_before(vars->target_point, hero);
        if (!before && IS_FIRING(hero) && (hero->is_local == 0 || func_L01_005DC118(number_of(hero)) == 0)) {
            f32 share = (hero->lock_progress - lock_threshold) / (1.0f - lock_threshold);
            s32 color;
            s32 visible;
            vu0_q lead;

            share = share < 1.0f ? share : 1.0f;
            share = share > 0.0f ? share : 0.0f;
            if (func_00526388(hero)) {
                color = color_mix_pal(0xFF0FFFFF, 0xFF0F0FFF, share);
            } else {
                color = 0xFF0F0FFF;
            }
            visible = 1;
            if (hero->view_mode == 0) {
                if (dot(hero->view_camera_basis, unit_of(vu0_sub_xyz(vars->target_point, moby->position))) < 0.0f) {
                    visible = 0;
                }
            }
            if (visible && (multiplayer_match_mode == 1 || mod_count > 0)) {
                f32 size = fabs_asm(0.9f - ratio(distance(hero->view_camera->position, vars->target_point), 150.0f) * 0.65f);

                show_beam(hero, moby, color, &vars->target_point, 0x26, size);
            }
            lead = vu0_zero_r();
            if (shape != 0) {
                lead = hero->f1A10;
            }
            if (hero->view_mode == 0 && motion != 0 && length_squared(motion->velocity) > 0.0f) {
                lead = motion->velocity;
            }
            {
                f32 part = 0.8f;
                f32 k = ratio(distance(vars->muzzle, vars->target_point), 1.4000001f) * part;

                vars->target_point = vu0_add_xyz(vars->target_point, scaled(lead, k));
            }
        }
        if (!before) {
            vars->shot_vector = vu0_resize_copy(vu0_sub_xyz(vars->target_point, vars->muzzle), 20.0f);
            vars->target_uid = moby_guber_uid(target);
            vars->target = target;
            return;
        }
    }
    vars->target_uid = guber_uid_none;
    vars->target = 0;
}
