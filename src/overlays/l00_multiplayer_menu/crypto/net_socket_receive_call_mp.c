#include "common.h"
#include "names/levels.h"

extern long net_socket_receive_mp(void);

/* Calls `net_socket_receive_mp`. */
long net_socket_receive_call_mp(void) {
    return net_socket_receive_mp();
}
