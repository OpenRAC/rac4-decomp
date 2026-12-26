#include "common.h"
#include "names/levels.h"

void net_socket_create_mp();                              /* extern */

/* Calls `net_socket_create_mp`. */
void net_socket_create_forward(void) {
    net_socket_create_mp();
}
