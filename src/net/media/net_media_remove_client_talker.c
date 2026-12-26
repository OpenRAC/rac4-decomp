/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern u16 *net_media_get_channel_talkers(void *, u8);
extern void *net_media_get_session(void *arg0);
extern void media_packet_ring_reset(void *o);

typedef struct Ent {
    s32 f0;
    void *ring;
    u16 member_id;
    u16 fA;
} Ent;

typedef struct Tbl {
    u32 client_limit;
    u8 pad4[0x10];
    u32 talker_slot_count;
    u8 pad18[0x30];
    s32 talker_callback;
    s32 talker_callback_data;
    u8 pad50[0x28];
    u8 current_channel;
    u8 pad79[0x13];
    u16 *member_ids;
    Ent *talker_slots;
} Tbl;

// Releases the entry matching slot client of a session table and notifies the callback.
s32 net_media_remove_client_talker(void *conn, u32 client) {
    Tbl *media;
    u16 *talkers;
    Ent *slot;
    u32 i;
    s32 event[6];

    if (conn == NULL) {
        return 0x17;
    }
    media = net_media_get_session(conn);
    if (media == NULL) {
        return 0x17;
    }
    if (client >= media->client_limit) {
        return 0x17;
    }
    talkers = net_media_get_channel_talkers(conn, media->current_channel);
    if (talkers == NULL) {
        return (s32)talkers;
    }
    i = 0;
    if (media->talker_slot_count != 0) {
        slot = media->talker_slots;
        do {
            if (media->member_ids[client] == *talkers) {
                *talkers = -2;
                slot->member_id = -2;
                media_packet_ring_reset(slot->ring);
                if (media->talker_callback != 0) {
                    libc_memset(event, 0, 0x18);
                    event[5] = media->talker_callback_data;
                    event[1] = client;
                    ((void (*)(s32 *))media->talker_callback)(event);
                }
                return 0;
            }
            if (slot->member_id == media->member_ids[client]) {
                *talkers = -2;
                slot->member_id = -2;
                media_packet_ring_reset(slot->ring);
                return 0;
            }
            slot++;
            talkers++;
            i++;
        } while (i < media->talker_slot_count);
    }
    return 0;
}
