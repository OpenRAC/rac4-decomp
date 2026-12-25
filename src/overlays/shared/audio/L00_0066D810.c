#include "common.h"

extern u8 D_1D2200[];
s32 D_0021F5B8 = 0;
/* When D_0021F5B8 is set, stores the new reverb settings in the sound state and flags those that
   changed. */
void func_L00_0066D810(s32 value, s32 reverb_type, s32 reverb_depth, s32 reverb_delay, s32 reverb_feedback) {
    u8 *sound;
    u8 dirty;
    if (D_0021F5B8 == 0) {
        return;
    }
    sound = D_1D2200;
    *(s32 *)(sound + 0x2A8) = value;
    if (sound[0x40] != reverb_type) {
        dirty = sound[0x43];
        sound[0x40] = reverb_type;
        sound[0x43] = dirty | 1;
    }
    if (*(s32 *)(sound + 0x2AC) != reverb_depth) {
        dirty = sound[0x43];
        *(s32 *)(sound + 0x2AC) = reverb_depth;
        sound[0x43] = dirty | 4;
    }
    if (sound[0x41] != reverb_delay || sound[0x42] != reverb_feedback) {
        dirty = sound[0x43];
        sound[0x42] = reverb_feedback;
        sound[0x41] = reverb_delay;
        sound[0x43] = dirty | 2;
    }
}
