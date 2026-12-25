/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s8 dme_dispatch_ready[];
extern s32 dme_receive_handlers[];
extern s32 dme_next_handler_ids[];
extern u32 dme_channels_per_class[];
extern u32 dme_message_classes[];

/* Takes the next ID of a class, installs the handler there and writes the ID to id. Returns 0, 2
   for bad input, 5 before setup or 0x3EB when the class is full. */
s32 dme_allocate_handler_id(u32 *id, u32 kind, s32 handler) {
    u32 *next_ids;
    s32 *slot;
    u32 next;

    next = 0;
    if ((u8)dme_dispatch_ready[0] != 1) {
        return 5;
    }
    if (dme_receive_handlers[0] == 0) {
        return 5;
    }
    next_ids = (u32 *)dme_next_handler_ids[0];
    if (next_ids == 0) {
        return 5;
    }
    if (id == 0) {
        return 2;
    }
    if (kind >= dme_message_classes[0]) {
        return 2;
    }
    if (next_ids[kind] > dme_channels_per_class[0]) {
        return 0x3EB;
    }
    next = next_ids[kind];
    next_ids[kind] = next + 1;
    slot = (s32 *)(((kind * dme_channels_per_class[0] + next) << 2) + dme_receive_handlers[0]);
    *id = next;
    *slot = handler;
    return 0;
}
