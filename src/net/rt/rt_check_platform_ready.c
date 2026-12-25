/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started;
extern s32 net_get_socket_status(s32, s32 *);
/* Sets *out_ready to 1 when the status of socket `socket` is nonzero. Returns 0 or an error code. */
s32 rt_check_platform_ready(s32 socket, s32 *out_ready) {
    s32 status = 0;
    if (rt_network_started == 0) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    if (out_ready == NULL) {
        return 2;
    }
    *out_ready = 0;
    if (net_get_socket_status(socket, &status) != 0) {
        return 0xC350;
    }
    if (status != 0) {
        *out_ready = 1;
    }
    return 0;
}
