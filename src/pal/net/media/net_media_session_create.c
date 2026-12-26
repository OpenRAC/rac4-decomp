/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char _p0[0x8];
    s32 (*create_plane)(s32, s32);
    void (*destroy_plane)(s32);
    s32 (*create_image)(s32, s32);
    void (*destroy_image)(s32);
} Vt_18;

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
} Ent_C;

typedef struct {
    char _p0[0x8];
    u32 channel_count;
    u32 talker_slot_count;
    char _p10[0x48 - 0x10];
    s32 video_width;
    s32 video_height;
    void *capture_video;
    char _p54[0x60 - 0x54];
    void *f60;
} Params;

typedef struct {
    u32 client_limit;
    char _p4[0x78 - 0x4];
    u8 current_channel;
    char _p79[0x88 - 0x79];
    u16 *channel_talkers;
    u16 *member_ids;
    Ent_C *talker_slots;
    s32 frame_buffer;
    u32 frame_buffer_size;
    s32 encoder;
    s32 y_plane;
    s32 u_plane;
    s32 v_plane;
    s32 image;
    s32 video_rings;
} Rec_B4;

extern Vt_18 *net_video_codec_api;
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
typedef struct Blk Blk;
extern Blk *media_packet_ring_create(void);
extern void media_packet_ring_destroy(s32 arg0);

/* Allocates and initialises the record for n (1..256) slots from params p; on any allocation failure releases what was
 * allocated and returns 0. */
Rec_B4 *net_media_session_create(u32 max_clients, Params *params) {
    Rec_B4 *media;
    s32 fail;
    s32 width;
    s32 height;
    u32 i;

    fail = 1;
    if (max_clients - 1 >= 0x100) {
        return 0;
    }
    do {
        if (dme_heap_calloc((s32 *)&media, sizeof(Rec_B4)) != 0) {
            break;
        }
        if (dme_heap_calloc((s32 *)&media->member_ids, max_clients * 2) != 0) {
            break;
        }
        media->frame_buffer_size = 0x800;
        if (params->capture_video != 0) {
            width = params->video_width;
            height = params->video_height;
            if (dme_heap_calloc(&media->video_rings, max_clients * 4) != 0) {
                break;
            }
            media->y_plane = net_video_codec_api->create_plane(width, height);
            media->u_plane = net_video_codec_api->create_plane(width / 2, height / 2);
            media->v_plane = net_video_codec_api->create_plane(width / 2, height / 2);
            media->image = net_video_codec_api->create_image(width, height);
            if (media->y_plane == 0 || media->u_plane == 0 || media->v_plane == 0 || media->image == 0) {
                break;
            }
            media->frame_buffer_size = 0x7E00;
        } else if (params->f60 != 0) {
            if (dme_heap_calloc(&media->video_rings, max_clients * 4) != 0) {
                break;
            }
            media->frame_buffer_size = 0x7E00;
        }
        if (dme_heap_calloc(&media->frame_buffer, media->frame_buffer_size) != 0) {
            break;
        }
        if (dme_heap_calloc((s32 *)&media->channel_talkers, params->talker_slot_count * params->channel_count * 2) != 0) {
            break;
        }
        if (dme_heap_calloc((s32 *)&media->talker_slots, params->talker_slot_count * sizeof(Ent_C)) != 0) {
            break;
        }
        for (i = 0; i < params->talker_slot_count; i++) {
            media->talker_slots[i].f8 = 0xFFFE;
            media->talker_slots[i].f4 = (s32)media_packet_ring_create();
            if (media->talker_slots[i].f4 == 0) {
                break;
            }
        }
        fail = 0;
    } while (0);
    if (fail != 0) {
        if (media->image != 0) {
            net_video_codec_api->destroy_image(media->image);
        }
        if (media->y_plane != 0) {
            net_video_codec_api->destroy_plane(media->y_plane);
        }
        if (media->u_plane != 0) {
            net_video_codec_api->destroy_plane(media->u_plane);
        }
        if (media->v_plane != 0) {
            net_video_codec_api->destroy_plane(media->v_plane);
        }
        for (i = 0; i < params->talker_slot_count; i++) {
            media_packet_ring_destroy(media->talker_slots[i].f4);
        }
        dme_heap_free(&media->video_rings);
        dme_heap_free((s32 *)&media->talker_slots);
        dme_heap_free((s32 *)&media->channel_talkers);
        dme_heap_free(&media->frame_buffer);
        dme_heap_free((s32 *)&media->member_ids);
        dme_heap_free((s32 *)&media);
        return 0;
    }
    for (i = 0; i < params->channel_count * params->talker_slot_count; i++) {
        media->channel_talkers[i] = 0xFFFE;
    }
    for (i = 0; i < max_clients; i++) {
        media->member_ids[i] = 0xFFFE;
    }
    media->client_limit = max_clients;
    media->current_channel = 0xFF;
    return media;
}
