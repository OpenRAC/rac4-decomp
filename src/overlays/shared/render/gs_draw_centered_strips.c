#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u32 *dma_packet_ptr;
extern void gs_add_register_write(s32, unsigned long, s32);

/* Draws a centered rectangle of the given width and height as 32-pixel-wide sprite strips, after
   setting the alpha blend and test registers. From rac3-decomp's func_00392C48. */
void gs_draw_centered_strips(s32 width, s32 height) {
    s32 strip_count = width / 32;
    unsigned long *p, *q, *r;
    s32 i, a, b, lo, hi;
    gs_add_register_write(0x42, (0x8000UL << 24) | 0x4A, 0);
    dma_packet_ptr[0] = (strip_count + 5) | 0x10000000;
    dma_packet_ptr[1] = 0;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = (strip_count + 5) | 0x50000000;
    p = (unsigned long *)dma_packet_ptr;
    r = p + 2;
    dma_packet_ptr = (u32 *)r;
    p[2] = (0x8000UL << 45) | 1;
    r[1] = 0xE;
    r[2] = 0x32003;
    r[3] = 0x47;
    r[4] = (0x9000UL << 46) | 1;
    r[5] = 0x10;
    r[6] = 0x146;
    r[7] = (0x8000UL << 16) | 0x8080;
    r[8] = strip_count | 0x8000 | (0x9000UL << 46);
    r[9] = 0x44;
    i = 0;
    if (strip_count > i) {
        unsigned long t0, t1;
        a = height * 8;
        t0 = (unsigned long)(0x8000 - a) << 16;
        t1 = (unsigned long)(a + 0x7FF0) << 16;
        b = -(width * 8);
        lo = b + 0x8000;
        hi = b + 0x8200;
        q = p + 12;
        do {
            *q++ = lo | t0;
            *q++ = hi | t1;
            hi += 0x200;
            lo += 0x200;
            i++;
        } while (i < strip_count);
    }
    dma_packet_ptr += strip_count * 4 + 0x14;
}
