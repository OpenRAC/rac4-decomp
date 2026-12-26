#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad00[0x14];
    s32 sound_handle;
    Moby *first_leaf;
    Moby *second_leaf;
} Vars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x3];
    Class *class_info;
    u8 pad28[0x2D];
    u8 anim_flags;
    u8 pad56[0x13];
    u8 state_type;
    u8 pad6A[0x2E];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
};

typedef struct {
    u8 pad00[0x10];
    u8 playing;
    u8 pad11[0xB];
    Moby *owner;
} SoundSlot;

extern SoundSlot *sound_from_handle(s16);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern void sound_stop_handle(s32);
extern void moby_attach_to_joint_l14(Moby *, Moby *, s32, vu0_q, f32 *);
extern s32 two_leaf_door_init_l14(Moby *);
extern s32 trigger_has_occupant(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Stops the sound behind the handle if it is still playing for this moby, and clears the handle. */
static __inline__ void stop_sound(Moby *moby, s32 *handle) {
    SoundSlot *sound = sound_from_handle(*handle);

    if (sound != 0 && moby == sound->owner && sound->playing != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* Joins two vector halves into one quadword. */
static __inline__ vu0_q pair(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Attaches one door leaf to the given joint of the door, 5 along y and turned a quarter turn. */
static __inline__ void place(Moby *moby, Moby **part, s32 index) {
    f32 turn[4];

    turn[0] = 0.0f;
    turn[1] = 0.0f;
    turn[2] = 1.5708f;
    turn[3] = 0.0f;
    moby_attach_to_joint_l14(moby, *part, index, pair(vu0_xy_const(0, 0x40A00000), vu0_z_const(0)), turn);
}

/* Updates a door with two leaves: waits for somebody near, opens, stays open while they are there, closes, and keeps
   both leaves in their places. */
void two_leaf_door_update_l14(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars == 0) {
        return;
    }
    if (moby->state == 0) {
        two_leaf_door_init_l14(moby);
        return;
    }
    switch (moby->state) {
    case 1:
        moby->anim_flags |= 0x10;
        if (state_begins(moby)) {
            sound_keep_playing_on_moby(&vars->sound_handle, moby, 0);
        }
        if (moby->anim_flags & 2) {
            moby_set_anim_frame(moby, 0, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (state_begins(moby)) {
            stop_sound(moby, &vars->sound_handle);
        }
        if (moby->state_type != 1 && trigger_has_occupant(moby)) {
            moby_set_anim_frame(moby, 1, 0.0f);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        moby->anim_flags |= 0x10;
        if (state_begins(moby)) {
            sound_keep_playing_on_moby(&vars->sound_handle, moby, 0);
        }
        if (moby->anim_flags & 2) {
            moby_set_anim_frame(moby, 2, 0.0f);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            moby->collision = 0;
            stop_sound(moby, &vars->sound_handle);
        }
        if (moby->state_type == 1 || !trigger_has_occupant(moby)) {
            moby->collision = moby->class_info->collision;
            moby_set_anim_frame(moby, 3, 0.0f);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (vars->first_leaf != 0) {
        place(moby, &vars->first_leaf, 0);
    }
    if (vars->second_leaf != 0) {
        place(moby, &vars->second_leaf, 1);
    }
}
