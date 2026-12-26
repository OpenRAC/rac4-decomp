/* C adapted from rac3-decomp func_003B14C0 (NTSC-U func_003B1320, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 audio_decoder_begin_put();
extern s32 audio_decoder_end_put();
typedef struct { u8 p0[8]; u32 payload; s32 size; } StreamData;
extern s32 movie_audio_decoder;
extern s32 copy_two_spans();
/* Stream callback for audio: copies a demuxed audio block, past its 4-byte header and across the
   read buffer's wrap, into the audio decoder. Returns whether anything was copied. */
s32 movie_audio_callback(s32 arg0, StreamData *block, u8 *read_buffer) {
    s32 v[4];
    s32 a0, a1, a2, a3;
    s32 t, q, second_part, first_part, copied;
    u32 source, end;
    t = *(s32 *)(read_buffer + 0x50008);
    source = block->payload + 4;
    end = (u32)read_buffer + t;
    source = (source >= end) ? source - t : source;
    q = block->size - 4;
    first_part = end - source;
    first_part = (q < first_part) ? q : first_part;
    second_part = q - first_part;
    audio_decoder_begin_put(movie_audio_decoder, v, &v[1], &v[2], &v[3]);
    a1 = v[1];
    a0 = v[0];
    a2 = v[2];
    a3 = v[3];
    copied = copy_two_spans(a0, a1, a2, a3, source, first_part, read_buffer, second_part);
    audio_decoder_end_put(movie_audio_decoder, copied);
    return copied > 0;
}
