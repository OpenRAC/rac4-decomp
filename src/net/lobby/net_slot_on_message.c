/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_rpc_function_table)(void *, s32);
extern void net_slot_dispatch_packet(void *);
/* Message handler: unpacks the incoming data, processes it with `net_slot_dispatch_packet` and returns one
   word of the result, or -1 when unpacking fails. */
s32 net_slot_on_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf[0x14];
    if (net_rpc_function_table(buf, arg3) != 0) {
        return -1;
    }
    net_slot_dispatch_packet(buf);
    return buf[11];
}
