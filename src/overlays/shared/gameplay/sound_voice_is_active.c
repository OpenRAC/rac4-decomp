#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad0[0xA]; s16 unk0A; u8 pad1[0x10]; s32 owner; u8 pad2[0x60]; } SoundVoice;
extern SoundVoice sound_voices_full[];
/* Searches 0x34 entries of 0x80 bytes for one matching key (and owner if nonzero). */
s32 sound_voice_is_active(s32 key, s32 owner) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x34; i++) {
        SoundVoice *e = &sound_voices_full[i];

        if (owner != 0 && owner != e->owner) {
            continue;
        }
        if (key == e->unk0A) {
            found = 1;
            break;
        }
    }
    return found;
}
