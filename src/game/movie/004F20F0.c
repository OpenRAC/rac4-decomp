/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s32 vi_buf_get_time_stamp(void *p, void *out);
extern s32 D_221ED4[];

/* Copies two words from a scratch record filled by `vi_buf_get_time_stamp` into obj, returns 1. */
s32 func_004F20F0(void *unused, u8 *obj) {
    u64 sp[4];

    vi_buf_get_time_stamp((void *)(D_221ED4[0] + 0x48), sp);
    *(u64 *)(obj + 0x8) = sp[0];
    *(u64 *)(obj + 0x10) = sp[1];
    return 1;
}
