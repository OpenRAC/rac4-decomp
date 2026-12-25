#include "common.h"
#include "names/core.h"

/* Copies the two floats at index `index` of an 8-byte-stride array into *out, clamping the index to 0 when index >= count. */
void voice_read_pair(u32 index, f32 *pairs, u32 count, f32 *out) {
    u32 idx = (index < count) ? index : 0;
    f32 *src = (f32 *)((u8 *)pairs + idx * 8);
    out[0] = src[0];
    out[1] = src[1];
}
