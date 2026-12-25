/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern s32 net_session_api[];
extern s32 net_transport_api[];

// Calls a callback on the record's sub-object and returns a status code.
s32 func_01EA3B10(u8 *a0, s32 mode) {
    s32 r;

    if (a0 == 0) {
        return 0x17;
    }
    if (*(s32 *)(a0 + 0x468) != 2) {
        r = ((s32 (*)(s32))*(s32 *)((u8 *)net_session_api[0] + 0x40))(*(s32 *)(a0 + 0x470));
        r = dme_map_transport_error(r);
        if (r != 0) {
            return r;
        }
    } else {
        if (((s32 (*)(s32))*(s32 *)((u8 *)net_transport_api[0] + 0x4C))(*(s32 *)(a0 + 0x474)) != 0) {
            return 0x25;
        }
    }
    return 0;
}
