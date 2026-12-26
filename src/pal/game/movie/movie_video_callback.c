#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* Reference: OpenRAC/OpenRAC@73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde
 * OpenRAC/games/rac3/ntsc/src/frontbin/3ABA48.c func_003ABA48.
 * Independently reconstructed from RAC4 PAL retail. */
typedef struct Stream Stream;
typedef struct {
    u8 prefix[8];
    u8 *source;
    s32 size;
    u64 first, second;
} Block;
extern Stream *video_decoder;
extern char str_pts_buffer_overflow[];
extern void video_dec_begin_put(Stream *, u8 **, s32 *, u8 **, s32 *);
extern s32 copy_two_spans(u8 *, s32, u8 *, s32, const u8 *, s32, const u8 *, s32);
extern s32 video_dec_put_time_stamp(Stream *, u64, u64, const u8 *, s32);
extern void movie_report_error(const char *);
extern void video_dec_end_put(Stream *, s32);
/* Stream callback for video: copies a demuxed video block into the decoder's input buffer and
   queues its time stamps. Returns whether anything was copied. */
s32 movie_video_callback(s32 unused, Block *block, const u8 *buffer)
{
    u8 *first, *second;
    s32 firstSize, secondSize;
    s32 offset = *(const s32 *)(buffer + 0x50008);
    const u8 *source = block->source;
    s32 size = block->size;
    s32 first_part = (s32)((u32)buffer + offset - (u32)source);
    s32 second_part;
    s32 copied;
    if (size < first_part)
        first_part = size;
    second_part = size - first_part;
    video_dec_begin_put(video_decoder, &first, &firstSize, &second, &secondSize);
    copied = copy_two_spans((u8 *)(((u32)first & 0x0FFFFFFF) | 0x20000000), firstSize,
                           (u8 *)(((u32)second & 0x0FFFFFFF) | 0x20000000), secondSize, source, first_part, buffer, second_part);
    if (copied > 0) {
        if (!video_dec_put_time_stamp(video_decoder, block->first, block->second, first, copied))
            movie_report_error(str_pts_buffer_overflow);
    }
    video_dec_end_put(video_decoder, copied);
    return copied > 0;
}
