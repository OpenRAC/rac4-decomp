#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 headset_shutdown(void);
extern s32 headset_close(s32);
extern s32 headset_stop_playback(s32);
extern s32 voice_capture_stop(void);

s32 voice_headset_handle = 0;
s32 voice_playback_active = 0;

// Check and call based on globals
s32 voice_headset_close(void) {
    if (voice_headset_handle != -1) {
        voice_capture_stop();
        if (voice_playback_active == 1) {
            headset_stop_playback(voice_headset_handle);
            voice_playback_active = 0;
        }
        headset_close(voice_headset_handle);
        voice_headset_handle = -1;
    }
    headset_shutdown();
    return 0;
}
