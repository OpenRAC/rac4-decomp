#include "common.h"
#include "names/pal/game.h"

/* Maps a level number to a value: 10 + 2n for n below 10, else 28 + 0.3 for each step above 9,
   truncated to an integer. */
s32 homing_device_get_duration_seconds(s32 n) {
    f32 value;

    value = 10.0f;
    if (n < 0xA) {
        value = (f32) ((s32)((u32)n * 2U)) + value;
    } else {
        value = 28.0f;
        value = (f32) ((s32)((u32)n - 9U)) * 0.3f + value;
    }
    return (s32) value;
}
