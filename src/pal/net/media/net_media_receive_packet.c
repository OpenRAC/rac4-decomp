/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/net.h"

typedef struct Ent {
    s32 f0;
    void *ring;
    u16 member_id;
    u16 fA;
} Ent;

typedef struct Tbl {
    u8 pad0[0x14];
    u32 talker_slot_count;
    u8 pad18[0x60];
    u8 current_channel;
    u8 pad79[0x17];
    Ent *talker_slots;
    u8 pad94[0x1C];
    void **video_rings;
} Tbl;

extern Tbl *net_media_get_session(void *s);
extern u16 *net_media_get_channel_talkers(void *s, u8 ch);
extern void media_packet_ring_reset(void *o);
extern void media_packet_ring_push(void *o, u8 flags, u16 seq, void *data, u32 len);
extern void *media_fragment_ring_create(void);
extern void media_fragment_ring_write(void *o, u32 seq, void *data, u32 len);

/* Packet receive callback: routes a packet to the slot entry matching id (claiming a free 0xFFFE slot if none), or with flag 8 to the per-id object in fB0. */
void net_media_receive_packet(u16 id, u8 channel, s32 unused, u8 flags, u16 seq, void *data, u32 len, void *conn) {
    Tbl *media;
    u16 *talkers;
    void *o;
    u32 r;
    u32 i;
    s32 fresh;
    u32 mode;

    if (conn == NULL) {
        return;
    }
    media = net_media_get_session(conn);
    if (media == NULL) {
        return;
    }
    if (channel != media->current_channel) {
        return;
    }
    if (!(flags & 8)) {
        talkers = net_media_get_channel_talkers(conn, channel);
        r = media->talker_slot_count;
        fresh = 0;
        for (i = 0; i < media->talker_slot_count; i++) {
            if (id == talkers[i]) {
                r = i;
                fresh = 0;
                break;
            }
            if (id == media->talker_slots[i].member_id) {
                r = i;
                fresh = 0;
                break;
            }
            if (r == media->talker_slot_count && media->talker_slots[i].member_id == 0xFFFE && talkers[i] == media->talker_slots[i].member_id) {
                fresh = 1;
                r = i;
            }
        }
        if (r != media->talker_slot_count) {
            if (fresh) {
                media_packet_ring_reset(media->talker_slots[r].ring);
                media->talker_slots[r].member_id = id;
            }
            media_packet_ring_push(media->talker_slots[r].ring, flags, seq, data, len);
        }
    } else {
        flags &= ~8;
        o = media->video_rings[id];
        if (o == NULL) {
            o = media_fragment_ring_create();
            if (o == NULL) {
                return;
            }
            media->video_rings[id] = o;
        }
        if (flags == 1) {
            mode = 0x20000000;
        } else if (flags == 2) {
            mode = 0x40000000;
        } else {
            mode = 0;
        }
        media_fragment_ring_write(o, mode | seq, data, len);
    }
}
