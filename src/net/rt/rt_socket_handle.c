/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 rt_socket_is_valid();

/* Writes a pointer to the socket's platform handle. Returns 0, or 2 for an invalid socket. */
s32 rt_socket_handle(s32 socket, s32 *handle_out) {
    *handle_out = 0;
    if (rt_socket_is_valid() == 0) {
        return 2;
    }
    *handle_out = socket + 8;
    return 0;
}
