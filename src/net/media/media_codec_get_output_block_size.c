#include "common.h"
#include "names/net.h"

/* Returns the codec's word at 0xC, its output block size. */
s32 media_codec_get_output_block_size(void *codec) {
    return *(s32 *)((u8 *)codec + 12);
}
