/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *a, u8 *b, s32 c);
extern s32 dme_lookup_handler(u32 i, u32 j, s32 *out);
extern u8 dme_dispatch_ready[];
extern s32 dme_dispatch_buffer[];
extern s32 dme_receive_handlers[];
extern s32 dme_next_handler_ids[];
extern s32 dme_receive_counts[];
extern s32 dme_receive_observer[];
extern u32 dme_channels_per_class[];
extern u32 dme_message_classes[];

/* Walks a packet as class and ID pairs, each followed by data whose size the handler returns;
   counts each dispatch and calls the observer first. Returns 0 or 0x3E9 on a bad packet. */
s32 dme_dispatch(s32 link, s32 index, s32 client, u8 *packet, u32 size, s32 (*after)()) {
    s32 handler;
    s32 link_arg;
    s32 index_arg;
    s32 client_arg;
    u32 offset;
    u8 *pair;
    u8 kind;
    u8 id;
    s32 *counts;
    s32 *buffer;
    s32 consumed;

    if (dme_dispatch_ready[0] != 1) {
        return 5;
    }
    if (dme_receive_handlers[0] == 0) {
        return 5;
    }
    if (dme_next_handler_ids[0] == 0) {
        return 5;
    }
    if (dme_dispatch_buffer[0] == 0) {
        return 5;
    }
    if (dme_receive_counts[0] == 0) {
        return 5;
    }
    if (packet == 0) {
        return 2;
    }
    if (size < 2) {
        return 2;
    }
    link_arg = link;
    index_arg = index;
    client_arg = client;
    offset = 0;
    while (offset < size) {
        pair = packet + offset;
        offset += 2;
        kind = pair[0];
        id = pair[1];
        if (kind >= dme_message_classes[0] || id >= dme_channels_per_class[0]) {
            return 0x3E9;
        }
        if (dme_lookup_handler(kind, id, &handler) != 0) {
            return 0x3E9;
        }
        if (handler == 0) {
            return 0x3E9;
        }
        counts = (s32 *)dme_receive_counts[0];
        counts[kind * dme_channels_per_class[0] + id] += 1;
        buffer = dme_dispatch_buffer;
        libc_memcpy((u8 *)buffer[0], packet + offset, size - offset);
        if (dme_receive_observer[0] != 0) {
            ((s32 (*)())dme_receive_observer[0])(kind, id, link_arg, index_arg, client_arg, buffer[0]);
        }
        consumed = ((s32 (*)())handler)(link_arg, index_arg, client_arg, buffer[0]);
        if (consumed < 0) {
            return 0x3E9;
        }
        offset += consumed;
        if (size < offset) {
            return 0x3E9;
        }
        if (after != 0) {
            after(&link_arg, &index_arg, &client_arg);
        }
    }
    return 0;
}
