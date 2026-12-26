#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 D_00335EE0[];
extern s32 D_00335F20[];
extern s32 snd_send_sync_command_19(s32 arg0);
s32 D_00220260 = 0;

// Return 1 when the mapped value for an in-range index is not -1 and `snd_send_sync_command_19` reports it, else 0.
s32 level_sound_slot_is_playing(s32 arg0) {
    s32 value;
    s32 result;
    if (arg0 < 0 || arg0 >= D_00220260) {
        return 0;
    } else {
        value = D_00335F20[D_00335EE0[arg0]];
        result = 0;
        if (value != -1) {
            result = snd_send_sync_command_19(value) != 0;
        }
        return result;
    }
}
