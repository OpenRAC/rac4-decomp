/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00133C58 (NTSC-U func_00133C58, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x12C];
    int error;
    u8 pad130[0x13C - 0x130];
    int mb_width;
    u8 pad140[0x1C0 - 0x140];
    int reset_dc;
    int quantizer_scale_code;
    u8 pad1C8[0x878 - 0x1C8];
    int aborted;
} MpegDecoder;
void mpeg_byte_align(void *s);
void mpeg_skip_start_code(void *s);
int mpeg_peek_bits(void *s, int n);
int mpeg_get_bits(void *s, int n);
void mpeg_header_skip_bits(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 mpeg_error();
extern char str_slice_start_code_0x_out_of[];
extern char str_sce_mpeg_slice_a0_error_happens[];

/* Finds the next slice start code, reads the quantiser scale and first address increment, and
   resets the motion predictors. Returns 0 on success, 1 on a bad increment and 2 if the start
   code is not a slice. */
int mpeg_read_slice_header(MpegDecoder *decoder, int a1, int *mb_address, int *mb_increment, int *predictors)
{
    int start_code;
    int v;

    decoder->error = 0;
    mpeg_byte_align(decoder);
    while (mpeg_peek_bits(decoder, 0x18) != 1 && decoder->aborted == 0) {
        mpeg_header_skip_bits(decoder, 8);
    }
    start_code = mpeg_peek_bits(decoder, 0x20);
    if ((u32)(start_code - 0x101) >= 0xAF) {
        mpeg_error_format(decoder, str_slice_start_code_0x_out_of, start_code);
        return 2;
    }
    mpeg_skip_start_code(decoder);
    decoder->quantizer_scale_code = mpeg_get_bits(decoder, 5);
    if (mpeg_get_bits(decoder, 1)) {
        mpeg_get_bits(decoder, 1);
        mpeg_header_skip_bits(decoder, 7);
        while (mpeg_get_bits(decoder, 1)) {
            mpeg_header_skip_bits(decoder, 8);
        }
    }
    v = mpeg_read_mb_address_increment(decoder);
    *mb_increment = v;
    if (decoder->error) {
        mpeg_error(decoder, str_sce_mpeg_slice_a0_error_happens);
        return 1;
    }
    *mb_address = ((start_code & 0xFF) - 1) * decoder->mb_width + v - 1;
    *mb_increment = 1;
    decoder->reset_dc = 1;
    predictors[5] = 0;
    predictors[4] = 0;
    predictors[1] = 0;
    predictors[0] = 0;
    predictors[7] = 0;
    predictors[6] = 0;
    predictors[3] = 0;
    predictors[2] = 0;
    return 0;
}
