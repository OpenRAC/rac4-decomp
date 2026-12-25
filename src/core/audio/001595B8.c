#include "common.h"
#include "names/resident_data.h"

s32 func_00136DA8();
s32 snd_streaming_ready = 0;
s32 D_0021DCB8 = 0;

/* Returns the previous D_0021DCB8 and stores arg0 there when `snd_streaming_ready` is set; otherwise calls func_00136DA8. */
s32 func_001595B8(s32 arg0) {
    s32 temp_v0;

    if (snd_streaming_ready == 0) {
        return func_00136DA8();
    }
    temp_v0 = D_0021DCB8;
    D_0021DCB8 = arg0;
    return temp_v0;
}
