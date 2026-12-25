#include "common.h"
#include "names/game.h"

extern s16 D_00206948[];

/* Sets the word at +0xE of each of the three stream channels that is waiting to pause, probably
   the delay before it pauses. */
void music_set_active_track_value(s32 value)
{
    if (D_00206948[0x28] & 0x8000) {
        D_00206948[0x29] = value;
    }
    if (D_00206948[0x64] & 0x8000) {
        D_00206948[0x65] = value;
    }
    if (D_00206948[0x3C] & 0x8000) {
        D_00206948[0x3D] = value;
    }
}
