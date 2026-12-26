#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 headset_read_async(s32 a0, s32 a1, s32 a2, void *a3);
extern s32 headset_write_async(s32 a0, s32 a1, s32 a2, void *a3);
extern s32 voice_playback_transfer_result;
s32 voice_headset_handle = 0;
s32 D_0021E058 = 0;

/* Starts a headset transfer of a buffer: direction 0 records and direction 1 plays. Returns 1
   unless the call fails or the direction is unknown. */
s32 voice_headset_transfer(s32 direction, s32 buffer, s32 size) {
    s32 result;

    (&D_0021E058)[direction] = size;
    if (direction == 0) {
        result = headset_read_async(voice_headset_handle, 0, buffer, &D_0021E058);
    } else if (direction == 1) {
        result = headset_write_async(voice_headset_handle, 1, buffer, &voice_playback_transfer_result);
    } else {
        return 0;
    }
    if (result >= 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
