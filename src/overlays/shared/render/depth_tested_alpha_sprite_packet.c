/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 vram_layout[];

void depth_tested_alpha_sprite_packet(u64 **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) STACK_ARGS;

/* Appends a packet that draws a sprite at the given depth with the depth test on and only the
   frame's alpha channel writable, so the alpha marks which pixels passed the test. */
void depth_tested_alpha_sprite_packet(u64 **packet, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1, s32 depth) {
    *(*packet)++ = 0x1000000000000002LL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (s64)((vram_layout[2] >> 13) | 0x31000000);
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x1000000000000004LL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((s64)(width - 1) << 16) | ((s64)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = ((s64)vram_layout[1] >> 13) | ((s64)buffer_width << 16) | 0x00FFFFFF00000000LL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x70802;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0x4400000000000001LL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x306;
    *(*packet)++ = 0xFFFFFF;
    *(*packet)++ = x0 | ((s64)y0 << 16) | ((s64)depth << 32);
    *(*packet)++ = x1 | ((s64)y1 << 16) | ((s64)depth << 32);
    *(*packet)++ = 0x1000000000008001LL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1000000000008001LL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
