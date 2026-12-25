/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char _p0[0x8];
    s32 (*f8)(s32, s32);
    void (*fC)(s32);
    s32 (*f10)(s32, s32);
    void (*f14)(s32);
} Vt_18;

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
} Ent_C;

typedef struct {
    char _p0[0x8];
    u32 f8;
    u32 fC;
    char _p10[0x48 - 0x10];
    s32 f48;
    s32 f4C;
    void *f50;
    char _p54[0x60 - 0x54];
    void *f60;
} Params;

typedef struct {
    u32 f0;
    char _p4[0x78 - 0x4];
    u8 f78;
    char _p79[0x88 - 0x79];
    u16 *f88;
    u16 *f8C;
    Ent_C *f90;
    s32 f94;
    u32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
} Rec_B4;

extern Vt_18 *net_video_codec_api;
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
typedef struct Blk Blk;
extern Blk *media_packet_ring_create(void);
extern void func_01ED3AE0(s32 arg0);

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
        if (dme_heap_calloc((s32 *)&media->f8C, max_clients * 2) != 0) {
            break;
        }
        media->f98 = 0x800;
        if (params->f50 != 0) {
            width = params->f48;
            height = params->f4C;
            if (dme_heap_calloc(&media->fB0, max_clients * 4) != 0) {
                break;
            }
            media->fA0 = net_video_codec_api->f8(width, height);
            media->fA4 = net_video_codec_api->f8(width / 2, height / 2);
            media->fA8 = net_video_codec_api->f8(width / 2, height / 2);
            media->fAC = net_video_codec_api->f10(width, height);
            if (media->fA0 == 0 || media->fA4 == 0 || media->fA8 == 0 || media->fAC == 0) {
                break;
            }
            media->f98 = 0x7E00;
        } else if (params->f60 != 0) {
            if (dme_heap_calloc(&media->fB0, max_clients * 4) != 0) {
                break;
            }
            media->f98 = 0x7E00;
        }
        if (dme_heap_calloc(&media->f94, media->f98) != 0) {
            break;
        }
        if (dme_heap_calloc((s32 *)&media->f88, params->fC * params->f8 * 2) != 0) {
            break;
        }
        if (dme_heap_calloc((s32 *)&media->f90, params->fC * sizeof(Ent_C)) != 0) {
            break;
        }
        for (i = 0; i < params->fC; i++) {
            media->f90[i].f8 = 0xFFFE;
            media->f90[i].f4 = (s32)media_packet_ring_create();
            if (media->f90[i].f4 == 0) {
                break;
            }
        }
        fail = 0;
    } while (0);
    if (fail != 0) {
        if (media->fAC != 0) {
            net_video_codec_api->f14(media->fAC);
        }
        if (media->fA0 != 0) {
            net_video_codec_api->fC(media->fA0);
        }
        if (media->fA4 != 0) {
            net_video_codec_api->fC(media->fA4);
        }
        if (media->fA8 != 0) {
            net_video_codec_api->fC(media->fA8);
        }
        for (i = 0; i < params->fC; i++) {
            func_01ED3AE0(media->f90[i].f4);
        }
        dme_heap_free(&media->fB0);
        dme_heap_free((s32 *)&media->f90);
        dme_heap_free((s32 *)&media->f88);
        dme_heap_free(&media->f94);
        dme_heap_free((s32 *)&media->f8C);
        dme_heap_free((s32 *)&media);
        return 0;
    }
    for (i = 0; i < params->f8 * params->fC; i++) {
        media->f88[i] = 0xFFFE;
    }
    for (i = 0; i < max_clients; i++) {
        media->f8C[i] = 0xFFFE;
    }
    media->f0 = max_clients;
    media->f78 = 0xFF;
    return media;
}
