/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00131398 (NTSC-U func_00131398, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x13C];
    int mb_width;
    int mb_height;
    u8 pad144[0x184 - 0x144];
    int picture_structure;
    u8 pad188[0x820 - 0x188];
    int current_buffer;
    int f824;
    u8 pad828[0x848 - 0x828];
    int next_bits;
    int bits_valid;
    u8 pad850[0x868 - 0x850];
    int mpeg;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} MpegDecoder;
extern char str_skip_to_the_next_picture[];
int mpeg_decode_slice(void *s, int n);
void mpeg_bits_wait_ipu(void *s);
int mpeg_request_input(int x);
void mpeg_abort_ipu_dma(void);
void mpeg_recover_from_bdec_error(void *s);
void mpeg_do_motion_compensation(void *s, int var1);
extern s32 mpeg_error();

static inline int var2(MpegDecoder *s)
{
    int ok;
    u32 bp;
    long top;
    u32 t;
    int k;

    ok = 1;
    mpeg_bits_wait_ipu(s);
    mpeg_bits_wait_ipu(s);
    while (*(volatile u32 *)0x1000B020 != 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        if (*(volatile u32 *)0x1000B420 == 0 && !(*(volatile u32 *)0x1000B400 & 0x100)) {
            mpeg_request_input(s->mpeg);
        }
        if (s->aborted) {
            mpeg_abort_ipu_dma();
            return 0;
        }
    }
    bp = *(volatile u32 *)0x10002020;
    top = *(volatile long *)0x10002030;
    s->next_bits = top;
    if (top < 0) {
        t = bp & 0x1F;
        if (t) {
            k = 0x20 - t;
        } else {
            k = 0;
        }
    } else {
        k = 0x20;
    }
    s->bits_valid = k;
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        mpeg_recover_from_bdec_error(s);
        ok = 0;
    }
    return ok;
}

/* Decodes all macroblocks of the current picture, waits for the IPU and DMA to finish and
   flushes the last reconstruction. Returns 1 on success, 0 on a decode error and 4 if aborted. */
int mpeg_decode_picture_slices(MpegDecoder *decoder)
{
    int mb_count;
    int status;

    decoder->current_buffer = 0;
    decoder->f824 = 0;
    mb_count = decoder->mb_width * decoder->mb_height;
    if (decoder->picture_structure != 3) {
        mb_count >>= 1;
    }
    do {
        status = mpeg_decode_slice(decoder, mb_count);
    } while (status == 1 || status == 3);
    if (!var2(decoder)) {
        if (decoder->aborted) {
            return 4;
        }
        status = 2;
    }
    while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
    }
    if (status == 0) {
        mpeg_do_motion_compensation(decoder, decoder->current_buffer == 0);
    }
    if ((u32)(status - 1) < 2) {
        mpeg_error(decoder, str_skip_to_the_next_picture);
    }
    return status == 0;
}
