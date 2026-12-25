#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct Video {
    u8 *pixels;
    u8 *packets;
    u8 p8[8];
    s32 count;
} Video;
extern Video *D_00221EA8;
extern const char D_003D3248[], D_003D3230[];
extern void func_004EF3E0(void);
extern void *vo_buf_get_data(Video *);
extern s32 func_00142150(void *, const void *, u32);
extern void func_004EF6A0(const char *);
extern void movie_build_frame_upload(void *, u32, s32, s32, s32);
extern void vo_buf_inc_count(Video *);
extern s32 func_00142220(void *);
extern s32 func_004F1CA0(void *);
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
    while (!func_00142220(decoder)) {
        if (func_004F1CA0(decoder) == 1) {
            result = -1;
            libc_printf(D_003D3230);
            break;
        }
        while ((frame_pixels = vo_buf_get_data(D_00221EA8)) == NULL) {
            func_004EF3E0();
        }
        if (func_00142150(decoder, frame_pixels, 0x340) < 0)
            func_004EF6A0(D_003D3248);
        if (*(s32 *)((u32)decoder + 8) == 0) {
            width = *(s32 *)decoder;
            height = *(s32 *)((u32)decoder + 4);
            i = 0;
            vo_buf = D_00221EA8;
            if (i < vo_buf->count) {
                do {
                    movie_build_frame_upload(vo_buf->packets + (u32)i * 0x27E40 + 0x40,
                                  (u32)vo_buf->pixels + (u32)i * 0xD0000, 0, width, height);
                    movie_build_frame_upload(D_00221EA8->packets + (u32)i * 0x27E40 + 0x13F40,
                                  (u32)D_00221EA8->pixels + (u32)i * 0xD0000, 1, width, height);
                    ++i;
                    vo_buf = D_00221EA8;
                } while (i < vo_buf->count);
            }
        }
        vo_buf_inc_count(D_00221EA8);
        func_004EF3E0();
    }
    mpeg_reset(decoder);
    return result;
}
