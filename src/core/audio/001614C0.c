/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/resident_data.h"

extern s32 func_001528A0(s32 handle);
s32 voice_headset_handle = -1;
s32 D_0021E024 = 0;

/* Start microphone capture if it is not running. Writes 1 to *ready only on a new start. Returns 0 if it runs, 1 on failure or
 * when there is no microphone. */
s32 func_001614C0(s32 *ready) {
    *ready = 0;
    if (voice_headset_handle == -1) {
        return 1;
    }
    if (D_0021E024 == 1) {
        /* FAKEMATCH: both arms return 0; the extra reads give `voice_headset_handle` its own load before the test, and the shared 0 in the branch slot */
        if (voice_headset_handle || ready) {
            return 0;
        } else {
            return 0;
        }
    }
    if (func_001528A0(voice_headset_handle) == 0) {
        D_0021E024 = *ready = 1;
        return 0;
    }
    return 1;
}
