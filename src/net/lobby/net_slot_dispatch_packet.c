/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, u32);
// Clears 0x30 bytes and returns the destination.
void *net_slot_clear(void *p) {
    return libc_memset(p, 0, 0x30);
}

typedef struct { s32 callback; char _p4[0x2C]; } NetSlotCallbackView;
extern NetSlotCallbackView net_slot_dispatch_entries[];
/* Returns the next handler number at or after i that is in use and named by the mask, or 32. */
s32 net_slot_find_next(u32 mask, s32 i) {
    for (; i < 32; i++) {
        if (net_slot_dispatch_entries[i].callback != 0 && (mask & (1 << i))) {
            return i;
        }
    }
    return 32;
}

typedef struct {
    s32 w[5];
} Cursor;

typedef struct {
    Cursor cursor;
    char _p14[0x1C];
    u8 message_type;
    s32 sequence_id;
    u32 slot_mask;
    s32 f3C;
    s32 f40;
    u32 f44;
} NetMessage;

typedef struct {
    s32 status;
    s32 field_mask;
    s32 f8;
    s32 flags;
    u32 slot_mask;
    char event_kind;
    char record_count[7];
} SlotMessageHeader;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    void (*callback)(s32, s32, s32, s32 *, s32, s32, s32, s32);
    s32 context;
    char _p20[0x10];
} NetSlot;

extern NetSlot net_slot_table[];
extern s32 net_slot_header_serialize(s32, NetMessage *, SlotMessageHeader *);
extern s32 net_slot_process_data(SlotMessageHeader *, NetMessage *, NetSlot *, s32 *);
extern void net_slot_finish_pending(NetMessage *, NetSlot *);
extern void net_slot_notify_failure(NetSlot *, NetMessage *);

/* Hands a packet to every handler its mask names: data packets with the read position restored between handlers, the
   others as a connect or disconnect notice. */
s32 net_slot_dispatch_packet(NetMessage *packet) {
    SlotMessageHeader header;
    Cursor saved;
    s32 done[32];
    u32 mask;
    s32 i;
    s32 kind;
    s32 id;
    s32 result;
    NetSlot *handler;

    switch (packet->message_type) {
    case 0:
    case 3:
        libc_memset(done, 0, sizeof(done));
        result = net_slot_header_serialize(2, packet, &header);
        if (result != 0) {
            return result;
        }
        if ((header.flags & 3) == 0) {
            return -0x15;
        }
        mask = header.slot_mask;
        if (mask == 0) {
            return -0x15;
        }
        for (i = net_slot_find_next(mask, 0); i != 32; i = net_slot_find_next(mask, i + 1)) {
            handler = &net_slot_table[i];
            saved = packet->cursor;
            result = net_slot_process_data(&header, packet, handler, done);
            packet->cursor = saved;
            net_slot_finish_pending(packet, handler);
            if (result != 0) {
                net_slot_notify_failure(handler, packet);
                return result;
            }
        }
        break;
    case 2:
    case 4:
        mask = packet->slot_mask;
        if (packet->message_type == 4) {
            kind = 1;
            id = packet->f40;
        } else {
            id = packet->f3C;
            kind = 2;
        }
        for (i = net_slot_find_next(mask, 0); i != 32; i = net_slot_find_next(mask, i + 1)) {
            handler = &net_slot_table[i];
            handler->callback(kind, id, packet->sequence_id, packet->message_type == 4 ? &packet->f40 : 0, 0, 0, 0, handler->context);
            net_slot_finish_pending(packet, handler);
            if (packet->f44 >= 200) {
                net_slot_clear(handler);
            }
        }
        break;
    case 1:
    default:
        if (packet->message_type != 1) {
            return -0x15;
        }
        break;
    }
    return 0;
}
