/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_object_free(u16);

/* Message handler: deletes the shared object whose id is at `message`. Returns the 2 bytes read. */
s32 net_handle_object_delete(s32 arg0, s32 arg1, s32 arg2, u16 *message) {
    net_object_free(*message);
    return 2;
}
