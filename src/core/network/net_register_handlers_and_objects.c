/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 net_register_message_handlers();
s32 net_register_replicated_objects();

/* Registers the message handlers and, if that succeeds, the replicated object layouts. */
s32 net_register_handlers_and_objects(void) {
    s32 result = net_register_message_handlers();

    if (result == 0) {
        result = net_register_replicated_objects();
    }
    return result;
}
