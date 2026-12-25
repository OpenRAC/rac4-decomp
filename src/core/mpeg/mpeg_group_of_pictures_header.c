/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001343C0 (NTSC-U func_001343C0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 mpeg_get_bits();
extern s32 mpeg_extension_and_user_data();
/* Reads a group of pictures header, keeping the closed GOP and broken link flags, and restarts
   temporal reference counting. */
void mpeg_group_of_pictures_header(u8 *decoder) {
    *(s32 *)(decoder + 0xFC) = 0;
    *(s32 *)(decoder + 0x864) = 1;
    *(s32 *)(decoder + 0x85C) = *(s32 *)(decoder + 0x860) + 1;
    mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 5);
    mpeg_get_bits(decoder, 6);
    mpeg_get_bits(decoder, 1);
    mpeg_get_bits(decoder, 6);
    mpeg_get_bits(decoder, 6);
    *(s32 *)(decoder + 0x1B4) = mpeg_get_bits(decoder, 1);
    *(s32 *)(decoder + 0x1B8) = mpeg_get_bits(decoder, 1);
    mpeg_extension_and_user_data(decoder);
}
