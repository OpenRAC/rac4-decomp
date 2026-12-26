/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 rt_socket_cleanup();
s32 rt_socket_update();

/* Calls `rt_socket_update` and then `rt_socket_cleanup`. */
void web_sockets_cleanup(void) {
    rt_socket_update();
    rt_socket_cleanup();
}
