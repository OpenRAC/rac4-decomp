/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { void *p; s32 n; } GatherPiece;
typedef struct {
    GatherPiece pieces[8];
    s32 total_size;
    s32 count;
} GatherList;

typedef struct {
    s32 y_plane;
    s32 u_plane;
    s32 v_plane;
    s32 status;
    void *user_data;
} PlaneCaptureRequest;

typedef struct {
    u8 *buffer;
    s32 capacity;
    s32 length;
    s8 flags;
    void *user_data;
} EncodedCaptureRequest;

typedef struct {
    u8 pad0[0x50];
    s32 video_width;
    s32 video_height;
    void (*capture_video)(PlaneCaptureRequest *);
    void *capture_video_data;
    s32 f60[2];
    s32 (*capture_encoded_video)(EncodedCaptureRequest *);
    void *capture_encoded_video_data;
    s32 f70[2];
    u8 current_channel;
    u8 pad79[0x1B];
    u8 *frame_buffer;
    s32 frame_buffer_size;
    s32 f9C;
    s32 y_plane;
    s32 u_plane;
    s32 v_plane;
} MediaSession;

typedef struct {
    u8 pad0[0x474];
    void *transport_handle;
} MediaConnection;

typedef struct {
    s32 f0[28];
    s32 (*get_member_count)(s32, u8, u32 *);
    s32 f74;
    s32 (*send_channel)(s32, u8, s32, u16, s32, GatherList *);
} TransportApi;

typedef struct {
    s32 (*encode)(s32, s32, s32, s32, s32, u8 *);
} VideoCodecApi;

extern TransportApi *net_transport_api;
extern VideoCodecApi *net_video_codec_api;
extern s32 dme_map_transport_error(s32);
extern void dme_peer_flags(s8, u16 *);
extern MediaSession *net_media_get_session(MediaConnection *);

static __inline__ void set_sound(PlaneCaptureRequest *sound, s32 a, s32 b, s32 c, void *d) {
    sound->y_plane = a;
    sound->u_plane = b;
    sound->v_plane = c;
    sound->user_data = d;
    sound->status = 0;
}

/* Makes a list that names one piece of memory. */
static __inline__ void one_piece(GatherList *list, u8 *data, s32 size) {
    list->count = 0;
    list->total_size = 0;
    list->pieces[list->count].p = data;
    list->pieces[list->count].n = size;
    list->total_size += size;
    list->count++;
}

/* Sends local video on the current channel: captures a frame and encodes it, or takes already
   encoded data from the other capture callback, and sends it in pieces of 0x1F8 bytes with the
   first and last marked. Returns 0 or an error code. */
s32 net_media_send_video(MediaConnection *conn) {
    GatherList list;
    PlaneCaptureRequest planes;
    EncodedCaptureRequest encoded;
    u16 word;
    u32 member_count;
    MediaSession *media;
    s32 sent = 0;
    s32 result;
    s32 size;
    s32 end;
    s32 flags;
    s32 count;

    media = net_media_get_session(conn);
    if (media == 0) {
        return 0x1E;
    }
    result = dme_map_transport_error(net_transport_api->get_member_count(conn->transport_handle, media->current_channel, &member_count));
    if (result != 0) {
        return result;
    }
    if (media->capture_video != 0 && member_count >= 2) {
        set_sound(&planes, media->y_plane, media->u_plane, media->v_plane, media->capture_video_data);
        media->capture_video(&planes);
        if (planes.status == 0) {
            goto done;
        }
        size = net_video_codec_api->encode(media->video_width, media->video_height, media->y_plane, media->u_plane, media->v_plane, media->frame_buffer);
        if (size <= 0) {
            return 0;
        }
        do {
            if (sent == 0) {
                flags = 1;
                end = 0x1F8;
            } else {
                end = sent + 0x1F8;
                flags = end < size ? 0 : 2;
            }
            count = size < end ? size - sent : 0x1F8;
            flags |= 8;
            one_piece(&list, media->frame_buffer + sent, count);
            sent += count;
            result = dme_map_transport_error(net_transport_api->send_channel(conn->transport_handle, media->current_channel, 1, 0, flags, &list));
            if (result != 0) {
                return result;
            }
        } while (sent < size);
    } else if (media->capture_encoded_video != 0 && member_count >= 2) {
        encoded.buffer = media->frame_buffer;
        encoded.capacity = media->frame_buffer_size;
        encoded.flags = 0;
        encoded.user_data = media->capture_encoded_video_data;
        encoded.length = 0;
        media->capture_encoded_video(&encoded);
        size = (s32)encoded.length;
        if (size <= 0) {
            return 0;
        }
        dme_peer_flags(encoded.flags, &word);
        while (sent < size) {
            if (sent == 0) {
                flags = 3;
                end = 0x1F8;
            } else {
                end = sent + 0x1F8;
                flags = end < size ? 0 : 4;
            }
            count = size < end ? size - sent : 0x1F8;
            flags |= 8;
            one_piece(&list, media->frame_buffer + sent, count);
            sent += count;
            result = dme_map_transport_error(net_transport_api->send_channel(conn->transport_handle, media->current_channel, 2, word, flags, &list));
            if (result != 0) {
                return result;
            }
        }
    }
done:
    return 0;
}
