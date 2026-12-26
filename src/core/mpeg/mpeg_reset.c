/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00135C60 (NTSC-U func_00135C60, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 sequence_ended;
    s32 pending_count;
    s32 output_state;
    u8 pC[0x98 - 0xC];
    s32 last_pts;
    u8 p9C[0xC0 - 0x9C];
    s32 first_output_index;
    u8 pC4[0x128 - 0xC4];
    s32 picture_index;
    u8 p12C[0x858 - 0x12C];
    s32 is_mpeg2;
    u8 p85C[0x878 - 0x85C];
    s32 aborted;
} MpegDecoder;

typedef struct {
    u8 p0[8];
    s32 frame_index;
    u8 pC[0x40 - 0xC];
    MpegDecoder *decoder;
} Mpeg;

extern void mpeg_clear_each(MpegDecoder *);

/* Resets the decoder state for a new stream and selects MPEG-2 mode on the IPU. Returns 1. */
s32 mpeg_reset(Mpeg *mpeg) {
    MpegDecoder *decoder = mpeg->decoder;
    u32 v;

    decoder->aborted = 0;
    decoder->sequence_ended = 0;
    decoder->pending_count = 0;
    decoder->output_state = 0;
    mpeg->frame_index = 0;
    decoder->first_output_index = 0;
    decoder->last_pts = -1;
    mpeg_clear_each(decoder);
    decoder->picture_index = 0;
    decoder->is_mpeg2 = 0;
    v = *(u32 *)0x10002010;
    *(u32 *)0x10002010 = (v & 0xFF7FFFFF) | 0x800000;
    return 1;
}
