#include "common.h"
#include "names/net.h"

/* Returns the status of the socket first pending result, setting out to its value when that
   status is zero; both are zero when nothing is pending. */
s32 net_peek_socket_result(u8 *socket, s32 *out) {
    s32 status;
    u8 *result;

    result = *(u8 **)(socket + 0x38);
    status = 0;
    *out = 0;
    if (result != NULL) {
        result = *(u8 **)(result + 0x18);
        status = *(s32 *)(result + 0x8);
        if (status == 0) {
            *out = *(s32 *)(result + 0x14);
        }
    }
    return status;
}
