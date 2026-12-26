#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s16 music_state[];

/* Sets the word at +0xE of each of the three stream channels that is waiting to pause, probably
   the delay before it pauses. */
void music_set_active_track_value(s32 value)
{
    if (music_state[0x28] & 0x8000) {
        music_state[0x29] = value;
    }
    if (music_state[0x64] & 0x8000) {
        music_state[0x65] = value;
    }
    if (music_state[0x3C] & 0x8000) {
        music_state[0x3D] = value;
    }
}
