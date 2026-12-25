#include "common.h"

extern s32 func_L00_0066A9F8();
extern s32 func_L00_0066CE90();
extern s32 D_0021E6A0;
extern s32 D_00222628;
extern s32 D_0022262C;
extern u8 D_1D2200[];

/* Plays a level sound by index on a moby, records the moby, index and an extra word in the voice
   record, and returns the voice handle, or -1. */
s16 func_L41_0058F9B8(s32 sound_index, s32 arg1, s32 moby, s32 extra) {
    s32 base = D_0022262C;
    s32 voice;
    u8 *voice_record;

    if (base == 0) {
        return -1;
    }
    sound_index += D_0021E6A0;
    if (sound_index >= D_00222628) {
        return -1;
    }
    voice = func_L00_0066CE90(base + (sound_index << 5), arg1, moby, 0, 0x400);
    if (voice >= 0) {
        voice_record = D_1D2200 + (voice << 7);
        *(s32 *)(voice_record + 0x2DC) = moby;
        *(s16 *)(voice_record + 0x2CA) = sound_index;
        *(s32 *)(voice_record + 0x310) = extra;
    }
    return func_L00_0066A9F8(voice);
}
