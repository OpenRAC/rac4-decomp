/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 rt_socket_api_install();

/* Calls `rt_socket_api_install` and returns 0; probably registers the platform socket services. */
s32 rt_register_sockets(void) {
    rt_socket_api_install();
    return 0;
}
