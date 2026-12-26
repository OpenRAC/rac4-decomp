/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Returns the join request size for this much extra data (0x48 more). */
s32 net_join_request_size(s32 data_size) {
    return data_size + 0x48;
}
