/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xC]; void (*destroy_plane)(s32); char _p10[4]; void (*destroy_image)(s32); } Vt_18;
typedef struct { s32 decoder; s32 ring; s32 f8; } Ent_C;
typedef struct { s32 client_limit; char _p4[0x10]; s32 talker_slot_count; char _p18[0x70]; s32 channel_talkers; s32 member_ids; Ent_C *talker_slots; s32 frame_buffer; s32 f98; s32 encoder; s32 y_plane; s32 u_plane; s32 v_plane; s32 image; s32 **video_rings; } Rec_B4;
typedef struct { char _p0[0x488]; Rec_B4 *media; } Obj_48c;
extern Vt_18 *net_video_codec_api;
extern s32 dme_heap_free(void *);
extern void media_codec_destroy(void *arg0);
extern void media_packet_ring_destroy(s32 arg0);
extern void media_fragment_ring_destroy(s32 arg0);

/* Releases the callbacks, tables and links of the record at arg0 + 0x488 and returns 0; returns 0x17 when the record is missing. */
s32 net_media_session_destroy(Obj_48c *arg0) {
    Rec_B4 *s1;
    u32 i;

    if (arg0 == 0) {
        return 0x17;
    }
    s1 = arg0->media;
    if (s1 == 0) {
        return 0x17;
    }
    if (s1->image != 0) {
        net_video_codec_api->destroy_image(s1->image);
    }
    if (s1->y_plane != 0) {
        net_video_codec_api->destroy_plane(s1->y_plane);
    }
    if (s1->u_plane != 0) {
        net_video_codec_api->destroy_plane(s1->u_plane);
    }
    if (s1->v_plane != 0) {
        net_video_codec_api->destroy_plane(s1->v_plane);
    }
    if (s1->video_rings != 0) {
        for (i = 0; i < s1->client_limit; i++) {
            if (s1->video_rings[i] != 0) {
                media_fragment_ring_destroy((s32)s1->video_rings[i]);
            }
        }
        dme_heap_free(&s1->video_rings);
    }
    if (s1->talker_slots != 0) {
        for (i = 0; i < s1->talker_slot_count; i++) {
            if (s1->talker_slots[i].ring != 0) {
                media_packet_ring_destroy(s1->talker_slots[i].ring);
            }
            if (s1->talker_slots[i].decoder != 0) {
                media_codec_destroy((void *)s1->talker_slots[i].decoder);
            }
        }
        dme_heap_free(&s1->talker_slots);
    }
    if (s1->encoder != 0) {
        media_codec_destroy((void *)s1->encoder);
    }
    if (s1->channel_talkers != 0) {
        dme_heap_free(&s1->channel_talkers);
    }
    if (s1->frame_buffer != 0) {
        dme_heap_free(&s1->frame_buffer);
    }
    if (s1->member_ids != 0) {
        dme_heap_free(&s1->member_ids);
    }
    dme_heap_free(&arg0->media);
    return 0;
}
