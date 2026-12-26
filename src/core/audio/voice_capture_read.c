#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 headset_read(s32, s32, s32, void *);

s32 voice_headset_handle = 0;
s32 voice_capture_active = 0;
s32 voice_capture_read_size = 0;

// Dispatch a request while the subsystem is enabled and return the stored status
s32 voice_capture_read(s32 arg0, s32 arg1) {
    if (voice_capture_active == 1) {
        if (arg1 > 0) {
            if (arg0 != 0) {
                voice_capture_read_size = arg1;
                if (headset_read(voice_headset_handle, 1, arg0, &voice_capture_read_size) != 0) {
                    voice_capture_read_size = 0;
                }
            }
        }
    }
    return voice_capture_read_size;
}
