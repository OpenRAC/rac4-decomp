#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 cd_set_callback();
s32 snd_streaming_ready = 0;
s32 snd_cd_callback = 0;

/* Returns the previous `snd_cd_callback` and stores arg0 there when `snd_streaming_ready` is set; otherwise calls `cd_set_callback`. */
s32 snd_cd_set_callback(s32 arg0) {
    s32 temp_v0;

    if (snd_streaming_ready == 0) {
        return cd_set_callback();
    }
    temp_v0 = snd_cd_callback;
    snd_cd_callback = arg0;
    return temp_v0;
}
