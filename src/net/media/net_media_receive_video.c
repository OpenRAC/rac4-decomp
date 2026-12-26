/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 client;
    s32 image;
    s32 f8;
    s32 user_data;
} VideoImageEvent;

typedef struct {
    s32 client;
    s32 payload;
    s32 length;
    s32 fC;
    s32 user_data;
} VideoDataEvent;

typedef struct {
    u8 pad0[4];
    s32 (*decode)(s32, s32, s32, s32, s32, s32);
    u8 pad8[0x10];
    s32 (*convert_planes)(s32, s32, s32, s32);
} VideoCodecApi;

typedef struct {
    s32 client_limit;
    u8 pad4[0x4C];
    s32 video_width;
    s32 video_height;
    u8 pad58[8];
    s32 (*receive_video_image)(VideoImageEvent *);
    s32 receive_video_image_data;
    u8 pad68[8];
    void (*receive_video_data)(VideoDataEvent *);
    s32 receive_video_data_user;
    u8 pad78[0x14];
    u16 *member_ids;
    u8 pad90[4];
    s32 frame_buffer;
    s32 frame_buffer_size;
    u8 pad9C[4];
    s32 y_plane;
    s32 u_plane;
    s32 v_plane;
    s32 image;
    s32 *video_rings;
} MediaSession;

extern VideoCodecApi *net_video_codec_api;

extern MediaSession *net_media_get_session(void);
extern s32 media_fragment_ring_read(s32, s32, s32);

/* Dispatch positive-length messages with the index from the connection map. */
s32 net_media_receive_video(void) {
    MediaSession *c;
    s32 i;
    s32 j;
    s32 n;
    s32 idx;
    s32 len;

    idx = 0x100;
    c = net_media_get_session();
    if (c == 0) {
        return 0x1E;
    }
    for (i = 0; i < c->client_limit; i++) {
        if (c->video_rings == 0) {
            continue;
        }
        len = media_fragment_ring_read(c->video_rings[i], c->frame_buffer, c->frame_buffer_size);
        n = c->client_limit;
        for (j = 0; j < n; j++) {
            if (c->member_ids[j] == i) {
                idx = j;
                break;
            }
        }
        if (len <= 0) {
            continue;
        }
        if (c->receive_video_image != 0) {
            VideoImageEvent m;

            net_video_codec_api->decode(c->video_width, c->video_height, c->y_plane, c->u_plane, c->v_plane, c->frame_buffer);
            net_video_codec_api->convert_planes(c->y_plane, c->u_plane, c->v_plane, c->image);
            {
                s32 data = c->image;
                s32 user = c->receive_video_image_data;
                m.image = data;
                m.user_data = user;
            }
            m.client = idx;
            m.f8 = 0;
            c->receive_video_image(&m);
        } else if (c->receive_video_data != 0) {
            VideoDataEvent m;
            s32 data = c->frame_buffer;
            s32 user = c->receive_video_data_user;

            m.payload = data;
            m.length = len;
            m.user_data = user;
            m.client = idx;
            m.fC = 0;
            c->receive_video_data(&m);
        }
    }
    return 0;
}
