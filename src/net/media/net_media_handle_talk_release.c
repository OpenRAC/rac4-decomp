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
    u8 pad50[0x3C];
    u16 *member_ids;
    Ent *talker_slots;
} Tbl;

typedef struct Msg {
    u16 member_id;
    u8 channel;
} Msg;

/* Message handler: empties the talker slot held by the member in the message, resets its buffer
   and reports the client it belongs to. Returns 8. */
s32 net_media_handle_talk_release(void *conn, s32 arg1, s32 arg2, Msg *message)
{
    Tbl *media;
    u16 *talkers;
    u32 i;
    u32 j;
    s32 event[6];

    media = net_media_get_session(conn);
    if (media == NULL) {
        return 8;
    }
    talkers = net_media_get_channel_talkers(conn, message->channel);
    if (talkers != NULL) {
        for (i = 0; i < media->talker_slot_count; i++) {
            if (message->member_id == talkers[i] || message->member_id == media->talker_slots[i].member_id) {
                talkers[i] = -2;
                media->talker_slots[i].member_id = -2;
                media_packet_ring_reset(media->talker_slots[i].ring);
                if (media->talker_callback != 0) {
                    for (j = 0; j < media->client_limit; j++) {
                        if (media->member_ids[j] == message->member_id) {
                            libc_memset(event, 0, 0x18);
                            event[5] = media->talker_callback_data;
                            event[1] = j;
                            ((void (*)(s32 *))media->talker_callback)(event);
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
    return 8;
}
