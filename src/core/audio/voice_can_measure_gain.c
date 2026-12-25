/* cflags: -Wa,-G0 */
#include "common.h"
#include "names/core.h"

/* Returns 1 when the gate shows speech, enabled is true and the strength `strength` is at least 0.45. */
s32 voice_can_measure_gain(s8 *gate, s16 enabled, f32 strength) {
    s32 result = 0;
    s8 field = gate[0x14];
    if (field == 1 && enabled == field && gate[0x15] == enabled && strength >= 0.45f) {
        result = 1;
    }
    return result;
}
