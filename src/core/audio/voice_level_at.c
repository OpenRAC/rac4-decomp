/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Returns entry i of the n-entry table a, or entry 0 when i is out of range. */
f32 voice_level_at(f32 *levels, s32 count, s32 index) {
    if (!(index < count)) {
        index = 0;
    }
    return levels[index];
}
