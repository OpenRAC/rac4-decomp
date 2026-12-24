/* Not matching yet: SIZE ours 500 / disc 496 (tools/try_func.py func_004F6D08 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
extern void func_004F6750(long **, s32, s32, s32, s32, s32, s32, s32, s32);

void func_004F6D08(long **packet, s32 tex_addr, s32 a2, s32 a3, s32 tex_pages, s32 tex_log_w, s32 tex_log_h, s32 dest_addr, s32 dest_width, s32 dest_height, s32 dest_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1) {
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(dest_width - 1) << 16) | ((long)(dest_height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (tex_addr >> 8) | ((long)tex_pages << 14) | ((long)tex_log_w << 26) | ((long)tex_log_h << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (dest_addr >> 13) | ((long)dest_pages << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    func_004F6750(packet, x0, y0, u0, v0, x1, y1, u1, v1);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
