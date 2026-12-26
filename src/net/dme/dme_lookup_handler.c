/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 dme_dispatch_ready;
extern s32 *dme_receive_handlers;
extern s32 dme_next_handler_ids;
extern u32 dme_channels_per_class_full;
extern u32 dme_message_classes_full;
/* Writes the handler for a class and ID to out. Returns 0 when there is one, 2 for bad input or
   an empty slot and 5 before setup. */
s32 dme_lookup_handler(u32 kind, u32 id, s32 *handler) {
    if (handler == 0) {
        return 2;
    }
    *handler = 0;
    if (dme_dispatch_ready != 1) {
        return 5;
    }
    if (dme_receive_handlers == 0) {
        return 5;
    }
    if (dme_next_handler_ids == 0) {
        return 5;
    }
    if (kind >= dme_message_classes_full) {
        return 2;
    }
    if (id >= dme_channels_per_class_full) {
        return 2;
    }
    *handler = dme_receive_handlers[kind * dme_channels_per_class_full + id];
    return *handler != 0 ? 0 : 2;
}
