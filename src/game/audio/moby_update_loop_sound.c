#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 func_00510CA8(void);
extern char *sound_from_handle(int);

/* Keeps a moby's animation loop sound playing: starts it when the sound at +0x6D is set and the
   moby is audible, and stops it when the sound changes or the moby is muted. The handle is kept
   at +0x6E, -1 when none. */
void moby_update_loop_sound(Moby *moby) {
    s32 muted;
    s32 playing;
    SoundVoice *sound;

    muted = 0;
    if (is_online_game != 1 || func_00510CA8() == 0) {
        if (moby->mode_bits & 0x40) {
            muted = 1;
        } else {
            muted = 0;
        }
    }
    playing = 0;
    sound = (SoundVoice *)sound_from_handle(moby->loop_sound_handle);
    if (sound != 0 && moby == sound->owner && sound->unk10 != 0) {
        playing = 1;
    }
    if (playing != 0) {
        sound = (SoundVoice *)sound_from_handle(moby->loop_sound_handle);
        if (sound->owner != moby) {
            moby->loop_sound_handle = -1;
        } else if (sound->sound_index != moby->loop_sound || muted != 0 || (moby->unk74 & 0x8000)) {
            sound_stop_handle(moby->loop_sound_handle);
            moby->loop_sound_handle = -1;
        }
    } else {
        if (moby->loop_sound != 0xFF && muted == 0 && !(moby->unk74 & 0x8000) && !(moby->unk36 & 4)) {
            moby->loop_sound_handle = sound_play_moby(moby->loop_sound, 4, moby);
        }
    }
}
