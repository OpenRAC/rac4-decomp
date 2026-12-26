/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    f32 near;
    f32 far;
    u8 pad08[4];
    s32 volume;
    s32 low;
    s32 high;
    u8 loops;
    u8 flags;
    s16 kind;
} Sound;

typedef struct {
    u32 handle;
    Sound *sound;
    s16 sound_kind;
    s16 fA;
    s16 volume;
    s16 fE;
    u8 state;
    u8 pad11[2];
    u8 serial;
    s32 pitch;
    s32 f18;
    s32 moby;
    vu0_q pos;
    vu0_q offset;
    s32 f40;
    u8 pad44[8];
    f32 f4C;
    s32 timer;
    u32 flags;
    u8 pad58[0x28];
} Voice;

typedef struct {
    u8 pad000[0x2C0];
    Voice voices[32];
} Bank;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xB8 - 0x20];
    struct Moby *parent;
} Moby;

typedef struct {
    u32 id;
    u8 pad4[0x266D - 0x4];
    u8 is_local;
} Hero;

typedef struct {
    vu0_q pos;
    u8 pad10[0x460];
} Camera;

extern Bank sound_system;
extern s32 sound_volume_headroom;
extern s32 split_screen_mode;
extern s32 is_online_game;
u8 sound_voice_start_serial = 0;
s32 sound_voice_volume_cap_enabled = 0;
extern s32 object_id_type_shift;
extern u32 object_id_type_mask;
extern Camera cameras[];

extern s32 rand_below(s32);
extern s32 sound_distance_volume(const void *, s32, f32, f32, f32);
extern s32 sound_voice_volume(Voice *, vu0_q *, vu0_q *, s32);
extern s32 sound_voice_find_free(Moby *);
extern Hero *moby_get_guber(Moby *);
extern s32 func_00525190(Hero *);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* The player that a moby hangs on, or none. */
static __inline__ Hero *hero_of(Moby *moby) {
    Hero *hero = moby_get_guber(moby);
    Hero *found = 0;

    if (hero != 0) {
        found = (hero->id & object_id_type_mask) >> object_id_type_shift ? 0 : hero;
    }
    return found;
}

/* Takes a free voice for a sound and queues it to start, at a moby (one unit up), at a position, or without one.
   Returns the voice's index, or -1 if none is free, if it would be too quiet to hear, or if the sound loops and flag 4
   does not say so. */
s32 sound_voice_start(Sound *sound, u32 flags, Moby *moby, vu0_q *position, s32 volume) {
    s32 heard = 0;
    s32 once = sound->loops == 0;
    s32 index;
    s32 pitch;

    if (!(flags & 4) ? (once ^ 1) != 0 : once) {
        return -1;
    }
    index = sound_voice_find_free(moby);
    if (index >= 0) {
        if (sound_voice_volume_cap_enabled != 0) {
            sound->volume = sound->volume > 0x400 ? 0x400 : sound->volume;
        }
        sound_system.voices[index].timer = 0;
        sound_system.voices[index].sound = sound;
        sound_system.voices[index].sound_kind = sound->kind;
        sound_system.voices[index].fA = -1;
        sound_system.voices[index].volume = volume;
        sound_system.voices[index].moby = 0;
        sound_system.voices[index].f40 = 0;
        sound_system.voices[index].f4C = -1.0f;
        sound_system.voices[index].offset = 0;
        if (position != 0 || moby != 0) {
            if (moby != 0) {
                sound_system.voices[index].pos = moby->pos;
                sound_system.voices[index].pos = vu0_add_z(sound_system.voices[index].pos, vu0_const_x(0x3F800000));
            } else {
                sound_system.voices[index].pos = *position;
            }
        } else {
            flags |= 0x11;
            qzero_r(&sound_system.voices[index].pos);
        }
        if ((sound->flags & 0x40) && moby != 0 && moby->parent != 0) {
            Hero *hero = hero_of(moby->parent);

            if (hero != 0 && (is_online_game != 1 || hero->is_local != 0) && func_00525190(hero)) {
                sound_system.voices[index].flags |= 0x100;
            }
        }
        if (!(flags & 0x10)) {
            if (split_screen_mode != 0) {
                s32 i;
                s32 limit;

                for (i = 0; i < split_screen_mode + 1; i++) {
                    f32 far = distance(&sound_system.voices[index].pos, &cameras[i].pos);
                    Sound *s = sound_system.voices[index].sound;

                    heard += sound_distance_volume(s, 1, far, s->near, s->far);
                }
                limit = 0x400 - sound_volume_headroom;
                if (limit < heard) {
                    heard = limit;
                }
            } else {
                heard = sound_voice_volume(&sound_system.voices[index], &sound_system.voices[index].pos, 0, 0);
            }
        } else {
            heard = volume;
        }
        if (heard < 0x20) {
            return -1;
        }
        sound_system.voices[index].flags = flags;
        sound_system.voices[index].state = 7;
        sound_system.voices[index].fE = 0;
        if (sound->high != sound->low) {
            pitch = rand_below(sound->high - sound->low) + sound->low;
        } else {
            pitch = sound->high;
        }
        sound_system.voices[index].f18 = 0;
        sound_system.voices[index].pitch = pitch;
        sound_system.voices[index].handle = 0xFFFFFFFF;
        sound_system.voices[index].serial = sound_voice_start_serial++;
    } else {
        index = -1;
    }
    return index;
}
