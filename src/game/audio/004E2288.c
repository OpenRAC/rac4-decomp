#include "common.h"
#include "names/game_data.h"

extern s32 func_004E1C00(u8 *, s32, void *, void *, s32);
extern s32 func_004DFEC8(s32);
extern s32 D_0021EDE0;
extern s32 sound_table_count;
extern u8 D_001D2200[];

u8 *D_0022130C = 0;

/* Plays a sound from a global table of sound definitions, at entry group * 4 + a1 * 2 + a2 past
   a base index, and returns the handle, or -1 for group -1 or an index past the table. */
s32 func_004E2288(s32 group, s32 a1, s32 a2, s32 flags, void *moby, s32 volume)
{
    s32 sound_index;
    u8 *voice;

    if (group == 0xFFFFFFFFu) {
        return -1;
    }
    sound_index = group * 4 + a1 * 2 + a2 + D_0021EDE0;
    if (sound_index >= sound_table_count) {
        return -1;
    }
    group = func_004E1C00(D_0022130C + sound_index * 32, flags, moby, 0, volume);
    if (group >= 0) {
        voice = D_001D2200 + group * 128;
        *(void **)(voice + 0x2DC) = moby;
        *(s16 *)(voice + 0x2CA) = sound_index;
    }
    return func_004DFEC8(group);
}
