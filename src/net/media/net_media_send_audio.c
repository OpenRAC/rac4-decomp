/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 buffer;
    s32 capacity;
    s32 length;
    s8 flags;
    void *user_data;
    s32 f18[2];
} Req;

typedef struct {
    u8 pad0[0x14];
    u32 talker_slot_count;
    u8 pad18[0x40 - 0x18];
    void (*capture_audio)(Req *);
    void *capture_audio_data;
    u8 pad48[0x78 - 0x48];
    u8 current_channel;
    u8 pad79[3];
    s32 talk_pending;
    u8 pad80[0x14];
    s32 frame_buffer;
} Room;

typedef struct {
    u8 pad0[0x474];
    s32 transport_handle;
} Sess;

typedef struct {
    u8 pad0[0x14];
    s32 (*get_local_id)(s32, u16 *);
    u8 pad18[0x70 - 0x18];
    s32 (*get_member_count)(s32, u8, u32 *);
    s32 (*is_member)(s32, u8, u16, u32 *);
} Ops;

extern Ops *net_transport_api[];
extern Room *net_media_get_session(Sess *);
extern s32 dme_map_transport_error(s32);
extern u16 *net_media_get_channel_talkers(Sess *, u8);
extern s32 net_media_request_talker_slot(Sess *);
extern s32 net_media_send_audio_frame(Sess *, Req *);

/* When the channel has someone to talk to and a talker slot allows it, takes a frame from the
   audio capture callback and sends it. Returns 0 or an error code. */
s32 net_media_send_audio(Sess *session) {
    Req frame;
    u16 local_id;
    u32 is_member;
    u32 member_count;
    s32 has_free_slot;
    s32 flag;
    Room *media;
    s32 error;
    s32 r0;
    s32 r1;
    s32 r2;
    u16 *talkers;
    u32 i;
    has_free_slot = 0;
    member_count = 0;
    is_member = 0;
    media = net_media_get_session(session);
    if (media == 0) {
        return 0x17;
    }
    r0 = dme_map_transport_error(net_transport_api[0]->get_local_id(session->transport_handle, &local_id));
    if (r0 != 0) {
        return r0;
    }
    if (local_id == 0xFFFE) {
        return 0;
    }
    r1 = dme_map_transport_error(net_transport_api[0]->is_member(session->transport_handle, media->current_channel, local_id, &is_member));
    if (r1 != 0) {
        return r1;
    }
    if (is_member == 0) {
        return 0;
    }
    r2 = dme_map_transport_error(net_transport_api[0]->get_member_count(session->transport_handle, media->current_channel, &member_count));
    if (r2 != 0) {
        return r2;
    }
    if (member_count < 2) {
        return 0;
    }
    if (media->talk_pending == 0) {
        talkers = net_media_get_channel_talkers(session, media->current_channel);
        if (talkers != 0) {
            for (i = 0; i < media->talker_slot_count; i++) {
                if (talkers[i] == 0xFFFE) {
                    has_free_slot = 1;
                }
            }
        }
    }
    if (media->talk_pending != 0 || has_free_slot || media->talker_slot_count + 1 == member_count) {
        frame.buffer = media->frame_buffer;
        frame.flags = 0;
        frame.capacity = 0x800;
        frame.user_data = media->capture_audio_data;
        frame.f0 = 0;
        frame.length = 0;
        if (media->capture_audio != 0) {
            media->capture_audio(&frame);
        }
        if (frame.length != 0) {
            flag = media->talk_pending;
            frame.buffer = media->frame_buffer;
            if (flag == 0) {
                error = net_media_request_talker_slot(session);
                if (error != 0) {
                    return error;
                }
            }
            error = net_media_send_audio_frame(session, &frame);
            if (error != 0) {
                return error;
            }
        }
    }
    return 0;
}
