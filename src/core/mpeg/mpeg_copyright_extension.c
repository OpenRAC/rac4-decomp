/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134E48 (NTSC-U func_00134E48, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 mpeg_get_bits();
/* Reads and discards the fields of a copyright extension and returns the last of them. */
u32 mpeg_copyright_extension(void *decoder) {
    mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 8);
    mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 7);
    mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 0x14);
    mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 0x16);
    mpeg_get_bits(decoder, 1);
    return mpeg_get_bits(decoder, 0x16);
}
