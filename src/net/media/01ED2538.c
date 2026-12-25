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
    void *f4;
    u16 f8;
    u16 fA;
} Ent;

typedef struct Tbl {
    u32 f0;
    u8 pad4[0x10];
    u32 f14;
    u8 pad18[0x30];
    s32 f48;
    s32 f4C;
    u8 pad50[0x28];
    u8 f78;
    u8 pad79[0x13];
    u16 *f8C;
    Ent *f90;
} Tbl;

// Releases the entry matching slot client of a session table and notifies the callback.
s32 func_01ED2538(void *conn, u32 client) {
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
    if (client >= media->f0) {
        return 0x17;
    }
    talkers = net_media_get_channel_talkers(conn, media->f78);
    if (talkers == NULL) {
        return (s32)talkers;
    }
    i = 0;
    if (media->f14 != 0) {
        slot = media->f90;
        do {
            if (media->f8C[client] == *talkers) {
                *talkers = -2;
                slot->f8 = -2;
                media_packet_ring_reset(slot->f4);
                if (media->f48 != 0) {
                    libc_memset(event, 0, 0x18);
                    event[5] = media->f4C;
                    event[1] = client;
                    ((void (*)(s32 *))media->f48)(event);
                }
                return 0;
            }
            if (slot->f8 == media->f8C[client]) {
                *talkers = -2;
                slot->f8 = -2;
                media_packet_ring_reset(slot->f4);
                return 0;
            }
            slot++;
            talkers++;
            i++;
        } while (i < media->f14);
    }
    return 0;
}
