/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_heap_calloc(s32 *, s64);
extern s32 dme_set_handler(s32, s32, void *);
extern void net_fragment_receive(void);
extern u8 dme_dispatch_ready[];
extern s8 dme_fragment_sequence[];
extern s32 dme_dispatch_buffer[];
extern s32 dme_receive_handlers[];
extern s32 dme_next_handler_ids[];
extern s32 dme_receive_counts[];
extern s32 dme_receive_observer[];
extern s32 dme_channels_per_class[];
extern s32 dme_message_classes[];
extern s32 dme_packet_capacity[];

/* Sets up the message dispatcher for the given number of classes and IDs per class, with a
   packet buffer and an observer, and installs the fragment handler. Returns 0 or an error. */
s32 dme_dispatch_init(s32 capacity, u32 channels, u32 classes, s32 observer) {
    s64 table_size;
    s32 status;

    if (dme_dispatch_ready[0] != 0) {
        return 0x3E8;
    }
    if (channels >= 0x101) {
        return 2;
    }
    if (classes >= 0x101) {
        return 2;
    }
    dme_channels_per_class[0] = channels;
    dme_message_classes[0] = classes;
    dme_packet_capacity[0] = capacity;
    dme_receive_observer[0] = observer;
    status = dme_heap_calloc(dme_next_handler_ids, (s64)(u32)(classes * 4));
    if (status != 0) {
        return status;
    }
    table_size = (s64)(u32)(classes * channels * 4);
    status = dme_heap_calloc(dme_receive_handlers, table_size);
    if (status != 0) {
        return status;
    }
    status = dme_heap_calloc(dme_dispatch_buffer, (s64)((u64)(u32)capacity * 3));
    if (status != 0) {
        return status;
    }
    status = dme_heap_calloc(dme_receive_counts, table_size);
    if (status != 0) {
        return status;
    }
    dme_dispatch_ready[0] = 1;
    status = dme_set_handler(2, 0, net_fragment_receive);
    if (status == 0) {
        dme_fragment_sequence[0] = 0;
    }
    return status;
}
