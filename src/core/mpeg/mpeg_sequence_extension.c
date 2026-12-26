/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001345A8 (NTSC-U func_001345A8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x134];
    u32 horizontal_size;
    u32 vertical_size;
    u8 pad13C[0x144 - 0x13C];
    int bit_rate;
    int vbv_buffer_size;
    int progressive_sequence;
    int chroma_format;
    u8 pad154[0x858 - 0x154];
    int is_mpeg2;
} MpegDecoder;
extern char str_chroma_format_needs_to_be_1[];
extern char str_unsupported_profile_level[];
int mpeg_get_bits(void *s, int n);
extern s32 mpeg_error();

/* Reads an MPEG-2 sequence extension: checks the profile/level and chroma format and widens the
   size and bit rate fields. It also selects MPEG-2 decoding on the IPU. */
void mpeg_sequence_extension(MpegDecoder *decoder)
{
    u32 bits;
    u32 var1;
    u32 var2;
    u32 var3;
    u32 var4;
    u32 var5;

    decoder->is_mpeg2 = 1;
    *(u32 *)0x10002010 &= ~0x800000;
    bits = (u32)mpeg_get_bits(decoder, 0x1C);
    var4 = (bits >> 1) & 0xFFF;
    decoder->chroma_format = (bits >> 17) & 3;
    var3 = (bits >> 13) & 3;
    var2 = (bits >> 15) & 3;
    if (decoder->chroma_format != 1) {
        mpeg_error(decoder, str_chroma_format_needs_to_be_1);
    }
    decoder->progressive_sequence = (bits >> 19) & 1;
    var1 = bits >> 20;
    var5 = (u32)mpeg_get_bits(decoder, 0x10) >> 8;
    if (var1 != 0x48 && var1 != 0x58 && var1 != 0x44) {
        mpeg_error(decoder, str_unsupported_profile_level);
    }
    decoder->horizontal_size = (var2 << 12) | (decoder->horizontal_size & 0xFFF);
    decoder->vertical_size = (var3 << 12) | (decoder->vertical_size & 0xFFF);
    decoder->bit_rate += var4 << 18;
    decoder->vbv_buffer_size += var5 << 10;
}
