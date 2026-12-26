/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC];
    s16 volume;
    u8 padE[2];
    u8 active;
    u8 pad11[0xB];
    s32 owner;
    vu0_q position;
} SoundSlot;

typedef struct {
    u8 pad0[2];
    s16 voices[3];
    f32 radius;
    u8 padC[4];
    s32 sound;
    s32 owner;
    s32 classId;
    u8 pad1C[4];
    vu0_q start;
    vu0_q end;
} LineSound;

extern vu0_q mp_players;
extern SoundSlot *sound_from_handle(s16);
extern s32 sound_play_class_on_moby(s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, s32);
extern void sound_stop_handle(s16);
extern void segment_closest_point_xy(vu0_q *, vu0_q, vu0_q, vu0_q);

/* Whether the voice still plays for this owner. */
static __inline__ s32 voice_live(s16 handle, s32 owner) {
    s32 live = 0;
    SoundSlot *slot = sound_from_handle(handle);

    if (slot != 0 && owner == slot->owner && slot->active != 0) {
        live = 1;
    }
    return live;
}

/* Stops the voice if it still plays for this owner. */
static __inline__ void voice_stop(s16 *handle, s32 owner) {
    SoundSlot *slot = sound_from_handle(*handle);

    if (slot != 0 && owner == slot->owner && slot->active != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* Keeps three voices of a sound along a line: one at the point nearest the camera and one at each
   end, fading with distance and stopped beyond the radius. */
void line_sound_update(LineSound *line) {
    vu0_q nearest;
    f32 distance;
    f32 ratio;
    s32 volume;
    s32 i;
    SoundSlot *slot;

    for (i = 0; i < 3; i++) {
        if (!voice_live(line->voices[i], line->owner)) {
            if (line->classId != -1) {
                line->voices[i] = sound_play_class_on_moby(line->sound, 0x1C, line->owner, line->classId);
            } else {
                line->voices[i] = sound_play_moby(line->sound, 0x1C, line->owner);
            }
        }
    }
    segment_closest_point_xy(&nearest, line->start, line->end, mp_players);
    {
        vu0_q delta = vu0_sub_xyz(nearest, mp_players);
        s32 acc;
        vu0_q saved[1];

        saved[0] = vu0_sum_acc(vu0_mul(delta, delta), vu0_ones(), acc);
        distance = vu0_read_x(saved[0]);
    }
    if (line->radius * line->radius < distance) {
        for (i = 0; i < 3; i++) {
            voice_stop(&line->voices[i], line->owner);
        }
        return;
    }
    ratio = sqrt_asm(distance) * (1.0f / line->radius);
    ratio = ratio < 1.0f ? ratio : 1.0f;
    volume = (s32)((1.0f - ratio) * 1024.0f);
    if (voice_live(line->voices[0], line->owner)) {
        slot = sound_from_handle(line->voices[0]);
        slot->volume = volume;
        slot->position = nearest;
    }
    if (voice_live(line->voices[1], line->owner)) {
        slot = sound_from_handle(line->voices[1]);
        slot->volume = volume;
        slot->position = line->start;
    }
    if (voice_live(line->voices[2], line->owner)) {
        slot = sound_from_handle(line->voices[2]);
        slot->volume = volume;
        slot->position = line->end;
    }
}
