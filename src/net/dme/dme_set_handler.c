/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 dme_dispatch_ready;
extern s32 *dme_receive_handlers;
extern u32 *dme_next_handler_ids;
extern u32 dme_channels_per_class;
extern u32 dme_message_classes;

/* Installs a handler at a class and ID and moves the class's next ID past it. Returns 0, 2, 5,
   0x3EA when the slot is taken or 0x3EB. */
s32 dme_set_handler(u32 id, u32 kind, s32 handler) {
    if (dme_dispatch_ready != 1) {
        return 5;
    }
    if (dme_receive_handlers == 0) {
        return 5;
    }
    if (dme_next_handler_ids == 0) {
        return 5;
    }
    if (id >= 0x100) {
        return 2;
    }
    if (kind >= dme_message_classes) {
        return 2;
    }
    if (dme_next_handler_ids[kind] > dme_channels_per_class) {
        return 0x3EB;
    }
    if (id >= dme_next_handler_ids[kind]) {
        dme_next_handler_ids[kind] = id;
        dme_next_handler_ids[kind]++;
    }
    if (dme_receive_handlers[kind * dme_channels_per_class + id] != 0) {
        return 0x3EA;
    }
    dme_receive_handlers[kind * dme_channels_per_class + id] = handler;
    return 0;
}
