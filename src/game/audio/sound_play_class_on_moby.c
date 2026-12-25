#include "common.h"
#include "names/game.h"

extern s32 func_004DFEC8(s32);
extern s32 func_004E1C00(s32, s32, void *, s32, s32);
extern char D_1D2200[];
extern char D_242C00[];
extern u8 D_243750[];

/* Plays a sound from another class's sound list on a moby and returns the handle, or -1 when the
   class or sound does not exist. */
s32 sound_play_class_on_moby(s32 sound_index, s32 flags, s32 moby, s32 class_id) {
    char *moby_class;
    char *sounds;
    s32 voice_index;
    char *voice;

    if (moby == 0) {
        return -1;
    }
    if (class_id < 0) {
        return -1;
    }
    if (D_243750[class_id] == 0xFF) {
        return -1;
    }
    moby_class = *(char **)(D_242C00 + (D_243750[class_id] << 2));
    if (moby_class == 0) {
        return -1;
    }
    sounds = *(char **)(moby_class + 0x28);
    if (sounds == 0) {
        return -1;
    }
    if (sound_index >= *(u8 *)(moby_class + 0xD)) {
        return -1;
    }
    voice_index = func_004E1C00(sounds + (sound_index << 5), flags, (void *)moby, 0, 0x400);
    if (voice_index >= 0) {
        voice = D_1D2200 + (voice_index << 7);
        *(s32 *)(voice + 0x2DC) = moby;
        *(s16 *)(voice + 0x2CA) = sound_index;
        *(s32 *)(voice + 0x308) = class_id;
    }
    return func_004DFEC8(voice_index);
}
