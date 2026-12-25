#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Stream {
    u8 prefix[0x48];
    u8 ring[0x60];
    s32 state;
} Stream;
typedef struct {
    u8 bytes[4];
} Command;
extern Command video_end_code[];
extern Stream *video_decoder;
extern void video_dec_begin_put(Stream *, u8 **, s32 *, u8 **, s32 *);
extern s32 copy_two_spans_game(u8 *, s32, u8 *, s32, const void *, s32, const void *, s32);
extern void video_dec_end_put(Stream *, s32);
extern void vi_buf_flush(void *);
/* Appends a 4-byte end code to the video input, rounds the ring up to a whole block and moves an
   idle decoder to state 2. Returns 0 when there is no room yet. */
s32 video_dec_flush(Stream *decoder)
{
    Command end_code = video_end_code[0];
    u8 *first;
    s32 first_size;
    u8 *second;
    s32 second_size;
    s32 copied;
    video_dec_begin_put(decoder, &first, &first_size, &second, &second_size);
    if (first_size + second_size < 4)
        return 0;
    copied = copy_two_spans_game((u8 *)(((u32)first & 0x0FFFFFFF) | 0x20000000), first_size,
                           (u8 *)(((u32)second & 0x0FFFFFFF) | 0x20000000), second_size, &end_code, 4, 0, 0);
    video_dec_end_put(video_decoder, copied);
    vi_buf_flush(decoder->ring);
    if (decoder->state == 0)
        decoder->state = 2;
    return 1;
}
