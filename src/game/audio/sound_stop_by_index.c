#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void sound_voice_stop(void *);
extern char sound_voices[];

/* Stops every one of the 52 voices playing the given sound index; a nonzero second argument
   limits this to voices of that moby. */
void sound_stop_by_index(s32 sound_index, s32 moby) {
    void *voice;
    s32 voices_left;

    voice = (void *)&sound_voices[0];
    voices_left = 0x33;

    do {
        s32 voice_moby;
        s16 voice_sound_index;

        voices_left -= 1;

        if (moby != 0) {
            voice_moby = *(s32 *)((u32)voice + 0x1C);
            if (moby != voice_moby) {
                voice = (void *)((u32)voice + 0x80);
                continue;
            }
        }

        voice_sound_index = *(s16 *)((u32)voice + 0xA);
        if (sound_index != voice_sound_index) {
            voice = (void *)((u32)voice + 0x80);
            continue;
        }

        sound_voice_stop(voice);
        voice = (void *)((u32)voice + 0x80);
    } while (voices_left >= 0);
}
