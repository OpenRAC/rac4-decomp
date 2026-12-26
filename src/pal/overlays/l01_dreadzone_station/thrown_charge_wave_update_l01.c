/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} MobyClass;

typedef struct {
    u8 pad0[0x60];
    vu0_q velocity;
    s32 f70;
    f32 gravity;
    s32 fuse_frames;
    Moby *f7C;
    u8 pad80[0x8C - 0x80];
    f32 damage;
    s32 f90;
    s32 wave_timer;
    s32 f98;
    s32 f9C;
} ThrownChargeVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    void *pvars;
    u8 padB0[8];
    Moby *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 rotation[4];
};

typedef struct {
    u8 pad0[0x618];
    Moby *f618;
} StationBossVars;

typedef struct {
    s32 frames[4];
} WaveTimes;

extern WaveTimes thrown_charge_wave_times;
extern s32 D_00222B98;
extern s32 D_00222C50[2];
extern vu0_q D_00242480;
extern u8 *D_00298AB4[];

extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern void moby_update_bounds(Moby *);
extern s32 rand_int_pal(s32, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void shadow_blob_add(Moby *, f32, f32);
extern void moby_update_tint(void *, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Moby *moby_1c9e_spawn(Moby *, vu0_q *, f32, f32, s32, f32, f32, f32, u8, u8, s16, s16, vu0_q *);
extern void *charge_projectile_spawn(void *, vu0_q *, vu0_q *, s32, f32, f32, f32, f32);
extern void thrown_charge_set_state(Moby *, s32);
extern void impact_flash_sparks_spawn(Moby *, vu0_q, vu0_q);
extern void thrown_charge_draw_glow(Moby *);

/* Three rows from three angles. */
static __inline__ void euler_rows(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes, xy;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    moby->basis[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Throws the speed back from the surface that was hit; half of it is lost. */
static __inline__ void bounce(ThrownChargeVars *vars) {
    vars->velocity = vu0_from_quad(vector_reflect_off_plane(vars->velocity, D_00242480));
    vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
}

/* Adds to a point's height. */
static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

/* Whether the object is at or under a height. */
static __inline__ s32 is_below(Moby *moby, f32 height) {
    return vec_z(moby->position) < height;
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->fBE ^ 1) & 1;

    if (fresh != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether the fuse has run out, or is about to with the object near the ground. */
static __inline__ s32 is_over(Moby *moby, ThrownChargeVars *vars, f32 height) {
    s32 over = 0;

    if ((vars->fuse_frames < 25 && vu0_load_f(&((f32 *)&moby->position)[2]) < height + 0.35f) || vars->fuse_frames <= 0) {
        over = 1;
    }
    return over;
}

/* Updates a thrown charge: it flies, bounces off what it hits and beeps until its fuse runs out; then it blows up at
 * once, or lies on the ground, sends out waves at set times and is removed. */
void thrown_charge_wave_update_l01(Moby *moby) {
    ThrownChargeVars *vars = moby->pvars;
    f32 height;

    shadow_blob_add(moby, 0.5f, 0.0f);
    moby_update_tint(moby, 0);
    if (moby->f31 != 0) {
        vu0_q offset;
        vu0_q place;
        u8 *spark;

        vector_random_speed_pal(&offset, 0.0125f, 0.025f);
        place = vu0_add_xyz(vu0_scale_xyz(offset, vu0_const_x(0x40200000)), moby->position);
        spark = func_L00_0061AB40(&place, (vu0_q *)D_00222C50, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x4080FF, rand_int_pal(-1, -3), 0x7F, 0,
                                  63000.004f, 126000.01f, 0.0024f, 0);
        if (spark != 0) {
            spark[3] = 0x48;
            spark[2] = *D_00298AB4[0];
        }
    }
    switch (moby->state) {
    case 0: {
        vu0_q next;
        s32 held = vars->f7C && vars->f7C->collision;

        moby->rotation[0] = angle_add_pal(moby->rotation[0], 0.08377581f);
        moby->rotation[1] = angle_add_pal(moby->rotation[1], 0.22689281f);
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
        vars->velocity = vu0_add_z(vars->velocity, vu0_float_x(-vars->gravity));
        next = vu0_add_xyz(moby->position, vars->velocity);
        if (held) {
            vars->f7C->collision = 0;
        }
        if (moby->parent && moby->parent->class_id == 0x2510) {
            StationBossVars *owner = moby->parent->pvars;

            if (owner && owner->f618) {
                owner->f618->collision = 0;
                moby_update_bounds(owner->f618);
            }
        }
        if (coll_test_line(&moby->position, &next, 0, moby, 0)) {
            if (vars->f70) {
                if (vars->f90) {
                    if (vars->f98 == 0) {
                        sound_play_class_on_moby_pal(18, 0, moby, 0x2510);
                    } else if (vars->f98 == 1) {
                        sound_play_class_on_moby_pal(19, 0, moby, 0x2510);
                    } else if (vars->f98 >= 2) {
                        sound_play_class_on_moby_pal(20, 0, moby, 0x2510);
                    }
                    vars->f98++;
                    vars->f9C = 10;
                }
                bounce(vars);
            } else {
                vars->fuse_frames = vars->fuse_frames <= 100 ? vars->fuse_frames : 100;
                bounce(vars);
            }
        }
        if (held) {
            vars->f7C->collision = vars->f7C->class_data->collision;
        }
        if (moby->parent && moby->parent->class_id == 0x2510) {
            StationBossVars *owner = moby->parent->pvars;

            if (owner && owner->f618) {
                owner->f618->collision = owner->f618->class_data->collision;
                moby_update_bounds(owner->f618);
            }
        }
        height = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f) + 0.16f;
        if ((u8)is_below(moby, height)) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(height));
        }
        timer_tick_pal(&vars->fuse_frames);
        if ((u8)is_over(moby, vars, height)) {
            thrown_charge_set_state(moby, 1);
        }
        break;
    }
    case 1:
        if (vars->f70) {
            explosion_spawn(moby->position, 0, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 5.0f, 1.0f,
                          0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222C50);
        } else {
            moby_1c9e_spawn(moby->parent, &moby->position, 1.0f, 2.0f, 0x100, (u8)vars->damage, 1.0f, 14.6f, 0x7F, 0, 100, 150, NULL);
            impact_flash_sparks_spawn(moby, moby->basis[0], moby->basis[2]);
        }
        if (vars->f90 == 0) {
            sound_play_moby_pal(0, 0, moby);
        } else {
            sound_play_class_on_moby_pal(10, 0, moby, 0x2510);
        }
        if (vars->f90 == 0) {
            moby_delete_pal(moby);
        } else {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2: {
        WaveTimes times = thrown_charge_wave_times;
        s32 i;

        if (enter_state(moby)) {
            vars->wave_timer = 17;
            *(vu0_q *)moby->rotation = *(vu0_q *)D_00222C50;
            euler_rows(moby, moby->rotation);
        }
        height = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f) + 0.16f;
        if ((u8)is_below(moby, height)) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(height));
        } else {
            moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3CA3D70B));
        }
        for (i = 0; i < 4; i++) {
            if (vars->wave_timer - times.frames[i] >= -2 && vars->wave_timer - times.frames[i] <= 2) {
                if (vars->wave_timer == times.frames[i]) {
                    sound_play_class_on_moby_pal(2, 0, moby, 0x2510);
                }
                callback_list_append_pal(&D_00222B98, thrown_charge_draw_glow, moby);
            }
        }
        if (timer_tick_pal(&vars->wave_timer)) {
            vu0_q place = moby->position;

            raise(&place, vu0_const_x(0x3F000000));
            charge_projectile_spawn(moby, (vu0_q *)D_00222C50, &place, 1, 1.0f, 15.0f, 40.0f, vars->damage);
            func_00474368(moby, 1, -1);
        }
        break;
    }
    case 3:
        if (enter_state(moby)) {
            vars->wave_timer = 833;
            moby->mode_flags |= 0x41;
        }
        if (timer_tick_pal(&vars->wave_timer)) {
            moby_delete_pal(moby);
        }
        break;
    }
}
