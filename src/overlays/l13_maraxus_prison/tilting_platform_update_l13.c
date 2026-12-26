/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q rotation;
    u8 pad20[0x20];
    f32 angle[4];
    f32 speed[4];
    f32 rise;
    s32 rise_delay;
    s32 sound;
    s32 f6C;
    vu0_q sunk_position;
    vu0_q home_position;
} Vars;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
} MobyModel;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    MobyModel *model;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x34];
    u16 state_frames;
    u8 pad6C[0x2C];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad00[0x10];
    u8 playing;
    u8 pad11[0xB];
    Moby *owner;
} SoundSlot;

extern void tilting_platform_init_l13(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_add_joint_modifier(Moby *, s32, Vars *);
extern void moby_remove_joint_modifier(Moby *, Vars *);
extern SoundSlot *sound_from_handle(s16);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void sound_stop_moby_voices(Moby *, s32);
extern f32 angle_spring_step(f32 *, f32, f32 *, f32, f32, f32, s32);

/* Builds a vector from four floats. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* Returns the quaternion of the rotation given by three angles. */
static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    vu0_sin_cos(angle[0] * 0.5f, sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1] * 0.5f, sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2] * 0.5f, sc, vf15);
    sz = sc[0];
    cz = sc[1];
    cxsz = cx * sz;
    sxcz = sx * cz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* Whether a sound slot still plays a sound of this object. */
static __inline__ s32 is_playing(Moby *moby, s16 id) {
    s32 playing = 0;
    SoundSlot *sound = sound_from_handle(id);

    if (sound != NULL && moby == sound->owner) {
        playing = sound->playing != 0;
    }
    return playing;
}

/* Whether the state is new: only the first call after a change says so. */
static __inline__ s32 entered_state(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Updates the platform: rises to its place after a delay, then turns level about one of two axes with a sound, and counts the frames of each state. */
void tilting_platform_update_l13(Moby *moby) {
    Vars *vars = moby->vars;
    f32 *angles;

    if (vars == NULL) {
        return;
    }
    switch (moby->state) {
    case 0:
        tilting_platform_init_l13(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->fBE & 4) {
            moby_add_joint_modifier(moby, 0, vars);
            vars->rotation = euler_quat(vars->angle);
            vars->rise = 0.0f;
            moby->f31 = 1;
            moby->flags &= 0xFFFE;
            moby->collision = moby->model->collision;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->rise_delay < moby->state_frames) {
            vars->rise += 0.010000001f;
            moby->pos = vu0_add_xyz(vars->sunk_position, vu0_scale_xyz(vu0_sub_xyz(vars->home_position, vars->sunk_position), vu0_float_x(vars->rise)));
            if (!is_playing(moby, vars->sound)) {
                vars->sound = sound_play_moby(0, 4, moby);
            }
            if (vars->rise >= 1.0f) {
                vars->sound = -1;
                sound_stop_moby_voices(moby, 1);
                vars->rise = 1.0f;
                moby->pos = vars->home_position;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby->state_frames > 20) {
            if (!is_playing(moby, vars->sound)) {
                vars->sound = sound_play_moby(1, 4, moby);
            }
            angle_spring_step(&vars->angle[1], 0.0f, &vars->speed[1], 0.003f, 0.0f, 0.0f, 0);
            angles = vars->angle;
            vars->angle[0] = 0.0f;
            vars->angle[2] = 0.0f;
            if (fabs_asm(vars->angle[1]) <= 0.05f) {
                vars->sound = -1;
                sound_stop_moby_voices(moby, 1);
                vars->angle[1] = 0.0f;
                moby_set_state(moby, 6, -1);
            }
            vars->rotation = euler_quat(angles);
        }
        break;
    case 5:
        if (moby->state_frames > 90) {
            angle_spring_step(&vars->angle[0], 0.0f, &vars->speed[0], 0.003f, 0.0f, 0.0f, 0);
            angles = vars->angle;
            vars->angle[1] = 0.0f;
            vars->angle[2] = 0.0f;
            if (fabs_asm(vars->angle[0]) <= 0.05f) {
                vars->angle[0] = 0.0f;
                moby_set_state(moby, 6, -1);
            }
            vars->rotation = euler_quat(vars->angle);
        }
        break;
    case 6:
        if (entered_state(moby)) {
            moby_remove_joint_modifier(moby, vars);
        }
        break;
    }
    moby->state_frames++;
}
