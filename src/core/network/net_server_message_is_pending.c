/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_server_message_pending;

/* Returns 1 if the byte at `net_server_message_pending` is nonzero. */
s32 net_server_message_is_pending(void) {
    return net_server_message_pending != 0;
}
