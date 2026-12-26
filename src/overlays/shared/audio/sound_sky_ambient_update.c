/* cflags: @divpad -mvu0-use-vf0-vf9 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* The quaternion that turns by an angle about an axis of any length. */
static __inline__ void quaternion_about(vu0_q *out, vu0_q axis, f32 angle) {
    vu0_normalize(&axis);
    *out = vu0_axis_quat(axis, angle * 0.5f);
}

/* A quaternion times the root of 2, as vu0_spin_back wants it. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *q) {
    *out = vu0_scale_root2(*q);
}

/* v turned about an axis of any length. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q q, scaled;

    quaternion_about(&q, axis, angle);
    scale_to(&scaled, &q);
    *out = vu0_spin_back(v, scaled);
}

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0x20 - 0x11];
    vu0_q position;
    u8 pad30[0x40 - 0x30];
    void *owner;
} SoundInstance;

typedef struct {
    s32 sound_index;
    f32 f4;
    s32 sound_handle;
} SkyAmbientVars;

typedef struct {
    u8 pad0[8];
    SkyAmbientVars *vars;
} SkyAmbientEmitter;

extern SoundInstance *sound_from_handle(s16);
extern f32 height_map_lookup(vu0_q);
extern s32 sound_def_play_level(s32, s32, void *, s32);
extern s32 sound_set_volume(s16, s32);
extern vu0_q camera_position_l00_menu[];
f32 sound_sky_ambient_level = 0.0f;
extern f32 frame_delta_seconds;

/* The height of the sky over a place. */
static __inline__ void read_height(f32 *height, const vu0_q *place) {
    *height = height_map_lookup(*place);
}

/* Whether a is less than b. */
static __inline__ s32 is_below(f32 a, f32 b) {
    return a < b;
}

/* Finds the slot of a sound handle. */
static __inline__ void find_slot(SoundInstance **slot, s32 handle) {
    *slot = sound_from_handle(handle);
}

/* Reads the ambience's level. */
static __inline__ void read_level(f32 *level) {
    *level = sound_sky_ambient_level;
}

/* Whether a slot is busy. */
static __inline__ void read_state(s32 *playing, const SoundInstance *slot) {
    *playing = slot->playing != 0;
}

/* Whether a sound still plays for its owner. */
static __inline__ s32 is_playing(s32 handle, SkyAmbientEmitter *self) {
    s32 playing = 0;
    SoundInstance *slot;

    find_slot(&slot, handle);
    if (slot != NULL && self == slot->owner) {
        read_state(&playing, slot);
    }
    return playing;
}

/* Moves a sound to a place. */
static __inline__ void set_place(s32 handle, const vu0_q *place) {
    SoundInstance *slot;

    find_slot(&slot, handle);
    if (slot != NULL) {
        slot->position = *place;
    }
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void sound_sky_ambient_update(SkyAmbientEmitter *self) __attribute__((register_precision(s2, 128)));

/* Loops an ambience whose volume follows how much of a circle round the camera lies under the sky. How the small steps are
 * split into helpers is a guess that gives the disc's code. */
void sound_sky_ambient_update(SkyAmbientEmitter *self) {
    vu0_q sample, offset, axis;
    SkyAmbientVars *vars = self->vars;
    f32 coverage, angle, height;

    coverage = 0.0f;
    offset = vu0_pack(vu0_pair_const(0x40800000, 0), vu0_pair_const(0, 0x3F800000));
    axis = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0));
    angle = 0.0f;
    do {
        turn_about(&sample, offset, axis, angle);
        sample = vu0_add_xyz(camera_position_l00_menu[0], sample);
        read_height(&height, &sample);
        if ((u8)is_below(height, vu0_lane_z(camera_position_l00_menu[0]))) {
            coverage += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (sound_sky_ambient_level < coverage) {
        sound_sky_ambient_level += frame_delta_seconds * 0.2f;
    } else {
        sound_sky_ambient_level -= frame_delta_seconds * 0.75f;
    }
    if (sound_sky_ambient_level > 1.0f) {
        sound_sky_ambient_level = 1.0f;
    } else if (sound_sky_ambient_level < 0.0f) {
        sound_sky_ambient_level = 0.0f;
    }
    if (is_playing(vars->sound_handle, self)) {
        f32 level;

        read_level(&level);
        sound_set_volume(vars->sound_handle, (s32)((vars->f4 + level) / (vars->f4 + 1.0f) * 1024.0f));
    }
    set_place(vars->sound_handle, camera_position_l00_menu);
    if (!is_playing(vars->sound_handle, self)) {
        vars->sound_handle = sound_def_play_level(vars->sound_index, 0x15, self, 0x400);
    }
}
