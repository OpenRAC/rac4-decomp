#include "common.h"
#include "names/core.h"
extern s32 func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00138FF0(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00126E20(s32);
extern void func_00131A08(s32, s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern int func_001392B0(u64 *p1, u64 *p2);
/* Rearranges a texture in place through GS memory: uploads it as an 8-bit image to the top of GS
   memory and reads it back as 32-bit at half the width and height, which swizzles the data. */
void func_00461440(u64 *pixels, s32 a1, s32 width, s32 height)
{
    u64 load_packet[12];
    u64 store_packet[12];
    u64 pad[2];
    s32 buffer_width = width >> 6;
    s32 gs_address = (0x400000 - width * height) << 8 >> 16;
    if (buffer_width <= 0) buffer_width = 1;
    func_00138E08(load_packet, gs_address, buffer_width, 0x13, 0, 0, width, height);
    func_00126E20(0);
    sceGsExecLoadImage(load_packet, pixels);
    func_00131A08(0, 0);
    buffer_width = width >> 7;
    if (buffer_width <= 0) buffer_width = 1;
    func_00138FF0(store_packet, gs_address, buffer_width, 0, 0, 0, (width << 15) >> 16, (height << 15) >> 16);
    func_00126E20(0);
    func_001392B0(store_packet, pixels);
    func_00131A08(0, 0);
}
