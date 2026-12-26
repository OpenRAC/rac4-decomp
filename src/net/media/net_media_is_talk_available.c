/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern u16 *net_media_get_channel_talkers(void *, u8);
extern s32 net_transport_api[];

typedef struct MediaSession {
    u8 pad0[0x14];
    u32 talker_slot_count;
    u8 pad1[0x60];
    u8 current_channel;
    s32 talk_pending;
} MediaSession;

typedef struct Type3 {
    u8 pad0[0x14];
    s32 talker_slot_count;
} Type3;

typedef struct MediaConnection {
    u8 pad0[0x474];
    s32 transport_handle;
    u8 pad1[0x10];
    Type3 *media;
} MediaConnection;

typedef struct TransportApi {
    u8 pad0[0x70];
    s32 (*get_member_count)(s32, u8, u32 *);
} TransportApi;

extern MediaSession *net_media_get_session(MediaConnection *arg0);

/* Sets `*result` to 1 when the current channel has at least two members and either the pending
   flag is set, a talker slot is free, or the members outnumber the slots by one; otherwise 0.
   Returns 0 or an error code. */
s32 net_media_is_talk_available(MediaConnection *conn, s32 *result) {
    u32 member_count;
    s32 has_free_slot;
    s32 r;
    MediaSession *media;
    u16 *talkers;
    u16 *var_a0;
    u32 temp_a1;
    u32 var_a2;
    TransportApi *obj;

    has_free_slot = 0;
    if (result == 0) {
        return 0x17;
    }
    media = net_media_get_session(conn);
    if (media == 0) {
        return 0x17;
    }
    talkers = net_media_get_channel_talkers(conn, media->current_channel);
    if (talkers != 0) {
        temp_a1 = media->talker_slot_count;
        var_a2 = 0;
        if (temp_a1 != 0) {
            var_a0 = talkers;
            do {
                if (*var_a0 == 0xFFFE) {
                    has_free_slot = 1;
                }
                var_a0++;
                var_a2++;
            } while (var_a2 < temp_a1);
        }
    }
    obj = (TransportApi *)net_transport_api[0];
    r = dme_map_transport_error(obj->get_member_count(conn->transport_handle, media->current_channel, &member_count));
    if (r != 0) {
        return r;
    }
    if (member_count < 2) {
        *result = 0;
    } else if (media->talk_pending != 0) {
        *result = 1;
    } else if (has_free_slot != 0) {
        *result = 1;
    } else if (conn->media->talker_slot_count + 1 == member_count) {
        *result = 1;
    } else {
        *result = 0;
    }
    return 0;
}
