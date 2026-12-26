/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

/* Copies `count` bytes, backwards when the destination starts inside the source, and returns
   `destination`. */
void *lib_memmove(void *destination, const void *source, u32 count)
{
    u8 *out = destination;
    const u8 *in = source;

    if ((u32)out > (u32)in && (u32)out < (u32)in + count) {
        out += count;
        in += count;
        while (count-- != 0) {
            *--out = *--in;
        }
    } else {
        while (count-- != 0) {
            *out++ = *in++;
        }
    }
    return destination;
}
