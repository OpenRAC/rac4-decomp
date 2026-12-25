/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Multiplies the complex value `value` by entry i of the complex table tab into out. */
void voice_rotate_residual(f32 *value, f32 *table, s32 index, f32 *out) {
    f32 *t = table + index * 2;

    out[0] = t[0] * value[0] + t[1] * value[1];
    out[1] = -t[1] * value[0] + t[0] * value[1];
}
