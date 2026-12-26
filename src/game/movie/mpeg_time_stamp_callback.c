/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 vi_buf_get_time_stamp(void *p, void *out);
extern s32 video_decoder_short[];

/* Copies two words from a scratch record filled by `vi_buf_get_time_stamp` into obj, returns 1. */
s32 mpeg_time_stamp_callback(void *unused, u8 *obj) {
    u64 sp[4];

    vi_buf_get_time_stamp((void *)(video_decoder_short[0] + 0x48), sp);
    *(u64 *)(obj + 0x8) = sp[0];
    *(u64 *)(obj + 0x10) = sp[1];
    return 1;
}
