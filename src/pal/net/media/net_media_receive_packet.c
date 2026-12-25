/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/net.h"

typedef struct Ent {
    s32 f0;
    void *f4;
    u16 f8;
    u16 fA;
} Ent;

typedef struct Tbl {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[0x60];
    u8 f78;
    u8 pad79[0x17];
    Ent *f90;
    u8 pad94[0x1C];
    void **fB0;
} Tbl;

extern Tbl *net_media_get_session(void *s);
extern u16 *net_media_get_channel_talkers(void *s, u8 ch);
extern void media_packet_ring_reset(void *o);
extern void media_packet_ring_push(void *o, u8 flags, u16 seq, void *data, u32 len);
extern void *func_01ED3EA8(void);
extern void func_01ED3F48(void *o, u32 seq, void *data, u32 len);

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
    if (channel != media->f78) {
        return;
    }
    if (!(flags & 8)) {
        talkers = net_media_get_channel_talkers(conn, channel);
        r = media->f14;
        fresh = 0;
        for (i = 0; i < media->f14; i++) {
            if (id == talkers[i]) {
                r = i;
                fresh = 0;
                break;
            }
            if (id == media->f90[i].f8) {
                r = i;
                fresh = 0;
                break;
            }
            if (r == media->f14 && media->f90[i].f8 == 0xFFFE && talkers[i] == media->f90[i].f8) {
                fresh = 1;
                r = i;
            }
        }
        if (r != media->f14) {
            if (fresh) {
                media_packet_ring_reset(media->f90[r].f4);
                media->f90[r].f8 = id;
            }
            media_packet_ring_push(media->f90[r].f4, flags, seq, data, len);
        }
    } else {
        flags &= ~8;
        o = media->fB0[id];
        if (o == NULL) {
            o = func_01ED3EA8();
            if (o == NULL) {
                return;
            }
            media->fB0[id] = o;
        }
        if (flags == 1) {
            mode = 0x20000000;
        } else if (flags == 2) {
            mode = 0x40000000;
        } else {
            mode = 0;
        }
        func_01ED3F48(o, mode | seq, data, len);
    }
}
