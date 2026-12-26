#include "common.h"
#include "names/levels.h"

extern void net_socket_receive_mp(void);

/* Calls `net_socket_receive_mp`. */
void net_socket_receive_call_mp(void) {
    net_socket_receive_mp();
}
