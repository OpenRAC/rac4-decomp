/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x50];
    u8 motion[0x3C];
    s32 f8C;
    vu0_q start_pos;
    vu0_q start_rot;
    s32 cuboid;
    f32 travel_frames;
    f32 progress;
    s16 new_class_id;
    u8 at_end;
    u8 one_way;
    s8 anim_start;
    s8 anim_leave_start;
    s8 anim_end;
    s8 anim_leave_end;
    u8 triggered;
    u8 rider_frames;
    u8 sound;
    u8 looped;
    s32 handle;
    s32 padCC;
    f32 fD0;
    f32 fD4;
    f32 wobble_tilt_phase;
    f32 wobble_direction_phase;
    f32 last_z;
    s32 glow_timer;
} Vars;

typedef struct {
    vu0_q bounding_sphere;
    vu0_q pos;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0x12];
    s32 f48;
    u8 pad4C[8];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0xA];
    s32 color;
    u8 pad64[0x48];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x31];
    vu0_q rot;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x23C];
    Moby *ground;
    s32 ground_frames;
    u8 pad2F4[0xA];
    s16 airborne_frames;
} Hero;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x30];
    vu0_q rot;
} Cuboid;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0xB];
    Moby *owner;
} Sound;

extern Hero *first_hero;
extern s32 D_00222418;
extern Cuboid *level_cuboids;

extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void moby_set_anim_frame_pal(Moby *, s32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_wobble_pal(Moby *, f32 *, f32 *, f32, f32, f32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern void joint_set_turn_between_angles(void *, vu0_q, vu0_q *, vu0_q *);
extern s32 cuboid_platform_get_nearer_end(Moby *);
extern void platform_emit_sparks(Moby *);
extern void platform_emit_waiting_sparks(Moby *);
extern void cuboid_platform_draw_glow(void *);
extern void moby_change_class_keep_scale_l07(Moby *, s32);
extern void moby_lerp_to_cuboid(Moby *, vu0_q *, vu0_q *, s32, f32);

/* *out = *in. */
static __inline__ void vec_copy(vu0_q *out, const vu0_q *in) {
    *out = *in;
}

/* Whether this is the first update in the state. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 is_triggered(Moby *moby) {
    return moby->fBE & 4;
}

static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b))), saved));
}

/* Stops the sound if the object still owns it. */
static __inline__ void stop_sound(Moby *moby, s32 *handle) {
    Sound *sound = sound_from_handle(*handle);

    if (sound != 0 && moby == sound->owner && sound->active != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* The part of the way in one frame, of a time given in 60ths of a second. */
static __inline__ f32 per_frame(f32 frames, f32 full) {
    return 1.0f / ((frames * 5.0f + 2.0f) / full);
}

/* The place of a cuboid. */
static __inline__ vu0_q *cuboid_pos(s32 i) {
    return &level_cuboids[i].pos;
}

/* Whether the hero stands close under the platform on its way to the cuboid. */
static __inline__ s32 hero_below(Moby *moby, Vars *vars) {
    s32 under = 0;

    if (vec_z(moby->pos) >= vu0_lane_z(*cuboid_pos(vars->cuboid))) {
        if (distance_xy(&moby->pos, &first_hero->pos) < 3.5f) {
            if (((f32 *)&first_hero->pos)[2] < ((f32 *)&moby->pos)[2]) {
                if (((f32 *)&moby->pos)[2] < ((f32 *)&first_hero->pos)[2] + 3.0f) {
                    under = 1;
                }
            }
        }
    }
    return under;
}

/* The same on the way back, by the height the platform had last. */
static __inline__ s32 hero_below_last(Moby *moby, Vars *vars) {
    s32 under = 0;

    if (vars->last_z >= vu0_lane_z(vars->start_pos)) {
        if (distance_xy(&moby->pos, &first_hero->pos) < 3.5f) {
            if (vu0_lane_z(first_hero->pos) < vars->last_z) {
                if (vars->last_z < vu0_lane_z(first_hero->pos) + 3.0f) {
                    under = 1;
                }
            }
        }
    }
    return under;
}

/* Update of a platform that moves between its own place and a cuboid when it is triggered, when the hero has stood on
 * it for a while or when he is at the other end. It waits above a hero who stands under it. */
void cuboid_platform_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q prev_pos = moby->pos;
    Vec prev_rot;
    s32 ready;
    s32 hero_at_other_end;
    s32 blocked_by_hero;
    f32 period;

    prev_rot = *(Vec *)&moby->rot;
    if (first_hero->ground == moby && first_hero->ground_frames >= 2 && first_hero->airborne_frames <= 0) {
        vars->rider_frames = vars->rider_frames + 1;
    } else if (first_hero->ground != moby && vars->rider_frames != 0) {
        vars->rider_frames = vars->rider_frames - 1;
    }
    vars->rider_frames = vars->rider_frames < 9 ? vars->rider_frames : 8;
    switch (moby->state) {
    case 0:
        if (vars->cuboid == -1 && vars->anim_start == -1) {
            moby->flags |= 2;
            func_00474368(moby, 6, -1);
            return;
        }
        vars->progress = 0.0f;
        vars->f8C |= 1;
        vars->start_pos = moby->pos;
        vars->start_rot = moby->rot;
        moby_change_class_keep_scale_l07(moby, vars->new_class_id);
        vars->triggered = 0;
        if (vars->at_end != 0) {
            if (vars->cuboid != -1) {
                vec_copy(&moby->pos, &level_cuboids[vars->cuboid].pos);
                vec_copy(&moby->rot, &level_cuboids[vars->cuboid].rot);
            }
            if (vars->anim_end != -1) {
                moby_set_anim_frame_pal(moby, vars->anim_end, 0.0f);
            }
            func_00474368(moby, 3, -1);
            vars->fD0 = 0.0f;
            vars->fD4 = 0.0f;
            vars->wobble_tilt_phase = 0.0f;
            vars->wobble_direction_phase = 0.0f;
        } else {
            if (vars->anim_start != -1) {
                moby_set_anim_frame_pal(moby, vars->anim_start, 0.0f);
            }
            func_00474368(moby, 1, -1);
        }
        vars->last_z = ((f32 *)&moby->pos)[2];
        break;
    case 1:
        ready = 1;
        if (moby->anim_flags & 2) {
            if (vars->anim_start != -1 && moby->anim != vars->anim_start) {
                moby_set_anim(moby, vars->anim_start, 5, 0.0f);
            } else {
                moby->f48 = 0;
            }
        }
        if (vars->anim_start != -1 && moby->anim != vars->anim_start) {
            ready = 0;
        }
        hero_at_other_end = cuboid_platform_get_nearer_end(moby) == 0;
        if (ready && vars->triggered == 0 && (is_triggered(moby) || hero_at_other_end || vars->rider_frames >= 8)) {
            vars->triggered = 1;
            if (vars->anim_leave_start != -1 && moby->anim != vars->anim_leave_start) {
                moby_set_anim(moby, vars->anim_leave_start, 5, 0.0f);
            }
            func_00474368(moby, 2, -1);
        } else if (!is_triggered(moby) && vars->rider_frames == 0) {
            vars->triggered = 0;
        }
        platform_emit_waiting_sparks(moby);
        break;
    case 2:
        if (first_frame(moby)) {
            if (vars->looped != 0) {
                vars->handle = sound_play_moby_pal(vars->sound, 4, moby);
            } else {
                sound_play_moby_pal(vars->sound, 0, moby);
            }
        }
        blocked_by_hero = hero_below(moby, vars);
        if (blocked_by_hero == 0) {
            f32 step = vars->progress + per_frame(vars->travel_frames, 6.0f);

            vars->progress = step < 1.0f ? step : 1.0f;
            moby_lerp_to_cuboid(moby, &vars->start_pos, &vars->start_rot, vars->cuboid,
                              (1.0f - math_cos(vars->progress * 3.1415927f)) * 0.5f);
            if (moby->anim_flags & 2) {
                if (vars->anim_end != -1 && moby->anim != vars->anim_end) {
                    moby_set_anim(moby, vars->anim_end, 5, 0.0f);
                } else {
                    moby->f48 = 0;
                }
            }
        }
        vars->last_z = vu0_lane_z(moby->pos);
        if (vars->progress >= 1.0f) {
            if (vars->looped != 0) {
                stop_sound(moby, &vars->handle);
            }
            vars->progress = 1.0f;
            if (vars->one_way != 0) {
                func_00474368(moby, 5, -1);
            } else {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 3:
        ready = 1;
        if (moby->anim_flags & 2) {
            if (vars->anim_end != -1 && moby->anim != vars->anim_end) {
                moby_set_anim(moby, vars->anim_end, 5, 0.0f);
            } else {
                moby->f48 = 0;
            }
        }
        if (vars->anim_end != -1 && moby->anim != vars->anim_end) {
            ready = 0;
        }
        hero_at_other_end = cuboid_platform_get_nearer_end(moby) == 1;
        if (ready && vars->triggered == 0 && (is_triggered(moby) || hero_at_other_end || vars->rider_frames >= 8)) {
            vars->triggered = 1;
            if (vars->anim_leave_end != -1 && moby->anim != vars->anim_leave_end) {
                moby_set_anim(moby, vars->anim_leave_end, 5, 0.0f);
            }
            func_00474368(moby, 4, -1);
        } else if (!is_triggered(moby) && vars->rider_frames == 0) {
            vars->triggered = 0;
        }
        break;
    case 4:
        if (first_frame(moby)) {
            if (vars->looped != 0) {
                vars->handle = sound_play_moby_pal(vars->sound, 4, moby);
            } else {
                sound_play_moby_pal(vars->sound, 0, moby);
            }
        }
        blocked_by_hero = hero_below_last(moby, vars);
        if (blocked_by_hero == 0) {
            f32 step = vars->progress - per_frame(vars->travel_frames, 6.0f);

            vars->progress = step > 0.0f ? step : 0.0f;
            moby_lerp_to_cuboid(moby, &vars->start_pos, &vars->start_rot, vars->cuboid,
                              (1.0f - math_cos(vars->progress * 3.1415927f)) * 0.5f);
            vars->last_z = ((f32 *)&moby->pos)[2];
            if (moby->anim_flags & 2) {
                if (vars->anim_start != -1 && moby->anim != vars->anim_start) {
                    moby_set_anim(moby, vars->anim_start, 5, 0.0f);
                } else {
                    moby->f48 = 0;
                }
            }
        }
        if (vars->progress <= 0.0f) {
            if (vars->looped != 0) {
                stop_sound(moby, &vars->handle);
            }
            if (vars->one_way != 0) {
                func_00474368(moby, 5, -1);
            } else {
                func_00474368(moby, 1, -1);
            }
        }
        break;
    case 5:
        moby->flags |= 2;
        break;
    }
    moby_position_sine_bob(moby, &vars->fD0, &vars->fD4, 0.1f, 0.05f, vars->last_z);
    moby_wobble_pal(moby, &vars->wobble_tilt_phase, &vars->wobble_direction_phase, 0.05f, 0.02f, 0.02f);
    if (timer_tick_pal(&vars->glow_timer)) {
        vars->glow_timer = 50;
    }
    moby->color = color_mix_pal(0x80B0B000, 0x80303000, math_sin((f32)vars->glow_timer * 6.2831855f / (period = 50.0f)) * 0.5f + 0.5f);
    platform_emit_sparks(moby);
    callback_list_append_pal(&D_00222418, cuboid_platform_draw_glow, moby);
    if (moby->state < 5) {
        joint_set_turn_between_angles(vars->motion, vu0_sub_xyz(moby->pos, prev_pos), (vu0_q *)&prev_rot, &moby->rot);
    }
}
