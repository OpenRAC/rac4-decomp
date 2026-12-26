/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/net.h"

extern s32 net_rpc_socket_control(void *a, s32 b, s32 c, s32 d, void *e, s32 f);

/* Applies the two optional buffer settings of a socket (RPC options 13 and 15) to its module
   handle, skipping negative ones. Returns the first error or 0. */
s32 net_socket_apply_options_mp(u8 *context, u8 *socket) {
    s32 result;
    if (*(s32 *)(socket + 0x70) >= 0) {
        result = net_rpc_socket_control(context + 0x14, *(s32 *)(context + 0x54), *(s32 *)(socket + 0xC), 0xD, socket + 0x70, 4);
        if (result < 0) {
            return result;
        }
    }
    if (*(s32 *)(socket + 0x74) >= 0) {
        result = net_rpc_socket_control(context + 0x14, *(s32 *)(context + 0x54), *(s32 *)(socket + 0xC), 0xF, socket + 0x74, 4);
        if (result < 0) {
            return result;
        }
    }
    return 0;
}
