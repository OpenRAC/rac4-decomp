/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started;
extern s32 net_peek_socket_result(s32, u32 *);
/* Peeks the next result of socket fd into *out_pending. Returns 0xC356 for codes -510 to -508 or flag 4,
   else 0 or an error code. */
s32 rt_peek_platform_socket(s32 socket, s32 *out_pending) {
    u32 flags = 0;
    s32 result;
    if (rt_network_started == 0) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    *out_pending = 0;
    result = net_peek_socket_result(socket, &flags);
    if (result < 0) {
        if (result >= -510 && result <= -508) {
            return 0xC356;
        }
        return 0xC350;
    }
    if (flags & 4) {
        return 0xC356;
    }
    *out_pending = result;
    return 0;
}
