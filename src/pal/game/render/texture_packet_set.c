/* C adapted from OpenRAC/rac3-decomp func_00399538. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct { s32 data_offset; s16 width; s16 height; s16 mip_count; s16 cbp; s16 mip0; s16 mip1; } TextureInfo;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x18]; s32 palette_base; u8 p30[0x14]; s32 texture_data_base; } VramLayout;
extern VramLayout vram_layout_pal;
extern unsigned long texture_state_packets[];
extern unsigned long D_00241DF8[];

static __inline__ s32 log2dim(s32 x) {
    return 30 - plzcw_asm(x);
}

/* Writes the GS register values (TEX1, CLAMP, TEX0 and mipmap addresses) of one texture into a
   packet from its texture table record. Index -1 selects the image at a fixed buffer, -2 and -3
   two fixed register sets. */
void texture_packet_set(unsigned long *packet, TextureInfo *texture, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 texture_index) {
    VramLayout *r = &vram_layout_pal;
    s32 bw64, bw128, tw, th, base, mip1, cbp, mip0, n;
    unsigned long *q;

    bw64 = texture->width >> 6;
    bw128 = texture->width >> 7;
    if (bw64 <= 0) bw64 = 1;
    if (bw128 <= 0) bw128 = 1;
    tw = log2dim(texture->width);
    th = log2dim(texture->height);
    base = r->palette_base >> 8;
    cbp = texture->cbp + base;
    mip0 = texture->mip0 + base;
    mip1 = texture->mip1 + base;
    n = texture->mip_count;
    if (texture_index >= 0) {
        if (n == 0) {
            unsigned long w0, w1;
            s32 tbp = texture->data_offset;
            tbp = (r->texture_data_base + tbp * 4) >> 8;
            {
                unsigned long v = (unsigned long)min_filter << 6;
                unsigned long u = ((unsigned long)lod_k << 32) | 0x20;
                packet[0] = v | u;
            }
            packet += 2;
            packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)texture_index << 24);
            packet += 2;
            {
                unsigned long adr;
                w0 = ((((unsigned long)tbp | ((unsigned long)bw64 << 14)) | ((unsigned long)0x1B << 20)) | ((unsigned long)tw << 26)) | ((unsigned long)th << 30);
                adr = ((unsigned long)cbp << 37) | ((unsigned long)0x8000 << 19);
                w0 |= adr;
                w0 |= (unsigned long)-1 << 63;
            }
            w1 = 0x40000400004000;
            packet[0] = w0;
            packet[2] = w1;
        } else {
            unsigned long w0, w1;
            unsigned long filter, hdr, fmt, adr, madr;
            filter = ((unsigned long)min_filter << 6) | 0x20;
            hdr = ((unsigned long)(n - 1) << 2) | filter;
            hdr |= (unsigned long)lod_k << 32;
            packet[0] = hdr;
            packet += 2;
            packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)texture_index << 24);
            packet += 2;
            fmt = ((unsigned long)tw << 26) | 0x1300000;
            w0 = (((unsigned long)bw64 << 14) | fmt) | ((unsigned long)th << 30);
            adr = ((unsigned long)0x8000 << 19) | ((unsigned long)cbp << 37);
            w1 = ((unsigned long)bw128 << 14) | ((unsigned long)mip0 << 20);
            madr = ((unsigned long)mip1 << 40) | ((unsigned long)0x8000 << 19);
            w1 |= madr;
            w0 |= adr;
            w0 |= (unsigned long)-1 << 63;
            w1 |= (unsigned long)0x8000 << 39;
            packet[0] = w0;
            packet[2] = w1;
        }
    } else if (texture_index < -1) {
        q = texture_state_packets;
        if (texture_index == -3) q = D_00241DF8;
        {
            unsigned long v = (unsigned long)min_filter << 6;
            unsigned long u = ((unsigned long)lod_k << 32) | 0x20;
            packet[0] = v | u;
        }
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = q[0];
        packet[2] = q[2];
    } else {
        {
            unsigned long v = (unsigned long)min_filter << 6;
            unsigned long u = ((unsigned long)lod_k << 32) | 0x20;
            packet[0] = v | u;
        }
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = (r->x10 >> 8) | 0xC004000 | 0x80000004C0000000UL;
        packet[2] = 0;
    }
}
