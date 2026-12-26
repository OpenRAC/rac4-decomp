/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad000[0x10];
    vu0_q position;
    u8 state;
    u8 pad021[2];
    u8 alpha;
    u8 pad024[0x48 - 0x24];
    f32 anim_speed;
    u8 pad04C[0x55 - 0x4C];
    u8 anim_flags;
    u8 pad056[0x69 - 0x56];
    u8 substate;
    u8 pad06A[0xAC - 0x6A];
    struct CarrierUpdateVars *vars;
    u8 pad0B0[0xBE - 0xB0];
    u8 fBE;
    u8 pad0BF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    u8 pad38[0x64 - 0x38];
    s32 loop_sound;
    u8 pad68[0x7C - 0x68];
    s32 idle_anim;
    s32 attack_anim;
    s32 f84;
    s32 f88;
    s32 attack_anim_blend;
    f32 attack_anim_speed;
} CarrierRiderSettings;

typedef struct CarrierUpdateVars {
    u8 pad000[0x148];
    s32 stop_frames;
    s32 launch_interval;
    s32 after_wave_frames;
    u8 pad154[0x166 - 0x154];
    u8 f166;
    u8 pad167[0x16A - 0x167];
    u8 f16A;
    u8 pad16B[0x170 - 0x16B];
    Moby *rider;
    CarrierRiderSettings *config;
    u8 pad178[0x188 - 0x178];
    s32 f188;
    u8 pad18C[0x190 - 0x18C];
    s32 wait_timer;
    s32 f194;
    u8 pad198[0x1C8 - 0x198];
    s32 sound_handle;
    u8 pad1CC[0x1D0 - 0x1CC];
    void *spawn_wave;
    u8 wave_done;
    u8 pad1D5[0x1DE - 0x1D5];
    u8 rider_effect_pending;
    u8 arrival_effect_done;
    u8 pad1E0[0xD70 - 0x1E0];
    vu0_q position;
    vu0_q angle;
} CarrierUpdateVars;

typedef struct {
    u8 pad000[0x120];
    vu0_q carry_velocity;
} CarrierRiderMotion;

extern s32 timer_tick_pal(s32 *);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(void *);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern CarrierRiderMotion *moby_get_motion_vars_pal(void *);
extern s32 sound_is_playing_on_moby_pal(void *, s16);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 carrier_take_rider(Moby *, CarrierUpdateVars *);
extern void carrier_init(Moby *, CarrierUpdateVars *);
extern void carrier_sync_rider(Moby *, CarrierUpdateVars *);
extern s32 carrier_is_triggered(Moby *, CarrierUpdateVars *);
extern void carrier_hover_offsets(Moby *, CarrierUpdateVars *, f32 *, f32 *, f32 *);
extern void carrier_start_path(Moby *, CarrierUpdateVars *);
extern f32 carrier_get_path_length(Moby *, CarrierUpdateVars *, f32);
extern s32 carrier_follow_path(Moby *, CarrierUpdateVars *);
extern void carrier_queue_jet_draw(Moby *, CarrierUpdateVars *, vu0_q *);
extern void carrier_finish_run(Moby *, s32);
extern void func_L01_0048F5A0(Moby *, CarrierUpdateVars *);
extern s32 moby_sync_linked_health(Moby *, CarrierUpdateVars *);
extern void rig_joints_aim(Moby *, CarrierUpdateVars *);
extern void carrier_fire_guns(Moby *, CarrierUpdateVars *);
extern void carrier_play_start_sound(Moby *, CarrierUpdateVars *);
extern void carrier_animate_joints(Moby *, CarrierUpdateVars *);
extern void carrier_launch_wave_unit(Moby *, CarrierUpdateVars *);
extern void carrier_play_second_sound(Moby *, CarrierUpdateVars *, s32);
extern void carrier_animate_joints_compact(Moby *, CarrierUpdateVars *);
extern s32 spawn_effect_class_dispatch(s32 *, void *, void *, void *, s32, s32, s32);
extern s32 spawn_wave_is_finished(void *);
extern void moby_set_mode_level(Moby *, s32);
extern s32 D_221280[2];

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, a, b;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    a = sx * sy;
    b = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * (a) - cx * sz, cx * cz + a * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(b * cz + sx * sz, -cz * sx + b * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ s32 entered_substate(Moby *moby) {
    if (!(moby->fBE & 2)) {
        moby->fBE |= 2;
        return 1;
    }
    return 0;
}

static __inline__ s32 entered_state(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void keep_sound(CarrierUpdateVars *vars) {
    if (vars->config->loop_sound >= 0 && !sound_is_playing_on_moby_pal(vars->rider, vars->sound_handle)) {
        vars->sound_handle = sound_play_moby_pal(vars->config->loop_sound, 4, vars->rider);
    }
}

static __inline__ void save_angle(CarrierUpdateVars *vars, const f32 *angle) {
    vars->angle = *(const vu0_q *)angle;
}

static __inline__ void place(Moby *moby, const vu0_q *position, const vu0_q *angle) {
    moby->position = *position;
    *(vu0_q *)moby->angle = *angle;
}

/* Updates a carrier that flies between waypoints with a rider on it: picks the rider's animation, waits, moves and attacks, then adds the hover motion and keeps the rider in place. */
void carrier_update(Moby *moby) {
    vu0_q saved;
    f32 lift, pitch, roll;
    CarrierUpdateVars *vars = moby->vars;
    CarrierRiderMotion *walker;
    s32 result;

    if (moby->state == 0) {
        carrier_init(moby, vars);
        return;
    }
    if (moby_sync_linked_health(moby, vars)) {
        return;
    }
    saved = moby->position;
    place(moby, &vars->position, &vars->angle);
    switch (moby->substate) {
    case 0:
    case 5:
        break;
    case 1:
        if (entered_substate(moby)) {
            moby_set_anim(vars->rider, vars->config->idle_anim, 0x8, 0.0f);
            vars->rider->anim_speed = 1.0f;
        }
        break;
    case 2:
        if (entered_substate(moby)) {
            moby_set_anim(vars->rider, vars->config->attack_anim, 4, vars->config->attack_anim_blend);
            vars->rider->anim_speed = vars->config->attack_anim_speed;
        }
        carrier_fire_guns(moby, vars);
        break;
    case 3:
        if (entered_substate(moby)) {
            moby_set_anim(vars->rider, vars->config->f84, 0x8, 0.0f);
            vars->rider->anim_speed = 1.0f;
            if (vars->config->f88 >= 0) {
                sound_play_moby_pal(vars->config->f88, 0, vars->rider);
            }
        }
        if (vars->rider->anim_flags & 2) {
            moby_set_mode_level(moby, 1);
            moby_set_anim(vars->rider, vars->config->idle_anim, 0, 0.0f);
        }
        break;
    case 4:
        if (entered_substate(moby)) {
            func_L01_0048F5A0(moby, vars);
            return;
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (!carrier_is_triggered(moby, vars)) {
            return;
        }
        if (!carrier_take_rider(moby, vars)) {
            moby_delete_pal(moby);
            return;
        }
        carrier_play_second_sound(moby, vars, 1);
        func_00474368(moby, 1, 1);
        vars->f188 = 0;
        carrier_start_path(moby, vars);
        vars->rider_effect_pending = 1;
        break;
    case 2:
        keep_sound(vars);
        result = carrier_follow_path(moby, vars);
        if (result && vars->f188 == 0) {
            if (vars->stop_frames > 0) {
                func_00474368(moby, 3, -1);
                vars->wait_timer = vars->stop_frames + 60;
            } else {
                carrier_start_path(moby, vars);
            }
        } else if (result == 2) {
            CarrierRiderSettings *config = vars->config;

            if (vars->spawn_wave) {
                carrier_play_start_sound(moby, vars);
            }
            func_00474368(moby, 3, -1);
            vars->wait_timer = vars->stop_frames + 60;
            vars->f194 = vars->f166 % config->f34;
        }
        break;
    case 3:
        keep_sound(vars);
        if (timer_tick_pal(&vars->wait_timer)) {
            if (vars->spawn_wave == 0 || vars->wave_done || spawn_wave_is_finished(vars->spawn_wave)) {
                vars->wave_done = 1;
                carrier_start_path(moby, vars);
            } else {
                carrier_launch_wave_unit(moby, vars);
                if (!spawn_wave_is_finished(vars->spawn_wave)) {
                    vars->wait_timer = vars->launch_interval;
                } else {
                    vars->wave_done = 1;
                    vars->wait_timer = vars->after_wave_frames;
                }
            }
        }
        break;
    case 4:
        if (entered_state(moby)) {
            vars->arrival_effect_done = 0;
        }
        keep_sound(vars);
        result = carrier_follow_path(moby, vars);
        if (vars->f16A) {
            if (result && vars->rider->alpha == 0) {
                carrier_finish_run(moby, 1);
                return;
            }
            if (carrier_get_path_length(moby, vars, 16.0f) < 15.0f && !vars->arrival_effect_done) {
                spawn_effect_class_dispatch(D_221280, vars->rider, &vars->rider->position, vars->rider->angle, 0, 0, 1);
                vars->arrival_effect_done = 1;
            }
        }
        break;
    case 5:
    case 6:
        break;
    }
    vars->position = moby->position;
    save_angle(vars, moby->angle);
    carrier_hover_offsets(moby, vars, &lift, &pitch, &roll);
    moby->position = vu0_add_z(moby->position, vu0_load_x(lift));
    moby->angle[0] = angle_add_pal(moby->angle[0], pitch);
    moby->angle[1] = angle_add_pal(moby->angle[1], roll);
    euler_basis(moby, moby->angle);
    carrier_queue_jet_draw(moby, vars, &saved);
    carrier_animate_joints(moby, vars);
    carrier_animate_joints_compact(moby, vars);
    rig_joints_aim(moby, vars);
    if (vars->rider) {
        if (moby->state != 1) {
            carrier_sync_rider(moby, vars);
        }
        walker = moby_get_motion_vars_pal(vars->rider);
        if (walker) {
            walker->carry_velocity = vu0_sub_xyz(moby->position, saved);
        }
        if (vars->rider_effect_pending) {
            vars->rider_effect_pending = 0;
            spawn_effect_class_dispatch(D_221280, vars->rider, &vars->rider->position, vars->rider->angle, 0, 0, 0);
        }
    }
}
