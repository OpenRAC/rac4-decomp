/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    void *f0;
    u8 *f4;
    u16 f8;
} Chan;
typedef struct {
    u32 f0;
    s32 f4;
    u8 *f8;
    s32 fC;
    s32 f10;
    void *f14;
} Ev;
typedef struct {
    u32 f0;
    char _p4[0x10];
    u32 f14;
    char _p18[0x30];
    void (*f48)(Ev *);
    void *f4C;
    char _p50[0x28];
    u8 f78;
    char _p79[0x13];
    u16 *f8C;
    Chan *f90;
    u8 *f94;
    s32 f98;
} Room;

extern u8 D_001B7558[];
extern Room *net_media_get_session(void *);
extern u16 *net_media_get_channel_talkers(void *, u8);
extern s32 media_packet_ring_read(u8 *arg0, void **arg1, u8 *arg2, u32 arg3);
extern s32 media_codec_get_type(void *arg0);
extern void func_01ED3278(void *arg0);
extern void *media_codec_create(u32, s32);
extern s32 func_01ED32B8(void *arg0);
extern s32 func_01ED3670(void *, u8 *, s32, u8 *, s32);

/* Drains every channel of the session room and reports each packet through the room callback. */
s32 func_01ED0C50__pal(void *arg0) {
    Ev ev;
    u32 tag;
    Room *room;
    Chan *ch;
    u16 *keys;
    u32 i;
    u32 j;
    u32 slot;
    u32 key;
    s32 len;
    s32 sent;

    room = net_media_get_session(arg0);
    if (room == NULL) {
        return 0x1E;
    }
    for (i = 0; i < room->f14; i++) {
        ch = &room->f90[i];
        keys = net_media_get_channel_talkers(arg0, room->f78);
        do {
            len = media_packet_ring_read(ch->f4, (void **)&tag, D_001B7558, 0xF8);
            if (len != 0) {
                slot = 0x100;
                key = 0xFFFE;
                if (keys[i] != 0xFFFE) {
                    key = keys[i];
                } else if (ch->f8 != 0xFFFE) {
                    key = ch->f8;
                }
                for (j = 0; j < room->f0; j++) {
                    if (room->f8C[j] == key) {
                        slot = j;
                        break;
                    }
                }
                if (tag < 2) {
                    ev.f0 = tag;
                    ev.f4 = slot;
                    ev.f8 = D_001B7558;
                    ev.fC = len;
                    ev.f10 = 0;
                    ev.f14 = room->f4C;
                    if (room->f48 != NULL) {
                        room->f48(&ev);
                    }
                } else {
                    if (ch->f0 != NULL) {
                        if (tag != media_codec_get_type(ch->f0)) {
                            func_01ED3278(ch->f0);
                            ch->f0 = NULL;
                            ch->f0 = media_codec_create(tag, 2);
                            func_01ED32B8(ch->f0);
                        }
                    } else {
                        ch->f0 = media_codec_create(tag, 2);
                        func_01ED32B8(ch->f0);
                    }
                    if (ch->f0 == NULL) {
                        return 0x16;
                    }
                    sent = func_01ED3670(ch->f0, D_001B7558, len, room->f94, room->f98);
                    ev.f0 = tag;
                    ev.f4 = slot;
                    ev.f8 = room->f94;
                    ev.fC = sent;
                    ev.f10 = 0;
                    ev.f14 = room->f4C;
                    if (room->f48 != NULL) {
                        room->f48(&ev);
                    }
                }
            }
        } while (len != 0);
    }
    return 0;
}
