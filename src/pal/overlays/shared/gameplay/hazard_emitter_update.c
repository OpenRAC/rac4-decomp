/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Shape {
    char _p0[0x10];
    s32 collision_data;
    char _p14[0x10];
    f32 scale;
} Shape;
typedef struct Vars {
    char _p0[0x76];
    s16 down_frames;
    char _p78[0x98];
    vu0_q tip_position;
    char _p120[0x460];
    s32 max_height_percent;
    s32 max_radius_percent;
    char _p588[0xC];
    s32 f594;
    f32 radius;
    f32 height;
    f32 blend;
    char _p5A4[0x4];
    s16 sound_handle;
    u8 disabled;
    char _p5AB[1];
    Moby *attached;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q position;
    u8 state;
    char _p21[3];
    Shape *class_data;
    char _p28[0x3F];
    u8 f67;
    char _p68[2];
    u16 state_frames;
    char _p6C[4];
    f32 scale;
    char _p74[0x24];
    s32 collision;
    char _p9C[0x10];
    Vars *pvars;
    char _pB0[0xE];
    u8 fBE;
};
typedef struct Sound {
    char _p0[0x10];
    u8 is_playing;
    char _p11[0xB];
    Moby *moby;
} Sound;

s32 hazard_emitter_reactivate_requested = 0;
extern s32 D_L01_00222B98;
extern s32 D_221280;
extern u8 D_L01_003AB700[];
extern void hazard_emitter_init(Moby *);
extern void moby_set_phase(Moby *, s32);
extern Sound *sound_from_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void sound_stop_handle(s16);
extern void hazard_emitter_damage_nearby(Moby *);
extern void hazard_emitter_spin_spheres(Moby *);
extern void hazard_emitter_draw(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 func_L01_005A5078(Moby *, s32, void *);
extern void moby_emit_drifting_volume_particles(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern void moby_update_tint(Moby *, s32);
extern void moby_update_bounds(Moby *);

static inline s32 first_time(Moby *moby, s32 bit) {
    if ((moby->fBE ^ bit) & bit) {
        moby->fBE |= bit;
        return 1;
    }
    return 0;
}

static inline s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);
    if (sound != 0 && moby == sound->moby) {
        alive = sound->is_playing != 0;
    }
    return alive;
}

static inline s32 first_time_in_mode(Moby *moby, s32 bit) {
    if (!(moby->fBE & bit)) {
        moby->fBE |= bit;
        return 1;
    }
    return 0;
}

// Runs one tick of a two-part device: it opens, idles, closes, waits, sounds its alarm, and its attached object follows.
void hazard_emitter_update(Moby *moby) {
    Vars *vars = moby->pvars;
    if (vars == 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        hazard_emitter_init(moby);
        return;
    case 1:
        if (first_time(moby, 1)) {
            vars->radius = 0.0f;
            vars->height = 0.0f;
            moby_set_phase(moby, 1);
            if (vars->attached != 0) {
                vars->attached->collision = vars->attached->class_data->collision_data;
            }
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby_pal(0, 4, moby);
        }
        hazard_emitter_damage_nearby(moby);
        switch (moby->f67) {
        case 1:
            if (first_time_in_mode(moby, 0x20)) {
                vars->blend = 0.0f;
            }
            vars->blend += 0.05882353f;
            if (vars->blend >= 1.0f) {
                vars->blend = 1.0f;
                moby_set_phase(moby, 2);
            }
            vars->height = vars->blend * vars->max_height_percent / 100.0f;
            break;
        case 2:
            if (first_time_in_mode(moby, 0x20)) {
                vars->blend = 0.0f;
            }
            vars->blend += 0.05882353f;
            if (vars->blend >= 1.0f) {
                vars->blend = 1.0f;
                func_00474368(moby, 2, -1);
            }
            vars->radius = vars->blend * vars->max_radius_percent / 100.0f;
            break;
        }
        hazard_emitter_spin_spheres(moby);
        callback_list_append_pal(&D_L01_00222B98, hazard_emitter_draw, moby);
        if (vars->down_frames > 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (first_time(moby, 1)) {
            vars->radius = vars->max_radius_percent / 100.0f;
            vars->height = vars->max_height_percent / 100.0f;
        }
        hazard_emitter_spin_spheres(moby);
        callback_list_append_pal(&D_L01_00222B98, hazard_emitter_draw, moby);
        hazard_emitter_damage_nearby(moby);
        if (vars->down_frames > 0) {
            func_00474368(moby, 3, -1);
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby_pal(0, 4, moby);
        }
        break;
    case 3:
        if (first_time(moby, 1)) {
            sound_stop_handle(vars->sound_handle);
            vars->sound_handle = -1;
            sound_play_moby_pal(1, 0, moby);
            vars->blend = 0.0f;
        }
        vars->blend += 0.083333336f;
        if (vars->blend >= 1.0f) {
            vars->blend = 1.0f;
            vars->height = 0.0f;
            vars->radius = 0.0f;
            if (vars->disabled) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 4, -1);
            }
            if (vars->attached != 0) {
                vars->attached->collision = 0;
            }
        }
        vars->radius = vars->max_radius_percent * (1.0f - vars->blend) / 100.0f;
        vars->height = vars->max_height_percent * (1.0f - vars->blend) / 100.0f;
        hazard_emitter_spin_spheres(moby);
        callback_list_append_pal(&D_L01_00222B98, hazard_emitter_draw, moby);
        break;
    case 4:
        if (first_time(moby, 1)) {
            vars->down_frames = 0x2EE;
        }
        if (!func_L01_005A5078(moby, 1, D_L01_003AB700)) {
            func_00474368(moby, 5, -1);
        }
        if (hazard_emitter_reactivate_requested != 0) {
            func_00474368(moby, 1, -1);
            vars->down_frames = 0;
            hazard_emitter_reactivate_requested = 0;
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby_pal(4, 4, moby);
        }
        break;
    case 5:
        if (first_time(moby, 1)) {
            vars->f594 = 0;
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby_pal(4, 4, moby);
        }
        if (moby->state_frames == 0xC8) {
            sound_play_moby_pal(2, 0, moby);
        }
        if (++moby->state_frames == 0xFA) {
            sound_stop_handle(vars->sound_handle);
            vars->sound_handle = -1;
            func_00474368(moby, 1, -1);
        }
        if (vars->down_frames > 0) {
            func_00474368(moby, 4, -1);
        }
        moby_emit_drifting_volume_particles(&D_221280, moby, 0, 0xFFFF, 0xFF804020, 2, 3, 1.0f);
        break;
    case 6:
        break;
    }
    moby_update_tint(moby, 0);
    vars->tip_position = moby->position;
    vars->tip_position = vu0_add_z(vars->tip_position, vu0_float_x(vars->height + 1.0f));
    if (vars->attached != 0) {
        vars->attached->position = vars->tip_position;
        vars->attached->scale = vars->attached->class_data->scale * vars->radius * 0.9f;
        moby_update_bounds(vars->attached);
    }
}
