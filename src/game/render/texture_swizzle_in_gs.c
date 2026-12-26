#include "common.h"
#include "names/core.h"
#include "names/game.h"
extern s32 sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void sce_gs_set_def_store_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern void graphics_wait_paths_idle(s32, s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern int gs_exec_store_image(u64 *p1, u64 *p2);
/* Rearranges a texture in place through GS memory: uploads it as an 8-bit image to the top of GS
   memory and reads it back as 32-bit at half the width and height, which swizzles the data. */
void texture_swizzle_in_gs(u64 *pixels, s32 a1, s32 width, s32 height)
{
    u64 load_packet[12];
    u64 store_packet[12];
    u64 pad[2];
    s32 buffer_width = width >> 6;
    s32 gs_address = (0x400000 - width * height) << 8 >> 16;
    if (buffer_width <= 0) buffer_width = 1;
    sce_gs_set_def_load_image(load_packet, gs_address, buffer_width, 0x13, 0, 0, width, height);
    flush_cache(0);
    sceGsExecLoadImage(load_packet, pixels);
    graphics_wait_paths_idle(0, 0);
    buffer_width = width >> 7;
    if (buffer_width <= 0) buffer_width = 1;
    sce_gs_set_def_store_image(store_packet, gs_address, buffer_width, 0, 0, 0, (width << 15) >> 16, (height << 15) >> 16);
    flush_cache(0);
    gs_exec_store_image(store_packet, pixels);
    graphics_wait_paths_idle(0, 0);
}
