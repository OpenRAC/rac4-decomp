/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/137450.c (func_00137CC8). */
/* MPEG-2 program stream: parse one PES packet header from the bit reader bs into out
   (Sony libmpeg, built with ee-gcc 2.9-ee-991111). */
typedef struct {
    unsigned long buf;   /* 0x00 */
    unsigned long pos;   /* 0x08: bit position */
    u8 *base;            /* 0x10 */
    u8 *ptr;             /* 0x14 */
    s32 cnt;             /* 0x18 */
    u8 *top;             /* 0x1C */
    u8 *end;             /* 0x20 */
    s32 size;            /* 0x24 */
} BS_137CC8;

typedef struct {
    unsigned long id;    /* 0x00 */
    u32 len;             /* 0x08 */
    u32 scr;             /* 0x0C */
    unsigned long pts;   /* 0x10 */
    unsigned long dts;   /* 0x18 */
    u32 datapos;         /* 0x20 */
    s32 datalen;         /* 0x24 */
    u32 pktpos;          /* 0x28 */
} PES_137CC8;

typedef struct { u8 b[16]; } T16_137CC8;
extern const T16_137CC8 D_00195710;
extern char D_00195720[];

/* Refill the 64-bit bit buffer a byte at a time from the ring buffer. */
static __inline__ void fill_137CC8(BS_137CC8 *bs) {
    while (bs->cnt < 57) {
        bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->cnt);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->cnt += 8;
    }
}

static __inline__ u32 getbits_137CC8(BS_137CC8 *bs, s32 n) {
    u32 v;
    v = bs->buf >> (64 - n);
    bs->buf <<= n;
    bs->cnt -= n;
    fill_137CC8(bs);
    bs->pos += n;
    return v;
}

static __inline__ void skipbits_137CC8(BS_137CC8 *bs, s32 n) {
    bs->buf <<= n;
    bs->cnt -= n;
    fill_137CC8(bs);
    bs->pos += n;
}

static __inline__ void seek_137CC8(BS_137CC8 *bs, s32 n) {
    bs->buf = 0;
    bs->cnt = 0;
    bs->pos += n * 8;
    bs->ptr = bs->base + (s32)(bs->pos >> 3);
    if (bs->ptr >= bs->end) bs->ptr -= bs->size;
    skipbits_137CC8(bs, 0);
}

s32 func_00144208(void *ctx, BS_137CC8 *bs, PES_137CC8 *out) {
    T16_137CC8 tbl = D_00195710;
    u32 v;
    u32 ptsdts, escr, flags, ext, hlen;
    s32 start;
    s32 len;

    out->pktpos = bs->pos;
    skipbits_137CC8(bs, 24);
    out->id = (unsigned long)getbits_137CC8(bs, 8) << 32;
    v = getbits_137CC8(bs, 16);
    out->len = v;
    out->dts = -1;
    out->pts = -1;
    if (out->id != 0xBC00000000 && out->id != 0xBE00000000 && out->id != 0xBF00000000
        && out->id != 0xF000000000 && out->id != 0xF100000000 && out->id != 0xFF00000000
        && out->id != 0xF200000000 && out->id != 0xF800000000) {
        skipbits_137CC8(bs, 2);
        v = getbits_137CC8(bs, 2);
        out->scr = v;
        skipbits_137CC8(bs, 4);
        ptsdts = getbits_137CC8(bs, 2);
        escr = getbits_137CC8(bs, 1);
        flags = getbits_137CC8(bs, 4);
        ext = getbits_137CC8(bs, 1);
        hlen = getbits_137CC8(bs, 8);
        start = bs->pos;
        if (ptsdts & 2) {
            u32 a, b, c, lo;
            skipbits_137CC8(bs, 4);
            a = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            b = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            c = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            lo = (a << 30) | (b << 15) | c;
            out->pts = (((unsigned long)(a >> 2)) << 32) | lo;
        }
        if (ptsdts == 3) {
            u32 a, b, c, lo;
            skipbits_137CC8(bs, 4);
            a = getbits_137CC8(bs, 3);
            skipbits_137CC8(bs, 1);
            b = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            c = getbits_137CC8(bs, 15);
            skipbits_137CC8(bs, 1);
            lo = (a << 30) | (b << 15) | c;
            out->dts = (((unsigned long)(a >> 2)) << 32) | lo;
        }
        if (escr == 1) {
            skipbits_137CC8(bs, 48);
        }
        if (flags) {
            s32 n = tbl.b[flags];
            skipbits_137CC8(bs, n);
        }
        if (ext == 1) {
            u32 priv, pack, seq, pstd, ext2;
            priv = getbits_137CC8(bs, 1);
            pack = getbits_137CC8(bs, 1);
            seq = getbits_137CC8(bs, 1);
            pstd = getbits_137CC8(bs, 1);
            skipbits_137CC8(bs, 3);
            ext2 = getbits_137CC8(bs, 1);
            if (priv == 1) {
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 48);
                skipbits_137CC8(bs, 32);
            }
            if (pack == 1) {
                func_00146638(ctx, D_00195720);
                return 0;
            }
            if (seq == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (pstd == 1) {
                skipbits_137CC8(bs, 16);
            }
            if (ext2 == 1) {
                u32 n, i;
                skipbits_137CC8(bs, 1);
                n = getbits_137CC8(bs, 7);
                for (i = 0; i < n; i++) {
                    skipbits_137CC8(bs, 8);
                }
            }
        }
        {
            s32 k = hlen - (s32)((bs->pos - start) >> 3);
            if (k) {
                seek_137CC8(bs, k);
            }
        }
        len = out->len - hlen - 3;
        out->datalen = len;
        out->datapos = bs->pos;
        if (out->id == 0xBD00000000) {
            out->id |= getbits_137CC8(bs, 32);
            len -= 4;
        }
        if (len) {
            seek_137CC8(bs, len);
        }
    } else if (out->id == 0xBC00000000 || out->id == 0xBF00000000 || out->id == 0xF000000000
               || out->id == 0xF100000000 || out->id == 0xFF00000000 || out->id == 0xF200000000
               || out->id == 0xF800000000) {
        s32 n = out->len;
        if (out->id == 0xBF00000000) {
            out->id |= getbits_137CC8(bs, 32);
            n -= 4;
        }
        if (n) {
            seek_137CC8(bs, n);
        }
    } else if (out->id == 0xBE00000000) {
        s32 n = out->len;
        if (n) {
            seek_137CC8(bs, n);
        }
    }
    return 1;
}
