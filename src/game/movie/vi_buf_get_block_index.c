/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/3B0FF0.c func_003B1530.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/game.h"

typedef struct {
    u32 data;
    u32 tags;
    s32 block_count;
} ViBufHead;
/* Returns which 2 KB block of a DMA ring the address lies in, or 0 when the address is just past
   the ring's tag list. */
s32 vi_buf_get_block_index(const ViBufHead *vi_buf, u32 address)
{
    s32 tag_bytes = vi_buf->block_count * 16 + 16;
    u32 tags_end = (vi_buf->tags + tag_bytes) & 0x0FFFFFFF;
    if (address == tags_end)
        return 0;
    return (address - vi_buf->data) >> 11;
}
