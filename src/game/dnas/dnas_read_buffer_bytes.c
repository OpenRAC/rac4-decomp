/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *dnas_read_buffer_data[];
extern u32 dnas_read_buffer_position[];
extern u32 dnas_read_buffer_size[];

/* Copy up to LEN bytes from the read cursor of the buffer into DST, advance the
   cursor by what was copied and return that count. */
s32 dnas_read_buffer_bytes(u8 *dst, s32 len)
{
    u32 idx = dnas_read_buffer_position[0];
    u32 size = dnas_read_buffer_size[0];
    u32 end = idx + len;
    s32 n = len;
    s32 i = 0;
    u8 *src;

    if (size < end) {
        n = size - idx;
    }
    src = dnas_read_buffer_data[0] + idx;
    for (; i < n; i++) {
        dst[i] = src[i];
    }
    dnas_read_buffer_position[0] += n;
    return n;
}
