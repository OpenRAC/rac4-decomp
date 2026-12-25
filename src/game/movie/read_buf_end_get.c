/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_003B1790 (NTSC-U func_003B15F0, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

typedef struct { u8 pad[0x50004]; s32 count; } ReadBuf;
/* Consumes up to size bytes from the movie read buffer and returns the number consumed. */
s32 read_buf_end_get(ReadBuf *read_buf, s32 size) {
    s32 consumed = read_buf->count;
    if (size < consumed) consumed = size;
    read_buf->count -= consumed;
    return consumed;
}
