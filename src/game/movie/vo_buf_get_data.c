/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct VoBuf VoBuf;
struct VoBuf {
    s32 data;
    char _p4[0x4];
    s32 write_index;
};

s32 vo_buf_is_full();

/* Returns the pixel buffer of the next free video output slot, or 0 when the ring is full. */
s32 vo_buf_get_data(VoBuf *vo_buf) {
    if (vo_buf_is_full() != 0) {
        return 0;
    }
    return vo_buf->data + (vo_buf->write_index * 0xD0000);
}
