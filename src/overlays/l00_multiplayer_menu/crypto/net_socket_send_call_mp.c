#include "common.h"
#include "names/levels.h"

extern void net_socket_send_mp(void);

/* Calls `net_socket_send_mp`. */
void net_socket_send_call_mp(void) {
    net_socket_send_mp();
}
