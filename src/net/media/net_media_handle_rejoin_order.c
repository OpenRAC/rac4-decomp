/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"
extern void net_media_disconnect();
extern void net_media_request_server_info(s32, s32);

/* Calls two helpers, passing the argument to the second one, and returns 1. */
s32 net_media_handle_rejoin_order(s32 arg0) {
    net_media_disconnect();
    net_media_request_server_info(arg0, 0xFFFE);
    return 1;
}
