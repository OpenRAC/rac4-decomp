/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_slot_kind_handler_indices_short[];

/* Returns `net_slot_kind_handler_indices_short`[arg0] when arg0 is below 2, otherwise 1. */
s32 net_slot_kind_get_handler_index(u32 arg0) {
    u32 off;
    s32 var_v0;

    off = arg0 * 4;
    var_v0 = 1;
    if (arg0 < 2U) {
        var_v0 = *(s32 *)((u32)net_slot_kind_handler_indices_short + off);
    }
    return var_v0;
}
