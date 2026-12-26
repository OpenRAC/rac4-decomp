/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 headset_start_recording(s32 handle);
s32 voice_headset_handle = -1;
s32 voice_capture_active = 0;

/* Start microphone capture if it is not running. Writes 1 to *ready only on a new start. Returns 0 if it runs, 1 on failure or
 * when there is no microphone. */
s32 voice_capture_start(s32 *ready) {
    *ready = 0;
    if (voice_headset_handle == -1) {
        return 1;
    }
    if (voice_capture_active == 1) {
        /* FAKEMATCH: both arms return 0; the extra reads give `voice_headset_handle` its own load before the test, and the shared 0 in the branch slot */
        if (voice_headset_handle || ready) {
            return 0;
        } else {
            return 0;
        }
    }
    if (headset_start_recording(voice_headset_handle) == 0) {
        voice_capture_active = *ready = 1;
        return 0;
    }
    return 1;
}
