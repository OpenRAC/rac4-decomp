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
    u8 pad50[0x3C];
    u16 *f8C;
    Ent *f90;
} Tbl;

typedef struct Msg {
    u16 f0;
    u8 f2;
} Msg;

/* Message handler: empties the talker slot held by the member in the message, resets its buffer
   and reports the client it belongs to. Returns 8. */
s32 func_01ED1C78(void *conn, s32 arg1, s32 arg2, Msg *message)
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
    talkers = net_media_get_channel_talkers(conn, message->f2);
    if (talkers != NULL) {
        for (i = 0; i < media->f14; i++) {
            if (message->f0 == talkers[i] || message->f0 == media->f90[i].f8) {
                talkers[i] = -2;
                media->f90[i].f8 = -2;
                media_packet_ring_reset(media->f90[i].f4);
                if (media->f48 != 0) {
                    for (j = 0; j < media->f0; j++) {
                        if (media->f8C[j] == message->f0) {
                            libc_memset(event, 0, 0x18);
                            event[5] = media->f4C;
                            event[1] = j;
                            ((void (*)(s32 *))media->f48)(event);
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
