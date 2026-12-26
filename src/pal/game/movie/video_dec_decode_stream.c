#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
/*
 * Acquisition/tile-loop C structure adapted from the OpenRAC RAC3
 * decompilation contributors' func_003AD288 (GPL version 3):
 * games/rac3/ntsc/src/frontbin/3ABA48.c, commit
 * 73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde.
 * PAL addresses, interfaces and data layout verified against RAC4 retail.
 * See LICENSE and THIRD_PARTY_NOTICES.md.
 */
typedef struct Video {
    u8 *pixels;
    u8 *packets;
    u8 p8[8];
    s32 count;
} Video;
extern Video *movie_frame_queue;
extern const char str_sce_mpeg_get_picture_decode_error[], str_decode_thread_aborted[];
extern void movie_thread_yield(void);
extern void *vo_buf_get_data(Video *);
extern s32 mpeg_get_picture(void *, const void *, u32);
extern void movie_report_error(const char *);
extern void movie_build_frame_upload(void *, u32, s32, s32, s32);
extern void vo_buf_inc_count(Video *);
extern s32 mpeg_is_end(void *);
extern s32 video_dec_get_state(void *);
extern s32 libc_printf(const char *, ...);
extern s32 mpeg_reset(void *);
/* Decodes the movie into the video output ring until the stream ends, building each output
   buffer's frame upload packets on the first frame. Returns 1, or -1 when the decoder is
   aborted. */
s32 video_dec_decode_stream(void *decoder)
{
    s32 result = 1;
    void *frame_pixels;
    s32 i;
    s32 width, height;
    Video *vo_buf;
    while (!mpeg_is_end(decoder)) {
        if (video_dec_get_state(decoder) == 1) {
            result = -1;
            libc_printf(str_decode_thread_aborted);
            break;
        }
        while ((frame_pixels = vo_buf_get_data(movie_frame_queue)) == NULL) {
            movie_thread_yield();
        }
        if (mpeg_get_picture(decoder, frame_pixels, 0x340) < 0)
            movie_report_error(str_sce_mpeg_get_picture_decode_error);
        if (*(s32 *)((u32)decoder + 8) == 0) {
            width = *(s32 *)decoder;
            height = *(s32 *)((u32)decoder + 4);
            i = 0;
            vo_buf = movie_frame_queue;
            if (i < vo_buf->count) {
                do {
                    movie_build_frame_upload(vo_buf->packets + (u32)i * 0x27E40 + 0x40,
                                  (u32)vo_buf->pixels + (u32)i * 0xD0000, 0, width, height);
                    movie_build_frame_upload(movie_frame_queue->packets + (u32)i * 0x27E40 + 0x13F40,
                                  (u32)movie_frame_queue->pixels + (u32)i * 0xD0000, 1, width, height);
                    ++i;
                    vo_buf = movie_frame_queue;
                } while (i < vo_buf->count);
            }
        }
        vo_buf_inc_count(movie_frame_queue);
        movie_thread_yield();
    }
    mpeg_reset(decoder);
    return result;
}
