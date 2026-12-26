#include "common.h"
#include "names/net.h"

/* Returns its argument plus 0x98. */
s32 net_rpc_get_buffer_size(s32 arg0) {
    return arg0 + 0x98;
}
