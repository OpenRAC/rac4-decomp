/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    void *decoder;
    u8 *ring;
    u16 member_id;
} Chan;
typedef struct {
    u32 type;
    s32 client;
    u8 *payload;
    s32 length;
    s32 f10;
    void *user_data;
} Ev;
typedef struct {
    u32 client_limit;
    char _p4[0x10];
    u32 talker_slot_count;
    char _p18[0x30];
    void (*receive_audio)(Ev *);
    void *receive_audio_data;
    char _p50[0x28];
    u8 current_channel;
    char _p79[0x13];
    u16 *member_ids;
    Chan *talker_slots;
    u8 *decode_buffer;
    s32 decode_buffer_size;
} Room;

extern u8 net_media_receive_buffer[];
extern Room *net_media_get_session(void *);
extern u16 *net_media_get_channel_talkers(void *, u8);
extern s32 media_packet_ring_read(u8 *arg0, void **arg1, u8 *arg2, u32 arg3);
extern s32 media_codec_get_type(void *arg0);
extern void media_codec_destroy(void *arg0);
extern void *media_codec_create(u32, s32);
extern s32 media_codec_reset(void *arg0);
extern s32 media_codec_decode(void *, u8 *, s32, u8 *, s32);

/* Drains every channel of the session room and reports each packet through the room callback. */
s32 net_media_receive_audio(void *arg0) {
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
    for (i = 0; i < room->talker_slot_count; i++) {
        ch = &room->talker_slots[i];
        keys = net_media_get_channel_talkers(arg0, room->current_channel);
        do {
            len = media_packet_ring_read(ch->ring, (void **)&tag, net_media_receive_buffer, 0xF8);
            if (len != 0) {
                slot = 0x100;
                key = 0xFFFE;
                if (keys[i] != 0xFFFE) {
                    key = keys[i];
                } else if (ch->member_id != 0xFFFE) {
                    key = ch->member_id;
                }
                for (j = 0; j < room->client_limit; j++) {
                    if (room->member_ids[j] == key) {
                        slot = j;
                        break;
                    }
                }
                if (tag < 2) {
                    ev.type = tag;
                    ev.client = slot;
                    ev.payload = net_media_receive_buffer;
                    ev.length = len;
                    ev.f10 = 0;
                    ev.user_data = room->receive_audio_data;
                    if (room->receive_audio != NULL) {
                        room->receive_audio(&ev);
                    }
                } else {
                    if (ch->decoder != NULL) {
                        if (tag != media_codec_get_type(ch->decoder)) {
                            media_codec_destroy(ch->decoder);
                            ch->decoder = NULL;
                            ch->decoder = media_codec_create(tag, 2);
                            media_codec_reset(ch->decoder);
                        }
                    } else {
                        ch->decoder = media_codec_create(tag, 2);
                        media_codec_reset(ch->decoder);
                    }
                    if (ch->decoder == NULL) {
                        return 0x16;
                    }
                    sent = media_codec_decode(ch->decoder, net_media_receive_buffer, len, room->decode_buffer, room->decode_buffer_size);
                    ev.type = tag;
                    ev.client = slot;
                    ev.payload = room->decode_buffer;
                    ev.length = sent;
                    ev.f10 = 0;
                    ev.user_data = room->receive_audio_data;
                    if (room->receive_audio != NULL) {
                        room->receive_audio(&ev);
                    }
                }
            }
        } while (len != 0);
    }
    return 0;
}
