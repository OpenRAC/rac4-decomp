#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 voice_headset_handle = -1;
extern u8 voice_headset_open_flag[];

/* Returns whether the headset device is open, also storing that as a byte at D_001722E0. */
s32 voice_headset_is_open(void) {
    s32 is_open = voice_headset_handle != -1;
    voice_headset_open_flag[0] = is_open;
    return is_open;
}
