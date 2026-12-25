#include "common.h"
#include "names/net.h"

/* Stores the word at +0xC (the ready flag) in out and returns the status at +8. */
s32 net_get_socket_status(u8 *socket, s32 *out) {
    *out = *(s32 *)(socket + 0xC);
    return *(s32 *)(socket + 8);
}
