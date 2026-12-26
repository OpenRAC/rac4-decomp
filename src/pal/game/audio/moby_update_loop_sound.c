#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xA];
    s16 sound_index;
    u8 padC[4];
    u8 unk10;
    u8 pad11[0xB];
    void *owner;
} SoundVoice;

typedef struct {
    u8 pad0[0x34];
    u16 mode_bits;
    u16 unk36;
    u8 pad38[0x35];
    u8 loop_sound;
    s16 loop_sound_handle;
    u8 pad70[4];
    u16 unk74;
} Moby;

extern s32 is_online_game;
s32 func_00510CA8(void *object);
void *sound_from_handle(s16 index);
void sound_stop_handle(s32 arg0);
s32 sound_play_moby(s32 arg0, s32 arg1, void *arg2);

/* Releases the object's sound handle +0x6E when it no longer matches, or starts sound +0x6D. */
void moby_update_loop_sound(Moby *obj) {
    s32 muted;
    s32 playing;
    SoundVoice *entry;

    muted = 0;
    if (is_online_game != 1 || func_00510CA8(obj) == 0) {
        if (obj->mode_bits & 0x40) {
            muted = 1;
        }
    }
    playing = 0;
    entry = sound_from_handle(obj->loop_sound_handle);
    if (entry != NULL && obj == entry->owner) {
        playing = entry->unk10 != 0;
    }
    if (playing) {
        entry = sound_from_handle(obj->loop_sound_handle);
        if (entry->owner != obj) {
            obj->loop_sound_handle = -1;
        } else if (entry->sound_index != obj->loop_sound || muted || (obj->unk74 & 0x8000)) {
            sound_stop_handle(obj->loop_sound_handle);
            obj->loop_sound_handle = -1;
        }
    } else if (obj->loop_sound != 0xFF && !muted && !(obj->unk74 & 0x8000) && !(obj->unk36 & 4)) {
        obj->loop_sound_handle = sound_play_moby(obj->loop_sound, 4, obj);
    }
}
