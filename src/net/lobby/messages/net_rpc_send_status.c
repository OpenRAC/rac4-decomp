/* cflags: @ee296 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/net/net_rpc_send_status.c, with the US names. */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_rpc_function_table[])();
extern s32 net_rpc_packet_send(void *, void *);

/* Builds a type 2 request block in a stack buffer sized by a registered callback and hands it to `net_rpc_packet_send`. */
s32 net_rpc_send_status(u8 *arg0, s32 arg1) {
    u8 *buf;
    s32 ret;
    s32 (*fn)();

    ret = -0x15;
    if (arg0 != 0 && arg1 >= 0) {
        fn = net_rpc_function_table[7];
        buf = __builtin_alloca(fn(0));
        net_rpc_function_table[1](buf, fn(0));
        *(s32 *)(buf + 0x34) = *(s32 *)(arg0 + 0x10);
        *(s32 *)(buf + 0x38) = *(s32 *)(arg0 + 0x14);
        *(s32 *)(buf + 0x3C) = arg1;
        *(u8 *)(buf + 0x30) = 2;
        ret = net_rpc_packet_send(buf, arg0);
    }
    return ret;
}
