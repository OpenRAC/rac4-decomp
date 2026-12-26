#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void headset_stop_recording(s32);
s32 voice_headset_handle = 0;
s32 voice_capture_active = 0;

/* Issues the queued value once when the pending flag is 1 and the value is not -1, then clears the flag. */
void voice_capture_stop(void) {
    s32 temp_a0;

    if (voice_capture_active == 1) {
        temp_a0 = voice_headset_handle;
        if (temp_a0 != -1) {
            headset_stop_recording(temp_a0);
            voice_capture_active = 0;
        }
    }
}
