/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001345A8 (NTSC-U func_001345A8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} MpegDecoder;
extern char D_00195378[];
extern char D_001953A0[];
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

    decoder->f858 = 1;
    *(u32 *)0x10002010 &= ~0x800000;
    bits = (u32)mpeg_get_bits(decoder, 0x1C);
    var4 = (bits >> 1) & 0xFFF;
    decoder->f150 = (bits >> 17) & 3;
    var3 = (bits >> 13) & 3;
    var2 = (bits >> 15) & 3;
    if (decoder->f150 != 1) {
        mpeg_error(decoder, D_00195378);
    }
    decoder->f14C = (bits >> 19) & 1;
    var1 = bits >> 20;
    var5 = (u32)mpeg_get_bits(decoder, 0x10) >> 8;
    if (var1 != 0x48 && var1 != 0x58 && var1 != 0x44) {
        mpeg_error(decoder, D_001953A0);
    }
    decoder->f134 = (var2 << 12) | (decoder->f134 & 0xFFF);
    decoder->f138 = (var3 << 12) | (decoder->f138 & 0xFFF);
    decoder->f144 += var4 << 18;
    decoder->f148 += var5 << 10;
}
