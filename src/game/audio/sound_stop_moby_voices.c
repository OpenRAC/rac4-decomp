#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern char sound_voices[];
extern void sound_voice_stop(void *);

// Walk the 0x34 entries (0x80 bytes each) of `sound_voices` and release
// (`sound_voice_stop`) those whose +0x1C word is the object, only the ones with bit
// 2 of +0x54 set when only_flagged is nonzero. Then set the object's +0x6E
// halfword to -1.
void sound_stop_moby_voices(s32 object, s32 only_flagged) {
    void *entry;
    s32 i;
    if (object == 0) return;
    entry = sound_voices;
    i = 0x33;
    do {
        if (object == *(s32 *)((u32)entry + 0x1C)) {
            if (only_flagged == 0 || (*(u32 *)((u32)entry + 0x54) & 4) != 0) {
                sound_voice_stop(entry);
            }
        }
        i--;
        entry = (void *)((u32)entry + 0x80);
    } while (i >= 0);
    *(s16 *)((u32)object + 0x6E) = -1;
}
