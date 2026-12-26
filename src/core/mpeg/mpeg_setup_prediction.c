/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/130CF0.c (func_00130CF0). */
typedef struct {
    u8 *dst;
    s32 x;
    s32 first_rows;
    s32 second_rows;
    s32 stride;
    u8 *src0;
    u8 *src1;
} McBlockCopy;
typedef struct {
    u8 *buf;
    s32 x04;
    void *mb0[4];
    void *mb1[4];
    void (*cbY[4])(void *);
    void (*cbC[4])(void *);
    McBlockCopy y[4];
    McBlockCopy c[4];
    s32 x128;
    s32 n;
    u8 pad130[0x10];
} McOperationSet;
typedef struct {
    u8 pad0[0x5A0];
    McOperationSet blk[2];
    s32 f820;
    u8 pad824[0xC];
    u8 *f830;
    u8 pad834[0x48];
    s32 f87C;
} MpegDecoder;
typedef struct { void *data; u8 pad4[0xC]; s32 mb_height; } FrameBuffer;
extern void (*mpeg_luma_motion_table[])(void *);
extern void (*mpeg_chroma_motion_table[])(void *);

/* Sets up the luma and chroma copy operations of one motion vector: source and destination
   addresses, row counts split at macroblock boundaries, stride and the half-pel/average routine
   from the two tables. */
void mpeg_setup_prediction(MpegDecoder *decoder, FrameBuffer *reference, s32 source_field, s32 dest_field, s32 y_offset, s32 height, s32 base_x, s32 base_y, s32 mv_x, s32 mv_y, s32 field_shift, s32 average) {
    s32 n;
    McBlockCopy *e;
    McBlockCopy *c;
    u8 *dst;
    void *mb0;
    void *mb1;
    u8 *p;
    u8 *q;
    s32 x, y, mbx, mby, cmbx, cmby, t, off;
    s32 xh, yh, lmode, cmode;
    s32 cdy, cdx, h2, yo, o;

    dst = decoder->f830;
    n = decoder->blk[decoder->f820].n;
    e = &decoder->blk[decoder->f820].y[n];
    c = &decoder->blk[decoder->f820].c[n];

    x = (mv_x >> 1) + base_x;
    if (field_shift) {
        y = ((mv_y >> 1) << 1) + y_offset + (base_y + source_field);
    } else {
        y = (mv_y >> 1) + y_offset + (base_y + source_field);
    }
    mbx = x >> 4;
    mby = y >> 4;
    t = mbx * reference->mb_height + mby;
    mb0 = reference->data + t * 0x180;
    mb1 = reference->data + (t + reference->mb_height) * 0x180;
    y = y - (mby << 4);
    decoder->blk[decoder->f820].mb0[n] = mb0;
    decoder->blk[decoder->f820].mb1[n] = mb1;
    e->dst = dst + ((dest_field + y_offset) << 5);
    e->x = x - (mbx << 4);
    xh = mv_x & 1;
    yh = mv_y & 1;
    if (yh) {
        if (y + (height << field_shift) < 16) {
            e->first_rows = height;
            e->second_rows = 0;
        } else {
            e->first_rows = (16 >> field_shift) - (y >> field_shift) - 1;
            e->second_rows = height - e->first_rows;
        }
    } else {
        if (y + (height << field_shift) > 16) {
            e->first_rows = (16 >> field_shift) - (y >> field_shift);
            e->second_rows = height - e->first_rows;
        } else {
            e->first_rows = height;
            e->second_rows = 0;
        }
    }
    if (decoder->f87C == 0) {
        p = decoder->blk[decoder->f820].buf + n * 0x600;
        e->src0 = p + y * 16;
        e->src1 = p + (y * 16 + 0x300);
    } else {
        p = mb0;
        e->src0 = p + y * 16;
        e->src1 = mb1 + y * 16;
    }
    e->stride = 16 << field_shift;
    lmode = (average << 2) | (xh << 1) | yh;

    cdx = mv_x / 2;
    cdy = mv_y / 2;
    h2 = height >> 1;
    yo = y_offset >> 1;
    x = (cdx >> 1) + (base_x >> 1);
    if (field_shift) {
        y = ((cdy >> 1) << 1) + yo + ((base_y >> 1) + source_field);
    } else {
        y = (cdy >> 1) + yo + ((base_y >> 1) + source_field);
    }
    cmbx = x >> 3;
    cmby = y >> 3;
    y = y - (cmby << 3);
    xh = cdx & 1;
    yh = cdy & 1;
    c->x = x - (cmbx << 3);
    c->dst = dst + (((dest_field + yo) << 4) + 0x200);
    if (yh) {
        if (y + (h2 << field_shift) < 8) {
            c->first_rows = h2;
            c->second_rows = 0;
        } else {
            c->first_rows = (8 >> field_shift) - (y >> field_shift) - 1;
            c->second_rows = h2 - c->first_rows;
        }
    } else {
        if (y + (h2 << field_shift) > 8) {
            c->first_rows = (8 >> field_shift) - (y >> field_shift);
            c->second_rows = h2 - c->first_rows;
        } else {
            c->first_rows = h2;
            c->second_rows = 0;
        }
    }
    off = ((cmbx - mbx) * 2 + (cmby - mby)) * 0x180;
    q = p + off;
    if (decoder->f87C == 0) {
        c->src0 = q + ((y << 3) + 0x100);
        c->src1 = q + ((y << 3) + 0x400);
    } else {
        o = (y << 3) + 0x100;
        if ((u32)(off + o) <= 0x300) {
            c->src0 = mb0 + off + o;
        } else {
            c->src0 = mb1 + off + o - 0x300;
        }
        c->src1 = mb1 + off + ((y << 3) + 0x100);
    }
    c->stride = 8 << field_shift;
    cmode = (average << 2) | (xh << 1) | yh;
    decoder->blk[decoder->f820].cbY[n] = mpeg_luma_motion_table[lmode];
    decoder->blk[decoder->f820].cbC[n] = mpeg_chroma_motion_table[cmode];
    decoder->blk[decoder->f820].n++;
}
