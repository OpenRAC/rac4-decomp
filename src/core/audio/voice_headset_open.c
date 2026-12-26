#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
    u8 f8;
    u8 f9;
    s16 fA;
    s16 fC;
} HeadsetOpenParams;

extern char voice_headset_device_info[];
extern s32 headset_open_stream(s32, HeadsetOpenParams *, s32 *);
extern s32 headset_enumerate(s32, void *);
extern s32 headset_close(s32);
extern s32 func_00152BC8(s32, s32, s32);
extern s32 func_00152CC0(s32, s32, s32);

s32 voice_headset_handle = 0;
s32 voice_headset_state = 0;

/* Closes any open headset device, loads its driver and opens it again (8000 Hz, 2000-byte
   buffers) for both directions, then sets its two levels. Returns 0 on success, 1 on failure. */
s32 voice_headset_open(void) {
    HeadsetOpenParams config;

    if (voice_headset_handle != -1) {
        headset_close(voice_headset_handle);
        voice_headset_handle = -1;
    }
    voice_headset_state = 2;
    if (headset_enumerate(0, voice_headset_device_info) != 0) {
        return 1;
    }
    config.f0 = 3;
    config.f8 = 1;
    config.f9 = 0x10;
    config.fA = 0x1F40;
    config.fC = 0x7D0;
    config.f2 = 1;
    config.f3 = 0x10;
    config.f4 = 0x1F40;
    config.f6 = 0x7D0;
    if (headset_open_stream(0, &config, &voice_headset_handle) != 0) {
        return 1;
    }
    func_00152BC8(voice_headset_handle, 0, 0x5E);
    func_00152CC0(voice_headset_handle, 0, 0x15);
    return 0;
}
