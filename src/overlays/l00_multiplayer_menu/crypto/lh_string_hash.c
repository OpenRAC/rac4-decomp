/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004BD280 */

extern u64 func_0012FE48(u64, u64);

/* Computes a hash of a null-terminated string. */
u64 lh_string_hash(s8 *text)
{
    u64 hash = 0;
    s64 position;
    u64 value;
    s32 shift;

    if (text == 0 || *text == 0) {
        return 0;
    }
    position = 0x100;
    do {
        value = position | *text++;
        shift = (s32)((value >> 2) ^ value) & 0xF;
        position += 0x100;
        hash = (hash << shift) | (hash >> (32 - shift));
        hash = hash & 0xFFFFFFFF;
        hash = hash ^ func_0012FE48(value, value);
    } while (*text != 0);
    return (hash >> 16) ^ hash;
}
