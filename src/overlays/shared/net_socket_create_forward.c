#include "common.h"
#include "names/levels.h"

s32 net_socket_create_mp();                              /* extern */

/* Calls `net_socket_create_mp`. */
s32 net_socket_create_forward(void) {
    return net_socket_create_mp();
}
